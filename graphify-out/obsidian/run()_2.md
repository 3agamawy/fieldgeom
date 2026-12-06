---
source_file: "tests/cli_test.cpp"
type: "code"
community: "Community 132"
location: "L62"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_132
---

# run()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cli_test.cpp]] · [tests/cli_test.cpp:62](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:62)

```cpp
Ran run(const std::vector<std::string>& args) {
  Ran r;
  r.code = fg::cli::run(args, r.out, r.err);
  return r;
}
```
<!-- context:end -->

## Connections
- [[Ran]] - `references` [EXTRACTED]
- [[TEST()_8]] - `calls` [EXTRACTED]
- [[cli_test.cpp]] - `contains` [EXTRACTED]
- [[string_26]] - `references` [EXTRACTED]
- [[vector_13]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_132