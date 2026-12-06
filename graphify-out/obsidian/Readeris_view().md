---
source_file: "src/step/reader.cpp"
type: "code"
community: "Exchange-File Records"
location: "L244"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# Reader::is_view()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::is_view` · in [[reader.cpp]] · [src/step/reader.cpp:244](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader.cpp:244)

```cpp
bool Reader::is_view(Inst i) const {
  if (role(i) != Role::Ignored) return false;  // something in it is reported: not a plain view
  for (const Record& r : file_.records_of(file_.instances[i])) {
    std::string_view l;
    if (schema_.classify(file_.type_name(r), &l) == Role::Ignored &&
        (l == "annotation" || l == "presentation")) {
      return true;
    }
  }
  return false;
}
```
<!-- context:end -->

## Connections
- [[dot-classify()_1]] - `calls` [INFERRED]
- [[dot-records_of()]] - `calls` [INFERRED]
- [[dot-role()]] - `calls` [EXTRACTED]
- [[dot-type_name()]] - `calls` [INFERRED]
- [[Inst_1]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[reader.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Records