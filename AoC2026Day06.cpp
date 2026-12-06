import std;

template <typename T>
constexpr bool IsEqual(T a, T b)
{
	if constexpr (std::is_floating_point_v<T>)
		return (a < b ? b - a : a - b) < static_cast<T>(0.000001);
	else
		return a == b;
}

template<typename T>
struct Coord
{
	constexpr Coord operator + (const Coord& p) const { return Coord(x + p.x, y + p.y); }
	constexpr Coord operator - (const Coord& p) const { return Coord(x - p.x, y - p.y); }
	constexpr bool operator==(const Coord& p) const { return IsEqual(x, p.x) && IsEqual(y, p.y); }
	T x = {}, y = {};
};
using Point = Coord<int>;

[[nodiscard]] std::pair<std::string, std::string> SplitAtFirst(std::string s, std::string token)
{
	auto pos = s.find(token);
	if (pos == std::string::npos)
		return std::make_pair(std::move(s), std::string{});
	return std::make_pair(s.substr(0, pos), s.substr(pos + token.size()));
}

[[nodiscard]] std::vector<std::string> SplitAt(std::string s, std::string token)
{
	std::vector<std::string> results;
	if (s.empty()) [[unlikely]]
		return results;

	size_t tokenStart = 0;
	do
	{
		size_t e = s.find(token, tokenStart);
		if (e == std::string::npos)
		{
			results.emplace_back(s.substr(tokenStart));
			break;
		}
		results.emplace_back(s.substr(tokenStart, e - tokenStart));
		tokenStart = e + token.size();
	} while (tokenStart < s.size());

	return results;
}

int main(int argc, char* argv[])
{
	auto ChronoStart = std::chrono::high_resolution_clock::now();
	if (argc < 2)
	{
		std::cout << "Usage: AoC2026Day06.exe inputFilename\n";
		return -1;
	}


	std::ifstream in(argv[1]);
	std::string line;
	if (!in)
	{
		std::cout << std::format("Could not open file {}.\nAborting!\n", argv[1]);
		return -1;
	}

	std::map<int, std::vector<int>> connections;
	while (in >> line)
	{
		auto [a, connect] = SplitAtFirst(std::move(line),"-");
		int base = std::atoi(a.data());
		for (const auto& s : SplitAt(std::move(connect), ","))
		{
			int to = std::atoi(s.data());
			connections[base].push_back(to);
			connections[to].push_back(base);
		}
	}

	std::unordered_set<int> inGrid;
	int start = 0, cur;
	for (const auto&[index, con] : connections)
		if (con.size() == 2)
		{
			start = index;
			inGrid.insert(start);
			cur = connections[start].front();
			break;	
		}
	std::vector<std::vector<int>> grid = { {start} };
	
	// first row
	do
	{
		grid[0].push_back(cur);
		inGrid.insert(cur);
		for (int n : connections[cur])
			if (!inGrid.contains(n) && connections[n].size() < 4)
			{
				cur = n;
				break;
			}
	} while (connections[cur].size() == 3);
	grid[0].push_back(cur); // last on first row
	inGrid.insert(cur);
	// Build rest of the grid by finding common elements still not in the grid
	while (grid.size() == 1 || connections[grid.back()[0]].size() != 2)
	{
		for (int n : connections[grid.back()[0]])
			if (!inGrid.contains(n))
			{
				grid.emplace_back(std::vector{ n });
				cur = n;
				inGrid.insert(n);
				break;
			}
		while (grid[0].size() != grid.back().size())
		{
			int other = grid[grid.size() - 2][grid.back().size()];
			const std::vector<int>& a = connections[cur], b = connections[other];
			// Find common missing element
			int n = 0;
			for (size_t i = 0; !n; ++i)
			{
				int check = a[i];
				for (int test : b)
					if (check == test && !inGrid.contains(test))
					{
						n = check;
						break;
					}
			}
			cur = n;
			grid.back().push_back(n);
			inGrid.insert(n);
		}
	}
	std::array<Point, 4> positions;
	constexpr Point id1 = { 47, 30 }, id2 = { 29, 59 }, id3 = { 56, 35 }, delta1 = id2 - id1, delta2 = id3 - id1;
	for (int x = 0, count = 0; x < grid.size() && count < 4; ++x)
		for (int y = 0; y < grid.front().size() && count < 4; ++y)
		{
			if (int i = grid[x][y]; i == 2026)
			{
				positions[3] = Point(x, y);
				++count;
			}
			else if (i >= 1 && i <= 3)
			{
				positions[i - 1] = Point(x, y);
				++count;
			}
		}
	Point d1 = positions[1] - positions[0], d2 = positions[2] - positions[0];
	if (bool posZ = delta1.x * delta2.y - delta1.y * delta2.x >= 0; posZ != (d1.x * d2.y - d1.y * d2.x >= 0))
		// Need to mirror the grid
		for (Point& p : positions)
			p.x = static_cast<int>(grid.size()) - 1 - p.x;
	while (delta1 != positions[1] - positions[0] && delta2 != positions[2] - positions[0])
		// rotate coordinates
		for (Point& p : positions)
		{
			std::swap(p.x, p.y);
			p.y = static_cast<int>(grid.size()) - 1 - p.y;
		}
	
	Point part2 = id1 + positions[3] - positions[0];
	std::cout << std::format("Part 1: {}\nPart 2: {},{}\n", grid[grid.size()/2][grid.front().size()/2], part2.x, part2.y);
	std::cout << std::format("Duration: {}\n", std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::high_resolution_clock::now() - ChronoStart));
}