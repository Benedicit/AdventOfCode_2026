
#pragma once

#include <fstream>
#include <sstream>
#include <string>
#include <cmath>
#include <iostream>
#include <numeric>
#include <queue>
#include <ranges>
#include <regex>
#include <set>
#include <unordered_set>
#include <vector>

class Day6 {
	public:
	static void part1() {
		std::ifstream input("../inputs/day6.txt");
		std::stringstream s{};
		std::string line{};
		uint32_t result = 0;
		const auto parser = std::regex(R"(\d+)");


		std::vector<std::string> lines{};
		std::unordered_map<uint32_t, std::set<uint32_t>> grid{};
		std::vector<uint32_t> corners{};
		while (std::getline(input, line)) {
			lines.emplace_back(line);
		}
		for (const auto& l: lines) {
			uint32_t x = std::numeric_limits<uint32_t>::max();
			std::set<uint32_t> neighbours;
			for (std::sregex_iterator it(l.begin(), l.end(), parser), end; it != end; ++it) {
				const std::string m{it->str()};
				if (x == std::numeric_limits<uint32_t>::max()) {
					std::from_chars(m.data(), m.data() + m.size(), x);
				} else {
					uint32_t n{};
					std::from_chars(m.data(), m.data() + m.size(), n);
					neighbours.insert(n);
				}
			}
			grid.insert({x, neighbours});
		}
		// Build the bidirectional graph
		for (const auto& [x, n]: grid) {
			for (const auto& check : n) {
				if (!grid[check].contains(x)) {
					grid[check].insert(x);
				}
			}
		}
		for (const auto& [x, n]: grid) {
			if (n.size() == 2) {
				corners.emplace_back(x);
			}
		}
		std::println(std::cout, "Corners {}", corners);

		uint32_t current = corners[0];
		std::set<uint32_t> corners_set{corners.begin(), corners.end()};
		std::set seen{current};
		std::vector path{corners[0]};

		do {
			auto neighbours = grid[current];
			uint32_t one = std::numeric_limits<uint32_t>::max();
			uint32_t two = std::numeric_limits<uint32_t>::max();

			for (const auto& n: neighbours) {
				if (seen.contains(n)) {
					continue;
				}
				if (one == std::numeric_limits<uint32_t>::max()) {
					one = n;
				} else {
					two = n;
				}
				seen.insert(n);
			}
			for (const auto& n: grid[one]) {
				if (grid[two].contains(n) && n != current) {
					path.emplace_back(n);
					current = n;
					break;
				}
			}

		} while (!corners_set.contains(current));

		//std::println(std::cout, "Path {}", path);
		std::println(std::cout, "Middle point {}", path[path.size() / 2]);
		std::println(std::cout, "Grid Diameter {}", path.size());

	}

	static void part2() {
		std::ifstream input("../inputs/day6.txt");
		std::stringstream s;
		std::string line{};
		uint32_t result = 0;

		std::vector<std::string> lines;
		while (std::getline(input, line)) {
			lines.emplace_back(line);
		}
		// TODO:
	}
};