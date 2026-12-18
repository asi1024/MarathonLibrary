#pragma once


// Counts the runs of a scope and the time in it, and prints them to stderr when destroyed. Under
// FINAL_SUBMIT it does nothing, and count, cycles and elapsed() are 0.
//
// Example: the time in Expand().
//
//   Profiler profiler("expand");  // a global variable
//   void Expand() {
//     [[maybe_unused]] auto guard = profiler.guard();  // up to the end of the scope
//   }

#if FINAL_SUBMIT
struct Profiler {
  struct Guard {};

  std::string name;
  int64_t count = 0;
  int64_t cycles = 0;

  Profiler(const std::string& name) : name(name) {}
  inline Guard guard() { return {}; }
  inline double elapsed() const { return 0; }
};
#else
struct Profiler {
  struct Guard {
    Profiler& profiler;
    int64_t start;

    Guard(Profiler& profiler) : profiler(profiler), start(timer.get_cycle()) {}
    Guard(const Guard&) = delete;
    Guard& operator=(const Guard&) = delete;
    ~Guard() {
      profiler.cycles += timer.get_cycle() - start;
      profiler.count++;
    }
  };

  std::string name;
  int64_t count = 0;
  int64_t cycles = 0;

  Profiler(const std::string& name) : name(name) {}
  inline Guard guard() { return Guard(*this); }
  inline double elapsed() const { return cycles / double(Timer::CYCLES_PER_SEC); }
  ~Profiler() {
    std::cerr << name << "[count] = " << count << "\n";
    std::cerr << name << "[time] = " << elapsed() << "\n";
  }
};
#endif
