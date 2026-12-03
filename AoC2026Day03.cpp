import std;

int main(int argc, char* argv[])
{
	auto ChronoStart = std::chrono::high_resolution_clock::now();
	if (argc < 2)
	{
		std::cout << "Usage: AoC2026Day03.exe inputFilename\n";
		return -1;
	}

	std::ifstream in(argv[1]);
	std::string line;
	if (!in)
	{
		std::cout << std::format("Could not open file {}.\nAborting!\n", argv[1]);
		return -1;
	}

	std::vector<std::string> map;
	while (in >> line)
		map.emplace_back(std::move(line));

	size_t part1 = 0, part2 = 0;
	for (size_t i = 0; i < map.size() - 1; ++i)
		for (size_t j = 0; j < map.front().size() - 1; ++j)
			if (map[i][j] == '#')
				for (size_t x = 1, maxX = std::max(map.size() - i, map.front().size() - j); x < maxX; ++x)
				{
					if (i+x < map.size() && j+x < map.front().size() && map[i + x][j] == '#' && map[i][j + x] == '#' && map[i + x][j + x] == '#')
					{
						++part1;
						++part2;
					}
					for (size_t r = 1; r < x; ++r)
						if (long long x4 = i + x, y3 = j-r, y2 = j+x-r; x4 < map.size() && y3 >= 0 && y2 < map.front().size())
							if (size_t x2 = i + r, x3 = x4 - r, y4 = y2 - r; map[x2][y2] == '#' && map[x3][y3] == '#' && map[x4][y4] == '#')
								++part2;
				}

	std::cout << std::format("Part 1: {}\nPart 2: {}\n", part1, part2);
	std::cout << std::format("Duration: {}\n", std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::high_resolution_clock::now() - ChronoStart));
}