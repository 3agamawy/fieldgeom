---
source_file: "apps/web/src/workspace.tsx"
type: "code"
community: "Community 4"
location: "L99"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_4
---

# Readout()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[workspace.tsx]] · [apps/web/src/workspace.tsx:99](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/workspace.tsx:99)

```text
function Readout({ spot }: { spot: Spot }) {
  const s = spot.sample;
  const step = spot.from && (s.point.map((x, i) => x - spot.from![i]!) as Vec);
  return (
    <table id="readout"><tbody>
      <tr><th colSpan={2}>{spot.what}</th></tr>
      <tr><th>Place, mm</th><td className="mono">{point(s.point)}</td></tr>
      <tr><th>Distance to the surface</th>
        {spot.what === 'On the surface' && spot.within !== undefined
          ? <td><span className="mono">0</span>, to within <span className="mono">{bound(spot.within)}</span></td>
          : <td><span className="mono">{s.value === null ? 'not known' : mm(s.value, 9) + ' mm'}</span> {s.side}</td>}</tr>
      <tr><th>Error bound</th><td className="mono">{bound(s.error_bound)}</td></tr>
      <tr><th>Status</th><td className={s.status === 'certified' ? 'good' : 'warn'}>{s.status}</td></tr>
      {!spot.certain && <tr><th /><td className="warn">On the way here the ray passed a region where nothing is certain.</td></tr>}
      {s.face && <tr><th>{spot.what === 'On the surface' ? 'Face' : 'Nearest face'}</th>
        <td>#{s.face.entity} {s.face.surface}{s.face.name && ` “${s.face.name}”`}</td></tr>}
      {s.part && <tr><th>Part</th><td>{s.part}{s.occurrence && <span className="dim"> at {s.occurrence}</span>}</td></tr>}
      {s.node && <tr><th>Made by</th><td>{s.node.name || s.node.kind} <span className="dim">({s.node.kind}, node {s.node.id})</span></td></tr>}
      {s.feature && <tr><th>Feature</th><td>{s.feature.name || s.feature.kind} {s.feature.role}</td></tr>}
      {spot.numbers && sizeLines(spot.numbers).length > 0 && <tr><th>Sizes</th>
        <td id="shape-sizes">{sizeLines(spot.numbers).map((line, i) => <div key={i}>{line}</div>)}</td></tr>}
      {spot.numbers && faceLines(spot.numbers).length > 0 && <tr><th>{spot.numbers.shape ? 'The face, on the part' : 'The face'}</th>
        <td id="face-numbers">{faceLines(spot.numbers).map((line, i) => <div key={i}>{line}</div>)}</td></tr>}
      {s.closest && <tr><th>Nearest surface point</th><td className="mono">{point(s.closest)}</td></tr>}
      {step && <tr><th>From the spot before</th>
        <td className="mono">{mm(Math.hypot(...step))} mm<div className="dim">{point(step)}</div></td></tr>}
    </tbody></table>
  );
}
```
<!-- context:end -->

## Connections
- [[Workspace()]] - `calls` [EXTRACTED]
- [[bound()]] - `calls` [EXTRACTED]
- [[faceLines()]] - `calls` [EXTRACTED]
- [[mm()_1]] - `calls` [EXTRACTED]
- [[point()_2]] - `calls` [EXTRACTED]
- [[sizeLines()]] - `calls` [EXTRACTED]
- [[workspace.tsx]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_4