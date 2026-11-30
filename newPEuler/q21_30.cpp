#include "answers.h"
#include <iostream>
#include <chrono>
#include <fstream>
#include <algorithm>

using std::cout; using std::cin; using std::endl;

namespace answers {

	void Q21() {
		long long int max_num, sum_of_pairs = 0;
		cout << "enter a number to find the sum of all amicable pairs up to that number: ";
		cin >> max_num;
		auto start = std::chrono::steady_clock::now();
		for (int i = 1; i < max_num; ++i) {
			long long int sum1 = helpers::sum_of_proper_divisors(i);
			if (sum1 > i && sum1 < max_num) {//we have sum1>i so we only count the pair once and smaller then max_num so we dont waste time on pairs that are too big
				long long int sum2 = helpers::sum_of_proper_divisors(sum1);
				if (sum2 == i) {
					sum_of_pairs = sum_of_pairs + sum1 + sum2;
				}//if its a pair
			}//if its a possible pair
		}//for i
		auto stop = std::chrono::steady_clock::now();
		cout << "the sum of all the amicable pairs up to " << max_num << " is: " << sum_of_pairs << endl;
		cout << "-------------------------------------------------------------------------------------------------\n";
		auto duration_micro = std::chrono::duration_cast<std::chrono::microseconds>(stop - start);
		auto duration_mil = std::chrono::duration_cast<std::chrono::milliseconds>(stop - start);
		auto duration_sec = std::chrono::duration_cast<std::chrono::seconds>(stop - start);
		cout << "Time taken: " << (long double)duration_micro.count() << " microseconds" << std::endl;
		cout << "Time taken: " << (long double)duration_mil.count() << " milliseconds" << std::endl;
		cout << "Time taken: " << (long double)duration_sec.count() << " seconds" << std::endl;
		cout << "-------------------------------------------------------------------------------------------------\n";
	}
	void Q22() {
		std::vector<std::string> names;
		std::string file_name, cur_name;
		long long int sum_of_scores = 0;
		cout << "enter the file name: ";
		cin >> file_name;
		auto start = std::chrono::steady_clock::now();
		std::ifstream file_of_names(file_name);
		if (!file_of_names.is_open()) {
			cout << "that is not a known file.\n";
			return;
		}
		while (std::getline(file_of_names, cur_name, ',')) {
			if (!cur_name.empty() && cur_name.front() == '"') {
				cur_name.erase(0, 1);//gets rid of the " before the name
			}
			if (!cur_name.empty() && cur_name.back() == '"') {
				cur_name.pop_back();//gets rid of the " after the name
			}
			names.push_back(cur_name);
		}
		std::sort(names.begin(), names.end());
		for (int i = 0; i < names.size(); ++i) {
			cur_name = names[i];
			int cur_name_ASCII = 0;
			for (int j = 0; j < cur_name.size(); ++j) {
				cur_name_ASCII = cur_name_ASCII + cur_name[j] - 'A' + 1;
			}
			sum_of_scores = sum_of_scores + cur_name_ASCII * (i + 1);
		}
		auto stop = std::chrono::steady_clock::now();
		file_of_names.close();
		cout << "the sum of the scores is: " << sum_of_scores << endl;
		cout << "-------------------------------------------------------------------------------------------------\n";
		auto duration_micro = std::chrono::duration_cast<std::chrono::microseconds>(stop - start);
		auto duration_mil = std::chrono::duration_cast<std::chrono::milliseconds>(stop - start);
		auto duration_sec = std::chrono::duration_cast<std::chrono::seconds>(stop - start);
		cout << "Time taken: " << (long double)duration_micro.count() << " microseconds" << std::endl;
		cout << "Time taken: " << (long double)duration_mil.count() << " milliseconds" << std::endl;
		cout << "Time taken: " << (long double)duration_sec.count() << " seconds" << std::endl;
		cout << "-------------------------------------------------------------------------------------------------\n";
	}
	void Q23() {
		int n;
		long long int sum_of_abundant_nums = 0;
		std::vector<int> abundant_nums;
		cout << "enter the maximum number to find the sum of all numbers that can't be written as the sum of two abundant numbers: ";
		cin >> n;
		auto start = std::chrono::steady_clock::now();
		if (n > 28123) {//the are no numbers that can't be written as the sum of 2 abundant numbers bigger than 28123.
			n = 28123;
		}
		std::vector<bool> is_abundant_sum(n + 1, false);
		std::vector<unsigned long long int> all_divs = helpers::sieve_divisors(n);
		for (int i = 12; i <= n; ++i) {//12 is the first abundant number.
			if (i < all_divs[i]) {
				abundant_nums.push_back(i);
			}
		}
		for (int i = 0; i < abundant_nums.size(); ++i) {
			for (int j = i; j < abundant_nums.size(); ++j) {//we start at i because we wont want to count a,b and b,a.
				int cur_num = abundant_nums[i] + abundant_nums[j];
				if (cur_num <= n) {
					is_abundant_sum[cur_num] = true;
				}
				else {
					break;
				}
			}
		}
		for (int i = 1; i <= n; ++i) {
			if (is_abundant_sum[i] == false) {
				sum_of_abundant_nums += i;
			}
		}
		auto stop = std::chrono::steady_clock::now();
		cout << "the sum of all the non abundant sums until " << n << " is: " << sum_of_abundant_nums << endl;
		cout << "-------------------------------------------------------------------------------------------------\n";
		auto duration_micro = std::chrono::duration_cast<std::chrono::microseconds>(stop - start);
		auto duration_mil = std::chrono::duration_cast<std::chrono::milliseconds>(stop - start);
		auto duration_sec = std::chrono::duration_cast<std::chrono::seconds>(stop - start);
		cout << "Time taken: " << (long double)duration_micro.count() << " microseconds" << std::endl;
		cout << "Time taken: " << (long double)duration_mil.count() << " milliseconds" << std::endl;
		cout << "Time taken: " << (long double)duration_sec.count() << " seconds" << std::endl;
		cout << "-------------------------------------------------------------------------------------------------\n";
	}
	void Q24() {
		long long int permutation_num, num_of_permutation, save_permutation_num;//permutation=(alphabet size)!
		std::vector<int> alphabet, ans;
		int cur_iteration;
		cout << "enter the alphabet(numbers, -1 to stop): ";
		while (true) {
			int temp;
			cin >> temp;
			if (temp == -1) {
				break;
			}
			alphabet.push_back(temp);
		}
		cout << "enter the permutation number that you want: ";
		cin >> permutation_num;
		save_permutation_num = permutation_num;
		auto start = std::chrono::steady_clock::now();
		permutation_num--;//fixes off by one error
		cur_iteration = alphabet.size();
		num_of_permutation = helpers::factorial(cur_iteration);
		if (num_of_permutation == -1) {
			return;
		}
		if (num_of_permutation < permutation_num) {
			cout << "the current alphabet doesn't have " << permutation_num + 1 << " permutations.\n";//brings back the number after we made it smaller to fix the off by ome error
			return;
		}
		while (true) {
			int amount_of_cases = num_of_permutation / cur_iteration;
			int cur_letter = permutation_num / amount_of_cases;
			ans.push_back(alphabet[cur_letter]);
			alphabet.erase(alphabet.begin() + cur_letter);
			permutation_num = permutation_num % amount_of_cases;
			num_of_permutation = amount_of_cases;
			cur_iteration--;
			if (cur_iteration == 0) {
				break;
			}
		}
		auto stop = std::chrono::steady_clock::now();
		std::string suffix = helpers::sufix(save_permutation_num);
		cout << "the " << save_permutation_num << "'" << suffix << " is: ";
		for (int i = 0; i < ans.size(); ++i) {
			cout << ans[i];
		}
		cout << endl << "-------------------------------------------------------------------------------------------------\n";
		auto duration_micro = std::chrono::duration_cast<std::chrono::microseconds>(stop - start);
		auto duration_mil = std::chrono::duration_cast<std::chrono::milliseconds>(stop - start);
		auto duration_sec = std::chrono::duration_cast<std::chrono::seconds>(stop - start);
		cout << "Time taken: " << (long double)duration_micro.count() << " microseconds" << std::endl;
		cout << "Time taken: " << (long double)duration_mil.count() << " milliseconds" << std::endl;
		cout << "Time taken: " << (long double)duration_sec.count() << " seconds" << std::endl;
		cout << "-------------------------------------------------------------------------------------------------\n";
	}
	void Q25() {
		int num_of_digs, place = 2;
		std::string save_num = "1", cur_num = "1";
		cout << "enter the number of digits to find: ";
		cin >> num_of_digs;
		auto start = std::chrono::steady_clock::now();
		while (cur_num.size() < num_of_digs) {
			std::string next_num = "0" + cur_num;
			int save_num_index = save_num.size() - 1;
			int next_num_index = next_num.size() - 1;
			while (save_num_index >= 0) {
				int add = save_num[save_num_index] - '0';
				next_num[next_num_index] += add;
				helpers::fix_string(next_num, next_num_index);
				next_num_index--;
				save_num_index--;
			}
			if (next_num[0] == '0') {
				next_num.erase(0, 1);
			}
			save_num = cur_num;
			cur_num = next_num;
			place++;
		}
		auto stop = std::chrono::steady_clock::now();
		cout << "the first fib number with " << num_of_digs << " digits is the " << place << " fib number\n";
		cout << endl << "-------------------------------------------------------------------------------------------------\n";
		auto duration_micro = std::chrono::duration_cast<std::chrono::microseconds>(stop - start);
		auto duration_mil = std::chrono::duration_cast<std::chrono::milliseconds>(stop - start);
		auto duration_sec = std::chrono::duration_cast<std::chrono::seconds>(stop - start);
		cout << "Time taken: " << (long double)duration_micro.count() << " microseconds" << std::endl;
		cout << "Time taken: " << (long double)duration_mil.count() << " milliseconds" << std::endl;
		cout << "Time taken: " << (long double)duration_sec.count() << " seconds" << std::endl;
		cout << "-------------------------------------------------------------------------------------------------\n";
	}
	void Q26() {
		int d, max_length = 0, max_num;
		cout << "enter the max d to find the longest recurring cycle: ";
		cin >> d;
		auto start = std::chrono::steady_clock::now();
		std::vector<unsigned long long int> primes = helpers::sieve_P(d);
		for (int i = 0; i < primes.size(); ++i) {
			int cur_num = primes[i];
			int length = helpers::recurring_cycle_length(cur_num);
			if (length > max_length) {
				max_length = length;
				max_num = cur_num;
			}
		}
		auto stop = std::chrono::steady_clock::now();
		cout << "the number with the longest recurring cycle is: " << max_num << " with a cycle length of: " << max_length << endl;
		cout << endl << "-------------------------------------------------------------------------------------------------\n";
		auto duration_micro = std::chrono::duration_cast<std::chrono::microseconds>(stop - start);
		auto duration_mil = std::chrono::duration_cast<std::chrono::milliseconds>(stop - start);
		auto duration_sec = std::chrono::duration_cast<std::chrono::seconds>(stop - start);
		cout << "Time taken: " << (long double)duration_micro.count() << " microseconds" << std::endl;
		cout << "Time taken: " << (long double)duration_mil.count() << " milliseconds" << std::endl;
		cout << "Time taken: " << (long double)duration_sec.count() << " seconds" << std::endl;
		cout << "-------------------------------------------------------------------------------------------------\n";
	}
	void Q27() {
		int a, b, max_num_of_primes = 0, a_times_b_for_max = 0, best_a = 0, best_b = 0;
		cout << "enter the range of a and b to find the quadratic formula that produces the most primes: ";
		cin >> a >> b;
		auto start = std::chrono::steady_clock::now();
		if (helpers::is_even(a)) {//if a is even we only want the odds so we remove 1 from it becasue a is max.
			a--;
		}
		int min = -a;
		std::vector<bool> primes = helpers::sieveB(b);// We only need to go up to be because we want all possible values of b to be prime(b has to be prime for it to work for 0 which is the start), and the maximum value of b is b.
		for (std::vector<bool>::iterator cur_prime = primes.begin(); cur_prime != primes.end(); ++cur_prime) {
			if (*cur_prime == true)
			{
				for (int j = min; j <= a; j += 2) {// the a has to be odd for the formula to work for 0, and the maximum value of a is a.
					int i = 1;// b is prime so when n=0 we for sure have a prime.
					int cur_index = cur_prime - primes.begin();
					while (true) {
						long long int cur_num = helpers::quadratic_formula(1, j, cur_index, i);// Can be made more efficent by using the last number and adding the difference between the last number and the current number to get the next number instead of calculating it from scratch every time.
						bool is_prime = false;
						if (cur_num < 2) {// If the number is 0,1(not prime) or negative(not prime) we break the loop
							is_prime = false;
						}
						else if (cur_num < primes.size()) {//if the number is smaller than the size of the sieve we can check if its prime by checking the sieve
							is_prime = primes[cur_num];
						}
						else {//if the number is bigger than the size of the sieve we check if its prime by checking if it has any divisors
							is_prime = helpers::is_prime(cur_num);
						}
						if (is_prime) {
							++i;
						}
						else {
							if (i > max_num_of_primes) {
								max_num_of_primes = i;
								best_a = j;
								best_b = cur_index;
								a_times_b_for_max = best_a * best_b;
							}
							break;
						}
					}

				}
			}
		}
		auto stop = std::chrono::steady_clock::now();
		cout << "The maximum number of primes produced is: " << max_num_of_primes << " with a:" << best_a << " and b:" << best_b << " that have a product of: " << a_times_b_for_max << endl;
		cout << endl << "-------------------------------------------------------------------------------------------------\n";
		auto duration_micro = std::chrono::duration_cast<std::chrono::microseconds>(stop - start);
		auto duration_mil = std::chrono::duration_cast<std::chrono::milliseconds>(stop - start);
		auto duration_sec = std::chrono::duration_cast<std::chrono::seconds>(stop - start);
		cout << "Time taken: " << (long double)duration_micro.count() << " microseconds" << std::endl;
		cout << "Time taken: " << (long double)duration_mil.count() << " milliseconds" << std::endl;
		cout << "Time taken: " << (long double)duration_sec.count() << " seconds" << std::endl;
		cout << "-------------------------------------------------------------------------------------------------\n";
	}
	void Q28() {
		int n;
		cout << "What is the diagonal size? (has to be odd): ";
		cin >> n;
		auto start = std::chrono::steady_clock::now();
		n = (n - 1) / 2;// the amount of rings is (n-1)/2 because each ring goes around twice so we divide by 2 we removed 1 becasue we ignore the middle which only goes once(one number).
		long long int sum = (16 * n * n * n + 30 * n * n + 26 * n) / 3 + 1;// furmula found using finite seires 
		auto stop = std::chrono::steady_clock::now();
		cout << "the sum of the diagonals is: " << sum << endl;
		cout << endl << "-------------------------------------------------------------------------------------------------\n";
		auto duration_micro = std::chrono::duration_cast<std::chrono::microseconds>(stop - start);
		auto duration_mil = std::chrono::duration_cast<std::chrono::milliseconds>(stop - start);
		auto duration_sec = std::chrono::duration_cast<std::chrono::seconds>(stop - start);
		cout << "Time taken: " << (long double)duration_micro.count() << " microseconds" << std::endl;
		cout << "Time taken: " << (long double)duration_mil.count() << " milliseconds" << std::endl;
		cout << "Time taken: " << (long double)duration_sec.count() << " seconds" << std::endl;
		cout << "-------------------------------------------------------------------------------------------------\n";
	}
	void Q29() {
		int min, max;
		cout << "enter range for a and b: ";
		cin >> min >> max;
		auto start = std::chrono::steady_clock::now();
		int max_b = helpers::logn(max, 2);
		std::vector<int> family_count(max_b + 1, 0);
		for (int b = 1; b < max_b + 1; ++b) {
			std::vector<char> found(b * max + 1, 0);
			int unique_exponents = 0;
			for (int i = 1; i < b + 1; ++i) {
				for (int j = min; j < max + 1; ++j) {
					int exp = i * j;
					if (!found[exp]) {
						found[exp] = 1;
						unique_exponents++;
					}
				}
			}
			family_count[b] = unique_exponents;// We put in the length of the family.
		}
		std::vector<char> seen(max + 1, false);
		long long int total_unique_pointers = 0;
		for (int i = min; i < max + 1; ++i) {
			if (!seen[i]) {
				int b = 0;
				long long int power_val = i;
				while (power_val <= max) {
					seen[power_val] = true;
					b++;
					power_val *= i;
				}
				total_unique_pointers += family_count[b];
			}
		}
		auto stop = std::chrono::steady_clock::now();
		cout << "the number of unique powers is: " << total_unique_pointers << endl;
		cout << endl << "-------------------------------------------------------------------------------------------------\n";
		auto duration_micro = std::chrono::duration_cast<std::chrono::microseconds>(stop - start);
		auto duration_mil = std::chrono::duration_cast<std::chrono::milliseconds>(stop - start);
		auto duration_sec = std::chrono::duration_cast<std::chrono::seconds>(stop - start);
		cout << "Time taken: " << (long double)duration_micro.count() << " microseconds" << std::endl;
		cout << "Time taken: " << (long double)duration_mil.count() << " milliseconds" << std::endl;
		cout << "Time taken: " << (long double)duration_sec.count() << " seconds" << std::endl;
		cout << "-------------------------------------------------------------------------------------------------\n";
	}
	void Q30() {
		int n;
		int sum_of_nums = 0;
		std::vector<int> powers(10, 0);// precalculate the powers of the digs to save time.
		cout << "enter the nth power: ";
		cin >> n;
		auto start = std::chrono::steady_clock::now();
		for (int i = 0; i < 10; ++i) {
			powers[i] = round(pow(i, n));// we use round because sometimes power return a number that is just under the value (i.e. 6^2=35.9999) which would be 35 i not rounded.
		}
		int max_num = (n + 1) * pow(9, n);// The max num is all 9s.
		int min_num = 2;// we dont include 1.
		for (int i = min_num; i <= max_num; ++i) {
			int cur_num = i;
			int cur_sum_of_digs = 0;
			while (cur_num > 0) {
				int cur_dig = cur_num % 10;
				cur_sum_of_digs += powers[cur_dig];
				if (cur_sum_of_digs > i) {
					break;
				}
				cur_num /= 10;
			}
			if (cur_sum_of_digs == i) {
				sum_of_nums += i;
			}
		}
		auto stop = std::chrono::steady_clock::now();
		cout << "the sum of all the numbers that can be written as a sum of " << n << "th powers is: " << sum_of_nums << endl;
		cout << endl << "-------------------------------------------------------------------------------------------------\n";
		auto duration_micro = std::chrono::duration_cast<std::chrono::microseconds>(stop - start);
		auto duration_mil = std::chrono::duration_cast<std::chrono::milliseconds>(stop - start);
		auto duration_sec = std::chrono::duration_cast<std::chrono::seconds>(stop - start);
		cout << "Time taken: " << (long double)duration_micro.count() << " microseconds" << std::endl;
		cout << "Time taken: " << (long double)duration_mil.count() << " milliseconds" << std::endl;
		cout << "Time taken: " << (long double)duration_sec.count() << " seconds" << std::endl;
		cout << "-------------------------------------------------------------------------------------------------\n";
	}
}

namespace answers_for_testing{
	long long int Q21() {
		long long int max_num = 10000, sum_of_pairs = 0;
		for (int i = 1; i < max_num; ++i) {
			long long int sum1 = helpers::sum_of_proper_divisors(i);
			if (sum1 > i && sum1 < max_num) {
				long long int sum2 = helpers::sum_of_proper_divisors(sum1);
				if (sum2 == i) {
					sum_of_pairs = sum_of_pairs + sum1 + sum2;
				}
			}
		}
		return sum_of_pairs;
	}
	long long int Q22() {
		std::vector<std::string> names;
		std::string file_name = "names.txt", cur_name;
		long long int sum_of_scores = 0;
		std::ifstream file_of_names(file_name);
		if (!file_of_names.is_open()) {
			cout << "ERROR: file can't be opened.\n";
			return -1;
		}
		while (std::getline(file_of_names, cur_name, ',')) {
			if (!cur_name.empty() && cur_name.front() == '"') {
				cur_name.erase(0, 1);
			}
			if (!cur_name.empty() && cur_name.back() == '"') {
				cur_name.pop_back();
			}
			names.push_back(cur_name);
		}
		std::sort(names.begin(), names.end());
		for (int i = 0; i < names.size(); ++i) {
			cur_name = names[i];
			int cur_name_ASCII = 0;
			for (int j = 0; j < cur_name.size(); ++j) {
				cur_name_ASCII = cur_name_ASCII + cur_name[j] - 'A' + 1;
			}
			sum_of_scores = sum_of_scores + cur_name_ASCII * (i + 1);
		}
		file_of_names.close();
		return sum_of_scores;
	}
	long long int Q23() {
		int n = 28123;
		long long int sum_of_abundant_nums = 0;
		std::vector<int> abundant_nums;
		std::vector<bool> is_abundant_sum(n + 1, false);
		std::vector<unsigned long long int> all_divs = helpers::sieve_divisors(n);
		for (int i = 12; i <= n; ++i) {//12 is the first abundant number.
			if (i < all_divs[i]) {
				abundant_nums.push_back(i);
			}
		}
		for (int i = 0; i < abundant_nums.size(); ++i) {
			for (int j = i; j < abundant_nums.size(); ++j) {//we start at i because we wont want to count a,b and b,a.
				int cur_num = abundant_nums[i] + abundant_nums[j];
				if (cur_num <= n) {
					is_abundant_sum[cur_num] = true;
				}
				else {
					break;
				}
			}
		}
		for (int i = 1; i <= n; ++i) {
			if (is_abundant_sum[i] == false) {
				sum_of_abundant_nums += i;
			}
		}
		return sum_of_abundant_nums;
	}
	long long int Q24() {
		long long int permutation_num = 999999, num_of_permutation, ans_int = 0;
		std::vector<int> alphabet = { 0,1,2,3,4,5,6,7,8,9 }, ans;
		int cur_iteration = 10;
		num_of_permutation = helpers::factorial(cur_iteration);
		while (true) {
			int amount_of_cases = num_of_permutation / cur_iteration;
			int cur_letter = permutation_num / amount_of_cases;
			ans.push_back(alphabet[cur_letter]);
			alphabet.erase(alphabet.begin() + cur_letter);
			permutation_num = permutation_num % amount_of_cases;
			num_of_permutation = amount_of_cases;
			cur_iteration--;
			if (cur_iteration == 0) {
				break;
			}
		}
		for (int i = 0; i < ans.size(); ++i) {
			ans_int = ans_int * 10 + ans[i];
		}
		return ans_int;
	}
	long long int Q25() {
		long long int num_of_digs = 1000, place = 2;
		std::string save_num = "1", cur_num = "1";
		while (cur_num.size() < num_of_digs) {
			std::string next_num = "0" + cur_num;
			int save_num_index = save_num.size() - 1;
			int next_num_index = next_num.size() - 1;
			while (save_num_index >= 0) {
				int add = save_num[save_num_index] - '0';
				next_num[next_num_index] += add;
				helpers::fix_string(next_num, next_num_index);
				next_num_index--;
				save_num_index--;
			}
			if (next_num[0] == '0') {
				next_num.erase(0, 1);
			}
			save_num = cur_num;
			cur_num = next_num;
			place++;
		}
		return place;
	}
	long long int Q26() {
		int d = 1000, max_length = 0, max_num;
		std::vector<unsigned long long int> primes = helpers::sieve_P(d);
		for (int i = 0; i < primes.size(); ++i) {
			int cur_num = primes[i];
			int length = helpers::recurring_cycle_length(cur_num);
			if (length > max_length) {
				max_length = length;
				max_num = cur_num;
			}
		}
		return max_num;
	}
	long long int Q27() {
		int a = 999, b = 999, max_num_of_primes = 0, a_times_b_for_max = 0;
		int min = -a;
		std::vector<bool> primes = helpers::sieveB(b);// We only need to go up to be because we want all possible values of b to be prime(b has to be prime for it to work for 0 which is the start), and the maximum value of b is b.
		for (std::vector<bool>::iterator cur_prime = primes.begin(); cur_prime != primes.end(); ++cur_prime) {
			if (*cur_prime == true)
			{
				for (int j = min; j <= a; j += 2) {// the a has to be odd for the formula to work for 0, and the maximum value of a is a.
					int i = 1;// b is prime so when n=0 we for sure have a prime.
					int cur_index = cur_prime - primes.begin();
					while (true) {
						long long int cur_num = helpers::quadratic_formula(1, j, cur_index, i);
						bool is_prime = false;
						if (cur_num < 2) {//if the number is 0,1(not prime) or negative(not prime) we break the loop
							is_prime = false;
						}
						else if (cur_num < primes.size()) {//if the number is smaller than the size of the sieve we can check if its prime by checking the sieve
							is_prime = primes[cur_num];
						}
						else {//if the number is bigger than the size of the sieve we check if its prime by checking if it has any divisors
							is_prime = helpers::is_prime(cur_num);
						}
						if (is_prime) {
							++i;
						}
						else {
							if (i > max_num_of_primes) {
								max_num_of_primes = i;
								a_times_b_for_max = j * cur_index;
							}
							break;
						}
					}

				}
			}
		}
		return a_times_b_for_max;
	}
	long long int Q28() {
		int n = 1001;
		n = (n - 1) / 2;// the amount of rings is (n-1)/2 because each ring goes around twice so we divide by 2 we removed 1 becasue we ignore the middle which only goes once(one number).
		long long int sum = (16 * n * n * n + 30 * n * n + 26 * n) / 3 + 1;// furmula found using finite seires 
		return sum;
	}
	long long int Q29() {
		int min = 2, max = 100;
		int max_b = helpers::logn(max, 2);
		std::vector<int> family_count(max_b + 1, 0);
		for (int b = 1; b < max_b + 1; ++b) {
			std::vector<char> found(b * max + 1, 0);
			int unique_exponents = 0;
			for (int i = 1; i < b + 1; ++i) {
				for (int j = min; j < max + 1; ++j) {
					int exp = i * j;
					if (!found[exp]) {
						found[exp] = 1;
						unique_exponents++;
					}
				}
			}
			family_count[b] = unique_exponents;
		}
		std::vector<char> seen(max + 1, false);
		long long int total_unique_pointers = 0;
		for (int i = min; i < max + 1; ++i) {
			if (!seen[i]) {
				int b = 0;
				long long int power_val = i;
				while (power_val <= max) {
					seen[power_val] = true;
					b++;
					power_val *= i;
				}
				total_unique_pointers += family_count[b];
			}
		}
		return total_unique_pointers;
	}
	long long int Q30() {
		int n = 5, sum_of_nums = 0;
		std::vector<int> powers(10, 0);
		for (int i = 0; i < 10; ++i) {
			powers[i] = round(pow(i, n));// we use round because sometimes power return a number that is just under the value (i.e. 6^2=35.9999) which would be 35 i not rounded.
		}
		int max_num = (n + 1) * pow(9, n);// The max num is all 9s.
		int min_num = 2;// we dont include 1.
		for (int i = min_num; i <= max_num; ++i) {
			int cur_num = i;
			int cur_sum_of_digs = 0;
			while (cur_num > 0) {
				int cur_dig = cur_num % 10;
				cur_sum_of_digs += powers[cur_dig];
				if (cur_sum_of_digs > i) {
					break;
				}
				cur_num /= 10;
			}
			if (cur_sum_of_digs == i) {
				sum_of_nums += i;
			}
		}
		return sum_of_nums;
	}
}
