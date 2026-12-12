---
source_file: "apps/web/test/browser.mjs"
type: "code"
community: "Community 444"
location: "L110"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_444
---

# cutDone()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[browser.mjs]] · [apps/web/test/browser.mjs:110](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/test/browser.mjs:110)

```text
// Waits until the cut is there in its fine form.
const cutDone = async () => { await pause(120); await until(`!${has('computing the cut')}`, 'the cut'); };
```
<!-- context:end -->

## Connections
- [[browser.mjs]] - `contains` [EXTRACTED]
- [[has()_3]] - `calls` [EXTRACTED]
- [[pause()_1]] - `calls` [EXTRACTED]
- [[until()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_444