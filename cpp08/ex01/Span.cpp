#include "Span.hpp"
#include <algorithm>
#include <numeric>

Span::Span() : _maxSize(0) {}

Span::Span(unsigned int n) : _maxSize(n)
{
	_numbers.reserve(n);
}

Span::Span(const Span &other) : _maxSize(other._maxSize), _numbers(other._numbers) {}

Span &Span::operator=(const Span &other)
{
	if (this != &other)
	{
		_maxSize = other._maxSize;
		_numbers = other._numbers;
	}
	return *this;
}

Span::~Span() {}

void Span::addNumber(int number)
{
	if (_numbers.size() >= _maxSize)
		throw FullException();
	_numbers.push_back(number);
}

long Span::shortestSpan() const
{
	if (_numbers.size() < 2)
		throw NoSpanException();
	std::vector<long> sorted(_numbers.begin(), _numbers.end());
	std::sort(sorted.begin(), sorted.end());
	std::vector<long> diffs(sorted.size());
	std::adjacent_difference(sorted.begin(), sorted.end(), diffs.begin());
	return *std::min_element(diffs.begin() + 1, diffs.end());
}

long Span::longestSpan() const
{
	if (_numbers.size() < 2)
		throw NoSpanException();
	long minValue = *std::min_element(_numbers.begin(), _numbers.end());
	long maxValue = *std::max_element(_numbers.begin(), _numbers.end());
	return maxValue - minValue;
}

unsigned int Span::size() const
{
	return _numbers.size();
}

Span::FullException::FullException() : std::runtime_error("Span is full") {}

Span::NoSpanException::NoSpanException() : std::runtime_error("not enough numbers to find a span") {}
