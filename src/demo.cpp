#include <iostream>
#include <cassert>
#include <vector>
#include <iomanip>

#ifdef _WIN32
#define NOMINMAX
#define NOCRYPT
#include <windows.h>
#endif

#include "bitset.h"

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    std::cout << "Ещё не реализовано";
	return 0;
}