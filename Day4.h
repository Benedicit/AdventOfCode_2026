#include <fstream>
#include <sstream>
#include <string>
#include <cmath>
#include <iostream>
#include <numeric>
#include <queue>
#include <ranges>
#include <boost/regex.hpp>
#include <regex>
#include <set>
#include <vector>

#pragma once

class Day4 {
public:
	// Brute force approach, depth first
	static uint32_t build_pattern(const boost::regex& test_pattern, std::string line, std::string current_pattern, uint32_t idx, uint32_t cost, uint32_t &best_cost) {
		const std::set<char> possible_chars = {'r', 'g', 'b', 'o', 'y', 'v'};

		auto const repeated_pattern = std::views::repeat(current_pattern, 10) | std::views::join | std::ranges::to<std::string>();
		if (idx == line.size() || boost::regex_match(repeated_pattern, test_pattern, boost::match_default) || cost >= best_cost) {
			return cost;
		}
		if (line[idx] == '?') {

			for (const auto& c : possible_chars) {
				auto temp = line;
				temp[idx] = c;
				const auto acc_cost = build_pattern(test_pattern, temp, current_pattern + c, idx + 1, cost + 1, best_cost);
				if (acc_cost < best_cost) {
					best_cost = acc_cost;
				}
			}
		} else {
			best_cost = build_pattern(test_pattern, line, current_pattern + line[idx], idx + 1, cost + 1, best_cost);
		}
		return best_cost;

	}
	static uint32_t find_smallest_pattern(std::string& code) {

		const uint32_t code_len = code.length();
		std::string current_result{};
		uint32_t idx = 0;
		std::string current_pattern{code[0]};

		// std::vector<bool> should never be used
		auto dirty = std::vector<uint8_t>(code_len, 0);
		uint32_t counter{1};
		while (true) {
			bool found = true;
			for (uint32_t i = idx + 1; i < code_len; i++) {
				if (code[i] == '?') {
					continue;
				}
				const auto mod = i % current_pattern.length();
				if (code[mod] == '?' && dirty[mod] == 0) {
					dirty[mod] = 1;
					current_pattern[mod] = code[i];
				} else if (code[i] != current_pattern[mod]) {
					found = false;
					break;
				}
			}
			if (found) {
				break;
			}
			// We can assume it's only a substring
			current_pattern += code[++idx];
			counter++;
			// Reset the wild cards
			std::ranges::replace(dirty, 1, 0);
		}


		return current_pattern.length();

	}

	static void part1() {
		std::ifstream input("../inputs/day4.txt");
		std::stringstream s;
		std::string line{};
		uint32_t result = 0;

		std::vector<std::string> lines;
		while (std::getline(input, line)) {
			lines.emplace_back(line);
		}
		const auto start_time = std::chrono::high_resolution_clock::now();

		for (auto& l : lines) {
			/*
			std::string p = "^" + l;
			std::ranges::replace(p,'?','.');
			boost::regex re{p + ".*"};
			result += build_pattern(re, l, "", 0, 0, best_cost);
			*/
			result += find_smallest_pattern(l);
		}

		const auto end_time = std::chrono::high_resolution_clock::now();
		std::println(std::cout, "Part 1: {}",result);
		std::println(std::cout, "Runtime: {}us",
					 (std::chrono::duration_cast<std::chrono::microseconds>((end_time - start_time))).count());

	}
	static void part2() {
		std::ifstream input("../inputs/day4.txt");
		std::stringstream s;
		std::string line{};
		uint32_t result = 0;

		std::vector<std::string> lines;
		while (std::getline(input, line)) {
			lines.emplace_back(line);
		}
		auto code = std::accumulate(lines.begin(),
						lines.end(), std::string(""));


		const auto start_time = std::chrono::high_resolution_clock::now();
		result = find_smallest_pattern(code);
		const auto end_time = std::chrono::high_resolution_clock::now();
		std::println(std::cout, "Part 2: {}",result);
		std::println(std::cout, "Runtime: {}us",
					 (std::chrono::duration_cast<std::chrono::microseconds>((end_time - start_time))).count());

	}
};
