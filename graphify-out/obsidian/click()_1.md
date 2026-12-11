---
source_file: "apps/web/src/workspace.tsx"
type: "code"
community: "Community 252"
location: "L352"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_252
---

# click()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[workspace.tsx]] · [apps/web/src/workspace.tsx:352](vscode://file/C:/Users/3agamawy/fieldgeom/apps/web/src/workspace.tsx:352)

```text
  const click = async (ray: { origin: Vec; direction: Vec }, onMap: Vec | null, seen: Seen | null | undefined) => {
    if (!view?.field.solid) return;
    setBusy(true);
    try {
      if (onMap) {
        say({ sample: await api.probe(model, onMap), what: 'On the STL', certain: true });
        return;
      }
      if (map) return;
      if (seen === null) {
        setSpot(null);
        setChosen({});
        port.current?.setMark(null);
        return;
      }
      if (seen) {
        // The place on the surface beside the triangle that was clicked.
        const near = await api.probe(model, seen.point);
        const s = near.closest ? await api.probe(model, near.closest) : near;
        const p = patches[seen.patch];
        setChosen({ part: p?.part_index, face: p?.face, patch: seen.patch });
        say({ sample: s, what: 'On the surface', certain: true, within: s.value !== null && s.error_bound !== null ? Math.abs(s.value) + s.error_bound : undefined });
        // The numbers of the face, of a file or of a shape of a design. A face that has none
        // (of a shape that is not a basic one) leaves the panel as it is.
        if (p?.part_index !== undefined || p?.node !== undefined) {
          const numbers = await api.face(model, seen.patch).catch(() => undefined);
          if (numbers) setSpot((now) => (now?.sample === s ? { ...now, numbers } : now));
        }
        return;
      }
      const p: Pick = await api.pick(model, cut ? { ...ray, keep: cut } : ray);
      if (!p.hit) {
        setSpot(null);
        setChosen({});
        port.current?.setMark(null);
        if (!p.certain) fail('Nothing certain is known along this line.');
        return;
      }
      await learn();
      const s = p.sample!;
      setChosen({ part: s.part_index, face: s.face?.index, patch: p.patch });
      say({ sample: s, what: p.cut ? 'On the cut, inside the material' : 'On the surface', certain: p.certain, within: p.within });
      // The numbers of the face, when they come, while this spot is still shown.
      if (!p.cut && (s.face || s.node) && p.patch) {
        const numbers = await api.face(model, p.patch).catch(() => undefined);
        if (numbers) setSpot((now) => (now?.sample === s ? { ...now, numbers } : now));
      }
    } catch (e) {
      wrong(e);
    } finally {
      setBusy(false);
    }
  };
```
<!-- context:end -->

## Connections
- [[Workspace()]] - `contains` [EXTRACTED]
- [[learn()]] - `calls` [EXTRACTED]
- [[say()]] - `calls` [EXTRACTED]
- [[wrong()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_252