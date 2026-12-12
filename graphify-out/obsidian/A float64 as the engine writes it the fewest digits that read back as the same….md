---
source_file: "python/fieldgeom/shapes.py"
type: "rationale"
community: "Community 377"
location: "L316"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_377
---

# A float64 as the engine writes it: the fewest digits that read back as the same…

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[shapes.py|python/fieldgeom/shapes.py]] · [python/fieldgeom/shapes.py:316-335](vscode://file/C:/Users/3agamawy/fieldgeom/python/fieldgeom/shapes.py:316)

```python
    """A float64 as the engine writes it: the fewest digits that read back as the same number, in
    plain or in exponent form, whichever is shorter (plain when they are the same length)."""
    if value == 0.0:
        return "-0" if math.copysign(1.0, value) < 0.0 else "0"
    sign, digits, exponent = Decimal(repr(value)).as_tuple()
    digits = "".join(str(d) for d in digits)
    stripped = digits.rstrip("0")
    exponent += len(digits) - len(stripped)
    digits = stripped
    point = len(digits) + exponent  # where the decimal point sits, counted from the first digit
    if exponent >= 0:
        plain = digits + "0" * exponent
    elif point > 0:
        plain = digits[:point] + "." + digits[point:]
    else:
        plain = "0." + "0" * -point + digits
    power = point - 1
    short = digits[0] + ("." + digits[1:] if len(digits) > 1 else "")
    short += "e" + ("-" if power < 0 else "+") + f"{abs(power):02d}"
    return ("-" if sign else "") + (plain if len(plain) <= len(short) else short)
```
<!-- context:end -->

## Connections
- [[_number()]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_377