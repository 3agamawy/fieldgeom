---
source_file: "apps/web/test/browser.mjs"
type: "code"
community: "Community 444"
location: "L71"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_444
---

# until()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[browser.mjs]] · [apps/web/test/browser.mjs:71](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/test/browser.mjs:71)

```text
const until = async (code, what = code, seconds = 60) => {
  for (let i = 0; i < seconds * 20; ++i) {
    if (await run(`Boolean(${code})`)) return;
    await pause(50);
  }
  await picture('stuck');
  throw new Error('never happened: ' + what + '\n' + (await run('document.body.innerText')).slice(0, 1500));
};
```
<!-- context:end -->

## Connections
- [[browser.mjs]] - `contains` [EXTRACTED]
- [[cutDone()]] - `calls` [EXTRACTED]
- [[pause()_1]] - `calls` [EXTRACTED]
- [[picture()]] - `calls` [EXTRACTED]
- [[run()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_444