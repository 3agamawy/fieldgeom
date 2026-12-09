---
source_file: "apps/web/src/panels.tsx"
type: "code"
community: "Community 252"
location: "L117"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_252
---

# Tree()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[panels.tsx]] · [apps/web/src/panels.tsx:117](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/panels.tsx:117)

```text
export function Tree({ view, patches, chosen, choose }: { view: View; patches: (Patch | null)[]; chosen: Choice; choose: (c: Choice) => void }) {
  const [root] = useState(() => tree(view.outline.instances));
  if (view.field.design) {
    // A design has no file to name its faces: its nodes do, once the solid is drawn.
    const nodes = new Map<number, { name: string; faces: [number, Patch][] }>();
    patches.forEach((p, i) => {
      if (!p || p.node === undefined) return;
      const n = nodes.get(p.node) ?? { name: p.name || `${p.kind} ${p.node}`, faces: [] };
      n.faces.push([i, p]);
      nodes.set(p.node, n);
    });
    return <section id="tree"><h2>Shapes and faces</h2>
      {nodes.size === 0 && <p className="dim">Listed once the solid is drawn.</p>}
      <ul>{[...nodes].sort((a, b) => a[1].name.localeCompare(b[1].name, undefined, { numeric: true })).map(([node, n]) => <li key={node}><Fold title={<button className={chosen.node === node ? 'row on' : 'row'} onClick={(e) => { e.preventDefault(); choose({ node }); }}>{n.name}</button>}>
        {() => <ul>{n.faces.map(([i, p]) => <li key={i}><button className={chosen.patch === i ? 'row on' : 'row'} onClick={() => choose({ patch: i })}>{p.side} <span className="dim">{p.path}</span></button></li>)}</ul>}
      </Fold></li>)}</ul></section>;
  }
  return <section id="tree"><h2>Parts and faces</h2>
    <Places branch={root} view={view} chosen={chosen} choose={choose} />
    {!view.outline.instances_complete && <p className="bad">The assembly places more parts than are listed.</p>}
  </section>;
}
```
<!-- context:end -->

## Connections
- [[Fold()]] - `calls` [EXTRACTED]
- [[Places()]] - `calls` [EXTRACTED]
- [[Workspace()]] - `calls` [EXTRACTED]
- [[panels.tsx]] - `contains` [EXTRACTED]
- [[tree()_1]] - `calls` [EXTRACTED]
- [[workspace.tsx]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_252