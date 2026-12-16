template<std::integral T>
struct RationalValue
{
	constexpr RationalValue() noexcept : num{ 0 }, denom{ 1 } {}
	explicit constexpr RationalValue(T n) noexcept : num{ n }, denom{ 1 } {}
	constexpr RationalValue(T n, T d) noexcept : num{ n }, denom{ d } {}
	constexpr RationalValue(const RationalValue& v) noexcept = default;
	constexpr RationalValue(RationalValue&& v) noexcept = default;
	constexpr RationalValue& operator=(const RationalValue& v) noexcept { num = v.num; denom = v.denom; return *this; }
	constexpr RationalValue& operator=(RationalValue&& v) noexcept { num = std::move(v.num); denom = std::move(v.denom); return *this; }

	constexpr RationalValue operator+(const RationalValue& v) const
	{ RationalValue result{ num * v.denom + v.num * denom, denom * v.denom }; result.Reduce(); return result; }

	constexpr RationalValue& operator+=(const RationalValue& v)
	{ num = num * v.denom + v.num * denom; denom *= v.denom; Reduce(); return *this; }

	constexpr RationalValue operator-(const RationalValue& v) const
	{ RationalValue result{ num * v.denom - v.num * denom, denom * v.denom };	result.Reduce(); return result; }

	constexpr RationalValue& operator-=(const RationalValue& v)
	{ num = num * v.denom - v.num * denom; denom *= v.denom; Reduce(); return *this; }

	constexpr RationalValue operator*(const RationalValue& v) const
	{ RationalValue result{ num * v.num, denom * v.denom }; result.Reduce(); return result;	}

	constexpr RationalValue& operator*=(const RationalValue& v)
	{ num *= v.num; denom *= v.denom; Reduce(); return *this; }

	constexpr RationalValue operator/(const RationalValue& v) const
	{ RationalValue result{ num * v.denom, denom * v.num }; result.Reduce(); return result; }

	constexpr RationalValue& operator/=(const RationalValue& v)
	{ num *= v.denom; denom *= v.num; Reduce(); return *this; }

	constexpr RationalValue operator-() const { return RationalValue{ -num, denom }; }
	constexpr bool operator!() const { return !num; }
	constexpr bool operator<(const RationalValue& r) const { return num * r.denom < r.num * denom; }
	constexpr bool operator==(const RationalValue& r) const { return num == r.num && denom == r.denom; }

	constexpr void Reduce()
	{
		if (!num)
			denom = 1;
		else
		{
			if (denom < 0)
			{
				num = -num;
				denom = -denom;
			}
			if (T gcd = std::gcd(std::abs(num), denom); gcd > 1)
			{
				num /= gcd;
				denom /= gcd;
			}
		}
		
	}

	T num, denom;
};
using Value = RationalValue<int>;

template<typename T>
struct Matrix
{

	Matrix() = default;
	Matrix(size_t r, size_t c) : data(r, std::vector<T>(c)), rows(r), cols(c), colsAndAugments(c) {}
	Matrix(size_t r, size_t c, T v) : data(r, std::vector<T>(c, v)), rows(r), cols(c), colsAndAugments(c) {}
	Matrix(std::vector<std::vector<T>>&& d) : data(std::move(d))
	{
		rows = data.size(); cols = data.front().size(); colsAndAugments = cols;
	}
	Matrix& operator=(const Matrix& r) = default;
	Matrix& operator=(Matrix&&) = default;

	constexpr T& operator()(size_t i, size_t j) { return data[i][j]; }
	constexpr const T& operator()(size_t i, size_t j) const { return data[i][j]; }

	void Augment(const std::vector<T>& b)
	{
		++colsAndAugments;
		for (size_t i = 0; i < data.size(); ++i)
			data[i].resize(colsAndAugments, b[i]);
	}

	template<typename U>
	void Augment(const std::vector<U>& b)
	{
		for (size_t i = 0; i < data.size(); ++i)
			data[i].insert(data[i].cend(), b[i].cbegin(), b[i].cend());
		colsAndAugments += b.front().size();
	}

	size_t RowReduceEchelonForm()
	{
		size_t lead = 0, rank = 0;
		for (size_t r = 0; r < rows && lead < colsAndAugments; ++r)
		{
			size_t pivot = r;
			while (pivot < rows && !data[pivot][lead])
				++pivot;
			if (pivot == rows)
			{
				++lead;
				--r;
				continue;
			}
			if (r != pivot)
				std::swap(data[r], data[pivot]);
			T div = data[r][lead];
			for (Value& v : data[r])
				v /= div;
			
			for (size_t rr = 0; rr < rows; ++rr)
			{
				if (r == rr) continue;
				T f = data[rr][lead];
				if (!f) continue;
				for (size_t c = 0; c < colsAndAugments; ++c)
					data[rr][c] -= f * data[r][c];
			}
			++lead;
			++rank;
		}

		return rank;
	}

	struct LinearSolution
	{
		std::vector<std::vector<T>> particulars;
		std::vector<std::vector<T>> dirs;
		std::vector<int> pivotColByRow, freeCols;
		std::vector<bool> isPivot;
		size_t nVars = 0;
	};

	std::optional<LinearSolution> ExtractSolution()
	{
		LinearSolution solution;
		solution.nVars = cols;
		size_t augments = colsAndAugments - cols;
		solution.particulars.assign(cols, std::vector<T>(augments, T{ 0 }));
		solution.pivotColByRow.assign(rows, -1);
		solution.isPivot.assign(cols, false);

		for (size_t r = 0; r < rows; ++r)
		{
			size_t c = 0;
			while (c < cols && !data[r][c]) ++c;
			if (c == cols)
			{
				if (std::any_of(data[r].cbegin() + cols, data[r].cend(), [](const T& v) {return !!v; }))
					return {}; // inconsistent
			}
			else
			{
				solution.pivotColByRow[r] = static_cast<int>(c);
				solution.isPivot[c] = true;
			}
		}

		for (size_t c = 0; c < cols; ++c)
			if (!solution.isPivot[c])
				solution.freeCols.push_back(static_cast<int>(c));

		for (size_t r = 0; r < rows; ++r)
			if (int pc = solution.pivotColByRow[r]; pc >= 0)
				for (size_t i = 0; i < augments; ++i)
					solution.particulars[pc][i] = data[r][cols + i];

		size_t k = solution.freeCols.size();
		solution.dirs.resize(k);

		for (size_t j = 0; j < k; ++j)
		{
			int f = solution.freeCols[j];
			std::vector<T> dir(cols, T{ 0 });
			dir[f] = T{ 1 };
			for (size_t r = 0; r < rows; ++r)
				if (int pc = solution.pivotColByRow[r]; pc >= 0)
					dir[pc] = dir[pc] - data[r][f];

			solution.dirs[j] = std::move(dir);
		}
		return solution;
	}

	std::vector<std::vector<T>> data;
	size_t rows = {}, cols = {}, colsAndAugments = {};
};