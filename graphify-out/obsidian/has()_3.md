---
source_file: "apps/web/test/browser.mjs"
type: "code"
community: "Community 444"
location: "L79"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_444
---

# has()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[browser.mjs]] · [apps/web/test/browser.mjs:79](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/test/browser.mjs:79)

```text
const has = (text, where = 'body') => `document.querySelector('${where}')?.innerText.includes(${JSON.stringify(text)})`;
```
<!-- context:end -->

## Connections
- [[browser.mjs]] - `contains` [EXTRACTED]
- [[cutDone()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_444