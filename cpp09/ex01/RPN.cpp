#include "RPN.hpp"
#include <cctype>
#include <sstream>
#include <stdexcept>

RPN::RPN() {}

RPN::RPN(const RPN &other) : _stack(other._stack) {}

RPN &RPN::operator=(const RPN &other)
{
	if (this != &other)
		_stack = other._stack;
	return *this;
}

RPN::~RPN() {}

bool RPN::isOperator(char c)
{
	return c == '+' || c == '-' || c == '*' || c == '/';
}

long RPN::applyOperator(long a, long b, char op)
{
	if (op == '+')
		return a + b;
	if (op == '-')
		return a - b;
	if (op == '*')
		return a * b;
	if (b == 0)
		throw std::runtime_error("Error");
	return a / b;
}

long RPN::evaluate(const std::string &expr)
{
	while (!_stack.empty())
		_stack.pop();
	std::istringstream iss(expr);
	std::string token;
	while (iss >> token)
	{
		if (token.size() != 1)
			throw std::runtime_error("Error");
		char c = token[0];
		if (std::isdigit(static_cast<unsigned char>(c)))
			_stack.push(c - '0');
		else if (isOperator(c))
		{
			if (_stack.size() < 2)
				throw std::runtime_error("Error");
			long b = _stack.top();
			_stack.pop();
			long a = _stack.top();
			_stack.pop();
			_stack.push(applyOperator(a, b, c));
		}
		else
			throw std::runtime_error("Error");
	}
	if (_stack.size() != 1)
		throw std::runtime_error("Error");
	return _stack.top();
}
