#include <iostream>
#include <fstream>
#include <map>
#include <string>
#include <vector>
#include <unordered_map>

constexpr int NUMBER_MOST_COMMON = 3;

struct Container {
	int id{};
};

std::vector<Container> parseInput(const std::string& fileName) {
	std::ifstream file{fileName};
	if (!file) {
		throw std::runtime_error("Failed to open file: " + fileName);
	}
	std::vector<Container> containers;
	std::string line;
	while (std::getline(file, line)) {
		containers.push_back({std::stoi(line)});
	}
	return containers;
}

std::unordered_map<int, int> findFreqDist(const std::vector<Container>& containers) {
	std::unordered_map<int, int> freqDist;
	for (const auto& container : containers) {
		auto id = container.id;
		freqDist[id]++;
	}
	return freqDist;
}

template <typename Compare = std::less<int>>
int findCommonMult(const std::unordered_map<int, int>& freqDist, int count, Compare comp = {}) {
	std::multimap<int, int, Compare> commonIDs(comp);
	for (const auto& [id, freq] : freqDist) {
		commonIDs.emplace(freq, id);
	}

	long long result{1};
	for (auto it = commonIDs.begin(); it != commonIDs.end() && count > 0; ++it) {
		result *= it->second;
		count--;
	}

	return result;
}

int solvePart1(const std::vector<Container>& containers) {
	return findCommonMult(findFreqDist(containers), NUMBER_MOST_COMMON, std::greater<int>{});
}

int solvePart2(const std::vector<Container>& containers) {
	return findCommonMult(findFreqDist(containers), NUMBER_MOST_COMMON);
}

int main() {
	try {
		auto containers = parseInput("input1");
		std::cout << solvePart1(containers) << '\n';
		std::cout << solvePart2(containers) << '\n';
	} catch (const std::exception& e) {
		std::cerr << "Error: " << e.what() << '\n';
		return 1;
	}
	return 0;
}
