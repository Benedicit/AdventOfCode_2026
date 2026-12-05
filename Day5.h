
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
#include <stack>
#include <vector>

// Completely overkill do it with classes, but I thought doing it in a more OOP style would fit here quite well
class op {
public:
	virtual ~op() = default;
	virtual uint32_t exec(uint32_t x) = 0;
};

class append : public op {
public:
	explicit append(const uint32_t x) : n{x} {}
	[[nodiscard]] uint32_t exec(const uint32_t x) override {
		return x * 10 + n;
	}
private:
	const uint32_t n;
};

class mul : public op {
public:
	explicit mul(const uint32_t x) : n{x} {}
	[[nodiscard]] uint32_t exec(const uint32_t x) override {
		return x * n;
	}
private:
	const uint32_t n;
};

class divide :public op {
public:
	explicit divide(const uint32_t x) : n{x} {}
	[[nodiscard]] uint32_t exec(const uint32_t x) override {
		return x / n;
	}
private:
	const uint32_t n;
};

class swap :public op {
public:
	explicit swap(const uint32_t old_x, const uint32_t new_x) : old{old_x}, new_v{new_x} {}
	[[nodiscard]] uint32_t exec(const uint32_t x) override {
		std::string temp = std::to_string(x);
		uint32_t result{};
		std::ranges::replace(temp, static_cast<char>(old + '0'), static_cast<char>(new_v + '0'));
		std::from_chars(temp.data(), temp.data() + temp.size(), result);
		return result;
	}

private:
	const uint32_t old;
	const uint32_t new_v;
};

class oct :public op {
public:
	explicit oct() = default;
	[[nodiscard]] uint32_t exec(const uint32_t x) override {
		const std::string temp = std::format("{:o}", x);
		uint32_t result{};
		std::from_chars(temp.data(), temp.data() + temp.size(), result);
		return result;
	}
};

class bkps :public op {
public:
	explicit bkps () = default;
	[[nodiscard]] uint32_t exec(const uint32_t x) override {
		return x / 10;
	}
};

struct state {
	uint32_t depth;
	uint32_t x;
};

class Day5 {
	public:
	static uint32_t find_numbers(const std::vector<std::unique_ptr<op>>& operations, const uint32_t max_depth) {
		uint32_t result{};
		std::set<uint32_t> memo{};
		memo.insert(0);
		std::stack<state> states{};
		for (const auto& operation : operations) {
			const uint32_t x = operation->exec(0);
			if (!memo.contains(x)) {
				memo.insert(x);
				result += x;
				states.push({.depth = 1, .x = x});
			}
		}
		while (!states.empty()) {
			const uint32_t depth = states.top().depth;
			const uint32_t x = states.top().x;
			states.pop();
			if (depth >= max_depth) {
				continue;
			}
			for (const auto& operation : operations) {
				const uint32_t new_x = operation->exec(x);
				if (!memo.contains(new_x)) {
					if (new_x < 10000) {
						result += new_x;
						states.push({.depth = depth + 1, .x = new_x});
						memo.insert(new_x);
					}
				}
			}
		}
		return result;
	}

	static void part1() {
		std::ifstream input("../inputs/day5.txt");
		std::stringstream s;
		std::string line{};
		uint32_t result_part1{};
		uint32_t result_part2{};
		std::vector<std::unique_ptr<op>> operations;

		std::getline(input, line, '\n');
		std::regex re_append = std::regex(R"(\[(\d+)\])");
		std::regex re_div = std::regex(R"(\[/(\d+)\])");
		std::regex re_swap = std::regex(R"(\[(\d+)->(\d+)\])");
		std::regex re_mul = std::regex(R"(\[\*(\d+)\])");
		std::smatch match;
		for (std::sregex_iterator it(line.begin(), line.end(), re_append), end; it != end; ++it) {
			uint32_t x{};
			std::string temp = (*it)[1].str();
			std::from_chars(temp.data(), temp.data() + temp.size(), x);
			operations.push_back(std::make_unique<append>(x));
		}
		for (std::sregex_iterator it(line.begin(), line.end(), re_mul), end; it != end; ++it) {
			uint32_t x{};
			std::string temp = (*it)[1].str();
			std::from_chars(temp.data(), temp.data() + temp.size(), x);
			operations.push_back(std::make_unique<mul>(x));
		}
		for (std::sregex_iterator it(line.begin(), line.end(), re_div), end; it != end; ++it) {
			uint32_t x{};
			std::string temp = (*it)[1].str();
			std::from_chars(temp.data(), temp.data() + temp.size(), x);
			operations.push_back(std::make_unique<divide>(x));
		}
		for (std::sregex_iterator it(line.begin(), line.end(), re_swap), end; it != end; ++it) {
			uint32_t x{};
			uint32_t new_x{};
			std::string temp = (*it)[1].str();
			std::string temp2 = (*it)[2].str();
			std::from_chars(temp.data(), temp.data() + temp.size(), x);
			std::from_chars(temp2.data(), temp2.data() + temp2.size(), new_x);
			operations.push_back(std::make_unique<swap>(x, new_x));
		}
		operations.push_back(std::make_unique<oct>());
		operations.push_back(std::make_unique<bkps>());


		auto start_time = std::chrono::high_resolution_clock::now();
		result_part1 = find_numbers(operations, 3);
		auto end_time = std::chrono::high_resolution_clock::now();

		std::println(std::cout, "Part 1: {}",result_part1);
		std::println(std::cout, "Runtime: {}us",
					 (std::chrono::duration_cast<std::chrono::microseconds>((end_time - start_time))).count());

		start_time = std::chrono::high_resolution_clock::now();
		result_part2 = find_numbers(operations, 10000);
		end_time = std::chrono::high_resolution_clock::now();

		std::println(std::cout, "Part 2: {}",result_part2);
		std::println(std::cout, "Runtime: {}us",
					 (std::chrono::duration_cast<std::chrono::microseconds>((end_time - start_time))).count());
	}
	static void part2() {
		std::ifstream input("../inputs/day5_mock.txt");
		std::stringstream s;
		std::string line{};
		uint32_t result = 0;

		std::getline(input, line, '\n');
	}
};
