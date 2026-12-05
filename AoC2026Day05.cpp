import std;

enum class OP: char
{
	NUM,
	MUL,
	DIV, // BKSP is equivalent to DIV 10
	REP,
	OCT,
};
struct Inst
{
	size_t val1 = {}, val2 = {};
	OP op = OP::NUM;
};

int main(int argc, char* argv[])
{
	auto ChronoStart = std::chrono::high_resolution_clock::now();
	if (argc < 2)
	{
		std::cout << "Usage: AoC2026Day05.exe inputFilename\n";
		return -1;
	}

	std::ifstream in(argv[1]);
	std::string line;
	if (!in)
	{
		std::cout << std::format("Could not open file {}.\nAborting!\n", argv[1]);
		return -1;
	}

	std::vector<Inst> instructions;
	while (in >> line)
	{
		line = line.substr(1, line.length() - 2);
		if (line.size() == 1)
			instructions.emplace_back(line[0] - '0', 0, OP::NUM);
		else if (line[0] == '*')
			instructions.emplace_back((line[1] - '0'), 0, OP::MUL);
		else if (line[0] == '/')
			instructions.emplace_back((line[1] - '0'), 0, OP::DIV);
		else if (line[1] == '-')
			instructions.emplace_back(line[0], line[3], OP::REP);
		else if (line[0] == 'o')
			instructions.emplace_back(0, 0, OP::OCT);
		else instructions.emplace_back(10, 0, OP::DIV);
	}

	std::unordered_set<size_t> possibleValues = { 0 }, current = possibleValues, next;
	size_t iteration = 0, part1 = 0;
	while(!current.empty())
	{	
		for (size_t v : current)
			for (const Inst& i : instructions)
			{
				if (!v)
				{
					if (i.op != OP::NUM && i.op != OP::REP)
						continue;
					if (i.op == OP::REP && i.val1 != '0')
						continue;
				}
				size_t n = 0;
				switch (i.op)
				{
				case OP::NUM:
					n = (v * 10 + i.val1); 
					break;
				case OP::MUL:
					n = (v * i.val1);
					break;
				case OP::DIV:
					n = (v / i.val1);
					break;
				case OP::REP:
				{
					std::string s = std::format("{}", v);
					for (char& c : s)
						if (c == i.val1) c = static_cast<char>(i.val2);
					n = (std::atoi(s.data()));
					break;
				}
				default: // OCT
					n = (std::atoi(std::format("{:o}", v).data()));
					break;
				}
				if (n < 10000 && possibleValues.insert(n).second)
					next.insert(n);
			}
		std::swap(next, current);
		next.clear();
		if (++iteration == 3)
			part1 = std::accumulate(possibleValues.cbegin(), possibleValues.cend(), 0ull);
	}
	
	std::cout << std::format("Part 1: {}\nPart 2: {}\n", part1, std::accumulate(possibleValues.cbegin(), possibleValues.cend(), 0ull));
	std::cout << std::format("Duration: {}\n", std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::high_resolution_clock::now() - ChronoStart));
}