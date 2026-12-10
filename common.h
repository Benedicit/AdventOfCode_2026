#pragma once
#include <array>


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
