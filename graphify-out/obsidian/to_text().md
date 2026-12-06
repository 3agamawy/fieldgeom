---
source_file: "src/step/part21.cpp"
type: "code"
community: "Exchange-File Records"
location: "L1289"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# to_text()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[part21.cpp]] · [src/step/part21.cpp:1289](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/part21.cpp:1289)

```cpp
std::string to_text(const ExchangeFile& file, const Value& value) {
  std::string out;
  append_value(file, value, out, 0);
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-params()_1]] - `calls` [INFERRED]
- [[dot-records_of()]] - `calls` [INFERRED]
- [[dot-type_name()]] - `calls` [INFERRED]
- [[ExchangeFile]] - `references` [EXTRACTED]
- [[Instance]] - `references` [EXTRACTED]
- [[Value]] - `references` [EXTRACTED]
- [[append_value()]] - `calls` [EXTRACTED]
- [[part21.cpp]] - `contains` [EXTRACTED]
- [[string_22]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Records