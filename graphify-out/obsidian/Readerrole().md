---
source_file: "src/step/reader.cpp"
type: "code"
community: "Exchange-File Records"
location: "L220"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# Reader::role()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::role` · in [[reader.cpp]] · [src/step/reader.cpp:220](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader.cpp:220)

```cpp
Role Reader::role(Inst i, std::string_view* label) const {
  // For an instance with several type names the strongest statement wins: geometry that is not
  // read before a name that is not known, that before "ignored", that before "read".
  auto rank = [](Role r) {
    switch (r) {
      case Role::Deferred:
        return 4;
      case Role::Unsupported:
        return 3;
      case Role::Unknown:
        return 2;
      case Role::Ignored:
        return 1;
      default:
        return 0;
    }
  };
  Role best = Role::Known;
  std::string_view best_label;
  for (const Record& r : file_.records_of(file_.instances[i])) {
    std::string_view l;
    const Role here = schema_.classify(file_.type_name(r), &l);
    if (rank(here) > rank(best)) {
      best = here;
      best_label = l;
    }
  }
  if (label != nullptr) *label = best_label;
  return best;
}
```
<!-- context:end -->

## Connections
- [[dot-classify()_1]] - `calls` [INFERRED]
- [[dot-records_of()]] - `calls` [INFERRED]
- [[dot-type_name()]] - `calls` [INFERRED]
- [[Inst_1]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[Role]] - `references` [EXTRACTED]
- [[reader.cpp]] - `contains` [EXTRACTED]
- [[string_view_29]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Records