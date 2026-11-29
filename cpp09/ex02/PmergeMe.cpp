#include "PmergeMe.hpp"
#include <algorithm>
#include <cctype>
#include <climits>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <stdexcept>

// Compares two indices by the values they point to
template <typename Container>
struct IndexLess
{
	const Container &values;

	IndexLess(const Container &v) : values(v) {}
	bool operator()(int a, int b) const { return values[a] < values[b]; }
};

PmergeMe::PmergeMe() {}

PmergeMe::PmergeMe(const PmergeMe &other) : _vec(other._vec), _deq(other._deq) {}

PmergeMe &PmergeMe::operator=(const PmergeMe &other)
{
	if (this != &other)
	{
		_vec = other._vec;
		_deq = other._deq;
	}
	return *this;
}

PmergeMe::~PmergeMe() {}

int PmergeMe::parsePositiveInt(const std::string &str)
{
	if (str.empty())
		throw std::runtime_error("Error");
	for (std::string::size_type i = 0; i < str.size(); ++i)
	{
		if (!std::isdigit(static_cast<unsigned char>(str[i])))
			throw std::runtime_error("Error");
	}
	if (str.size() > 10)
		throw std::runtime_error("Error");
	long value = std::strtol(str.c_str(), NULL, 10);
	if (value <= 0 || value > INT_MAX)
		throw std::runtime_error("Error");
	return static_cast<int>(value);
}

// Ford-Johnson on indices: idx is sorted so that values[idx[i]] is ascending
template <typename Container>
void PmergeMe::mergeInsertSort(Container &idx, const Container &values)
{
	typedef typename Container::iterator Iter;

	std::size_t n = idx.size();
	if (n <= 1)
		return;

	// 1. Make pairs and keep the larger one of each pair
	Container bigs;
	Container partner(values.size(), -1);
	for (std::size_t i = 0; i + 1 < n; i += 2)
	{
		int a = idx[i];
		int b = idx[i + 1];
		if (values[a] < values[b])
			std::swap(a, b);
		bigs.push_back(a);
		partner[a] = b;
	}
	bool hasStraggler = (n % 2 == 1);
	int straggler = hasStraggler ? idx[n - 1] : -1;

	// 2. Sort the larger elements recursively
	mergeInsertSort(bigs, values);

	// 3. Build the pend list in the order of the sorted bigs
	Container mainChain(bigs);
	Container pend;
	Container pendBig;
	for (Iter it = bigs.begin(); it != bigs.end(); ++it)
	{
		pend.push_back(partner[*it]);
		pendBig.push_back(*it);
	}
	if (hasStraggler)
	{
		pend.push_back(straggler);
		pendBig.push_back(-1);
	}

	// 4. The first pend element is smaller than every element in main chain
	IndexLess<Container> less(values);
	mainChain.insert(mainChain.begin(), pend[0]);

	// 5. Insert the rest in Jacobsthal order (3,2, 5,4, 11..6, 21..12, ...)
	std::size_t m = pend.size();
	std::size_t prev = 1;
	std::size_t cur = 3;
	while (prev < m)
	{
		for (std::size_t k = std::min(cur, m); k > prev; --k)
		{
			int elem = pend[k - 1];
			Iter bound = mainChain.end();
			if (pendBig[k - 1] != -1)
				bound = std::find(mainChain.begin(), mainChain.end(), pendBig[k - 1]);
			Iter pos = std::lower_bound(mainChain.begin(), bound, elem, less);
			mainChain.insert(pos, elem);
		}
		std::size_t next = cur + 2 * prev;
		prev = cur;
		cur = next;
	}
	idx = mainChain;
}

template <typename Container>
void PmergeMe::sortContainer(Container &values)
{
	Container idx;
	for (std::size_t i = 0; i < values.size(); ++i)
		idx.push_back(static_cast<int>(i));
	mergeInsertSort(idx, values);
	Container sorted;
	for (typename Container::iterator it = idx.begin(); it != idx.end(); ++it)
		sorted.push_back(values[*it]);
	values = sorted;
}

static double elapsedUs(std::clock_t start, std::clock_t end)
{
	return static_cast<double>(end - start) * 1000000.0 / CLOCKS_PER_SEC;
}

void PmergeMe::run(int argc, char **argv)
{
	if (argc < 2)
		throw std::runtime_error("Error");
	for (int i = 1; i < argc; ++i)
		parsePositiveInt(argv[i]);

	std::cout << "Before:";
	for (int i = 1; i < argc; ++i)
		std::cout << " " << argv[i];
	std::cout << std::endl;

	std::clock_t startVec = std::clock();
	_vec.clear();
	for (int i = 1; i < argc; ++i)
		_vec.push_back(parsePositiveInt(argv[i]));
	sortContainer(_vec);
	std::clock_t endVec = std::clock();

	std::clock_t startDeq = std::clock();
	_deq.clear();
	for (int i = 1; i < argc; ++i)
		_deq.push_back(parsePositiveInt(argv[i]));
	sortContainer(_deq);
	std::clock_t endDeq = std::clock();

	std::cout << "After:";
	for (std::vector<int>::iterator it = _vec.begin(); it != _vec.end(); ++it)
		std::cout << " " << *it;
	std::cout << std::endl;

	std::cout << "Time to process a range of " << _vec.size()
			  << " elements with std::vector : " << elapsedUs(startVec, endVec) << " us" << std::endl;
	std::cout << "Time to process a range of " << _deq.size()
			  << " elements with std::deque  : " << elapsedUs(startDeq, endDeq) << " us" << std::endl;
}
