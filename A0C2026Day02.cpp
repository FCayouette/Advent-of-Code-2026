import std;

struct CharPairHasher
{
	constexpr size_t operator()(const std::pair<char, char>& p) const { return (static_cast<size_t>(p.first) << 8) | p.second; }
};

int main(int argc, char* argv[])
{
	auto ChronoStart = std::chrono::high_resolution_clock::now();
	if (argc < 2)
	{
		std::cout << "Usage: AoC2026Day02.exe inputFilename\n";
		return -1;
	}

	std::ifstream in(argv[1]);
	if (!in)
	{
		std::cout << std::format("Could not open file {}.\nAborting!\n", argv[1]);
		return -1;
	}

	std::string input;
	in >> input;
	constexpr std::string_view waypoints = "roygbv";
	std::unordered_map<std::pair<char, char>, int, CharPairHasher> distances;
	for (int i = 0; i < waypoints.size(); ++i)
	{
		char start = waypoints[i];
		for (int j = 1; j <= waypoints.size(); ++j)
		{
			char end = waypoints[(i + j) % waypoints.size()];
			distances[{start, end}] = j;
		}
	}
	char cur = 'r';
	std::unordered_map<char, int> counts;
	size_t part1 = 0, part2 = 0;
	for (char c : input)
	{
		part1 += distances[{cur, c}];
		++counts[c];
		cur = c;
	}

	cur = 'r';
	part2 += counts[cur] * waypoints.size();
	counts.erase(cur);
	while (!counts.empty())
	{
		int max = 0;
		char next;
		for (char c : waypoints)
			if (int dist = distances[{cur, c}]; counts.contains(c) && dist > max)
			{
				max = dist;
				next = c;
			}
		cur = next;
		part2 += (counts[cur]-1) * waypoints.size() + max;
		counts.erase(cur);
	}

	std::cout << std::format("Part 1: {}\nPart 2: {}\n", part1, part2);
	std::cout << std::format("Duration: {}\n", std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::high_resolution_clock::now() - ChronoStart));
}