---
source_file: "apps/web/src/panels.tsx"
type: "code"
community: "Community 107"
location: "L141"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_107
---

# Places()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[panels.tsx]] · [apps/web/src/panels.tsx:141](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/panels.tsx:141)

```text
function Places({ branch, ...rest }: { branch: Branch; view: View; chosen: Choice; choose: (c: Choice) => void } & Switches) {
  const { view, chosen, choose, off, setOff } = rest;
  const [most, setMost] = useState(200);
  return <ul>
    {branch.branches.map((b, i) => <li key={'b' + i}><Fold title={<><BranchTick branch={b} off={off} setOff={setOff} />{b.name || '(no name)'}</>} open={branch.branches.length < 6}>{() => <Places branch={b} {...rest} />}</Fold></li>)}
    {branch.places.slice(0, most).map(({ instance, name }) => {
      const part = view.outline.instances[instance]!.part;
      const on = chosen.instance === instance && chosen.face === undefined;
      const shown = shownOf(off, `${instance}`);
      return <li key={instance}><Fold className={on ? 'on' : ''} title={<>
        <Tick shown={shown} what="place" name={name || 'part'} turn={() => setOff(switchGroup(off, `${instance}`, shown !== true))} />
        <button className="row" onClick={(e) => { e.preventDefault(); choose({ part, instance }); }}>{name || view.outline.parts[part]!.name || 'part'}</button>
        <span className="dim"> {plural(view.outline.parts[part]!.faces.length, 'face')}</span>
        {view.outline.instances.length > 1 && <> <button className="link" title="Hide all other parts" onClick={(e) => {
          e.preventDefault();
          setOff(new Set(view.outline.instances.map((_, i) => `${i}`).filter((g) => g !== `${instance}`)));
        }}>only</button></>}</>}>
        {() => <Faces part={part} instance={instance} {...rest} />}</Fold></li>;
    })}
    {branch.places.length > most && <li><button className="link" onClick={() => setMost(most + 1000)}>{branch.places.length - most} more</button></li>}
  </ul>;
}
```
<!-- context:end -->

## Connections
- [[BranchTick()]] - `calls` [EXTRACTED]
- [[Faces()]] - `calls` [EXTRACTED]
- [[Fold()]] - `calls` [EXTRACTED]
- [[Places()]] - `calls` [EXTRACTED]
- [[Tick()]] - `calls` [EXTRACTED]
- [[Tree()_1]] - `calls` [EXTRACTED]
- [[panels.tsx]] - `contains` [EXTRACTED]
- [[plural()]] - `calls` [EXTRACTED]
- [[shownOf()]] - `calls` [EXTRACTED]
- [[switchGroup()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_107