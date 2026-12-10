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
	constexpr bool operator <  (const Coord& p) const { if (x < p.x) return true; else if (p.x < x) return false; else return y < p.y; }
	constexpr bool operator==(const Coord& p) const { return IsEqual(x, p.x) && IsEqual(y, p.y); }
	template<typename U, std::enable_if_t<std::is_integral_v<T>, bool> = true>
	const auto& GetAt(const U& grid) const { return grid[x][y]; }

	T x = {}, y = {};
};
using Point = Coord<int>;

template<typename T>
T ManhattanDistance(const Coord<T>& c1, const Coord<T>& c2)
{
	if constexpr (std::is_signed_v<T>)
		return std::abs(c1.x - c2.x) + std::abs(c1.y - c2.y);
	else
		return (c2.x < c1.x ? c1.x - c2.x : c2.x - c1.x) + (c2.y < c1.y ? c1.y - c2.y : c2.y - c1.y);
}

template <typename T>
class y_combinator {
	T lambda;
public:
	constexpr y_combinator(T&& t) : lambda(std::forward<T>(t)) {}
	template <typename...Args>
	constexpr decltype(auto) operator()(Args&&...args) const { return lambda(std::move(*this), std::forward<Args>(args)...); }
};

enum State : char
{
	Unknown,
	Blocked,
	Open
};

enum Direction : char
{ UP = 0, LEFT, DOWN, RIGHT };

struct Tile
{
	std::array<State, 4> connections = { Unknown , Unknown , Unknown , Unknown };
	char GetChar() const
	{
		int b = 0, o = 0;
		for (State s : connections)
		{
			if (s == Open) ++o;
			else if (s == Blocked) ++b;
		}
		if (b == 2)
		{
			if (connections[UP] == Blocked)
			{
				if (connections[LEFT] == Blocked) return 'F';
				if (connections[RIGHT] == Blocked) return '7';
				return '-';
			}
			if (connections[DOWN] == Blocked)
			{
				if (connections[LEFT] == Blocked) return 'L';
				return 'J';
			}
			return '|';
		}
		else if (o == 2)
		{
			if (connections[UP] == Open)
			{
				if (connections[LEFT] == Open) return 'J';
				if (connections[RIGHT] == Open) return 'L';
				return '|';
			}
			if (connections[DOWN] == Open)
			{
				if (connections[LEFT] == Open) return '7';
				return 'F';
			}
			return '-';
		}
		return '.';
	}
};

int main(int argc, char* argv[])
{
	auto ChronoStart = std::chrono::high_resolution_clock::now();
	if (argc < 2)
	{
		std::cout << "Usage: AoC2026Day09.exe inputFilename\n";
		return -1;
	}

	std::ifstream in(argv[1]);
	if (!in)
	{
		std::cout << std::format("Could not open file {}.\nAborting!\n", argv[1]);
		return -1;
	}

	size_t part1 = 0, part2 = 0;
	std::string line;
	std::vector<std::string> map;
	std::vector<std::vector<Tile>> tileMap;

	while (in >> line)
	{
		tileMap.emplace_back(std::vector<Tile>(line.size(), {}));
		map.emplace_back(std::move(line));
	}

	for (size_t i = 0; i < tileMap.front().size(); ++i)
	{
		tileMap.front()[i].connections[UP] = Blocked;
		tileMap.back()[i].connections[DOWN] = Blocked;
	}
	for (size_t i = 0; i < tileMap.size(); ++i)
	{
		tileMap[i][0].connections[LEFT] = Blocked;
		tileMap[i].back().connections[RIGHT] = Blocked;
	}

	auto SetFrom = [&tileMap](int x, int y, Direction d, State s)
		{
			switch (d)
			{
			case UP: --x; break;
			case DOWN: ++x; break;
			case LEFT: --y; break;
			default: ++y;
			}
			if (x >= 0 && x < tileMap.size() && y >= 0 && y < tileMap.front().size())
				switch (d)
				{
				case UP: tileMap[x][y].connections[DOWN] = s; break;
				case DOWN: tileMap[x][y].connections[UP] = s; break;
				case LEFT: tileMap[x][y].connections[RIGHT] = s; break;
				default: tileMap[x][y].connections[LEFT] = s; break;
				}
		};

	auto SetChar = [&](int x, int y, char c)
		{
			map[x][y] = c;
			switch (c)
			{
			case 'F':
				SetFrom(x, y, UP, Blocked); SetFrom(x, y, LEFT, Blocked);
				SetFrom(x, y, RIGHT, Open); SetFrom(x, y, DOWN, Open);
				break;
			case '7':
				SetFrom(x, y, UP, Blocked); SetFrom(x, y, RIGHT, Blocked);
				SetFrom(x, y, LEFT, Open); SetFrom(x, y, DOWN, Open);
				break;
			case 'L':
				SetFrom(x, y, DOWN, Blocked); SetFrom(x, y, LEFT, Blocked);
				SetFrom(x, y, RIGHT, Open); SetFrom(x, y, UP, Open);
				break;
			case 'J':
				SetFrom(x, y, DOWN, Blocked); SetFrom(x, y, RIGHT, Blocked);
				SetFrom(x, y, LEFT, Open); SetFrom(x, y, UP, Open);
				break;
			case '-':
				SetFrom(x, y, UP, Blocked); SetFrom(x, y, DOWN, Blocked);
				SetFrom(x, y, RIGHT, Open); SetFrom(x, y, LEFT, Open);
				break;
			case '|':
				SetFrom(x, y, RIGHT, Blocked); SetFrom(x, y, LEFT, Blocked);
				SetFrom(x, y, UP, Open); SetFrom(x, y, DOWN, Open);
				break;
			default: //'#'
				SetFrom(x, y, RIGHT, Blocked); SetFrom(x, y, LEFT, Blocked);
				SetFrom(x, y, UP, Blocked); SetFrom(x, y, DOWN, Blocked);
			}
		};

	for (int x = 0; x < tileMap.size(); ++x)
		for (int y = 0; y < tileMap[0].size(); ++y)
			if (char c = map[x][y]; c != '.')
				SetChar(x, y, c);

	bool foundOne = true;
	while (foundOne)
	{
		foundOne = false;
		for (int x = 0; x < tileMap.size(); ++x)
			for (int y = 0; y < tileMap[0].size(); ++y)
				if (map[x][y] == '.')
					if (char c = tileMap[x][y].GetChar(); c != '.')
					{
						foundOne = true;
						SetChar(x, y, c);
					}
	} 

	std::unordered_map<char, size_t> baseCost = { { '|', 2 },{ '-', 3 },{ 'F', 5 },{ '7', 7 },{ 'L', 11 },{ 'J', 13 } };
	auto PrintCost= [&baseCost](size_t x, size_t y, char c)
	{
		return baseCost[c] * (x + 1 + 1000ull * y);
	};

	for (size_t x = 0; x < map.size(); ++x)
		for (size_t y = 0; y < map[0].size(); ++y)
			if (char c = map[x][y]; c != '.')
				part1 += PrintCost(x, y, c);

	auto Follow = [&map](Point to, Point from) -> Point
		{
			while (true)
			{
				Point next;
				switch (to.GetAt(map))
				{
				case '.': return to;
				case 'F': if (Point p = { to.x + 1, to.y }; p != from) next = p; else next = { to.x, to.y + 1 }; break;
				case '7': if (Point p = { to.x + 1, to.y }; p != from) next = p; else next = { to.x, to.y - 1 }; break;
				case 'J': if (Point p = { to.x - 1, to.y }; p != from) next = p; else next = { to.x, to.y - 1 }; break;
				case 'L': if (Point p = { to.x - 1, to.y }; p != from) next = p; else next = { to.x, to.y + 1 }; break;
				case '|': if (Point p = { to.x + 1, to.y }; p != from) next = p; else next = { to.x - 1, to.y }; break;
				case '-': if (Point p = { to.x, to.y + 1 }; p != from) next = p; else next = { to.x, to.y - 1 }; break;
				}
				from = to;
				to = next;
			}
		};

	std::map<std::pair<Point, Point>, Point> knownPaths;
	auto EvaluatePath = [&](Point base, Point first) -> Point
		{
			std::pair<Point, Point> start = { base, first };
			auto iter = knownPaths.find(start);
			if (iter != knownPaths.cend())
			{
				if (char c = iter->second.GetAt(map); c == '.')
					return iter->second;
				knownPaths.erase(iter);
			}
			Point result = Follow(first, base);
			knownPaths[start] = result;
			return result;
		};

	
	while (true)
	{
		for (int x = 0; x < map.size(); ++x)
			for (int y = 0; y < map.size(); ++y)
				if (map[x][y] == '.' && ((x+1 < map.size() && map[x+1][y] == '.') || (y+1 && map[x][y+1] == '.')))
				{
					std::vector<std::pair<Point, Point>> toEvaluate;
					auto& connections = tileMap[x][y].connections;
					if (connections[UP] == Open)
						toEvaluate.push_back({ Point{ x,y }, Point{ x - 1,y } });
					if (connections[DOWN] == Open)
						toEvaluate.push_back({ Point{ x,y }, Point{ x +1 ,y } });
					if (connections[LEFT] == Open)
						toEvaluate.push_back({ Point{ x,y }, Point{ x,y-1 } });
					if (connections[RIGHT] == Open)
						toEvaluate.push_back({ Point{ x,y }, Point{ x ,y+1 } });
					for (auto& [base, to] : toEvaluate)
						if (Point end = EvaluatePath(base, to); int dist = ManhattanDistance(base, end) < 2)
						{
							if (base.x + 1 == end.x)
								tileMap[x][y].connections[DOWN] = tileMap[x + 1][y].connections[UP] = Blocked;
							else if (base.x - 1 == end.x)
								tileMap[x][y].connections[UP] = tileMap[x - 1][y].connections[DOWN] = Blocked;
							else if (base.y + 1 == end.y)
								tileMap[x][y].connections[RIGHT] = tileMap[x][y + 1].connections[LEFT] = Blocked;
							else if (base.y - 1 == end.y)
								tileMap[x][y].connections[LEFT] = tileMap[x][y - 1].connections[RIGHT] = Blocked;
						}
				}

		foundOne = true;
		int count = 0;
		while (foundOne)
		{
			++count;
			foundOne = false;
			for (int x = 0; x < tileMap.size(); ++x)
				for (int y = 0; y < tileMap[0].size(); ++y)
					if (map[x][y] == '.')
						if (char c = tileMap[x][y].GetChar(); c != '.')
						{
							foundOne = true;
							SetChar(x, y, c);
						}
		}
		if (count==1)
			break;
	}
	for (size_t x = 0; x < map.size(); ++x)
		for (size_t y = 0; y < map[0].size(); ++y)
		{
			char c = map[x][y];
			if (c != '.')
				part2 += PrintCost(x, y, c);
		}
	std::cout << std::format("Part 1: {}\nPart 2: {}\n", part1, part2);
	std::cout << std::format("Duration: {}\n", std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::high_resolution_clock::now() - ChronoStart));
}