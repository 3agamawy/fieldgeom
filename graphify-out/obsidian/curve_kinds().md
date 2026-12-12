---
source_file: "src/io/report.cpp"
type: "code"
community: "Community 50"
location: "L362"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_50
---

# curve_kinds()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[report.cpp]] · [src/io/report.cpp:362](vscode://file/C:/Users/3agamawy/fieldgeom/src/io/report.cpp:362)

```cpp
template <typename Count>
std::string curve_kinds(const Count* counts) {
  std::string out;
  for (const brep::CurveKind kind : brep::kCurveKindOrder) {
    const Count n = counts[static_cast<int>(kind)];
    if (n == 0) continue;
    if (!out.empty()) out += ", ";
    out += std::to_string(n) + " " + brep::to_string(kind);
  }
  return out.empty() ? "none" : out;
}
```
<!-- context:end -->

## Connections
- [[report.cpp]] - `contains` [EXTRACTED]
- [[report_text()]] - `calls` [EXTRACTED]
- [[string_126]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_50