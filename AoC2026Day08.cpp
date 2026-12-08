import std;

template <std::integral T>
[[nodiscard]] constexpr T sqrti(T n)
{
	if (n < 2) return n;
	unsigned char shift;
	if constexpr (std::is_unsigned_v<T>) shift = std::bit_width(n);
	else
	{
		T work = n;
		do
		{
			++shift;
			work >>= 1;
		} while (work);
	}
	shift += shift & 1;
	T result = 0;
	do
	{
		shift -= 2;
		result = (result << 1) | 1;
		result ^= result * result > (n >> shift);
	} while (shift);

	return result;
}

template <typename T>
class y_combinator {
	T lambda;
public:
	constexpr y_combinator(T&& t) : lambda(std::forward<T>(t)) {}
	template <typename...Args>
	constexpr decltype(auto) operator()(Args&&...args) const { return lambda(std::move(*this), std::forward<Args>(args)...); }
};

struct Step
{
	size_t previousTotal, total;
};

int main(int argc, char* argv[])
{
	auto ChronoStart = std::chrono::high_resolution_clock::now();
	if (argc < 2)
	{
		std::cout << "Usage: AoC2026Day08.exe inputFilename\n";
		return -1;
	}

	std::ifstream in(argv[1]);
	if (!in)
	{
		std::cout << std::format("Could not open file {}.\nAborting!\n", argv[1]);
		return -1;
	}
	std::string part1, part2, _, seed;
	size_t start, length;
	in >> _ >> seed >> _ >> _ >> start >> _ >> _ >> length;

	std::vector<Step> steps = { {0, seed.size()}};
	steps.reserve(2 + sqrti((100000000000000ull + start + length) << 1));
	while (steps.back().total < start + length)
	{
		size_t delta = steps.size();
		steps.emplace_back(steps.back().total, steps.back().total + delta);
	}
	
	auto Workout = y_combinator([&steps, &seed](auto&& Workout, size_t index, size_t searchFrom) -> char
		{
			while (searchFrom > 0 && steps[searchFrom].previousTotal > index)
				--searchFrom;
			if (!searchFrom)
				return seed[index];
			size_t rangeIndex = index - steps[searchFrom].previousTotal;
			rangeIndex = --searchFrom - rangeIndex;
			size_t newIndex = searchFrom + rangeIndex;
			return Workout(newIndex, sqrti(2*newIndex)+1);
		});
	
	for (size_t i = 0; i < length; ++i)
		part1 += Workout(start + i - 1, steps.size() - 1);

	start += 100'000'000'000'000ull;
	while (steps.back().total < start + length)
		steps.emplace_back(steps.back().total, steps.back().total + steps.size());

	for (size_t i = 0; i < length; ++i)
		part2 += Workout(start + i-1, steps.size() - 1);

	std::cout << std::format("Part 1: {}\nPart 2: {}\n", part1, part2);
	std::cout << std::format("Duration: {}\n", std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::high_resolution_clock::now() - ChronoStart));
}