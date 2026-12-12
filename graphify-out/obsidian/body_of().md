---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 122"
location: "L86"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_122
---

# body_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service.cpp]] · [apps/service/service.cpp:86](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:86)

```cpp
JsonValue body_of(const Request& q) {
  JsonValue v;
  JsonError e;
  if (!parse_json(q.body, v, e)) throw Refused(400, "the request is not JSON: " + e.message);
  if (v.type != JsonValue::Type::Object) throw Refused(400, "the request is not a JSON object");
  return v;
}
```
<!-- context:end -->

## Connections
- [[dot-Refused()]] - `calls` [EXTRACTED]
- [[dot-curvature()]] - `calls` [EXTRACTED]
- [[dot-dfm()_1]] - `calls` [EXTRACTED]
- [[dot-direct()]] - `calls` [EXTRACTED]
- [[dot-edit()_2]] - `calls` [EXTRACTED]
- [[dot-pick()]] - `calls` [EXTRACTED]
- [[dot-probe()_5]] - `calls` [EXTRACTED]
- [[dot-set()_3]] - `calls` [EXTRACTED]
- [[dot-slice()]] - `calls` [EXTRACTED]
- [[dot-surface()_6]] - `calls` [EXTRACTED]
- [[dot-witnesses()_1]] - `calls` [EXTRACTED]
- [[JsonValue]] - `references` [EXTRACTED]
- [[Request]] - `references` [EXTRACTED]
- [[parse_json()]] - `calls` [INFERRED]
- [[service.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_122