---
source_file: "apps/web/test/browser.mjs"
type: "code"
community: "Community 112"
location: "L96"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_112
---

# mouse()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[browser.mjs]] · [apps/web/test/browser.mjs:96](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/test/browser.mjs:96)

```text
const mouse = (type, x, y) => send('Input.dispatchMouseEvent', { type, x, y, button: 'left', buttons: type === 'mouseReleased' ? 0 : 1, clickCount: 1 });
```
<!-- context:end -->

## Connections
- [[browser.mjs]] - `contains` [EXTRACTED]
- [[click()]] - `calls` [EXTRACTED]
- [[send()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_112