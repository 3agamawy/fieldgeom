---
source_file: "src/api/document.cpp"
type: "code"
community: "Community 190"
location: "L233"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_190
---

# Document::write_round_features()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::Document::write_round_features` · in [[document.cpp]] · [src/api/document.cpp:233](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/document.cpp:233)

```cpp
void Document::write_round_features(JsonWriter& w) const {
  const std::vector<RoundEntry> list = round_features();
  const std::uint64_t now = state();
  std::uint32_t recognized = 0;
  std::uint32_t ambiguous = 0;
  std::uint32_t unsupported = 0;
  for (const RoundEntry& e : list) {
    recognized += e.feature.state == feature::Recognition::Recognized ? 1 : 0;
    ambiguous += e.feature.state == feature::Recognition::Ambiguous ? 1 : 0;
    unsupported += e.feature.state == feature::Recognition::Unsupported ? 1 : 0;
  }
  w.begin_object();
  w.key("state").count(now);
  w.key("recognized").count(recognized);
  w.key("ambiguous").count(ambiguous);
  w.key("unsupported").count(unsupported);
  w.key("features").begin_array();
  for (const RoundEntry& e : list) {
    w.begin_object();
    w.key("solid").count(e.solid);
    w.key("index").count(e.index);
    feature::write_members(e.feature, w);
    w.key("now").begin_object();
    w.key("state").text(feature::edit_state_name(e.status.state));
    w.key("reason").text(e.status.reason);
    w.key("edited").flag(e.edited);
    w.key("removed").flag(e.removed);
    w.key("radius").number(e.radius);
    w.key("shift").begin_array(true).number(e.shift.x).number(e.shift.y).number(e.shift.z);
    w.end_array();
    w.key("touched").begin_array(true);
    for (const PatchId& p : e.status.touched) w.text(to_text(p));
    w.end_array();
    w.end_object();
    w.end_object();
  }
  w.end_array();
  w.end_object();
}
```
<!-- context:end -->

## Connections
- [[dot-round_features()]] - `calls` [EXTRACTED]
- [[dot-state()]] - `calls` [EXTRACTED]
- [[Document]] - `method` [EXTRACTED]
- [[JsonWriter]] - `references` [EXTRACTED]
- [[document.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_190