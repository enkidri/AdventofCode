#include <cassert>
#include <chrono>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

bool is_ok_instr_set(const string &input, string pattern) {
  int N = input.size();
  int M = pattern.size();

  // check whether input_test and input are equal
  bool is_ok = true;
  for (int i = 0; i < N; i++) {
    if (input[i] == '?' && pattern[i % M] == '?') {
      continue;
    } else if (input[i] != '?' && pattern[i % M] == '?') {
      pattern[i % M] = input[i];
    } else if (pattern[i % M] != input[i] && input[i] != '?') {
      is_ok = false;
      break;
    }
  }
  // cout << "Pattern: " << pattern << " test: " << pattern << " is_ok: " <<
  // is_ok
  //      << endl;
  return is_ok;
}

int min_instr_length(const string &input) {
  int min_instr_length = input.size();
  for (int len = input.size(); len >= 1; len--) {
    string pattern = input.substr(0, len);
    // cout << pattern << endl;
    if (is_ok_instr_set(input, pattern)) {
      min_instr_length = len;
    }
  }
  return min_instr_length;
}

void partTwo(const string &file_path) {
  auto start = chrono::high_resolution_clock::now();
  ifstream file(file_path);
  string input;
  uint64_t answer = 0;

  string barcode;
  while (getline(file, input)) {
    barcode += input;
  }

  answer = min_instr_length(barcode);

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

  while (getline(file, input)) {
    answer += min_instr_length(input);
  }

  auto end = chrono::high_resolution_clock::now();
  std::chrono::duration<double, std::milli> elapsed = end - start;
  cout << answer << " Time: " << fixed << setprecision(3) << elapsed.count()
       << " ms" << endl;
}

int main() {
  string test_path = "test.txt";
  string test1_path = "test1.txt";
  string my_path = "input.txt";

  cout << "========PART 1========" << endl;
  cout << "Test: ";
  partOne(test_path);
  cout << "Input: ";
  partOne(my_path);

  cout << endl;

  cout << "=========PART 2=========" << endl;
  cout << "Test: ";
  partTwo(test1_path);
  cout << "Input: ";
  partTwo(my_path);

  return 0;
};
