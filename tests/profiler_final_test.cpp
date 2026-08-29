// The submitted build defines FINAL_SUBMIT, which swaps profiler.h for a stub.
// Left in the code, a guard would otherwise cost two reads of the cycle counter
// per scope and print a report to stderr on the way out.
#define FINAL_SUBMIT 1

#include <gtest/gtest.h>

// profiler.h relies on the prelude of main.cpp for the standard headers.
#include <cstdint>
#include <iostream>
#include <string>

class Timer {
public:
  static constexpr int64_t CYCLES_PER_SEC = 1000000;
  int64_t cycle = 0;
  mutable int reads = 0;
  inline int64_t get_cycle() const { reads++; return cycle; }
  inline double elapsed() const { return cycle / double(CYCLES_PER_SEC); }
};

Timer timer;

#include "snippets/profiler.h"

namespace {

TEST(ProfilerFinalSubmitTest, GuardsNeverReadTheClock) {
  timer.cycle = 0;
  timer.reads = 0;
  {
    Profiler profiler("expand");
    for (int i = 0; i < 3; i++) {
      [[maybe_unused]] auto guard = profiler.guard();
      timer.cycle += 610000;
    }
  }
  EXPECT_EQ(timer.reads, 0);
}

TEST(ProfilerFinalSubmitTest, ReportsNothingOnDestruction) {
  testing::internal::CaptureStderr();
  {
    Profiler profiler("expand");
    [[maybe_unused]] auto guard = profiler.guard();
    timer.cycle += 610000;
  }
  EXPECT_EQ(testing::internal::GetCapturedStderr(), "");
}

}  // namespace
