---
source_file: "bench/harness.cpp"
type: "code"
community: "Benchmark Harness API"
location: "L76"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Benchmark_Harness_API
---

# append_number()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[harness.cpp]] · [bench/harness.cpp:76](vscode://file/C:/Users/3agamawy/fieldgeom/bench/harness.cpp:76)

```cpp
// Shortest decimal form that reads back to the same double. JSON has no NaN or infinity.
void append_number(std::string& out, double value) {
  if (!std::isfinite(value)) {
    out += "null";
    return;
  }
  char buffer[32];
  const std::to_chars_result result = std::to_chars(buffer, buffer + sizeof(buffer), value);
  out.append(buffer, result.ptr);
}
```
<!-- context:end -->

## Connections
- [[harness.cpp]] - `contains` [EXTRACTED]
- [[string_1]] - `references` [EXTRACTED]
- [[to_json()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Benchmark_Harness_API