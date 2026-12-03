#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using Forest = std::vector<std::vector<int>>;

Forest parseInput(const std::string& fileName) {
	std::ifstream file{fileName};
	if (!file) {
		throw std::runtime_error("Cannot open file: " + fileName);
	}

	std::string line{};
	Forest forest{};
	while (std::getline(file, line)) {
		std::vector<int> row(line.size(), 0);
		for (int count = 0; char c : line) {
			if (c == '#') {
				row[count] = 1;
			}
			count++;
		}
		std::cout << line << std::endl;
		forest.push_back(row);
	}
	return forest;
}

bool isSquare(const Forest& forest, int row, int colX, int colY) {
	if (forest[row][colX] != 1 || forest[row][colY] != 1) return false;

	const int n = forest.size();
	const int m = forest[0].size();
	int size = colY - colX;
	if (row + size >= n || forest[row + size][colX] != 1 || forest[row + size][colY] != 1) return false; 

	return true;
}

int solvePart1(const Forest& forest) {
	const int n = forest.size();
	const int m = forest[0].size();

	int squaresCount{};
	for (int i = 0; i < n; ++i) {
		for (int j = 0; j < m; ++j) {
			for (int k = j + 1; k < m; ++k) {
				if (isSquare(forest, i, j, k)) squaresCount++;
			}
		}	
	}

	return squaresCount;
}

bool isRotatedSquare(const Forest& forest, int lRow, int lCol, int rRow, int rCol) {
	const int n = forest.size();
	const int m = forest[0].size();

	int dx = rRow - lRow;
	int dy = rCol - lCol;

	int r2 = rRow - dy;
	int c2 = rCol + dx;
	int r3 = lRow - dy;
	int c3 = lCol + dx;

	if (r2 < 0 || r2 >= n || c2 < 0 || c2 >= m) return false;
	if (r3 < 0 || r3 >= n || c3 < 0 || c3 >= m) return false;

	return forest[r2][c2] == 1 && forest[r3][c3] == 1;
}

int solvePart2(const Forest& forest) {
	const int n = forest.size();
	const int m = forest[0].size();

	int squaresCount{};
	for (int i = 0; i < n; ++i) {
		for (int j = 0; j < m; ++j) {
			if (forest[i][j] == 0) continue;
			for (int x = i; x < n; ++x) {
				for (int y = j + 1; y < m; ++y) {
					if (forest[x][y] == 0) continue;
					if (isRotatedSquare(forest, i, j, x, y)) squaresCount++;
				}
			}
		}	
	}

	return squaresCount;

}

int main() {
	try {
		auto forest = parseInput("input3");
		std::cout << solvePart1(forest) << '\n';
		std::cout << solvePart2(forest) << '\n';
	} catch (const std::exception& e) {
		std::cerr << "Error: " << e.what() << '\n';
		return 1;
	}
	return 0;
}
