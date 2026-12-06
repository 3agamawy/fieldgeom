---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Expected Geometry Data"
location: "L1131"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Geometry_Data
---

# single()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1131](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1131)

```python
# ----------------------------------------------------------------------------- single-part files
def single(out, fname, group, solids, u=None, ap='AP214', indirect=False, genus=0, check=True,
           diags=(), measured=-1.0, exact_codes=True, extra=None, text_edit=None, parts=True,
           uncertainty=1e-6, expected=None):
    u = u or Units()
    if check:
        for s, g in zip(solids, genus if isinstance(genus, (list, tuple)) else [genus]):
            check_solid(s, g)
    w = Writer(fname[:-4], ap)
    shape = Shape(w, fname[:-4], u, solids, indirect, uncertainty)
    more = extra(w, shape) if extra else None
    shape.close()
    text = w.text()
    instances = len(w.items)
    if text_edit:
        text, instances = text_edit(w, text)
    d = diags(w, shape, more) if callable(diags) else list(diags)
    xparts = [shape.expected_part(measured)] if parts else []
    if expected:
        xparts = expected(w, shape, more)
    out.file(fname, group, text, instances, xparts, [], d, exact_codes)
    return w, shape
```
<!-- context:end -->

## Connections
- [[dot-close()_1]] - `calls` [INFERRED]
- [[dot-expected_part()]] - `calls` [INFERRED]
- [[dot-text()_2]] - `calls` [INFERRED]
- [[Shape_2]] - `calls` [EXTRACTED]
- [[Units_1]] - `calls` [EXTRACTED]
- [[Writer]] - `calls` [EXTRACTED]
- [[check_solid()]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[write_parts()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Geometry_Data