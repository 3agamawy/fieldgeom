---
source_file: "apps/web/src/look.ts"
type: "code"
community: "Community 270"
location: "L28"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_270
---

# f()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[look.ts]] · [apps/web/src/look.ts:28](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/look.ts:28)

```text
  const f = (k: number) => {
    const t = (k + h * 12) % 12;
    return 0.64 - 0.6 * 0.36 * Math.max(-1, Math.min(t - 3, 9 - t, 1));
  };
```
<!-- context:end -->

## Connections
- [[hue()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_270