import std;

int main(int argc, char* argv[])
{
	auto ChronoStart = std::chrono::high_resolution_clock::now();
	if (argc < 2)
	{
		std::cout << "Usage: AoC2026Day01.exe inputFilename\n";
		return -1;
	}

	std::ifstream in(argv[1]);
	if (!in)
	{
		std::cout << std::format("Could not open file {}.\nAborting!\n", argv[1]);
		return -1;
	}

	std::unordered_map<int, size_t> counts;
	int val;
	while (in >> val)
		counts[val]++;

	std::vector<std::pair<size_t, int>> vals;
	vals.reserve(counts.size());
	for (const auto [v, c] : counts)
		vals.emplace_back(c, v);

	std::sort(vals.begin(), vals.end());
	size_t part1 = 1, part2 = 1;
	for (int i = 1; i <= 3; ++i)
	{
		part1 *= vals.cend()[-i].second;
		part2 *= vals.cbegin()[i-1].second;
	}

	std::cout << std::format("Part 1: {}\nPart 2: {}\n", part1, part2);
	std::cout << std::format("Duration: {}\n", std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::high_resolution_clock::now() - ChronoStart));
}