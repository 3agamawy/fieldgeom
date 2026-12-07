---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Expected Geometry Data"
location: "L1068"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Geometry_Data
---

# write_spline()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1068](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1068)

```python
def write_spline(w, data, k, degree=None, weights=None, knots=None, points=True):
    """Writes a B-spline curve. The keywords replace what the curve really has, for files that
    state a curve wrongly."""
    p, pts, wts, kn = data
    p = p if degree is None else degree
    wts = wts if weights is None else weights
    kn = kn if knots is None else knots
    refs = '(%s)' % ','.join('#%d' % w.point(q, k) for q in pts) if points else '$'
    uniq, mult = [], []
    for x in kn:
        if uniq and uniq[-1] == x:
            mult[-1] += 1
        else:
            uniq.append(x)
            mult.append(1)
    with_knots = "(%s),(%s),.UNSPECIFIED." % (','.join(str(m) for m in mult),
                                              ','.join(real(x) for x in uniq))
    if wts is None:
        return w.add("B_SPLINE_CURVE_WITH_KNOTS('',%d,%s,.UNSPECIFIED.,.F.,.F.,%s)" %
                     (p, refs, with_knots))
    return w.add("(BOUNDED_CURVE()B_SPLINE_CURVE(%d,%s,.UNSPECIFIED.,.F.,.F.)"
                 "B_SPLINE_CURVE_WITH_KNOTS(%s)CURVE()GEOMETRIC_REPRESENTATION_ITEM()"
                 "RATIONAL_B_SPLINE_CURVE((%s))REPRESENTATION_ITEM(''))" %
                 (p, refs, with_knots, ','.join(real(x) for x in wts)))
```
<!-- context:end -->

## Connections
- [[Writes a B-spline curve. The keywords replace what the curve really has, for…]] - `rationale_for` [EXTRACTED]
- [[emit_solid()]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[real()]] - `calls` [EXTRACTED]
- [[write_parts()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Geometry_Data