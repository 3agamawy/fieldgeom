---
source_file: "python/fieldgeom/shapes.py"
type: "code"
community: "Community 377"
location: "L338"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_377
---

# _text()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shapes.py]] · [python/fieldgeom/shapes.py:338](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/shapes.py:338)

```python
def _text(value: str) -> str:
    out = ['"']
    for ch in value:
        code = ord(ch)
        if ch in '"\\':
            out.append("\\" + ch)
        elif ch == "\n":
            out.append("\\n")
        elif ch == "\t":
            out.append("\\t")
        elif code < 0x20 or code == 0x7F or ch == "<":
            out.append(f"\\u00{code:02x}")
        elif 0xD800 <= code <= 0xDFFF:
            out.append("\\ufffd")
        else:
            out.append(ch)
    out.append('"')
    return "".join(out)
```
<!-- context:end -->

## Connections
- [[dot-to_json()]] - `calls` [EXTRACTED]
- [[shapes.py]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_377