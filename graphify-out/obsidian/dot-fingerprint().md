---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 122"
location: "L880"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_122
---

# .fingerprint()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::Impl::fingerprint` · in [[service.cpp]] · [apps/service/service.cpp:880](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:880)

```cpp
  // The lines `fg fingerprint --check` prints for the model: its code, and whether the code
  // holds when the part is moved and turned.
  static std::string fingerprint(Model& m) {
    const std::shared_ptr<api::Document> doc = m.doc();
    const api::Document::Now now = doc->now();
    if (now.scene->program == nullptr && now.scene->solids.empty()) {
      throw Refused(409, "the model has no solid: there is nothing to give a code");
    }
    std::string lines;
    const int code = cli::fingerprint_lines(*now.scene, false, true, lines);
    JsonWriter w;
    w.begin_object();
    w.key("state").count(now.state);
    w.key("lines").text(lines);
    w.key("holds").flag(code != 1);
    w.key("complete").flag(code == 0);
    // The code of an import is that of the solid as it was read: edits made here are not in it.
    w.key("edits_left_out").flag(!doc->design() && doc->at() != 0);
    w.end_object();
    return w.take();
  }
```
<!-- context:end -->

## Connections
- [[dot-Refused()]] - `calls` [EXTRACTED]
- [[dot-routes()]] - `calls` [EXTRACTED]
- [[Document]] - `references` [INFERRED]
- [[JsonWriter]] - `references` [INFERRED]
- [[Model_2]] - `references` [EXTRACTED]
- [[impl_]] - `method` [EXTRACTED]
- [[string_10]] - `references` [EXTRACTED]
- [[view_json()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_122