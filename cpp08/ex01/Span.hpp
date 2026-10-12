#ifndef SPAN_HPP
# define SPAN_HPP

#include <vector>
#include <iterator>
#include <stdexcept>

class Span
{
private:
	unsigned int _maxSize;
	std::vector<int> _numbers;

public:
	Span();
	Span(unsigned int n);
	Span(const Span &other);
	Span &operator=(const Span &other);
	~Span();

	void addNumber(int number);

	template <typename InputIt>
	void addNumbers(InputIt first, InputIt last)
	{
		if (static_cast<unsigned long>(std::distance(first, last)) > _maxSize - _numbers.size())
			throw FullException();
		_numbers.insert(_numbers.end(), first, last);
	}

	long shortestSpan() const;
	long longestSpan() const;

	unsigned int size() const;

	class FullException : public std::runtime_error
	{
	public:
		FullException() : std::runtime_error("Span is full") {}
	};

	class NoSpanException : public std::runtime_error
	{
	public:
		NoSpanException() : std::runtime_error("not enough numbers to find a span") {}
	};
};

#endif
