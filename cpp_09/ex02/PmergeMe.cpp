#include "PmergeMe.hpp"

PmergeMe::PmergeMe() {}
PmergeMe::~PmergeMe() {}

PmergeMe::PmergeMe(const PmergeMe &other)
{
	(void)other;
}

PmergeMe &PmergeMe::operator=(const PmergeMe &other)
{
	(void)other;
	return *this;
}

std::vector<int> PmergeMe::sortVector(std::vector<int> &input)
{
	return sort<std::vector<int>, std::vector<std::pair<int, int> > >(input, 0);
}

std::deque<int> PmergeMe::sortDeque(std::deque<int> &input)
{
	return sort<std::deque<int>, std::deque<std::pair<int, int> > >(input, 0);
}
