#ifndef PMERGEME_HPP
# define PMERGEME_HPP

#include <iostream>
#include <iterator>
#include <vector>
#include <deque>

class PmergeMe
{
	public:
		PmergeMe();
		~PmergeMe();
		PmergeMe(const PmergeMe &other);
		PmergeMe &operator=(const PmergeMe &other);

		// void sortDeque(std::deque<int> &input);
		
		std::vector<int> sortVector(std::vector<int> &input);
		std::deque<int> sortDeque(std::deque<int> &input);
	
	private:
		template <typename Container, typename PairContainer>
		Container sort(Container &input)
		{
			print(input, "received"); // TODO borrar

			// 0. Break recursion
			if (input.size() < 2)
				return input;
			
			// 1 y 2. Make ordered pairs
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

			printPairs(pairs, straggler); // TODO borrar
			
			// 3. Send bigs recursively
			Container bigs;
			for (size_t i = 0; i < pairs.size(); i++)
				bigs.push_back(pairs[i].first);
			
			Container mainChain = sort<Container, PairContainer>(bigs); // recursive call

			// Fin de la recursion -> solo tiene un numero
			// reorder smalls (to match their pair position)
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
			
			print(smalls, "smalls"); // reordenados para estar en la misma pos que su pareja grande

			// 4. Insertamos siguiendo el orden de jacobstal -> continuar razonamiento
			// 4.1 insertamos la pareja del primer big alante del todo
			std::cout << "inserting first: " << smalls[0] << " -> ";
			mainChain.insert(mainChain.begin(), smalls[0]);
			print(mainChain, "sorted");  // TODO borrar


			// 4.2 el resto con jacobstal
			Container j = getJacobsthal<Container>(smalls.size());
			print(j, "jacobsthal");  // TODO borrar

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
			
			
			print(mainChain, "ending with");  // TODO borrar

			return mainChain;
		}
	

		template <typename Container>
		void insertSorted(Container &chain, int value, int index)
		{
			// lower_bound uses binary search to find the position where to insert
			// index marca el indice donde estamos (a1, a2, a3...) -> aka no hay que recorrer hasta más de esa pos
			// TODO ver si index esta incluido para buscar o no (no deberia estarlo)
			std::cout << "inserting for index " << index << std::endl;
			// Container::iterator pos = std::lower_bound(chain.begin(), chain.end(), value);
			typename Container::iterator pos = std::lower_bound(chain.begin(), chain.begin() + index, value);
			chain.insert(pos, value);

			print(chain, "after insert ->");  // TODO borrar
		}


		template <typename Container>
		Container getJacobsthal(int pending)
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
			std::cout << title << " [ ";

			for (size_t i = 0; i < container.size(); i++)
				std::cout << container[i] << " ";

			std::cout << "]" << std::endl;
		}

};

#endif
