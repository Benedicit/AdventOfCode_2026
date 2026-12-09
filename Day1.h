
#pragma once
#include <algorithm>
#include <chrono>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>


class Day1 {
	static bool cmp_part1(std::pair<int, int>& a,
			std::pair<int, int>& b)
	{
		return a.second > b.second;
	}
	static bool cmp_part2(std::pair<int, int>& a,
			std::pair<int, int>& b)
	{
		return a.second < b.second;
	}
public:
	static void part1() {
		std::ifstream input("../inputs/day1.txt");
		std::stringstream s;
		std::string line{};
		std::unordered_map<int, int> count_lines;
		while (std::getline(input, line)) {
			int temp = std::stoi(line);
			if (!count_lines.contains(temp)) {
				count_lines.insert(std::pair(temp, 0));
			}
			count_lines.at(temp)++;
		}
		int temp{};
		int result_part1 = 1;
		int result_part2 = 1;
		std::vector<std::pair<int, int>> temp_vector;
		const auto start_time = std::chrono::high_resolution_clock::now();
		for (auto i : count_lines) {
			temp_vector.emplace_back(i);
		}
		std::ranges::sort(temp_vector, cmp_part1);
		for (const auto& [id, count] : temp_vector) {
			if (temp++ == 3) {
				break;
			}
			result_part1 *= id;
			std::println(std::cout, "id {} appeared {} times", id, count);

		}
		for (uint64_t i = temp_vector.size() - 1; i > temp_vector.size() - 4; --i) {
			result_part2 *= temp_vector[i].first;
			std::println(std::cout, "id {} appeared {} times", temp_vector[i].first, temp_vector[i].second);

		}
		const auto end_time = std::chrono::high_resolution_clock::now();
		std::println(std::cout, "Solution for part 1:");
		std::println(std::cout, "{}", result_part1);
		std::println(std::cout, "Solution for part 2:");
		std::println(std::cout, "{}", result_part2);

		std::println(std::cout, "Runtime: {}us", (std::chrono::duration_cast<std::chrono::microseconds>((end_time - start_time))).count());
	}

};
