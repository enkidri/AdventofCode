#include <algorithm>
#include <chrono>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <list>
#include <map>
#include <string>
#include <vector>

using namespace std;

// Based off the hex coordinate system here
// https://www.redblobgames.com/grids/hexagons/
struct CubeCoord {
  int q;
  int r;
  int s;

  bool operator==(const CubeCoord &rhs) {
    return q == rhs.q && r == rhs.r && s == rhs.s;
  }

  CubeCoord &operator+=(const CubeCoord &rhs) {
    q += rhs.q;
    r += rhs.r;
    s += rhs.s;
    return *this;
  }

  CubeCoord operator+(const CubeCoord &rhs) {
    return {q + rhs.q, r + rhs.r, s + rhs.s};
  }
};

const map<string, CubeCoord> direction_map = {
    {"e", {1, 0, -1}}, {"se", {0, 1, -1}}, {"sw", {-1, 1, 0}},
    {"w", {-1, 0, 1}}, {"nw", {0, -1, 1}}, {"ne", {1, -1, 0}}};

std::ostream &operator<<(std::ostream &os, const CubeCoord &pos) {
  os << "Position{ q: " << pos.q << ", r: " << pos.r << ", s: " << pos.s
     << " }";
  return os;
}

list<CubeCoord> get_black_tiles(const string &file_path) {
  ifstream file(file_path);
  string input;

  list<CubeCoord> black_tiles;
  while (getline(file, input)) {
    string pattern;
    // Parse the movements
    CubeCoord pos{0, 0, 0};
    for (auto c : input) {
      pattern += c;
      if (direction_map.find(pattern) != direction_map.end()) {
        pos += direction_map.at(pattern);
        pattern = "";
      }
    }

    // Compute the resulting tile position to flip
    auto coord_it = find(black_tiles.begin(), black_tiles.end(), pos);
    if (coord_it != black_tiles.end()) {
      black_tiles.erase(coord_it);
    } else {
      black_tiles.push_back(pos);
    }
  }
  return black_tiles;
}

class TileAutomaton {
public:
  TileAutomaton(list<CubeCoord> &black_tiles) : black_tiles(black_tiles) {}

  void step() {}

  void start(int n) {
    for (int _; _ < n; n++) {
      step();
    }
  }

private:
  list<CubeCoord> black_tiles;
};

void partTwo(const string &file_path) {
  auto start = chrono::high_resolution_clock::now();
  uint64_t answer = 0;

  list<CubeCoord> black_tiles = get_black_tiles(file_path);

  auto end = chrono::high_resolution_clock::now();
  std::chrono::duration<double, std::milli> elapsed = end - start;
  cout << answer << " Time: " << fixed << setprecision(3) << elapsed.count()
       << " ms" << endl;
}

void partOne(const string &file_path) {
  auto start = chrono::high_resolution_clock::now();
  uint64_t answer = 0;

  answer = get_black_tiles(file_path).size();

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
