#ifndef BITCOINEXCHANGE_HPP
#define BITCOINEXCHANGE_HPP

#include <map>
#include <string>

class BitcoinExchange
{
public:
	BitcoinExchange();
	BitcoinExchange(const BitcoinExchange &other);
	BitcoinExchange &operator=(const BitcoinExchange &other);
	~BitcoinExchange();

	void loadDatabase(const std::string &filename);
	void processInput(const std::string &filename) const;

private:
	std::map<std::string, double> _rates;

	void processLine(const std::string &line) const;
	static bool isValidDate(const std::string &date);
	static bool parseNumber(const std::string &str, double &out);
	static std::string trim(const std::string &str);
};

#endif
