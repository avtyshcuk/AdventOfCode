#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <stdexcept>
#include <set>
#include <algorithm>
#include <utility>

using Interval = std::pair<long long, long long>;
using Intervals = std::vector<Interval>;

enum class Op { ADD, SUB_FROM };
enum class Cond { NONE, LESS, GREATER };

struct Instruction {
	Op op;
	long long x{};
	Cond cond{Cond::NONE};
	long long y{};
};

using Program = std::vector<Instruction>;

Program parseInput(const std::string& fileName) {
	std::fstream file{fileName};
	if (!file) {
		throw std::runtime_error("Cannot open file: " + fileName);
	}
	Program program;
	std::string line;
	while (std::getline(file, line)) {
		if (line.empty()) continue;
		std::stringstream ss{line};
		std::vector<std::string> parts;
		std::string part;
		while (ss >> part) parts.push_back(part);

		Instruction ins{};
		if (parts[2] == "acc") { ins.op = Op::ADD; ins.x = std::stoll(parts[4]); }
		else { ins.op = Op::SUB_FROM; ins.x = std::stoll(parts[2]); }
		if (parts.size() > 5) {
			ins.cond = parts[7] == "<" ? Cond::LESS : Cond::GREATER;
			ins.y = std::stoll(parts[8]);
		}
		program.push_back(ins);
	}
	return program;
}

long long run(const Program& program, long long acc) {
	for (const auto& ins : program) {
		if (ins.cond == Cond::LESS && !(acc < ins.y)) continue;
		if (ins.cond == Cond::GREATER && !(acc > ins.y)) continue;
		acc = ins.op == Op::ADD ? acc + ins.x : ins.x - acc;
	}
	return acc;
}

long long solvePart1(const Program& program) {
	return run(program, 2026);
}

Intervals normalize(Intervals v) {
	std::sort(v.begin(), v.end());
	Intervals out;
	for (auto [lo, hi] : v) {
		if (!out.empty() && lo <= out.back().second + 1) out.back().second = std::max(out.back().second, hi);
		else out.push_back({lo, hi});
	}
	return out;
}

Intervals undo(const Intervals& v, const Instruction& ins) {
	Intervals out;
	for (auto [lo, hi] : v) {
		if (ins.op == Op::ADD) out.push_back({lo - ins.x, hi - ins.x});
		else out.push_back({ins.x - hi, ins.x - lo});
	}
	return out;
}

Intervals clip(const Intervals& v, const Instruction& ins, bool wantHolds) {
	Intervals out;
	for (auto [lo, hi] : v) {
		if (ins.cond == Cond::LESS) {
			if (wantHolds) hi = std::min(hi, ins.y - 1);
			else lo = std::max(lo, ins.y);
		} else if (ins.cond == Cond::GREATER) {
			if (wantHolds) lo = std::max(lo, ins.y + 1);
			else hi = std::min(hi, ins.y);
		}
		if (lo <= hi) out.push_back({lo, hi});
	}
	return out;
}

long long countLocations(const Program& program, long long target) {
	Intervals values{{target, target}};
	for (auto it = program.rbegin(); it != program.rend(); ++it) {
		const Instruction& ins = *it;
		Intervals before = clip(undo(values, ins), ins, true);
		if (ins.cond != Cond::NONE) {
			Intervals skipped = clip(values, ins, false);
			before.insert(before.end(), skipped.begin(), skipped.end());
		}
		values = normalize(before);
	}
	long long count = 0;
	for (auto [lo, hi] : values) count += hi - lo + 1;
	return count;
}

long long solvePart2(const Program& program) {
	return countLocations(program, 2026);
}

int main() {
	try {
		auto program = parseInput("input11");
		std::cout << solvePart1(program) << '\n';
		std::cout << solvePart2(program) << '\n';
	} catch (const std::exception& e) {
		std::cerr << "Error: " << e.what() << '\n';
		return 1;
	}
	return 0;
}
