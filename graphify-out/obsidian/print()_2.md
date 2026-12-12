---
source_file: "bench/surface_paths.cpp"
type: "code"
community: "Community 387"
location: "L315"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_387
---

# print()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface_paths.cpp]] · [bench/surface_paths.cpp:315](vscode://file/C:/Users/3agamawy/fieldgeom/bench/surface_paths.cpp:315)

```cpp
void print(const char* path, const Tally& t) {
  std::printf(
      "    %-9s open %llu, closed %llu, astray %llu, through %llu | shown as certain %llu "
      "(wrong %llu), not proven %llu, nothing claimed %llu\n",
      path, static_cast<unsigned long long>(t.open), static_cast<unsigned long long>(t.closed),
      static_cast<unsigned long long>(t.astray), static_cast<unsigned long long>(t.through),
      static_cast<unsigned long long>(t.shown), static_cast<unsigned long long>(t.shown_wrong),
      static_cast<unsigned long long>(t.not_proven), static_cast<unsigned long long>(t.no_claim));
}
```
<!-- context:end -->

## Connections
- [[Tally_1]] - `references` [EXTRACTED]
- [[surface_paths.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_387