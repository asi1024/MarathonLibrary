#include <gtest/gtest.h>

// The snippet relies on snippets/common/prelude.h for the standard headers.
#include <cstdint>
#include <iostream>
#include <string>

// profiler.h reads the cycle counter through the global `timer` of the prelude.
// The stand-in below has the same shape but a clock the test advances by hand,
// so the reported time is exact instead of whatever the run happened to take.
class Timer {
public:
  static constexpr int64_t CYCLES_PER_SEC = 1000000;
  int64_t cycle = 0;
  inline int64_t get_cycle() const { return cycle; }
};

Timer timer;

#include "snippets/util/profiler.h"

namespace {

TEST(ProfilerTest, ReportsCountAndTimeOnDestruction) {
  timer.cycle = 0;
  testing::internal::CaptureStderr();
  {
    Profiler profiler("expand");
    for (int i = 0; i < 3; i++) {
      auto guard = profiler.guard();
      timer.cycle += 610000;  // 0.61 s each
    }
  }
  EXPECT_EQ(testing::internal::GetCapturedStderr(), "expand[count] = 3\nexpand[time] = 1.83\n");
}

TEST(ProfilerTest, ReportsZeroWhenNeverEntered) {
  timer.cycle = 0;
  testing::internal::CaptureStderr();
  { Profiler profiler("idle"); }
  EXPECT_EQ(testing::internal::GetCapturedStderr(), "idle[count] = 0\nidle[time] = 0\n");
}

TEST(ProfilerTest, CountsOnlyTheCyclesInsideAGuard) {
  timer.cycle = 0;
  testing::internal::CaptureStderr();
  {
    Profiler profiler("scoped");
    {
      auto guard = profiler.guard();
      timer.cycle += 100;
    }
    timer.cycle += 900;  // outside every guard
    {
      auto guard = profiler.guard();
      timer.cycle += 300;
    }
    EXPECT_EQ(profiler.count, 2);
    EXPECT_EQ(profiler.cycles, 400);
    EXPECT_DOUBLE_EQ(profiler.elapsed(), 400.0 / Timer::CYCLES_PER_SEC);
  }
  testing::internal::GetCapturedStderr();
}

TEST(ProfilerTest, GuardStopsCountingWhenTheScopeIsLeftEarly) {
  timer.cycle = 0;
  testing::internal::CaptureStderr();
  {
    Profiler profiler("early");
    for (int i = 0; i < 5; i++) {
      auto guard = profiler.guard();
      timer.cycle += 10;
      if (i == 1) break;
    }
    timer.cycle += 1000;
    EXPECT_EQ(profiler.count, 2);
    EXPECT_EQ(profiler.cycles, 20);
  }
  testing::internal::GetCapturedStderr();
}

TEST(ProfilerTest, SeparateProfilersAccumulateIndependently) {
  timer.cycle = 0;
  testing::internal::CaptureStderr();
  {
    Profiler outer("outer");
    Profiler inner("inner");
    {
      auto outer_guard = outer.guard();
      timer.cycle += 100;
      {
        auto inner_guard = inner.guard();
        timer.cycle += 200;
      }
      timer.cycle += 300;
    }
    EXPECT_EQ(outer.count, 1);
    EXPECT_EQ(outer.cycles, 600);  // the whole scope, nested time included
    EXPECT_EQ(inner.count, 1);
    EXPECT_EQ(inner.cycles, 200);
  }
  // Destruction order is the reverse of construction.
  EXPECT_EQ(testing::internal::GetCapturedStderr(),
            "inner[count] = 1\ninner[time] = 0.0002\n"
            "outer[count] = 1\nouter[time] = 0.0006\n");
}

TEST(ProfilerTest, TakesTheNameByValue) {
  timer.cycle = 0;
  testing::internal::CaptureStderr();
  {
    std::string name = "temporary";
    Profiler profiler(name + "_scope");
    name.clear();
  }
  EXPECT_EQ(testing::internal::GetCapturedStderr(),
            "temporary_scope[count] = 0\ntemporary_scope[time] = 0\n");
}

}  // namespace
