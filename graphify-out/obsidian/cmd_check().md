---
source_file: "tools/express_attrs.py"
type: "code"
community: "Fixture Shell Emission"
location: "L156"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# cmd_check()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[express_attrs.py]] · [tools/express_attrs.py:156](vscode://file/C:/Users/3agamawy/fieldgeom/tools/express_attrs.py:156)

```python
def cmd_check(argv):
    table_path, schemas = argv[0], argv[1:]
    with open(table_path, 'r', encoding='utf-8') as f:
        text = f.read()
    rows = TABLE_LINE.findall(text)
    declared = len(re.findall(r'^FG_ENTITY[(]', text, re.M))
    if not rows or len(rows) != declared:
        print(f'{table_path}: {declared} FG_ENTITY lines, {len(rows)} understood by this script')
        return 1
    bad = 0
    for path in schemas:
        ents = parse_schema(path)
        short = path.replace('\\', '/').split('/')[-1]
        checked = absent = 0
        for name, supers, attrs in rows:
            name = name.lower()
            want_supers = [s for s in supers.lower().split() if s]
            want_attrs = [a.rstrip('?') for a in attrs.lower().split() if a]
            ent = ents.get(name)
            if ent is None:
                absent += 1
                continue
            checked += 1
            have_attrs = [a for a, _, _ in ent.own]
            if have_attrs != want_attrs:
                bad += 1
                print(f'{short}: {name}: attributes {have_attrs} in the schema, {want_attrs} in the table')
            # The table may list fewer supertypes than a schema (a schema can add abstract ones
            # that carry no attributes), but every listed one must be a supertype in the schema,
            # and the attribute order they produce must be the schema's.
            for s in want_supers:
                if s not in ent.supertypes:
                    bad += 1
                    print(f'{short}: {name}: {s} is not a supertype in the schema ({ent.supertypes})')
        # full attribute order through the table's own supertype lists
        table = {r[0].lower(): ([s for s in r[1].lower().split()],
                                [a.rstrip('?') for a in r[2].lower().split()]) for r in rows}

        def table_full(n, seen):
            if n in seen or n not in table:
                return []
            seen.add(n)
            out = []
            for s in table[n][0]:
                out += table_full(s, seen)
            return out + table[n][1]

        for name in table:
            if name not in ents:
                continue
            have = [a for _, a in full_order(ents, name)]
            want = table_full(name, set())
            if have != want:
                bad += 1
                print(f'{short}: {name}: full order {have} in the schema, {want} from the table')
        print(f'{short}: {checked} entities checked, {absent} not defined in this schema')
    print('MISMATCHES:', bad)
    return 1 if bad else 0
```
<!-- context:end -->

## Connections
- [[express_attrs.py]] - `contains` [EXTRACTED]
- [[full_order()]] - `calls` [EXTRACTED]
- [[main()_2]] - `calls` [EXTRACTED]
- [[parse_schema()]] - `calls` [EXTRACTED]
- [[re]] - `calls` [EXTRACTED]
- [[table_full()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Shell_Emission