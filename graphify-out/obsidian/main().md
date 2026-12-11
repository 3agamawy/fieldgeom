---
source_file: "tools/check_shape_schema.py"
type: "code"
community: "Community 109"
location: "L167"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_109
---

# main()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[check_shape_schema.py]] · [tools/check_shape_schema.py:167](vscode://file/C:/Users/3agamawy/fieldgeom/tools/check_shape_schema.py:167)

```python
def main(repository):
    schema = strict_json(read(os.path.join(repository, "docs", "specs", "shape_v1.schema.json")))
    cases = os.path.join(repository, "tests", "data", "shape_cases")
    groups = [
        ("the shape files of tests/data/shape", os.path.join(repository, "tests", "data", "shape"), True),
        ("the shape files of tests/data/oracle", os.path.join(repository, "tests", "data", "oracle"), True),
        ("the shape files of speedtest/parts", os.path.join(repository, "speedtest", "parts"), True),
        ("the good cases", os.path.join(cases, "good"), True),
        ("the cases the schema refuses", os.path.join(cases, "refused"), False),
        ("the cases only the reader refuses", os.path.join(cases, "refused_by_reader"), True),
    ]
    wrong = 0
    for what, folder, valid in groups:
        files = sorted(glob.glob(os.path.join(folder, "*.shape.json")))
        if not files:
            print("no files in " + folder)
            wrong += 1
        as_wanted = 0
        for path in files:
            found = check_text(read(path), schema)
            if valid == (not found):
                as_wanted += 1
                continue
            wrong += 1
            print(os.path.basename(path) + ": " + ("; ".join(found[:3]) if found else "is valid, and must be refused"))
        print("[ measured ] %s: %d of %d %s" % (what, as_wanted, len(files), "valid" if valid else "refused"))
    return 1 if wrong else 0
```
<!-- context:end -->

## Connections
- [[check_shape_schema.py]] - `contains` [EXTRACTED]
- [[check_text()]] - `calls` [EXTRACTED]
- [[glob]] - `calls` [EXTRACTED]
- [[read()_1]] - `calls` [EXTRACTED]
- [[strict_json()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_109