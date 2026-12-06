---
source_file: "src/step/reader.cpp"
type: "code"
community: "Exchange-File Records"
location: "L285"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# Reader::diag()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::diag` · in [[reader.cpp]] · [src/step/reader.cpp:285](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader.cpp:285)

```cpp
void Reader::diag(Severity s, std::string_view code, Inst i, std::string message,
                  std::string effect) {
  Diagnostic d;
  d.severity = s;
  d.code = std::string(code);
  d.entity_id = id(i);
  d.entity_type = type_text(i);
  d.line = file_.instances[i].line;
  d.message = std::move(message);
  d.effect = std::move(effect);
  diags_.add(std::move(d));
}
```
<!-- context:end -->

## Connections
- [[dot-type_text()]] - `calls` [EXTRACTED]
- [[Diagnostics]] - `references` [INFERRED]
- [[Inst_1]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[Severity]] - `references` [EXTRACTED]
- [[reader.cpp]] - `contains` [EXTRACTED]
- [[string_20]] - `references` [EXTRACTED]
- [[string_view_12]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Records