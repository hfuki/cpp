#include <deque>
#include <iostream>
#include <list>
#include <vector>
#include "easyfind.hpp"

int main(void)
{
	std::cout << "===== 1. std::vector で見つかる =====\n";
	std::vector<int> v;

	for (int i = 0; i < 5; i++)
		v.push_back(i * 10);
	try
	{
		std::vector<int>::iterator it = easyfind(v, 20);

		std::cout << "OK: 見つかった値 = " << *it << "\n";
		std::cout << "    先頭からの位置 = " << (it - v.begin()) << "   (2 が正解)\n";
	}
	catch (std::exception& e)
	{
		std::cout << "NG: " << e.what() << "\n";
	}

	std::cout << "\n===== 2. 見つからない =====\n";
	try
	{
		easyfind(v, 99);
		std::cout << "NG: 例外が出ていない\n";
	}
	catch (std::exception& e)
	{
		std::cout << "OK: " << e.what() << "\n";
	}

	std::cout << "\n===== 3. std::list でも動くか =====\n";
	std::list<int> l;

	l.push_back(7);
	l.push_back(8);
	l.push_back(9);
	try
	{
		std::list<int>::iterator it = easyfind(l, 8);

		std::cout << "OK: " << *it << "\n";
	}
	catch (std::exception& e)
	{
		std::cout << "NG: " << e.what() << "\n";
	}

	std::cout << "\n===== 4. std::deque でも動くか =====\n";
	std::deque<int> d;

	d.push_back(1);
	d.push_back(2);
	try
	{
		std::deque<int>::iterator it = easyfind(d, 2);

		std::cout << "OK: " << *it << "\n";
	}
	catch (std::exception& e)
	{
		std::cout << "NG: " << e.what() << "\n";
	}

	std::cout << "\n===== 5. 重複があるとき最初を返すか =====\n";
	std::vector<int> dup;

	dup.push_back(5);
	dup.push_back(5);
	dup.push_back(5);
	try
	{
		std::vector<int>::iterator it = easyfind(dup, 5);

		std::cout << "位置 = " << (it - dup.begin()) << "   (0 が正解)\n";
	}
	catch (std::exception& e)
	{
		std::cout << "NG: " << e.what() << "\n";
	}

	std::cout << "\n===== 6. 空のコンテナ =====\n";
	std::vector<int> empty;

	try
	{
		easyfind(empty, 1);
		std::cout << "NG: 例外が出ていない\n";
	}
	catch (std::exception& e)
	{
		std::cout << "OK: " << e.what() << "\n";
	}

	std::cout << "\n===== 7. 返ったイテレータで書き換えられるか =====\n";
	try
	{
		std::vector<int>::iterator it = easyfind(v, 30);

		*it = 333;
		std::cout << "v[3] = " << v[3] << "   (333 が正解)\n";
	}
	catch (std::exception& e)
	{
		std::cout << "NG: " << e.what() << "\n";
	}

	return 0;
}
