---
source_file: "src/graph/shape.cpp"
type: "code"
community: "STEP Attribute Names"
location: "L417"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# .datum()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape.cpp]] · [src/graph/shape.cpp:417](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/shape.cpp:417)

```cpp
  void datum(const JsonValue& item, std::vector<Datum>& datums) {
    if (item.type != Type::Object) {
      fail("shape.value", item.line, "a datum must be an object");
      return;
    }
    known(item, "a datum", {"id", "kind", "name", "args"});
    Datum d;
    const JsonValue* at = member(item, "a datum", "id", Type::Number, true);
    if (at == nullptr || !id(*at, "the \"id\" of a datum", d.id.v)) {
      return;
    }
    const std::string who = "datum #" + std::to_string(d.id.v);
    if (!datums.empty() && d.id.v <= datums.back().id.v) {
      fail("shape.ids", at->line,
           who + " comes after #" + std::to_string(datums.back().id.v) +
               ": datums are listed by increasing id, each id once");
      return;
    }
    bool good = false;
    if (const JsonValue* kind = member(item, who, "kind", Type::String, true)) {
      for (const DatumKind k :
           {DatumKind::Point, DatumKind::Axis, DatumKind::Plane, DatumKind::Frame}) {
        if (datum_name(k) == kind->text) {
          d.kind = k;
          good = true;
        }
      }
      if (!good) {
        fail("shape.kind", kind->line,
             who + " is of kind \"" + kind->text +
                 "\", which is no kind of datum (the kinds: point, axis, plane, frame)");
      }
    }
    if (const JsonValue* name = member(item, who, "name", Type::String, false)) {
      d.name = name->text;
    }
    if (const JsonValue* args = member(item, who, "args", Type::Array, true)) {
      good = scalars(*args, who, d.args) && good;
    } else {
      good = false;
    }
    if (good) {
      datums.push_back(std::move(d));
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-fail()_1]] - `calls` [EXTRACTED]
- [[dot-known()]] - `calls` [EXTRACTED]
- [[dot-member()]] - `calls` [EXTRACTED]
- [[dot-read()]] - `calls` [EXTRACTED]
- [[dot-scalars()]] - `calls` [EXTRACTED]
- [[Datum]] - `references` [EXTRACTED]
- [[JsonValue]] - `references` [EXTRACTED]
- [[Reader_1]] - `method` [EXTRACTED]
- [[datum_name()]] - `calls` [INFERRED]
- [[vector_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names