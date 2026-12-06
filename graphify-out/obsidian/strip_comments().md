---
source_file: "tools/express_attrs.py"
type: "code"
community: "Fixture Shell Emission"
location: "L24"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# strip_comments()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[express_attrs.py]] · [tools/express_attrs.py:24](vscode://file/C:/Users/3agamawy/fieldgeom/tools/express_attrs.py:24)

```python
def strip_comments(text):
    out = []
    i, n, depth = 0, len(text), 0
    while i < n:
        two = text[i:i + 2]
        if two == '(*':
            depth += 1
            i += 2
        elif two == '*)' and depth > 0:
            depth -= 1
            i += 2
        elif depth > 0:
            i += 1
        elif two == '--':
            j = text.find('\n', i)
            i = n if j < 0 else j
        elif text[i] == "'":
            j = text.find("'", i + 1)
            j = n - 1 if j < 0 else j
            out.append(text[i:j + 1])
            i = j + 1
        else:
            out.append(text[i])
            i += 1
    return ''.join(out)
```
<!-- context:end -->

## Connections
- [[express_attrs.py]] - `contains` [EXTRACTED]
- [[parse_schema()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Shell_Emission