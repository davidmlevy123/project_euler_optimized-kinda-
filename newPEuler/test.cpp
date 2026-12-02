#include "test.h"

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
	if (!in.eof() || loaded.size() != static_cast<size_t>(num_of_questions)) {
		return false; // malformed or the question count changed
	}
	amount_of_runs = std::move(loaded);
	return true;
}

void file_of_times::measure_runs() {
	amount_of_runs.clear();
	amount_of_runs.reserve(num_of_questions);
	for (int i = 1; i <= num_of_questions; ++i) {
		amount_of_runs.push_back(num_of_test_for_question(time_question(i)));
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

file_of_times::file_of_times(int num_of_questions, std::chrono::nanoseconds (*time_question)(int question), bool use_files, std::chrono::days reset_expected_run_times) {
	this->num_of_questions = num_of_questions;
	this->time_question = time_question;
	this->use_files = use_files;
	this->reset_expected_run_times = reset_expected_run_times;
	if (use_files && load_file()) {
		return;
	}
	update_file();
}
