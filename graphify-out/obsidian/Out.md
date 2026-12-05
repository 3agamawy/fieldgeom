---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Model Dump Functions"
location: "L1041"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Model_Dump_Functions
---

# Out

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1041](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1041)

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
                    'writing them.\n')
            f.write('\n'.join(self.blocks))
            f.write('\n')
```
<!-- context:end -->

## Connections
- [[dot-__init__()_6]] - `method` [EXTRACTED]
- [[dot-file()]] - `method` [EXTRACTED]
- [[dot-finish()_1]] - `method` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[main()_6]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Model_Dump_Functions