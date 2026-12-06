---
source_file: "src/step/reader.cpp"
type: "code"
community: "Exchange-File Records"
location: "L133"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# Reader::is()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::is` · in [[reader.cpp]] · [src/step/reader.cpp:133](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader.cpp:133)

```cpp
bool Reader::is(Inst i, Ent e) const {
  for (const Record& r : file_.records_of(file_.instances[i])) {
    const Ent t = ent(r);
    if (t != Ent::None && schema_.is_a(t, e)) return true;
  }
  return false;
}
```
<!-- context:end -->

## Connections
- [[dot-ent()]] - `calls` [EXTRACTED]
- [[dot-is_a()]] - `calls` [INFERRED]
- [[dot-records_of()]] - `calls` [INFERRED]
- [[Ent]] - `references` [EXTRACTED]
- [[Inst_1]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[reader.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Records