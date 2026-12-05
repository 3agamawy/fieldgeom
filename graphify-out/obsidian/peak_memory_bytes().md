---
source_file: "bench/harness.cpp"
type: "code"
community: "Benchmark Harness API"
location: "L30"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Benchmark_Harness_API
---

# peak_memory_bytes()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[harness.cpp]] · [bench/harness.cpp:30](vscode://file/C:/Users/3agamawy/fieldgeom/bench/harness.cpp:30)

```cpp
std::uint64_t peak_memory_bytes() {
#if defined(_WIN32)
  PROCESS_MEMORY_COUNTERS counters{};
  if (GetProcessMemoryInfo(GetCurrentProcess(), &counters, sizeof(counters)) != 0) {
    return static_cast<std::uint64_t>(counters.PeakWorkingSetSize);
  }
  return 0;
#else
  rusage usage{};
  if (getrusage(RUSAGE_SELF, &usage) != 0) {
    return 0;
  }
#if defined(__APPLE__)
  return static_cast<std::uint64_t>(usage.ru_maxrss);  // bytes
#else
  return static_cast<std::uint64_t>(usage.ru_maxrss) * 1024u;  // kilobytes
#endif
#endif
}
```
<!-- context:end -->

## Connections
- [[harness.cpp]] - `contains` [EXTRACTED]
- [[run()]] - `calls` [EXTRACTED]
- [[uint64_t]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Benchmark_Harness_API