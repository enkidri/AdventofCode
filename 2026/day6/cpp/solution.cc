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
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

map<string, int> distance_map(string node,
                              const map<string, set<string>> &graph) {
  map<string, int> distance_map;
  distance_map[node] = 0;
  queue<string> to_visit;
  to_visit.push(node);
  while (!to_visit.empty()) {
    string current = to_visit.front();
    to_visit.pop();

    for (const auto &next : graph.at(current)) {
      if (distance_map.count(next) == 0) {
        distance_map[next] = distance_map[current] + 1;
        to_visit.push(next);
      }
    }
  }
  return distance_map;
}

set<pair<int, int>> manhattan_to_coordinates(const pair<int, int> &origin,
                                             int D) {
  auto [x0, y0] = origin;
  set<pair<int, int>> result;

  for (int dx = -D; dx <= D; ++dx) {
    int dy = D - std::abs(dx);

    if (dy == 0) {
      result.insert(pair{x0 + dx, y0});
    } else {
      result.insert(pair{x0 + dx, y0 + dy});
      result.insert(pair{x0 + dx, y0 - dy});
    }
  }

  return result;
}

map<string, pair<int, int>>
translate(const map<string, pair<int, int>> &grid,
          const unordered_map<string, pair<int, int>> &special) {
  pair<int, int> dt = {special.at("1").first - grid.at("1").first,
                       special.at("1").second - grid.at("1").second};
  // cout << "dt: (" << dt.first << " ," << dt.second << ")" << endl;
  map<string, pair<int, int>> new_grid;
  for (const auto &[id, coord] : grid) {
    new_grid[id] = {coord.first + dt.first, coord.second + dt.second};
  }
  return new_grid;
}

map<string, pair<int, int>> rotate(const map<string, pair<int, int>> &grid,
                                   int num_rot) {
  map<string, pair<int, int>> new_grid;
  for (auto [id, coord] : grid) {
    new_grid[id] = coord;
    for (int rot = 0; rot < num_rot; rot++) {
      new_grid[id].first = -coord.second;
      new_grid[id].second = coord.first;
    }
  }
  return new_grid;
}

map<string, pair<int, int>> flip(const map<string, pair<int, int>> &grid) {
  map<string, pair<int, int>> new_grid;
  for (auto [id, coord] : grid) {
    new_grid[id].first = coord.second;
    new_grid[id].second = coord.first;
  }
  return new_grid;
}

bool grid_match(const map<string, pair<int, int>> &grid,
                const unordered_map<string, pair<int, int>> &special) {
  return grid.at("1") == special.at("1") && grid.at("2") == special.at("2") &&
         grid.at("3") == special.at("3");
}

void print_grid(const map<string, pair<int, int>> &grid) {
  for (auto [id, coord] : grid) {
    cout << "ID: " << id << " Coord: (" << coord.first << " ," << coord.second
         << ")" << endl;
  }
}

void partTwo(const string &file_path, bool test) {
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
  for (const auto &edge : graph) {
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

  assert(center != "0");

  // Creating corner map
  unordered_map<string, map<string, int>> corner_map{
      {corners[0], d1}, {corners[1], d2}, {corners[2], d3}, {corners[3], d4}};

  // assign the corner an initial orientation
  // Assume the following order: tl, tr, bl, br
  vector<pair<int, string>> assigned_corners;
  for (auto val : corners) {
    assigned_corners.push_back(pair{d1[val], val});
  }
  sort(assigned_corners.begin(), assigned_corners.end());
  int n = assigned_corners[1].first;
  vector<pair<int, int>> corner_coordinates{{0, 0}, {n, 0}, {0, n}, {n, n}};

  // Reconstruct the grid and find coordinates of ID1, ID2, ID3 relative the
  // center
  vector<string> id_to_find;
  if (test) {
    id_to_find = {"1", "2", "3", center, "7"};
  } else {
    id_to_find = {"1", "2", "3", "2026"};
  }
  // vector<string> id_to_find{"1"};
  map<string, pair<int, int>> id_to_coord;
  for (string val : id_to_find) {
    set<pair<int, int>> coords_current = manhattan_to_coordinates(
        corner_coordinates[0], corner_map[assigned_corners[0].second].at(val));
    for (int i = 1; i < corner_coordinates.size(); i++) {
      set<pair<int, int>> coords_corner = manhattan_to_coordinates(
          corner_coordinates[i],
          corner_map[assigned_corners[i].second].at(val));
      set<pair<int, int>> results;
      set_intersection(coords_current.begin(), coords_current.end(),
                       coords_corner.begin(), coords_corner.end(),
                       inserter(results, results.begin()));
      if (results.size() == 1) {
        id_to_coord[val] = *results.begin();
        break;
      } else {
        coords_current = results;
      }
    }
  }

  // Assign the coordinates the test coordinates
  unordered_map<string, pair<int, int>> special_coord;
  if (test) {
    special_coord.insert({{"1", {11, 20}}, {"2", {10, 22}}, {"3", {12, 20}}});
  } else {
    special_coord.insert({{"1", {47, 30}}, {"2", {29, 59}}, {"3", {56, 35}}});
  }

  // align the grid
  map<string, pair<int, int>> grid_aligned = id_to_coord;
  bool is_finished = false;
  for (int flip_bool = 0; flip_bool < 2; flip_bool++) {
    for (int rot = 0; rot < 4; rot++) {
      grid_aligned = rotate(grid_aligned, rot);

      grid_aligned = translate(grid_aligned, special_coord);
      if (grid_match(grid_aligned, special_coord)) {
        print_grid(grid_aligned);
        is_finished = true;
        break;
      }
    }
    if (is_finished) {
      break;
    }
    grid_aligned = flip(grid_aligned);
  }

  if (test) {
    answer = "ID 7 ends up in (" + to_string(grid_aligned["7"].first) + ", " +
             to_string(grid_aligned["7"].second) + ")\n";
  } else {
    answer = "(" + to_string(grid_aligned["2026"].first) + " ," +
             to_string(grid_aligned["2026"].second) + ")";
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
  for (const auto &edge : graph) {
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
  partTwo(test_path, true);
  cout << "Input: ";
  partTwo(my_path, false);

  return 0;
};
