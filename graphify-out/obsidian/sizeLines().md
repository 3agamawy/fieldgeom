---
source_file: "apps/web/src/look.ts"
type: "code"
community: "Community 252"
location: "L134"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_252
---

# sizeLines()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[look.ts]] · [apps/web/src/look.ts:134](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/look.ts:134)

```text
// The sizes of the shape behind a picked face of a design, as lines for the panel: what the design
// states, each with the parameter that holds it, and the note of the feature that names the face.
export function sizeLines(f: FaceNumbers): string[] {
  if (!f.shape) return [];
  const out: string[] = [];
  const sizes = f.shape.sizes.filter((x) => x.value !== undefined)
    .map((x) => `${x.what} ${mm(x.value)} mm${x.param ? ` (${x.param})` : ''}`);
  const who = f.name || `${f.shape.kind} ${f.node}`;
  if (sizes.length) out.push(`${who}: ${sizes.join(', ')}`);
  if (f.shape.scale !== undefined) out.push(`Scaled by ${mm(f.shape.scale)} in the model`);
  if (f.feature?.note) out.push(`${f.feature.name || f.feature.kind}: ${f.feature.note}`);
  return out;
}
```
<!-- context:end -->

## Connections
- [[Readout()_1]] - `calls` [EXTRACTED]
- [[look.test.ts]] - `imports` [EXTRACTED]
- [[look.ts]] - `contains` [EXTRACTED]
- [[mm()_1]] - `calls` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_252