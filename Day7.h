#pragma once

#include <charconv>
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
#include <unordered_map>
#include <vector>

class Day7 {
	struct cord {
		int32_t x{};
		int32_t y{};
	};
	struct rel {
		std::string start{};
		int32_t x_offset{};
		int32_t y_offset{};
	};
	struct middle {
		std::string start{};
		std::string end{};
	};

public:
	static cord find_shovel(const std::string& current, std::unordered_map<std::string, cord>& cords, 	std::unordered_map<std::string, rel>& rel_points, std::unordered_map<std::string, middle>& middle_points,
		std::unordered_map<std::string, std::vector<std::string>>& rel_points_reversed,
		std::unordered_map<std::string, std::vector<std::string>>& middle_point_end_reversed,
		std::unordered_map<std::string, std::vector<std::string>>& middle_point_start_reversed,
		std::set<std::string>& called_points) {
		if (cords.contains(current)) {
			return cords[current];
		}
		if (rel_points.contains(current) && !called_points.contains(rel_points[current].start)) {
			const auto [start, x_offset, y_offset] = rel_points[current];
			called_points.insert(start);
			auto start_point = find_shovel(start,
				cords, rel_points, middle_points,
				rel_points_reversed,middle_point_end_reversed, middle_point_start_reversed,
				called_points);
			const int32_t x = start_point.x + x_offset;
			const int32_t y = start_point.y + y_offset;
			cord new_point = {.x = x, .y = y};
			cords.insert(std::pair{current, new_point});
			return new_point;
		}
		if (middle_points.contains(current) && !called_points.contains(middle_points[current].start) && !called_points.contains(middle_points[current].end)) {
			const auto [start, end] = middle_points[current];
			called_points.insert(start);
			const auto [start_x, start_y] = find_shovel(start,
				cords, rel_points, middle_points,
				rel_points_reversed, middle_point_end_reversed, middle_point_start_reversed,
				called_points);

			called_points.insert(end);
			const auto [end_x, end_y] = find_shovel(end, cords, rel_points, middle_points,
				rel_points_reversed, middle_point_end_reversed, middle_point_start_reversed,
				called_points);
			cord new_point = {.x = (start_x + end_x) / 2, .y = (start_y + end_y) / 2};
			cords.insert(std::pair{current, new_point});
			return new_point;

		}
		// Part 2
		// FIX: Not working yet
		if (rel_points_reversed.contains(current)) {
			for (const auto& reference : rel_points_reversed[current]) {

				if (called_points.contains(reference)) {
					continue;
				}
				called_points.insert(reference);
				const auto [x_off, y_off] = find_shovel(reference,
					cords, rel_points, middle_points,
					rel_points_reversed, middle_point_end_reversed, middle_point_start_reversed,
					called_points);
				const auto [start, x_offset, y_offset] = rel_points[reference];
				int32_t x = x_off - x_offset;
				int32_t y = y_off - y_offset;
				cord new_point = {.x = x, .y = y};
				cords.insert(std::pair{current, new_point});
				return new_point;
			}
		}
		if (middle_point_end_reversed.contains(current)) {
			for (const auto& middle : middle_point_end_reversed[current]) {
				const auto start = middle_points[middle].start;
				if (called_points.contains(start) || called_points.contains(middle)) {
					continue;
				}
				called_points.insert(start);
				const auto [start_x, start_y] = find_shovel(start,
					cords, rel_points, middle_points,
					rel_points_reversed, middle_point_end_reversed, middle_point_start_reversed,
					called_points);
				called_points.insert(middle);
				const auto [middle_x, middle_y] = find_shovel(middle,
					cords, rel_points, middle_points,
					rel_points_reversed, middle_point_end_reversed, middle_point_start_reversed,
					called_points);
				int32_t x = 2 * middle_x - start_x;
				int32_t y = 2 * middle_y - start_y;
				cord new_point = {.x = x, .y = y};
				cords.insert(std::pair{current, new_point});
				return new_point;
			}
		}
		if (middle_point_start_reversed.contains(current)) {
			for (const auto& middle : middle_point_start_reversed[current]) {
				const auto end = middle_points[middle].end;
				if (called_points.contains(end) || called_points.contains(middle)) {
					continue;
				}
				called_points.insert(end);
				const auto [end_x, end_y] = find_shovel(end,
					cords, rel_points, middle_points,
					rel_points_reversed, middle_point_end_reversed, middle_point_start_reversed,
					called_points);
				called_points.insert(middle);
				const auto [middle_x, middle_y] = find_shovel(middle,
					cords, rel_points, middle_points,
					rel_points_reversed, middle_point_end_reversed, middle_point_start_reversed,
					called_points);
				int32_t x = 2 * middle_x - end_x;
				int32_t y = 2 * middle_y - end_y;
				cord new_point = {.x = x, .y = y};
				cords.insert(std::pair{current, new_point});
				return new_point;
			}
		}


		std::println(std::cerr, "No point found");
		return cord{};

	}
	static void part1() {
		std::ifstream input("../inputs/day7.txt");
		std::stringstream s{};
		std::string line{};
		uint32_t result = 0;
		const auto exact = std::regex(R"(([A-Z]+) is at (\d+),(\d+))");
		const auto relative = std::regex(R"(([A-Z]+) is ([+-]\d+),([+-]\d+) from ([A-Z]+))");
		const auto between = std::regex(R"(([A-Z]+) is between ([A-Z]+) and ([A-Z]+))");

		std::unordered_map<std::string, cord> cords{};
		std::unordered_map<std::string, rel> rel_points{};
		std::unordered_map<std::string, middle> middle_points{};
		std::unordered_map<std::string, std::vector<std::string>> rel_points_reversed{};
		std::unordered_map<std::string, std::vector<std::string>> middle_point_end_reversed{};
		std::unordered_map<std::string, std::vector<std::string>> middle_point_start_reversed{};


		while (std::getline(input, line)) {
			if (std::regex_match(line, exact)) {
				std::smatch match;
				std::regex_match(line, match, exact);
				int32_t x{};
				int32_t y{};
				std::from_chars(match[2].str().c_str(), match[2].str().c_str(), x);
				std::from_chars(match[3].str().c_str(), match[3].str().c_str(), y);
				std::string point = match[1].str();
				cords.insert(std::pair<std::string, cord>(point, {.x = x,.y = y}));
			} else if (std::regex_match(line, relative)) {
				std::smatch match;
				std::regex_match(line, match, relative);
				std::string_view x_str{match[2].str()};
				std::string_view y_str{match[3].str()};
				if (x_str.starts_with('+'))
					x_str.remove_prefix(1);
				if (y_str.starts_with('+'))
					y_str.remove_prefix(1);

				int32_t x_offset{};
				int32_t y_offset{};
				std::string point = match[1].str();
				std::string start = match[4].str();
				std::from_chars(x_str.data(), x_str.data() + x_str.size(), x_offset);
				std::from_chars(y_str.data(), y_str.data() + y_str.size(), y_offset);

				rel_points.insert(std::pair<std::string, rel>(point, {.start = start, .x_offset = x_offset, .y_offset = y_offset}));


				if (!rel_points_reversed.contains(start)) {
					std::vector target{point};
					rel_points_reversed.insert(std::pair(start, target));
				} else {
					rel_points_reversed[start].emplace_back(point);
				}


			} else {std::smatch match;
				std::regex_match(line, match, between);
				auto middle_point = match[1].str();
				auto start = match[2].str();
				auto end = match[3].str();
				middle_points.insert(std::pair<std::string, middle>(middle_point, {.start = start, .end = end}));


				if (!middle_point_end_reversed.contains(end)) {
					std::vector target{middle_point};
					middle_point_end_reversed.insert(std::pair(end, target));
				} else {
					middle_point_end_reversed[end].emplace_back(middle_point);
				}
				if (!middle_point_start_reversed.contains(start)) {
					std::vector target{middle_point};
					middle_point_start_reversed.insert(std::pair(start, target));
				} else {
					middle_point_start_reversed[start].emplace_back(middle_point);
				}
			}
		}
		std::set<std::string> called_points{};
		const auto shovel = find_shovel("SHOVEL", cords, rel_points, middle_points,
			rel_points_reversed, middle_point_end_reversed, middle_point_start_reversed, called_points);
		std::set<std::string> called_points_2{};
		std::println(std::cout, "Shovel at {},{}", shovel.x, shovel.y);
		const auto big_x = find_shovel("X", cords, rel_points, middle_points,
			rel_points_reversed, middle_point_end_reversed, middle_point_start_reversed, called_points_2);
		std::println(std::cout, "Barrel at {},{}", big_x.x, big_x.y);

	}
	static void part2() {
		std::ifstream input("../inputs/day7.txt");
		std::stringstream s{};
		std::string line{};
		uint32_t result = 0;
		const auto parser = std::regex(R"(\d+)");
	}
};
