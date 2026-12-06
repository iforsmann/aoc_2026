#include "day_3.hpp"
#include <string>
#include <vector>
#include <fstream>
#include <iostream>
using namespace std;

namespace day_3 {

vector<vector<int>> parse_input() {
	string file_name = "inputs/day_3.txt";
	ifstream input(file_name);

	vector<vector<int>> map = {};

	string line;
	while(getline(input, line)) {
		vector<int> row = {};
		for (char c : line) {
			if (c == '.') {
				row.push_back(0);
			} else {
				row.push_back(1);
			}
		}
		map.push_back(row);
	}

	input.close();

	return map;
}

int num_squares_from_point(vector<vector<int>> map, int row, int col) {
	int num_squares = 0;
	for (int i = 1; i + col < map[row].size() && i + row < map.size(); i++) { // i will extend right and down, both bounds need to be checked
		if (map[row][col + i] && map[row + i][col] && map[row + i][col + i])	{
			num_squares++;
		}
	}
	return num_squares;
}

void day_3_1() {
	vector<vector<int>> map = parse_input();

	int total = 0;

	for (int row = 0; row < map.size(); row++) {
		for (int col = 0; col < map[row].size(); col++) {
			if (map[row][col]) {
				total += num_squares_from_point(map, row, col);
			}
		}
	}

	cout << total << '\n';
}

void day_3_2() {
	vector<vector<int>> map = parse_input();

	int total = 0;
	// 	for each tree
	// 		assume this is the leftmost point on the square
	// 		for each other tree that is to the right and at least even
	// 			find dy and dx
	// 			check other 2 potential squares
	for (int left_row = 0; left_row < map.size(); left_row++) {
		for (int left_col = 0; left_col < map[left_row].size(); left_col++) {

			if (map[left_row][left_col]) {
				// found left point, start searching for top points
				for (int right_row = 0; right_row <= left_row; right_row++) {
					for (int right_col = left_col + 1; right_col < map[left_row].size(); right_col++) {
						if (map[right_row][right_col]) {
							// found right point
							int dx = right_col - left_col;
							int dy = right_row - left_row;

							int first_test_row = left_row + dy - dx;
							int first_test_col = left_col + dy + dx;
							int second_test_row = left_row - dx;
							int second_test_col = left_col + dy;

							if (first_test_row < 0 || first_test_row >= map.size() ||
								first_test_col < 0 || first_test_col >= map[0].size() ||
								second_test_row < 0 || first_test_row >= map.size() ||
								second_test_col < 0 || first_test_col >= map[0].size()) {
								continue;
							}

							if (map[left_row + dy - dx][left_col + dy + dx] && map[left_row - dx][left_col + dy]) {
								total++;
							}

						}
					}
				}
			}

		}
	}
	cout << total << '\n';
}

}
