#pragma once

#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cmath>
#include <set>
#include <unordered_map>
#include <unordered_set>

#include "common.h"
#include <z3++.h>

struct cord {
	uint32_t x{};
	uint32_t y{};
};

struct path_cord {
	uint32_t x{};
	uint32_t y{};
	uint32_t cost{std::numeric_limits<uint32_t>::max()};
	cord pred{};

	bool operator==(const path_cord &p) const {
		return (this->x == p.x && this->y == p.y);
	}
};

struct comp_path {
	// struct, so operator() is public
	bool operator()(const path_cord &a, const path_cord &b) const {
		return a.cost > b.cost;
	}
};

struct hashing {
	size_t operator()(const path_cord &p) const {
		return std::hash<uint32_t>{}(p.x) ^ std::hash<uint32_t>{}(p.y);
	}
};


class Day10 {
	typedef std::vector<std::string> grid;
	typedef std::vector<std::vector<std::vector<uint8_t>>> valid_move;

public:
	static cord move(const direction dir, uint32_t x, uint32_t y) {
		switch (dir) {
			case UP:
				y--;
				break;
			case DOWN:
				y++;
				break;
			case LEFT:
				x--;
				break;
			case RIGHT:
				x++;
				break;
		}
		return {.x = x,.y = y};
	}
	static void part1() {
		std::ifstream input("../inputs/day10.txt");
		std::stringstream s;
		std::string line{};
		uint64_t result = 1;

		std::vector<grid> parts{};
		grid current{};
		while (std::getline(input, line)) {
			current.emplace_back(line);
			if (line.empty()) {
				parts.emplace_back(current.begin(), current.end() - 1);
				current.clear();
			}
		}
		parts.emplace_back(current);

		const auto start_time = std::chrono::high_resolution_clock::now();

		for (auto &p: parts) {
			uint64_t sub_result = 0;
			std::vector<uint32_t> robot_starts;
			std::vector<uint32_t> robot_ends;
			const auto &check_line = p[1];
			for (uint32_t i = 1; i < check_line.size(); i++) {
				if (check_line[i] == '@') {
					robot_starts.emplace_back(i);
				}
				if (p[p.size() - 2][i] == 'S') {
					robot_ends.emplace_back(i);
				}
			}

			for (uint32_t start = 0; start < robot_starts.size(); start++) {
				const uint32_t left_boundary  = robot_starts[start];
				const uint32_t right_boundary = robot_ends[start];
				std::vector<path_cord> graph{};
				for (uint32_t i = 1; i < p.size() - 1; i++) {
					for (uint32_t j = left_boundary; j <= right_boundary; j++) {
						if (p[i][j] == '.' || p[i][j] == 'S') {
							const path_cord new_path{.x = j, .y = i};
							graph.push_back(new_path);
						} else if (p[i][j] == '@') {
							graph.push_back({.x = j, .y = i, .cost = 0});
						}
					}
				}

				std::unordered_set<path_cord, hashing> visited{};
				while (!graph.empty()) {
					std::ranges::make_heap(graph.begin(), graph.end(), comp_path{});
					const auto q = graph[0];
					visited.insert(q);
					graph.erase(graph.begin());

					if (p[q.y][q.x] == 'S') {
						std::println(std::cout, "Minimal length {}", q.cost);
						sub_result += q.cost;
					}
					p[q.y][q.x] = '$';
					for (const auto &dir: all_dirs) {
						auto [x,y] = move(dir, q.x, q.y);
						if (p[y][x] != '#') {
							const auto new_dist = q.cost + 1;
							for (auto &[node_x, node_y, node_cost, node_pred]: graph) {
								if (node_x == x && node_y == y) {
									node_cost = new_dist;
									node_pred = {.x = q.x, .y = q.y};
								}
							}
						}
					}
				}
			}
			/*
			for (const auto& l : p) {
				std::println(std::cout, "{}", l);
			}*/
			result *= sub_result;
		}

		const auto end_time = std::chrono::high_resolution_clock::now();

		std::println(std::cout, "Part 1: {}", result);

		std::println(std::cout, "Runtime: {}us",
					 (std::chrono::duration_cast<std::chrono::microseconds>((end_time - start_time))).count());
	}

	static void part2() {
		std::ifstream input("../inputs/day10_mock.txt");
		std::stringstream s;
		std::string line{};
		uint64_t result = 1;

		std::vector<grid> parts{};
		grid current{};
		while (std::getline(input, line)) {
			current.emplace_back(line);
			if (line.empty()) {
				parts.emplace_back(current.begin(), current.end() - 1);
				current.clear();
			}
		}
		parts.emplace_back(current);
		for (auto &p: parts) {
			uint64_t sub_result = 0;
			std::vector<uint32_t> robot_starts;
			std::vector<uint32_t> robot_ends;
			const auto &check_line = p[1];
			for (uint32_t i = 1; i < check_line.size(); i++) {
				if (check_line[i] == '@') {
					robot_starts.emplace_back(i);
				}
				if (p[p.size() - 2][i] == 'S') {
					robot_ends.emplace_back(i);
				}
			}
			// Complex optimization problem, so it's time for good old Z3

			result *= sub_result;
		}
	}
};
