#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <stdexcept>
#include <queue>
#include <algorithm>
#include <utility>
#include <functional>

const long long INF = 1000000000000000000LL;
const int MAX_LEVEL = 4;

struct Summary {
	int k{};
	std::vector<std::vector<long long>> dist;
};
using Summaries = std::map<char, Summary>;

struct Room {
	std::vector<std::string> diagram;
	std::vector<std::string> map;
};

using Rooms = std::map<char, Room>;
using Layout = std::vector<std::string>;

const char ROOT_ROOM = 'T';
const int EXPANSIONS = 8;
const int TARGET_LEVEL = EXPANSIONS + 1;

std::vector<std::string> readBlock(std::fstream& file) {
	std::vector<std::string> block;
	std::string line;
	while (std::getline(file, line)) {
		if (line.empty()) {
			if (block.empty()) continue;
			break;
		}
		block.push_back(line);
	}
	return block;
}

Rooms parseInput(const std::string& fileName) {
	std::fstream file{fileName};
	if (!file) {
		throw std::runtime_error("Cannot open file: " + fileName);
	}
	Rooms rooms;
	std::string line;
	while (std::getline(file, line)) {
		if (line.rfind("Room \"", 0) != 0) continue;
		char name = line[6];
		Room room;
		room.diagram = readBlock(file);
		room.map = readBlock(file);
		if (room.diagram.empty() || room.diagram.size() != room.map.size()) {
			throw std::runtime_error(std::string{"Bad room: "} + name);
		}
		rooms[name] = room;
	}
	if (!rooms.count(ROOT_ROOM)) {
		throw std::runtime_error("No root room in input");
	}
	return rooms;
}

void printRooms(const Rooms& rooms) {
	for (const auto& [name, room] : rooms) {
		std::cout << "Room " << name << ":\n";
		for (const auto& row : room.diagram) std::cout << row << '\n';
		std::cout << '\n';
		for (const auto& row : room.map) std::cout << row << '\n';
		std::cout << '\n';
	}
}

Summary roomSummary(const Room& room) {
	const int n = room.map.size();
	std::vector<std::pair<int, int>> doors(4, {-1, -1});
	auto setDoor = [&](int side, int r, int c) {
		if (doors[side].first != -1) throw std::runtime_error("a room wall has several openings");
		doors[side] = {r, c};
	};
	for (int i = 0; i < n; ++i) {
		if (room.map[0][i] == '.') setDoor(0, 0, i);
		if (room.map[n - 1][i] == '.') setDoor(1, n - 1, i);
		if (room.map[i][0] == '.') setDoor(2, i, 0);
		if (room.map[i][n - 1] == '.') setDoor(3, i, n - 1);
	}
	for (const auto& d : doors) {
		if (d.first == -1) throw std::runtime_error("a room wall has no opening");
	}

	const int dr[4] = {-1, 1, 0, 0};
	const int dc[4] = {0, 0, -1, 1};
	Summary s;
	s.k = 1;
	s.dist.assign(4, std::vector<long long>(4, INF));
	for (int a = 0; a < 4; ++a) {
		std::vector<std::vector<long long>> d(n, std::vector<long long>(n, INF));
		std::queue<std::pair<int, int>> q;
		d[doors[a].first][doors[a].second] = 0;
		q.push(doors[a]);
		while (!q.empty()) {
			auto [r, c] = q.front();
			q.pop();
			for (int i = 0; i < 4; ++i) {
				int nr = r + dr[i], nc = c + dc[i];
				if (nr < 0 || nr >= n || nc < 0 || nc >= n) continue;
				if (room.map[nr][nc] != '.' || d[nr][nc] != INF) continue;
				d[nr][nc] = d[r][c] + 1;
				q.push({nr, nc});
			}
		}
		for (int b = 0; b < 4; ++b) s.dist[a][b] = d[doors[b].first][doors[b].second];
	}
	return s;
}


void checkDoors(const Rooms& rooms) {
	int col = -1, row = -1;
	for (const auto& [name, room] : rooms) {
		const int n = room.map.size();
		for (int i = 0; i < n; ++i) {
			if (room.map[0][i] == '.' || room.map[n - 1][i] == '.') {
				if (col == -1) col = i;
				if (col != i) throw std::runtime_error("doors are not aligned");
			}
			if (room.map[i][0] == '.' || room.map[i][n - 1] == '.') {
				if (row == -1) row = i;
				if (row != i) throw std::runtime_error("doors are not aligned");
			}
		}
	}
}

Summary combineMiddle(const std::vector<std::string>& diagram, const Summaries& prev) {
	const int n = diagram.size();
	if (n % 2 == 0) throw std::runtime_error("diagram size must be odd");
	const int mid = n / 2;
	const int dr[4] = {-1, 1, 0, 0};
	const int dc[4] = {0, 0, -1, 1};
	const int ends[4] = {mid * 4 + 0, ((n - 1) * n + mid) * 4 + 1, (mid * n) * 4 + 2, (mid * n + n - 1) * 4 + 3};

	Summary result;
	result.k = 1;
	result.dist.assign(4, std::vector<long long>(4, INF));
	using Item = std::pair<long long, int>;
	for (int source = 0; source < 4; ++source) {
		std::vector<long long> dist(n * n * 4, INF);
		std::priority_queue<Item, std::vector<Item>, std::greater<Item>> pq;
		dist[ends[source]] = 0;
		pq.push({0, ends[source]});
		while (!pq.empty()) {
			auto [d, node] = pq.top();
			pq.pop();
			if (d > dist[node]) continue;
			const int side = node % 4;
			const int room = node / 4;
			const int r = room / n, c = room % n;
			const Summary& s = prev.at(diagram[r][c]);
			for (int b = 0; b < 4; ++b) {
				if (s.dist[side][b] >= INF) continue;
				const int to = room * 4 + b;
				if (d + s.dist[side][b] < dist[to]) { dist[to] = d + s.dist[side][b]; pq.push({dist[to], to}); }
			}
			const int nr = r + dr[side], nc = c + dc[side];
			if (nr < 0 || nr >= n || nc < 0 || nc >= n) continue;
			const int to = (nr * n + nc) * 4 + (side ^ 1);
			if (d + 1 < dist[to]) { dist[to] = d + 1; pq.push({d + 1, to}); }
		}
		for (int t = 0; t < 4; ++t) result.dist[source][t] = dist[ends[t]];
	}
	return result;
}

long long solvePart1(const Rooms& rooms) {
	checkDoors(rooms);
	Summaries current;
	for (const auto& [name, room] : rooms) current[name] = roomSummary(room);
	long long answer = 0;
	for (int level = 0; level <= TARGET_LEVEL; ++level) {
		answer = current.at(ROOT_ROOM).dist[2][3];
		std::cout << "level " << level << ": " << answer << '\n';
		if (level == TARGET_LEVEL) break;
		Summaries next;
		for (const auto& [name, room] : rooms) next[name] = combineMiddle(room.diagram, current);
		current = std::move(next);
	}
	return answer;
}

int main() {
	try {
		auto rooms = parseInput("input12");
		printRooms(rooms);
		std::cout << solvePart1(rooms) << '\n';
	} catch (const std::exception& e) {
		std::cerr << "Error: " << e.what() << '\n';
		return 1;
	}
	return 0;
}
