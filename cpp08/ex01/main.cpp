#include <iostream>
#include <vector>
#include <list>
#include <cstdlib> // std::rand, std::srand
#include <ctime>   // std::time
#include <climits> // INT_MIN, INT_MAX
#include "Span.hpp"

static void subjectTest()
{
	std::cout << "--- subject ---" << std::endl;
	Span sp = Span(5);

	sp.addNumber(6);
	sp.addNumber(3);
	sp.addNumber(17);
	sp.addNumber(9);
	sp.addNumber(11);

	std::cout << sp.shortestSpan() << std::endl; // 2
	std::cout << sp.longestSpan() << std::endl;  // 14
}

static void exceptionTest()
{
	std::cout << "--- exceptions ---" << std::endl;
	Span sp(2);

	try
	{
		sp.shortestSpan(); // 0 個
	}
	catch (const std::exception &e)
	{
		std::cout << "empty: " << e.what() << std::endl;
	}

	sp.addNumber(1);
	try
	{
		sp.longestSpan(); // 1 個
	}
	catch (const std::exception &e)
	{
		std::cout << "one number: " << e.what() << std::endl;
	}

	sp.addNumber(2);
	try
	{
		sp.addNumber(3); // 満杯
	}
	catch (const std::exception &e)
	{
		std::cout << "full: " << e.what() << std::endl;
	}

	Span zero(0);
	try
	{
		zero.addNumber(42);
	}
	catch (const std::exception &e)
	{
		std::cout << "Span(0): " << e.what() << std::endl;
	}
}

static void overflowTest()
{
	std::cout << "--- INT_MIN / INT_MAX ---" << std::endl;
	Span sp(2);
	sp.addNumber(INT_MIN);
	sp.addNumber(INT_MAX);
	std::cout << "shortest: " << sp.shortestSpan() << std::endl; // 4294967295
	std::cout << "longest: " << sp.longestSpan() << std::endl;   // 4294967295
}

static void rangeTest()
{
	std::cout << "--- addNumbers (range of iterators) ---" << std::endl;
	std::list<int> lst;
	lst.push_back(100);
	lst.push_back(-5);
	lst.push_back(42);
	lst.push_back(40);

	Span sp(5);
	sp.addNumbers(lst.begin(), lst.end());
	std::cout << "size: " << sp.size() << std::endl;             // 4
	std::cout << "shortest: " << sp.shortestSpan() << std::endl; // 2
	std::cout << "longest: " << sp.longestSpan() << std::endl;   // 105

	try
	{
		sp.addNumbers(lst.begin(), lst.end()); // あと 1 個しか入らない
	}
	catch (const std::exception &e)
	{
		std::cout << "range too big: " << e.what() << " (size still " << sp.size() << ")" << std::endl;
	}
}

static void copyTest()
{
	std::cout << "--- copy ---" << std::endl;
	Span a(3);
	a.addNumber(1);
	a.addNumber(10);
	Span b(a);
	b.addNumber(4);
	Span c;
	c = b;
	std::cout << "a size: " << a.size() << ", b size: " << b.size()
			  << ", c size: " << c.size() << std::endl; // 2, 3, 3
	std::cout << "c shortest: " << c.shortestSpan() << std::endl; // 3
}

static void bigTest()
{
	std::cout << "--- 20000 random numbers ---" << std::endl;
	const unsigned int n = 20000;
	std::vector<int> numbers;
	std::srand(std::time(NULL));
	for (unsigned int i = 0; i < n; ++i)
		numbers.push_back(std::rand());

	Span sp(n);
	sp.addNumbers(numbers.begin(), numbers.end());
	std::cout << "size: " << sp.size() << std::endl;
	std::cout << "shortest: " << sp.shortestSpan() << std::endl;
	std::cout << "longest: " << sp.longestSpan() << std::endl;
}

int main()
{
	subjectTest();
	exceptionTest();
	overflowTest();
	rangeTest();
	copyTest();
	bigTest();
	return 0;
}
