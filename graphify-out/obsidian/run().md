---
source_file: "bench/harness.cpp"
type: "code"
community: "Benchmark Harness API"
location: "L284"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Benchmark_Harness_API
---

# run()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[harness.cpp]] · [bench/harness.cpp:284](vscode://file/C:/Users/3agamawy/fieldgeom/bench/harness.cpp:284)

```cpp
int run(const Registry& registry, int argc, char** argv) {
  const ParseOutcome parsed = parse_arguments(argc, argv);
  if (parsed.help) {
    std::cout << kUsage;
    return 0;
  }
  if (!parsed.error.empty()) {
    std::cerr << "fg_bench: " << parsed.error << "\n" << kUsage;
    return 2;
  }
  const Options& options = parsed.options;
  if (options.list) {
    for (const Benchmark& benchmark : registry.all()) {
      std::cout << benchmark.name << "\n";
    }
    return 0;
  }
  try {
    const std::vector<Result> results = run_benchmarks(registry, options);
    const BuildInfo build{version_string(), FG_BENCH_COMPILER, FG_BENCH_BUILD_TYPE};
    const std::int64_t unix_time = std::chrono::duration_cast<std::chrono::seconds>(
                                       std::chrono::system_clock::now().time_since_epoch())
                                       .count();
    const std::string document = to_json(build, options, results, peak_memory_bytes(), unix_time);
    if (options.out_path.empty()) {
      std::cout << document;
      return 0;
    }
    std::ofstream file(options.out_path, std::ios::binary);
    file << document;
    file.close();
    if (!file) {
      std::cerr << "fg_bench: could not write " << options.out_path << "\n";
      return 1;
    }
    std::cerr << "fg_bench: wrote " << results.size() << " result(s) to " << options.out_path
              << "\n";
    return 0;
  } catch (const std::exception& error) {
    std::cerr << "fg_bench: " << error.what() << "\n";
    return 1;
  }
}
```
<!-- context:end -->

## Connections
- [[dot-all()]] - `calls` [INFERRED]
- [[Registry]] - `references` [EXTRACTED]
- [[harness.cpp]] - `contains` [EXTRACTED]
- [[parse_arguments()]] - `calls` [EXTRACTED]
- [[peak_memory_bytes()]] - `calls` [EXTRACTED]
- [[run_benchmarks()]] - `calls` [EXTRACTED]
- [[to_json()]] - `calls` [EXTRACTED]
- [[version_string()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Benchmark_Harness_API