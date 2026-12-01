#include <iostream>
#include "PmergeMe.hpp"
#include <sstream>
#include <vector>
#include <deque>
#include <ctime>
#include <iomanip>

//  ./PmergeMe 4447 801 20 3 4 5 4 8 90 42 54

static bool validateAndCastNumber(std::string numStr, int &num);

template <typename Container>
static void print(Container &container, std::string title);

template <typename Container>
static bool isSorted(Container &container);

int main(int argc, char *argv[])
{
	if (argc < 2)
	{
		std::cerr << BOLD << RED << "Usage ./PmergeMe n_1 n_2 n_3 ... n_n" << std::endl;
		return 1;
	}

	std::vector<int> vector;
	std::deque<int> deque;

	// take args
	while (*(++argv))
	{
		int n;
		if (!validateAndCastNumber(*argv, n))
		{
			std::cerr << BOLD << RED << "Invalid argument: " << *argv << std::endl;
			return 1;
		}
		
		vector.push_back(n);
		deque.push_back(n);
	}

	PmergeMe p;
	clock_t start;
	clock_t end;
	double vectorTime;
	double dequeTime;

	// vector
	start = clock();
	std::vector<int> sortedVector = p.sortVector(vector);
	end = clock();

	vectorTime = static_cast<double>(end - start) / CLOCKS_PER_SEC;

	// deque
	start = clock();
	std::deque<int> sortedDeque = p.sortDeque(deque);
	end = clock();

	dequeTime = static_cast<double>(end - start) / CLOCKS_PER_SEC;

	// print output
	print(vector, "Before:\t");

	if (isSorted(sortedVector) && isSorted(sortedDeque))
		print(sortedVector, "After:\t");
	else
		std::cout << BOLD << RED << "something went wrong and container is not ordered :o" << std::endl;

	double toMs = 1000;
	std::cout << std::fixed << std::setprecision(5);
	std::cout << "Time to process a range of " << vector.size() << " elements with std::vector:\t" << vectorTime * toMs << " ms" << std::endl;
	std::cout << "Time to process a range of " << deque.size() << " elements with std::deque: \t" << dequeTime * toMs << " ms" << std::endl;
	
	return 0;
}

static bool validateAndCastNumber(std::string numStr, int &num)
{
	std::stringstream ss(numStr);
	char extra;

	return ((ss >> num) && !(ss >> extra) && num > 0);
}

template <typename Container>
static void print(Container &container, std::string title)
{
	std::cout << YELLOW << BOLD << title << RESET << " [ ";

	for (size_t i = 0; i < container.size(); i++)
		std::cout << container[i] << " ";

	std::cout << "]" << std::endl;
}

template <typename Container>
static bool isSorted(Container &container)
{
	if (container.size() < 2)
		return true;

	typename Container::const_iterator it = container.begin();
	typename Container::const_iterator next = it;
	++next;

	while (next != container.end())
	{
		if (*it > *next)
			return false;

		++it;
		++next;
	}
	return true;
}
