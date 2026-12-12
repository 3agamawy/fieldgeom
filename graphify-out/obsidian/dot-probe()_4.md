---
source_file: "tests/service_test.cpp"
type: "code"
community: "Community 43"
location: "L810"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_43
---

# .probe()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service_test.cpp]] · [tests/service_test.cpp:810](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:810)

```cpp
  // The service's answers at these points.
  std::vector<JsonValue> probe(const std::string& model, const std::vector<Vec3>& points) {
    fg::JsonWriter w;
    w.begin_object().key("points").begin_array();
    for (const Vec3& p : points) w.begin_array(true).exact(p.x).exact(p.y).exact(p.z).end_array();
    w.end_array().end_object();
    return parse(post("/models/" + model + "/probe", w.take())).get("points")->items;
  }
```
<!-- context:end -->

## Connections
- [[dot-post()]] - `calls` [EXTRACTED]
- [[JsonValue]] - `references` [EXTRACTED]
- [[JsonWriter]] - `references` [INFERRED]
- [[ServiceDocumentTest]] - `method` [EXTRACTED]
- [[TEST_F()]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[parse()]] - `calls` [EXTRACTED]
- [[string_116]] - `references` [EXTRACTED]
- [[vector_134]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_43