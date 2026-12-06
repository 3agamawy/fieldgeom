---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Shell Emission"
location: "L1062"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# dump_part()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1062](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1062)

```python
def dump_part(p):
    out = ['    {%s, %s, %s, %s, %s,' % (cstr(p['name']), hx(p['length']), hx(p['angle']),
                                         hx(p['stated']), hx(p['measured']))]
    solids = p['solids']
    out.append('     {%s},' % ', '.join('{%d, %s}' % (i, vec3(v))
                                        for xp in solids for (i, v) in xp['vertices']))
    out.append('     {%s},' % ',\n      '.join(dump_geo(g) for xp in solids for g in xp['curves']))
    out.append('     {%s},' % ',\n      '.join(dump_geo(g) for xp in solids for g in xp['surfaces']))
    out.append('     {%s},' % ', '.join(
        '{%d, %d, %d, %d, %s, %s, %s}' % (e[0], e[1], e[2], e[3], hx(e[4]), hx(e[5]),
                                          'true' if e[6] else 'false')
        for xp in solids for e in xp['edges']))
    faces = []
    for xp in solids:
        for (fid, sid, same, loops) in xp['faces']:
            ls = ', '.join('{%d, {%s}}' % (v, ', '.join(
                '{%d, %s}' % (e, 'true' if r else 'false') for (e, r) in ces)) for (v, ces) in loops)
            faces.append('{%d, %d, %s, {%s}}' % (fid, sid, 'true' if same else 'false', ls))
    out.append('     {%s},' % ',\n      '.join(faces))
    sol = []
    for xp in solids:
        shells = []
        for (cid, is_void, st, face_ids) in xp['shells']:
            shells.append('{%d, %s, %s, %d, %d, %d, %d, %d, %d, %d, %d, %d, {%s}}' % (
                cid, 'true' if is_void else 'false', 'true' if st['closed'] else 'false',
                st['genus'], st['v'], st['e'], st['f'], st['l'], st['open_loops'], st['boundary'],
                st['nonmanifold'], st['misoriented'], ', '.join(str(i) for i in face_ids)))
        box = xp['box'] or [(0.0,) * 3, (0.0,) * 3]
        sol.append('{%d, %s, %s, %s, %s, {%s}}' % (
            xp['id'], cstr(xp['name']), 'true' if xp['box'] else 'false', vec3(box[0]),
            vec3(box[1]), ', '.join(shells)))
    out.append('     {%s}},' % ', '.join(sol))
    return '\n'.join(out)
```
<!-- context:end -->

## Connections
- [[dot-file()]] - `calls` [EXTRACTED]
- [[cstr()]] - `calls` [EXTRACTED]
- [[dump_geo()]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[hx()]] - `calls` [EXTRACTED]
- [[vec3()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Shell_Emission