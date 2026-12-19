#include "easyfind.hpp"

const char* NotFoundException::what(void) const throw()
{
	return "easyfind: value not found";
}
