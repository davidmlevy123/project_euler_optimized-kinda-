#include "answers.h"
#include <utility>
#include <set>

using std::cout; using std::cin;

namespace answers {

	void Q31() {
		int x, num_of_combos = 0;
		cout << "enter the number(pounds) that you want all the combinations of coins to get to it: ";
		cin >> x;
		auto start = std::chrono::steady_clock::now();
		const int coins[8] = { 1, 2, 5, 10, 20, 50, 100, 200 };
		x = x * 100; // Switch x to pence.
		long long int ans = helpers::count_combos(x, coins, 8);
		auto stop = std::chrono::steady_clock::now();
		cout << "there are: " << ans << " combos" << '\n';
		cout << '\n' << "-------------------------------------------------------------------------------------------------\n";
		auto duration_micro = std::chrono::duration_cast<std::chrono::microseconds>(stop - start);
		auto duration_mil = std::chrono::duration_cast<std::chrono::milliseconds>(stop - start);
		auto duration_sec = std::chrono::duration_cast<std::chrono::seconds>(stop - start);
		cout << "Time taken: " << (long double)duration_micro.count() << " microseconds" << '\n';
		cout << "Time taken: " << (long double)duration_mil.count() << " milliseconds" << '\n';
		cout << "Time taken: " << (long double)duration_sec.count() << " seconds" << '\n';
		cout << "-------------------------------------------------------------------------------------------------\n";
	}
	void Q32() {
		int n;
		uint64_t sum_of_pandigital_products = 0;
		std::unordered_set<uint64_t> unique_products; // hash maps with all the unique products, we use it to avoid counting multiple times.
		cout << "enter the number of digits to find the sum of all the pandigital products: ";
		cin >> n;
		std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
		int ciel = (n + 1) / 2;
		int floor = n / 2;
		uint64_t max_product = helpers::my_power(10, floor) - 1; // the max product is the max number with floor digits.
		for (int d1 = 1; d1 <= ciel / 2; ++d1) {
			int d2 = ciel - d1;

			// we calculate the min and max multiplicand and multiplier based on the number of digits. We do it once to save time.
			uint64_t max_multiplicand = helpers::my_power(10, d1) - 1; // the max multiplicand is the max number with d1 digits.
			uint64_t min_multiplicand = helpers::my_power(10, d1 - 1); // the min multiplicand is the min number with d1 digits.
			uint64_t max_multiplier = helpers::my_power(10, d2) - 1; // the max multiplier is the max number with d2 digits.
			uint64_t min_multiplier = helpers::my_power(10, d2 - 1); // the min multiplier is the min number with d2 digits.

			for (int i = min_multiplicand; i <= max_multiplicand; ++i) {
				for (int j = min_multiplier; j <= max_multiplier; ++j) {
					uint64_t product = i * j;
					if (product > max_product) {
						break; // if the product is bigger than the max product we break because all the other products will be bigger.
					}
					if (helpers::is_pandigital(i, j, product, n)) {
						unique_products.insert(product);// add it if it is a pandigital product.
					}
				}
			}
		}
		for (const auto& product : unique_products) {
			sum_of_pandigital_products += product;
		}
		std::chrono::steady_clock::time_point stop = std::chrono::steady_clock::now();
		cout << "the sum of all the pandigital products is: " << sum_of_pandigital_products << '\n';
		std::cout << "-------------------------------------------------------------------------------------------------\n";
		auto duration_micro = std::chrono::duration_cast<std::chrono::microseconds>(stop - start);
		auto duration_mil = std::chrono::duration_cast<std::chrono::milliseconds>(stop - start);
		auto duration_sec = std::chrono::duration_cast<std::chrono::seconds>(stop - start);
		std::cout << "Time taken: " << (long double)duration_micro.count() << " microseconds" << '\n';
		std::cout << "Time taken: " << (long double)duration_mil.count() << " milliseconds" << '\n';
		std::cout << "Time taken: " << (long double)duration_sec.count() << " seconds" << '\n';
		std::cout << "-------------------------------------------------------------------------------------------------\n";
	}
	void Q33() {
		int num_of_digs;
		uint64_t full_denom = 1, full_numi = 1;
		std::set<std::pair<uint64_t, uint64_t>> unique_canceles;
		cout << "enter the max number of digits for the numerator/denominator: ";
		cin >> num_of_digs;
		std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
		uint64_t max_num = helpers::my_power(10, num_of_digs);
		for (int numerator = 10; numerator < max_num; ++numerator) {
			for (int denominator = numerator + 1; denominator < max_num; ++denominator) {
				std::pair<uint64_t, uint64_t> canceled_num = helpers::is_cancelable(numerator, denominator);
				if (canceled_num.first != 0) {
					unique_canceles.insert({ numerator, denominator });
				}
			}
		}
		std::chrono::steady_clock::time_point stop = std::chrono::steady_clock::now();
		cout << "the amount of unique cancelable fractions is: " << unique_canceles.size() << '\n';
		for (const auto& fraction : unique_canceles) {
			full_numi *= fraction.first;
			full_denom *= fraction.second;
			cout << fraction.first << "/" << fraction.second << " ";
			uint64_t gcd = helpers::GCD(full_denom, full_numi);
			full_numi /= gcd;
			full_denom /= gcd;
		}
		// doesnt work dor 3+ becasue of overflow, can be fixed using bigint or primefactors with a vector for the number.
		cout << '\n' << "the answer is: " << full_denom << '\n';
		 std::cout << '\n' << "-------------------------------------------------------------------------------------------------\n";
		auto duration_micro = std::chrono::duration_cast<std::chrono::microseconds>(stop - start);
		auto duration_mil = std::chrono::duration_cast<std::chrono::milliseconds>(stop - start);
		auto duration_sec = std::chrono::duration_cast<std::chrono::seconds>(stop - start);
		std::cout << "Time taken: " << (long double)duration_micro.count() << " microseconds" << '\n';
		std::cout << "Time taken: " << (long double)duration_mil.count() << " milliseconds" << '\n';
		std::cout << "Time taken: " << (long double)duration_sec.count() << " seconds" << '\n';
		std::cout << "-------------------------------------------------------------------------------------------------\n";
	}
	void Q34() {
		int base;
		uint64_t sum = 0;
		cout << "enter the base of the numbers for factorial: ";
		cin >> base;
		std::vector<uint64_t> digits_factrial(base, 0);
		std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
		for (int i = 0; i < base; ++i) {
			digits_factrial[i] = helpers::factorial(i);
		}

		uint64_t max_num_of_digits = helpers::factorial_max_digits(base);
		sum = helpers::dfs_digit_factorials(max_num_of_digits, digits_factrial);

		std::chrono::steady_clock::time_point stop = std::chrono::steady_clock::now();

		cout << "the sum of all digit factorials in base " << base << " is: " << sum << '\n';
		helpers::print_time(start, stop);
	}
	void Q35() {
		uint64_t max_num;
		std::unordered_set<uint64_t> cprimes;
		cout << "enter the max numeber that you want all the cicular primes until: ";
		cin >> max_num;
		std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
		cprimes.insert(2);
		cprimes.insert(3);
		cprimes.insert(5);
		cprimes.insert(7);
		helpers::dfs_circular_primes(0, max_num, cprimes);
		std::chrono::steady_clock::time_point stop = std::chrono::steady_clock::now();
		cout << "The amount of cicular primes until " << max_num << " is: " << cprimes.size() << '\n';
		for (auto it : cprimes) {
			cout << it << " ";
		}
		cout << '\n';
		helpers::print_time(start, stop);

	}
}

namespace answers_for_testing {

	long long int Q31() {
		int x = 2, num_of_combos = 0;
		const int coins[8] = { 1, 2, 5, 10, 20, 50, 100, 200 };
		x = x * 100; // Switch x to pence.
		long long int ans = helpers::count_combos(x, coins, 8);
		return ans;
	}
	long long int Q32() {
		int n = 9;
		uint64_t sum_of_pandigital_products = 0;
		std::unordered_set<uint64_t> unique_products; // hash maps with all the unique products, we use it to avoid counting multiple times.
		int ciel = (n + 1) / 2;
		int floor = n / 2;
		uint64_t max_product = helpers::my_power(10, floor) - 1; // the max product is the max number with floor digits.
		for (int d1 = 1; d1 <= ciel / 2; ++d1) {
			int d2 = ciel - d1;

			// we calculate the min and max multiplicand and multiplier based on the number of digits. We do it once to save time.
			uint64_t max_multiplicand = helpers::my_power(10, d1) - 1; // the max multiplicand is the max number with d1 digits.
			uint64_t min_multiplicand = helpers::my_power(10, d1 - 1); // the min multiplicand is the min number with d1 digits.
			uint64_t max_multiplier = helpers::my_power(10, d2) - 1; // the max multiplier is the max number with d2 digits.
			uint64_t min_multiplier = helpers::my_power(10, d2 - 1); // the min multiplier is the min number with d2 digits.

			for (int i = min_multiplicand; i <= max_multiplicand; ++i) {
				for (int j = min_multiplier; j <= max_multiplier; ++j) {
					uint64_t product = i * j;
					if (product > max_product) {
						break; // if the product is bigger than the max product we break because all the other products will be bigger.
					}
					if (helpers::is_pandigital(i, j, product, n)) {
						unique_products.insert(product);// add it if it is a pandigital product.
					}
				}
			}
		}
		for (const auto& product : unique_products) {
			sum_of_pandigital_products += product;
		}
		return sum_of_pandigital_products;
	}
	long long int Q33() {
		int num_of_digs = 2;
		uint64_t full_denom = 1, full_numi = 1;
		std::set<std::pair<uint64_t, uint64_t>> unique_canceles;
		uint64_t max_num = helpers::my_power(10, num_of_digs);
		for (int numerator = 10; numerator < max_num; ++numerator) {
			for (int denominator = numerator + 1; denominator < max_num; ++denominator) {
				std::pair<uint64_t, uint64_t> canceled_num = helpers::is_cancelable(numerator, denominator);
				if (canceled_num.first != 0) {
					unique_canceles.insert({ numerator, denominator });
				}
			}
		}
		for (const auto& fraction : unique_canceles) {
			full_numi *= fraction.first;
			full_denom *= fraction.second;
			uint64_t gcd = helpers::GCD(full_denom, full_numi);
			full_numi /= gcd;
			full_denom /= gcd;
		}
		return full_denom;
	}
	long long int Q34() {
		int base = 10;
		uint64_t sum = 0;
		std::vector<uint64_t> digits_factrial(base, 0);
		std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
		for (int i = 0; i < base; ++i) {
			digits_factrial[i] = helpers::factorial(i);
		}

		uint64_t max_num_of_digits = helpers::factorial_max_digits(base);
		sum = helpers::dfs_digit_factorials(max_num_of_digits, digits_factrial);
		return sum;
	}
	long long int Q35() {
		uint64_t max_num = 1000000;
		std::unordered_set<uint64_t> cprimes;
		cprimes.insert(2);
		cprimes.insert(3);
		cprimes.insert(5);
		cprimes.insert(7);
		helpers::dfs_circular_primes(0, max_num, cprimes);
		return cprimes.size();
	}
}
