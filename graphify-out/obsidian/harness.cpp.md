---
source_file: "bench/harness.cpp"
type: "code"
community: "Benchmark Harness API"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Benchmark_Harness_API
---

# harness.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [bench/harness.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/bench/harness.cpp) · 328 lines

Recent commits:

- 2026-12-03 · `f643d8e` · Build M0: CMake skeleton, test runner and empty benchmark harness

> [!abstract]- Full source (328 lines)
> ```cpp
> #include "harness.h"
>
> #include <algorithm>
> #include <charconv>
> #include <chrono>
> #include <cmath>
> #include <cstdio>
> #include <fstream>
> #include <iostream>
> #include <stdexcept>
> #include <system_error>
> #include <utility>
>
> #include "fieldgeom/version.h"
>
> #if defined(_WIN32)
> #include <windows.h>
>
> #include <psapi.h>
> #else
> #include <sys/resource.h>
> #endif
>
> namespace fg::bench {
> namespace {
>
> const char* const kUsage =
>     "usage: fg_bench [--list] [--filter TEXT] [--repetitions N] [--commit HASH] [--out FILE]\n";
>
> std::uint64_t peak_memory_bytes() {
> #if defined(_WIN32)
>   PROCESS_MEMORY_COUNTERS counters{};
>   if (GetProcessMemoryInfo(GetCurrentProcess(), &counters, sizeof(counters)) != 0) {
>     return static_cast<std::uint64_t>(counters.PeakWorkingSetSize);
>   }
>   return 0;
> #else
>   rusage usage{};
>   if (getrusage(RUSAGE_SELF, &usage) != 0) {
>     return 0;
>   }
> #if defined(__APPLE__)
>   return static_cast<std::uint64_t>(usage.ru_maxrss);  // bytes
> #else
>   return static_cast<std::uint64_t>(usage.ru_maxrss) * 1024u;  // kilobytes
> #endif
> #endif
> }
>
> void append_string(std::string& out, std::string_view text) {
>   out.push_back('"');
>   for (const char c : text) {
>     const auto code = static_cast<unsigned char>(c);
>     if (c == '"') {
>       out += "\\\"";
>     } else if (c == '\\') {
>       out += "\\\\";
>     } else if (c == '\n') {
>       out += "\\n";
>     } else if (c == '\r') {
>       out += "\\r";
>     } else if (c == '\t') {
>       out += "\\t";
>     } else if (code < 0x20) {
>       char buffer[8];
>       std::snprintf(buffer, sizeof(buffer), "\\u%04x", static_cast<unsigned>(code));
>       out += buffer;
>     } else {
>       out.push_back(c);
>     }
>   }
>   out.push_back('"');
> }
>
> // Shortest decimal form that reads back to the same double. JSON has no NaN or infinity.
> void append_number(std::string& out, double value) {
>   if (!std::isfinite(value)) {
>     out += "null";
>     return;
>   }
>   char buffer[32];
>   const std::to_chars_result result = std::to_chars(buffer, buffer + sizeof(buffer), value);
>   out.append(buffer, result.ptr);
> }
>
> void append_key(std::string& out, std::string_view key) {
>   append_string(out, key);
>   out += ": ";
> }
>
> struct ParseOutcome {
>   Options options;
>   std::string error;
>   bool help = false;
> };
>
> ParseOutcome parse_arguments(int argc, char** argv) {
>   ParseOutcome outcome;
>   const std::vector<std::string> arguments(argv + (argc > 0 ? 1 : 0), argv + argc);
>   for (std::size_t i = 0; i < arguments.size() && outcome.error.empty(); ++i) {
>     const std::string& argument = arguments[i];
>     const auto take_value = [&]() -> std::string {
>       if (i + 1 >= arguments.size()) {
>         outcome.error = argument + " needs a value";
>         return {};
>       }
>       return arguments[++i];
>     };
>     if (argument == "--out") {
>       outcome.options.out_path = take_value();
>     } else if (argument == "--filter") {
>       outcome.options.filter = take_value();
>     } else if (argument == "--commit") {
>       outcome.options.commit = take_value();
>     } else if (argument == "--repetitions") {
>       const std::string text = take_value();
>       int count = 0;
>       const std::from_chars_result parsed =
>           std::from_chars(text.data(), text.data() + text.size(), count);
>       if (outcome.error.empty() &&
>           (parsed.ec != std::errc() || parsed.ptr != text.data() + text.size() || count < 1)) {
>         outcome.error = "--repetitions needs a positive integer";
>       }
>       outcome.options.repetitions = count;
>     } else if (argument == "--list") {
>       outcome.options.list = true;
>     } else if (argument == "--help" || argument == "-h") {
>       outcome.help = true;
>     } else {
>       outcome.error = "unknown argument: " + argument;
>     }
>   }
>   return outcome;
> }
>
> bool is_selected(const Benchmark& benchmark, const Options& options) {
>   return options.filter.empty() || benchmark.name.find(options.filter) != std::string::npos;
> }
>
> }  // namespace
>
> void Context::metric(std::string_view name, double value, std::string_view unit) {
>   metrics_.push_back(Metric{std::string(name), value, std::string(unit)});
> }
>
> void Context::accuracy(double error_mm, double bound_mm) {
>   accuracy_ = Accuracy{error_mm, bound_mm};
> }
>
> void Context::no_accuracy(std::string_view reason) { no_accuracy_reason_ = std::string(reason); }
>
> void Registry::add(std::string name, std::function<void(Context&)> body) {
>   benchmarks_.push_back(Benchmark{std::move(name), std::move(body)});
> }
>
> std::vector<Result> run_benchmarks(const Registry& registry, const Options& options) {
>   std::vector<Result> results;
>   for (const Benchmark& benchmark : registry.all()) {
>     if (!is_selected(benchmark, options)) {
>       continue;
>     }
>     Result result;
>     result.name = benchmark.name;
>     result.repetitions = options.repetitions;
>     std::vector<double> seconds;
>     for (int repetition = 0; repetition < options.repetitions; ++repetition) {
>       Context context;
>       const auto start = std::chrono::steady_clock::now();
>       benchmark.body(context);
>       const auto stop = std::chrono::steady_clock::now();
>       seconds.push_back(std::chrono::duration<double>(stop - start).count());
>       if (repetition + 1 == options.repetitions) {
>         if (!context.reported_accuracy() && context.no_accuracy_reason().empty()) {
>           throw std::runtime_error("benchmark '" + benchmark.name +
>                                    "' reported neither an accuracy nor a reason for having none");
>         }
>         result.metrics = context.metrics();
>         result.accuracy = context.reported_accuracy();
>         result.no_accuracy_reason = context.no_accuracy_reason();
>       }
>     }
>     std::sort(seconds.begin(), seconds.end());
>     const std::size_t count = seconds.size();
>     result.seconds_min = seconds.front();
>     result.seconds_median =
>         (count % 2 == 1) ? seconds[count / 2] : 0.5 * (seconds[count / 2 - 1] + seconds[count / 2]);
>     results.push_back(std::move(result));
>   }
>   return results;
> }
>
> std::string to_json(const BuildInfo& build, const Options& options,
>                     const std::vector<Result>& results, std::uint64_t peak_memory_bytes,
>                     std::int64_t unix_time) {
>   std::string out;
>   out += "{\n  ";
>   append_key(out, "schema_version");
>   out += "1,\n  ";
>
>   append_key(out, "build");
>   out += "{";
>   append_key(out, "library_version");
>   append_string(out, build.library_version);
>   out += ", ";
>   append_key(out, "compiler");
>   append_string(out, build.compiler);
>   out += ", ";
>   append_key(out, "build_type");
>   append_string(out, build.build_type);
>   out += ", ";
>   append_key(out, "commit");
>   append_string(out, options.commit);
>   out += "},\n  ";
>
>   append_key(out, "run");
>   out += "{";
>   append_key(out, "unix_time");
>   out += std::to_string(unix_time);
>   out += ", ";
>   append_key(out, "repetitions");
>   out += std::to_string(options.repetitions);
>   out += ", ";
>   append_key(out, "filter");
>   append_string(out, options.filter);
>   out += ", ";
>   append_key(out, "peak_memory_bytes");
>   out += std::to_string(peak_memory_bytes);
>   out += "},\n  ";
>
>   append_key(out, "results");
>   out += "[";
>   for (std::size_t i = 0; i < results.size(); ++i) {
>     const Result& result = results[i];
>     out += (i == 0) ? "\n    {" : ",\n    {";
>     append_key(out, "name");
>     append_string(out, result.name);
>     out += ", ";
>     append_key(out, "repetitions");
>     out += std::to_string(result.repetitions);
>     out += ", ";
>     append_key(out, "seconds_min");
>     append_number(out, result.seconds_min);
>     out += ", ";
>     append_key(out, "seconds_median");
>     append_number(out, result.seconds_median);
>     out += ", ";
>     append_key(out, "accuracy");
>     if (result.accuracy) {
>       out += "{";
>       append_key(out, "error_mm");
>       append_number(out, result.accuracy->error_mm);
>       out += ", ";
>       append_key(out, "bound_mm");
>       append_number(out, result.accuracy->bound_mm);
>       out += "}";
>     } else {
>       out += "null";
>     }
>     out += ", ";
>     append_key(out, "no_accuracy_reason");
>     append_string(out, result.no_accuracy_reason);
>     out += ", ";
>     append_key(out, "metrics");
>     out += "[";
>     for (std::size_t j = 0; j < result.metrics.size(); ++j) {
>       const Metric& metric = result.metrics[j];
>       out += (j == 0) ? "{" : ", {";
>       append_key(out, "name");
>       append_string(out, metric.name);
>       out += ", ";
>       append_key(out, "value");
>       append_number(out, metric.value);
>       out += ", ";
>       append_key(out, "unit");
>       append_string(out, metric.unit);
>       out += "}";
>     }
>     out += "]}";
>   }
>   out += results.empty() ? "]\n}\n" : "\n  ]\n}\n";
>   return out;
> }
>
> int run(const Registry& registry, int argc, char** argv) {
>   const ParseOutcome parsed = parse_arguments(argc, argv);
>   if (parsed.help) {
>     std::cout << kUsage;
>     return 0;
>   }
>   if (!parsed.error.empty()) {
>     std::cerr << "fg_bench: " << parsed.error << "\n" << kUsage;
>     return 2;
>   }
>   const Options& options = parsed.options;
>   if (options.list) {
>     for (const Benchmark& benchmark : registry.all()) {
>       std::cout << benchmark.name << "\n";
>     }
>     return 0;
>   }
>   try {
>     const std::vector<Result> results = run_benchmarks(registry, options);
>     const BuildInfo build{version_string(), FG_BENCH_COMPILER, FG_BENCH_BUILD_TYPE};
>     const std::int64_t unix_time = std::chrono::duration_cast<std::chrono::seconds>(
>                                        std::chrono::system_clock::now().time_since_epoch())
>                                        .count();
>     const std::string document = to_json(build, options, results, peak_memory_bytes(), unix_time);
>     if (options.out_path.empty()) {
>       std::cout << document;
>       return 0;
>     }
>     std::ofstream file(options.out_path, std::ios::binary);
>     file << document;
>     file.close();
>     if (!file) {
>       std::cerr << "fg_bench: could not write " << options.out_path << "\n";
>       return 1;
>     }
>     std::cerr << "fg_bench: wrote " << results.size() << " result(s) to " << options.out_path
>               << "\n";
>     return 0;
>   } catch (const std::exception& error) {
>     std::cerr << "fg_bench: " << error.what() << "\n";
>     return 1;
>   }
> }
>
> }  // namespace fg::bench
> ```
<!-- context:end -->

## Connections
- [[dot-accuracy()]] - `contains` [EXTRACTED]
- [[dot-add()_2]] - `contains` [EXTRACTED]
- [[dot-metric()]] - `contains` [EXTRACTED]
- [[dot-no_accuracy()]] - `contains` [EXTRACTED]
- [[ParseOutcome]] - `contains` [EXTRACTED]
- [[The benchmark harness is a library so that it can be unit tested]] - `references` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[append_key()]] - `contains` [EXTRACTED]
- [[append_number()]] - `contains` [EXTRACTED]
- [[append_string()]] - `contains` [EXTRACTED]
- [[charconv]] - `imports` [EXTRACTED]
- [[chrono]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cstdio]] - `imports` [EXTRACTED]
- [[fstream]] - `imports` [EXTRACTED]
- [[harness.h]] - `imports` [EXTRACTED]
- [[iostream]] - `imports` [EXTRACTED]
- [[is_selected()]] - `contains` [EXTRACTED]
- [[parse_arguments()]] - `contains` [EXTRACTED]
- [[peak_memory_bytes()]] - `contains` [EXTRACTED]
- [[psapi]] - `imports` [EXTRACTED]
- [[resource_1]] - `imports` [EXTRACTED]
- [[run()]] - `contains` [EXTRACTED]
- [[run_benchmarks()]] - `contains` [EXTRACTED]
- [[stdexcept]] - `imports` [EXTRACTED]
- [[system_error]] - `imports` [EXTRACTED]
- [[to_json()]] - `contains` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]
- [[version.h]] - `imports` [EXTRACTED]
- [[windows]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Benchmark_Harness_API