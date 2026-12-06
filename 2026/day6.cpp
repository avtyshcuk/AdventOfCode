#include <iostream>
#include <fstream>
#include <unordered_map>
#include <unordered_set>
#include <queue>
#include <string>
#include <sstream>
#include <algorithm>
#include <cstdlib>

using AdjList = std::unordered_map<int, std::unordered_set<int>>;
struct NodeDist { int node; int distance; };
struct Anchor { int x; int y; };

AdjList parseInput(const std::string& fileName) {
	std::fstream file{fileName};
	if (!file) {
		throw std::runtime_error("Cannot open file: " + fileName);
	}
	AdjList adjList;
	std::string line;
	while (std::getline(file, line)) {
		std::stringstream ss{line};
		std::string node, list;
		std::getline(ss, node, '-');
		std::getline(ss, list);

		int nodeValue = std::stoi(node);
		std::stringstream listStream{list};
		std::string adjNode;
		while (std::getline(listStream, adjNode, ',')) {
			int adjNodeValue = std::stoi(adjNode);
			adjList[nodeValue].insert(adjNodeValue);
			adjList[adjNodeValue].insert(nodeValue);
		}
	}
	return adjList;
}

int solvePart1(AdjList adjList) {
	std::unordered_set<int> leaves;
	for (const auto& [node, adjNodes] : adjList) {
		if (adjNodes.size() < 4) {
			leaves.insert(node);
		}
	}
	while (leaves.size() != 1) {
		std::unordered_set<int> newLeaves;
		for (int leaf : leaves) {
			for (int adjNode : adjList[leaf]) {
				if (adjList[adjNode].size() == 4) {
					newLeaves.insert(adjNode);
				}
				adjList[adjNode].erase(leaf);
			}
			adjList.erase(leaf);
		}
		leaves = newLeaves;
	}
	return *leaves.begin();
}

std::string key(int x, int y) {
    return std::to_string(x) + "," + std::to_string(y);
}

int manhattan(Anchor a, Anchor b) {
	return std::abs(a.x - b.x) + std::abs(a.y - b.y);
}

Anchor parse(const std::string& s) {
	std::stringstream ss{s};
	std::string x, y;
	std::getline(ss, x, ',');
	std::getline(ss, y);
	return {std::stoi(x), std::stoi(y)};
}

std::unordered_map<int, int> bfsAll(const AdjList& adjList, int start) {
	std::unordered_map<int, int> dist{{start, 0}};
	std::queue<int> q;
	q.push(start);
	while (!q.empty()) {
		int node = q.front();
		q.pop();
		for (int neigh : adjList.at(node)) {
			if (!dist.count(neigh)) {
				dist[neigh] = dist[node] + 1;
				q.push(neigh);
			}
		}
	}
	return dist;
}

std::unordered_set<std::string> generateCandidates(Anchor anchor, int dist) {
	std::unordered_set<std::string> candidates;
	for (int dx = -dist; dx <= dist; ++dx) {
		int dy = dist - std::abs(dx);
		candidates.insert(key(anchor.x + dx, anchor.y + dy));
		candidates.insert(key(anchor.x + dx, anchor.y - dy));
	}
	return candidates;
}

std::vector<Anchor> locate(int node,
		const std::vector<std::unordered_map<int, int>>& dist,
		const std::vector<Anchor>& pos) {
	auto cand1 = generateCandidates(pos[0], dist[0].at(node));
	auto cand2 = generateCandidates(pos[1], dist[1].at(node));
	auto cand3 = generateCandidates(pos[2], dist[2].at(node));
	std::vector<Anchor> result;
	for (const auto& cand : cand1) {
		if (cand2.count(cand) && cand3.count(cand)) result.push_back(parse(cand));
	}
	return result;
}

std::string solvePart2(AdjList& adjList) {
	const int target = 7;
	const std::vector<int> anchors{1, 2, 3};
	const std::vector<Anchor> pos{{11, 20}, {10, 22}, {12, 20}};

	std::vector<std::unordered_map<int, int>> dist;
	for (int anchor : anchors) dist.push_back(bfsAll(adjList, anchor));

	auto candidates = locate(target, dist, pos);

	std::vector<int> corners;
	for (const auto& [node, adjNodes] : adjList) {
		if (adjNodes.size() == 2) corners.push_back(node);
	}
	
	auto fromTarget = bfsAll(adjList, target);

	std::vector<int> cornerDist;
	std::vector<std::vector<Anchor>> cornerSpots;
	for (int corner : corners) {
		cornerDist.push_back(fromTarget.at(corner));
		cornerSpots.push_back(locate(corner, dist, pos));
	}

	std::vector<std::string> survivors;
	for (Anchor p : candidates) {
		bool ok = true;
		for (size_t i = 0; i < corners.size() && ok; ++i) {
			bool resolved = false;
			for (Anchor q : cornerSpots[i]) {
				if (manhattan(q, p) == cornerDist[i]) {
					resolved = true;
					break;
				}
			}
			ok = resolved;
		}
		if (ok) survivors.push_back(key(p.x, p.y));
	}

	if (survivors.size() != 1) return "survivors: " + std::to_string(survivors.size());
	return survivors[0];
}

int main() {
	try {
		auto adjList = parseInput("input6");
		std::cout << solvePart1(adjList) << '\n';
		std::cout << solvePart2(adjList) << '\n';
	} catch (const std::exception& e) {
		std::cerr << "Error: " << e.what() << '\n';
		return 1;
	}
	return 0;
}
