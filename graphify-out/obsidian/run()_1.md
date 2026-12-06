---
source_file: "tests/cli_test.cpp"
type: "code"
community: "CLI Tests"
location: "L51"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/CLI_Tests
---

# run()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cli_test.cpp]] · [tests/cli_test.cpp:51](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:51)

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
- [[TEST()_10]] - `calls` [EXTRACTED]
- [[cli_test.cpp]] - `contains` [EXTRACTED]
- [[string_16]] - `references` [EXTRACTED]
- [[vector_18]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/CLI_Tests