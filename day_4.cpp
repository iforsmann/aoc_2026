#include "day_4.hpp"
#include <iostream>
#include <string>
#include <fstream>
#include <vector>
using namespace std;

namespace day_4 {

vector<string> parse_input() {
	string file_name = "inputs/day_4.txt";
	ifstream input(file_name);

	vector<string> codes = {};
	string line;
	while(getline(input, line)) {
		codes.push_back(line);
	}

	input.close();
	return codes;
}

// generate all permutations of roygbv up to max_length length ordered shortest to longest
vector<string> get_all_perms(int max_length) {

	vector<char> decoder = {'r', 'o', 'y', 'g', 'b', 'v'};
	vector<string> perms = {"r", "o", "y", "g", "b", "v"};

	int cur_length = 2;
	while (cur_length <= max_length) {
		vector<string> new_perms = {};
		for (string perm : perms) {
			if (perm.length() != cur_length - 1) {
				continue;
			}
			for(char c : decoder) {
				string new_perm = perm;
				new_perm.push_back(c);
				new_perms.push_back(new_perm);
			}
		}
		perms.insert(perms.end(), new_perms.begin(), new_perms.end());
		cur_length++;
	}

	return perms;
}

// roygbv
// 123456

int get_min_perm_length(string code, vector<string> perms) {

	for (string perm : perms) {
		if (perm.length() > code.length()) {
			continue;
		}

		// duplicate perm until its length is greater than code
		// character by character compare excluding ? 
		// on success, return perm length
		string perm_copy = perm;
		while (perm_copy.length() < code.length()) {
			perm_copy.append(perm);
		}

		bool valid = true;
		for(int i = 0; i < code.length(); i++) {
			if (code[i] == '?') {
				continue;
			}
			if (code[i] != perm_copy[i]) {
				valid = false;
			}
		}
		if (valid) {
			return perm.length();
		}
	}

	return -999999999;
}

void day_4_1() {
	vector<string> codes = parse_input();
	int total = 0;

	// get max length
	int max_length = 0;
	for (string code : codes) {
		if (code.length() > max_length) {
			max_length = code.length();
		}
	}

	vector<string> perms = get_all_perms(max_length);

	int i = 1;
	for (string code : codes) {
		total += get_min_perm_length(code, perms);
		cout << '\r' << i;
		i++;
	}

	cout << '\n' << total << '\n';
}

int solve(string code) {
	for (int length = 1; length <= code.length(); length++) {
		// for each increasing length substring
		// character comparison
		// if ? is found in sub but not in code, set it to whatever it is in the code
		// whenever current index exceeds sub, append the new adjusted sub
		for (int i = 0; i <= code.length() - length; i++) {
			string sub = code.substr(i, length);

			bool valid = true;
			string test = sub;
			for (int c = 0; c < code.length(); c++) {

				if (c >= test.length()) {
					test.append(sub);
				}

				if (code[c] == '?') {
					continue;
				}

				if (test[c] == '?' && code[c] != '?') {
					sub[c % sub.length()] = code[c];
					continue;
				}

				if (test[c] != code[c]) {
					valid = false;
					break;
				}
			}
			if (valid) {
				return sub.length();
			}
		}
	}
	return -1;
}

void day_4_2() {
	vector<string> codes = parse_input();
	string code = "";
	for (string s : codes) {
		code.append(s);
	}
	int result = solve(code);
	cout << result << '\n';
}

}
