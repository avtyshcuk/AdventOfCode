#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <unordered_map>

enum class DepType { EXACT, DISTANCE, BETWEEN };

struct Dependency {
	DepType type;
	std::string dep1{};
	std::string dep2{};
	int x{}, y{};
};

struct Coordinate { int x; int y; };

using DepList = std::unordered_map<std::string, Dependency>;

using Instruction = std::pair<std::string, Dependency>;
using Instructions = std::vector<Instruction>;
using Known = std::unordered_map<std::string, Coordinate>;

const long long MOD = 1'000'000'007LL;

long long power(long long b, long long e) {
	long long r = 1;
	b %= MOD;
	for (; e; e >>= 1, b = b * b % MOD) {
		if (e & 1) r = r * b % MOD;
	}
	return r;
}

DepList parseInput(const std::string& fileName) {
	std::fstream file{fileName};
	if (!file) {
		throw std::runtime_error("Cannot open file: " + fileName);
	}

	DepList depList;
	std::string line{};
	while (std::getline(file, line)) {
		std::stringstream ss{line};
		std::vector<std::string> parts;
		std::string part{};
		while (std::getline(ss, part, ' ')) {
			parts.push_back(part);
		}

		Dependency dep{};
		if (parts[2] == "at") {
			dep.type = DepType::EXACT;
			std::stringstream ss{parts[3]};
			std::string coordinate{};
			std::getline(ss, coordinate, ',');
			dep.x = std::stoi(coordinate); 
			std::getline(ss, coordinate);
			dep.y = std::stoi(coordinate); 
		} else if (parts[2][0] == '+' || parts[2][0] == '-') {
			dep.type = DepType::DISTANCE;
			dep.dep1 = parts[4];
			std::stringstream ss{parts[2]};
			std::string coordinate{};
			std::getline(ss, coordinate, ',');
			dep.x = std::stoi(coordinate); 
			std::getline(ss, coordinate);
			dep.y = std::stoi(coordinate); 
		} else if (parts[2] == "between") {
			dep.type = DepType::BETWEEN;
			dep.dep1 = parts[3];
			dep.dep2 = parts[5];
		}
		depList[parts[0]] = dep;
	}
	return depList;
}

Instructions parseInput2(const std::string& fileName) {
	std::fstream file{fileName};
	if (!file) {
		throw std::runtime_error("Cannot open file: " + fileName);
	}

	Instructions instructions;
	std::string line{};
	while (std::getline(file, line)) {
		std::stringstream ss{line};
		std::vector<std::string> parts;
		std::string part{};
		while (std::getline(ss, part, ' ')) {
			parts.push_back(part);
		}

		Dependency dep{};
		if (parts[2] == "at") {
			dep.type = DepType::EXACT;
			std::stringstream ss{parts[3]};
			std::string coordinate{};
			std::getline(ss, coordinate, ',');
			dep.x = std::stoi(coordinate); 
			std::getline(ss, coordinate);
			dep.y = std::stoi(coordinate); 
		} else if (parts[2][0] == '+' || parts[2][0] == '-') {
			dep.type = DepType::DISTANCE;
			dep.dep1 = parts[4];
			std::stringstream ss{parts[2]};
			std::string coordinate{};
			std::getline(ss, coordinate, ',');
			dep.x = std::stoi(coordinate); 
			std::getline(ss, coordinate);
			dep.y = std::stoi(coordinate); 
		} else if (parts[2] == "between") {
			dep.type = DepType::BETWEEN;
			dep.dep1 = parts[3];
			dep.dep2 = parts[5];
		}
		instructions.push_back({parts[0], dep});
	}
	return instructions;
}

Coordinate dfs(DepList depList, const std::string& location) {
	auto dep = depList[location];
	auto type = dep.type;
	switch (type) {
		case DepType::EXACT: return { dep.x, dep.y }; break;
		case DepType::DISTANCE: {
			auto dep1 = dfs(depList, dep.dep1);
			return { dep.x + dep1.x, dep.y + dep1.y, }; break;
		} break;
		case DepType::BETWEEN: {
			auto dep1 = dfs(depList, dep.dep1);
			auto dep2 = dfs(depList, dep.dep2);
			return {(dep1.x + dep2.x) / 2, (dep1.y + dep2.y) / 2}; 
		} break;
	}
	return {};
}

std::string solvePart1(const DepList& depList) {
	auto coordinate = dfs(depList, "SHOVEL");
	return std::to_string(coordinate.x) + "," + std::to_string(coordinate.y);
}

std::vector<std::string> solveSystem(const Instructions& instructions,
		const std::vector<std::string>& targets) {
	std::unordered_map<std::string, int> id;
	auto col = [&](const std::string& name) {
		if (!id.count(name)) {
			int next = id.size();
			id[name] = next;
		}
	};
	for (const auto& [name, dep] : instructions) {
		col(name);
		if (dep.type != DepType::EXACT) col(dep.dep1);
		if (dep.type == DepType::BETWEEN) col(dep.dep2);
	}
	const int n = id.size();

	std::vector<std::vector<long long>> rows;
	for (const auto& [name, dep] : instructions) {
		std::vector<long long> r(n + 2, 0);
		auto add = [&](const std::string& v, long long c) {
			int j = id[v];
			r[j] = ((r[j] + c) % MOD + MOD) % MOD;
		};
		switch (dep.type) {
			case DepType::EXACT: add(name, 1); break;
			case DepType::DISTANCE: add(name, 1); add(dep.dep1, -1); break;
			case DepType::BETWEEN: add(name, 2); add(dep.dep1, -1); add(dep.dep2, -1); break;
		}
		if (dep.type != DepType::BETWEEN) {
			r[n]     = (dep.x % MOD + MOD) % MOD;
			r[n + 1] = (dep.y % MOD + MOD) % MOD;
		}
		rows.push_back(r);
	}

	const int m = rows.size();
	std::vector<int> pivotRow(n, -1);
	int rank = 0;
	for (int c = 0; c < n && rank < m; ++c) {
		int p = -1;
		for (int i = rank; i < m; ++i) {
			if (rows[i][c]) { p = i; break; }
		}
		if (p < 0) continue;
		std::swap(rows[p], rows[rank]);

		long long inv = power(rows[rank][c], MOD - 2);
		for (auto& v : rows[rank]) v = v * inv % MOD;

		for (int i = 0; i < m; ++i) {
			if (i == rank || !rows[i][c]) continue;
			long long f = rows[i][c];
			for (int j = c; j < n + 2; ++j) {
				rows[i][j] = ((rows[i][j] - f * rows[rank][j]) % MOD + MOD) % MOD;
			}
		}
		pivotRow[c] = rank++;
	}

	auto fix = [](long long v) { return v > MOD / 2 ? v - MOD : v; };
	std::vector<std::string> result;
	for (const auto& target : targets) {
		auto it = id.find(target);
		if (it == id.end()) { result.push_back(target + ": not mentioned"); continue; }
		int c = it->second;
		int r = pivotRow[c];
		bool determined = r >= 0;
		for (int j = 0; determined && j < n; ++j) {
			if (j != c && rows[r][j]) determined = false;
		}
		if (!determined) { result.push_back(target + ": not determined"); continue; }
		result.push_back(std::to_string(fix(rows[r][n])) + "," + std::to_string(fix(rows[r][n + 1])));
	}
	return result;
}

std::string solvePart2(const Instructions& instructions) {
	auto solutions = solveSystem(instructions, {"X"});
	return solutions.front();
}

int main() {
	try {
		auto depList = parseInput("input7");
		std::cout << solvePart1(depList) << '\n';
		auto instructions = parseInput2("input7");
		std::cout << solvePart2(instructions) << '\n'; 
	} catch (const std::exception& e) {
		std::cerr << "Error: " << e.what() << '\n';
		return 1;
	}
	return 0;
}
