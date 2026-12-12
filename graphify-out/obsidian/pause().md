---
source_file: "apps/web/test/browser.mjs"
type: "code"
community: "Community 112"
location: "L14"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_112
---

# pause()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[browser.mjs]] · [apps/web/test/browser.mjs:14](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/test/browser.mjs:14)

```text
const pause = (ms) => new Promise((done) => setTimeout(done, ms));
```
<!-- context:end -->

## Connections
- [[browser.mjs]] - `contains` [EXTRACTED]
- [[cutDone()]] - `calls` [EXTRACTED]
- [[picture()]] - `calls` [EXTRACTED]
- [[until()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_112