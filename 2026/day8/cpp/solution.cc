#include <chrono>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <tuple>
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

tuple<string, uint64_t, int> parse(const string &file_path) {
  ifstream file(file_path);
  string input;

  string seed;
  int start;
  int length;

  // parse the seed
  getline(file, input);
  vector<string> tokens = split(input, ' ');
  seed = tokens.back();

  // parse the start
  getline(file, input);
  tokens = split(input, ' ');
  start = stoi(tokens.back());

  // parse the length
  getline(file, input);
  tokens = split(input, ' ');
  length = stoi(tokens.back());

  return {seed, start, length};
}

string solve(const string &seed, int start, int length) {
  int target_length = start + length;
  string current = seed;
  for (int step = 1; current.size() < target_length; step++) {
    string_view substr = string_view(current).substr(step - 1, step);
    current.append(substr.rbegin(), substr.rend());
  }

  return current.substr(start - 1, length);
}

uint64_t arithmetic_sum(uint64_t step) { return step * (step + 1) / 2; }

uint64_t find_step(uint64_t seed_size, uint64_t idx) {
  // idx is 1 indexed
  uint64_t offset = idx - seed_size;
  long double a = 1.0L;
  long double b = 1.0L;
  long double c = -2.0L * static_cast<long double>(offset);
  long double step = (-b + sqrt(pow(b, 2) - 4 * a * c)) / (2 * a);
  uint64_t k = static_cast<uint64_t>(step);
  while (k > 0 && arithmetic_sum(k - 1) >= offset) {
    --k;
  }
  while (arithmetic_sum(k) < offset) {
    ++k;
  }

  return k;
}

char back_track(const string &seed, uint64_t idx) {
  int N = seed.size();

  uint64_t current_idx = idx;
  while (current_idx > seed.size()) {
    uint64_t current_step = find_step(N, current_idx);
    uint64_t start = arithmetic_sum(current_step) + N - current_step + 1;
    uint64_t previous = current_step;
    int64_t dstep = current_idx - start;
    current_idx = previous + (current_step - 1) - dstep;
    current_step--;
  }

  return seed.at(current_idx - 1);
}

string solve_fast(const string &seed, uint64_t start, uint64_t length) {
  string ans = "";
  for (uint64_t val = start; val < start + length; val++) {
    ans += back_track(seed, val);
  }
  return ans;
}

void partTwo(const string &file_path) {
  auto start = chrono::high_resolution_clock::now();
  string answer = "-";

  uint64_t forgotten_add = 100000000000000;
  auto [seed, pass_start, pass_length] = parse(file_path);
  pass_start += forgotten_add;

  answer = solve_fast(seed, pass_start, pass_length);

  auto end = chrono::high_resolution_clock::now();
  std::chrono::duration<double, std::milli> elapsed = end - start;
  cout << answer << " Time: " << fixed << setprecision(3) << elapsed.count()
       << " ms" << endl;
}

void partOne(const string &file_path) {
  auto start = chrono::high_resolution_clock::now();
  string answer = "-";

  auto [seed, pass_start, pass_length] = parse(file_path);

  // solve
  answer = solve(seed, pass_start, pass_length);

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
