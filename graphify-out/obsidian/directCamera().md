---
source_file: "apps/web/src/doc.ts"
type: "code"
community: "Community 74"
location: "L200"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_74
---

# directCamera()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[doc.ts]] · [apps/web/src/doc.ts:200](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/doc.ts:200)

```text
// ---------------------------------------------------------------------------- plan A: a picture
// The camera of the engine for what the screen shows: an orthographic camera at `position`
// looking at `target`, with `height` mm from top to bottom, `width` by `rows` pixels.
export function directCamera(c: { position: number[]; target: number[]; up: number[] }, height: number,
                             aspect: number, rows: number): DirectCamera {
  const r = Math.max(1, Math.round(rows));
  return {
    eye: c.position.slice(0, 3) as Vec, target: c.target.slice(0, 3) as Vec, up: c.up.slice(0, 3) as Vec,
    perspective: false, height, width: Math.max(1, Math.round(r * aspect)), rows: r,
  };
}
```
<!-- context:end -->

## Connections
- [[doc.test.ts]] - `imports` [EXTRACTED]
- [[doc.ts]] - `contains` [EXTRACTED]
- [[viewport.ts]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_74