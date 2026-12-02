#include "helpers.h"

namespace helpers {
	void print_time(std::chrono::steady_clock::time_point start, std::chrono::steady_clock::time_point stop) {
		std::cout << '\n' << "-------------------------------------------------------------------------------------------------\n";
		auto duration_micro = std::chrono::duration_cast<std::chrono::microseconds>(stop - start);
		auto duration_mil = std::chrono::duration_cast<std::chrono::milliseconds>(stop - start);
		auto duration_sec = std::chrono::duration_cast<std::chrono::seconds>(stop - start);
		std::cout << "Time taken: " << (long double)duration_micro.count() << " microseconds" << '\n';
		std::cout << "Time taken: " << (long double)duration_mil.count() << " milliseconds" << '\n';
		std::cout << "Time taken: " << (long double)duration_sec.count() << " seconds" << '\n';
		std::cout << "-------------------------------------------------------------------------------------------------\n";
	}
	uint64_t GCD(uint64_t num1, uint64_t num2) {
		while (num1 != 0) {
			uint64_t temp = num1;
			num1 = num2 % num1;
			num2 = temp;
		}
		return num2;
	}
	bool is_even(int num) {
		return (num & 1) == 0;
	}
	bool is_prime(const unsigned long long int num) {
		if (num == 0) {
			return false;
		}
		if (num == 2 || num == 3) {
			return true;
		}
		else if (num % 2 == 0 || num % 3 == 0 || num <= 1) {
			return false;
		}
		for (int i = 5; i * i <= num; i+=6) {
			if (num % i == 0 || num % (i + 2) == 0) {
				return false;
			}
		}
		return true;
	}
	std::vector<bool> sieveB(const unsigned long long int max_prime) {
		std::vector <bool> primes(max_prime + 1, true);
		primes[0] = primes[1] = false;
		for (unsigned long long int p = 2; p * p <= max_prime; ++p) {
			if (primes[p]) {
				for (unsigned long long int i = p * p; i <= max_prime; i += p) {
					primes[i] = false;
				}
			}
		}
		return primes;
	}
	std::vector<unsigned long long int> sieve_P(const unsigned long long int max) {
		std::vector<bool> is_prime = sieveB(max);
		std::vector<unsigned long long int> primes;
		for (long long int i = 0; i<= max; ++i) {
			if (is_prime[i]) {
				primes.push_back(i);
			}
		}
		return primes;
	}
	bool pali_num(const int num) {
		std::string Snum = std::to_string(num);
		return pali_str(Snum);
	}
	bool pali_str(const std::string& str) {
		for (int i = 0; i < str.size() / 2; ++i) {
			if (str[i] != str[str.size() - i - 1]) {
				return false;
			}
		}
		return true;
	}
	long long int Nth_prime(const unsigned long long int n) {
		std::vector<unsigned long long int> primes = sieve_P(n * log(n) + n * log(log(n)));
		return primes[n - 1];
	}
	std::string sufix(const long long int n) {
		if (n == 1 || n == -1) {
			return "st";
		}
		else if (n == 2 || n == -2) {
			return "nd";
		}
		else if (n == 3 || n == -3) {
			return "rd";
		}
		else
		{
			return "th";
		}
	}
	void fix_string(std::string& str,const int place) {
		if (place < 0) {
			str.insert(str.begin(), '1');
			return;
		}
		else if (str[place] <= '9') {
			return;
		}
		int int_value = str[place] - 48;
		str[place] = int_value % 10 + 48;
		if (place == 0) {
			str.insert(str.begin(), '1');
			return;
		}
		str[place - 1] += 1;
		fix_string(str, place - 1);
	}
	long long int ncr(int top, int bottom) {
		long long int ans = 1;
		if (bottom > top - bottom) {
			bottom = top - bottom;//n(ncr)k=n(ncr)(n-k)
		}
		for (int i = 1; i <= bottom; ++i) {
			ans *= top - i + 1;
			ans /= i;
		}
		return ans;
	}
	long long int count_three_digits(long long int n) {
		int one_dig[] = { 0, 3, 3, 5, 4, 4, 3, 5, 5, 4 };
		int teens[] = { 3, 6, 6, 8, 8, 7, 7, 9, 8, 8 };
		int two_digits[] = {0, 0, 6, 6, 5, 5, 5, 7, 6, 6};
		int num_of_letters = 0;
		if (n >= 100) {
			num_of_letters += one_dig[n / 100] + 7;//7 for one hundred
			if (n % 100 != 0) {
				num_of_letters += 3;//and
			}
		}
		n = n % 100;
		if (n >= 10 && n < 20)
		{
			num_of_letters += teens[n - 10];
		}
		else {
			num_of_letters += two_digits[n / 10];
			num_of_letters += one_dig[n % 10];
		}
		return num_of_letters;
	}
	int month_to_int(const std::string month) {
		if (month == "Jan" || month == "January" || month == "jan" || month == "january") {
			return 1;
		}
		else if (month == "Feb" || month == "February" || month == "feb" || month == "february") {
			return 2;
		}
		else if (month == "Mar" || month == "March" || month == "mar" || month == "march") {
			return 3;
		}
		else if (month == "Apr" || month == "April" || month == "apr" || month == "april") {
			return 4;
		}
		else if (month == "May" || month == "may") {
			return 5;
		}
		else if (month == "Jun" || month == "June" || month == "jun" || month == "june") {
			return 6;
		}
		else if (month == "Jul" || month == "July" || month == "jun" || month == "july") {
			return 7;
		}
		else if (month == "Aug" || month == "August" || month == "aug" || month == "August") {
			return 8;
		}
		else if (month == "Sep" || month == "September" || month == "sep" || month == "september") {
			return 9;
		}
		else if (month == "Oct" || month == "October" || month == "oct" || month == "october") {
			return 10;
		}
		else if (month == "Nov" || month == "November" || month == "nov" || month == "november") {
			return 11;
		}
		else if (month == "Dec" || month == "December" || month == "dec" || month == "december") {
			return 12;
		}
		else {
			return -1;
		}
	}
	bool is_leap_year(const int year) {
		if (year % 4 == 0) {
			if (year % 100 == 0) {
				if (year % 400 == 0) {
					return true;
				}
				return false;
			}		
			return true;
		}
		return false;
	}
	void vec_times(std::vector<int>& num, const int num_to_times) {
		int size_of_vec = num.size();
		int extra = 0;
		for (int i = 0; i < size_of_vec; ++i) {
			int cur_num = num[i] * num_to_times + extra;
			extra = cur_num / 10;
			num[i] = cur_num % 10;
		}
		while (extra > 0) {
			num.push_back(extra % 10);
			extra /= 10;
		}
	}
	long long int sum_of_proper_divisors(const unsigned long long int num) {
		int sum = 1;
		for (int i = 2; i < num; ++i) {
			if (num % i == 0) {
				sum += i;
			}
		}
		return sum;
	}
	std::vector<unsigned long long int> sieve_divisors(const unsigned long long int n) {
		std::vector<unsigned long long int> all_divs(n + 1, 1);//n+1 to fix the off by one error, we have them all at 1 because all nums divide by 1.
		for (int i = 2; i <= n / 2; ++i) {//we start at 2 because we already put 1 in. We only go to n/2 because n's smallest divisor is n.
			for (int j = i * 2; j <= n; j += i) {//puts all the numbers that divide by the current i .
				all_divs[j] += i;
			}
		}
		return all_divs;
	}
	long long int factorial(const int n) {
		if (n > 20) {
			return -1;
		}
		unsigned long long int ans = 1;
		for (int i = 2; i <= n; ++i) {
			ans *= i;
		}
		return ans;
	}
	long long int sum_n(const int& n) {
		long long int sum = (n * (n + 1)) / 2;
		return sum;
	}
	long long int triangle_maximum_sum(int* triangle, int n, int h) {
		if (h == 1) {
			return triangle[0];
		}
		for (int i = 0; i < h - 1; ++i) {
			if (triangle[n - i] > triangle[n - (i + 1)]) {
				triangle[n - i - h] += triangle[n - i];
			}
			else {
				triangle[n - i - h] += triangle[n - (i + 1)];
			}
		}
		return triangle_maximum_sum(triangle, n - h, h - 1);
	}
	unsigned long long int num_of_digs(long long int num) {
		int cur_num_of_digs = 0;
		while (num > 0) {
			cur_num_of_digs++;
			num /= 10;
		}
		return cur_num_of_digs;
	}
	unsigned long long int round_down(int num, int round_to) {
		num /= round_to;
		num *= round_to;
		return num;
	}
	unsigned long long int recurring_cycle_length(int num) {
		int remainder = 1, cur_length = 0;
		std::vector<int> remainder_found(num, 0); // We set the base values to num so whenever we find a remainder with that number(has to be between 0 and num-1 so only num spots) we switch its value marking that it was used.
		while (true) {
			remainder = (remainder * 10) % num;
			cur_length++;
			if (remainder == 0) {
				return 0;
			}
			if (remainder_found[remainder] != 0) { // If this remainder was found before we return the length of the cycle until now minus the extra spots. If the remainder is equal that mean we got to the same spot in the cycle meaning we already did a full cycle.
				return cur_length - remainder_found[remainder];
			}
			remainder_found[remainder] = cur_length;
		}
		return cur_length;
	}
	long long int quadratic_formula(const int a, const int b, const int c, const int n) {
		return ((a * n * n) + (b * n) + c);
	}
	int my_log(int num, int base) {
			int temp = 2, ans = 0;
		while (temp < num) {
			ans++;
			num /= base;
		}
		return ans;
	}
	uint64_t my_power(int base, int power) {
		uint64_t ans = 1;
		for (int i = 0; i < power; ++i) {
			ans *= base;
		}
		return ans;
	}
	long long int count_combos(int x, const int* coins, int num_of_coins) {
		if (x == 0) {
			return 1;
		}
		if (x < 0 || num_of_coins <= 0) {// Bad path.
			return 0;
		}
		return count_combos(x, coins, num_of_coins - 1) + count_combos(x - coins[num_of_coins - 1], coins, num_of_coins);
	}
	long long int number_of_ways_to_oder_alphabet(const std::vector<int>& digits, const int num_of_digs) {
		uint64_t sum = 1;
		for (int i = digits.size() - num_of_digs; i < digits.size(); ++i) {
    		sum *= digits[i]; 
		}
		return sum;
	}
	long long int  number_of_ways_to_oder_alphabet_not_all_used(const std::vector<int>& digits, const int num_of_digs) {
		uint64_t ans = 0;
		for (int i = 1; i < num_of_digs; ++i) {
			ans += number_of_ways_to_oder_alphabet(digits, i);
		}
		return ans;
	}
	bool has_digit(uint64_t num, const int digit) {
		while (num > 0) {
			if (num % 10 == digit) {
				return true;
			}
			num /= 10;
		}
		return false;
	}
	bool has_all_digits(const int num1, const int num2, const uint64_t ans, const int n) {
		for (int i = 0; i < n; ++i) {
			// If we didnt find one of the digits its false.
			if (!has_digit(num1, i + 1) && !has_digit(num2, i + 1) && !has_digit(ans, i + 1)) {
				return false;
			}
		}
	
		return true;
	}
	bool is_pandigital(const int num1, const int num2, const uint64_t ans, const int n) {
		return has_all_digits(num1, num2, ans, n);
	}
	uint64_t remove_digit(const uint64_t num, const int digit) {
		std::string str_num = std::to_string(num);
		int pos = str_num.find(digit + '0');
		// if the digit is not found we return 0 because it is not cancelable.
		if (pos == std::string::npos) {
			return 0;
		}
		// removes only one digit.
		str_num.erase(pos, 1);
		if(str_num.empty()) {
			return 0;
		}
		return std::stoll(str_num);
	}
	std::pair<uint64_t, uint64_t> is_cancelable(const uint64_t num1, const uint64_t num2) {
		for (int d = 1; d <= 9; ++d) {
			uint64_t new_num1 = remove_digit(num1, d);
			uint64_t new_num2 = remove_digit(num2, d);
			if (new_num1 != 0 && new_num2 != 0 && new_num1 * num2 == new_num2 * num1) {
				return { new_num1, new_num2 };
			}
		}
		return { 0,0 };
	}
	uint64_t factorial_max_digits(const int base) {
		uint64_t cur_d = 1;
		uint64_t fac = factorial(base - 1);
		uint64_t cur_pow = 1;
		while (cur_pow <= cur_d * fac) {
			cur_pow *= base;
			++cur_d;
		}
		return cur_d - 1;
	}
	bool is_digit_combo(uint64_t cur_sum, const int base, const std::vector<int>& combo, const int cur_len) {
		uint32_t used = 0;
		int count = 0;
		while (cur_sum > 0) {
			int digit = cur_sum % base;
			cur_sum /= base;
			++count;
			if (count > cur_len) {
				return false;
			}
			bool found = false;
			for (int i = 0; i < cur_len; ++i) {
				if ((used & (1u << i)) == 0 && combo[i] == digit) {
					used |= (1u << i);
					found = true;
					break;
				}
			}
			if (!found) {
				return false;
			}
		}
		return count == cur_len;
	}
	uint64_t dfs_digit_factorials_recursive( const int max_len, const int cur_len, const int min_dig, const uint64_t cur_sum, const std::vector<uint64_t>& digits_factrial, std::vector<int>& combo) {
		uint64_t sum = 0;
		if (cur_len >= 2) {
			if (is_digit_combo(cur_sum, digits_factrial.size(), combo, cur_len)) {
				sum += cur_sum;
			}
		}
		if (cur_len == max_len) {
			return sum;
		}
		for (int d = min_dig; d < digits_factrial.size(); ++d) {
			combo[cur_len] = d;
			sum += dfs_digit_factorials_recursive(max_len, cur_len + 1, d, cur_sum + digits_factrial[d], digits_factrial, combo);
		}
		return sum;
	}
	uint64_t dfs_digit_factorials(const int max_len, std::vector<uint64_t>& digits_factrial) {
		std::vector<int> combo(max_len, 0);
		uint64_t ans = dfs_digit_factorials_recursive(max_len, 0, 0, 0, digits_factrial, combo);
		return ans;
	}
	void all_rotations(std::string& s_num, std::vector<uint64_t>& rotations) {
		for (int i = 0; i < s_num.length() - 1; ++i) {
			// We create the new number that starts at place 1 in the string and add the first dig to the end.
			s_num = s_num.substr(1) + s_num[0];
			rotations[i] = stoull(s_num);
		}
	}
	bool all_rotations_prime(const uint64_t num) {
		if (num < 10) {
			return true;
		}
		std::string s_num = std::to_string(num);
		std::vector<uint64_t> rotations(s_num.size() - 1 , 0);
		all_rotations(s_num, rotations);
		for (size_t i = 0; i < rotations.size(); ++i) {
			// We also stop when we get to a bigger number 
			if (!is_prime(rotations[i])) {
				return false;
			}
			
		}
		return true;

	}
	void dfs_circular_primes(uint64_t cur_num, uint64_t max_num, std::unordered_set<uint64_t>& cprimes) {
		// All circular prime numbers must be made up of prime digits. 
		const int digits[] = { 1,3,7,9 };
		// We go over all the digits and do dfs.
		for (int i = 0; i < 4; ++i) {
			// We do this so the dfs of 1 will have 1 -> 11,13,17,19 -> 111,113,117,119,131... (it actually goes down each route then moves to the next, 1->11->111...)
			uint64_t next = cur_num * 10 + digits[i];
			if (next > max_num) {
				return;
			}
			// We do work on next not cur.
			if (is_prime(next) && all_rotations_prime(next)) {
				cprimes.insert(next);
			}
			dfs_circular_primes(next, max_num, cprimes);
		}
	}
}