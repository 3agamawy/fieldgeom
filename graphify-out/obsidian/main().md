---
source_file: "bench/main.cpp"
type: "code"
community: "Community 13"
location: "L3"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_13
---

# main()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[benchmain.cpp]] · [bench/main.cpp:3](vscode://file/C:/Users/3agamawy/fieldgeom/bench/main.cpp:3)

```cpp
int main(int argc, char** argv) {
  fg::bench::Registry registry;
  // Benchmarks are added here, one registry.add(...) call each. None exist in M0.
  return fg::bench::run(registry, argc, argv);
}
```
<!-- context:end -->

## Connections
- [[benchmain.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_13