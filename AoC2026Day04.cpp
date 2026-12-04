import std;

size_t FindMinInstructions(const std::string& line)
{
	const size_t length = line.length();
	for (int i = 1; i < length; ++i)
	{
		std::vector<char> pattern(i, '?');
		bool valid = true;
		for (int j = 0; valid && j < length; j += i)
			for (int k = 0; valid && k < i && j + k < length; ++k)
			{
				char l = line[j + k];
				if (l == '?') continue;
				char p = pattern[k];
				if (p == '?') pattern[k] = l;
				else if (p != l)
					valid = false;
			}
		if (valid)
			return i;
	}
	return length;
}
int main(int argc, char* argv[])
{
	auto ChronoStart = std::chrono::high_resolution_clock::now();
	if (argc < 2)
	{
		std::cout << "Usage: AoC2026Day04.exe inputFilename\n";
		return -1;
	}

	std::ifstream in(argv[1]);
	std::string line;
	if (!in)
	{
		std::cout << std::format("Could not open file {}.\nAborting!\n", argv[1]);
		return -1;
	}

	std::string full;
	size_t part1 = 0;
	while (in >> line)
	{
		full += line;
		part1 += FindMinInstructions(line);
	}

	std::cout << std::format("Part 1: {}\nPart 2: {}\n", part1, FindMinInstructions(full));
	std::cout << std::format("Duration: {}\n", std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::high_resolution_clock::now() - ChronoStart));
}