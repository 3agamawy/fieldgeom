---
source_file: "apps/web/src/doc.ts"
type: "code"
community: "Community 74"
location: "L153"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_74
---

# dfmLines()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[doc.ts]] · [apps/web/src/doc.ts:153](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/doc.ts:153)

```text
export function dfmLines(a: DfmAnswer, faces: ArrayLike<number> = []): DfmLine[] {
  const out: DfmLine[] = [];
  let next = 0;
  const take = () => faces[next++] || undefined;
  if (a.check === 'clearance') {
    const text = a.relation === 'apart' ? `The two bodies are apart: the gap is proven to be between ${mm(a.least, 6)} and ${mm(a.most, 6)} mm`
      : a.relation === 'touching' ? `The two bodies touch, or are closer than ${mm(a.most, 6)} mm: 0 cannot be excluded`
      : a.relation === 'cutting' ? 'The two bodies cut into each other: a point is proven to be inside both'
      : 'No certified distance was found: nothing is known about the two bodies';
    out.push({ tone: a.relation === 'apart' ? 'good' : a.relation === 'cutting' ? 'bad' : 'warn', text });
    if (a.why) out.push({ tone: 'dim', text: a.why });
  } else if (a.check === 'walls') {
    const thin = a.thin ?? [];
    out.push({ tone: thin.length ? 'warn' : 'good', text: thin.length ? `${thin.length} ${thin.length === 1 ? 'wall is' : 'walls are'} thinner than ${mm(a.under, 4)} mm` : `No wall thinner than ${mm(a.under, 4)} mm was found at ${a.points} points` });
    for (const t of thin) {
      const patch = take();
      take();  // the face on the other side
      out.push({ tone: 'warn', patch, at: t.at, text: `${mm(t.least, 6)} mm thick, within ${bound(t.bound)}, at ${t.at.map((x) => mm(x, 3)).join(', ')} (${t.points} points)` });
    }
    if (a.skipped) out.push({ tone: 'dim', text: `${a.skipped} points could not be measured` });
  } else if (a.check === 'corners') {
    const corners = a.corners ?? [];
    const tight = corners.filter((c) => !c.fits);
    out.push({ tone: tight.length ? 'warn' : 'good', text: tight.length ? `${tight.length} inside ${tight.length === 1 ? 'corner is' : 'corners are'} too tight for a tool of radius ${mm(a.tool_radius, 4)} mm` : `Every inside corner found takes a tool of radius ${mm(a.tool_radius, 4)} mm` });
    for (const c of corners) {
      const patch = take();
      if (c.b !== null) take();
      if (c.fits) continue;
      out.push({ tone: 'warn', patch, at: c.at, text: `${c.sharp ? 'sharp edge' : `radius ${mm(c.radius, 6)} mm, from the curvature`}, at ${c.at.map((x) => mm(x, 3)).join(', ')}` });
    }
  } else {
    const faces_ = a.faces ?? [];
    const hidden = faces_.filter((f) => f.reached < f.points);
    out.push({ tone: a.unreached ? 'warn' : 'good', text: a.unreached ? `${a.unreached} of ${a.rays} places cannot be reached along this way, on ${hidden.length} ${hidden.length === 1 ? 'face' : 'faces'}` : `All ${a.rays} places can be reached along this way` });
    for (const f of faces_) {
      const patch = take();
      if (f.reached >= f.points) continue;
      out.push({ tone: f.reached === 0 ? 'bad' : 'warn', patch, text: `a face reached at ${f.reached} of ${f.points} places (${share(f.reached, f.points)})` });
    }
  }
  if (a.note) out.push({ tone: 'dim', text: a.note });
  return out;
}
```
<!-- context:end -->

## Connections
- [[ChecksPanel()]] - `calls` [EXTRACTED]
- [[bound()]] - `calls` [EXTRACTED]
- [[doc.test.ts]] - `imports` [EXTRACTED]
- [[doc.ts]] - `contains` [EXTRACTED]
- [[document.tsx]] - `imports` [EXTRACTED]
- [[mm()_1]] - `calls` [EXTRACTED]
- [[share()]] - `calls` [EXTRACTED]
- [[take()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_74