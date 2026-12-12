---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Community 199"
location: "L1074"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_199
---

# real()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1074](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1074)

```python
# -------------------------------------------------------------------------------- STEP writing
def real(x):
    """A number as the exchange format writes a REAL: digits, a full stop, optional exponent."""
    if x == 0.0:
        return '0.'
    r = repr(float(x))
    if 'e' in r:
        m, e = r.split('e')
        return (m if '.' in m else m + '.') + 'E' + e
    return r[:-1] if r.endswith('.0') else r
```
<!-- context:end -->

## Connections
- [[dot-context()]] - `calls` [EXTRACTED]
- [[dot-direction()_1]] - `calls` [EXTRACTED]
- [[dot-point()_4]] - `calls` [EXTRACTED]
- [[A number as the exchange format writes a REAL digits, a full stop, optional…]] - `rationale_for` [EXTRACTED]
- [[emit_solid()]] - `calls` [EXTRACTED]
- [[extrusion()]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[rational_curve()]] - `calls` [EXTRACTED]
- [[write_spline()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_199