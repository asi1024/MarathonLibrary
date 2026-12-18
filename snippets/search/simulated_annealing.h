#pragma once


// Simulated annealing for n_cycles cycles of the timer, not seconds. The temperature goes from
// START_TEMP to END_TEMP, in the unit of the score: set them for the problem. End() reads the timer
// once in UPDATE_INTERVAL + 1 calls: if an iteration is slow, set that to a smaller 2^k - 1.
//
// Example: maximize the score in the time left.
//
//   SimulatedAnnealing sa(timer.stop - timer.get_cycle());  // or Timer::CYCLES_PER_SEC * seconds
//   while (!sa.End()) {
//     const int i = rnd.next(n), j = rnd.next(n);
//     const double diff = SwapGain(i, j);  // the new score - the old one; minus that to minimize
//     if (sa.Accept(diff)) Swap(i, j);
//   }
//   LOG(sa.iteration);

class SimulatedAnnealing {
public:
  constexpr static int LOG_SIZE = 0x10000;  // L1d cache: 0x1000
  constexpr static int UPDATE_INTERVAL = 0xFF;
  constexpr static double START_TEMP = 0.150;
  constexpr static double END_TEMP   = 0.005;
  const int64_t CYCLES;
  // const double TEMP_RATIO = (END_TEMP - START_TEMP) / CYCLES;  // linear
  const double TEMP_RATIO; // = log(END_TEMP / START_TEMP) / CYCLES;  // exponential
  double logp[LOG_SIZE];
  long long iteration = 0;
  int64_t cycle = 0;
  int64_t start = timer.get_cycle();
  const int64_t stop;
  double temp = START_TEMP;

  SimulatedAnnealing(int64_t n_cycles) :
      CYCLES(n_cycles),
      TEMP_RATIO(log(END_TEMP / START_TEMP) / CYCLES),
      stop(start + CYCLES)
  {
    constexpr double inv = 1.0 / LOG_SIZE;
    REP(i,LOG_SIZE) logp[i] = log((i + 0.5) * inv);
    std::mt19937 rng;
    std::shuffle(logp, logp + LOG_SIZE, rng);
  }

  inline bool End() {
    iteration++;
    if ((iteration & UPDATE_INTERVAL) != 0) return false;
    cycle = timer.get_cycle();
    // temp = START_TEMP + (cycle - start) * TEMP_RATIO;  // linear
    temp = START_TEMP * exp((cycle - start) * TEMP_RATIO);  // exponential
    temp = std::max(0.0, temp);
    return cycle >= stop;
  }

  inline bool Accept(double diff) {
    static unsigned int index = 0;
    return diff > logp[index++ & (LOG_SIZE - 1)] * temp;
  }
};
