#include <algorithm>
#include <chrono>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <set>
#include <string>
#include <vector>

using namespace std;

using Point = pair<int, int>;

bool is_square(const Point &current, int length, const set<Point> &trees) {
  Point tl{current};
  Point tr{current.first, current.second + length};
  Point bl{current.first + length, current.second};
  Point br{current.first + length, current.second + length};
  return (trees.find(tl) != trees.end()) && (trees.find(tr) != trees.end()) &&
         (trees.find(bl) != trees.end()) && (trees.find(br) != trees.end());
}

int num_rotated_squares(const Point &tl, int max_radius,
                        const set<Point> &trees) {
  if (trees.find(tl) == trees.end()) {
    return 0;
  }

  int num_rotated_squares = 0;
  for (int di = 1; di <= max_radius; di++) {
    for (int dj = 1; dj <= max_radius; dj++) {
      // int current_radius = dj;
      Point tr{tl.first + di, tl.second + dj};
      Point br{tl.first + dj + di, tl.second + dj - di};
      Point bl{tl.first + dj, tl.second - di};
      num_rotated_squares += (trees.find(tr) != trees.end()) &&
                             (trees.find(bl) != trees.end()) &&
                             (trees.find(br) != trees.end());
    }
  }

  return num_rotated_squares;
}

int get_square_radius(const Point &center, int N, int M) {
  return min(
      {N - center.first, M - center.second, center.first, center.second});
}

void partTwo(const string &file_path) {
  auto start = chrono::high_resolution_clock::now();
  ifstream file(file_path);
  string input;
  uint64_t answer = 0;

  set<Point> trees;
  int N;
  int i = 0;
  while (getline(file, input)) {
    for (int j = 0; j < input.size(); j++) {
      if (input[j] == '#') {
        trees.insert({i, j});
      }
    }
    i++;
    N = input.size();
  }
  int M = i;

  int num_squares = 0;
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < M; j++) {
      int max_square_len = N - i;
      for (int length = 1; length < max_square_len; length++) {
        num_squares += (is_square(Point{i, j}, length, trees)) ? 1 : 0;
      }
      num_squares += num_rotated_squares(Point{i, j}, max_square_len, trees);
    }
  }

  answer = num_squares;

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

  set<Point> trees;
  int N;
  int i = 0;
  while (getline(file, input)) {
    for (int j = 0; j < input.size(); j++) {
      if (input[j] == '#') {
        trees.insert({i, j});
      }
    }
    i++;
    N = input.size();
  }
  int M = i;

  int num_squares = 0;
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < M; j++) {
      int max_square_len = N - i;
      for (int length = 1; length < max_square_len; length++) {
        num_squares += (is_square(Point{i, j}, length, trees)) ? 1 : 0;
      }
    }
  }

  answer = num_squares;

  auto end = chrono::high_resolution_clock::now();
  std::chrono::duration<double, std::milli> elapsed = end - start;
  cout << answer << " Time: " << fixed << setprecision(3) << elapsed.count()
       << " ms" << endl;
}

int main() {
  string test1_path = "test1.txt";
  string test2_path = "test2.txt";
  string test3_path = "test3.txt";
  string test4_path = "test4.txt";
  string test5_path = "test5.txt";
  string test6_path = "test6.txt";
  string test7_path = "test7.txt";
  string test8_path = "test8.txt";
  string test9_path = "test9.txt";
  string test10_path = "test10.txt";
  string test11_path = "test11.txt";
  string test12_path = "test12.txt";
  string test13_path = "test13.txt";
  string test14_path = "test14.txt";
  string test15_path = "test15.txt";
  string test16_path = "test16.txt";
  string test17_path = "test17.txt";
  string test18_path = "test18.txt";
  string my_path = "input.txt";

  // cout << "========PART 1========" << endl;
  // cout << "Test: ";
  // partOne(test1_path);
  // partOne(test2_path);
  // partOne(test3_path);
  // partOne(test4_path);
  // cout << endl;
  // partOne(test5_path);
  // partOne(test6_path);
  // partOne(test7_path);
  // partOne(test8_path);
  // cout << endl;
  // partOne(test9_path);
  // partOne(test10_path);
  // cout << endl << "Input: ";
  // partOne(my_path);
  //
  // cout << endl;

  cout << "=========PART 2=========" << endl;
  cout << "Test: ";
  partTwo(test1_path);
  partTwo(test11_path);
  partTwo(test12_path);
  partTwo(test13_path);
  cout << endl;
  partTwo(test14_path);
  partTwo(test15_path);
  cout << endl;
  partTwo(test16_path);
  cout << endl;
  partTwo(test17_path);
  cout << "Input: ";
  partTwo(my_path);

  return 0;
};
