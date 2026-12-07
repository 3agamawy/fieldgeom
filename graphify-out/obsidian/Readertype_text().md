---
source_file: "src/step/reader.cpp"
type: "code"
community: "Exchange-File Records"
location: "L263"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# Reader::type_text()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::type_text` · in [[reader.cpp]] · [src/step/reader.cpp:263](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader.cpp:263)

```cpp
std::string Reader::type_text(Inst i) const {
  const auto records = file_.records_of(file_.instances[i]);
  if (records.size() == 1) return std::string(file_.type_name(records[0]));
  std::vector<std::string_view> names;
  for (const Record& r : records) names.push_back(file_.type_name(r));
  std::sort(names.begin(), names.end());
  std::string out;
  for (std::string_view n : names) {
    if (!out.empty()) out.push_back('+');
    out += n;
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-records_of()]] - `calls` [INFERRED]
- [[dot-type_name()]] - `calls` [INFERRED]
- [[Inst_1]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[reader.cpp]] - `contains` [EXTRACTED]
- [[string_43]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Records