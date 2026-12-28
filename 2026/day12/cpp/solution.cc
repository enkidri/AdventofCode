#include <array>
#include <cassert>
#include <chrono>
#include <climits>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <queue>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

struct RawSchematics {
  char name;
  vector<string> r_diagram;
  vector<string> m_diagram;

  friend std::ostream &operator<<(std::ostream &os, const RawSchematics &s) {
    os << "RawSchematics{name='" << s.name << "'\n";

    os << "  r_diagram (" << s.r_diagram.size() << "):\n";
    for (const auto &line : s.r_diagram) {
      os << "    " << line << '\n';
    }

    os << "  m_diagram (" << s.m_diagram.size() << "):\n";
    for (const auto &line : s.m_diagram) {
      os << "    " << line << '\n';
    }

    os << '}';
    return os;
  }
};

enum Direction { NORTH, WEST, EAST, SOUTH };
const unordered_map<Direction, string> direction_to_str{
    {NORTH, "n"}, {WEST, "w"}, {EAST, "e"}, {SOUTH, "s"}};
using SmallMundane =
    unordered_map<Direction, unordered_map<Direction, uint64_t>>;

bool exists(const SmallMundane &map, Direction outer_key, Direction inner_key) {
  auto outer_it = map.find(outer_key);
  if (outer_it == map.end()) {
    return false;
  }

  const auto &inner_map = outer_it->second;
  auto inner_it = inner_map.find(inner_key);
  return inner_it != inner_map.end();
}

struct SmallSchematics {
  vector<string> r_diagram;
  SmallMundane m_diagram;

  friend std::ostream &operator<<(std::ostream &os, const SmallSchematics &s) {
    os << "  r_diagram (" << s.r_diagram.size() << "):\n";
    for (const auto &line : s.r_diagram) {
      os << "    " << line << '\n';
    }

    os << "  m_diagram (" << s.m_diagram.size() << "):\n";
    for (const auto &[outer_key, inner_map] : s.m_diagram) {
      os << "    " << direction_to_str.at(outer_key) << ": {";
      bool first = true;
      for (const auto &[inner_key, value] : inner_map) {
        if (!first) {
          os << ", ";
        }
        first = false;
        os << direction_to_str.at(inner_key) << "=" << value;
      }
      os << "}\n";
    }

    os << '}';
    return os;
  }
};

struct State {
  pair<int, int> idx;
  uint64_t c = 0;

  bool operator<(const State &other) const { return c > other.c; }
};

struct StateScheme {
  pair<int, int> idx;
  Direction dir;
  uint64_t c = 0;

  bool operator<(const StateScheme &other) const { return c > other.c; }
};

template <typename T> void print(const vector<vector<T>> &v) {
  for (auto r : v) {
    for (auto c : r) {
      if (c == UINT64_MAX) {
        cout << -1 << " ";
      } else {
        cout << c << " ";
      }
    }
    cout << endl;
  }
}

struct Solver {
  unordered_map<char, RawSchematics> schemes;
  unordered_map<char, SmallSchematics> s_schemes;
  int N;
  int M;
  const vector<Direction> dirs = {WEST, EAST, NORTH, SOUTH};
  const unordered_map<Direction, pair<int, int>> d_map = {
      {WEST, {0, -1}}, {SOUTH, {1, 0}}, {EAST, {0, 1}}, {NORTH, {-1, 0}}};
  const unordered_map<Direction, Direction> room_transition{
      {WEST, EAST}, {EAST, WEST}, {NORTH, SOUTH}, {SOUTH, NORTH}};

  void print_schemes() {
    for (const auto &[name, scheme] : schemes) {
      cout << "Name: " << name << endl;
      cout << scheme << endl;
    }
  }

  void print_s_schemes() {
    for (const auto &[name, scheme] : s_schemes) {
      cout << "Name: " << name << endl;
      cout << scheme << endl;
    }
  }

  void parse(const string &file_path) {
    ifstream file(file_path);
    string input;

    RawSchematics scheme;
    char name;
    int empty_row_count = 0;
    while (getline(file, input)) {
      if (input.empty()) {
        empty_row_count++;
        continue;
      }

      if (empty_row_count >= 2) {
        empty_row_count = 0;
        schemes[name] = scheme;
        scheme = {};
      }

      if (input.back() == ':') {
        name = input.at(6);
      } else if (input.at(0) == '.' || input.at(0) == '#') {
        scheme.m_diagram.push_back(input);
      } else {
        scheme.r_diagram.push_back(input);
      }
      empty_row_count = 0;
    }
    schemes[name] = scheme;
    N = scheme.m_diagram.size();
  }

  bool _is_valid(const pair<int, int> &p, const vector<string> &m) {
    return p.first >= 0 && p.second >= 0 && p.first < N && p.second < N &&
           m.at(p.first).at(p.second) != '#';
  }

  bool _is_valid(const pair<int, int> &p, Direction c, Direction n,
                 const SmallMundane &m) {

    return p.first >= 0 && p.second >= 0 && p.first < N && p.second < N &&
           exists(m, c, n);
  }

  vector<vector<uint64_t>> _dijkstras(const pair<int, int> &start,
                                      const vector<string> &m) {
    const vector<pair<int, int>> d = {{0, 1}, {-1, 0}, {0, -1}, {1, 0}};

    vector<vector<uint64_t>> c{m.size(),
                               vector<uint64_t>(m.at(0).size(), UINT64_MAX)};
    c.at(start.first).at(start.second) = 0;

    priority_queue<State> q;
    q.push({start, 0});
    while (!q.empty()) {
      State current = q.top();
      q.pop();

      if (current.c > c.at(current.idx.first).at(current.idx.second))
        continue;

      for (const auto &v : d) {
        pair<int, int> next;
        next.first = current.idx.first + v.first;
        next.second = current.idx.second + v.second;
        if (!_is_valid(next, m))
          continue;

        uint64_t &next_cost = c.at(next.first).at(next.second);
        if (current.c + 1 < next_cost) {
          next_cost = current.c + 1;
          q.push({next, next_cost});
        }
      }
    }
    return c;
  }

  void reduce_schemes() {
    assert(N % 2 == 1);

    int c = (N - 1) / 2;
    unordered_map<Direction, pair<int, int>> dirs = {{WEST, {c, 0}},
                                                     {NORTH, {0, c}},
                                                     {EAST, {c, N - 1}},
                                                     {SOUTH, {N - 1, c}}};
    for (const auto &[name, scheme] : schemes) {
      SmallSchematics updated;
      updated.r_diagram = scheme.r_diagram;

      // update .m_diagram
      for (const auto &[dir, coord] : dirs) {
        vector<vector<uint64_t>> d = _dijkstras(coord, scheme.m_diagram);
        for (const auto &[next_dir, next_coord] : dirs) {
          if (dir == next_dir)
            continue;

          uint64_t val = d.at(next_coord.first).at(next_coord.second);
          if (val != UINT64_MAX)
            updated.m_diagram[dir][next_dir] = val;
        }
      }

      s_schemes[name] = updated;
    }
  }

  SmallMundane _dijkstras_recurse(const vector<string> &r_diagram) {
    SmallMundane next;

    // auto edges = compute_edges(N);
    int c = (N - 1) / 2;
    unordered_map<Direction, pair<int, int>> node_connection = {
        {WEST, {c, 0}},
        {NORTH, {0, c}},
        {EAST, {c, N - 1}},
        {SOUTH, {N - 1, c}}};

    for (auto grid_edge : dirs) {
      vector<vector<array<uint64_t, 4>>> c(N, vector<array<uint64_t, 4>>(N));
      for (auto &row : c)
        for (auto &cell : row)
          cell.fill(UINT64_MAX);

      priority_queue<StateScheme> q;
      Direction initial_dir = room_transition.at(grid_edge);
      auto start_idx = node_connection.at(grid_edge);
      c[start_idx.first][start_idx.second][initial_dir] = 0;
      q.push({start_idx, initial_dir, 0});

      while (!q.empty()) {
        StateScheme current = q.top();
        q.pop();

        if (current.c >
            c.at(current.idx.first).at(current.idx.second).at(current.dir))
          continue;

        char current_room =
            r_diagram.at(current.idx.first).at(current.idx.second);
        const SmallMundane &m_diagram = s_schemes.at(current_room).m_diagram;
        Direction entrance_dir = room_transition.at(current.dir);

        for (const auto &[ndir, v] : d_map) {
          pair<int, int> next;
          next.first = current.idx.first + v.first;
          next.second = current.idx.second + v.second;
          if (!_is_valid(next, entrance_dir, ndir, m_diagram))
            continue;

          uint64_t &next_cost = c.at(next.first).at(next.second).at(ndir);
          uint64_t cost_inc = m_diagram.at(entrance_dir).at(ndir);

          if (current.c + cost_inc + 1 < next_cost) {
            next_cost = current.c + cost_inc + 1;
            q.push({next, ndir, next_cost});
          }
        }
      }

      // cout << "dir: " << direction_to_str.at(grid_edge) << endl;
      // print(c);

      // update next
      for (Direction target_exit : dirs) {
        if (target_exit == grid_edge)
          continue;

        auto target_coord = node_connection.at(target_exit);
        char target_room =
            r_diagram.at(target_coord.first).at(target_coord.second);
        const SmallMundane &m_diagram = s_schemes.at(target_room).m_diagram;

        uint64_t min_cost = UINT64_MAX;
        for (Direction arrival : dirs) {
          uint64_t cost =
              c.at(target_coord.first).at(target_coord.second).at(arrival);
          if (cost == UINT64_MAX)
            continue;

          Direction entrance = room_transition.at(arrival);

          if (!exists(m_diagram, entrance, target_exit))
            continue;

          uint64_t travel_cost = m_diagram.at(entrance).at(target_exit);
          min_cost = min(min_cost, cost + travel_cost);
        }
        if (min_cost != UINT64_MAX)
          next[grid_edge][target_exit] = min_cost;
      }
    }

    return next;
  }

  uint64_t solve_one() {

    reduce_schemes();
    int num_recursion = 8;

    for (int i = 0; i < num_recursion + 1; i++) {
      unordered_map<char, SmallSchematics> next;
      for (const auto &[name, scheme] : s_schemes) {
        SmallSchematics update;
        update.r_diagram = scheme.r_diagram;
        update.m_diagram = _dijkstras_recurse(scheme.r_diagram);
        next[name] = update;
      }

      s_schemes = next;
    }

    // print_s_schemes();

    return s_schemes['T'].m_diagram[WEST][EAST];
  }
};

void partTwo(const string &file_path) {
  auto start = chrono::high_resolution_clock::now();
  ifstream file(file_path);
  string input;
  uint64_t answer = 0;

  while (getline(file, input)) {
  }

  auto end = chrono::high_resolution_clock::now();
  std::chrono::duration<double, std::milli> elapsed = end - start;
  cout << answer << " Time: " << fixed << setprecision(3) << elapsed.count()
       << " ms" << endl;
}

void partOne(const string &file_path) {
  auto start = chrono::high_resolution_clock::now();
  uint64_t answer = 0;

  Solver solver;
  solver.parse(file_path);
  answer = solver.solve_one();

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

  // cout << endl;

  // cout << "=========PART 2=========" << endl;
  // cout << "Test: ";
  // partTwo(test_path);
  // cout << "Input: ";
  // partTwo(my_path);

  return 0;
};
