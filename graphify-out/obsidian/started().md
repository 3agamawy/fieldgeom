---
source_file: "apps/web/test/browser.mjs"
type: "code"
community: "Community 112"
location: "L17"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_112
---

# started()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[browser.mjs]] · [apps/web/test/browser.mjs:17](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/test/browser.mjs:17)

```text
function started(program, args, pattern, stream) {
  const child = spawn(program, args);
  return new Promise((done, failed) => {
    let text = '';
    child[stream].on('data', (d) => {
      text += d;
      const m = pattern.exec(text);
      if (m) done([child, m[1]]);
    });
    child.on('exit', (code) => failed(new Error(`${program} ended with ${code}: ${text}`)));
  });
}
```
<!-- context:end -->

## Connections
- [[browser.mjs]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_112