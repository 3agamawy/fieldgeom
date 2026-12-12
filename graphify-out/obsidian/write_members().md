---
source_file: "src/feature/recognise.cpp"
type: "code"
community: "Community 306"
location: "L640"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_306
---

# write_members()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[recognise.cpp]] · [src/feature/recognise.cpp:640](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/recognise.cpp:640)

```cpp
void write_members(const RoundFeature& f, JsonWriter& w) {
  w.key("kind").text(round_kind_name(f.kind));
  w.key("state").text(recognition_name(f.state));
  w.key("reason").text(f.reason);
  w.key("material").flag(f.material);
  w.key("through").flag(f.through);
  w.key("from");
  put(w, f.from);
  w.key("to");
  put(w, f.to);
  w.key("radius").number(f.radius);
  w.key("radius_to").number(f.radius_to);
  w.key("end_from").text(round_end_name(f.end_from));
  w.key("end_to").text(round_end_name(f.end_to));
  w.key("round").number(f.round);
  w.key("faces");
  put(w, f.faces);
  w.key("faces_from");
  put(w, f.faces_from);
  w.key("faces_to");
  put(w, f.faces_to);
  w.key("of");
  if (f.of == kNoFeature) {
    w.null();
  } else {
    w.count(f.of);
  }
}
```
<!-- context:end -->

## Connections
- [[JsonWriter]] - `references` [EXTRACTED]
- [[RoundFeature]] - `references` [EXTRACTED]
- [[put()_5]] - `calls` [EXTRACTED]
- [[recognise.cpp]] - `contains` [EXTRACTED]
- [[recognition_name()]] - `calls` [EXTRACTED]
- [[round_end_name()]] - `calls` [EXTRACTED]
- [[round_kind_name()]] - `calls` [EXTRACTED]
- [[write_json()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_306