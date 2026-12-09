#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <stdexcept>
#include <numeric>

enum class GridCell {
	OBSTRUCTION,   
	DAMAGED,       
	VERTICAL,      
	HORIZONTAL,    
	CORNER_F,      
	CORNER_7,      
	CORNER_L,      
	CORNER_J       
};

enum class Direction { UP, DOWN, LEFT, RIGHT };
enum class Need { MUST, MUST_NOT, UNKNOWN };

struct Connects {
	bool up{};
	bool down{};
	bool left{};
	bool right{};
};

using Grid = std::vector<std::vector<GridCell>>;

GridCell toCell(char c) {
	switch (c) {
		case '#': return GridCell::OBSTRUCTION;
		case '.': return GridCell::DAMAGED;
		case '|': return GridCell::VERTICAL;
		case '-': return GridCell::HORIZONTAL;
		case 'F': return GridCell::CORNER_F;
		case '7': return GridCell::CORNER_7;
		case 'L': return GridCell::CORNER_L;
		case 'J': return GridCell::CORNER_J;
	}
	throw std::runtime_error(std::string{"Unknown tile: "} + c);
}

char toChar(GridCell cell) {
	switch (cell) {
		case GridCell::OBSTRUCTION: return '#';
		case GridCell::DAMAGED:     return '.';
		case GridCell::VERTICAL:    return '|';
		case GridCell::HORIZONTAL:  return '-';
		case GridCell::CORNER_F:    return 'F';
		case GridCell::CORNER_7:    return '7';
		case GridCell::CORNER_L:    return 'L';
		case GridCell::CORNER_J:    return 'J';
	}
	return '?';
}

Grid parseInput(const std::string& fileName) {
	std::fstream file{fileName};
	if (!file) {
		throw std::runtime_error("Cannot open file: " + fileName);
	}
	Grid grid;
	std::string line;
	while (std::getline(file, line)) {
		if (line.empty()) continue;
		std::vector<GridCell> row;
		for (char c : line) row.push_back(toCell(c));
		grid.push_back(row);
	}
	return grid;
}


Connects connections(GridCell cell) {
	switch (cell) {
		case GridCell::VERTICAL: return {true,  true,  false, false};
		case GridCell::HORIZONTAL: return {false, false, true,  true};
		case GridCell::CORNER_F: return {false, true,  false, true};
		case GridCell::CORNER_7: return {false, true,  true,  false};
		case GridCell::CORNER_L: return {true,  false, false, true};
		case GridCell::CORNER_J: return {true,  false, true,  false};
		case GridCell::OBSTRUCTION:
		case GridCell::DAMAGED: return {};
	}
	return {};
}


bool connectsTo(const Connects& c, Direction dir) {
	switch (dir) {
		case Direction::UP: return c.up;
		case Direction::DOWN: return c.down;
		case Direction::LEFT: return c.left;
		case Direction::RIGHT: return c.right;
	}
	return false;
}

Direction opposite(Direction dir) {
	switch (dir) {
		case Direction::UP: return Direction::DOWN;
		case Direction::DOWN: return Direction::UP;
		case Direction::LEFT: return Direction::RIGHT;
		case Direction::RIGHT: return Direction::LEFT;
	}
	return dir;
}

Need neighbourNeed(const Grid& grid, int row, int col, Direction dir) {
	int nr = row;
	int nc = col;
	switch (dir) {
		case Direction::UP: --nr; break;
		case Direction::DOWN: ++nr; break;
		case Direction::LEFT: --nc; break;
		case Direction::RIGHT: ++nc; break;
	}

	if (nr < 0 || nr >= static_cast<int>(grid.size())) return Need::MUST_NOT;    
	if (nc < 0 || nc >= static_cast<int>(grid[nr].size())) return Need::MUST_NOT;  

	GridCell neighbour = grid[nr][nc];
	if (neighbour == GridCell::OBSTRUCTION) return Need::MUST_NOT;
	if (neighbour == GridCell::DAMAGED) return Need::UNKNOWN;

	return connectsTo(connections(neighbour), opposite(dir)) ? Need::MUST : Need::MUST_NOT;
}

long long solvePart1(Grid grid) {
	if (grid.empty()) return 0;
	const int rows = static_cast<int>(grid.size());
	const int cols = static_cast<int>(grid[0].size());
	const GridCell shapes[] = {GridCell::VERTICAL, GridCell::HORIZONTAL, GridCell::CORNER_F,
	                           GridCell::CORNER_7, GridCell::CORNER_L, GridCell::CORNER_J};

	// the board edge counts as an obstruction
	auto cellAt = [&](int r, int c) -> GridCell {
		if (r < 0 || r >= rows || c < 0 || c >= cols) return GridCell::OBSTRUCTION;
		return grid[r][c];
	};

	// what a neighbour says about us: -1 = unknown, 0 = must not connect, 1 = must connect
	auto need = [](GridCell neighbour, bool pointsBackAtUs) {
		if (neighbour == GridCell::DAMAGED) return -1;
		return pointsBackAtUs ? 1 : 0;
	};

	bool changed = true;
	while (changed) {
		changed = false;
		for (int r = 0; r < rows; ++r) {
			for (int c = 0; c < cols; ++c) {
				if (grid[r][c] != GridCell::DAMAGED) continue;

				GridCell up    = cellAt(r - 1, c);
				GridCell down  = cellAt(r + 1, c);
				GridCell left  = cellAt(r, c - 1);
				GridCell right = cellAt(r, c + 1);
				int needUp    = need(up,    connections(up).down);
				int needDown  = need(down,  connections(down).up);
				int needLeft  = need(left,  connections(left).right);
				int needRight = need(right, connections(right).left);

				int fits = 0;
				GridCell fitting = GridCell::DAMAGED;
				for (GridCell shape : shapes) {
					Connects k = connections(shape);
					bool ok = (needUp    == -1 || needUp    == k.up)
					       && (needDown  == -1 || needDown  == k.down)
					       && (needLeft  == -1 || needLeft  == k.left)
					       && (needRight == -1 || needRight == k.right);
					if (ok) {
						++fits;
						fitting = shape;
					}
				}
				if (fits == 1) {
					grid[r][c] = fitting;
					changed = true;
				}
			}
		}
	}

	auto baseTime = [](GridCell cell) -> int {
		switch (cell) {
			case GridCell::VERTICAL:   return 2;
			case GridCell::HORIZONTAL: return 3;
			case GridCell::CORNER_F:   return 5;
			case GridCell::CORNER_7:   return 7;
			case GridCell::CORNER_L:   return 11;
			case GridCell::CORNER_J:   return 13;
			case GridCell::OBSTRUCTION:
			case GridCell::DAMAGED:    return 0;
		}
		return 0;
	};

	long long total = 0;
	for (int r = 0; r < rows; ++r) {
		for (int c = 0; c < cols; ++c) {
			total += baseTime(grid[r][c]) * (1LL + r + 1000LL * c);
		}
	}
	return total;
}

GridCell cellAt(const Grid& grid, int r, int c) {
	if (r < 0 || r >= static_cast<int>(grid.size()) || c < 0 || c >= static_cast<int>(grid[0].size())) return GridCell::OBSTRUCTION;
	return grid[r][c];
}

std::vector<GridCell> fittingShapes(const Grid& grid, int r, int c) {
	static const GridCell shapes[] = {GridCell::VERTICAL, GridCell::HORIZONTAL, GridCell::CORNER_F, GridCell::CORNER_7, GridCell::CORNER_L, GridCell::CORNER_J};
	auto need = [](GridCell neighbour, bool pointsBackAtUs) {
		if (neighbour == GridCell::DAMAGED) return -1;
		return pointsBackAtUs ? 1 : 0;
	};

	GridCell up = cellAt(grid, r - 1, c);
	GridCell down = cellAt(grid, r + 1, c);
	GridCell left = cellAt(grid, r, c - 1);
	GridCell right = cellAt(grid, r, c + 1);
	int needUp = need(up, connections(up).down);
	int needDown = need(down, connections(down).up);
	int needLeft = need(left, connections(left).right);
	int needRight = need(right, connections(right).left);

	std::vector<GridCell> result;
	for (GridCell shape : shapes) {
		Connects k = connections(shape);
		if ((needUp == -1 || needUp == k.up)
		 && (needDown == -1 || needDown == k.down)
		 && (needLeft == -1 || needLeft == k.left)
		 && (needRight == -1 || needRight == k.right)) {
			result.push_back(shape);
		}
	}
	return result;
}

bool fillForced(Grid& grid) {
	bool changed = true;
	while (changed) {
		changed = false;
		for (size_t r = 0; r < grid.size(); ++r) {
			for (size_t c = 0; c < grid[r].size(); ++c) {
				if (grid[r][c] != GridCell::DAMAGED) continue;
				auto fits = fittingShapes(grid, r, c);
				if (fits.empty()) return false;
				if (fits.size() == 1) { grid[r][c] = fits[0]; changed = true; }
			}
		}
	}
	return true;
}

bool singleLoop(const Grid& grid) {
	const int dr[4] = {-1, 1, 0, 0};
	const int dc[4] = {0, 0, -1, 1};

	int total = 0;
	int startR = -1, startC = -1;
	for (size_t r = 0; r < grid.size(); ++r) {
		for (size_t c = 0; c < grid[r].size(); ++c) {
			if (grid[r][c] == GridCell::OBSTRUCTION) continue;
			if (startR < 0) { startR = r; startC = c; }
			++total;
		}
	}
	if (total == 0) return false;

	int r = startR, c = startC;
	int cameFrom = -1;
	int steps = 0;
	do {
		Connects k = connections(grid[r][c]);
		const bool dirs[4] = {k.up, k.down, k.left, k.right};
		int next = -1;
		for (int d = 0; d < 4; ++d) {
			if (dirs[d] && d != cameFrom) { next = d; break; }
		}
		if (next < 0) return false;
		r += dr[next];
		c += dc[next];
		cameFrom = next ^ 1;
		++steps;
	} while (r != startR || c != startC);

	return steps == total;
}

bool closesEarly(const Grid& grid) {
	const int rows = grid.size();
	const int cols = grid[0].size();
	int total = 0;
	std::vector<int> parent(rows * cols), count(rows * cols, 1);
	std::iota(parent.begin(), parent.end(), 0);
	auto find = [&](int x) {
		while (parent[x] != x) { parent[x] = parent[parent[x]]; x = parent[x]; }
		return x;
	};
	for (int r = 0; r < rows; ++r) {
		for (int c = 0; c < cols; ++c) {
			if (grid[r][c] != GridCell::OBSTRUCTION) ++total;
		}
	}
	for (int r = 0; r < rows; ++r) {
		for (int c = 0; c < cols; ++c) {
			Connects k = connections(grid[r][c]);
			const int self = r * cols + c;
			const int others[2] = {k.right && connections(cellAt(grid, r, c + 1)).left ? self + 1 : -1,
			                       k.down && connections(cellAt(grid, r + 1, c)).up ? self + cols : -1};
			for (int other : others) {
				if (other < 0) continue;
				int a = find(self), b = find(other);
				if (a == b) { if (count[a] != total) return true; continue; }
				if (count[a] < count[b]) std::swap(a, b);
				parent[b] = a;
				count[a] += count[b];
			}
		}
	}
	return false;
}

bool fillForced(Grid& grid, std::vector<std::pair<int, int>> work) {
	while (!work.empty()) {
		auto [r, c] = work.back();
		work.pop_back();
		if (cellAt(grid, r, c) != GridCell::DAMAGED) continue;
		auto fits = fittingShapes(grid, r, c);
		if (fits.empty()) return false;
		if (fits.size() == 1) {
			grid[r][c] = fits[0];
			work.insert(work.end(), {{r - 1, c}, {r + 1, c}, {r, c - 1}, {r, c + 1}});
		}
	}
	return true;
}

bool search(Grid& grid) {
	const int rows = grid.size();
	for (int r = 0; r < rows; ++r) {
		for (int c = 0; c < static_cast<int>(grid[r].size()); ++c) {
			if (grid[r][c] != GridCell::DAMAGED) continue;
			for (GridCell shape : fittingShapes(grid, r, c)) {
				Grid attempt = grid;
				attempt[r][c] = shape;
				if (fillForced(attempt, {{r - 1, c}, {r + 1, c}, {r, c - 1}, {r, c + 1}}) && !closesEarly(attempt) && search(attempt)) { grid = attempt; return true; }
			}
			return false;
		}
	}
	return true;
}

long long solvePart2(Grid grid) {
	std::vector<std::pair<int, int>> all;
	for (int r = 0; r < static_cast<int>(grid.size()); ++r) {
		for (int c = 0; c < static_cast<int>(grid[r].size()); ++c) all.push_back({r, c});
	}
	if (!fillForced(grid, all) || closesEarly(grid) || !search(grid)) throw std::runtime_error("no single-loop repair exists");

	auto baseTime = [](GridCell cell) -> int {
		switch (cell) {
			case GridCell::VERTICAL: return 2;
			case GridCell::HORIZONTAL: return 3;
			case GridCell::CORNER_F: return 5;
			case GridCell::CORNER_7: return 7;
			case GridCell::CORNER_L: return 11;
			case GridCell::CORNER_J: return 13;
			case GridCell::OBSTRUCTION: case GridCell::DAMAGED: return 0;
		}
		return 0;
	};
	long long total = 0;
	for (size_t r = 0; r < grid.size(); ++r) {
		for (size_t c = 0; c < grid[r].size(); ++c) {
			total += baseTime(grid[r][c]) * (1LL + r + 1000LL * c);
		}
	}
	return total;
}

int main() {
	try {
		auto grid = parseInput("input9");
		std::cout << solvePart1(grid) << '\n';
		std::cout << solvePart2(grid) << '\n';
	} catch (const std::exception& e) {
		std::cerr << "Error: " << e.what() << '\n';
		return 1;
	}
	return 0;
}
