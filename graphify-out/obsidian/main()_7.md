---
source_file: "bench/main.cpp"
type: "code"
community: "Community 304"
location: "L119"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_304
---

# main()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[benchmain.cpp]] · [bench/main.cpp:119](vscode://file/C:/Users/3agamawy/fieldgeom/bench/main.cpp:119)

```cpp
int main(int argc, char** argv) {
  fg::bench::Registry registry;
  // Benchmarks are added here, one registry.add(...) call each.
  registry.add("p2.probe.bracket", [](fg::bench::Context& c) { probe_model(c, "bracket.stp"); });
  registry.add("p2.probe.assembly",
               [](fg::bench::Context& c) { probe_model(c, "assembly_nauo.stp"); });
  registry.add("c1.cusp", cusp);
  return fg::bench::run(registry, argc, argv);
}
```
<!-- context:end -->

## Connections
- [[dot-add()_2]] - `calls` [INFERRED]
- [[benchmain.cpp]] - `contains` [EXTRACTED]
- [[probe_model()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_304