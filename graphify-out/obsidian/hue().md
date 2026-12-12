---
source_file: "apps/web/src/look.ts"
type: "code"
community: "Community 270"
location: "L26"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_270
---

# hue()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[look.ts]] · [apps/web/src/look.ts:26](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/look.ts:26)

```text
// A colour per number, far from that of its neighbours. GLSL below gives the same.
export function hue(n: number): Rgb {
  const h = (n * 0.61803398875) % 1;
  const f = (k: number) => {
    const t = (k + h * 12) % 12;
    return 0.64 - 0.6 * 0.36 * Math.max(-1, Math.min(t - 3, 9 - t, 1));
  };
  return [f(0), f(8), f(4)];
}
```
<!-- context:end -->

## Connections
- [[dot-paint()]] - `calls` [EXTRACTED]
- [[directImage()]] - `calls` [EXTRACTED]
- [[doc.ts]] - `imports` [EXTRACTED]
- [[f()]] - `contains` [EXTRACTED]
- [[look.test.ts]] - `imports` [EXTRACTED]
- [[look.ts]] - `contains` [EXTRACTED]
- [[viewport.ts]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_270