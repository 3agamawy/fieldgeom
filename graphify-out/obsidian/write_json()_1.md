---
source_file: "apps/fg/probe.cpp"
type: "code"
community: "Expected Shell Data"
location: "L166"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Shell_Data
---

# write_json()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[probe.cpp]] · [apps/fg/probe.cpp:166](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/probe.cpp:166)

```cpp
void write_json(const api::Scene& scene, const Vec3& p, const eval::Sample& s,
                const std::optional<query::Closest>& closest, JsonWriter& w) {
  const Named n = name(scene, s);
  w.begin_object();
  w.key("point");
  vector(w, p);
  w.key("value").number(s.value);
  w.key("error_bound").number(s.error_bound);
  w.key("status").text(eval::to_string(s.status));
  w.key("side").text(side_of(s));
  w.key("gradient");
  vector(w, s.gradient);
  if (n.part != nullptr) {
    w.key("part").text(n.part->name);
    w.key("part_index").count(n.info.part);
    w.key("solid").count(n.info.solid);
    w.key("occurrence").text(n.occurrence);
  }
  if (n.face != nullptr) {
    w.key("face").begin_object(true);
    w.key("index").count(n.info.face);
    w.key("entity").count(n.face->source.entity_id);
    w.key("type").text(n.face->source.entity_type);
    w.key("surface").text(n.surface);
    w.key("name").text(n.face->name);
    w.end_object();
  }
  if (n.node != nullptr) {
    w.key("node").begin_object(true);
    w.key("id").count(n.node->id.v);
    w.key("kind").text(graph::kind_name(n.node->kind));
    w.key("name").text(n.node->name);
    w.key("face").count(s.patch.face);
    w.end_object();
  }
  if (n.feature != nullptr) {
    w.key("feature").begin_object(true);
    w.key("id").count(n.feature->id.v);
    w.key("name").text(n.feature->name);
    w.key("kind").text(n.feature->kind);
    w.key("role").text(n.owner.role);  // empty: under the feature's maker, without a name
    w.key("number").count(n.owner.number);
    w.end_object();
  }
  if (closest && closest->found) {
    w.key("closest");
    vector(w, closest->point);
  }
  w.end_object();
}
```
<!-- context:end -->

## Connections
- [[Closest]] - `references` [EXTRACTED]
- [[JsonWriter]] - `references` [EXTRACTED]
- [[Sample_10]] - `references` [EXTRACTED]
- [[Scene_12]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[name()_1]] - `calls` [EXTRACTED]
- [[optional]] - `references` [EXTRACTED]
- [[probe()_1]] - `calls` [EXTRACTED]
- [[probe.cpp]] - `contains` [EXTRACTED]
- [[side_of()]] - `calls` [EXTRACTED]
- [[vector()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Shell_Data