#pragma once

namespace helpers {
	void print_time(std::chrono::steady_clock::time_point start , std::chrono::steady_clock::time_point stop);
	uint64_t GCD(uint64_t num1, uint64_t num2);
	bool is_even(int num);
	bool is_prime(const unsigned long long int num);
	std::vector<bool> sieveB(const unsigned long long int max);
	std::vector<unsigned long long int> sieve_P(const unsigned long long int max);
	bool pali_num(const int num);
	bool pali_str(const std::string& str);
	long long int Nth_prime(const unsigned long long int n);
	std::string sufix(const long long int n);
	void fix_string(std::string& str, const int extra);
	long long int ncr(int top, int bottom);
	long long int count_three_digits(long long int n);
	int month_to_int(const std::string month);
	bool is_leap_year(const int year);
	void vec_times(std::vector<int>& num, const int num_to_times);
	long long int sum_of_proper_divisors(const unsigned long long int num);
	std::vector<unsigned long long int> sieve_divisors(const unsigned long long int n);
	long long int factorial(const int n);
	long long int triangle_maximum_sum(int* triangle, int n, int h);
	long long int sum_n(const int& n);//sum of all the numbers until n(including)
	unsigned long long int num_of_digs(long long int num);
	unsigned long long int round_down(int num, int round_to);
	unsigned long long int recurring_cycle_length(int num);
	long long int quadratic_formula(const int a, const int b, const int c, const int n);
	int my_log(int num, int base);
	uint64_t my_power(int base, int power);
	long long int count_combos(int x, const int* coins, int num_of_coins);
	long long int number_of_ways_to_oder_alphabet(const std::vector<int>& digits, const int num_of_digs);
	long long int  number_of_ways_to_oder_alphabet_not_all_used(const std::vector<int>& digits, const int num_of_digs);
	bool has_digit(uint64_t num, const int digit);
	bool has_all_digits(const int num1, const int num2, const uint64_t ans, const int n);
	bool is_pandigital(const int num1, const int num2, const uint64_t ans, const int n);
	uint64_t remove_digit(const uint64_t num, const int digit);
	std::pair<uint64_t, uint64_t> is_cancelable(const uint64_t num1, const uint64_t num2);
	uint64_t factorial_max_digits(const int base);
	bool is_digit_combo(uint64_t cur_sum, const int base, const std::vector<int>& combo, const int cur_len);
	uint64_t dfs_digit_factorials_recursive(const int max_len, const int cur_len, const int min_digit, const uint64_t cur_sum, const std::vector<uint64_t>& fact, std::vector<int>& combo);
	uint64_t dfs_digit_factorials(const int max_len, std::vector<uint64_t>& digits_factrial);
	void all_rotations(std::string& s_num, std::vector<uint64_t>& rotations);
	bool all_rotations_prime(const uint64_t num);
	void dfs_circular_primes(uint64_t cur_num, uint64_t max_num, std::unordered_set<uint64_t>& cprimes);
}