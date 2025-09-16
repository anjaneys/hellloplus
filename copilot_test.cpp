// empty
#include <iostream>
#include <vector>
#include <limits>

// Returns the first n Fibonacci numbers in a vector.
// Sequence starts: 0, 1, 1, 2, 3, ...
// If n == 0 -> empty vector; n == 1 -> {0}.
std::vector<unsigned long long> fib_first_n(std::size_t n) {
	std::vector<unsigned long long> out;
	out.reserve(n);
	if (n == 0) return out;
	out.push_back(0);
	if (n == 1) return out;
	out.push_back(1);
	for (std::size_t i = 2; i < n; ++i) {
		unsigned long long a = out[i-2];
		unsigned long long b = out[i-1];
		// Prevent overflow: if next would overflow, stop early
		if (std::numeric_limits<unsigned long long>::max() - b < a) break;
		out.push_back(a + b);
	}
	return out;
}

// Returns the Fibonacci numbers up to and including maxVal (all values <= maxVal).
// If maxVal < 0 (impossible for unsigned) or maxVal == 0 -> {0}.
std::vector<unsigned long long> fib_up_to_value(unsigned long long maxVal) {
	std::vector<unsigned long long> out;
	if (maxVal < 0) return out; // never true for unsigned, kept for clarity
	out.push_back(0);
	if (maxVal == 0) return out;
	out.push_back(1);
	while (true) {
		unsigned long long a = out[out.size()-2];
		unsigned long long b = out[out.size()-1];
		if (std::numeric_limits<unsigned long long>::max() - b < a) break; // would overflow
		unsigned long long nxt = a + b;
		if (nxt > maxVal) break;
		out.push_back(nxt);
	}
	return out;
}

int main() {
	// Demo: first 10 Fibonacci numbers
	auto first10 = fib_first_n(10);
	std::cout << "First 10 Fibonacci numbers:";
	for (auto v : first10) std::cout << ' ' << v;
	std::cout << '\n';

	// Demo: Fibonacci numbers up to 1000
	auto upTo1000 = fib_up_to_value(1000);
	std::cout << "Fibonacci numbers <= 1000:";
	for (auto v : upTo1000) std::cout << ' ' << v;
	std::cout << '\n';

	return 0;
}
