#include <chrono>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <queue>
#include <regex>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;
template <typename T>

void generateWithRepetition(const std::vector<T> &items, std::size_t k,
                            std::vector<T> &current,
                            std::vector<std::vector<T>> &results) {
  if (current.size() == k) {
    results.push_back(current);
    return;
  }

  for (const auto &item : items) {
    current.push_back(item);
    generateWithRepetition(items, k, current, results);
    current.pop_back();
  }
}

int button_press(int value, string button, bool part_two = false) {
  int old_value = value;
  int next_value = value;
  if (button.size() == 1) {
    string value_str = to_string(value);
    value_str += button;
    value = stoi(value_str);
  } else if (button[0] == '*') {
    value *= button[1] - '0';
  } else if (button[0] == '/') {
    value /= button[1] - '0';
  } else if (button.substr(1, 2) == "->") {
    string value_str = to_string(value);
    for (auto &c : value_str) {
      if (c == button[0]) {
        c = button[3];
      }
    }
    value = stoi(value_str);
  } else if (button == "oct") {
    ostringstream oss;
    oss << oct << value;
    value = stoi(oss.str());
  } else if (button == "bksp") {
    string value_str = to_string(value);
    value_str.pop_back();
    value = (value_str.size() > 0) ? stoi(value_str) : 0;
  } else {
    throw runtime_error("Instruction doesnt exist");
  }

  if (part_two) {
    next_value = (to_string(value).size() <= 4) ? value : old_value;
  } else {
    next_value = value;
  }
  return next_value;
}

int compute_value(const vector<string> &group) {
  int value = 0;
  for (const auto &instr : group) {
    value = button_press(value, instr);
  }
  return value;
}

void partTwo(const string &file_path) {
  auto start = chrono::high_resolution_clock::now();
  ifstream file(file_path);
  string input;
  uint64_t answer = 0;

  getline(file, input);
  regex pattern(R"(\[([^\]]+)\])");

  sregex_iterator it(input.begin(), input.end(), pattern);
  sregex_iterator it_end;

  vector<string> instr;
  for (; it != it_end; it++) {
    instr.push_back((*it)[1].str());
  }

  set<int> visited{0};
  queue<int> to_visit;
  to_visit.push(0);
  while (!to_visit.empty()) {
    int current = to_visit.front();
    to_visit.pop();

    for (const auto &button : instr) {
      int next_value = button_press(current, button, true);
      if (visited.find(next_value) == visited.end()) {
        to_visit.push(next_value);
        visited.insert(next_value);
      }
    }
  }

  answer = accumulate(visited.begin(), visited.end(), 0);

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
  regex pattern(R"(\[([^\]]+)\])");

  sregex_iterator it(input.begin(), input.end(), pattern);
  sregex_iterator it_end;

  vector<string> instr;
  for (; it != it_end; it++) {
    instr.push_back((*it)[1].str());
  }

  // generate out all permutations
  int k = 3;
  vector<vector<string>> instr_permut;
  vector<string> current;
  current.reserve(k);
  generateWithRepetition(instr, k, current, instr_permut);

  // count
  set<int> numbers;
  for (const auto &group : instr_permut) {
    int value = compute_value(group);
    numbers.insert(value);
  }

  answer = accumulate(numbers.begin(), numbers.end(), 0);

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
