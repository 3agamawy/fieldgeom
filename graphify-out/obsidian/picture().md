---
source_file: "apps/web/test/browser.mjs"
type: "code"
community: "Community 444"
location: "L80"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_444
---

# picture()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[browser.mjs]] · [apps/web/test/browser.mjs:80](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/test/browser.mjs:80)

```text
const picture = async (name) => {
  await pause(150);
  writeFileSync(resolve(out, name + '.png'), Buffer.from((await send('Page.captureScreenshot')).data, 'base64'));
};
```
<!-- context:end -->

## Connections
- [[browser.mjs]] - `contains` [EXTRACTED]
- [[pause()_1]] - `calls` [EXTRACTED]
- [[send()]] - `calls` [EXTRACTED]
- [[until()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_444