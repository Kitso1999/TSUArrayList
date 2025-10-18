#include <iostream>
#include <vector>
#include <random>
#include "List.h"

int main() {
	List l;
	srand(std::random_device{}());

	for (std::size_t i{}; i < 10; ++i)
		l.insert(i / 2, rand());
	std::cout << l << std::endl;

	List l2 = l; // List l2(l); List l2{l}; List l2 = {l};
	l2.insert(0, 17);
	std::cout << l2 << std::endl;


	List l3;
	l3 = l2 = l;
	std::cout << l3 << std::endl;
}
