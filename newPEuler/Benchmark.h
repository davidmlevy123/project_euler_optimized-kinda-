#pragma once
#include <iostream>
#include <chrono>
#include <string>
#include <string_view>
#include <type_traits>

namespace Utils {

    class Benchmarker {
    public:
        // Handles void functions (no return value)
        template <typename Func>
        static void Measure(std::string_view name, Func func, int iterations = 100) {
            runBenchmark(name, func, iterations);
        }

        // Handles functions that return a value (int, long long, std::string, etc.)
        template <typename Func>
        static void MeasureAndPrint(std::string_view name, Func func, int iterations = 100) {
            auto result = func();
            std::cout << "[Result] " << name << ": " << result << "\n";

            runBenchmark(name, func, iterations);
        }

    private:
        // Forces the compiler to materialize the result in memory so /O2 cannot delete the call
        template <typename T>
        static void doNotOptimize(const T& val) {
            volatile const char* p = reinterpret_cast<volatile const char*>(&val);
            (void)*p;
        }

        template <typename Func>
        static void runBenchmark(std::string_view name, Func func, int iterations) {
            if (iterations < 1) iterations = 1;

            using ReturnType = std::invoke_result_t<Func>;

            // Warmup run
            if constexpr (std::is_void_v<ReturnType>) {
                func();
            }
            else {
                auto warmup = func();
                doNotOptimize(warmup);
            }

            auto start = std::chrono::steady_clock::now();

            for (int i = 0; i < iterations; ++i) {
                if constexpr (std::is_void_v<ReturnType>) {
                    func();
                }
                else {
                    auto res = func();
                    doNotOptimize(res);
                }
            }

            auto end = std::chrono::steady_clock::now();

            std::chrono::duration<long double, std::milli> total_ms = end - start;
            std::chrono::duration<long double, std::micro> total_micro = end - start;
            std::chrono::duration<long double> total_sec = end - start;

            std::cout << "[Time]   " << name << " Average: " << (total_micro.count() / iterations) << " microseconds (" << iterations << " runs)\n";
            std::cout << "[Time]   " << name << " Average: " << (total_ms.count() / iterations) << " milliseconds (" << iterations << " runs)\n";
            std::cout << "[Time]   " << name << " Average: " << (total_sec.count() / iterations) << " seconds (" << iterations << " runs)\n";
            std::cout << "[Total Time]     " << total_sec.count() << " seconds (" << iterations << " runs)\n";
            std::cout << "-------------------------------------------------------------------------------------------------\n";
        }
    };
}