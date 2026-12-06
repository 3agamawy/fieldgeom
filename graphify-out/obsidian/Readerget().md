---
source_file: "src/step/reader.cpp"
type: "code"
community: "Exchange-File Records"
location: "L145"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# Reader::get()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::get` · in [[reader.cpp]] · [src/step/reader.cpp:145](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader.cpp:145)

```cpp
const Value* Reader::get(Inst i, Attr a) const {
  const Instance& in = file_.instances[i];
  const auto records = file_.records_of(in);
  if (!in.complex) {
    if (records.empty()) return nullptr;
    const Ent t = ent(records[0]);
    if (t == Ent::None) return nullptr;
    const int off = schema_.offset(t, a.owner);
    if (off < 0) return nullptr;
    const auto params = file_.params(records[0]);
    const std::size_t pos = static_cast<std::size_t>(off) + a.index;
    return pos < params.size() ? &params[pos] : nullptr;
  }
  for (const Record& r : records) {
    if (ent(r) != a.owner) continue;
    const auto params = file_.params(r);
    return a.index < params.size() ? &params[a.index] : nullptr;
  }
  return nullptr;
}
```
<!-- context:end -->

## Connections
- [[dot-ent()]] - `calls` [EXTRACTED]
- [[dot-offset()]] - `calls` [INFERRED]
- [[dot-params()_1]] - `calls` [INFERRED]
- [[dot-records_of()]] - `calls` [INFERRED]
- [[Attr]] - `references` [EXTRACTED]
- [[Inst_1]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[Value]] - `references` [EXTRACTED]
- [[reader.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Records