#include <chrono>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <set>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

vector<string> split(const string &input, char delimiter) {
  istringstream iss(input);
  vector<string> tokens;
  string token;
  while (getline(iss, token, delimiter)) {
    tokens.push_back(token);
  }

  return tokens;
}

struct Solver {
  vector<string> instructions;
  int64_t acc = 0;

  using Range = pair<int64_t, int64_t>;

  int64_t execute(int64_t acc, const string &a, const string &b, char op) {
    int64_t av = (a == "acc") ? acc : stoll(a);
    int64_t bv = (b == "acc") ? acc : stoll(b);
    if (op == '+') {
      acc = av + bv;
    } else if (op == '-') {
      acc = av - bv;
    } else {
      throw std::runtime_error(&"No valid operation: "[op]);
    }
    return acc;
  }

  Range resolve(Range range, const string &a, const string &b, char op) {
    Range next;
    int64_t x = (a == "acc") ? stoll(b) : stoll(a);
    if (op == '+') {
      next.first = range.first - x;
      next.second = range.second - x;
    } else if (op == '-' && a == "acc") {
      next.first = range.first + x;
      next.second = range.second + x;
    } else if (op == '-' && b == "acc") {
      next.first = x - range.first;
      next.second = x - range.second;
    } else {
      throw std::runtime_error(&"No valid operation: "[op]);
    }
    return next;
  }

  bool is_ok(int64_t acc, char comp, int64_t value) {
    if (comp == '<') {
      return acc < value;
    } else if (comp == '>') {
      return acc > value;
    } else {
      throw std::runtime_error("No valid operation: " + to_string(comp));
    }
  }

  int64_t update(int64_t acc, const vector<string> &tokens) {
    char op = tokens.at(3).at(0);
    string a = tokens.at(2);
    string b = tokens.at(4);
    if (tokens.size() > 5 && tokens.size() <= 9) {
      char comp = tokens.at(7).at(0);
      int64_t rhs = stoll(tokens.at(8));
      if (!is_ok(acc, comp, rhs)) {
        return acc;
      }
    }

    return execute(acc, a, b, op);
  }

  int64_t solve(int64_t start) {
    acc = start;
    for (const string &instr : instructions) {
      vector<string> tokens = split(instr, ' ');
      acc = update(acc, tokens);
    }
    return acc;
  }

  int64_t solve_ranges(int64_t start) {
    vector<Range> ranges = {{2026, 2026}};
    for (auto it = instructions.rbegin(); it != instructions.rend(); ++it) {
      vector<Range> next_range;

      for (auto range : ranges) {
        vector<string> tokens = split(*it, ' ');
        char op = tokens.at(3).at(0);
        string a = tokens.at(2);
        string b = tokens.at(4);
        Range r;
        if (tokens.size() <= 5) {
          r = resolve(range, a, b, op);
        } else {
          char comp = tokens.at(7).at(0);
          int64_t rhs = stoll(tokens.at(8));
          r = {};
        }
      }
    }
    return 0;
  }
};

void partTwo(const string &file_path) {
  auto start = chrono::high_resolution_clock::now();
  ifstream file(file_path);
  string input;
  uint64_t answer = 0;

  Solver solve;
  while (getline(file, input)) {
    solve.instructions.push_back(input);
  }

  answer = solve.solve_ranges(2026);
  // solve.print_locations();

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

  Solver solve;
  while (getline(file, input)) {
    solve.instructions.push_back(input);
  }

  answer = solve.solve(2026);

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
