---
source_file: "tools/express_attrs.py"
type: "code"
community: "Fixture Shell Emission"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# express_attrs.py

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tools/express_attrs.py](vscode://file/C:/Users/3agamawy/fieldgeom/tools/express_attrs.py) · 224 lines

Recent commits:

- 2026-12-03 · `9f2e69ce` · P1.0: verify format sources, add checked entity table

Opening comment:

```python
"""Extract entity attribute orders from EXPRESS long-form schema files.

The STEP reader's entity table (src/step/entity_table.inc) states, for each entity it
understands, the supertypes and the entity's own explicit attributes in order. Those are facts
about the format. This script reads them from public EXPRESS schema files so that the table can
be checked against the schemas instead of against memory.

Usage:
  python tools/express_attrs.py show  <schema.exp> [<schema.exp> ...] -- ENTITY [ENTITY ...]
  python tools/express_attrs.py check <entity_table.inc> <schema.exp> [<schema.exp> ...]

"show" prints supertypes, own attributes and the full attribute order (the order of the
parameters in an exchange file) for each entity, and says where the schemas disagree.
"check" compares every FG_ENTITY line of the table with every schema and exits with 1 on a
mismatch. An entity that a schema does not define is reported and is not an error.

The schema files are not part of this repository (see docs/refs/express/ and docs/DECISIONS.md).
"""
```

> [!abstract]- Full source (224 lines)
> ```python
> """Extract entity attribute orders from EXPRESS long-form schema files.
>
> The STEP reader's entity table (src/step/entity_table.inc) states, for each entity it
> understands, the supertypes and the entity's own explicit attributes in order. Those are facts
> about the format. This script reads them from public EXPRESS schema files so that the table can
> be checked against the schemas instead of against memory.
>
> Usage:
>   python tools/express_attrs.py show  <schema.exp> [<schema.exp> ...] -- ENTITY [ENTITY ...]
>   python tools/express_attrs.py check <entity_table.inc> <schema.exp> [<schema.exp> ...]
>
> "show" prints supertypes, own attributes and the full attribute order (the order of the
> parameters in an exchange file) for each entity, and says where the schemas disagree.
> "check" compares every FG_ENTITY line of the table with every schema and exits with 1 on a
> mismatch. An entity that a schema does not define is reported and is not an error.
>
> The schema files are not part of this repository (see docs/refs/express/ and docs/DECISIONS.md).
> """
>
> import re
> import sys
>
>
> def strip_comments(text):
>     out = []
>     i, n, depth = 0, len(text), 0
>     while i < n:
>         two = text[i:i + 2]
>         if two == '(*':
>             depth += 1
>             i += 2
>         elif two == '*)' and depth > 0:
>             depth -= 1
>             i += 2
>         elif depth > 0:
>             i += 1
>         elif two == '--':
>             j = text.find('\n', i)
>             i = n if j < 0 else j
>         elif text[i] == "'":
>             j = text.find("'", i + 1)
>             j = n - 1 if j < 0 else j
>             out.append(text[i:j + 1])
>             i = j + 1
>         else:
>             out.append(text[i])
>             i += 1
>     return ''.join(out)
>
>
> SECTION = re.compile(r'\b(DERIVE|INVERSE|UNIQUE|WHERE)\b', re.I)
> SUBTYPE = re.compile(r'\bSUBTYPE\s+OF\s*\(([^)]*)\)', re.I)
>
>
> class Entity:
>     def __init__(self, name):
>         self.name = name
>         self.supertypes = []
>         self.own = []        # (attribute name, optional flag, type text)
>         self.derived = []    # (supertype, attribute) redeclared as derived: written as "*"
>
>
> def parse_schema(path):
>     with open(path, 'r', encoding='latin-1') as f:
>         text = strip_comments(f.read())
>     entities = {}
>     for m in re.finditer(r'\bENTITY\s+(\w+)(.*?)\bEND_ENTITY\s*;', text, re.S | re.I):
>         ent = Entity(m.group(1).lower())
>         body = m.group(2)
>         head, _, rest = body.partition(';')
>         sm = SUBTYPE.search(head)
>         if sm:
>             ent.supertypes = [s.strip().lower() for s in sm.group(1).split(',') if s.strip()]
>         sec = SECTION.search(rest)
>         explicit = rest[:sec.start()] if sec else rest
>         for decl in explicit.split(';'):
>             if ':' not in decl:
>                 continue
>             names, _, typ = decl.partition(':')
>             typ = ' '.join(typ.split())
>             optional = typ.upper().startswith('OPTIONAL ')
>             if optional:
>                 typ = typ[9:]
>             for nm in names.split(','):
>                 nm = nm.strip()
>                 if not nm or re.match(r'SELF\s*\\', nm, re.I):
>                     continue     # a redeclared attribute keeps its inherited position
>                 ent.own.append((nm.lower(), optional, typ))
>         dm = re.search(r'\bDERIVE\b(.*?)(\bINVERSE\b|\bUNIQUE\b|\bWHERE\b|$)', rest, re.S | re.I)
>         if dm:
>             for r in re.finditer(r'SELF\s*\\\s*(\w+)\s*\.\s*(\w+)\s*:', dm.group(1), re.I):
>                 ent.derived.append((r.group(1).lower(), r.group(2).lower()))
>         entities[ent.name] = ent
>     return entities
>
>
> def full_order(entities, name, seen=None):
>     """Attributes in exchange-file order: supertypes first, each once, then the entity's own."""
>     seen = set() if seen is None else seen
>     if name in seen or name not in entities:
>         return []
>     seen.add(name)
>     ent = entities[name]
>     out = []
>     for s in ent.supertypes:
>         out += full_order(entities, s, seen)
>     out += [(name, a) for a, _, _ in ent.own]
>     return out
>
>
> def describe(entities, name):
>     ent = entities.get(name)
>     if ent is None:
>         return None
>     return {
>         'supertypes': list(ent.supertypes),
>         'own': [a + ('?' if opt else '') for a, opt, _ in ent.own],
>         'types': [t for _, _, t in ent.own],
>         'full': [a for _, a in full_order(entities, name)],
>         'derived': sorted(set(ent.derived)),
>     }
>
>
> def cmd_show(argv):
>     cut = argv.index('--')
>     schemas, names = argv[:cut], [a.lower() for a in argv[cut + 1:]]
>     parsed = [(p, parse_schema(p)) for p in schemas]
>     for name in names:
>         descs = [(p, describe(e, name)) for p, e in parsed]
>         present = [(p, d) for p, d in descs if d is not None]
>         if not present:
>             print(f'{name}: NOT DEFINED in any schema')
>             continue
>         d0 = present[0][1]
>         same = all(d['supertypes'] == d0['supertypes'] and d['own'] == d0['own'] and
>                    d['full'] == d0['full'] for _, d in present)
>         missing = [p for p, d in descs if d is None]
>         note = '' if same else '   <-- SCHEMAS DIFFER'
>         if missing:
>             note += '   (not in: ' + ', '.join(m.replace('\\', '/').split('/')[-1] for m in missing) + ')'
>         print(f'{name}{note}')
>         for p, d in (present if not same else present[:1]):
>             tag = '' if same else '  [' + p.replace('\\', '/').split('/')[-1] + ']'
>             print(f'  super: {", ".join(d["supertypes"]) or "-"}{tag}')
>             print(f'  own:   {", ".join(d["own"]) or "-"}')
>             print(f'  types: {" | ".join(d["types"]) or "-"}')
>             print(f'  full:  {", ".join(d["full"]) or "-"}')
>             if d['derived']:
>                 print('  derived (written as *): ' + ', '.join(f'{s}.{a}' for s, a in d['derived']))
>     return 0
>
>
> TABLE_LINE = re.compile(r'^\s*FG_ENTITY\(\s*(\w+)\s*,\s*"([^"]*)"\s*,\s*"([^"]*)"\s*\)', re.M)
>
>
> def cmd_check(argv):
>     table_path, schemas = argv[0], argv[1:]
>     with open(table_path, 'r', encoding='utf-8') as f:
>         text = f.read()
>     rows = TABLE_LINE.findall(text)
>     declared = len(re.findall(r'^FG_ENTITY[(]', text, re.M))
>     if not rows or len(rows) != declared:
>         print(f'{table_path}: {declared} FG_ENTITY lines, {len(rows)} understood by this script')
>         return 1
>     bad = 0
>     for path in schemas:
>         ents = parse_schema(path)
>         short = path.replace('\\', '/').split('/')[-1]
>         checked = absent = 0
>         for name, supers, attrs in rows:
>             name = name.lower()
>             want_supers = [s for s in supers.lower().split() if s]
>             want_attrs = [a.rstrip('?') for a in attrs.lower().split() if a]
>             ent = ents.get(name)
>             if ent is None:
>                 absent += 1
>                 continue
>             checked += 1
>             have_attrs = [a for a, _, _ in ent.own]
>             if have_attrs != want_attrs:
>                 bad += 1
>                 print(f'{short}: {name}: attributes {have_attrs} in the schema, {want_attrs} in the table')
>             # The table may list fewer supertypes than a schema (a schema can add abstract ones
>             # that carry no attributes), but every listed one must be a supertype in the schema,
>             # and the attribute order they produce must be the schema's.
>             for s in want_supers:
>                 if s not in ent.supertypes:
>                     bad += 1
>                     print(f'{short}: {name}: {s} is not a supertype in the schema ({ent.supertypes})')
>         # full attribute order through the table's own supertype lists
>         table = {r[0].lower(): ([s for s in r[1].lower().split()],
>                                 [a.rstrip('?') for a in r[2].lower().split()]) for r in rows}
>
>         def table_full(n, seen):
>             if n in seen or n not in table:
>                 return []
>             seen.add(n)
>             out = []
>             for s in table[n][0]:
>                 out += table_full(s, seen)
>             return out + table[n][1]
>
>         for name in table:
>             if name not in ents:
>                 continue
>             have = [a for _, a in full_order(ents, name)]
>             want = table_full(name, set())
>             if have != want:
>                 bad += 1
>                 print(f'{short}: {name}: full order {have} in the schema, {want} from the table')
>         print(f'{short}: {checked} entities checked, {absent} not defined in this schema')
>     print('MISMATCHES:', bad)
>     return 1 if bad else 0
>
>
> def main():
>     if len(sys.argv) < 3 or sys.argv[1] not in ('show', 'check'):
>         print(__doc__)
>         return 2
>     return cmd_show(sys.argv[2:]) if sys.argv[1] == 'show' else cmd_check(sys.argv[2:])
>
>
> if __name__ == '__main__':
>     sys.exit(main())
> ```
<!-- context:end -->

## Connections
- [[Entity]] - `contains` [EXTRACTED]
- [[Extract entity attribute orders from EXPRESS long-form schema files. The STEP…]] - `rationale_for` [EXTRACTED]
- [[P1.0 verify the public format sources and sample terms (entity table 135 entities, no mismatch)]] - `implements` [INFERRED]
- [[Process P6 entity names and attribute orders come from the public EXPRESS schema files (AP203, AP203e2, AP214e3, AP242)]] - `rationale_for` [EXTRACTED]
- [[Sources for the format public EXPRESS schemas, a committee draft, the PDM usage guide, NIST and forum files]] - `references` [EXTRACTED]
- [[cmd_check()]] - `contains` [EXTRACTED]
- [[cmd_show()]] - `contains` [EXTRACTED]
- [[describe()_1]] - `contains` [EXTRACTED]
- [[full_order()]] - `contains` [EXTRACTED]
- [[main()_2]] - `contains` [EXTRACTED]
- [[parse_schema()]] - `contains` [EXTRACTED]
- [[re]] - `imports` [EXTRACTED]
- [[strip_comments()]] - `contains` [EXTRACTED]
- [[sys]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Shell_Emission