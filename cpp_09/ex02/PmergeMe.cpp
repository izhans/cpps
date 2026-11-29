#include "PmergeMe.hpp"
#include <iostream>
#include <iterator>

std::vector<int> getJacobsthal(int pending);
void insertSorted(std::vector<int> &chain, int value, int index);

PmergeMe::PmergeMe() {}
PmergeMe::~PmergeMe() {}

void printVec(std::vector<int> &list, std::string title)
{
	// === print ===
	std::cout << title << " [ ";
	for (size_t i = 0; i < list.size(); i++)
	{
		std::cout << list[i] << " ";
	}
	std::cout << "]\n";
	// === end print ===
}

void printPairs(std::vector<std::pair<int, int> > &pairs, int straggler)
{
	// === print ===
	std::cout << "-- PAIRS [big, small] --" << std::endl;
	
	for (size_t i = 0; i < pairs.size(); i++)
	{
		std::cout << "[" << pairs[i].first << ", " << pairs[i].second << "]" << std::endl;
	}

	if (straggler)
	{
		std::cout << "[" << straggler << "]" << std::endl;
	}

	std::cout << "-- END PAIRS --" << std::endl;
	// === end print ===
}

std::vector<int> PmergeMe::sortVector(std::vector<int> &input)
{
	printVec(input, "received"); // TODO borrar

	// 0. Check fin de la recursión
	if (input.size() < 2)
		return input;
	
	// 1 y 2. Hacer y ordenar parejas
	int straggler = 0;
	if (input.size() % 2 != 0)
		straggler = input.back();

	std::vector<std::pair<int, int> > pairs;
	for (size_t i = 0; i +1 < input.size(); i += 2)
	{
		int a = input[i];
		int b = input[i +1];

		if (a > b)
			pairs.push_back(std::make_pair(a, b));
		else
			pairs.push_back(std::make_pair(b, a));
	}

	printPairs(pairs, straggler); // TODO borrar
	
	// 3. Mandar grandes recursivamente
	std::vector<int> bigs;
	for (size_t i = 0; i < pairs.size(); i++)
	{
		bigs.push_back(pairs[i].first);
	}
	
	std::vector<int> mainChain = sortVector(bigs); // prints sorted when ended

	// Fin de la recursion -> solo tiene un numero
	// reorder smalls (to match their pair position)
	std::vector<int> smalls;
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
	
	printVec(smalls, "smalls"); // reordenados para estar en la misma pos que su pareja grande

	// TODO 4. Insertamos siguiendo el orden de jacobstal -> continuar razonamiento
	// 4.1 insertamos la pareja del primer big alante del todo
	std::cout << "inserting first: " << smalls[0] << " -> ";
	mainChain.insert(mainChain.begin(), smalls[0]);
	printVec(mainChain, "sorted");  // TODO borrar


	// 4.2 el resto con jacobstal
	std::vector<int> j = getJacobsthal(smalls.size());
	printVec(j, "jacobsthal");  // TODO borrar

	for (size_t i = 0; i < smalls.size() -1; i++)
	{	
		std::cout << "inserting " << smalls[j[i]] << " with index [" << j[i] << "] for i=" << i << std::endl;
		insertSorted(mainChain, smalls[j[i]], j[i] +i +1); // index = pair original pos + loop inserted elements + 1st inserted element
	}

	if (straggler)
	{
		std::cout << "inserting straggler " << straggler << std::endl;
		insertSorted(mainChain, straggler, mainChain.size());
	}
	
	
	printVec(mainChain, "ending with");  // TODO borrar

	return mainChain;
}

void insertSorted(std::vector<int> &chain, int value, int index)
{
	// lower_bound uses binary search to find the position where to insert
	// index marca el indice donde estamos (a1, a2, a3...) -> aka no hay que recorrer hasta más de esa pos
	// TODO ver si index esta incluido para buscar o no (no deberia estarlo)
	std::cout << "inserting for index " << index << std::endl;
	// std::vector<int>::iterator pos = std::lower_bound(chain.begin(), chain.end(), value);
	std::vector<int>::iterator pos = std::lower_bound(chain.begin(), chain.begin() + index, value);
	chain.insert(pos, value);

	printVec(chain, "after insert ->");  // TODO borrar
}

std::vector<int> getJacobsthal(int pending)
{
	std::vector<int> jacobsthal;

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
