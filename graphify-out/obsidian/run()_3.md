---
source_file: "tests/cli_test.cpp"
type: "code"
community: "Community 252"
location: "L64"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_252
---

# run()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cli_test.cpp]] · [tests/cli_test.cpp:64](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:64)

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
- [[TEST()_3]] - `calls` [EXTRACTED]
- [[cli_test.cpp]] - `contains` [EXTRACTED]
- [[string_19]] - `references` [EXTRACTED]
- [[vector_48]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_252