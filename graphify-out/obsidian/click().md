---
source_file: "apps/web/test/browser.mjs"
type: "code"
community: "Community 112"
location: "L102"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_112
---

# click()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[browser.mjs]] · [apps/web/test/browser.mjs:102](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/test/browser.mjs:102)

```text
const click = async (fx, fy) => {
  const [x, y] = await spot(fx, fy);
  await mouse('mousePressed', x, y);
  await mouse('mouseReleased', x, y);
};
```
<!-- context:end -->

## Connections
- [[browser.mjs]] - `contains` [EXTRACTED]
- [[mouse()]] - `calls` [EXTRACTED]
- [[spot()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_112