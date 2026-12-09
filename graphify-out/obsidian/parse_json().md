---
source_file: "src/core/json_value.cpp"
type: "code"
community: "Community 293"
location: "L426"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_293
---

# parse_json()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[json_value.cpp]] · [src/core/json_value.cpp:426](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/json_value.cpp:426)

```cpp
bool parse_json(std::string_view text, JsonValue& out, JsonError& error, const JsonLimits& limits) {
  error = JsonError{};
  Parser parser(text, limits, error);
  if (parser.document(out)) {
    return true;
  }
  out = JsonValue{};
  return false;
}
```
<!-- context:end -->

## Connections
- [[dot-document()]] - `calls` [EXTRACTED]
- [[H4 the JSON reader is our own, limited to 64 MiB and 64 levels of nesting]] - `rationale_for` [INFERRED]
- [[JsonError]] - `references` [EXTRACTED]
- [[JsonLimits]] - `references` [EXTRACTED]
- [[JsonValue]] - `references` [EXTRACTED]
- [[body_of()]] - `calls` [INFERRED]
- [[from_json()]] - `calls` [INFERRED]
- [[json_value.cpp]] - `contains` [EXTRACTED]
- [[simulate()_1]] - `calls` [INFERRED]
- [[string_view_23]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_293