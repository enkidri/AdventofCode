#include <chrono>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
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

struct Grid {
  vector<string> data;
  bool is_done = false;

  char at(const Vec2D &idx) {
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

struct MainBoard {
  Grid grid;
  bool is_done = false;
  Vec2D origin{0, 0};
  const unordered_map<char, vector<Vec2D>> traces{
      {'F', {{1, 0}, {0, 1}}},  {'7', {{1, 0}, {0, -1}}},
      {'L', {{-1, 0}, {0, 1}}}, {'J', {{-1, 0}, {0, -1}}},
      {'|', {{-1, 0}, {1, 0}}}, {'-', {{0, -1}, {0, 1}}},
      {'#', {{0, 0}}},          {'.', {{1, 0}, {0, 1}, {-1, 0}, {0, -1}}}};
  const unordered_map<char, vector<Vec2D>> corners{{'F', {{1, 0}, {0, 1}}},
                                                   {'7', {{1, 0}, {0, -1}}},
                                                   {'L', {{-1, 0}, {0, 1}}},
                                                   {'J', {{-1, 0}, {0, -1}}}};

  // bool is_connected(const pair<Vec2D, Vec2D> &v1,
  //                   const pair<Vec2D, Vec2D> &v2) {
  //   Vec2D a = v1.first + v2.first;
  //   Vec2D b = v1.second + v2.second;
  //   Vec2D c = v1.first + v2.second;
  //   Vec2D d = v1.second + v2.first;
  //   vector<Vec2D> values{a, b, c, d};
  //
  //   for (auto val : values) {
  //     if (val == origin) {
  //       return true;
  //     }
  //   }
  //
  //   return false;
  // }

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

  char find_corner(int i, int j) {
    if (grid.at(Vec2D{i, j}) == '#') {
      return '0';
    }
    char trace = '0';
    Vec2D current{i, j};
    vector<char> candidates;
    for (const auto &[trace, dirs] : corners) {
      if (trace == '.' || trace == '#') {
        continue;
      }

      cout << "trace: " << trace << endl;
      char c1 = grid.at(current + dirs.at(0));
      char c2 = grid.at(current + dirs.at(1));
      candidates.push_back(trace);
    }

    if (candidates.size() == 1) {
      return candidates.back();
    }

    return trace;
  }

  char find_trace(int i, int j) {
    if (grid.at(Vec2D{i, j}) == '#') {
      return '0';
    }
    char trace = '0';
    Vec2D current{i, j};
    vector<char> candidates;
    for (const auto &[trace, dirs] : traces) {
      if (trace == '.' || trace == '#') {
        continue;
      }

      cout << "trace: " << trace << endl;
      char c1 = grid.at(current + dirs.at(0));
      char c2 = grid.at(current + dirs.at(1));

      const auto &cdirs1 = traces.at(c1);
      const auto &cdirs2 = traces.at(c2);

      // print(dirs);
      cout << c1 << ": ";
      // print(cdirs1);
      cout << c2 << ": ";
      // print(cdirs2);
      cout << endl;
      if (is_connected(dirs, cdirs1) && is_connected(dirs, cdirs2)) {
        candidates.push_back(trace);
      }
    }

    if (candidates.size() == 1) {
      return candidates.back();
    }

    return trace;
  }

  void update_corners() {
    int N = grid.data.size();
    int M = grid.data[0].size();
    for (int i = 0; i < 1; i++) {
      for (int j = 0; j < 3; j++) {
        char t = find_corner(i, j);
        if (t != '0') {
          grid.set(i, j, t);
        }
        cout << "Curent char: " << t << endl;
      }
    }
  }

  void deduce() {
    int N = grid.data.size();
    int M = grid.data[0].size();
    for (int i = 0; i < 1; i++) {
      for (int j = 0; j < 3; j++) {
        char t = find_trace(i, j);
        if (t != '0') {
          grid.set(i, j, t);
        }
        cout << "Curent char: " << t << endl;
      }
    }

    cout << endl << endl;
    char t = find_trace(0, 1);
    cout << "Curent char(-): " << t << endl;
  }

  bool is_found() { return is_done; }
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
  ifstream file(file_path);
  string input;
  uint64_t answer = 0;

  Grid grid;
  while (getline(file, input)) {
    grid.data.push_back(input);
  }

  MainBoard board;
  board.grid = grid;

  while (!board.is_done) {
    board.update_corners();
    // board.deduce();
    break;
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
  // cout << "Input: ";
  // partOne(my_path);

  // cout << endl;

  // cout << "=========PART 2=========" << endl;
  // cout << "Test: ";
  // partTwo(test_path);
  // cout << "Input: ";
  // partTwo(my_path);

  return 0;
};
