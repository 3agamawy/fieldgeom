---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 122"
location: "L729"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_122
---

# .document()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::Impl::document` · in [[service.cpp]] · [apps/service/service.cpp:729](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:729)

```cpp
  // ------------------------------------------------------------------ the document
  // What the model is as a design, and where its history stands: the answer of `fg features
  // --json` for the scene the document is on, with the row of steps round it.
  static std::string document(Model& m) {
    const std::shared_ptr<api::Document> doc = m.doc();
    const api::Document::Now now = doc->now();
    JsonWriter w;
    w.begin_object();
    w.key("state").count(now.state);
    w.key("at").count(doc->at());
    w.key("size").count(doc->size());
    w.key("design").flag(doc->design());
    w.key("labels").begin_array();
    for (std::size_t i = 0; i < doc->size(); ++i) w.text(doc->label(i));
    w.end_array();
    w.end_object();
    std::string features;
    cli::features_json(now.scene, doc, features);
    return "{\"history\":" + w.take() + ",\"features\":" + features + "}";
  }
```
<!-- context:end -->

## Connections
- [[dot-routes()]] - `calls` [EXTRACTED]
- [[Document]] - `references` [INFERRED]
- [[JsonWriter]] - `references` [INFERRED]
- [[Model_2]] - `references` [EXTRACTED]
- [[impl_]] - `method` [EXTRACTED]
- [[string_10]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_122