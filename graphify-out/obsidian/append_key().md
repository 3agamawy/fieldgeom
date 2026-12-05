---
source_file: "bench/harness.cpp"
type: "code"
community: "Benchmark Harness API"
location: "L86"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Benchmark_Harness_API
---

# append_key()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[harness.cpp]] · [bench/harness.cpp:86](vscode://file/C:/Users/3agamawy/fieldgeom/bench/harness.cpp:86)

```cpp
void append_key(std::string& out, std::string_view key) {
  append_string(out, key);
  out += ": ";
}
```
<!-- context:end -->

## Connections
- [[append_string()]] - `calls` [EXTRACTED]
- [[harness.cpp]] - `contains` [EXTRACTED]
- [[string_1]] - `references` [EXTRACTED]
- [[string_view_1]] - `references` [EXTRACTED]
- [[to_json()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Benchmark_Harness_API