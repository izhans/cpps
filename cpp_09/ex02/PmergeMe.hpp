#ifndef PMERGEME_HPP
# define PMERGEME_HPP

#include <iostream>
#include <iterator>
#include <vector>
#include <deque>

#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define BOLD    "\033[1m"

#define EXPLAIN_MODE false

class PmergeMe
{
	public:
		PmergeMe();
		~PmergeMe();
		PmergeMe(const PmergeMe &other);
		PmergeMe &operator=(const PmergeMe &other);
		
		std::vector<int> sortVector(std::vector<int> &input);
		std::deque<int> sortDeque(std::deque<int> &input);
	
	private:
		template <typename Container, typename PairContainer>
		Container sort(Container &input, int level);
	
		template <typename Container>
		void insertSorted(Container &chain, int value, int index);

		template <typename Container>
		Container getJacobsthal(int pending);

		template <typename Container>
		void printPairs(Container &pairs, int straggler)
		{
			std::cout << "-- PAIRS [big, small] --" << std::endl;
			
			for (size_t i = 0; i < pairs.size(); i++)
				std::cout << "[" << pairs[i].first << ", " << pairs[i].second << "]" << std::endl;

			if (straggler)
				std::cout << "[" << straggler << "]" << std::endl;

			std::cout << "-- END PAIRS --" << std::endl;
		}

		template <typename Container>
		void print(Container &container, std::string title)
		{
			std::cout << title << GREEN << " [ ";

			for (size_t i = 0; i < container.size(); i++)
				std::cout << container[i] << " ";

			std::cout << "]" << RESET << std::endl;
		}
};

template <typename Container, typename PairContainer>
Container PmergeMe::sort(Container &input, int level)
{
	if (EXPLAIN_MODE)
		std::cout << CYAN << "=== LEVEL " << level << " ===" << RESET << std::endl;

	// 0. Break recursion
	if (input.size() < 2)
	{
		if (EXPLAIN_MODE)
			std::cout << YELLOW << "=== END of recursion - bye LEVEL " << level << " ===" << RESET << std::endl;
		return input;
	}
	
	// 1. Make ordered pairs
	int straggler = 0;
	if (input.size() % 2 != 0)
		straggler = input.back();

	PairContainer pairs;
	for (size_t i = 0; i +1 < input.size(); i += 2)
	{
		int a = input[i];
		int b = input[i +1];

		if (a > b)
			pairs.push_back(std::make_pair(a, b));
		else
			pairs.push_back(std::make_pair(b, a));
	}

	if (EXPLAIN_MODE)
		printPairs(pairs, straggler);
	
	// 2. Send bigs recursively
	Container bigs;
	for (size_t i = 0; i < pairs.size(); i++)
		bigs.push_back(pairs[i].first);
	
	Container mainChain = sort<Container, PairContainer>(bigs, level +1); // recursive call
	
	if (EXPLAIN_MODE)
	{
		std::cout << YELLOW << "=== LEVEL UP -> on " << level << " ===" << RESET << std::endl;
		print(mainChain, "bigs sorted\t");
	}

	// 3. Insert smalls following jacobsthal order
	// 3.1. Reorder smalls (to match their pair position)
	Container smalls;
	for (size_t i = 0; i < mainChain.size(); i++)
	{
		for (size_t j = 0; j < pairs.size(); j++)
		{
			if (mainChain[i] == pairs[j].first)
			{
				smalls.push_back(pairs[j].second);
				break;
			}
		}
	}

	if (EXPLAIN_MODE)
		print(smalls, "smalls\t\t");

	// 3.2 Insert the pair of the first big in the first position (because is smaller than all the bigs)
	mainChain.insert(mainChain.begin(), smalls[0]);
	
	if (EXPLAIN_MODE)
	{
		std::cout << "inserting " << BOLD << MAGENTA << smalls[0] << RESET << "\t(first small)\t\t\t";
		print(mainChain, "->");
	}

	// 3.3 Insert the rest of the small with jacobsthal
	Container j = getJacobsthal<Container>(smalls.size());

	for (size_t i = 0; i < smalls.size() -1; i++)
	{	
		int index = j[i] + i +1; // pair original pos + loop inserted elements + 1st inserted element
		insertSorted(mainChain, smalls[j[i]], index);
	}

	// 4. Insert straggler (if it exists)
	if (straggler)
		insertSorted(mainChain, straggler, mainChain.size());

	return mainChain;
}

template <typename Container>
Container PmergeMe::getJacobsthal(int pending)
{
	Container jacobsthal;

	int n_2;
	int n_1 = 1;
	int n = 3;

	while (n_1 < pending)
	{
		if (n > pending)
			n = pending;

		for (int i = n; i > n_1; i--)
			jacobsthal.push_back(i -1);

		n_2 = n_1;
		n_1 = n;
		n = n_1 + 2 * n_2;
	}

	return jacobsthal;
}

template <typename Container>
void PmergeMe::insertSorted(Container &chain, int value, int index)
{
	// index refers to the max position where to search (a1, a2, a3...) -> it is defined by the big pair position
	if (EXPLAIN_MODE)
		std::cout << "inserting " << BOLD << MAGENTA << value << RESET << "\tsearching pos until index " << index;
	
	// lower_bound uses binary search to find the position where to insert
	typename Container::iterator pos = std::lower_bound(chain.begin(), chain.begin() + index, value);
	chain.insert(pos, value);

	if (EXPLAIN_MODE)
		print(chain, "\t->");
}

#endif
