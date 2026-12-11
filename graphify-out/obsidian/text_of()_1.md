---
source_file: "apps/fg/probe.cpp"
type: "code"
community: "Community 130"
location: "L43"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_130
---

# text_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[probe.cpp]] · [apps/fg/probe.cpp:43](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/probe.cpp:43)

```cpp
// The shortest text that reads back as the same number.
std::string text_of(double v) {
  if (std::isnan(v)) return "not a number";
  if (std::isinf(v)) return v > 0 ? "infinite" : "-infinite";
  if (v == 0.0) return "0";  // also for the zero that carries a minus sign
  char buffer[40];
  const auto end = std::to_chars(buffer, buffer + sizeof buffer, v).ptr;
  return std::string(buffer, end);
}
```
<!-- context:end -->

## Connections
- [[Vec3]] - `references` [EXTRACTED]
- [[probe.cpp]] - `contains` [EXTRACTED]
- [[string_15]] - `references` [EXTRACTED]
- [[text_of()_1]] - `calls` [EXTRACTED]
- [[write_text()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_130