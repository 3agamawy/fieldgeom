---
source_file: "tools/check_shape_schema.py"
type: "code"
community: "Community 109"
location: "L29"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_109
---

# strict_json()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[check_shape_schema.py]] · [tools/check_shape_schema.py:29](vscode://file/C:/Users/3agamawy/fieldgeom/tools/check_shape_schema.py:29)

```python
def strict_json(text):
    """The text as JSON, as strictly as the engine reads it: no NaN, no number outside float64, no
    name twice in one object."""

    def constant(name):
        raise NotJson(name + " is not JSON")

    def number(text_of):
        value = float(text_of)
        if not math.isfinite(value):
            raise NotJson(text_of + " is outside what a float64 holds")
        return value

    def members(pairs):
        out = {}
        for name, value in pairs:
            if name in out:
                raise NotJson('the name "' + name + '" is used twice in one object')
            out[name] = value
        return out

    try:
        return json.loads(text, parse_constant=constant, parse_float=number, object_pairs_hook=members)
    except NotJson:
        raise
    except ValueError as e:
        raise NotJson(str(e)) from None
```
<!-- context:end -->

## Connections
- [[dot-e()]] - `indirect_call` [INFERRED]
- [[Json]] - `calls` [EXTRACTED]
- [[NotJson]] - `calls` [EXTRACTED]
- [[The text as JSON, as strictly as the engine reads it no NaN, no number outside…]] - `rationale_for` [EXTRACTED]
- [[check_shape_schema.py]] - `contains` [EXTRACTED]
- [[check_text()]] - `calls` [EXTRACTED]
- [[constant()]] - `indirect_call` [INFERRED]
- [[main()]] - `calls` [EXTRACTED]
- [[members()]] - `indirect_call` [INFERRED]
- [[number()]] - `indirect_call` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_109