---
source_file: "src/io/report.cpp"
type: "code"
community: "Inspect Report Writer"
location: "L349"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Inspect_Report_Writer
---

# kinds()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[report.cpp]] · [src/io/report.cpp:349](vscode://file/C:/Users/3agamawy/fieldgeom/src/io/report.cpp:349)

```cpp
template <typename Count, typename Name>
std::string kinds(const Count* counts, int n, Name name) {
  std::string out;
  for (int k = 0; k < n; ++k) {
    if (counts[k] == 0) continue;
    if (!out.empty()) out += ", ";
    out += std::to_string(counts[k]) + " " + name(k);
  }
  return out.empty() ? "none" : out;
}
```
<!-- context:end -->

## Connections
- [[report.cpp]] - `contains` [EXTRACTED]
- [[report_text()]] - `calls` [EXTRACTED]
- [[string_21]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Inspect_Report_Writer