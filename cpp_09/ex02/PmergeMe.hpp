#ifndef PMERGEME_HPP
# define PMERGEME_HPP

#include <vector>
#include <deque>

class PmergeMe
{
	private:
	public:
		PmergeMe();
		~PmergeMe();
		PmergeMe(const PmergeMe &other);
		PmergeMe &operator=(const PmergeMe &other);

		// void sortVector(std::vector<int> &input);
		// void sortDeque(std::deque<int> &input);

		std::vector<int> sortVector(std::vector<int> &input);
		// std::deque<int> sortDeque(std::deque<int> &input);
};

#endif
