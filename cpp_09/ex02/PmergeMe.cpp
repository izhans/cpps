#include "PmergeMe.hpp"




PmergeMe::PmergeMe() {}
PmergeMe::~PmergeMe() {}


std::vector<int> PmergeMe::sortVector(std::vector<int> &input)
{
	return sort<std::vector<int>, std::vector<std::pair<int, int> > >(input);
}

std::deque<int> PmergeMe::sortDeque(std::deque<int> &input)
{
	return sort<std::deque<int>, std::deque<std::pair<int, int> > >(input);
}
