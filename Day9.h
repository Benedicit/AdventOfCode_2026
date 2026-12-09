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


enum direction {
	LEFT,
	RIGHT,
	UP,
	DOWN,
};
constexpr std::array all_dirs {
	LEFT,
	RIGHT,
	UP,
	DOWN,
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
	static void solve_grid(std::vector<std::string> &grid) {
		std::vector<cord> added{};
		do {
			added.clear();
			for (uint32_t y = 0; y < grid.size(); y++) {
				for (uint32_t x = 0; x < grid[0].size(); x++) {
					if (grid[y][x] != '.') {
						continue;
					}
					const auto conn_up               = check_up(x, y, grid);
					const auto conn_down             = check_down(x, y, grid);
					const auto conn_left             = check_left(x, y, grid);
					const auto conn_right            = check_right(x, y, grid);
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
	}

	static std::vector<std::string> part1() {
		std::ifstream input("../inputs/day9.txt");
		std::stringstream s;
		std::string line{};
		uint64_t result = 0;

		std::vector<std::string> grid;
		while (std::getline(input, line)) {
			grid.emplace_back(line);
		}
		const auto start_time = std::chrono::high_resolution_clock::now();

		solve_grid(grid);

		constexpr bool debug{false};
		if constexpr (debug) {
			uint32_t unknown_count{};
			for (const auto &l: grid) {
				std::println(std::cout, "{}", l);
				for (const auto& c: l) {
					if (c == '.') {
						unknown_count++;
					}
				}
			}
			std::println(std::cout, "Still unknown: {}", unknown_count);
			std::println(std::cout, "Grid length: {}", grid.size());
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
	struct only_cord {
		int32_t x{};
		int32_t y{};
	};
	struct state {
		std::vector<std::string> grid{};
		std::vector<only_cord> path{};
		direction dir{};
		bool valid{};
	};

	static std::vector<char> find_possible_traces(const std::vector<std::string>& grid, uint32_t x, uint32_t y, const direction dir) {
		const auto conn_up               = check_up(x, y, grid);
		const auto conn_down             = check_down(x, y, grid);
		const auto conn_left             = check_left(x, y, grid);
		const auto conn_right            = check_right(x, y, grid);
		std::vector up_traces{'F', '7', '|'};
		std::vector down_traces{'L', 'J', '|'};
		std::vector left_traces{'L', 'F', '-'};
		std::vector right_traces{'J', '7', '-'};

		switch (grid[y][x]) {
			case 'J':
				if (dir == UP && conn_up != BLOCKED) {
					return up_traces;
				}
				if (dir == LEFT && conn_left != BLOCKED) {
					return left_traces;
				}
				break;
			case '7':
				if (dir == DOWN && conn_down != BLOCKED) {
					return down_traces;
				}
				if (dir == LEFT && conn_left != BLOCKED) {
					return left_traces;
				}
				break;
			case 'L':
				if (dir == UP && conn_up != BLOCKED) {
					return up_traces;
				}
				if (dir == RIGHT && conn_right != BLOCKED) {
					return right_traces;
				}
				break;
			case 'F':
				if (dir == DOWN && conn_down != BLOCKED) {
					return down_traces;
				}
				if (dir == RIGHT && conn_right != BLOCKED) {
					return right_traces;
				}
				break;
			case '-':
				if (dir == LEFT && conn_left != BLOCKED) {
					return left_traces;
				}
				if (dir == RIGHT && conn_right != BLOCKED) {
					return right_traces;
				}
				break;
			case '|':
				if (dir == UP && conn_up != BLOCKED) {
					return up_traces;
				}
				if (dir == DOWN && conn_down != BLOCKED) {
					return down_traces;
				}
				break;
			default:
				std::println(std::cout, "Unknown character");
		}

		return {};
	}

	static void part2() {
		std::ifstream input("../inputs/day9_mock.txt");
		std::stringstream s;
		std::string line{};
		uint64_t result = 0;

		std::vector<std::string> start_grid;
		while (std::getline(input, line)) {
			start_grid.emplace_back(line);
		}
		const auto start_time = std::chrono::high_resolution_clock::now();

		solve_grid(start_grid);

		std::vector<only_cord> start_path{{0,0}};
		std::stack<state> stack{};
		stack.push({start_grid, start_path, DOWN, true});
		while (!stack.empty()) {
			auto [grid, path, dir, valid] = stack.top();
			stack.pop();
			auto [x,y] = path.back();

			switch (dir) {
				case DOWN:
					y++; break;
				case UP:
					y--; break;
				case RIGHT:
					x++; break;
				case LEFT:
					x--; break;
			}
			if (y >= grid.size() || x >= grid.size() || y < 0 || x < 0) {
				continue;
			}

			// Check correct direction
			switch (grid[y][x]) {
				case 'J':
					valid &= dir == RIGHT || dir == DOWN;
					break;
				case '7':
					valid &= dir == RIGHT || dir == UP;
					break;
				case 'L':
					valid &= dir == LEFT || dir == DOWN;
					break;
				case 'F':
					valid &= dir == LEFT || dir == UP;
					break;
				case '-':
					valid &= dir == LEFT || dir == RIGHT;
					break;
				case '|':
					valid &= dir == UP || dir == DOWN;
					break;
				default:
					std::println(std::cout, "Unknown character");
			}
			if (!valid) {
				continue;
			}

			if (x == 0 && y == 0) {
				if (path.size() != grid.size() * grid.size()) {
					continue;
				}
				start_grid = grid;
				start_path = path;
				std::println(std::cout, "Done");
				break;
			}
			const auto [old_x, old_y] = path.back();
			const auto possible_traces = find_possible_traces(grid,old_x,old_y, dir);

			path.push_back({x,y});
			const auto next = grid[y][x];

			switch (next) {
				case 'J':
					dir = dir == RIGHT ? UP : LEFT; break;
				case '7':
					dir = dir == LEFT ? DOWN : LEFT; break;
				case 'L':
					dir = dir == LEFT ? UP : RIGHT; break;
				case 'F':
					dir = dir == LEFT ? DOWN : RIGHT; break;
				case '-':
				case '|':
					// They keep the direction
					break;
				case '.':
					if (possible_traces.empty()) {
						// Invalid
						continue;
					}
					for (const auto& trace : possible_traces) {
						auto new_grid = grid;
						new_grid[y][x] = trace;
						solve_grid(new_grid);
						stack.push({new_grid, path, dir, valid});
					}
					continue;
			}
			stack.push({grid, path, dir, valid});
		}
		constexpr bool debug{true};
		if constexpr (debug) {
			uint32_t unknown_count{};
			for (const auto &l: start_grid) {
				std::println(std::cout, "{}", l);
				for (const auto& c: l) {
					if (c == '.') {
						unknown_count++;
					}
				}
			}
			std::println(std::cout, "Still unknown: {}", unknown_count);
			for (uint32_t y = 0; y < start_grid.size(); y++) {
				for (uint32_t x = 0; x < start_grid[y].size(); x++) {
					if (start_grid[y][x] == '.' || start_grid[y][x] == '#') {
						continue;
					}
					uint32_t factor{};
					switch (start_grid[y][x]) {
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
							std::cout << "Unkown character: " << start_grid[y][x] << "\n";
					}
					result += (1 + y + 1000 * x) * factor;
				}
			}

			const auto end_time = std::chrono::high_resolution_clock::now();
			std::println(std::cout, "Part 2: {}", result);
			std::println(std::cout, "Runtime: {}us",
						 (std::chrono::duration_cast<std::chrono::microseconds>((end_time - start_time))).count());
		}
	}
};
