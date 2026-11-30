#include <iostream>
#include "PmergeMe.hpp"
#include <sstream>
#include <vector>
#include <deque>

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
		std::cerr << "Usage ./PmergeMe n_1 n_2 n_3 ... n_n" << std::endl;
		return 1;
	}

	std::vector<int> vector;
	std::deque<int> deque;

	while (*(++argv))
	{
		int n;
		if (!validateAndCastNumber(*argv, n))
		{
			std::cerr << "Invalid argument: " << *argv << std::endl;
			return 1;
		}
		
		vector.push_back(n);
		deque.push_back(n);
	}

	PmergeMe p;
	
	// sort vector
	vector = p.sortVector(vector);
	print(vector, "vector");
	std::cout << std::boolalpha << "is vector sorted? " << isSorted(vector) << std::endl;
	
	// sort deque
	deque = p.sortDeque(deque);
	print(deque, "deque");
	std::cout << std::boolalpha << "is deque sorted? " << isSorted(deque) << std::endl;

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
	std::cout << title << " [ ";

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
