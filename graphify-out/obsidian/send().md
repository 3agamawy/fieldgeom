---
source_file: "apps/web/test/browser.mjs"
type: "code"
community: "Community 112"
location: "L57"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_112
---

# send()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[browser.mjs]] · [apps/web/test/browser.mjs:57](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/test/browser.mjs:57)

```text
const send = (method, params = {}) => new Promise((done, failed) => {
  waiting.set(next, [done, failed]);
  socket.send(JSON.stringify({ id: next++, method, params, sessionId: session }));
});
```
<!-- context:end -->

## Connections
- [[browser.mjs]] - `contains` [EXTRACTED]
- [[mouse()]] - `calls` [EXTRACTED]
- [[open()]] - `calls` [EXTRACTED]
- [[picture()]] - `calls` [EXTRACTED]
- [[run()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_112