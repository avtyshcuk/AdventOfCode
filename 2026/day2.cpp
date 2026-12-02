#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <algorithm>

std::unordered_map<char, int> pos{
	{'r', 6},
	{'o', 1},
	{'y', 2},
	{'g', 3},
	{'b', 4},
	{'v', 5}
};

std::string parseInput(const std::string& fileName) {
	std::ifstream file{fileName};
	if (!file) {
		throw std::runtime_error("Failed to open file: " + fileName);
	}
	std::string input;
	std::getline(file, input);
	return input;
}

int solvePart1(const std::string& program) {
	int distance{};
	int pointer{static_cast<int>(pos.size())};
	for (auto instruction : program) {
		int next = pos[instruction];
		if (next > pointer) {
			distance += next - pointer;
		} else {
			distance += pos.size() - pointer + next;
		}
		pointer = next;
	}
	return distance;
}

int solvePart2(std::string program) {
	std::sort(program.begin(), program.end(), 
			[](char a, char b) {
				return pos[a] > pos[b];
			});
	return solvePart1(program);
}

int main() {
	try {
		auto program = parseInput("input2");
		std::cout << solvePart1(program) << '\n';
		std::cout << solvePart2(program) << '\n';
	} catch (const std::exception& e) {
		std::cerr << "Error: " << e.what() << '\n';
		return 1;
	}
	return 0;
}
