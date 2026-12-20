#include <cassert>
#include <chrono>
#include <climits>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <queue>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

struct Vec2D {
  int i = 0;
  int j = 0;

  auto operator<=>(const Vec2D &) const = default;

  constexpr Vec2D operator+(const Vec2D &other) const noexcept {
    return {i + other.i, j + other.j};
  }

  constexpr Vec2D operator-(const Vec2D &other) const noexcept {
    return {i - other.i, j - other.j};
  }

  constexpr Vec2D operator/(int scalar) const noexcept {
    return {i / scalar, j / scalar};
  }

  friend ostream &operator<<(ostream &os, const Vec2D &p) {
    return os << "(" << p.i << ", " << p.j << ")";
  }
};

struct State {
  Vec2D idx{};
  int c = 0;

  bool operator<(const State &other) const { return c > other.c; }
};

using IdxStates = vector<Vec2D>;
struct IdxStatesHash {
  std::size_t operator()(const IdxStates &states) const noexcept {
    std::size_t seed = states.size();
    for (const auto &v : states) {
      std::size_t h = std::hash<int>{}(v.i) ^ (std::hash<int>{}(v.j) << 1);
      seed ^= h + 0x9e3779b97f4a7c15ULL + (seed << 6) + (seed >> 2);
    }
    return seed;
  }
};

struct MultiState {
  IdxStates idxs{};
  uint64_t c = 0;
  uint64_t d = 0;

  bool operator<(const MultiState &other) const {
    return c + d > other.c + other.d;
  }
};

struct Solver {
  using CostMap = vector<vector<int>>;
  vector<Vec2D> d{{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
  vector<int> d_i;
  vector<string> grid;
  int N, M;
  vector<Vec2D> starts;
  vector<Vec2D> goals;
  vector<CostMap> costs;
  vector<CostMap> goal_costs;

  void _print_s(const vector<string> &v) {
    for (auto r : v) {
      for (auto c : r) {
        cout << c << " ";
      }
      cout << endl;
    }
  }

  template <typename T> void _print(vector<vector<T>> &v) {
    for (auto r : v) {
      for (auto c : r) {
        cout << c << " ";
      }
      cout << endl;
    }
  }

  void print_grid() { _print_s(grid); }

  void print_costs() {
    for (auto &map : costs) {
      _print(map);
      cout << endl;
    }
  }

  bool _is_valid(const Vec2D &v) {
    return v.i >= 0 && v.j >= 0 && v.i < N && v.j < M &&
           grid.at(v.i).at(v.j) != '#';
  }

  void init() {
    for (int i = 0; i < grid.size(); i++) {
      for (int j = 0; j < grid.at(0).size(); j++) {
        if (grid.at(i).at(j) == '@') {
          starts.push_back(Vec2D{i, j});
        } else if (grid.at(i).at(j) == 'S') {
          goals.push_back(Vec2D{i, j});
        }
      }
    }
    N = grid.size();
    M = grid.at(0).size();
    d_i = {1, M, -1, -M};
  }

  void solve() {
    init();
    for (auto start : starts) {
      priority_queue<State> q;
      q.push({start, 0});

      CostMap cost{grid.size(), vector<int>(grid.at(0).size(), INT_MAX)};
      cost[start.i][start.j] = 0;

      while (!q.empty()) {
        State current = q.top();
        q.pop();

        if (current.c > cost.at(current.idx.i).at(current.idx.j))
          continue;

        // Check adjacent vertices
        for (const auto &v : d) {
          Vec2D next = current.idx + v;
          if (!_is_valid(next))
            continue;

          int &next_cost = cost.at(next.i).at(next.j);
          if (current.c + 1 < next_cost) {
            next_cost = current.c + 1;
            q.push({next.i, next.j, next_cost});
          }
        }
      }

      costs.push_back(cost);
    }
  }

  IdxStates add(const IdxStates &idx, Vec2D d) {
    IdxStates next;
    for (const auto &v : idx) {
      Vec2D n = v + d;
      if (_is_valid(n)) {
        next.push_back(n);
      } else {
        next.push_back(v);
      }
    }

    return next;
  }

  void solve_goals() {
    for (int i = 0; i < starts.size(); i++) {
      Vec2D goal = goals.at(i);

      queue<Vec2D> q;
      q.push(goal);

      CostMap cost(N, vector<int>(M, INT_MAX));
      cost[goal.i][goal.j] = 0;

      while (!q.empty()) {
        Vec2D current = q.front();
        q.pop();

        for (const auto &v : d) {
          Vec2D next = current + v;

          if (!_is_valid(next))
            continue;

          if (cost[next.i][next.j] != INT_MAX)
            continue;

          cost[next.i][next.j] = cost[current.i][current.j] + 1;

          q.push(next);
        }
      }

      goal_costs.push_back(cost);
    }
  }

  uint64_t distance(const IdxStates &idx) {
    uint64_t distance = 0;
    for (int i = 0; i < idx.size(); i++) {
      Vec2D p = idx.at(i);
      distance = max(distance, (uint64_t)goal_costs.at(i).at(p.i).at(p.j));
    }

    return distance;
  }

  uint64_t solve_broadcast() {
    init();
    solve_goals();

    priority_queue<MultiState> q;
    q.push({starts, 0, distance(starts)});

    // Gotta deep dive how this IdxStatesHashes works
    unordered_map<IdxStates, uint64_t, IdxStatesHash> cost;
    cost[starts] = 0;
    while (!q.empty()) {
      MultiState current = q.top();
      q.pop();

      if (current.idxs == goals) {
        return current.c;
      }

      // Skip if cost is higher
      if (cost.contains(current.idxs) && current.c > cost.at(current.idxs))
        continue;

      // Check adjecent vertices
      for (const auto &v : d) {
        auto next = add(current.idxs, v);
        uint64_t next_cost = current.c + 1;

        auto it = cost.find(next);

        if (it == cost.end()) {
          uint64_t next_d = distance(next);

          cost.emplace(next, next_cost);
          q.push({std::move(next), next_cost, next_d});
        } else if (next_cost < it->second) {
          it->second = next_cost;

          uint64_t next_d = distance(next);
          q.push({std::move(next), next_cost, next_d});
        }
      }
    }

    return cost.at(goals);
  }

  uint64_t min_instr() {
    uint64_t min_instr = 0;
    for (int i = 0; i < starts.size(); i++) {
      vector<uint64_t> to_goal;
      const auto &cost = costs.at(i);
      for (const auto &goal : goals) {
        to_goal.push_back(cost.at(goal.i).at(goal.j));
      }
      min_instr += *min_element(to_goal.begin(), to_goal.end());
    }

    return min_instr;
  }
};

void partTwo(const string &file_path) {
  auto start = chrono::high_resolution_clock::now();
  ifstream file(file_path);
  string input;
  uint64_t answer = 1;

  vector<Solver> states;
  Solver solver;
  while (getline(file, input)) {
    if (input.empty()) {
      states.push_back(solver);
      solver.grid.clear();
      continue;
    }
    solver.grid.push_back(input);
  }
  states.push_back(solver);

  for (auto &problem : states) {
    // cout << problem.solve_broadcast() << endl;
    answer *= problem.solve_broadcast();
  }

  auto end = chrono::high_resolution_clock::now();
  std::chrono::duration<double, std::milli> elapsed = end - start;
  cout << answer << " Time: " << fixed << setprecision(3) << elapsed.count()
       << " ms" << endl;
}

void partOne(const string &file_path) {
  auto start = chrono::high_resolution_clock::now();
  ifstream file(file_path);
  string input;
  uint64_t answer = 1;

  vector<Solver> states;
  Solver solver;
  while (getline(file, input)) {
    if (input.empty()) {
      states.push_back(solver);
      solver.grid.clear();
      continue;
    }
    solver.grid.push_back(input);
  }
  states.push_back(solver);

  for (auto &problem : states) {
    problem.solve();
    answer *= problem.min_instr();
  }

  auto end = chrono::high_resolution_clock::now();
  std::chrono::duration<double, std::milli> elapsed = end - start;
  cout << answer << " Time: " << fixed << setprecision(3) << elapsed.count()
       << " ms" << endl;
}

int main() {
  string test_path = "test.txt";
  string my_path = "input.txt";

  cout << "========PART 1========" << endl;
  cout << "Test: ";
  partOne(test_path);
  cout << "Input: ";
  partOne(my_path);

  cout << endl;

  cout << "=========PART 2=========" << endl;
  cout << "Test: ";
  partTwo(test_path);
  cout << "Input: ";
  partTwo(my_path);

  return 0;
};
