#include "day_7.hpp"
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <fstream>
#include <vector>
#include <variant>
using namespace std;

namespace day_7 {

/*
 * location :
 * - a point
 * - between 2 locations
 * - relative to another location
 * */

/*
struct Location {
	enum class Tag {Between, Relative, At} tag;
	union {
		struct Between {
			int first;
			int second;
		} between;
		struct Relative {
			int dx;
			int dy;
			string name;
		} relative;
		struct At {
			int x;
			int y;
		} at;
	} data;
};
*/

struct Between {
	string first;
	string second;
	bool visited;
};

struct Relative {
	int dx;
	int dy;
	string ref;
	bool visited;
};

struct At {
	int x;
	int y;
	bool visited;
};

using Location = variant<Between, Relative, At>;
using Map = unordered_map<string, Location>;
using Map2 = unordered_map<string, vector<Location>>;

unordered_map<string, Location> parse_input() {
	string file_name = "inputs/day_7.txt";
	ifstream input(file_name);

	vector<string> lines = {};
	string line;
	while(getline(input, line)) {
		lines.push_back(line);
	}

	input.close();

	//cout << lines.size() << " lines" << endl;

	unordered_map<string, Location> map = {};

	for (string line : lines) {
		// tokenize
		istringstream iss(line);
		vector<string> tokens = {};
		string word;
		while (iss >> word) {
			tokens.push_back(word);
		}

		/*
		if (map.contains(tokens[0])) {
			cout << "duplicate token: " << tokens[0] << endl;
		}
		*/

		if (tokens[2] == "at") {
			// parse coords
			string coords = tokens[3];
			int i_comma = coords.find(',');
			int parsed_x = atoi(coords.substr(0, i_comma).c_str());
			int parsed_y = atoi(coords.substr(i_comma + 1).c_str());
			map.emplace(tokens[0], At{parsed_x, parsed_y});
		} else if (tokens[2] == "between") {
			map.emplace(tokens[0], Between{tokens[3], tokens[5]});
		} else {
			string coords = tokens[2];
			int i_comma = coords.find(',');
			int parsed_x = atoi(coords.substr(0, i_comma).c_str());
			int parsed_y = atoi(coords.substr(i_comma + 1).c_str());
			map.emplace(tokens[0], Relative{
				.dx = parsed_x,
				.dy = parsed_y,
				.ref = tokens[4]
			});
		}
	}
	//cout << map.size() << " entries" << endl;

	return map;
}

Map2 parse_input_2() {
	string file_name = "inputs/day_7.txt";
	ifstream input(file_name);

	vector<string> lines = {};
	string line;
	while(getline(input, line)) {
		lines.push_back(line);
	}

	input.close();

	cout << lines.size() << " lines" << endl;

	Map2 map = {};

	for (string line : lines) {
		// tokenize
		istringstream iss(line);
		vector<string> tokens = {};
		string word;
		while (iss >> word) {
			tokens.push_back(word);
		}

		if (tokens[2] == "at") {
			// parse coords
			string coords = tokens[3];
			int i_comma = coords.find(',');
			int parsed_x = atoi(coords.substr(0, i_comma).c_str());
			int parsed_y = atoi(coords.substr(i_comma + 1).c_str());
			if (!map.contains(tokens[0])) {
				vector<Location> v = {At{parsed_x, parsed_y}};
				map.emplace(tokens[0], v);
			} else {
				auto &v = map.at(tokens[0]);
				v.push_back(At{parsed_x, parsed_y});
			}
		} else if (tokens[2] == "between") {
			if (!map.contains(tokens[0])) {
				vector<Location> v = {Between{tokens[3], tokens[5]}};
				map.emplace(tokens[0], v);
			} else {
				auto &v = map.at(tokens[0]);
				v.push_back(Between{tokens[3], tokens[5]});
			}
		} else {
			string coords = tokens[2];
			int i_comma = coords.find(',');
			int parsed_x = atoi(coords.substr(0, i_comma).c_str());
			int parsed_y = atoi(coords.substr(i_comma + 1).c_str());
			if (!map.contains(tokens[0])) {
				vector<Location> v = {Relative{
					.dx = parsed_x,
					.dy = parsed_y,
					.ref = tokens[4]
				}};
				map.emplace(tokens[0], v);
			} else {
				auto &v = map.at(tokens[0]);
				v.push_back(Relative{
					.dx = parsed_x,
					.dy = parsed_y,
					.ref = tokens[4]
				});
			}
		}
	}

	return map;
}


At handle(Map map, string s, At at);
At handle(Map map, string s, Between b);
At handle(Map map, string s, Relative r);

At handle(Map map, string s, At at){
	return at;
}

At handle(Map map, string s, Between b) {
	At first = visit([&](const auto& arg) {
		return handle(map, b.first, arg);
	}, map[b.first]);

	At second = visit([&](const auto& arg) {
		return handle(map, b.second, arg);
	}, map[b.second]);

	return At{
		.x = (first.x + second.x) / 2,
		.y = (first.y + second.y) / 2,
	};
}

At handle(Map map, string s, Relative r) {
	At at = visit([&](const auto& arg) {
		return handle(map, r.ref, arg);
	}, map[r.ref]);
	return At{
		.x = at.x + r.dx,
		.y = at.y + r.dy,
	};
}

void day_7_1() {
	Map map = parse_input();

	At pos = visit([map](const auto& arg) {
		return handle(map, "SHOVEL", arg);
	}, map["SHOVEL"]);

	cout << pos.x << "," << pos.y << endl;
}

struct Point {
	int x;
	int y;
	bool valid = true;
};

Point search(Map2 &map, Relative &r);
Point search(Map2 &map, At &a);
Point search(Map2 &map, Between &b);

Point search(Map2 &map, Relative &r) {
	if (r.visited) {
		return {.x = 0, .y = 0, .valid = false};
	}
	if (!map.contains(r.ref)) {
		return {.x = 0, .y = 0, .valid = false};
	}
	auto &v = map.at(r.ref);
	r.visited = true;
	for(auto &loc : v) {
		Point p = visit([&](auto& arg) {
			return search(map, arg);
		}, loc);
		if (p.valid) {
			return {.x = p.x + r.dx, .y = p.y + r.dy};
		}
	}
	r.visited = false;
	return {.x = 0, .y = 0, .valid = false};
}

Point search(Map2 &map, At &a) {
	return {.x = a.x, .y = a.y};
}

Point search(Map2 &map, Between &b) {
	if (b.visited) {
		return {.x = 0, .y = 0, .valid = false};
	}
	b.visited = true;
	if (!map.contains(b.first) || !map.contains(b.second)) {
		b.visited = false;
		return {.x = 0, .y = 0, .valid = false};
	}
	auto &v_first = map.at(b.first);
	auto &v_second = map.at(b.second);
	Point first, second = {.x = 0, .y = 0, .valid = false};
	for(auto &loc : v_first) {
		Point p = visit([&](auto& arg) {
			return search(map, arg);
		}, loc);
		if (p.valid) {
			first = p;
			break;
		}
	}
	for(auto &loc : v_second) {
		Point p = visit([&](auto& arg) {
			return search(map, arg);
		}, loc);
		if (p.valid) {
			second = p;
			break;
		}
	}
	b.visited = false;
	if (first.valid && second.valid) {
		return {.x = (first.x + second.x) / 2, .y = (first.y + second.y) / 2, .valid = true};
	}
	return {.x = 0, .y = 0, .valid = false};
}

void print(string key, At a) {
	cout << '\t' << key << " is at " << a.x << "," << a.y << endl;
}

void print(string key, Between b) {
	cout << '\t' << key << " is between " << b.first << " and " << b.second << endl;
}

void print(string key, Relative r) {
	cout << '\t' << key << " is " << r.dx << "," << r.dy << " from " << r.ref << endl;
}

void day_7_2() {
	//Map map = parse_input();
	Map2 map = parse_input_2();
	int size = map.size();
	Point res = {.x = 0, .y = 0, .valid = false};

	/*
	auto &v = map.at("X");
	for (auto &loc : v) {
		Point p = visit([&](auto &arg) {
			return search(map, arg);
		}, loc);
		if (p.valid) {
			res = p;
			break;
		}
	}

	if (res.valid) {
		cout << endl << res.x << "," << res.y << endl;
		return;
	}
	cout << "failed to find valid X" << endl;
	*/
	for(auto &pair : map) {
		if (pair.second.size() > 1) {
			cout << pair.first << endl;
			for (auto &loc : pair.second) {
				visit([&](auto &arg){
					print(pair.first, arg);
				}, loc);
			}
		}
	}
}

}

