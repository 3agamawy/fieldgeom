---
source_file: "docs/reports/FINGERPRINT.md"
type: "document"
community: "Community 229"
location: "L68"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_229
---

# Parts designed here: one formula

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[FINGERPRINT_4|docs/reports/FINGERPRINT.md]] › The fingerprint of a part
> **Parts designed here: one formula**
>
> A shape file is a field from the start, so nothing has to be worked out (U32). `fg fingerprint
> part.shape.json --equation` prints it, and `fg view` shows it. A block with a hole:
>
> ```
> f(x, y, z) =
>   max(  # block with hole
>     max(abs(x) - 20, abs(y) - 15, abs(z) - 6),  # block
>     -max(sqrt(x^2 + y^2) - 5, abs(z) - 10)  # drill
>   )
> ```
>
> Below 0 inside, 0 on the surface, above 0 outside. Measured on five designs, one of them with every
> kind of piece that has a formula:
>
> | What | Result |
> |---|---|
> | Moved or turned | 500 of 500: the same code, and the same formula when the whole part is moved |
> | A number 0.001 mm larger or smaller | 364 of 364: another code |
> | The text of the formula against the engine | the same side at 17,098 points, and at 35,635 points 0.001 mm from the surface |
>
> Its distances can be too small, never too large. So can the engine's own for a design, and it marks
> them as a bound. A milled test part, built both ways, at 20,000 points against the exact
> distances of its STEP file: the formula was right at 11,015 and the engine on the design at 17,065.
> Both were too small by up to 6.3 and 5.8 mm at the rest, and had the right side at all. The code is that of the design: the same shape made
> another way, or saved as STEP, has another one. A cone that is grown or shrunk has no formula yet.
>

Open in VS Code: [docs/reports/FINGERPRINT.md:68](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/FINGERPRINT.md:68)
<!-- context:end -->

## Connections
- [[The fingerprint of a part]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_229