#include "day_5.hpp"
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <set>
#include <string>
#include <vector>
using namespace std;

namespace day_5 {


using func = int (*)(int);

int nine(int val) {
	return 10 * val + 9;
}

int four(int val) {
	return 10 * val + 4;
}

int backspace(int val) {
	return val / 10;
}

int div_3(int val) {
	return val / 3;
}

int mul_7(int val) {
	return val * 7;
}

int mul_9(int val) {
	return val * 9;
}

// assumes val is positive for shifting in 0
int oct(int val) {
	int result = 0;
	int i = 0;
	while (val > 0) {
		int tmp = val & 0b111;
		result = (result + pow(10, i) * tmp);
		val >>= 3;
		i++;
	}
	return result;
}

int one_nine(int val) {
	string str = to_string(val);
	for(int i = 0; i < str.length(); i++) {
		if (str[i] == '1') {
			str[i] = '9';
		}
	}
	return atoi(str.data());
}

int zero_seven(int val) {
	string str = to_string(val);
	for(int i = 0; i < str.length(); i++) {
		if (str[i] == '0') {
			str[i] = '7';
		}
	}
	return atoi(str.data());
}

void find_all_nums(vector<func> funcs, set<int> &seen, int val, int depth) {
	seen.insert(val);
	if (depth == 0) {
		return;
	}
	for (func f : funcs) {
		find_all_nums(funcs, seen, f(val), depth - 1);
	}
	return;
}

void day_5_1() {
	vector<func> funcs = {
		nine,
		backspace,
		oct,
		one_nine,
		four,
		div_3,
		mul_7,
		mul_9,
		zero_seven
	};
	set<int> seen = {};
	find_all_nums(funcs, seen, 0, 3);
	int total = 0;
	for (int val : seen) {
		total += val;
	}
	cout << total << '\n';
}

void find_all_nums_unbounded(vector<func> funcs, set<int> &seen, int val) {
	if (seen.count(val) || val / 10000 > 0) {
		return;
	}
	seen.insert(val);
	for (func f : funcs) {
		find_all_nums_unbounded(funcs, seen, f(val));
	}
	return;

}

void day_5_2() {
	vector<func> funcs = {
		nine,
		backspace,
		oct,
		one_nine,
		four,
		div_3,
		mul_7,
		mul_9,
		zero_seven
	};
	set<int> seen = {};
	find_all_nums_unbounded(funcs, seen, 0);
	int total = 0;
	for (int val : seen) {
		total += val;
	}
	cout << total << '\n';
}

}
