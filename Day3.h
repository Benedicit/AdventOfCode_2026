#pragma once


#include <fstream>
#include <sstream>
#include <string>
#include <cmath>
#include <set>
#include <unordered_map>

class Day3 {
public:
	static void part1() {
		std::ifstream input("../inputs/day3.txt");
		std::stringstream s;
		std::string line{};
		uint32_t result = 0;

		std::vector<std::string> grid;
		while (std::getline(input, line)) {
			grid.emplace_back(line);
		}
		const auto start_time = std::chrono::high_resolution_clock::now();

		for (uint32_t x = 0; x < grid.size(); ++x) {
			for (uint32_t y = 0; y < grid.size(); ++y) {
				if (grid[x][y] == '#') {
					uint32_t check_x = x + 1;
					uint32_t check_y = y + 1;
					while (check_x < grid.size() && check_y < grid[0].size()) {
						if (grid[check_x][check_y] == '#' &&
							grid[x][check_y] == '#' &&
							grid[check_x][y] == '#') {
							result++;
						}
						check_x++;
						check_y++;
					}
				}
			}
		}
		const auto end_time = std::chrono::high_resolution_clock::now();

		std::println(std::cout, "Part 1: {}", result);
		std::println(std::cout, "Runtime: {}us",
					 (std::chrono::duration_cast<std::chrono::microseconds>((end_time - start_time))).count());
	}

	static void part2() {
		std::ifstream input("../inputs/day3.txt");
		std::stringstream s;
		std::string line{};
		uint32_t result = 0;

		std::vector<std::string> grid;
		while (std::getline(input, line)) {
			grid.emplace_back(line);
		}
		const auto start_time = std::chrono::high_resolution_clock::now();
		for (uint32_t y = 0; y < grid.size(); ++y) {
			for (uint32_t x = 0; x < grid.size(); ++x) {
				// There is no need to save, which trees are visited, because this code guarantees that
				// it will start in the top-left corner and there is no double counting because we stop rotating before
				// the next "real" square is reached
				if (grid[y][x] == '#') {
					for (uint32_t i = 1; i < grid.size(); ++i) {
						for (uint32_t j = 0; j < i; ++j) {
							uint32_t x_top_right = x + i - j;
							uint32_t y_top_right = y + j;

							uint32_t x_bottom_right = x_top_right - j;
							uint32_t y_bottom_right = y_top_right + i - j;

							uint32_t x_bottom_left = x - j;
							uint32_t y_bottom_left = y + i - j;

							if (x_top_right >= grid.size() || y_top_right >= grid.size() ||
								x_bottom_right >= grid.size() || y_bottom_right >= grid.size() ||
								x_bottom_left >= grid.size() || y_bottom_left >= grid.size()) {
								continue;
							}
							if (grid[y_top_right][x_top_right] == '#' &&
								grid[y_bottom_right][x_bottom_right] == '#' &&
								grid[y_bottom_left][x_bottom_left] == '#') {
								result++;
							}
						}
					}
				}
			}
		}
		const auto end_time = std::chrono::high_resolution_clock::now();
		std::println(std::cout, "Part 2: {}", result);
		std::println(std::cout, "Runtime: {}us",
					 (std::chrono::duration_cast<std::chrono::microseconds>((end_time - start_time))).count());
	}
};
