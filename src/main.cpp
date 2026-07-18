/**
 * @file main.cpp
 * @brief Entry point that runs the demo/test suite.
 * @author Dikshant Agrawal
 * @date 2026-07-18
 */

#include <iostream>

void allTests();

int main() {
	std::cout << "Running shopping-db-cpp demo tests..." << std::endl
			<< std::endl;

	allTests();

	std::cout << "Done. (No output above means all assertions passed.)"
			<< std::endl;
	return 0;
}
