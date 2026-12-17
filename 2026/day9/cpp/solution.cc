#include <bits/stdc++.h>

using namespace std;

// --------------------
struct DSU {
  vector<int> parent, sz;
  int components;

  DSU(int n) : parent(n), sz(n, 1), components(n) {
    iota(parent.begin(), parent.end(), 0);
  }

  int find(int x) {
    if (parent[x] != x)
      parent[x] = find(parent[x]);
    return parent[x];
  }

  void unite(int a, int b) {
    a = find(a);
    b = find(b);

    if (a == b)
      return;

    if (sz[a] < sz[b])
      swap(a, b);

    parent[b] = a;
    sz[a] += sz[b];
    --components;
  }
};

struct Solver {
  // U, R, D, L
  const int dr[4] = {-1, 0, 1, 0};
  const int dc[4] = {0, 1, 0, -1};
  const int bits[4] = {1, 2, 4, 8};

  const string shapes = "|-F7LJ";
  const int masks[6] = {
      5,  // |
      10, // -
      6,  // F
      12, // 7
      3,  // L
      9   // J
  };

  vector<string> grid;
  int H, W, N;

  // -1 = undecided, 0 = disconnected, 1 = connected
  vector<vector<int>> horizontal;
  vector<vector<int>> vertical;

  vector<int> degree;
  queue<int> pending;

  DSU dsu;

  Solver(vector<string> input)
      : grid(move(input)), H(grid.size()), W(grid[0].size()), N(H * W),
        horizontal(H, vector<int>(W - 1, -1)),
        vertical(H - 1, vector<int>(W, -1)), degree(N, 0), dsu(N) {
    for (int r = 0; r < H; ++r)
      for (int c = 0; c < W; ++c)
        if (grid[r][c] == '#')
          --dsu.components;

    initialize();
  }

  int id(int r, int c) { return r * W + c; }

  bool valid(int r, int c) {
    return r >= 0 && r < H && c >= 0 && c < W && grid[r][c] != '#';
  }

  int &edge(int r, int c, int d) {
    if (d == 1)
      return horizontal[r][c];
    if (d == 3)
      return horizontal[r][c - 1];
    if (d == 2)
      return vertical[r][c];
    return vertical[r - 1][c];
  }

  bool hasUnknown(int r, int c, int d) {
    int nr = r + dr[d];
    int nc = c + dc[d];

    if (!valid(nr, nc))
      return false;

    return edge(r, c, d) == -1;
  }

  int undecidedCount(int r, int c) {
    int count = 0;

    for (int d = 0; d < 4; ++d)
      count += hasUnknown(r, c, d);

    return count;
  }

  void decideEdge(int r, int c, int d, bool connect) {
    int nr = r + dr[d];
    int nc = c + dc[d];

    int &e = edge(r, c, d);

    if (e != -1)
      return;

    e = connect ? 1 : 0;

    if (connect) {
      if (degree[id(r, c)] >= 2 || degree[id(nr, nc)] >= 2) {
        throw runtime_error("Invalid third connection");
      }

      ++degree[id(r, c)];
      ++degree[id(nr, nc)];

      dsu.unite(id(r, c), id(nr, nc));
    }

    pending.push(id(r, c));
    pending.push(id(nr, nc));
  }

  void initialize() {
    // Initialize all non-obstructed cells.
    for (int r = 0; r < H; ++r) {
      for (int c = 0; c < W; ++c) {
        if (grid[r][c] != '#')
          pending.push(id(r, c));
      }
    }

    // Apply constraints from existing, undamaged traces.
    for (int r = 0; r < H; ++r) {
      for (int c = 0; c < W; ++c) {
        size_t pos = shapes.find(grid[r][c]);

        if (pos == string::npos)
          continue;

        int mask = masks[pos];

        for (int d = 0; d < 4; ++d) {
          int nr = r + dr[d];
          int nc = c + dc[d];

          bool required = mask & bits[d];

          if (!valid(nr, nc)) {
            if (required)
              throw runtime_error("Invalid existing trace");
            continue;
          }

          decideEdge(r, c, d, required);
        }
      }
    }
  }

  // Apply the two local degree constraints.
  void repair() {
    while (!pending.empty()) {
      int p = pending.front();
      pending.pop();

      int r = p / W;
      int c = p % W;

      if (!valid(r, c))
        continue;

      int connected = degree[p];
      int unknown = undecidedCount(r, c);

      if (connected + unknown < 2)
        throw runtime_error("Impossible cell");

      // Already has two connections:
      // all remaining edges must be disconnected.
      if (connected == 2) {
        for (int d = 0; d < 4; ++d)
          if (hasUnknown(r, c, d))
            decideEdge(r, c, d, false);
      }

      // Only two possible connections remain:
      // both must be connected.
      else if (connected + unknown == 2) {
        for (int d = 0; d < 4; ++d)
          if (hasUnknown(r, c, d))
            decideEdge(r, c, d, true);
      }
    }
  }

  // Prevent premature closed loops.
  bool preventPrematureLoops() {
    if (dsu.components == 1)
      return false;

    bool changed = false;

    for (int r = 0; r < H; ++r) {
      for (int c = 0; c < W; ++c) {
        if (!valid(r, c))
          continue;

        // Only check right and down to avoid duplicate edges.
        for (int d : {1, 2}) {
          if (!hasUnknown(r, c, d))
            continue;

          int nr = r + dr[d];
          int nc = c + dc[d];

          // Connecting cells in the same component
          // would close a premature loop.
          if (dsu.find(id(r, c)) == dsu.find(id(nr, nc))) {

            decideEdge(r, c, d, false);
            changed = true;
          }
        }
      }
    }

    return changed;
  }

  long long solve() {
    repair();

    // Alternate global loop constraint and local propagation.
    while (preventPrematureLoops()) {
      repair();
    }

    // Verify that every trace has exactly two connections.
    if (dsu.components != 1)
      throw runtime_error("Not all traces are connected");

    long long answer = 0;

    for (int r = 0; r < H; ++r) {
      for (int c = 0; c < W; ++c) {
        if (!valid(r, c))
          continue;

        if (degree[id(r, c)] != 2)
          throw runtime_error("Unresolved trace");

        int mask = 0;

        for (int d = 0; d < 4; ++d) {
          int nr = r + dr[d];
          int nc = c + dc[d];

          if (valid(nr, nc) && edge(r, c, d) == 1)
            mask |= bits[d];
        }

        size_t pos = 0;
        while (pos < 6 && masks[pos] != mask)
          ++pos;

        if (pos == 6)
          throw runtime_error("Unknown trace shape");

        grid[r][c] = shapes[pos];

        const int times[] = {2, 3, 5, 7, 11, 13};

        answer += 1LL * times[pos] * (1 + r + 1000LL * c);
      }
    }

    return answer;
  }
};

// --------------------------------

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

struct Grid {
  vector<string> data;
  bool is_done = false;

  char at(const Vec2D &idx) const {
    int N = data.size();
    int M = data[0].size();
    if (idx.i >= N || idx.j >= M || idx.i < 0 || idx.j < 0) {
      return '#';
    }
    return data.at(idx.i).at(idx.j);
  }

  void set(int i, int j, char val) { data.at(i).at(j) = val; }
};

void print(vector<Vec2D> vec) {
  for (auto val : vec) {
    cout << val << " ";
  }
  cout << endl;
}
const unordered_map<char, Vec2D> directions{
    {'e', {0, 1}}, {'n', {-1, 0}}, {'w', {0, -1}}, {'s', {1, 0}}};
const unordered_map<char, char> connections{
    {'e', 'w'}, {'n', 's'}, {'w', 'e'}, {'s', 'n'}};
const unordered_map<char, vector<char>> traces{
    {'F', {'e', 's'}}, {'7', {'w', 's'}},          {'L', {'n', 'e'}},
    {'J', {'w', 'n'}}, {'|', {'n', 's'}},          {'-', {'w', 'e'}},
    {'#', {'0'}},      {'.', {'n', 's', 'w', 'e'}}};
const unordered_map<char, vector<char>> fill_traces{
    {'F', {'e', 's'}}, {'7', {'w', 's'}}, {'L', {'n', 'e'}}, {'J', {'w', 'n'}},
    {'|', {'n', 's'}}, {'-', {'w', 'e'}}, {'#', {'0'}}};
const unordered_map<char, int> time_per_trace{{'F', 5},  {'7', 7}, {'L', 11},
                                              {'J', 13}, {'|', 2}, {'-', 3}};

struct MainBoard {
  Grid grid;
  bool is_done = false;
  Vec2D origin{0, 0};

  bool is_connected(const vector<Vec2D> &vec1, const vector<Vec2D> &vec2) {
    for (const auto &v1 : vec1) {
      for (const auto &v2 : vec2) {
        // cout << "Vec value: " << v1 << " " << v2 << " Result: " << v1 + v2
        //      << endl;
        if ((v1 + v2) == origin) {
          return true;
          // cout << endl;
        }
      }
    }
    // cout << endl;

    return false;
  }

  char find_trace(int i, int j, bool is_fill = false) {
    if (grid.at(Vec2D{i, j}) != '.') {
      return '0';
    }
    char trace = '0';
    Vec2D current{i, j};
    vector<char> candidates;
    for (const auto &[trace, dirs] : traces) {
      if (trace == '.' || trace == '#') {
        continue;
      }

      // cout << "trace: " << trace << endl;
      int num_connections = 0;
      for (auto from : dirs) {
        char to = connections.at(from);
        char neighbour = grid.at(current + directions.at(from));
        if (is_fill && neighbour == '.') {
          continue;
        }
        auto it =
            find(traces.at(neighbour).begin(), traces.at(neighbour).end(), to);
        if (it != traces.at(neighbour).end()) {
          num_connections++;
        }
      }

      if (num_connections == 2) {
        candidates.push_back(trace);
      }
    }

    if (candidates.size() == 1) {
      return candidates.back();
    }

    return trace;
  }

  vector<Vec2D> deduce(bool is_fill) {
    int N = grid.data.size();
    int M = grid.data[0].size();

    vector<Vec2D> new_traces;
    for (int i = 0; i < N; i++) {
      for (int j = 0; j < M; j++) {
        char t = find_trace(i, j, is_fill);
        if (t != '0') {
          grid.set(i, j, t);
          new_traces.push_back(Vec2D{i, j});
        }
        // cout << "Curent char: " << t << endl;
      }
    }
    if (new_traces.size() == 0) {
      is_done = true;
    }
    return new_traces;
  }

  bool is_found() { return is_done; }

  uint64_t print_time() {
    uint64_t time = 0;
    uint64_t N = grid.data.size();
    uint64_t M = grid.data[0].size();
    for (uint64_t i = 0; i < N; i++) {
      for (uint64_t j = 0; j < M; j++) {
        auto it = time_per_trace.find(grid.data.at(i).at(j));
        if (it != time_per_trace.end()) {
          time += it->second * (1 + i + 1000 * j);
        }
      }
    }

    return time;
  }

  friend ostream &operator<<(ostream &os, const MainBoard &board) {
    for (const auto &row : board.grid.data) {
      os << row << endl;
    }
    return os;
  }
};

void partTwo(const string &file_path) {
  auto t0 = chrono::high_resolution_clock::now();
  uint64_t answer = 0;
  ifstream file(file_path);
  vector<string> grid;
  string line;

  while (getline(file, line)) {
    if (!line.empty() && line.back() == '\r')
      line.pop_back();

    if (!line.empty())
      grid.push_back(line);
  }

  Solver solver(grid);

  answer = solver.solve();

  double ms =
      chrono::duration<double, milli>(chrono::high_resolution_clock::now() - t0)
          .count();
  cout << answer << " Time: " << fixed << setprecision(3) << ms << " ms\n";
}

void partOne(const string &file_path) {
  auto start = chrono::high_resolution_clock::now();
  ifstream file(file_path);
  string input;
  uint64_t answer = 0;

  Grid grid;
  while (getline(file, input)) {
    grid.data.push_back(input);
  }

  MainBoard board;
  board.grid = grid;

  while (!board.is_found()) {
    board.deduce(false);
    board.deduce(true);
  }
  // cout << endl << board << endl;

  answer = board.print_time();

  auto end = chrono::high_resolution_clock::now();
  std::chrono::duration<double, std::milli> elapsed = end - start;
  cout << answer << " Time: " << fixed << setprecision(3) << elapsed.count()
       << " ms" << endl;
}

int main() {
  string test_path = "test.txt";
  string test1_path = "test1.txt";
  string test2_path = "test2.txt";
  string my_path = "input.txt";

  cout << "========PART 1========" << endl;
  cout << "Test: ";
  partOne(test_path);
  partOne(test1_path);
  partOne(test2_path);
  cout << "Input: ";
  partOne(my_path);

  cout << endl;

  cout << "=========PART 2=========" << endl;
  cout << "Test: ";
  partTwo(test_path);
  partTwo(test2_path);
  cout << "Input: ";
  partTwo(my_path);

  return 0;
};
