#ifndef PMERGEME_HPP
#define PMERGEME_HPP

#include <deque>
#include <string>
#include <vector>

class PmergeMe
{
public:
	PmergeMe();
	PmergeMe(const PmergeMe &other);
	PmergeMe &operator=(const PmergeMe &other);
	~PmergeMe();

	void run(int argc, char **argv);

private:
	std::vector<int> _vec;
	std::deque<int> _deq;

	static int parsePositiveInt(const std::string &str);

	template <typename Container>
	static void sortContainer(Container &values);

	template <typename Container>
	static void mergeInsertSort(Container &idx, const Container &values);
};

#endif
