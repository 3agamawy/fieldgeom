---
source_file: "include/fieldgeom/brep/fingerprint.h"
type: "code"
community: "Community 145"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_145
---

# brep/fingerprint.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/brep/fingerprint.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/fingerprint.h) · 42 lines

Recent commits:

- 2026-12-07 · `eefd9f54` · The fingerprint of a part: its field equation and a code

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The fingerprint of a part (docs/DECISIONS.md, U30): the implicit equation of its field, written
// in a frame that the part itself gives, and a short code made from all its numbers.
//
// Moving or turning the part changes neither. A change of 0.001 mm or more in the part changes the
// code. A mirrored part has another code, unless it is the same part turned round. The order of the
// file, its unit, and where a closed face has its seam do not matter. A face that is cut into other
// pieces does: that is the same shape described in another way, and it gets another code.
```

> [!abstract]- Full source (42 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The fingerprint of a part (docs/DECISIONS.md, U30): the implicit equation of its field, written
> // in a frame that the part itself gives, and a short code made from all its numbers.
> //
> // Moving or turning the part changes neither. A change of 0.001 mm or more in the part changes the
> // code. A mirrored part has another code, unless it is the same part turned round. The order of the
> // file, its unit, and where a closed face has its seam do not matter. A face that is cut into other
> // pieces does: that is the same shape described in another way, and it gets another code.
> #pragma once
>
> #include <cstdint>
> #include <string>
> #include <string_view>
>
> #include "fieldgeom/brep/model.h"
>
> namespace fg::brep {
>
> struct Fingerprint {
>   std::string code;  // "FG1-" and 128 bits in hexadecimal. Not complete: "FG1-PART-" and the same
>   bool complete = false;  // false: something of the part is not in the equation
>   std::string missing;    // what, when it is not complete
>   std::string equation;   // the text, with the code in it
>   Frame3 frame;           // the part's own frame, in the coordinates of the model
> };
>
> // The numbers are compared on a grid of this step, in mm. When two features move by 0.001 mm
> // against each other, one of them moves by at least 0.0005 mm, and by at least 0.00028 mm along one
> // axis. It is no round number, so that the sizes people choose do not lie between two steps.
> inline constexpr double kFingerprintStep = 0.00020123;
>
> // Model::solids[solid] must exist. brep::check() must have run: it says whether the shells close.
> Fingerprint fingerprint(const Model& model, std::uint32_t solid);
>
> // One solid alone, with the coordinates it has in `frame`.
> Model in_frame(const Model& model, std::uint32_t solid, const Frame3& frame);
>
> // The solid an equation describes. False: `why` says what is wrong with the text.
> bool read_equation(std::string_view text, Model& out, std::string& why);
>
> }  // namespace fg::brep
> ```
<!-- context:end -->

## Connections
- [[Fingerprint]] - `contains` [EXTRACTED]
- [[Model_5]] - `imports` [EXTRACTED]
- [[brepfingerprint.cpp]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[fgfingerprint.cpp]] - `imports` [EXTRACTED]
- [[fingerprint_test.cpp]] - `imports` [EXTRACTED]
- [[fingerprint_text.h]] - `imports` [EXTRACTED]
- [[string_81]] - `imports` [EXTRACTED]
- [[string_view_33]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_145