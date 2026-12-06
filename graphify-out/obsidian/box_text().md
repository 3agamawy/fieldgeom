---
source_file: "src/io/report.cpp"
type: "code"
community: "Inspect Report Writer"
location: "L337"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Inspect_Report_Writer
---

# box_text()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[report.cpp]] · [src/io/report.cpp:337](vscode://file/C:/Users/3agamawy/fieldgeom/src/io/report.cpp:337)

```cpp
std::string box_text(const brep::Extent& e) {
  if (!e.valid) return "none: there is nothing to measure";
  const Vec3 size = e.max - e.min;
  return "min " + point(e.min) + "  max " + point(e.max) + "  size " + num(size.x) + " x " +
         num(size.y) + " x " + num(size.z);
}
```
<!-- context:end -->

## Connections
- [[Extent]] - `references` [EXTRACTED]
- [[num()]] - `calls` [EXTRACTED]
- [[point()]] - `calls` [EXTRACTED]
- [[report.cpp]] - `contains` [EXTRACTED]
- [[report_text()]] - `calls` [EXTRACTED]
- [[string_13]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Inspect_Report_Writer