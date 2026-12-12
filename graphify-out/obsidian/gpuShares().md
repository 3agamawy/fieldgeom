---
source_file: "apps/web/test/browser.mjs"
type: "code"
community: "Community 112"
location: "L112"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_112
---

# gpuShares()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[browser.mjs]] · [apps/web/test/browser.mjs:112](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/test/browser.mjs:112)

```text
// What the graphics card did, as the page says it: both shares, which add up to 100%.
const gpuShares = async (where) => {
  const line = await run(`document.querySelector('${where}')?.innerText ?? ''`);
  const m = /GPU: ([0-9.]+)% of the points, processor: ([0-9.]+)%/.exec(line);
  assert.ok(m, `${where} gives the shares of the graphics card and the processor: "${line}"`);
  assert.ok(Math.abs(Number(m[1]) + Number(m[2]) - 100) < 1e-9, `the shares add up to 100%: ${line}`);
  return line;
};
```
<!-- context:end -->

## Connections
- [[browser.mjs]] - `contains` [EXTRACTED]
- [[run()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_112