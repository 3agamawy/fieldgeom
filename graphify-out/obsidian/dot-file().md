---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Shell Emission"
location: "L1103"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# .file()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1103](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1103)

```python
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
```
<!-- context:end -->

## Connections
- [[Out]] - `method` [EXTRACTED]
- [[cstr()]] - `calls` [EXTRACTED]
- [[dump_part()]] - `calls` [EXTRACTED]
- [[frame12()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Shell_Emission