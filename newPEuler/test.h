#pragma once
#include "answers.h"

class file_of_times {
	std::chrono::days reset_expected_run_times; // once a month we get the expected run time for each question and by that we know how many times to run in full benchmark.
	const std::string run_times_file = "expected_run_times.txt"; // line 1: unix time (seconds) of last update, then one run count per question.
	bool use_files = true;
	int num_of_questions = 0;
	std::vector<uint64_t> amount_of_runs; // amount_of_runs[i] = how many runs to do for question i+1.

	bool load_file();
	void measure_runs();
	void write_file() const;

public:
	uint64_t num_of_test_for_question(std::chrono::nanoseconds time_for_one_run);
	// runs to do for question (1-based). Returns 0 if the question has no benchmark.
	uint64_t runs_for_question(int question) const;
	// Re-measures every question now and rewrites the file (if files are used), ignoring how old it is.
	void update_file();
	file_of_times(int num_of_questions, bool use_files = true, std::chrono::days reset_expected_run_times = std::chrono::days(30));
};
