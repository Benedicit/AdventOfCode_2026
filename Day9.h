#pragma once

#include <fstream>
#include <sstream>
#include <string>
#include <cmath>
#include <set>
#include <unordered_map>
#include <vector>
#include <cstdio>


enum connection {
	EXISTING,
	UNDEFINED,
	BLOCKED,
};

class Day9 {
public:
	struct cord {
		uint32_t x{};
		uint32_t y{};
		char new_trace{};
	};

	static connection check_up(const uint32_t x, const uint32_t y, const std::vector<std::string> &grid) {
		connection con = BLOCKED;
		for (int32_t i = y - 1; i >= 0; i--) {
			if (grid[i][x] == '.') {
				con = UNDEFINED;
				return con;
			} else if (grid[i][x] == '|' || grid[i][x] == 'F' || grid[i][x] == '7') {
				con = EXISTING;
				return con;
			} else {
				con = BLOCKED;
				return con;
			}
		}
		return con;
	}

	static connection check_down(const uint32_t x, const uint32_t y, const std::vector<std::string> &grid) {
		connection con = BLOCKED;
		for (int32_t i = y + 1; i < grid.size(); i++) {
			if (grid[i][x] == '.') {
				con = UNDEFINED;
				return con;
			} else if (grid[i][x] == '|' || grid[i][x] == 'L' || grid[i][x] == 'J') {
				con = EXISTING;
				return con;
			} else {
				return con;
			}
		}
		return con;
	}

	static connection check_left(const uint32_t x, const uint32_t y, const std::vector<std::string> &grid) {
		connection con = BLOCKED;
		for (int32_t i = x - 1; i >= 0; i--) {
			if (grid[y][i] == '.') {
				con = UNDEFINED;
				return con;
			} else if (grid[y][i] == '-' || grid[y][i] == 'F' || grid[y][i] == 'L') {
				con = EXISTING;
				return con;
			} else {
				return con;
			}
		}
		return con;
	}

	static connection check_right(const uint32_t x, const uint32_t y, const std::vector<std::string> &grid) {
		connection con = BLOCKED;
		for (int32_t i = x + 1; i < grid[y].size(); i++) {
			if (grid[y][i] == '.') {
				con = UNDEFINED;
				return con;
			} else if (grid[y][i] == '-' || grid[y][i] == 'J' || grid[y][i] == '7') {
				con = EXISTING;
				return con;
			} else {
				return con;
			}
		}
		return con;
	}

	static std::vector<std::string> part1() {
		std::ifstream input("../inputs/day9_mock.txt");
		std::stringstream s;
		std::string line{};
		uint64_t result = 0;

		std::vector<std::string> grid;
		while (std::getline(input, line)) {
			grid.emplace_back(line);
		}
		const auto start_time = std::chrono::high_resolution_clock::now();
		std::vector<cord> added{};
		do {
			added.clear();
			for (uint32_t y = 0; y < grid.size(); y++) {
				for (uint32_t x = 0; x < grid[0].size(); x++) {
					if (grid[y][x] != '.') {
						continue;
					}
					auto conn_up               = check_up(x, y, grid);
					auto conn_down             = check_down(x, y, grid);
					auto conn_left             = check_left(x, y, grid);
					auto conn_right            = check_right(x, y, grid);
					const std::array all_conns = {conn_up, conn_down, conn_left, conn_right};
					uint32_t dof{};
					uint32_t num_existing{};
					for (auto conn: all_conns) {
						if (conn == UNDEFINED) {
							dof++;
						}
						if (conn == EXISTING) {
							num_existing++;
						}
					}
					char new_trace{};
					if (dof > 2) {
						continue;
					}
					if ((num_existing == 2 && dof <= 1) || (num_existing == 0 && dof == 2)) {
						if ((conn_up == EXISTING && conn_down == EXISTING)
							|| (conn_up == UNDEFINED && conn_down == UNDEFINED)) {
							new_trace = '|';
						} else if ((conn_up == EXISTING && conn_left == EXISTING)
								   || (conn_up == UNDEFINED && conn_left == UNDEFINED)) {
							new_trace = 'J';
						} else if ((conn_up == EXISTING && conn_right == EXISTING) ||
								   (conn_up == UNDEFINED && conn_right == UNDEFINED)) {
							new_trace = 'L';
						} else if ((conn_down == EXISTING && conn_left == EXISTING) ||
								   (conn_down == UNDEFINED && conn_left == UNDEFINED)) {
							new_trace = '7';
						} else if ((conn_down == EXISTING && conn_right == EXISTING) ||
								   (conn_down == UNDEFINED && conn_right == UNDEFINED)) {
							new_trace = 'F';
						} else if ((conn_left == EXISTING && conn_right == EXISTING) ||
								   (conn_left == UNDEFINED && conn_right == UNDEFINED)) {
							new_trace = '-';
						} else {
							std::cout << "y: " << y << " x: " << x << " conn_right: " << conn_right
									<< " conn_left: " << conn_left << " conn_up: " << conn_up << " conn_down: " <<
									conn_down << "\n";
						}

						added.push_back({.x = x, .y = y, .new_trace = new_trace});
						grid[y][x] = new_trace;
					} else if (num_existing == 1 && dof <= 1) {
						if (conn_up < BLOCKED && conn_down < BLOCKED) {
							new_trace = '|';
						} else if (conn_up < BLOCKED && conn_left < BLOCKED) {
							new_trace = 'J';
						} else if (conn_up < BLOCKED && conn_right < BLOCKED) {
							new_trace = 'L';
						} else if (conn_down < BLOCKED && conn_left < BLOCKED) {
							new_trace = '7';
						} else if (conn_down < BLOCKED && conn_right < BLOCKED) {
							new_trace = 'F';
						} else if (conn_left < BLOCKED && conn_right < BLOCKED) {
							new_trace = '-';
						} else {
							std::cout << "y: " << y << " x: " << x << " conn_right: " << conn_right
									<< " conn_left: " << conn_left << " conn_up: " << conn_up << " conn_down: " <<
									conn_down << "\n";
						}
						added.push_back({.x = x, .y = y, .new_trace = new_trace});
						grid[y][x] = new_trace;
					} else if (num_existing == 2) {
						if (conn_up == EXISTING && conn_down == EXISTING) {
							new_trace = '|';
						} else if ((conn_up == EXISTING && conn_left == EXISTING)
								   ) {
							new_trace = 'J';
						} else if ((conn_up == EXISTING && conn_right == EXISTING)
								   ) {
							new_trace = 'L';
						} else if ((conn_down == EXISTING && conn_left == EXISTING)
								   ) {
							new_trace = '7';
						} else if ((conn_down == EXISTING && conn_right == EXISTING)
								   ) {
							new_trace = 'F';
						} else if ((conn_left == EXISTING && conn_right == EXISTING)
								   ) {
							new_trace = '-';
						} else {
							std::cout << "y: " << y << " x: " << x << " conn_right: " << conn_right
									<< " conn_left: " << conn_left << " conn_up: " << conn_up << " conn_down: " <<
									conn_down << "\n";
						}

						added.push_back({.x = x, .y = y, .new_trace = new_trace});
						grid[y][x] = new_trace;
					}
				}
			}
		} while (!added.empty());

		constexpr bool debug_print{false};
		if constexpr (debug_print) {
			for (const auto &y: grid) {
				std::cout << y << "\n";
			}
		}
		for (uint32_t y = 0; y < grid.size(); y++) {
			for (uint32_t x = 0; x < grid[y].size(); x++) {
				if (grid[y][x] == '.' || grid[y][x] == '#') {
					continue;
				}
				uint32_t factor{};
				switch (grid[y][x]) {
					case '|': factor = 2;
						break;
					case '-': factor = 3;
						break;
					case 'F': factor = 5;
						break;
					case '7': factor = 7;
						break;
					case 'L': factor = 11;
						break;
					case 'J': factor = 13;
						break;
					default:
						std::cout << "Unkown character: " << grid[y][x] << "\n";
				}
				result += (1 + y + 1000 * x) * factor;
			}
		}

		const auto end_time = std::chrono::high_resolution_clock::now();
		std::println(std::cout, "Part 1: {}", result);
		std::println(std::cout, "Runtime: {}us",
					 (std::chrono::duration_cast<std::chrono::microseconds>((end_time - start_time))).count());
		return grid;
	}

	static void part2() {
		auto grid = part1();
		
	}
};
