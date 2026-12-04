#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <unordered_set>

std::vector<std::string> parseInput(const std::string& fileName) {
	std::fstream file{fileName};
	if (!file) {
		throw std::runtime_error("Cannot open file: " + fileName);
	}

	std::vector<std::string> barcodes;
	std::string line;
	while (std::getline(file, line)) {
		barcodes.push_back(line);
	}
	return barcodes;
}

bool canPrint(const std::string& code, std::string cand) {
	int i{}, j{};
	while (i < code.length()) {
		if (code[i] != '?') {
			if (cand[j] == '?') {
				cand[j] = code[i];
			} else if (cand[j] != code[i]) {
				return false;
			}
		}
		i++;
		j = (j + 1) % cand.length();
	}
	return true;
}

int solvePart1(const std::vector<std::string>& barcodes) {
	int instructions{};
	for (const auto& barcode : barcodes) {
		for (int i = 1; i <= barcode.length(); ++i) {
			std::string cand = barcode.substr(0, i);
			if (canPrint(barcode, cand)) {
				instructions += cand.size();
				break;
			}
		}
	}

	return instructions;
}

int solvePart2(const std::vector<std::string>& barcodes) {
	std::string longBarCode{};
	for (const auto& barcode : barcodes) {
		longBarCode += barcode;
	}
	return solvePart1({longBarCode});
}

int main() {
	try {
		auto barcodes = parseInput("input4");
		std::cout << solvePart1(barcodes) << '\n';
		std::cout << solvePart2(barcodes) << '\n';
	} catch (const std::exception& e) {
		std::cerr << "Error: " << e.what() << '\n';
		return 1;
	}
	return 0;
}

