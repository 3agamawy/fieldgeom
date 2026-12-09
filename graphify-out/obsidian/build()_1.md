---
source_file: "src/boundary/table.cpp"
type: "code"
community: "Community 360"
location: "L1002"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_360
---

# build()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[table.cpp]] · [src/boundary/table.cpp:1002](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/table.cpp:1002)

```cpp
Table build(const compile::Program& design, unsigned threads, Memory* memory) {
  const auto start = std::chrono::steady_clock::now();
  Memory::Impl* const kept = memory != nullptr ? &memory->impl() : nullptr;
  std::unique_lock<std::mutex> turn;
  if (kept != nullptr) {
    turn = std::unique_lock<std::mutex>(kept->mutex);
    kept->meets.next();
    kept->cuts.next();
  }
  Table out;
  try {
    Builder(design, threads, kept).run(out);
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
- [[dot-Builder()]] - `calls` [EXTRACTED]
- [[dot-impl()]] - `calls` [INFERRED]
- [[Memory_6]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[Table]] - `references` [EXTRACTED]
- [[table.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_360