#include <iostream>
#include "answers.h"
#include "Benchmark.h"
#include "answers_test.h"
using std::cout; using std::cin; using std::endl;

int main() {
	int Qnum;
	bool stop = false;
	while (!stop) {
		cout << "------------------------- enter question number(0 to end,-1 for tests) --------------------------\n\t\t\t\t\t      ";
		cin >> Qnum;
		cout << "-------------------------------------------------------------------------------------------------\n";
		switch (Qnum) {
		case 0: stop = true; break;
		case 1: answers::Q1(); break;
		case 2: answers::Q2(); break;
		case 3: answers::Q3(); break;
		case 4: answers::Q4(); break;
		case 5: answers::Q5(); break;
		case 6: answers::Q6(); break;
		case 7: answers::Q7(); break;
		case 8: answers::Q8(); break;
		case 9: answers::Q9(); break;
		case 10: answers::Q10(); break;
		case 11: answers::Q11(); break;
		case 12: answers::Q12(); break;
		case 13: answers::Q13(); break;
		case 14: answers::Q14(); break;
		case 15: answers::Q15(); break;
		case 16: answers::Q16(); break;
		case 17: answers::Q17(); break;
		case 18: answers::Q18(); break;
		case 19: answers::Q19(); break;
		case 20: answers::Q20(); break;
		case 21: answers::Q21(); break;
		case 22: answers::Q22(); break;
		case 23: answers::Q23(); break;
		case 24: answers::Q24(); break;
		case 25: answers::Q25(); break;
		case 26: answers::Q26(); break;
		case 27: answers::Q27(); break;
		case 28: answers::Q28(); break;
		case 29: answers::Q29(); break;
		case 30: answers::Q30(); break;
		case 31: answers::Q31(); break;
		case 32: answers::Q32(); break;
		case 33: answers::Q33(); break;
		case -1: {
			int test_num, num_of_tests;
			bool stop_test = false;
			while (!stop_test)
			{
				cout << "------------------------------ enter question to test(0 to return) ------------------------------\n\t\t\t\t\t      ";
				cin >> test_num;
				switch (test_num) {
				case 0: stop_test = true; break;
				case 1: {
					cout << "enter amount of tests: ";
					cin >> num_of_tests;
					Utils::Benchmarker::MeasureAndPrint("Q1", answers_for_testing::Q1, num_of_tests); 
					break;
				}
				case 2: {
					cout << "enter amount of tests: ";
					cin >> num_of_tests;
					Utils::Benchmarker::MeasureAndPrint("Q2", answers_for_testing::Q2, num_of_tests);
					break;
				}
				case 3: {
					cout << "enter amount of tests: ";
					cin >> num_of_tests;
					Utils::Benchmarker::MeasureAndPrint("Q3", answers_for_testing::Q3, num_of_tests);
					break;
				}
				case 4: {
					cout << "enter amount of tests: ";
					cin >> num_of_tests;
					Utils::Benchmarker::MeasureAndPrint("Q4", answers_for_testing::Q4, num_of_tests);
					break;
				}
				case 5: {
					cout << "enter amount of tests: ";
					cin >> num_of_tests;
					Utils::Benchmarker::MeasureAndPrint("Q5", answers_for_testing::Q5, num_of_tests);
					break;
				}
				case 6: {
					cout << "enter amount of tests: ";
					cin >> num_of_tests;
					Utils::Benchmarker::MeasureAndPrint("Q6", answers_for_testing::Q6, num_of_tests);
					break;
				}
				case 7: {
					cout << "enter amount of tests: ";
					cin >> num_of_tests;
					Utils::Benchmarker::MeasureAndPrint("Q7", answers_for_testing::Q7, num_of_tests);
					break;
				}
				case 8: {
					cout << "enter amount of tests: ";
					cin >> num_of_tests;
					Utils::Benchmarker::MeasureAndPrint("Q8", answers_for_testing::Q8, num_of_tests);
					break;
				}
				case 9: {
					cout << "enter amount of tests: ";
					cin >> num_of_tests;
					Utils::Benchmarker::MeasureAndPrint("Q9", answers_for_testing::Q9, num_of_tests);
					break;
				}
				case 10: {
					cout << "enter amount of tests: ";
					cin >> num_of_tests;
					Utils::Benchmarker::MeasureAndPrint("Q10", answers_for_testing::Q10, num_of_tests);
					break;
				}
				case 11: {
					cout << "enter amount of tests: ";
					cin >> num_of_tests;
					Utils::Benchmarker::MeasureAndPrint("Q11", answers_for_testing::Q11, num_of_tests);
					break;
				}
				case 12: {
					cout << "enter amount of tests: ";
					cin >> num_of_tests;
					Utils::Benchmarker::MeasureAndPrint("Q12", answers_for_testing::Q12, num_of_tests);
					break;
				}
				case 13: {
					cout << "enter amount of tests: ";
					cin >> num_of_tests;
					Utils::Benchmarker::MeasureAndPrint("Q13", answers_for_testing::Q13, num_of_tests);
					break;
				}
				case 14: {
					cout << "enter amount of tests: ";
					cin >> num_of_tests;
					Utils::Benchmarker::MeasureAndPrint("Q14", answers_for_testing::Q14, num_of_tests);
					break;
				}
				case 15: {
					cout << "enter amount of tests: ";
					cin >> num_of_tests;
					Utils::Benchmarker::MeasureAndPrint("Q15", answers_for_testing::Q15, num_of_tests);
					break;
				}
				case 16: {
					cout << "enter amount of tests: ";
					cin >> num_of_tests;
					Utils::Benchmarker::MeasureAndPrint("Q16", answers_for_testing::Q16, num_of_tests);
					break;
				}
				case 17: {
					cout << "enter amount of tests: ";
					cin >> num_of_tests;
					Utils::Benchmarker::MeasureAndPrint("Q17", answers_for_testing::Q17, num_of_tests);
					break;
				}
				case 18: {
					cout << "enter amount of tests: ";
					cin >> num_of_tests;
					Utils::Benchmarker::MeasureAndPrint("Q18", answers_for_testing::Q18, num_of_tests);
					break;
				}
				case 19: {
					cout << "enter amount of tests: ";
					cin >> num_of_tests;
					Utils::Benchmarker::MeasureAndPrint("Q19", answers_for_testing::Q19, num_of_tests);
					break;
				}
				case 20: {
					cout << "enter amount of tests: ";
					cin >> num_of_tests;
					Utils::Benchmarker::MeasureAndPrint("Q20", answers_for_testing::Q20, num_of_tests);
					break;
				}
				case 21: {
					cout << "enter amount of tests: ";
					cin >> num_of_tests;
					Utils::Benchmarker::MeasureAndPrint("Q21", answers_for_testing::Q21, num_of_tests);
					break;
				}
				case 22: {
					cout << "enter amount of tests: ";
					cin >> num_of_tests;
					Utils::Benchmarker::MeasureAndPrint("Q22", answers_for_testing::Q22, num_of_tests);
					break;
				}
				case 23: {
					cout << "enter amount of tests: ";
					cin >> num_of_tests;
					Utils::Benchmarker::MeasureAndPrint("Q23", answers_for_testing::Q23, num_of_tests);
					break;
				}
				case 24: {
					cout << "enter amount of tests: ";
					cin >> num_of_tests;
					Utils::Benchmarker::MeasureAndPrint("Q24", answers_for_testing::Q24, num_of_tests);
					break;
				}
				case 25: {
					cout << "enter amount of tests: ";
					cin >> num_of_tests;
					Utils::Benchmarker::MeasureAndPrint("Q25", answers_for_testing::Q25, num_of_tests);
					break;
				}
				case 26: {
					cout << "enter amount of tests: ";
					cin >> num_of_tests;
					Utils::Benchmarker::MeasureAndPrint("Q26", answers_for_testing::Q26, num_of_tests);
					break;
				}
				case 27: {
					cout << "enter amount of tests: ";
					cin >> num_of_tests;
					Utils::Benchmarker::MeasureAndPrint("Q27", answers_for_testing::Q27, num_of_tests);
					break;
				}
				case 28: {
					cout << "enter amount of tests: ";
					cin >> num_of_tests;
					Utils::Benchmarker::MeasureAndPrint("Q28", answers_for_testing::Q28, num_of_tests);
					break;
				}
				case 29: {
					cout << "enter amount of tests: ";
					cin >> num_of_tests;
					Utils::Benchmarker::MeasureAndPrint("Q29", answers_for_testing::Q29, num_of_tests);
					break;
				}
				case 30: {
					cout << "enter amount of tests: ";
					cin >> num_of_tests;
					Utils::Benchmarker::MeasureAndPrint("Q30", answers_for_testing::Q30, num_of_tests);
					break;
				}
				case 31: {
					cout << "enter amount of tests: ";
					cin >> num_of_tests;
					Utils::Benchmarker::MeasureAndPrint("Q31", answers_for_testing::Q31, num_of_tests);
					break;
				}
				case 32: {
					cout << "enter amount of tests: ";
					cin >> num_of_tests;
					Utils::Benchmarker::MeasureAndPrint("Q32", answers_for_testing::Q32, num_of_tests);
					break;
				}
				case 33: {
					cout << "enter amount of tests: ";
					cin >> num_of_tests;
					Utils::Benchmarker::MeasureAndPrint("Q33", answers_for_testing::Q33, num_of_tests);
					break;
				}
				default:
				{
					cout << "not a question with test\n";
					break;
				}//default(switch(2))
				}//switch(2)
			}//while(!stop_test)
			break;
		}//case -1
		default:
		{
			cout << "not a question a answered\n";
			break;
		}//default(switch(1))
		}//switch(Qnum)(1)
	}//while(true)(1)
	return 0;
}//int main