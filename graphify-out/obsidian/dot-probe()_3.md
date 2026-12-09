---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 32"
location: "L452"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_32
---

# .probe()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::Impl::probe` · in [[service.cpp]] · [apps/service/service.cpp:452](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:452)

```cpp
  std::string probe(Model& m, const Request& q) {
    const std::shared_ptr<const api::Scene> scene = m.solid();
    const JsonValue in = body_of(q);
    const JsonValue* list = in.get("points");
    if (list == nullptr || list->type != JsonValue::Type::Array || list->items.empty() ||
        list->items.size() > kMostProbes) {
      throw Refused(400, "points is not a list of 1 to 100000 points");
    }
    std::vector<Vec3> points;
    for (const JsonValue& p : list->items) points.push_back(vec(&p, "a point"));
    const auto job = engine->evaluate(scene, points);
    if (job->wait() != api::JobState::Succeeded) throw Refused(500, job->failure());
    std::optional<query::Closest> closest;
    if (points.size() == 1) closest = query::closest_point(*scene->field(), points[0]);
    JsonWriter w;
    w.begin_object();
    w.key("points").begin_array();
    for (std::size_t i = 0; i < points.size(); ++i) {
      cli::sample_json(*scene, points[i], job->samples()[i], closest, w);
    }
    w.end_array();
    w.end_object();
    return w.take();
  }
```
<!-- context:end -->

## Connections
- [[dot-Refused()]] - `calls` [EXTRACTED]
- [[dot-field()_1]] - `calls` [INFERRED]
- [[dot-routes()]] - `calls` [EXTRACTED]
- [[JsonValue]] - `references` [INFERRED]
- [[JsonWriter]] - `references` [INFERRED]
- [[Model_2]] - `references` [EXTRACTED]
- [[Request_1]] - `references` [EXTRACTED]
- [[body_of()]] - `calls` [EXTRACTED]
- [[impl__1]] - `method` [EXTRACTED]
- [[string_64]] - `references` [EXTRACTED]
- [[vec()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_32