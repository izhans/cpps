#include <iostream>
#include "PmergeMe.hpp"
#include <sstream>
#include <vector>
#include <deque>

static bool validateAndCastNumber(std::string numStr, int &num);
static void printVec(std::vector<int> &list, std::string title);
static bool isOrdered(std::vector<int> v);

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
	// TODO sort vector
	vector = p.sortVector(vector);
	// TODO sort deque
	
	// TODO validador de que está ordenado
	printVec(vector, "vector");
	std::cout << std::boolalpha << "is ordered? " << isOrdered(vector) << std::endl;

	return 0;
}

static bool validateAndCastNumber(std::string numStr, int &num)
{
	std::stringstream ss(numStr);
	char extra;

	return ((ss >> num) && !(ss >> extra) && num > 0);
}

static void printVec(std::vector<int> &list, std::string title)
{
	std::cout << title << " [ ";
	for (size_t i = 0; i < list.size(); i++)
	{
		std::cout << list[i] << " ";
	}
	std::cout << "]\n";
}

static bool isOrdered(std::vector<int> v)
{
	for (size_t i = 1; i < v.size(); i++)
	{
		if (v[i] < v[i -1])
		{
			std::cout << "wrong order " << v[i -1] << " not < " << v[i] << std::endl;

			return false;
		}
	}
	
	return true;
}
