#include "day_1.hpp"
#include <cstdlib>
#include <fstream>
#include <string>
#include <vector>
#include <iostream>
using namespace std;

namespace day_1 {

vector<int> parse_input_1() {
	string file_name = "inputs/day_1_1.txt";
	ifstream input(file_name);

	vector<int> ids{};
	string line;
	while(getline(input, line)) {
		ids.push_back(atoi(line.data()));
	}

	input.close();
	return ids;
}

void day_1_1() {
	vector<int> ids = parse_input_1();
	
	// get frequencies
	int table[1000] = {};
	for (int n : ids) {
		table[n]++;
	}
	
	// get max element 3 times
	int total = 1;
	for (int loop = 0; loop < 3; loop++) {
		int max = 0;
		int imax = -1;
		for(int i = 0; i < 1000; i++) {
			if (table[i] > max) {
				max = table[i];
				imax = i;
			}
		}
		total *= imax;
		table[imax] = 0;
	}
	cout << total << endl;
}

void day_1_2() {
	vector<int> ids = parse_input_1();

	// get frequencies
	int table[1000] = {};
	for (int n : ids) {
		table[n]++;
	}

	// get min element 3 times
	int total = 1;
	for (int i = 0; i < 3; i++) {
		int min = 1000;
		int imin = -1;
		for (int id = 0; id < 1000; id++) {
			if (table[id] > 0 && table[id] < min) {
				min = table[id];
				imin = id;
			}
		}
		total *= imin;
		table[imin] = 0;
	}
	cout << total << endl;
}

}
