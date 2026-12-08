---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Diagnostics Test Helpers"
location: "L123"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
---

# spline_point()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:123](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:123)

```python
def spline_point(data, t):
    """De Boor's scheme. A parameter beyond the range continues from the curve's other end."""
    p, pts, wts, knots = data
    n = len(pts)
    lo, hi = knots[p], knots[n]
    if t > hi:
        t -= hi - lo
    elif t < lo:
        t += hi - lo
    t = min(max(t, lo), hi)
    k = p
    while k < n - 1 and knots[k + 1] <= t:
        k += 1
    while k > p and not knots[k + 1] > knots[k]:
        k -= 1
    w = [1.0 if wts is None else wts[k - p + j] for j in range(p + 1)]
    d = [mul(pts[k - p + j], w[j]) for j in range(p + 1)]
    for r in range(1, p + 1):
        for j in range(p, r - 1, -1):
            i = k - p + j
            span = knots[i + p - r + 1] - knots[i]
            a = (t - knots[i]) / span if span > 0.0 else 0.0
            d[j] = add(mul(d[j - 1], 1.0 - a), mul(d[j], a))
            w[j] = (1.0 - a) * w[j - 1] + a * w[j]
    return div(d[p], w[p])
```
<!-- context:end -->

## Connections
- [[De Boor's scheme. A parameter beyond the range continues from the curve's other…]] - `rationale_for` [EXTRACTED]
- [[add()_2]] - `calls` [EXTRACTED]
- [[curve_point()]] - `calls` [EXTRACTED]
- [[div()]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[mul()]] - `calls` [EXTRACTED]
- [[sphere_bands_solid()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Test_Helpers