---
source_file: "tests/cli_test.cpp"
type: "code"
community: "Community 289"
location: "L73"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_289
---

# run()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cli_test.cpp]] · [tests/cli_test.cpp:73](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:73)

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
- [[TEST()_6]] - `calls` [EXTRACTED]
- [[TEST_F()]] - `calls` [INFERRED]
- [[cli_test.cpp]] - `contains` [EXTRACTED]
- [[string_64]] - `references` [EXTRACTED]
- [[vector_98]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_289