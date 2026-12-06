---
source_file: "tools/gen_step_fixtures.py"
type: "rationale"
community: "Diagnostics Test Helpers"
location: "L124"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
---

# De Boor's scheme. A parameter beyond the range continues from the curve's other…

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[gen_step_fixtures.py|tools/gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:124-147](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:124)

```python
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
- [[spline_point()]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Diagnostics_Test_Helpers