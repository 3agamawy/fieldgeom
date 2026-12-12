---
source_file: "apps/web/src/doc.ts"
type: "code"
community: "Community 74"
location: "L223"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_74
---

# lit()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[doc.ts]] · [apps/web/src/doc.ts:223](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/doc.ts:223)

```text
function lit(base: Rgb, n: Vec): Rgb {
  const light = 0.34 + 0.5 * Math.max(0, dot(n, LAMP)) + 0.18 * Math.max(0, n[2]);
  const glint = 0.08 * Math.max(0, dot(n, GLINT)) ** 30;
  return [base[0] * light + glint, base[1] * light + glint, base[2] * light + glint];
}
```
<!-- context:end -->

## Connections
- [[directImage()]] - `calls` [EXTRACTED]
- [[doc.ts]] - `contains` [EXTRACTED]
- [[dot()_6]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_74