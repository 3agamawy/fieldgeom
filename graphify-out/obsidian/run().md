---
source_file: "apps/web/test/browser.mjs"
type: "code"
community: "Community 112"
location: "L63"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_112
---

# run()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[browser.mjs]] · [apps/web/test/browser.mjs:63](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/test/browser.mjs:63)

```text
const run = async (code) => {
  const r = await send('Runtime.evaluate', { expression: code, awaitPromise: true, returnByValue: true });
  if (r.exceptionDetails) throw new Error(r.exceptionDetails.exception?.description ?? code);
  return r.result.value;
};
```
<!-- context:end -->

## Connections
- [[browser.mjs]] - `contains` [EXTRACTED]
- [[choose()]] - `calls` [EXTRACTED]
- [[gpuShares()]] - `calls` [EXTRACTED]
- [[press()]] - `calls` [EXTRACTED]
- [[readout()_1]] - `calls` [EXTRACTED]
- [[send()]] - `calls` [EXTRACTED]
- [[spot()]] - `calls` [EXTRACTED]
- [[times()_1]] - `calls` [EXTRACTED]
- [[until()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_112