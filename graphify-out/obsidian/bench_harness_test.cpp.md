---
source_file: "tests/bench_harness_test.cpp"
type: "code"
community: "Benchmark Build and Tests"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Benchmark_Build_and_Tests
---

# bench_harness_test.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/bench_harness_test.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bench_harness_test.cpp) · 87 lines

Recent commits:

- 2026-12-03 · `f643d8e` · Build M0: CMake skeleton, test runner and empty benchmark harness

Opening comment:

```cpp
// Tests for the benchmark harness (bench/harness.h).
```

> [!abstract]- Full source (87 lines)
> ```cpp
> // Tests for the benchmark harness (bench/harness.h).
> #include <stdexcept>
> #include <string>
> #include <vector>
>
> #include <gtest/gtest.h>
>
> #include "harness.h"
>
> namespace {
>
> using fg::bench::Context;
> using fg::bench::Options;
> using fg::bench::Registry;
> using fg::bench::Result;
>
> TEST(BenchHarness, RunsSelectedBenchmarksAndKeepsTheirReports) {
>   Registry registry;
>   int calls = 0;
>   registry.add("alpha", [&calls](Context& context) {
>     ++calls;
>     context.metric("boxes", 42.0, "count");
>     context.accuracy(1e-9, 2e-9);
>   });
>   registry.add("beta", [](Context& context) { context.no_accuracy("timing only"); });
>
>   Options options;
>   options.repetitions = 4;
>   options.filter = "alp";
>   const std::vector<Result> results = fg::bench::run_benchmarks(registry, options);
>
>   ASSERT_EQ(results.size(), 1u);
>   EXPECT_EQ(calls, 4);
>   EXPECT_EQ(results[0].name, "alpha");
>   EXPECT_EQ(results[0].repetitions, 4);
>   ASSERT_EQ(results[0].metrics.size(), 1u);
>   EXPECT_EQ(results[0].metrics[0].name, "boxes");
>   EXPECT_EQ(results[0].metrics[0].value, 42.0);
>   EXPECT_EQ(results[0].metrics[0].unit, "count");
>   ASSERT_TRUE(results[0].accuracy.has_value());
>   EXPECT_EQ(results[0].accuracy->error_mm, 1e-9);
>   EXPECT_EQ(results[0].accuracy->bound_mm, 2e-9);
>   EXPECT_LE(results[0].seconds_min, results[0].seconds_median);
> }
>
> TEST(BenchHarness, AcceptsAStatedReasonForHavingNoAccuracy) {
>   Registry registry;
>   registry.add("beta", [](Context& context) { context.no_accuracy("timing only"); });
>   const Options options;
>   const std::vector<Result> results = fg::bench::run_benchmarks(registry, options);
>   ASSERT_EQ(results.size(), 1u);
>   EXPECT_FALSE(results[0].accuracy.has_value());
>   EXPECT_EQ(results[0].no_accuracy_reason, "timing only");
> }
>
> TEST(BenchHarness, RejectsABenchmarkThatSaysNothingAboutAccuracy) {
>   Registry registry;
>   registry.add("silent", [](Context& context) { context.metric("x", 1.0, "count"); });
>   const Options options;
>   EXPECT_THROW(fg::bench::run_benchmarks(registry, options), std::runtime_error);
> }
>
> TEST(BenchHarness, DocumentIsDeterministicAndEscapesText) {
>   Result result;
>   result.name = "quote\"and\\slash";
>   result.repetitions = 1;
>   result.seconds_min = 0.25;
>   result.seconds_median = 0.5;
>   result.no_accuracy_reason = "line\nbreak";
>   const std::vector<Result> results{result};
>   const fg::bench::BuildInfo build{"0.0.1", "compiler", "type"};
>   Options options;
>   options.commit = "abc123";
>
>   const std::string first = fg::bench::to_json(build, options, results, 1024, 7);
>   const std::string second = fg::bench::to_json(build, options, results, 1024, 7);
>
>   EXPECT_EQ(first, second);
>   EXPECT_NE(first.find("\"quote\\\"and\\\\slash\""), std::string::npos);
>   EXPECT_NE(first.find("\"line\\nbreak\""), std::string::npos);
>   EXPECT_NE(first.find("\"seconds_min\": 0.25"), std::string::npos);
>   EXPECT_NE(first.find("\"accuracy\": null"), std::string::npos);
>   EXPECT_NE(first.find("\"commit\": \"abc123\""), std::string::npos);
>   EXPECT_NE(first.find("\"peak_memory_bytes\": 1024"), std::string::npos);
> }
>
> }  // namespace
> ```
<!-- context:end -->

## Connections
- [[M0 pass criteria a clean build and passing tests on both presets, an empty benchmark document, the format check]] - `implements` [INFERRED]
- [[TEST()_7]] - `contains` [EXTRACTED]
- [[The benchmark harness is a library so that it can be unit tested]] - `references` [EXTRACTED]
- [[gtest]] - `imports` [EXTRACTED]
- [[harness.h]] - `imports` [EXTRACTED]
- [[stdexcept]] - `imports` [EXTRACTED]
- [[string_36]] - `imports` [EXTRACTED]
- [[vector_36]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Benchmark_Build_and_Tests