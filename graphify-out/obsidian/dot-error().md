---
source_file: "src/compile/compile.cpp"
type: "code"
community: "Fixture Part Writers"
location: "L218"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Part_Writers
---

# .error()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[compile.cpp]] · [src/compile/compile.cpp:218](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/compile.cpp:218)

```cpp
  void error(const Node& n, std::string_view code, std::string message, std::string effect) {
    Diagnostic d;
    d.severity = Severity::Error;
    d.code = std::string(code);
    d.entity_id = n.id.v;
    d.entity_type = std::string(graph::kind_name(n.kind));
    d.message = std::move(message);
    d.effect = std::move(effect);
    diagnostics_.push_back(std::move(d));
  }
```
<!-- context:end -->

## Connections
- [[dot-face_set()]] - `calls` [EXTRACTED]
- [[dot-primitive()]] - `calls` [EXTRACTED]
- [[dot-sizes()]] - `calls` [EXTRACTED]
- [[dot-transform_of()]] - `calls` [EXTRACTED]
- [[Lowering]] - `method` [EXTRACTED]
- [[Node_10]] - `references` [EXTRACTED]
- [[string_38]] - `references` [EXTRACTED]
- [[string_view_30]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Part_Writers