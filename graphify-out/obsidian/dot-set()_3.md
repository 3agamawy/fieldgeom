---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 122"
location: "L767"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_122
---

# .set()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::Impl::set` · in [[service.cpp]] · [apps/service/service.cpp:767](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:767)

```cpp
  // A design: other values for its named parameters, in place.
  std::string set(Model& m, const Request& q) {
    const std::shared_ptr<api::Document> doc = m.doc();
    const JsonValue in = body_of(q);
    const JsonValue* sizes = in.get("sizes");
    if (sizes == nullptr || sizes->type != JsonValue::Type::Object || sizes->members.empty()) {
      throw Refused(400, "sizes is not an object of parameter names and numbers");
    }
    std::vector<api::NewSize> list;
    for (const JsonMember& member : sizes->members) {
      list.push_back({member.first, number(&member.second, member.first.c_str())});
    }
    const std::shared_ptr<const api::Scene> before = doc->scene();
    const auto start = std::chrono::steady_clock::now();
    std::string why;
    if (!doc->set(list, why)) throw Refused(409, why);
    return stepped(m, before, start);
  }
```
<!-- context:end -->

## Connections
- [[dot-Refused()]] - `calls` [EXTRACTED]
- [[dot-stepped()]] - `calls` [EXTRACTED]
- [[Document]] - `references` [INFERRED]
- [[JsonValue]] - `references` [INFERRED]
- [[Model_2]] - `references` [EXTRACTED]
- [[Request]] - `references` [EXTRACTED]
- [[body_of()]] - `calls` [EXTRACTED]
- [[impl_]] - `method` [EXTRACTED]
- [[number()_2]] - `calls` [EXTRACTED]
- [[string_10]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_122