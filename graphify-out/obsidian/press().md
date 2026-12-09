---
source_file: "apps/web/test/browser.mjs"
type: "code"
community: "Community 112"
location: "L86"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_112
---

# press()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[browser.mjs]] · [apps/web/test/browser.mjs:86](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/test/browser.mjs:86)

```text
const press = (text, where = 'body') => run(`(() => {
  const b = [...document.querySelectorAll('${where} button, ${where} summary, ${where} label')].find((x) => x.innerText.trim() === ${JSON.stringify(text)});
  if (!b) throw new Error('no button ' + ${JSON.stringify(text)});
  b.click();
})()`);
```
<!-- context:end -->

## Connections
- [[browser.mjs]] - `contains` [EXTRACTED]
- [[run()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_112