#pragma once


// Quoted from https://github.com/asi1024/MarathonLibrary/blob/main/snippets/profiler.h
#if FINAL_SUBMIT
struct Profiler {
  struct Guard {};
  Profiler(const std::string&) {}
  inline Guard guard() { return {}; }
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
