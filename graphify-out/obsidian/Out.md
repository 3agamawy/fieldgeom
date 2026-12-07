---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Expected Geometry Data"
location: "L1384"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Geometry_Data
---

# Out

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1384](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1384)

```python
class Out:
    def __init__(self, directory):
        self.directory = directory
        self.blocks = []
        self.count = 0

    def file(self, name, group, text, instances, parts=(), occurrences=(), diags=(),
             exact_codes=True):
        with open(os.path.join(self.directory, name), 'w', newline='\n', encoding='ascii') as f:
            f.write(text)
        b = ['  {%s, %s, %s, %d,' % (cstr(name), cstr(group), 'true' if exact_codes else 'false',
                                     instances)]
        b.append('   {')
        b.extend(dump_part(p) for p in parts)
        b.append('   },')
        b.append('   {%s},' % ',\n    '.join('{%s, %s, %s}' % (cstr(path), cstr(part), frame12(f))
                                             for (path, part, f) in occurrences))
        b.append('   {%s}},' % ', '.join('{%s, %d, %d, %d}' % (cstr(c), i, ln, n)
                                         for (c, i, ln, n) in diags))
        self.blocks.append('\n'.join(b))
        self.count += 1

    def finish(self):
        with open(os.path.join(self.directory, 'expected_models.inc'), 'w', newline='\n',
                  encoding='ascii') as f:
            f.write('// Written by tools/gen_step_fixtures.py. Do not edit: change the generator '
                    'and run it again.\n// One entry per test file: what a correct reader holds '
                    'after reading it. Numbers are\n// hexadecimal so that nothing is lost in '
                    'writing them. Each entry is the argument of a\n// macro, so that the reader '
                    'of this file can make one statement of each: as a single\n// initializer '
                    'the table is more than MSVC compiles.\n')
            for block in self.blocks:
                f.write('FG_EXPECTED_FILE(\n%s\n)\n' % block.rstrip(','))
```
<!-- context:end -->

## Connections
- [[dot-__init__()_6]] - `method` [EXTRACTED]
- [[dot-file()]] - `method` [EXTRACTED]
- [[dot-finish()_3]] - `method` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[main()_5]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Geometry_Data