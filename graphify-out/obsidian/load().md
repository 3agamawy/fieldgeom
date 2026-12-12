---
source_file: "tests/cli_test.cpp"
type: "code"
community: "Community 234"
location: "L601"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_234
---

# load()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cli_test.cpp]] · [tests/cli_test.cpp:601](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:601)

```cpp
Loaded load(const std::string& file, unsigned threads = 3) {
  return load_path(data(file), threads);
}
```
<!-- context:end -->

## Connections
- [[Loaded_1]] - `references` [EXTRACTED]
- [[TEST()_6]] - `calls` [EXTRACTED]
- [[cli_test.cpp]] - `contains` [EXTRACTED]
- [[data()_2]] - `calls` [EXTRACTED]
- [[load_path()]] - `calls` [EXTRACTED]
- [[string_64]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_234