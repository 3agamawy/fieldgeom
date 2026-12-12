---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 122"
location: "L786"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_122
---

# .edit()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::Impl::edit` · in [[service.cpp]] · [apps/service/service.cpp:786](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:786)

```cpp
  // An import: a new size, a new place or the removal of one recognised round feature.
  std::string edit(Model& m, const Request& q) {
    const std::shared_ptr<api::Document> doc = m.doc();
    const JsonValue in = body_of(q);
    const auto whole = [&](const char* name) {
      const double v = number(in.get(name), name);
      if (v < 0.0 || v > 4e9 || v != std::floor(v)) {
        throw Refused(400, std::string(name) + " is not a number of the list");
      }
      return static_cast<std::uint32_t>(v);
    };
    const JsonValue* op = in.get("op");
    feature::RoundEdit asked;
    if (op != nullptr && op->type == JsonValue::Type::String && op->text == "resize") {
      asked.op = feature::EditOp::Resize;
      asked.radius = number(in.get("radius"), "radius");
    } else if (op != nullptr && op->type == JsonValue::Type::String && op->text == "move") {
      asked.op = feature::EditOp::Move;
      asked.by = vec(in.get("by"), "by");
    } else if (op != nullptr && op->type == JsonValue::Type::String && op->text == "remove") {
      asked.op = feature::EditOp::Remove;
    } else {
      throw Refused(400, "op is not resize, move or remove");
    }
    const std::uint32_t solid = whole("solid");
    const std::uint32_t index = whole("index");
    const std::shared_ptr<const api::Scene> before = doc->scene();
    const auto start = std::chrono::steady_clock::now();
    std::string why;
    if (!doc->edit(solid, index, asked, why)) throw Refused(409, why);
    return stepped(m, before, start);
  }
```
<!-- context:end -->

## Connections
- [[dot-Refused()]] - `calls` [EXTRACTED]
- [[dot-routes()]] - `calls` [EXTRACTED]
- [[dot-stepped()]] - `calls` [EXTRACTED]
- [[Document]] - `references` [INFERRED]
- [[JsonValue]] - `references` [INFERRED]
- [[Model_2]] - `references` [EXTRACTED]
- [[Request]] - `references` [EXTRACTED]
- [[body_of()]] - `calls` [EXTRACTED]
- [[impl_]] - `method` [EXTRACTED]
- [[number()_2]] - `calls` [EXTRACTED]
- [[string_10]] - `references` [EXTRACTED]
- [[vec()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_122