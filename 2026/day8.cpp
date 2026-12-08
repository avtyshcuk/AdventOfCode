#include <iostream>
#include <cmath>
#include <string>
#include <fstream>
#include <sstream>
#include <algorithm>

struct PasswordCtx {
	std::string seed{};
	long long start{};
	long long length{};
};

PasswordCtx parseInput(const std::string& fileName) {
	std::ifstream file{fileName};
	if (!file) {
		throw std::runtime_error("Cannot open file: " + fileName);
	}

	PasswordCtx passCtx{};
	std::string line;
	std::getline(file, line);
	std::stringstream ss{line};
	std::getline(ss, line, ':');
	ss >> std::ws;
	std::getline(ss, passCtx.seed);

	ss.clear();
	std::getline(file, line);
	ss.str(line);
	std::getline(ss, line, ':');
	ss >> std::ws;
	std::getline(ss, line);
	passCtx.start = std::stoll(line);

	ss.clear();
	std::getline(file, line);
	ss.str(line);
	std::getline(ss, line, ':');
	ss >> std::ws;
	std::getline(ss, line);
	passCtx.length = std::stoll(line);

	return passCtx;
}

std::string solvePart1(PasswordCtx ctx) {
	int step{};
	std::string pass{ctx.seed};
	while (pass.length() < ctx.start + ctx.length) {
		std::string suffix = pass.substr(step, step + 1);
		std::reverse(suffix.begin(), suffix.end());
		pass += suffix;
		step++;
	}
	return pass.substr(ctx.start - 1, ctx.length);
}

std::string solvePart2(PasswordCtx ctx) {
	long long L = ctx.seed.length();
	std::string pass{};
	for (int i = 0; i < ctx.length; ++i) {
		long long p = 100000000000000 + ctx.start + i;
		while (p > L) {
			long long N = static_cast<long long>(std::sqrt(2.0 * (p - L)));
			while (L + N*(N+1)/2 < p) ++N;
			while (N > 1 && L + (N-1)*N/2 >= p) --N;

			long long before = L + (N-1)*N/2;
			long long k = p - before - 1;
			p = 2*N - 1 - k;
		}
		pass += ctx.seed[p - 1];
	}
	return pass;
}

int main() {
	try {
		auto passCtx = parseInput("input8");
		std::cout << solvePart1(passCtx) << '\n';
		std::cout << solvePart2(passCtx) << '\n';
	} catch (const std::exception& e) {
		std::cerr << "Error: " << e.what() << '\n';
		return 1;
	}
	return 0;
}
