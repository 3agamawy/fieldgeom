---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Community 248"
location: "L1548"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_248
---

# unbalance()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1548](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1548)

```python
    def unbalance(w, text):
        # The point of the first vertex loses the bracket that closes its parameter list.
        vid = unbalance.shape[0].solids[0][1]['ids']['vertex'][0]
        pid = vid - 1
        old = [l for l in text.split('\n') if l.startswith('#%d=' % pid)][0]
        assert old.startswith('#%d=CARTESIAN_POINT(' % pid) and old.endswith('));')
        unbalance.ids = (pid, vid)
        return text.replace(old, old[:-2] + ';'), 0
```
<!-- context:end -->

## Connections
- [[single_unbalanced()]] - `calls` [EXTRACTED]
- [[write_parts()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_248