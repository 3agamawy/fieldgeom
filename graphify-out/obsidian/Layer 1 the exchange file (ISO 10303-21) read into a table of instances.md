---
source_file: "docs/specs/P1.md"
type: "concept"
community: "Assembly Representation Mapping"
location: "L29"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# Layer 1: the exchange file (ISO 10303-21) read into a table of instances

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP1|docs/specs/P1.md]] › P1 specification: STEP reader › 2. What gets built
> **2.1 Layer 1: the exchange file (ISO 10303-21)**
>
> Reads the text of the file into a table of instances, each with its id, its type name or names, its
> parameters, and its line number.
>
> - The whole token set: instance names (`#12`), keywords, integers, reals, strings with their
>   escape sequences, enumerations (`.T.`), binary literals, omitted (`$`) and derived (`*`)
>   parameters, typed parameters, nested lists, comments.
> - Simple instances and complex instances (several types in one pair of parentheses).
> - The header: file description, file name with the name of the system that wrote the file, and the
>   schema.
> - References to instances defined later in the file.
> - Sections of the newer edition of the format that hold no geometry (anchors, references,
>   signatures) are recognized and reported, not interpreted.
>
> The file is untrusted input. A damaged or hostile file must produce diagnostics, never a crash, a
> hang or unbounded memory use. After a syntax error the reader skips to the end of that instance,
> reports it with its line number, and continues, so one bad line does not lose the file. Instances
> that depended on the bad one are reported as unusable.
>

Open in VS Code: [docs/specs/P1.md:29](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P1.md:29)

Groups it belongs to:

- The three layers of the STEP reader: exchange file, entity meaning, B-rep building and checking: with [[Layer 2 what the entities mean, a table of entity types and attribute orders]], [[Layer 3 building and checking the B-rep (topology and geometry checks, measured tolerance, assembly tree)]]
<!-- context:end -->

## Connections
- [[ExchangeFile]] - `implements` [INFERRED]
- [[Parser_1]] - `implements` [INFERRED]
- [[The file is untrusted input diagnostics, never a crash, a hang or unbounded memory]] - `references` [EXTRACTED]
- [[specsP1]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Assembly_Representation_Mapping