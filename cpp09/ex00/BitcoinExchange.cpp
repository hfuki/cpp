#include "BitcoinExchange.hpp"
#include <cctype>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>

BitcoinExchange::BitcoinExchange() {}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &other) : _rates(other._rates) {}

BitcoinExchange &BitcoinExchange::operator=(const BitcoinExchange &other)
{
	if (this != &other)
		_rates = other._rates;
	return *this;
}

BitcoinExchange::~BitcoinExchange() {}

std::string BitcoinExchange::trim(const std::string &str)
{
	std::string::size_type start = str.find_first_not_of(" \t\r\n");
	if (start == std::string::npos)
		return "";
	std::string::size_type end = str.find_last_not_of(" \t\r\n");
	return str.substr(start, end - start + 1);
}

bool BitcoinExchange::isValidDate(const std::string &date)
{
	if (date.size() != 10 || date[4] != '-' || date[7] != '-')
		return false;
	for (std::string::size_type i = 0; i < date.size(); ++i)
	{
		if (i == 4 || i == 7)
			continue;
		if (!std::isdigit(static_cast<unsigned char>(date[i])))
			return false;
	}
	int year = std::atoi(date.substr(0, 4).c_str());
	int month = std::atoi(date.substr(5, 2).c_str());
	int day = std::atoi(date.substr(8, 2).c_str());
	if (month < 1 || month > 12 || day < 1)
		return false;
	int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
	bool isLeap = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
	if (isLeap)
		daysInMonth[1] = 29;
	return day <= daysInMonth[month - 1];
}

bool BitcoinExchange::parseNumber(const std::string &str, double &out)
{
	std::string::size_type i = 0;
	if (i < str.size() && (str[i] == '-' || str[i] == '+'))
		++i;
	bool hasDigit = false;
	bool hasDot = false;
	for (; i < str.size(); ++i)
	{
		if (std::isdigit(static_cast<unsigned char>(str[i])))
			hasDigit = true;
		else if (str[i] == '.' && !hasDot)
			hasDot = true;
		else
			return false;
	}
	if (!hasDigit)
		return false;
	out = std::strtod(str.c_str(), NULL);
	return true;
}

void BitcoinExchange::loadDatabase(const std::string &filename)
{
	std::ifstream file(filename.c_str());
	if (!file.is_open())
		throw std::runtime_error("Error: could not open database.");
	std::string line;
	std::getline(file, line);
	while (std::getline(file, line))
	{
		if (trim(line).empty())
			continue;
		std::string::size_type comma = line.find(',');
		if (comma == std::string::npos)
			throw std::runtime_error("Error: bad database line => " + line);
		std::string date = trim(line.substr(0, comma));
		std::string rateStr = trim(line.substr(comma + 1));
		double rate;
		if (!isValidDate(date) || !parseNumber(rateStr, rate) || rate < 0)
			throw std::runtime_error("Error: bad database line => " + line);
		_rates[date] = rate;
	}
	if (_rates.empty())
		throw std::runtime_error("Error: database is empty.");
}

void BitcoinExchange::processInput(const std::string &filename) const
{
	std::ifstream file(filename.c_str());
	if (!file.is_open())
		throw std::runtime_error("Error: could not open file.");
	std::string line;
	if (!std::getline(file, line))
		throw std::runtime_error("Error: input file is empty.");
	if (trim(line) != "date | value")
		processLine(line);
	while (std::getline(file, line))
		processLine(line);
}

void BitcoinExchange::processLine(const std::string &line) const
{
	std::string::size_type sep = line.find(" | ");
	if (sep == std::string::npos)
	{
		std::cout << "Error: bad input => " << line << std::endl;
		return;
	}
	std::string date = trim(line.substr(0, sep));
	std::string valueStr = trim(line.substr(sep + 3));
	double value;
	if (!isValidDate(date) || !parseNumber(valueStr, value))
	{
		std::cout << "Error: bad input => " << line << std::endl;
		return;
	}
	if (value < 0)
	{
		std::cout << "Error: not a positive number." << std::endl;
		return;
	}
	if (value > 1000)
	{
		std::cout << "Error: too large a number." << std::endl;
		return;
	}
	std::map<std::string, double>::const_iterator it = _rates.lower_bound(date);
	if (it == _rates.end() || it->first != date)
	{
		if (it == _rates.begin())
		{
			std::cout << "Error: no data before => " << date << std::endl;
			return;
		}
		--it;
	}
	std::cout << date << " => " << valueStr << " = " << std::setprecision(10) << value * it->second << std::endl;
}
