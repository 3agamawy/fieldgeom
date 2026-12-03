#include "harness.h"

int main(int argc, char** argv) {
  fg::bench::Registry registry;
  // Benchmarks are added here, one registry.add(...) call each. None exist in M0.
  return fg::bench::run(registry, argc, argv);
}
