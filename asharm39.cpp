#include <iostream>
#include <vector>
#include <limits>
#include <string>

using ull = unsigned long long;

static std::vector<ull> fib_first_n(std::size_t n) {
	std::vector<ull> out;
	if (n == 0) return out;
	out.reserve(n);
	out.push_back(0);
	if (n == 1) return out;
	out.push_back(1);
	for (std::size_t i = 2; i < n; ++i) {
		ull a = out[i-2];
		ull b = out[i-1];
		if (std::numeric_limits<ull>::max() - b < a) break; // would overflow
		out.push_back(a + b);
	}
	return out;
}

static std::vector<ull> fib_up_to_value(ull maxVal) {
	std::vector<ull> out;
	out.push_back(0);
	if (maxVal == 0) return out;
	out.push_back(1);
	while (true) {
		ull a = out[out.size()-2];
		ull b = out[out.size()-1];
		if (std::numeric_limits<ull>::max() - b < a) break; // would overflow
		ull nxt = a + b;
		if (nxt > maxVal) break;
		out.push_back(nxt);
	}
	return out;
}

static void print_vector(const std::vector<ull>& v) {
	for (size_t i = 0; i < v.size(); ++i) {
		if (i) std::cout << ' ';
		std::cout << v[i];
	}
	std::cout << '\n';
}

int main() {
	std::cout << "Hello + — interactive launcher\n";
	std::cout << "This program can greet you and produce Fibonacci sequences.\n\n";

	while (true) {
		std::cout << "Menu:\n";
		std::cout << "  1) Say Hello\n";
		std::cout << "  2) Print first n Fibonacci numbers\n";
		std::cout << "  3) Print Fibonacci numbers up to max value\n";
		std::cout << "  4) Exit\n";
		std::cout << "Choose an option (1-4): ";

		int choice = 0;
		if (!(std::cin >> choice)) {
			std::cin.clear();
			std::string dummy; std::getline(std::cin, dummy);
			std::cout << "Invalid input. Please enter a number.\n";
			continue;
		}

		if (choice == 1) {
			std::cout << "Hello there! What's your name? ";
			std::string name;
			std::cin >> std::ws;
			std::getline(std::cin, name);
			if (name.empty()) name = "friend";
			std::cout << "Hello, " << name << "! Nice to meet you.\n\n";
		} else if (choice == 2) {
			std::cout << "Enter n (non-negative integer): ";
			long long n; if (!(std::cin >> n) || n < 0) {
				std::cin.clear(); std::string dummy; std::getline(std::cin, dummy);
				std::cout << "Invalid value for n.\n\n";
				continue;
			}
			auto seq = fib_first_n(static_cast<std::size_t>(n));
			std::cout << "First " << n << " Fibonacci numbers:\n";
			print_vector(seq);
			std::cout << '\n';
		} else if (choice == 3) {
			std::cout << "Enter max value (non-negative integer): ";
			unsigned long long maxv; if (!(std::cin >> maxv)) {
				std::cin.clear(); std::string dummy; std::getline(std::cin, dummy);
				std::cout << "Invalid value.\n\n";
				continue;
			}
			auto seq = fib_up_to_value(maxv);
			std::cout << "Fibonacci numbers <= " << maxv << ":\n";
			print_vector(seq);
			std::cout << '\n';
		} else if (choice == 4) {
			std::cout << "Goodbye!\n";
			break;
		} else {
			std::cout << "Unknown option. Please choose 1-4.\n\n";
		}
	}

	return 0;
}
