#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <stdexcept>
#include <set>
#include <queue>
#include <utility>

enum class Cell { PATH, CRYSTAL, ROBOT, SHELTER };
using Grid = std::vector<std::vector<Cell>>;
using Grids = std::vector<Grid>;

Cell toCell(char c) {
	switch (c) {
		case '.': return Cell::PATH;
		case '#': return Cell::CRYSTAL;
		case '@': return Cell::ROBOT;
		case 'S': return Cell::SHELTER;
	}
	throw std::runtime_error(std::string{"Unknown tile: "} + c);
}

char toChar(Cell cell) {
	switch (cell) {
		case Cell::PATH: return '.';
		case Cell::CRYSTAL: return '#';
		case Cell::ROBOT: return '@';
		case Cell::SHELTER: return 'S';
	}
	return '?';
}

Grids parseInput(const std::string& fileName) {
	std::fstream file{fileName};
	if (!file) {
		throw std::runtime_error("Cannot open file: " + fileName);
	}
	Grids grids;
	Grid grid;
	std::string line;
	while (std::getline(file, line)) {
		if (line.empty()) {
			if (!grid.empty()) { grids.push_back(grid); grid.clear(); }
			continue;
		}
		std::vector<Cell> row;
		for (char c : line) row.push_back(toCell(c));
		grid.push_back(row);
	}
	if (!grid.empty()) grids.push_back(grid);
	return grids;
}

void printGrids(const Grids& grids) {
	for (const auto& grid : grids) {
		for (const auto& row : grid) {
			for (Cell cell : row) std::cout << toChar(cell);
			std::cout << '\n';
		}
		std::cout << '\n';
	}
}

int shortestToShelter(const Grid& grid, int startR, int startC) {
	const int dr[4] = {-1, 1, 0, 0};
	const int dc[4] = {0, 0, -1, 1};
	const int rows = grid.size();
	const int cols = grid[0].size();
	std::vector<std::vector<int>> dist(rows, std::vector<int>(cols, -1));
	std::queue<std::pair<int, int>> q;
	dist[startR][startC] = 0;
	q.push({startR, startC});
	while (!q.empty()) {
		auto [r, c] = q.front();
		q.pop();
		if (grid[r][c] == Cell::SHELTER) return dist[r][c];
		for (int d = 0; d < 4; ++d) {
			int nr = r + dr[d], nc = c + dc[d];
			if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) continue;
			if (grid[nr][nc] == Cell::CRYSTAL || dist[nr][nc] != -1) continue;
			dist[nr][nc] = dist[r][c] + 1;
			q.push({nr, nc});
		}
	}
	return -1;
}

long long solvePart1(const Grids& grids) {
	long long product = 1;
	for (const auto& grid : grids) {
		long long total = 0;
		for (size_t r = 0; r < grid.size(); ++r) {
			for (size_t c = 0; c < grid[r].size(); ++c) {
				if (grid[r][c] != Cell::ROBOT) continue;
				int dist = shortestToShelter(grid, r, c);
				if (dist < 0) throw std::runtime_error("robot cannot reach a shelter");
				total += dist;
			}
		}
		std::cout << "region total: " << total << '\n';
		product *= total;
	}
	return product;
}

int shortestBroadcast(const Grid& grid) {
	const int dr[4] = {-1, 1, 0, 0};
	const int dc[4] = {0, 0, -1, 1};
	const int rows = grid.size();
	const int cols = grid[0].size();

	std::vector<int> start;
	for (int r = 0; r < rows; ++r) {
		for (int c = 0; c < cols; ++c) {
			if (grid[r][c] == Cell::ROBOT) start.push_back(r * cols + c);
		}
	}

	std::set<std::vector<int>> visited{start};
	std::queue<std::pair<std::vector<int>, int>> q;
	q.push({start, 0});
	while (!q.empty()) {
		auto [state, steps] = q.front();
		q.pop();

		bool allSheltered = true;
		for (int pos : state) {
			if (grid[pos / cols][pos % cols] != Cell::SHELTER) { allSheltered = false; break; }
		}
		if (allSheltered) return steps;

		for (int d = 0; d < 4; ++d) {
			std::vector<int> next = state;
			for (int& pos : next) {
				int nr = pos / cols + dr[d];
				int nc = pos % cols + dc[d];
				if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) continue;
				if (grid[nr][nc] == Cell::CRYSTAL) continue;
				pos = nr * cols + nc;
			}
			if (visited.insert(next).second) q.push({next, steps + 1});
		}
	}
	throw std::runtime_error("no broadcast sequence found");
}

long long solvePart2(const Grids& grids) {
	long long product = 1;
	for (const auto& grid : grids) {
		int steps = shortestBroadcast(grid);
		std::cout << "region steps: " << steps << '\n';
		product *= steps;
	}
	return product;
}

int main() {
	try {
		auto grids = parseInput("input10");
		printGrids(grids);
		std::cout << solvePart1(grids) << '\n';
		std::cout << solvePart2(grids) << '\n';
	} catch (const std::exception& e) {
		std::cerr << "Error: " << e.what() << '\n';
		return 1;
	}
	return 0;
}
