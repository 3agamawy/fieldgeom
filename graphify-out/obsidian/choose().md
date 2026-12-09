---
source_file: "apps/web/test/browser.mjs"
type: "code"
community: "Community 112"
location: "L91"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_112
---

# choose()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[browser.mjs]] · [apps/web/test/browser.mjs:91](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/test/browser.mjs:91)

```text
const choose = (label, value) => run(`(() => {
  const s = document.querySelector('[aria-label="${label}"]');
  Object.getOwnPropertyDescriptor(Object.getPrototypeOf(s), 'value').set.call(s, ${JSON.stringify(value)});
  s.dispatchEvent(new Event(s.tagName === 'SELECT' ? 'change' : 'input', { bubbles: true }));
})()`);
```
<!-- context:end -->

## Connections
- [[browser.mjs]] - `contains` [EXTRACTED]
- [[run()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_112