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
	constexpr bool operator > (const Coord& p) const { if (x > p.x) return true; if (p.x > x) return false; return y > p.y; }
	constexpr Coord operator + (const Coord& p) const { return Coord(x + p.x, y + p.y); }
	constexpr bool operator==(const Coord& p) const { return IsEqual(x, p.x) && IsEqual(y, p.y); }
	
	template<typename U, std::enable_if_t<std::is_integral_v<T>, bool> = true>
	const auto& GetAt(const U& grid) const { return grid[x][y]; }

	T x = {}, y = {};
};
using Point = Coord<int>;
constexpr std::array<Point, 4> directions = { Point(1, 0), Point(0, 1), Point(-1, 0), Point(0,-1) };

struct Maze
{
	std::vector<std::string> map;
	std::vector<Point> robots, shelters;
};

size_t SolvePart1(const Maze& maze)
{
	size_t result = 0;
	
	for (const Point& start : maze.robots)
	{
		bool found = false;
		std::set<Point> cur = { start }, next, guard = cur;
		size_t rounds = 0;
		while (!found)
		{
			++rounds;
			for (Point p : cur)
				for (Point d : directions)
				{
					Point np = p + d;
					if (char c = np.GetAt(maze.map); c == 'S')
					{
						found = true;
						result += rounds;
						break;
					}
					else if (c == '.' && guard.insert(np).second)
						next.insert(np);
				}
			std::swap(cur, next);
			next.clear();
		}
	}

	return result;
}

template <typename Info_t, typename Cost_t, bool Unique>
struct AStarInfo
{
	constexpr AStarInfo(const Info_t& i, Cost_t c) : info(i), cost_plus_Eval{}, cost(c) {}
	constexpr AStarInfo(const Info_t& i, Cost_t c, Cost_t eval) : info(i), cost_plus_Eval(c + eval), cost(c) {}

	constexpr bool operator > (const AStarInfo& right) const { return cost_plus_Eval > right.cost_plus_Eval || (cost_plus_Eval == right.cost_plus_Eval && info > right.info); }
	constexpr bool RepeatSetCheck(const AStarInfo& right) const
	{
		if constexpr (Unique) return info < right.info;
		else return info < right.info || (info == right.info && cost < right.cost);
	}
	Info_t info;
	Cost_t cost_plus_Eval;
	Cost_t cost;
};

template <typename ASI, typename Expand, typename Estimate, typename TargetEquality>
class AStar
{
public:
	using Cost_t = decltype(ASI::cost);

	AStar(const ASI& start, const Expand& ex, const Estimate& es, const TargetEquality& eq) : expand(ex), estimate(es), equality(eq)
	{
		Initialize(std::vector<ASI>{start});
	}

	AStar(const std::vector<ASI>& start, const Expand& ex, const Estimate& es, const TargetEquality& eq) : expand(ex), estimate(es), equality(eq)
	{
		Initialize(start);
	}

	void Initialize(const ASI& start)
	{
		Initialize(std::vector<ASI>{start});
	}

	void Initialize(const std::vector<ASI>& start)
	{
		std::priority_queue<ASI, std::vector<ASI>, std::greater<ASI>> empty;
		std::swap(toEvaluate, empty);
		repeatGuard.clear();
		for (const ASI& asi : start)
			toEvaluate.push(asi);
	}


	std::optional<Cost_t> Evaluate()
	{
		while (!toEvaluate.empty())
		{
			ASI current = toEvaluate.top();
			if (equality(current))
				return current.cost;

			toEvaluate.pop();
			if (repeatGuard.insert(current).second)
				for (ASI& a : expand(current))
				{
					a.cost_plus_Eval = a.cost + estimate(a);
					toEvaluate.push(a);
				}
		}
		return {};
	}

protected:
	struct Comparator { bool operator()(const ASI& l, const ASI& r) const { return l.RepeatSetCheck(r); } };
	std::set<ASI, Comparator> repeatGuard;
	std::priority_queue<ASI, std::vector<ASI>, std::greater<ASI>> toEvaluate;
	Expand expand;
	Estimate estimate;
	TargetEquality equality;
};

size_t SolvePart2AStar(const Maze& maze)
{
	std::map<Point, size_t> distanceToShelter;
	std::set<Point> cur = { maze.shelters.cbegin(), maze.shelters.cend() }, next, guard = cur;
	size_t dist = 0;
	while (!cur.empty())
	{
		for (Point p : cur)
		{
			distanceToShelter[p] = dist;
			for (Point d : directions)
				if (Point np = p + d; np.GetAt(maze.map) != '#')
					if (guard.insert(np).second)
						next.insert(np);
		}
		++dist;
		std::swap(cur, next);
		next.clear();
	}
	using Info = AStarInfo<std::vector<Point>, size_t, true>;
	Info start = { maze.robots, 0 };
	auto Goal = [&shelters = maze.shelters](const Info& info) {return info.info == shelters; };
	auto FindMaxDist = [&map = maze.map, &distanceToShelter](const Info& info)
		{
			size_t maxDist = 0;
			for (const Point& p : info.info)
				maxDist = std::max(maxDist, distanceToShelter[p]);
			return maxDist;
		};
	auto Next = [&map = maze.map](const Info& info) -> std::vector<Info>
		{
			std::vector<Info> result;
			result.reserve(directions.size());
			for (Point d : directions)
			{
				std::vector<Point> next;
				next.reserve(info.info.size());
				for (Point p : info.info)
				{
					if (Point np = p + d; np.GetAt(map) != '#')
						next.emplace_back(np);
					else next.push_back(p);
				}
				result.emplace_back(std::move(next), info.cost+1);
			}
			return result;
		};
	AStar aStar(start, Next, FindMaxDist, Goal);
	auto eval = aStar.Evaluate();
	return *eval;
}

int main(int argc, char* argv[])
{
	auto ChronoStart = std::chrono::high_resolution_clock::now();
	if (argc < 2)
	{
		std::cout << "Usage: AoC2026Day10.exe inputFilename\n";
		return -1;
	}

	std::ifstream in(argv[1]);
	if (!in)
	{
		std::cout << std::format("Could not open file {}.\nAborting!\n", argv[1]);
		return -1;
	}

	std::vector<Maze> maps(1);
	std::string line;
	
	while (std::getline(in, line))
	{
		if (line.empty())
			maps.emplace_back();
		else
		{
			for (int i = 0; i < line.size(); ++i)
			{
				if (char c = line[i]; c == '@')
					maps.back().robots.emplace_back((int)maps.back().map.size(), i);
				else if (c == 'S')
					maps.back().shelters.emplace_back((int)maps.back().map.size(), i);
			}
			maps.back().map.emplace_back(std::move(line));
		}
	}

	size_t part1 = 1, part2 = 1;
	for (const auto& maze : maps)
	{
		part1 *= SolvePart1(maze);
		part2 *= SolvePart2AStar(maze);
	}

	std::cout << std::format("Part 1: {}\nPart 2: {}\n", part1, part2);
	std::cout << std::format("Duration: {}\n", std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::high_resolution_clock::now() - ChronoStart));
}