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

  auto operator<=>(const Vec2D&) const = default;

  constexpr Vec2D operator+(const Vec2D& other) const noexcept {
    return {i + other.i, j + other.j};
  }

  constexpr Vec2D operator-(const Vec2D& other) const noexcept {
    return {i - other.i, j - other.j};
  }

  constexpr Vec2D operator/(int scalar) const noexcept {
    return {i / scalar, j / scalar};
  }

  friend ostream& operator<<(ostream& os, const Vec2D& p) {
    return os << "(" << p.i << ", " << p.j << ")";
  }
};

const unordered_map<char, vector<Vec2D>> traces{
    {'F', {{1, 0}, {0, 1}}},  {'7', {{1, 0}, {0, -1}}},
    {'L', {{-1, 0}, {0, 1}}}, {'J', {{-1, 0}, {0, -1}}},
    {'|', {{-1, 0}, {1, 0}}}, {'-', {{0, -1}, {0, 1}}}};

struct Grid {
  vector<string> data;
  bool is_done = false;

  char at(const Vec2D& idx) {
    int N = data.size();
    int M = data[0].size();
    if (idx.i >= N || idx.j >= M || idx.i < 0 || idx.j < 0) {
      return '#';
    }
    return data[idx.i][idx.j];
  }
};

struct MainBoard {
  Grid grid;
  bool is_done = false;

  char find_trace(int i, int j) {
    if (grid.at(Vec2D{i, j}) == '#') {
      return '0';
    }
    char trace = '0';
    vector<Vec2D> dirs{{0, 1}, {-1, 0}, {0, -1}, {1, 0}};
    for (const auto& dir : dirs) {
    }

    return trace;
  }

  void update() {
    int N = grid.data.size();
    int M = grid.data[0].size();
    for (int i = 0; i < N; i++) {
      for (int j = 0; j < M; j++) {
      }
    }
  }

  bool is_found() { return is_done; }
};

void partTwo(const string& file_path) {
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

void partOne(const string& file_path) {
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
    board.update();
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
