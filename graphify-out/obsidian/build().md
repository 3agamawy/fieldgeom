---
source_file: "src/boundary/table.cpp"
type: "code"
community: "Community 114"
location: "L878"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_114
---

# build()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[table.cpp]] · [src/boundary/table.cpp:878](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/table.cpp:878)

```cpp
Table build(const compile::Program& design) {
  const auto start = std::chrono::steady_clock::now();
  Table out;
  try {
    Builder(design).run(out);
  } catch (const Refused& r) {
    out = Table{};
    out.why = r.why;
  }
  out.seconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-Builder()_2]] - `calls` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[Table]] - `references` [EXTRACTED]
- [[table.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_114