---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 122"
location: "L1122"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_122
---

# .dfm()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::Impl::dfm` · in [[service.cpp]] · [apps/service/service.cpp:1122](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:1122)

```cpp
  // A question about making the part (fieldgeom/api/checks.h).
  std::string dfm(const std::shared_ptr<Model>& m, const Request& q) {
    const JsonValue in = body_of(q);
    api::DfmRequest asked;
    const JsonValue* check = in.get("check");
    if (check == nullptr || check->type != JsonValue::Type::String ||
        !api::dfm_check(check->text, asked.check)) {
      throw Refused(400, "check is not walls, corners, reach or clearance");
    }
    if (in.get("under") != nullptr) asked.under = number(in.get("under"), "under");
    if (in.get("tool_radius") != nullptr) {
      asked.tool_radius = number(in.get("tool_radius"), "tool_radius");
    }
    if (in.get("spacing") != nullptr) asked.spacing = number(in.get("spacing"), "spacing");
    if (in.get("tolerance") != nullptr) {
      asked.clearance.tolerance = number(in.get("tolerance"), "tolerance");
    }
    if (in.get("way") != nullptr) {
      asked.way = vec(in.get("way"), "way");
      if (!(norm(asked.way) > 0.0)) throw Refused(400, "way has no length");
    }
    if (in.get("other") != nullptr) {
      // Another open model: the second body of a clearance, or what stands in a tool's way.
      const double id = number(in.get("other"), "other");
      std::shared_ptr<Model> other;
      {
        const std::lock_guard<std::mutex> lock(mutex);
        const auto it = models.find(static_cast<std::uint64_t>(std::max(0.0, id)));
        if (it == models.end()) throw Refused(404, "there is no such other model");
        other = it->second;
      }
      asked.other = other->solid();
    }
    std::shared_ptr<Work> work = begin(m, "dfm");
    work->dfm = engine->dfm(work->scene, std::move(asked));
    return add(std::move(work));
  }
```
<!-- context:end -->

## Connections
- [[dot-Refused()]] - `calls` [EXTRACTED]
- [[dot-add()_22]] - `calls` [EXTRACTED]
- [[dot-begin()_1]] - `calls` [EXTRACTED]
- [[dot-find()_9]] - `calls` [EXTRACTED]
- [[dot-routes()]] - `calls` [EXTRACTED]
- [[JsonValue]] - `references` [INFERRED]
- [[Model_2]] - `references` [EXTRACTED]
- [[Request]] - `references` [EXTRACTED]
- [[body_of()]] - `calls` [EXTRACTED]
- [[impl_]] - `method` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]
- [[number()_2]] - `calls` [EXTRACTED]
- [[shared_ptr_2]] - `references` [EXTRACTED]
- [[string_10]] - `references` [EXTRACTED]
- [[vec()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_122