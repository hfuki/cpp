#ifndef RPN_HPP
#define RPN_HPP

#include <list>
#include <stack>
#include <string>

class RPN
{
public:
	RPN();
	RPN(const RPN &other);
	RPN &operator=(const RPN &other);
	~RPN();

	long evaluate(const std::string &expr);

private:
	std::stack<long, std::list<long> > _stack;

	static bool isOperator(char c);
	static long applyOperator(long a, long b, char op);
};

#endif
