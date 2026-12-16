import std;
#include "Matrix.hpp"

template<typename T>
struct Coord
{
	constexpr Coord operator + (const Coord& p) const { return Coord(x + p.x, y + p.y); }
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

struct Info
{
	std::string nodeA, nodeB;
	Point delta = {};
	bool isDelta = false;
};

struct SearchInfo
{
	std::map<std::string, std::vector<Info>>&infos;
	std::map<std::string, Point>& knownLocations;
};

Point GetPointFor(std::string name, SearchInfo& si)
{
	if (auto iter = si.knownLocations.find(name); iter != si.knownLocations.cend())
		return iter->second;
	
	Point result;
	const Info info = si.infos.find(name)->second.front();
	Point from = GetPointFor(info.nodeA, si);
	if (info.isDelta)
	{
		result = from + info.delta;
	}
	else
	{
		Point to = GetPointFor(info.nodeB, si);
		result = { (from.x + to.x) / 2, (from.y + to.y) / 2 };
	}
	si.knownLocations[name] = result;
	return result;
}

int main(int argc, char* argv[])
{
	auto ChronoStart = std::chrono::high_resolution_clock::now();
	if (argc < 2)
	{
		std::cout << "Usage: AoC2026Day07.exe inputFilename\n";
		return -1;
	}

	std::ifstream in(argv[1]);
	std::string name, _;
	if (!in)
	{
		std::cout << std::format("Could not open file {}.\nAborting!\n", argv[1]);
		return -1;
	}

	std::map<std::string, Point> knownLocations = { { "",{0,0} } };
	std::map<std::string, std::vector<Info>> dependencies;
	std::map<std::string, size_t> nameToIndex;

	using Row = std::vector<Value>;
	std::vector<Row> matrix;
	std::vector<std::array<Value, 2>> augment;


	auto GetIndex = [&nameToIndex, &matrix](const std::string& s)
		{
			if (auto iter = nameToIndex.find(s); iter != nameToIndex.cend())
				return iter->second;
			size_t index = nameToIndex.size();
			nameToIndex[s] = index;
			for (auto& row : matrix)
				row.resize(index + 1, Value{ 0 });
			return index;
		};

	while (in >> name >> _)
	{
		std::string line;
		std::getline(in, line);
		line = line.substr(1);
		size_t nameIndex = GetIndex(name);
		if (line[0] == 'a')
		{
			auto [sx, sy] = SplitAtFirst(std::move(line), ",");
			Point p = { std::atoi(sx.substr(3).data()), std::atoi(sy.data()) };
			knownLocations[name] = p;
			Row r = Row(nameToIndex.size());
			r[nameIndex] = Value(1);
			matrix.emplace_back(std::move(r));
			augment.push_back({ Value(p.x), Value(p.y) });
		}
		else
		{
			auto tokens = SplitAt(line, " ");
			Info i;
			if (line[0] == 'b')
			{
				i.nodeA = tokens[1];
				i.nodeB = tokens[3];
				size_t aIndex = GetIndex(tokens[1]), bIndex = GetIndex(tokens[3]);
				Row r = Row(nameToIndex.size());
				r[nameIndex] = Value(1);
				r[aIndex] = r[bIndex] = Value(-1, 2); //-0.5
				matrix.emplace_back(std::move(r));
				augment.push_back({ Value{ 0 }, Value{ 0 } });
			}
			else
			{
				i.nodeA = tokens[2];
				size_t aIndex = GetIndex(tokens[2]);
				i.isDelta = true;
				auto [sx, sy] = SplitAtFirst(tokens[0], ",");
				Point p = { std::atoi(sx.data()), std::atoi(sy.data()) };
				i.delta = p;
				Row r = Row(nameToIndex.size());
				r[nameIndex] = Value(1);
				r[aIndex] = Value(-1);
				matrix.emplace_back(std::move(r));
				augment.push_back({ Value(p.x), Value(p.y) });
			}
			dependencies[name].emplace_back(std::move(i));
		}
	}
	in.close();
	SearchInfo si = { dependencies, knownLocations };
	Point part1 = GetPointFor("SHOVEL", si);

	Matrix<Value> solutionMatrix(std::move(matrix));
	solutionMatrix.Augment(augment);
	solutionMatrix.RowReduceEchelonForm();
	auto sol = solutionMatrix.ExtractSolution();
	auto xValues = sol->particulars[nameToIndex["X"]];
	
	std::cout << std::format("Part 1: {},{}\nPart 2: {},{}\n", part1.x, part1.y, xValues[0].num, xValues[1].num);
	std::cout << std::format("Duration: {}\n", std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::high_resolution_clock::now() - ChronoStart));
}