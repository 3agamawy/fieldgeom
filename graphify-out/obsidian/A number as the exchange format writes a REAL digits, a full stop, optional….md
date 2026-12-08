---
source_file: "tools/gen_step_fixtures.py"
type: "rationale"
community: "Community 232"
location: "L924"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_232
---

# A number as the exchange format writes a REAL: digits, a full stop, optional…

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[gen_step_fixtures.py|tools/gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:924-931](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:924)

```python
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
- [[real()]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_232