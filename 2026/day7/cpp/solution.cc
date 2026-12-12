#include <chrono>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <queue>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>
#include <z3++.h>

using namespace std;

struct Vec2D {
  float i = 0.0;
  float j = 0.0;

  auto operator<=>(const Vec2D &) const = default;

  constexpr Vec2D operator+(const Vec2D &other) const noexcept {
    return {i + other.i, j + other.j};
  }

  constexpr Vec2D operator-(const Vec2D &other) const noexcept {
    return {i - other.i, j - other.j};
  }

  constexpr Vec2D operator/(float scalar) const noexcept {
    return {i / scalar, j / scalar};
  }

  friend ostream &operator<<(ostream &os, const Vec2D &p) {
    return os << "(" << p.i << ", " << p.j << ")";
  }
};

struct Between {
  string a;
  string b;
};

struct From {
  string name;
  Vec2D offset;
};

vector<string> split(const string &input, char delimiter) {
  istringstream iss(input);
  vector<string> tokens;
  string token;
  while (getline(iss, token, delimiter)) {
    tokens.push_back(token);
  }

  return tokens;
}

void print(const unordered_map<string, Vec2D> &knowns) {
  for (auto val : knowns) {
    cout << "Value: " << val.first << " Vec:" << val.second << endl;
  }
}

void print(const unordered_map<string, vector<pair<string, Vec2D>>> &froms) {
  for (auto val : froms) {
    cout << "From: " << val.first << " ";
    for (auto ele : val.second) {
      cout << "to " << ele.first << " dt: " << ele.second;
    }
    cout << endl;
  }
}

void print(const unordered_map<string, pair<string, string>> &betweens) {
  for (auto val : betweens) {
    cout << val.first << " is between " << val.second.first << " and "
         << val.second.second << endl;
  }
}

struct PtVars {
  z3::expr x;
  z3::expr y;
};

static string strip_cr(const string &s) {
  if (!s.empty() && s.back() == '\r') {
    return s.substr(0, s.size() - 1);
  }
  return s;
}

void partTwo(const string &file_path) {
  auto start = chrono::high_resolution_clock::now();
  ifstream file(file_path);
  string input;
  string answer = "-";

  z3::context ctx;
  z3::solver solver(ctx);
  unordered_map<string, PtVars> vars;

  auto get_vars = [&](const string &name) -> PtVars {
    auto it = vars.find(name);
    if (it != vars.end()) {
      return it->second;
    }
    PtVars pt{ctx.real_const((name + "_x").c_str()),
              ctx.real_const((name + "_y").c_str())};
    vars.emplace(name, pt);
    return pt;
  };

  while (getline(file, input)) {
    string clean_line = strip_cr(input);
    if (clean_line.empty()) {
      continue;
    }

    vector<string> tokens = split(clean_line, ' ');
    int N = static_cast<int>(tokens.size());
    if (tokens.at(2) == "at") {
      vector<string> coord = split(tokens.back(), ',');
      PtVars pt = get_vars(tokens[0]);
      solver.add(pt.x == ctx.real_val(coord[0].c_str()));
      solver.add(pt.y == ctx.real_val(coord[1].c_str()));
    } else if (tokens[N - 2] == "from") {
      vector<string> coord = split(tokens[2], ',');

      string name = tokens.front();
      string reference = tokens.back();

      PtVars target = get_vars(name);
      PtVars ref = get_vars(reference);
      z3::expr dx = ctx.real_val(coord[0].c_str());
      z3::expr dy = ctx.real_val(coord[1].c_str());

      solver.add(target.x == ref.x + dx);
      solver.add(target.y == ref.y + dy);
    } else if (tokens[2] == "between") {
      string name = tokens.front();
      string a = tokens[3];
      string b = tokens[5];

      PtVars mid = get_vars(name);
      PtVars pt_a = get_vars(a);
      PtVars pt_b = get_vars(b);

      solver.add(2 * mid.x == pt_a.x + pt_b.x);
      solver.add(2 * mid.y == pt_a.y + pt_b.y);
    }
  }

  if (solver.check() == z3::sat) {
    z3::model model = solver.get_model();
    PtVars x_pt = get_vars("X");

    z3::expr x_eval = model.eval(x_pt.x, true);
    z3::expr y_eval = model.eval(x_pt.y, true);

    float fx = static_cast<float>(x_eval.numerator().get_numeral_int64()) /
               static_cast<float>(x_eval.denominator().get_numeral_int64());
    float fy = static_cast<float>(y_eval.numerator().get_numeral_int64()) /
               static_cast<float>(y_eval.denominator().get_numeral_int64());
    Vec2D result{fx, fy};
    ostringstream oss;
    oss << result;
    answer = oss.str();
  } else {
    answer = "UNSAT";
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
  string answer = "-";

  unordered_map<string, Vec2D> knowns;
  unordered_map<string, vector<pair<string, Vec2D>>> froms;
  unordered_map<string, pair<string, string>> betweens;
  while (getline(file, input)) {
    vector<string> tokens = split(input, ' ');
    int N = tokens.size();
    if (tokens.at(2) == "at") {
      vector<string> coord = split(tokens.back(), ',');
      knowns[tokens[0]] = Vec2D{static_cast<float>(stoi(coord[0])),
                                static_cast<float>(stoi(coord[1]))};
    } else if (tokens[N - 2] == "from") {
      vector<string> coord = split(tokens[2], ',');
      froms[tokens.back()].push_back(
          pair{tokens.front(), Vec2D{static_cast<float>(stoi(coord[0])),
                                     static_cast<float>(stoi(coord[1]))}});
    } else if (tokens[2] == "between") {
      betweens[tokens.front()] = pair{tokens[3], tokens[5]};
    }
  }

  while (knowns.find("SHOVEL") == knowns.end()) {
    // resolve the "froms"
    for (auto it = froms.begin(); it != froms.end();) {
      auto &[val, arr] = *it;

      auto it_knowns = knowns.find(val);
      if (it_knowns != knowns.end()) {
        for (auto &[to_val, dt] : arr) {
          knowns[to_val] = knowns.at(val) + dt;
        }
        it = froms.erase(it);
      } else {
        it++;
      }
    }

    // resolve the "betweens"
    for (auto it = betweens.begin(); it != betweens.end();) {
      string val = it->first;
      auto &[A, B] = it->second;
      if ((knowns.find(A) != knowns.end()) &&
          (knowns.find(B) != knowns.end())) {
        Vec2D dc = (knowns[A] - knowns[B]) / 2;
        knowns[val] = knowns[B] + dc;
        it = betweens.erase(it);
      } else {
        it++;
      }
    }
  }

  ostringstream oss;
  oss << knowns["SHOVEL"];
  answer = oss.str();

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
  cout << "Input: ";
  partTwo(my_path);

  return 0;
};
