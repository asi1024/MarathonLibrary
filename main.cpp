#pragma GCC optimize("O3","inline")

#define FINAL_SUBMIT 0

#if FINAL_SUBMIT
#define NDEBUG
#endif

// ---- Begin: quoted from https://github.com/asi1024/MarathonLibrary ----

#include "snippets/common/prelude.h"

#include "snippets/data_structure/deque.h"
#include "snippets/data_structure/hash_map.h"
#include "snippets/data_structure/reset_array.h"
#include "snippets/data_structure/rollback_union_find.h"
#include "snippets/graph/dial_queue.h"
#include "snippets/graph/weight_queue.h"
#include "snippets/grid/bit_board.h"
#include "snippets/grid/grid.h"
#include "snippets/grid/wall.h"
#include "snippets/search/beam_search.h"
#include "snippets/search/simulated_annealing.h"
#include "snippets/util/profiler.h"

// ---- End: quoted from https://github.com/asi1024/MarathonLibrary ----


using namespace std;

void SetUp() {
  // Reading inputs and preprocessing
}

struct Solver {
  Solver() {
    // Initialization
  }

  int Run() {
    // Implement the solution here
    return 0;
  }

  void Output() {
    // Output the answer to stdout
  }
};

int main() {
  SetUp();
  Solver solver;
  int score = solver.Run();
  LOG(score);
  solver.Output();
  double elapsed = timer.elapsed();
  LOG(elapsed);
}
