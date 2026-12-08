#include <algorithm>
#include <cassert>
#include <chrono>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <queue>
#include <set>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

map<string, int> distance_map(string node,
                              const map<string, set<string>>& graph) {
  map<string, int> distance_map;
  distance_map[node] = 0;
  queue<string> to_visit;
  to_visit.push(node);
  while (!to_visit.empty()) {
    string current = to_visit.front();
    to_visit.pop();

    for (const auto& next : graph.at(current)) {
      if (distance_map.count(next) == 0) {
        distance_map[next] = distance_map[current] + 1;
        to_visit.push(next);
      }
    }
  }
  return distance_map;
}

std::vector<std::pair<int, int>> pointsAtManhattanDistance(int x0, int y0,
                                                           int D) {
  std::vector<std::pair<int, int>> result;

  for (int dx = -D; dx <= D; ++dx) {
    int dy = D - std::abs(dx);

    if (dy == 0) {
      result.emplace_back(x0 + dx, y0);
    } else {
      result.emplace_back(x0 + dx, y0 + dy);
      result.emplace_back(x0 + dx, y0 - dy);
    }
  }

  return result;
}

vector<pair<int, int>> manhattan_to_coordinates(const pair<int, int>& origin,
                                                int manhattan) {
  return {};
}

void partTwo(const string& file_path) {
  auto start = chrono::high_resolution_clock::now();
  ifstream file(file_path);
  string input;
  string answer;

  map<string, set<string>> graph;
  while (getline(file, input)) {
    string node1;
    string node2;
    bool get_key = true;
    for (int i = 0; i < input.size(); i++) {
      if (input[i] == '-') {
        get_key = false;
        continue;
      } else if (input[i] == ',') {
        graph[node1].insert(node2);
        graph[node2].insert(node1);
        node2.clear();
        continue;
      }

      if (get_key) {
        node1 += input[i];
      } else {
        node2 += input[i];
      }
    }
    graph[node1].insert(node2);
    graph[node2].insert(node1);
  }

  // find the corner of graph
  vector<string> corners;
  for (const auto& edge : graph) {
    if (edge.second.size() == 2) {
      corners.push_back(edge.first);
    }
  }

  assert(corners.size() == 4);

  // use the graph to compute the distance to each node that is not a corner
  auto d1 = distance_map(corners[0], graph);
  auto d2 = distance_map(corners[1], graph);
  auto d3 = distance_map(corners[2], graph);
  auto d4 = distance_map(corners[3], graph);

  string center = "0";
  for (auto it1 = d1.begin(), it2 = d2.begin(), it3 = d3.begin(),
            it4 = d4.begin();
       it1 != d1.end() && it2 != d2.end() && it3 != d3.end() && it4 != d4.end();
       ++it1, ++it2, ++it3, ++it4) {
    if ((it1->second == it2->second) && (it1->second) == (it3->second)) {
      center = it1->first;
    }
  }

  // assign the corner an initial orientation
  // Assume the following order: tl, tr, bl, br
  vector<pair<int, string>> assigned_corners;
  for (auto val : corners) {
    assigned_corners.push_back(pair{d1[val], val});
  }
  sort(assigned_corners.begin(), assigned_corners.end());
  int N = assigned_corners[1].first;
  cout << "Grid size: " << N << endl;

  // Reconstruct the grid

  answer = "0";

  auto end = chrono::high_resolution_clock::now();
  std::chrono::duration<double, std::milli> elapsed = end - start;
  cout << answer << " Time: " << fixed << setprecision(3) << elapsed.count()
       << " ms" << endl;
}

void partOne(const string& file_path) {
  auto start = chrono::high_resolution_clock::now();
  ifstream file(file_path);
  string input;
  string answer;

  map<string, set<string>> graph;
  while (getline(file, input)) {
    string node1;
    string node2;
    bool get_key = true;
    for (int i = 0; i < input.size(); i++) {
      if (input[i] == '-') {
        get_key = false;
        continue;
      } else if (input[i] == ',') {
        graph[node1].insert(node2);
        graph[node2].insert(node1);
        node2.clear();
        continue;
      }

      if (get_key) {
        node1 += input[i];
      } else {
        node2 += input[i];
      }
    }
    graph[node1].insert(node2);
    graph[node2].insert(node1);
  }

  // find the corner of graph
  vector<string> corners;
  for (const auto& edge : graph) {
    if (edge.second.size() == 2) {
      corners.push_back(edge.first);
    }
  }

  assert(corners.size() == 4);

  // use the graph to compute the distance to each node that is not a corner
  auto d1 = distance_map(corners[0], graph);
  auto d2 = distance_map(corners[1], graph);
  auto d3 = distance_map(corners[2], graph);
  auto d4 = distance_map(corners[3], graph);

  string center = "0";
  for (auto it1 = d1.begin(), it2 = d2.begin(), it3 = d3.begin(),
            it4 = d4.begin();
       it1 != d1.end() && it2 != d2.end() && it3 != d3.end() && it4 != d4.end();
       ++it1, ++it2, ++it3, ++it4) {
    if ((it1->second == it2->second) && (it1->second) == (it3->second)) {
      center = it1->first;
    }
  }

  answer = center;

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
  // cout << "Input: ";
  // partTwo(my_path);

  return 0;
};
