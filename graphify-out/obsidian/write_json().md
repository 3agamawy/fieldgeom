---
source_file: "src/feature/edit.cpp"
type: "code"
community: "Community 172"
location: "L476"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_172
---

# write_json()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[edit.cpp]] · [src/feature/edit.cpp:476](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/edit.cpp:476)

```cpp
void write_json(const RoundStatus& s, JsonWriter& w) {
  w.begin_object();
  w.key("state").text(edit_state_name(s.state));
  w.key("reason").text(s.reason);
  w.key("places").count(s.places);
  w.key("shown").count(s.shown);
  w.key("bound_only").count(s.bound_only);
  w.key("touched").begin_array(true);
  for (const PatchId& p : s.touched) w.text(to_text(p));
  w.end_array();
  w.end_object();
}
```
<!-- context:end -->

## Connections
- [[JsonWriter]] - `references` [EXTRACTED]
- [[RoundStatus]] - `references` [EXTRACTED]
- [[edit.cpp]] - `contains` [EXTRACTED]
- [[edit_state_name()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_172