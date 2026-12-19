#ifndef INTERN_HPP
# define INTERN_HPP

#include <iostream>
#include <string>

#include "AForm.hpp"

class Intern
{
private:
	AForm* makeShrubberyCreationForm(const std::string& target) const;
	AForm* makeRobotomyRequestForm(const std::string& target) const;
	AForm* makePresidentialPardonForm(const std::string& target) const;

public:
	Intern(void);
	Intern(const Intern& other);
	Intern& operator=(const Intern& other);
	~Intern(void);

	AForm* makeForm(const std::string& formName, const std::string& target) const;
};

#endif
