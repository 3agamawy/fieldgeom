---
source_file: "bench/harness.cpp"
type: "code"
community: "Benchmark Harness API"
location: "L97"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Benchmark_Harness_API
---

# parse_arguments()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[harness.cpp]] · [bench/harness.cpp:97](vscode://file/C:/Users/3agamawy/fieldgeom/bench/harness.cpp:97)

```cpp
ParseOutcome parse_arguments(int argc, char** argv) {
  ParseOutcome outcome;
  const std::vector<std::string> arguments(argv + (argc > 0 ? 1 : 0), argv + argc);
  for (std::size_t i = 0; i < arguments.size() && outcome.error.empty(); ++i) {
    const std::string& argument = arguments[i];
    const auto take_value = [&]() -> std::string {
      if (i + 1 >= arguments.size()) {
        outcome.error = argument + " needs a value";
        return {};
      }
      return arguments[++i];
    };
    if (argument == "--out") {
      outcome.options.out_path = take_value();
    } else if (argument == "--filter") {
      outcome.options.filter = take_value();
    } else if (argument == "--commit") {
      outcome.options.commit = take_value();
    } else if (argument == "--repetitions") {
      const std::string text = take_value();
      int count = 0;
      const std::from_chars_result parsed =
          std::from_chars(text.data(), text.data() + text.size(), count);
      if (outcome.error.empty() &&
          (parsed.ec != std::errc() || parsed.ptr != text.data() + text.size() || count < 1)) {
        outcome.error = "--repetitions needs a positive integer";
      }
      outcome.options.repetitions = count;
    } else if (argument == "--list") {
      outcome.options.list = true;
    } else if (argument == "--help" || argument == "-h") {
      outcome.help = true;
    } else {
      outcome.error = "unknown argument: " + argument;
    }
  }
  return outcome;
}
```
<!-- context:end -->

## Connections
- [[ParseOutcome]] - `references` [EXTRACTED]
- [[harness.cpp]] - `contains` [EXTRACTED]
- [[run()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Benchmark_Harness_API