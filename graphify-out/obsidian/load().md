---
source_file: "tests/cli_test.cpp"
type: "code"
community: "Parser Tests"
location: "L431"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Parser_Tests
---

# load()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cli_test.cpp]] · [tests/cli_test.cpp:431](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:431)

```cpp
Loaded load(const std::string& file, unsigned threads = 3) {
  return load_path(data(file), threads);
}
```
<!-- context:end -->

## Connections
- [[Loaded_1]] - `references` [EXTRACTED]
- [[TEST()_8]] - `calls` [EXTRACTED]
- [[cli_test.cpp]] - `contains` [EXTRACTED]
- [[data()]] - `calls` [EXTRACTED]
- [[load_path()]] - `calls` [EXTRACTED]
- [[string_26]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Parser_Tests