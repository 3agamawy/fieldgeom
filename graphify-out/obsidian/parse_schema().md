---
source_file: "tools/express_attrs.py"
type: "code"
community: "Fixture Shell Emission"
location: "L63"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# parse_schema()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[express_attrs.py]] · [tools/express_attrs.py:63](vscode://file/C:/Users/3agamawy/fieldgeom/tools/express_attrs.py:63)

```python
def parse_schema(path):
    with open(path, 'r', encoding='latin-1') as f:
        text = strip_comments(f.read())
    entities = {}
    for m in re.finditer(r'\bENTITY\s+(\w+)(.*?)\bEND_ENTITY\s*;', text, re.S | re.I):
        ent = Entity(m.group(1).lower())
        body = m.group(2)
        head, _, rest = body.partition(';')
        sm = SUBTYPE.search(head)
        if sm:
            ent.supertypes = [s.strip().lower() for s in sm.group(1).split(',') if s.strip()]
        sec = SECTION.search(rest)
        explicit = rest[:sec.start()] if sec else rest
        for decl in explicit.split(';'):
            if ':' not in decl:
                continue
            names, _, typ = decl.partition(':')
            typ = ' '.join(typ.split())
            optional = typ.upper().startswith('OPTIONAL ')
            if optional:
                typ = typ[9:]
            for nm in names.split(','):
                nm = nm.strip()
                if not nm or re.match(r'SELF\s*\\', nm, re.I):
                    continue     # a redeclared attribute keeps its inherited position
                ent.own.append((nm.lower(), optional, typ))
        dm = re.search(r'\bDERIVE\b(.*?)(\bINVERSE\b|\bUNIQUE\b|\bWHERE\b|$)', rest, re.S | re.I)
        if dm:
            for r in re.finditer(r'SELF\s*\\\s*(\w+)\s*\.\s*(\w+)\s*:', dm.group(1), re.I):
                ent.derived.append((r.group(1).lower(), r.group(2).lower()))
        entities[ent.name] = ent
    return entities
```
<!-- context:end -->

## Connections
- [[Entity]] - `calls` [EXTRACTED]
- [[cmd_check()]] - `calls` [EXTRACTED]
- [[cmd_show()]] - `calls` [EXTRACTED]
- [[express_attrs.py]] - `contains` [EXTRACTED]
- [[re]] - `calls` [EXTRACTED]
- [[strip_comments()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Shell_Emission