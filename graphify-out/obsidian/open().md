---
source_file: "apps/web/test/browser.mjs"
type: "code"
community: "Community 112"
location: "L81"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_112
---

# open()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[browser.mjs]] · [apps/web/test/browser.mjs:81](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/test/browser.mjs:81)

```text
const open = async (file) => {
  const { root } = await send('DOM.getDocument');
  const { nodeId } = await send('DOM.querySelector', { nodeId: root.nodeId, selector: '#file' });
  await send('DOM.setFileInputFiles', { nodeId, files: [file] });
};
```
<!-- context:end -->

## Connections
- [[browser.mjs]] - `contains` [EXTRACTED]
- [[send()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_112