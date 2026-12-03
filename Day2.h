
#pragma once

#include <fstream>
#include <sstream>
#include <string>
#include <cmath>
#include <unordered_map>

class Day2 {
public:
	static void part1() {

		std::ifstream input("../inputs/day2.txt");
		std::stringstream s;
		std::string line{};
		int32_t result_part1 = 0;

		int32_t current_idx = 0;
		while (std::getline(input, line)) {
		}
		const auto start_time = std::chrono::high_resolution_clock::now();
		for (auto instr: line) {
			int32_t instr_pos{};
			switch (instr) {
				case 'r': instr_pos = 0; break;
				case 'o': instr_pos = 1; break;
				case 'y': instr_pos = 2; break;
				case 'g': instr_pos = 3; break;
				case 'b': instr_pos = 4; break;
				case 'v': instr_pos = 5; break;

			}
			int32_t rel_pos = current_idx % 6;
			if (instr_pos <= rel_pos) {
				instr_pos += 6;
			}
			result_part1 += instr_pos - rel_pos;
			current_idx = result_part1;

		}
		const auto end_time = std::chrono::high_resolution_clock::now();

		std::println(std::cout, "Part 1: {}, Runtime: {}us", result_part1, (std::chrono::duration_cast<std::chrono::microseconds>((end_time - start_time))).count());

	}

	static void part2() {

		std::ifstream input("../inputs/day2.txt");
		std::stringstream s;
		std::string line{};
		int32_t result_part2 = 0;

		int32_t current_idx = 0;
		while (std::getline(input, line)) {
		}
		const auto start_time = std::chrono::high_resolution_clock::now();
		std::array counter {
			0,0,0,0,0,0
		};
		std::array order {
			0,5,4,3,2,1
		};
		for (auto instr: line) {
			int32_t instr_pos{};
			switch (instr) {
				case 'r': instr_pos = 0; break;
				case 'o': instr_pos = 1; break;
				case 'y': instr_pos = 2; break;
				case 'g': instr_pos = 3; break;
				case 'b': instr_pos = 4; break;
				case 'v': instr_pos = 5; break;
			}
			counter[instr_pos]++;

		}
		// You could build a string and give that to part 1, but this is much faster as the order is completely static
		for (const auto i : order) {
			if (counter[i] != 0) {
				const int32_t rel_pos = current_idx % 6;
				// Move first to new position
				if (i <= rel_pos) {
					result_part2 += i + 6 - rel_pos;
				} else {
					result_part2 += i - rel_pos;
				}

				current_idx = i;

				// Afterwards it's going distance 6 for the remaining times the symbol appears
				result_part2 += (counter[i] - 1) * 6;
			}

		}
		const auto end_time = std::chrono::high_resolution_clock::now();

		std::println(std::cout, "Part 2: {}, Runtime: {}us", result_part2, (std::chrono::duration_cast<std::chrono::microseconds>((end_time - start_time))).count());

	}
};
