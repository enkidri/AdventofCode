#include <chrono>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

int get_distance(int i, int j, int N) {
  int distance;
  if (i < j) {
    distance = j - i;
  } else if (i >= j) {
    distance = j + N - i;
  }
  return distance;
}

void partTwo(const string &file_path) {
  auto start = chrono::high_resolution_clock::now();
  ifstream file(file_path);
  string input;
  uint64_t answer = 0;

  unordered_map<char, int> waypoints{{'r', 0}, {'o', 1}, {'y', 2},
                                     {'g', 3}, {'b', 4}, {'v', 5}};
  unordered_map<int, int> waypoint_count;
  vector<int> iter_order{0, 5, 4, 3, 2, 1};
  getline(file, input);
  for (char c : input) {
    waypoint_count[waypoints[c]]++;
  }
  vector<int> ordered_instructions;
  for (auto val : iter_order) {
    if (waypoint_count[val] > 0) {
      ordered_instructions.push_back(val);
    }
  }

  int total_distance = 0;
  for (int i = 0; i < ordered_instructions.size(); i++) {
    int distance = get_distance(ordered_instructions[i],
                                ordered_instructions[i], waypoints.size());
    total_distance += (waypoint_count[ordered_instructions[i]] - 1) * distance;
    if (i + 1 < ordered_instructions.size()) {
      total_distance +=
          get_distance(ordered_instructions[i], ordered_instructions[i + 1],
                       waypoints.size());
    }
  }
  total_distance += get_distance(ordered_instructions[0],
                                 ordered_instructions[0], waypoints.size());

  answer = total_distance;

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

  getline(file, input);
  unordered_map<char, int> waypoints{{'r', 0}, {'o', 1}, {'y', 2},
                                     {'g', 3}, {'b', 4}, {'v', 5}};
  int current_idx = 0;
  int total_distance = 0;
  for (char c : input) {
    int distance;
    if (current_idx < waypoints[c]) {
      distance = waypoints[c] - current_idx;
    } else if (current_idx >= waypoints[c]) {
      distance = waypoints[c] + waypoints.size() - current_idx;
    }
    total_distance += distance;
    current_idx = waypoints[c];
  }

  answer = total_distance;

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
  string my_path = "input.txt";

  cout << "========PART 1========" << endl;
  cout << "Test: ";
  partOne(test1_path);
  partOne(test2_path);
  partOne(test3_path);
  partOne(test4_path);
  cout << "Input: ";
  partOne(my_path);

  cout << endl;

  cout << "=========PART 2=========" << endl;
  cout << "Test: ";
  partTwo(test5_path);
  partTwo(test6_path);
  partTwo(test7_path);
  partTwo(test8_path);
  cout << "Input: ";
  partTwo(my_path);

  return 0;
};
