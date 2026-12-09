
#pragma once

#include <fstream>
#include <sstream>
#include <string>
#include <cmath>
#include <set>
#include <unordered_map>
#include <vector>


enum connection {
	UP,
	LEFT,
	RIGHT,
	DOWN,
	UNDEFINED,
};

class Day9 {
	struct cord {
		uint32_t x;
		uint32_t y;
	};
public:
	static void part1() {
		std::ifstream input("../inputs/day9_mock.txt");
		std::stringstream s;
		std::string line{};
		uint32_t result = 0;

		std::vector<std::string> grid;
		while (std::getline(input, line)) {
			grid.emplace_back(line);
		}
		std::set<cord> added{};
		do {
			added.clear();

		} while (!added.empty());
	}
	static void part2() {
		std::ifstream input("../inputs/day9_mock.txt");
		std::stringstream s;
		std::string line{};
		uint32_t result = 0;

		std::vector<std::string> grid;
		while (std::getline(input, line)) {
			grid.emplace_back(line);
		}
	}
};
