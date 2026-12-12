---
source_file: "src/mesh/export.cpp"
type: "code"
community: "Community 328"
location: "L622"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_328
---

# records_text()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[export.cpp]] · [src/mesh/export.cpp:622](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/export.cpp:622)

```cpp
std::string records_text(const ExportMesh& mesh) {
  static const char kDigits[] = "0123456789abcdef";
  std::string out;
  out.reserve(mesh.records.size() * 17);
  for (const PatchId& p : mesh.records) {
    for (int shift = 60; shift >= 0; shift -= 4) out.push_back(kDigits[(p.bits >> shift) & 15]);
    out.push_back('\n');
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[ExportMesh]] - `references` [EXTRACTED]
- [[export.cpp]] - `contains` [EXTRACTED]
- [[string_94]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_328