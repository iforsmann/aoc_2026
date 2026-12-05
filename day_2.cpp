#include "day_2.hpp"
#include <fstream>
#include <string>
#include <unordered_map>
#include <vector>
#include <iostream>
using namespace std;

namespace day_2 {

string parse_input() {
	string file_name = "inputs/day_2.txt";
	ifstream input(file_name);

	string line;
	getline(input, line);

	input.close();
	return line;
}


// roygbv
// 012345

vector<int> translate_route(string input) {
	vector<int> route = {};

	unordered_map<char, int> map = {
		{'r', 0},
		{'o', 1},
		{'y', 2},
		{'g', 3},
		{'b', 4},
		{'v', 5},
	};

	for (char c : input) {
		route.push_back(map[c]);
	}

	return route;
}

int path_length(vector<int> path) {
	int total = 0;
	int cur = 0;

	for (int i = 0; i < path.size(); i++) {
		int next = path[i];
		int diff = (next - cur) <= 0 ? next - cur + 6 : next - cur;
		total += diff;
		cur = next;
	}
	return total;
}

void day_2_1() {
	string input = parse_input();
	vector<int> prog = translate_route(input);

	int total = path_length(prog);
	cout << total << '\n';
}

void day_2_2() {
	string input = parse_input();
	vector<int> prog = translate_route(input);

	// get frequencies for each color
	int freqs[6] = {};
	for (int n : prog) {
		freqs[n] += 1;
	}

	// sort route in 054321 order
	int cur = 0;
	for(int i = 6; i > 0; i--) {
		int color = i % 6;
		for (int count = 0; count < freqs[color]; count++) {
			prog[cur] = color;
			cur += 1;
		}
	}

	// same path length as part one
	int total = path_length(prog);
	cout << total << '\n';
}

}
