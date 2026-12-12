---
source_file: "src/api/checks.cpp"
type: "code"
community: "Community 390"
location: "L56"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_390
---

# write_json()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[apichecks.cpp]] · [src/api/checks.cpp:56](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/checks.cpp:56)

```cpp
void write_json(const query::Curvature& c, JsonWriter& w) {
  w.begin_object();
  w.key("found").flag(c.found);
  w.key("by").text(query::to_string(c.by));
  w.key("why").text(c.why);
  if (c.found) {
    w.key("k1").number(c.k1);
    w.key("k2").number(c.k2);
    // A radius where the surface bends, none where it is straight. Above 0: the centre is on
    // the side of the material.
    w.key("r1");
    if (c.k1 != 0.0) {
      w.number(query::Curvature::radius(c.k1));
    } else {
      w.null();
    }
    w.key("r2");
    if (c.k2 != 0.0) {
      w.number(query::Curvature::radius(c.k2));
    } else {
      w.null();
    }
    w.key("d1");
    put(w, c.d1);
    w.key("d2");
    put(w, c.d2);
    w.key("normal");
    put(w, c.normal);
    w.key("point");
    put(w, c.point);
    w.key("face").text(to_text(c.patch));
    w.key("off").number(c.off);
    w.key("status").text(status_name(c.status));
  }
  w.key("evaluations").count(c.evaluations);
  w.end_object();
}
```
<!-- context:end -->

## Connections
- [[DfmReport]] - `references` [EXTRACTED]
- [[JsonWriter]] - `references` [EXTRACTED]
- [[ScanReport]] - `references` [EXTRACTED]
- [[apichecks.cpp]] - `contains` [EXTRACTED]
- [[curvature()]] - `references` [EXTRACTED]
- [[put()_6]] - `calls` [EXTRACTED]
- [[put_index()]] - `calls` [EXTRACTED]
- [[status_name()]] - `calls` [EXTRACTED]
- [[to_string()_7]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_390