---
source_file: "tools/express_attrs.py"
type: "code"
community: "Fixture Shell Emission"
location: "L216"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# main()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[express_attrs.py]] · [tools/express_attrs.py:216](vscode://file/C:/Users/3agamawy/fieldgeom/tools/express_attrs.py:216)

```python
def main():
    if len(sys.argv) < 3 or sys.argv[1] not in ('show', 'check'):
        print(__doc__)
        return 2
    return cmd_show(sys.argv[2:]) if sys.argv[1] == 'show' else cmd_check(sys.argv[2:])
```
<!-- context:end -->

## Connections
- [[cmd_check()]] - `calls` [EXTRACTED]
- [[cmd_show()]] - `calls` [EXTRACTED]
- [[express_attrs.py]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Shell_Emission