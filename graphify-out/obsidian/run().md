---
source_file: "tests/cli_test.cpp"
type: "code"
community: "B-rep Topology Types"
location: "L63"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/B-rep_Topology_Types
---

# run()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cli_test.cpp]] · [tests/cli_test.cpp:63](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:63)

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
- [[TEST()_4]] - `calls` [EXTRACTED]
- [[cli_test.cpp]] - `contains` [EXTRACTED]
- [[string_18]] - `references` [EXTRACTED]
- [[vector_23]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/B-rep_Topology_Types