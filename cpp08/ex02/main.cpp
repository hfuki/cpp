#include <iostream>
#include <list>
#include <string>
#include <vector>
#include "MutantStack.hpp"

static void subjectTest(void)
{
	std::cout << "===== 1. subject の例（MutantStack） =====\n";
	MutantStack<int> mstack;

	mstack.push(5);
	mstack.push(17);
	std::cout << mstack.top() << std::endl;
	mstack.pop();
	std::cout << mstack.size() << std::endl;
	mstack.push(3);
	mstack.push(5);
	mstack.push(737);
	mstack.push(0);

	MutantStack<int>::iterator it = mstack.begin();
	MutantStack<int>::iterator ite = mstack.end();

	++it;
	--it;
	while (it != ite)
	{
		std::cout << *it << std::endl;
		++it;
	}
	std::stack<int> s(mstack);
	std::cout << "std::stack にコピー後の top = " << s.top() << "   (0 が正解)\n";
}

static void listTest(void)
{
	std::cout << "\n===== 2. 同じ操作を std::list で（1 と同じ出力なら正解） =====\n";
	std::list<int> lst;

	lst.push_back(5);
	lst.push_back(17);
	std::cout << lst.back() << std::endl;
	lst.pop_back();
	std::cout << lst.size() << std::endl;
	lst.push_back(3);
	lst.push_back(5);
	lst.push_back(737);
	lst.push_back(0);

	std::list<int>::iterator it = lst.begin();
	std::list<int>::iterator ite = lst.end();

	++it;
	--it;
	while (it != ite)
	{
		std::cout << *it << std::endl;
		++it;
	}
}

static void stackApiTest(void)
{
	std::cout << "\n===== 3. std::stack の機能がそのまま使えるか =====\n";
	MutantStack<int> m;

	std::cout << "empty: " << (m.empty() ? "yes" : "no") << "   (yes が正解)\n";
	for (int i = 1; i <= 5; i++)
		m.push(i * 10);
	std::cout << "size: " << m.size() << ", top: " << m.top() << "   (5, 50 が正解)\n";
	m.top() = 99;
	std::cout << "top を 99 に書き換え: " << m.top() << "\n";
}

static void iteratorTest(void)
{
	std::cout << "\n===== 4. 逆順 / 書き換え / const イテレータ =====\n";
	MutantStack<int> m;

	for (int i = 1; i <= 5; i++)
		m.push(i);

	std::cout << "reverse (top から): ";
	for (MutantStack<int>::reverse_iterator rit = m.rbegin(); rit != m.rend(); ++rit)
		std::cout << *rit << " ";
	std::cout << "  (5 4 3 2 1 が正解)\n";

	for (MutantStack<int>::iterator it = m.begin(); it != m.end(); ++it)
		*it *= 100;

	const MutantStack<int>& cref = m;
	std::cout << "const で読む       : ";
	for (MutantStack<int>::const_iterator cit = cref.begin(); cit != cref.end(); ++cit)
		std::cout << *cit << " ";
	std::cout << "  (100 200 300 400 500 が正解)\n";
}

static void copyTest(void)
{
	std::cout << "\n===== 5. コピーはディープコピーか =====\n";
	MutantStack<std::string> a;

	a.push("foo");
	a.push("bar");

	MutantStack<std::string> b(a);
	b.push("baz");

	MutantStack<std::string> c;
	c = b;
	c.pop();
	c.top() = "changed";

	std::cout << "a: ";
	for (MutantStack<std::string>::iterator it = a.begin(); it != a.end(); ++it)
		std::cout << *it << " ";
	std::cout << "  (foo bar が正解)\nb: ";
	for (MutantStack<std::string>::iterator it = b.begin(); it != b.end(); ++it)
		std::cout << *it << " ";
	std::cout << "  (foo bar baz が正解)\nc: ";
	for (MutantStack<std::string>::iterator it = c.begin(); it != c.end(); ++it)
		std::cout << *it << " ";
	std::cout << "  (foo changed が正解)\n";
}

static void otherContainerTest(void)
{
	std::cout << "\n===== 6. 内部コンテナを std::vector にしても動くか =====\n";
	MutantStack<int, std::vector<int> > m;

	for (int i = 0; i < 3; i++)
		m.push(i);
	for (MutantStack<int, std::vector<int> >::iterator it = m.begin(); it != m.end(); ++it)
		std::cout << *it << " ";
	std::cout << "  (0 1 2 が正解)\n";
}

int main(void)
{
	subjectTest();
	listTest();
	stackApiTest();
	iteratorTest();
	copyTest();
	otherContainerTest();
	return 0;
}
