---
source_file: "src/graph/feature.cpp"
type: "code"
community: "Fixture Part Writers"
location: "L132"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Part_Writers
---

# error()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[feature.cpp]] · [src/graph/feature.cpp:132](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/feature.cpp:132)

```cpp
Diagnostic error(std::string_view code, std::uint64_t id, std::string_view type,
                 std::string message) {
  Diagnostic d;
  d.severity = Severity::Error;
  d.code = std::string(code);
  d.entity_id = id;
  d.entity_type = std::string(type);
  d.message = std::move(message);
  d.effect = "The features are not accepted.";
  return d;
}
```
<!-- context:end -->

## Connections
- [[Diagnostic]] - `references` [EXTRACTED]
- [[feature.cpp]] - `contains` [EXTRACTED]
- [[string_125]] - `references` [EXTRACTED]
- [[string_view_33]] - `references` [EXTRACTED]
- [[uint64_t_64]] - `references` [EXTRACTED]
- [[validate()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Part_Writers