---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Community 90"
location: "L755"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_90
---

# halves()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:755](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:755)

```python
    def halves(c0, c1, r):
        """The two rings of a wall in two halves: each ring is two edges."""
        a0, a1 = s.v(add(c0, mul(X, r))), s.v(sub(c0, mul(X, r)))
        b0, b1 = s.v(add(c1, mul(X, r))), s.v(sub(c1, mul(X, r)))
        ca, cb = s.circle(c0, Z, X, r), s.circle(c1, Z, X, r)
        a_up, a_dn = s.e(ca, a0, a1), s.e(ca, a1, a0)
        b_up, b_dn = s.e(cb, b0, b1), s.e(cb, b1, b0)
        return a_up, a_dn, b_up, b_dn, s.seg(a0, b0), s.seg(a1, b1)
```
<!-- context:end -->

## Connections
- [[add()_3]] - `calls` [EXTRACTED]
- [[mul()]] - `calls` [EXTRACTED]
- [[plate_features_solid()]] - `contains` [EXTRACTED]
- [[sub()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_90