---
source_file: "apps/web/src/doc.ts"
type: "code"
community: "Community 74"
location: "L241"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_74
---

# directImage()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[doc.ts]] · [apps/web/src/doc.ts:241](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/doc.ts:241)

```text
// The picture of plan A as colours, four bytes a pixel, from the top row down. A pixel the ray
// proved to be on the surface has the colour of its face, lit. One that is not proven is
// chequered, and one where nothing is known is grey: neither passes for the surface. One on the
// cut has the colour of cut material.
export function directImage(r: Unpacked, camera: DirectCamera,
                            look: { byFace: boolean; picked: ReadonlySet<number>; hidden: ReadonlySet<number> }): Uint8ClampedArray {
  const { width, rows } = camera;
  const { right, up, back } = frame(camera);
  const hit = r.arrays.hit!;
  const normals = r.arrays.normals!;
  const patch = r.arrays.patch!;
  const out = new Uint8ClampedArray(4 * width * rows);
  const colours = new Map<number, Rgb>();
  for (let i = 0; i < width * rows; ++i) {
    const kind = hit[i]!;
    if (kind === HIT.none) continue;
    const p = patch[i]!;
    if (look.hidden.has(p)) continue;
    let c: Rgb;
    if (kind === HIT.cut) {
      c = CAP;
    } else if (kind === HIT.open) {
      c = STATUS[2]!;
    } else {
      let base = colours.get(p);
      if (!base) colours.set(p, (base = look.picked.has(p) ? PICKED : look.byFace ? hue(p) : PLAIN));
      // The normal as the viewer sees it.
      const w: Vec = [normals[4 * i]! / 127, normals[4 * i + 1]! / 127, normals[4 * i + 2]! / 127];
      const n: Vec = [dot(w, right), dot(w, up), dot(w, back)];
      c = lit(base, n[2] < 0 ? [-n[0], -n[1], -n[2]] : n);
    }
    if (kind !== HIT.certified && kind !== HIT.cut) {
      const x = i % width;
      const y = (i - x) / width;
      if ((Math.floor(x / 5) + Math.floor(y / 5)) % 2 === 1) c = [c[0] * 0.72, c[1] * 0.72, c[2] * 0.72];
    }
    out[4 * i] = 255 * c[0];
    out[4 * i + 1] = 255 * c[1];
    out[4 * i + 2] = 255 * c[2];
    out[4 * i + 3] = 255;
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-bake()]] - `calls` [EXTRACTED]
- [[doc.test.ts]] - `imports` [EXTRACTED]
- [[doc.ts]] - `contains` [EXTRACTED]
- [[dot()_6]] - `calls` [EXTRACTED]
- [[frame()_1]] - `calls` [EXTRACTED]
- [[hue()]] - `calls` [EXTRACTED]
- [[lit()]] - `calls` [EXTRACTED]
- [[viewport.ts]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_74