---
source_file: "tools/express_attrs.py"
type: "code"
community: "EXPRESS Attribute Tool"
location: "L124"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/EXPRESS_Attribute_Tool
---

# cmd_show()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[express_attrs.py]] · [tools/express_attrs.py:124](vscode://file/C:/Users/3agamawy/fieldgeom/tools/express_attrs.py:124)

```python
def cmd_show(argv):
    cut = argv.index('--')
    schemas, names = argv[:cut], [a.lower() for a in argv[cut + 1:]]
    parsed = [(p, parse_schema(p)) for p in schemas]
    for name in names:
        descs = [(p, describe(e, name)) for p, e in parsed]
        present = [(p, d) for p, d in descs if d is not None]
        if not present:
            print(f'{name}: NOT DEFINED in any schema')
            continue
        d0 = present[0][1]
        same = all(d['supertypes'] == d0['supertypes'] and d['own'] == d0['own'] and
                   d['full'] == d0['full'] for _, d in present)
        missing = [p for p, d in descs if d is None]
        note = '' if same else '   <-- SCHEMAS DIFFER'
        if missing:
            note += '   (not in: ' + ', '.join(m.replace('\\', '/').split('/')[-1] for m in missing) + ')'
        print(f'{name}{note}')
        for p, d in (present if not same else present[:1]):
            tag = '' if same else '  [' + p.replace('\\', '/').split('/')[-1] + ']'
            print(f'  super: {", ".join(d["supertypes"]) or "-"}{tag}')
            print(f'  own:   {", ".join(d["own"]) or "-"}')
            print(f'  types: {" | ".join(d["types"]) or "-"}')
            print(f'  full:  {", ".join(d["full"]) or "-"}')
            if d['derived']:
                print('  derived (written as *): ' + ', '.join(f'{s}.{a}' for s, a in d['derived']))
    return 0
```
<!-- context:end -->

## Connections
- [[describe()_2]] - `calls` [EXTRACTED]
- [[express_attrs.py]] - `contains` [EXTRACTED]
- [[main()_2]] - `calls` [EXTRACTED]
- [[parse_schema()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/EXPRESS_Attribute_Tool