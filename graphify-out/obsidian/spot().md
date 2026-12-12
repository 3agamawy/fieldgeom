---
source_file: "apps/web/test/browser.mjs"
type: "code"
community: "Community 112"
location: "L101"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_112
---

# spot()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[browser.mjs]] · [apps/web/test/browser.mjs:101](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/test/browser.mjs:101)

```text
// A spot of the picture, from 0 to 1 both ways.
const spot = (fx, fy) => run(`(() => { const r = document.querySelector('canvas').getBoundingClientRect(); return [r.left + ${fx} * r.width, r.top + ${fy} * r.height]; })()`);
```
<!-- context:end -->

## Connections
- [[browser.mjs]] - `contains` [EXTRACTED]
- [[click()]] - `calls` [EXTRACTED]
- [[run()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_112