#include "test.h"
#include "answers_test.h"

namespace {
	// Times a single run of func. The result is written to a volatile so the call can't be optimized away.
	template <typename Func>
	std::chrono::nanoseconds time_one_run(Func func) {
		auto start = std::chrono::steady_clock::now();
		auto result = func();
		auto end = std::chrono::steady_clock::now();
		volatile const char* sink = reinterpret_cast<volatile const char*>(&result);
		(void)*sink;
		return std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);
	}

	// timers[i] times question i+1.
	const std::array timers = {
		+[] { return time_one_run(answers_for_testing::Q1); },
		+[] { return time_one_run(answers_for_testing::Q2); },
		+[] { return time_one_run(answers_for_testing::Q3); },
		+[] { return time_one_run(answers_for_testing::Q4); },
		+[] { return time_one_run(answers_for_testing::Q5); },
		+[] { return time_one_run(answers_for_testing::Q6); },
		+[] { return time_one_run(answers_for_testing::Q7); },
		+[] { return time_one_run(answers_for_testing::Q8); },
		+[] { return time_one_run(answers_for_testing::Q9); },
		+[] { return time_one_run(answers_for_testing::Q10); },
		+[] { return time_one_run(answers_for_testing::Q11); },
		+[] { return time_one_run(answers_for_testing::Q12); },
		+[] { return time_one_run(answers_for_testing::Q13); },
		+[] { return time_one_run(answers_for_testing::Q14); },
		+[] { return time_one_run(answers_for_testing::Q15); },
		+[] { return time_one_run(answers_for_testing::Q16); },
		+[] { return time_one_run(answers_for_testing::Q17); },
		+[] { return time_one_run(answers_for_testing::Q18); },
		+[] { return time_one_run(answers_for_testing::Q19); },
		+[] { return time_one_run(answers_for_testing::Q20); },
		+[] { return time_one_run(answers_for_testing::Q21); },
		+[] { return time_one_run(answers_for_testing::Q22); },
		+[] { return time_one_run(answers_for_testing::Q23); },
		+[] { return time_one_run(answers_for_testing::Q24); },
		+[] { return time_one_run(answers_for_testing::Q25); },
		+[] { return time_one_run(answers_for_testing::Q26); },
		+[] { return time_one_run(answers_for_testing::Q27); },
		+[] { return time_one_run(answers_for_testing::Q28); },
		+[] { return time_one_run(answers_for_testing::Q29); },
		+[] { return time_one_run(answers_for_testing::Q30); },
		+[] { return time_one_run(answers_for_testing::Q31); },
		+[] { return time_one_run(answers_for_testing::Q32); },
		+[] { return time_one_run(answers_for_testing::Q33); }
	};
}

namespace {
	int64_t now_in_seconds() {
		return std::chrono::duration_cast<std::chrono::seconds>(std::chrono::system_clock::now().time_since_epoch()).count();
	}
}

uint64_t file_of_times::num_of_test_for_question(std::chrono::nanoseconds time_for_one_run) {
	constexpr uint64_t max_runs = 1'000'000; // very fast questions time as 0ns for one run, so we cap instead of dividing by it.
	std::chrono::nanoseconds sec_in_nano = std::chrono::seconds(1);
	if (time_for_one_run > sec_in_nano) {
		return 1;
	}
	if (time_for_one_run.count() <= 0) {
		return max_runs;
	}
	return std::min<uint64_t>(sec_in_nano / time_for_one_run, max_runs);
}

uint64_t file_of_times::runs_for_question(int question) const {
	if (question < 1 || question > static_cast<int>(amount_of_runs.size())) {
		return 0;
	}
	return amount_of_runs[question - 1];
}

// Returns true only if the file exists, is younger than reset_expected_run_times and holds a count for every question.
bool file_of_times::load_file() {
	std::ifstream in(run_times_file);
	if (!in.is_open()) {
		return false;
	}
	int64_t last_update;
	if (!(in >> last_update)) {
		return false;
	}
	if (now_in_seconds() - last_update >= std::chrono::duration_cast<std::chrono::seconds>(reset_expected_run_times).count()) {
		return false;
	}
	std::vector<uint64_t> loaded;
	uint64_t runs;
	while (in >> runs) {
		loaded.push_back(runs);
	}
	if (!in.eof() || loaded.size() != std::min(static_cast<size_t>(num_of_questions), timers.size())) {
		return false; // malformed or the question count changed
	}
	amount_of_runs = std::move(loaded);
	return true;
}

void file_of_times::measure_runs() {
	amount_of_runs.clear();
	amount_of_runs.reserve(num_of_questions);
	for (int i = 1; i <= num_of_questions; ++i) {
		if (i > static_cast<int>(timers.size())) {
			std::cout << "Q" << i << " has no benchmark, skipping\n";
			break;
		}
		amount_of_runs.push_back(num_of_test_for_question(timers[i - 1]()));
	}
}

void file_of_times::write_file() const {
	std::ofstream out(run_times_file, std::ios::trunc);
	if (!out.is_open()) {
		std::cout << "could not write " << run_times_file << ", run counts will be re-measured next time\n";
		return;
	}
	out << now_in_seconds() << '\n';
	for (uint64_t runs : amount_of_runs) {
		out << runs << '\n';
	}
}

void file_of_times::update_file() {
	measure_runs();
	if (use_files) {
		write_file();
	}
}

file_of_times::file_of_times(int num_of_questions, bool use_files, std::chrono::days reset_expected_run_times) {
	this->num_of_questions = num_of_questions;
	this->use_files = use_files;
	this->reset_expected_run_times = reset_expected_run_times;
	if (use_files && load_file()) {
		return;
	}
	update_file();
}
