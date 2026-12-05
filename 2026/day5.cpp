#include <algorithm>
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <numeric>
#include <unordered_set>

enum class Type {
	APPEND,
	MULTIPLY,
	DIVIDE,
	REPLACE,
	OCTAL,
	BACKSPACE
};

struct Button {
	Type type;
	int op1;
	int op2;
};

std::vector<Button> parseInput(const std::string& fileName) {
	std::ifstream file{fileName};
	if (!file) {
		throw std::runtime_error("Cannot open file: " + fileName);
	}
	std::string line{};
	std::getline(file, line);
	std::stringstream ss{line};
	std::string part{};
	std::vector<Button> buttons;
	while (std::getline(ss, part, ' ')) {
		if (part.length() == 3) {
			buttons.push_back({Type::APPEND, part[1] - '0'});
		} else if (part[1] == '*') {
			buttons.push_back({Type::MULTIPLY, part[2] - '0'});
		} else if (part[1] == '/') {
			buttons.push_back({Type::DIVIDE, part[2] - '0'});
		} else if (part[2] == '-') {
			buttons.push_back({Type::REPLACE, part[1] - '0', part[4] - '0'});
		} else if (part == "[oct]") {
			buttons.push_back({Type::OCTAL});
		} else if (part == "[bksp]") {
			buttons.push_back({Type::BACKSPACE});
		}
	}
	return buttons;
}

void append(std::string& s, int op) {
	if (s == "0") {
		s = std::to_string(op);
	} else {
		s += std::to_string(op);
	}
}

void multiply(std::string& s, int op) {
	int value = std::stoi(s);
	s = std::to_string(value * op);
}

void divide(std::string& s, int op) {
	int value = std::stoi(s);
	s = std::to_string(value / op);
}

void replace(std::string& s, int op1, int op2) {
	std::replace(s.begin(), s.end(), static_cast<char>('0' + op1), static_cast<char>('0' + op2));
}

void octal(std::string& s) {
	std::ostringstream os;
    	os << std::oct << std::stoull(s);
    	s = os.str();
}

void backspace(std::string& s) {
	if (s.length() == 1) {
		s = "0";
		return;
	}
	s.pop_back();
}
	
int pressButton(Button b, int value) {
	std::string s = std::to_string(value);
	switch (b.type) {
		case Type::APPEND: append(s, b.op1); break;
		case Type::MULTIPLY: multiply(s, b.op1); break; 
		case Type::DIVIDE: divide(s, b.op1); break;
		case Type::REPLACE: replace(s, b.op1, b.op2); break;
		case Type::OCTAL: octal(s); break;
		case Type::BACKSPACE: backspace(s); break;
	}
	return std::stoi(s);
}

void dfs(const std::vector<Button>& buttons, int current, int step, std::unordered_set<int>& uniq) {
	uniq.insert(current);
	if (step == 0) return;
	for (auto button : buttons) {
		dfs(buttons, pressButton(button, current), step - 1, uniq);
	}
}

void dfs2(const std::vector<Button>& buttons, int current, std::unordered_set<int>& uniq) {
	if (uniq.count(current) || std::to_string(current).length() > 4) return;
	uniq.insert(current);
	for (auto button : buttons) {
		dfs2(buttons, pressButton(button, current), uniq);
	}
}

int solvePart1(const std::vector<Button>& buttons) {
	std::unordered_set<int> uniq;
	dfs(buttons, 0, 3, uniq);
	return std::accumulate(uniq.begin(), uniq.end(), 0);
}

int solvePart2(const std::vector<Button>& buttons) {
	std::unordered_set<int> uniq;
	dfs2(buttons, 0, uniq);
	return std::accumulate(uniq.begin(), uniq.end(), 0);
}

int main() {
	try {
		auto buttons = parseInput("input5");
		std::cout << solvePart1(buttons) << '\n';
		std::cout << solvePart2(buttons) << '\n';
	} catch (const std::exception& e) {
		std::cerr << "Error: " << e.what() << '\n';
		return 1;
	}
	return 0;
}
