#include "day_6.hpp"
#include <iostream>
#include <set>
#include <string>
#include <unordered_map>
#include <fstream>
#include <utility>
#include <vector>
using namespace std;

namespace day_6 {

using Graph = unordered_map<int, set<int>>;

unordered_map<int, set<int>> parse_input() {
	string file_name = "inputs/day_6.txt";
	ifstream input(file_name);

	vector<string> lines = {};
	string line;
	while(getline(input, line)) {
		lines.push_back(line);
	}

	input.close();

	unordered_map<int, set<int>> lights = {};

	// parse keys and adjacency line by line
	for (string line : lines) {
		int i_dash = line.find('-');
		int key = atoi(line.substr(0, i_dash).data());

		vector<int> vals = {};
		int prev_pos = i_dash;
		int pos = line.find(",", i_dash);
		while(pos != string::npos) {
			vals.push_back(atoi(line.substr(prev_pos + 1, pos - prev_pos - 1).data()));
			prev_pos = pos;
			pos = line.find(",", prev_pos + 1);
		}

		vals.push_back(atoi(line.substr(prev_pos + 1).data()));

		// if key exists, add vertices to adjacency list
		set<int> &neighbors = lights[key];
		for (int v : vals) {
			neighbors.insert(v);
		}
		// also add key to each of the neighbors adjacency lists
		for (int v : vals) {
			set<int> &other_neighbors = lights[v];
			other_neighbors.insert(key);
		}
	}
	
	return lights;
}

// finds shortest distance from given node to the edge of the graph
int bfs_child(unordered_map<int, set<int>> lights, int start) {
	vector<pair<int, int>> next = {};
	set<int> seen = {};
	next.insert(next.begin(), make_pair(start, 0));
	while (next.size() != 0) {
		pair<int, int> cur = next.back();
		next.pop_back();
		if (seen.count(cur.first)) {
			continue;
		}
		seen.insert(cur.first);
		if (lights[cur.first].size() == 3) {
			// we have found an edge
			return cur.second;
		}
		for (int child : lights[cur.first]) {
			next.insert(next.begin(), {child, cur.second + 1});
		}
	}

	return 0;
}

void day_6_1() {
	unordered_map<int, set<int>> lights = parse_input();
	cout << lights.size() << " nodes" << endl;
	int i = 1;
	for (auto &pair : lights) {
		cout << "\rnode: " << i;
		if (pair.second.size() != 4) {
			continue;
		}
		vector<int> distances = {};
		for (int n : pair.second) {
			distances.push_back(bfs_child(lights, n));
		}
		if (distances[0] == distances[1] &&
			distances[0] == distances[2] && 
			distances[0] == distances[3]) {
			cout << endl << pair.first << endl;
			return;
		}
		i++;
	}
}

// corner ordering
// 4 ----- 3
// |       |
// |       |
// |       |
// 1-------2


void print_graph_dimensions(Graph graph, int start) {
	vector<pair<int, int>> next = {};
	set<int> seen = {};
	next.insert(next.begin(), make_pair(start, 0));
	cout << "starting at " << start << endl;
	while (next.size() != 0) {
		pair<int, int> cur = next.back();
		next.pop_back();
		if (seen.count(cur.first)) {
			continue;
		}
		seen.insert(cur.first);
		if (graph[cur.first].size() == 2) {
			// we have found an edge
			cout << cur.first << ": " << cur.second << endl;
		}
		for (int child : graph[cur.first]) {
			next.insert(next.begin(), {child, cur.second + 1});
		}
	}
}

using PointList = vector<pair<int, int>>;

int steps_to_point(Graph graph, int start, int target) {
	vector<pair<int, int>> next = {};
	set<int> seen = {};
	next.insert(next.begin(), make_pair(start, 0));
	while (next.size() != 0) {
		pair<int, int> cur = next.back();
		next.pop_back();
		if (seen.count(cur.first)) {
			continue;
		}
		seen.insert(cur.first);
		if (cur.first == target) {
			return cur.second;
		}
		for (int child : graph[cur.first]) {
			next.insert(next.begin(), {child, cur.second + 1});
		}
	}
	return -99999999;
}

PointList points_at_distance_from_reference(int start_x, int start_y, int distance) {
	PointList pl = {};

	for(int i = 0; i <= distance; i++) {
		pl.push_back({start_x + i, start_y + distance - i});
		pl.push_back({start_x - i, start_y + distance - i});
		pl.push_back({start_x + i, start_y - distance + i});
		pl.push_back({start_x - i, start_y - distance + i});
	}

	return pl;
}

int distance_to_closest_edge(Graph graph, int start) {
	vector<pair<int, int>> next = {};
	set<int> seen = {};
	next.insert(next.begin(), make_pair(start, 0));
	while (next.size() != 0) {
		pair<int, int> cur = next.back();
		next.pop_back();
		if (seen.count(cur.first)) {
			continue;
		}
		seen.insert(cur.first);
		if (graph[cur.first].size() == 3) {
			return cur.second;
		}
		for (int child : graph[cur.first]) {
			next.insert(next.begin(), {child, cur.second + 1});
		}
	}
	return -99999999;
}

// there was a good amount of work done on paper for this as well
void day_6_2() {
	unordered_map<int, set<int>> lights = parse_input();
	int target = 2026;
	vector<int> start_point_ids = {1, 2, 3, 123};
	PointList start_points = {{47, 30}, {29, 59}, {56, 35}, {20, 26}};

	int d_1_edge = distance_to_closest_edge(lights, 1);
	//cout << d_1_edge << endl;

	/*
	vector<int> corners = {};
	for (auto p : lights) {
		if (p.second.size() == 2) {
			corners.push_back(p.first);
		}
	}

	for (int c : corners) {
		for (int p : start_point_ids) {
			int distance = steps_to_point(lights, c, p);
			cout << c << " to " << p << ": " << distance << endl;
		}
	}
	*/


	vector<int> distances = {};
	for (int p : start_point_ids) {
		distances.push_back(steps_to_point(lights, p, target));
	}

	PointList first = points_at_distance_from_reference(start_points[0].first, start_points[0].second, distances[0]);
	PointList second = points_at_distance_from_reference(start_points[1].first, start_points[1].second, distances[1]);
	PointList third = points_at_distance_from_reference(start_points[2].first, start_points[2].second, distances[2]);
	PointList fourth = points_at_distance_from_reference(start_points[3].first, start_points[3].second, distances[3]);

	PointList working_list = {};
	for (auto& cur : second) {
		bool found = false;
		for (auto& w : first) {
			if (w.first == cur.first && w.second == cur.second) {
				found = true;
			}
		}
		if (found) {
			working_list.push_back(cur);
		}
	}

	PointList results = {};
	for (auto& cur : third) {
		bool found = false;
		for (auto& w : working_list) {
			if (w.first == cur.first && w.second == cur.second) {
				results.push_back(cur);
			}
		}
	}

	working_list = results;
	results = {};
	for (auto& cur : fourth) {
		bool found = false;
		for (auto& w : working_list) {
			if (w.first == cur.first && w.second == cur.second) {
				results.push_back(cur);
			}
		}
	}



	for (auto result : results) {
		cout << "(" << result.first << ", " << result.second << ")" << endl;
	}
}

}
