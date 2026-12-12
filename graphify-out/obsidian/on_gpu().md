---
source_file: "bench/design_speed.cpp"
type: "code"
community: "Community 69"
location: "L294"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_69
---

# on_gpu()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[design_speed.cpp]] · [bench/design_speed.cpp:294](vscode://file/C:/Users/3agamawy/fieldgeom/bench/design_speed.cpp:294)

```cpp
std::unique_ptr<fg::gpu::BrickEngine> on_gpu(const fg::boundary::Table& table, std::string& why) {
  if (table.solid == nullptr) {
    why = table.why;
    return nullptr;
  }
  const auto tables = fg::brep::brick_tables(*table.solid, fg::brep::motion_options());
  double built = 0.0;
  return tables != nullptr ? fg::gpu::BrickEngine::build(*tables, built, why) : nullptr;
}
```
<!-- context:end -->

## Connections
- [[BrickEngine]] - `references` [EXTRACTED]
- [[Table]] - `references` [EXTRACTED]
- [[design_speed.cpp]] - `contains` [EXTRACTED]
- [[load()_3]] - `calls` [EXTRACTED]
- [[string_129]] - `references` [EXTRACTED]
- [[unique_ptr_23]] - `references` [EXTRACTED]
- [[versions()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_69