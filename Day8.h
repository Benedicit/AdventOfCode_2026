//
// Created by Benedikt Weis on 08.12.26.
//

#pragma once

#include <charconv>
#include <fstream>
#include <sstream>
#include <string>
#include <cmath>
#include <iostream>
#include <regex>
#include <vector>

class Day8 {
	public:
	static void part1() {
		// Included in part 1
	}
	static void part2() {
		std::ifstream input("../inputs/day8.txt");
		std::stringstream s;
		std::string line{};
		uint32_t result = 0;

		std::vector<std::string> lines;
		while (std::getline(input, line)) {
			lines.emplace_back(line);
		}

		const auto re_seed = std::regex(R"(Seed: ([a-z]+))");
		const auto re_start = std::regex(R"(Password start: (\d+))");
		const auto re_length = std::regex(R"(Password length: (\d+))");

		std::smatch match;
		std::regex_match(lines[0], match, re_seed);
		std::string seed = match[1].str();
		uint64_t init_length = seed.length();

		std::regex_match(lines[1], match, re_start);
		std::string start_str = match[1].str();
		uint32_t start{};
		std::from_chars(start_str.data(), start_str.data() + start_str.size(), start);

		std::regex_match(lines[2], match, re_length);
		std::string length_str = match[1].str();
		uint32_t length{};
		std::from_chars(length_str.data(), length_str.data() + length_str.size(), length);

		const auto start_time = std::chrono::high_resolution_clock::now();
		uint32_t n{};
		constexpr uint64_t real_start_offset      = 1e14;
		// The length of the string is following the gaussian sum formula + init seed length.
		// So we only need to build the seed till we reach the N at which the 1e14 final is reached.
		// Meaning we can rearrange the formula 1e14 = n(n+1)/2 to n = floor(0.5+sqrt(1+2*1e14))
		const uint64_t n_final      = std::floor(std::sqrt(2 * real_start_offset + 1) + 0.5);
		const uint64_t seed_length_final        = (n_final * (n_final + 1)) / 2 + init_length;
		const uint64_t seed_length_semi_final = ((n_final-1) * (n_final)) / 2 + init_length;
		const uint64_t offset          = real_start_offset - seed_length_semi_final + start;

		while (seed.length() < 2 * n_final) {
			std::string append_str = seed.substr(n, n+1);
			std::ranges::reverse(append_str);
			seed.append(append_str);
			n++;
		}

		auto append_str              = seed.substr(n_final - 1, n_final);
		std::ranges::reverse(append_str);
		auto final_string = append_str.substr(offset - 1, length);

		std::string password = seed.substr(start - 1, length);
		const auto end_time = std::chrono::high_resolution_clock::now();

		std::println(std::cout, "Password Part 1: {}", password);
		std::println(std::cout, "Final N: {}", n_final);
		std::println(std::cout, "Seed length N: {}", seed.length());
		std::println(std::cout, "Length end N-1: {}", seed_length_semi_final);
		std::println(std::cout, "Summ end: {}", seed_length_final);
		std::println(std::cout, "Password Part 2: {}", final_string);
		std::println(std::cout, "Runtime: {}us",
					 (std::chrono::duration_cast<std::chrono::microseconds>((end_time - start_time))).count());
	}

};
