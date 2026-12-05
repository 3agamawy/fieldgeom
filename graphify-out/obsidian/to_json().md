---
source_file: "bench/harness.cpp"
type: "code"
community: "Benchmark Harness API"
location: "L192"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Benchmark_Harness_API
---

# to_json()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[harness.cpp]] · [bench/harness.cpp:192](vscode://file/C:/Users/3agamawy/fieldgeom/bench/harness.cpp:192)

```cpp
std::string to_json(const BuildInfo& build, const Options& options,
                    const std::vector<Result>& results, std::uint64_t peak_memory_bytes,
                    std::int64_t unix_time) {
  std::string out;
  out += "{\n  ";
  append_key(out, "schema_version");
  out += "1,\n  ";

  append_key(out, "build");
  out += "{";
  append_key(out, "library_version");
  append_string(out, build.library_version);
  out += ", ";
  append_key(out, "compiler");
  append_string(out, build.compiler);
  out += ", ";
  append_key(out, "build_type");
  append_string(out, build.build_type);
  out += ", ";
  append_key(out, "commit");
  append_string(out, options.commit);
  out += "},\n  ";

  append_key(out, "run");
  out += "{";
  append_key(out, "unix_time");
  out += std::to_string(unix_time);
  out += ", ";
  append_key(out, "repetitions");
  out += std::to_string(options.repetitions);
  out += ", ";
  append_key(out, "filter");
  append_string(out, options.filter);
  out += ", ";
  append_key(out, "peak_memory_bytes");
  out += std::to_string(peak_memory_bytes);
  out += "},\n  ";

  append_key(out, "results");
  out += "[";
  for (std::size_t i = 0; i < results.size(); ++i) {
    const Result& result = results[i];
    out += (i == 0) ? "\n    {" : ",\n    {";
    append_key(out, "name");
    append_string(out, result.name);
    out += ", ";
    append_key(out, "repetitions");
    out += std::to_string(result.repetitions);
    out += ", ";
    append_key(out, "seconds_min");
    append_number(out, result.seconds_min);
    out += ", ";
    append_key(out, "seconds_median");
    append_number(out, result.seconds_median);
    out += ", ";
    append_key(out, "accuracy");
    if (result.accuracy) {
      out += "{";
      append_key(out, "error_mm");
      append_number(out, result.accuracy->error_mm);
      out += ", ";
      append_key(out, "bound_mm");
      append_number(out, result.accuracy->bound_mm);
      out += "}";
    } else {
      out += "null";
    }
    out += ", ";
    append_key(out, "no_accuracy_reason");
    append_string(out, result.no_accuracy_reason);
    out += ", ";
    append_key(out, "metrics");
    out += "[";
    for (std::size_t j = 0; j < result.metrics.size(); ++j) {
      const Metric& metric = result.metrics[j];
      out += (j == 0) ? "{" : ", {";
      append_key(out, "name");
      append_string(out, metric.name);
      out += ", ";
      append_key(out, "value");
```
*… 11 more lines: [bench/harness.cpp:192-282](vscode://file/C:/Users/3agamawy/fieldgeom/bench/harness.cpp:192)*
<!-- context:end -->

## Connections
- [[BuildInfo]] - `references` [EXTRACTED]
- [[Options]] - `references` [EXTRACTED]
- [[Result]] - `references` [EXTRACTED]
- [[append_key()]] - `calls` [EXTRACTED]
- [[append_number()]] - `calls` [EXTRACTED]
- [[append_string()]] - `calls` [EXTRACTED]
- [[harness.cpp]] - `contains` [EXTRACTED]
- [[int64_t]] - `references` [EXTRACTED]
- [[run()]] - `calls` [EXTRACTED]
- [[string_1]] - `references` [EXTRACTED]
- [[uint64_t]] - `references` [EXTRACTED]
- [[vector_4]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Benchmark_Harness_API