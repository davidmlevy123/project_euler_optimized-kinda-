#include "answers.h"
#include "Benchmark.h"
#include "answers_test.h"
#include "test.h"

using std::cout; using std::cin; using std::endl;

// runs == 0 means ask the user how many runs to do.
template <typename Func>
void bench_mark_function(const char* name, Func func, uint64_t runs = 0);

const std::array tests = {
			+[](uint64_t runs) { bench_mark_function("Q1", answers_for_testing::Q1, runs); },
			+[](uint64_t runs) { bench_mark_function("Q1", answers_for_testing::Q1, runs); },
			+[](uint64_t runs) { bench_mark_function("Q2", answers_for_testing::Q2, runs); },
			+[](uint64_t runs) { bench_mark_function("Q3", answers_for_testing::Q3, runs); },
			+[](uint64_t runs) { bench_mark_function("Q4", answers_for_testing::Q4, runs); },
			+[](uint64_t runs) { bench_mark_function("Q5", answers_for_testing::Q5, runs); },
			+[](uint64_t runs) { bench_mark_function("Q6", answers_for_testing::Q6, runs); },
			+[](uint64_t runs) { bench_mark_function("Q7", answers_for_testing::Q7, runs); },
			+[](uint64_t runs) { bench_mark_function("Q8", answers_for_testing::Q8, runs); },
			+[](uint64_t runs) { bench_mark_function("Q9", answers_for_testing::Q9, runs); },
			+[](uint64_t runs) { bench_mark_function("Q10", answers_for_testing::Q10, runs); },
			+[](uint64_t runs) { bench_mark_function("Q11", answers_for_testing::Q11, runs); },
			+[](uint64_t runs) { bench_mark_function("Q12", answers_for_testing::Q12, runs); },
			+[](uint64_t runs) { bench_mark_function("Q13", answers_for_testing::Q13, runs); },
			+[](uint64_t runs) { bench_mark_function("Q14", answers_for_testing::Q14, runs); },
			+[](uint64_t runs) { bench_mark_function("Q15", answers_for_testing::Q15, runs); },
			+[](uint64_t runs) { bench_mark_function("Q16", answers_for_testing::Q16, runs); },
			+[](uint64_t runs) { bench_mark_function("Q17", answers_for_testing::Q17, runs); },
			+[](uint64_t runs) { bench_mark_function("Q18", answers_for_testing::Q18, runs); },
			+[](uint64_t runs) { bench_mark_function("Q19", answers_for_testing::Q19, runs); },
			+[](uint64_t runs) { bench_mark_function("Q20", answers_for_testing::Q20, runs); },
			+[](uint64_t runs) { bench_mark_function("Q21", answers_for_testing::Q21, runs); },
			+[](uint64_t runs) { bench_mark_function("Q22", answers_for_testing::Q22, runs); },
			+[](uint64_t runs) { bench_mark_function("Q23", answers_for_testing::Q23, runs); },
			+[](uint64_t runs) { bench_mark_function("Q24", answers_for_testing::Q24, runs); },
			+[](uint64_t runs) { bench_mark_function("Q25", answers_for_testing::Q25, runs); },
			+[](uint64_t runs) { bench_mark_function("Q26", answers_for_testing::Q26, runs); },
			+[](uint64_t runs) { bench_mark_function("Q27", answers_for_testing::Q27, runs); },
			+[](uint64_t runs) { bench_mark_function("Q28", answers_for_testing::Q28, runs); },
			+[](uint64_t runs) { bench_mark_function("Q29", answers_for_testing::Q29, runs); },
			+[](uint64_t runs) { bench_mark_function("Q30", answers_for_testing::Q30, runs); },
			+[](uint64_t runs) { bench_mark_function("Q31", answers_for_testing::Q31, runs); },
			+[](uint64_t runs) { bench_mark_function("Q32", answers_for_testing::Q32, runs); },
			+[](uint64_t runs) { bench_mark_function("Q33", answers_for_testing::Q33, runs); }
};
const std::array questions = {
answers::Q1,
answers::Q1,
answers::Q2,
answers::Q3,
answers::Q4,
answers::Q5,
answers::Q6,
answers::Q7,
answers::Q8,
answers::Q9,
answers::Q10,
answers::Q11,
answers::Q12,
answers::Q13,
answers::Q14,
answers::Q15,
answers::Q16,
answers::Q17,
answers::Q18,
answers::Q19,
answers::Q20,
answers::Q21,
answers::Q22,
answers::Q23,
answers::Q24,
answers::Q25,
answers::Q26,
answers::Q27,
answers::Q28,
answers::Q29,
answers::Q30,
answers::Q31,
answers::Q32,
answers::Q33
};

void full_bench_mark();
void run_tests();
bool read_int(int& value);

int main() {
	int question;
	while (true) {
		cout << "------------------------- enter question number(0 to end,-1 for tests) --------------------------\n\t\t\t\t\t      ";
		if (!read_int(question)) {
			if (cin.eof()) return 0;
			cout << "not a number\n";
			continue;
		}
		cout << "-------------------------------------------------------------------------------------------------\n";
		if (question == 0) {
			return 0;
		}
		if (question == -1) {
			run_tests();
		}
		else if (question > 0 && question < static_cast<int>(questions.size())) {
			questions[question]();
		}
		else {
			cout << "not an answered question\n";
		}
	}
}

// Reads an int. On bad input clears cin, drops the rest of the line and returns false.
bool read_int(int& value) {
	if (cin >> value) {
		return true;
	}
	if (!cin.eof()) {
		cin.clear();
		cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	}
	return false;
}

template <typename Func>
void bench_mark_function(const char* name, Func func, uint64_t runs) {
	int n = static_cast<int>(std::min<uint64_t>(runs, std::numeric_limits<int>::max()));
	if (runs == 0) {
		cout << "enter amount of tests: ";
		if (!read_int(n) || n < 1) {
			cout << "not a valid number\n";
			return;
		}
	}
	Utils::Benchmarker::MeasureAndPrint(name, func, n);
}

// Benchmarks every question, each for the amount of runs stored in the times file.
// The file is loaded (or re-measured if older than 30 days) on the first full benchmark only.
void full_bench_mark() {
	static file_of_times file_for_times(static_cast<int>(tests.size()) - 1); // tests[0] is a placeholder so tests[i] is question i
	for (int i = 1; i < static_cast<int>(tests.size()); ++i) {
		tests[i](file_for_times.runs_for_question(i));
	}
}

// Test mode: stays here until 0. -1 runs the full benchmark.
void run_tests() {
	int test_num;
	while (true) {
		cout << "------------------------- enter question to test(0 to return,-1 for full benchmark) -------------\n\t\t\t\t\t      ";
		if (!read_int(test_num)) {
			if (cin.eof()) return;
			cout << "not a number\n";
			continue;
		}
		if (test_num == 0) {
			return;
		}
		if (test_num == -1) {
			full_bench_mark();
		}
		else if (test_num > 0 && test_num < static_cast<int>(tests.size())) {
			tests[test_num](0);
		}
		else {
			cout << "not a tested question\n";
		}
	}
}
