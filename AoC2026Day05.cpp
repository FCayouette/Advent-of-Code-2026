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
	int val1 = {}, val2 = {};
	OP op = OP::NUM;
	Inst(const std::string& line)
	{
		if (line.size() == 3)
			val1 = line[1] - '0';
		else if (line[1] == '*')
		{
			val1 = line[2] - '0';
			op = OP::MUL;
		}
		else if (line[1] == '/')
		{
			val1 = line[2] - '0';
			op = OP::DIV;
		}
		else if (line[2] == '-')
		{
			val1 = line[1];
			val2 = line[4];
			op = OP::REP;
		}
		else if (line[1] == 'o')
			op = OP::OCT;
		else
		{
			val1 = 10;
			op = OP::DIV;
		}
	}
	int Do(int v) const
	{
		switch (op)
		{
		case OP::NUM: return v * 10 + val1;
		case OP::MUL: return v * val1;
		case OP::DIV: return v / val1;
		case OP::REP:
		{
			std::string s = std::format("{}", v);
			for (char& c : s)
				if (c == val1) c = static_cast<char>(val2);
			return std::atoi(s.data());
		}
		default: // OCT
			return std::atoi(std::format("{:o}", v).data());
		}
	}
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
		instructions.emplace_back(line);
	
	std::unordered_set<int> possibleValues = { 0 }, current = possibleValues, next;
	int part1 = 0;
	for (int iteration = 0; iteration < 3; ++iteration)
	{	
		for (int v : current)
			for (const Inst& i : instructions)
				if (int n= i.Do(v); n < 10000 && possibleValues.insert(n).second)
					next.insert(n);
		std::swap(next, current);
		next.clear();
	}
	part1 = std::accumulate(possibleValues.cbegin(), possibleValues.cend(), 0);
	std::stack<int> toProcess = { current.cbegin(), current.cend() };
	while (!toProcess.empty())
	{
		int v = toProcess.top();
		toProcess.pop();
		for (const Inst& i : instructions)
		
			if (int n = i.Do(v); n < 10000 && possibleValues.insert(n).second)
				toProcess.push(n);
		
	}
	std::cout << std::format("Part 1: {}\nPart 2: {}\n", part1, std::accumulate(possibleValues.cbegin(), possibleValues.cend(), 0));
	std::cout << std::format("Duration: {}\n", std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::high_resolution_clock::now() - ChronoStart));
}