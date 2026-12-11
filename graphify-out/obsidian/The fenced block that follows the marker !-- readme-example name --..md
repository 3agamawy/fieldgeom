---
source_file: "python/test_readme.py"
type: "rationale"
community: "Community 32"
location: "L23"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_32
---

# The fenced block that follows the marker <!-- readme-example: name -->.

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[test_readme.py|python/test_readme.py]] · [python/test_readme.py:23-28](vscode://file/C:/Users/3agamawy/fieldgeom/python/test_readme.py:23)

````python
    """The fenced block that follows the marker <!-- readme-example: name -->."""
    found = re.search(
        r"<!-- readme-example: " + re.escape(name) + r" -->\s*```" + language + r"\n(.*?)\n```",
        readme, re.S)
    assert found, "the README has no example called " + name
    return found.group(1) + "\n"
````
<!-- context:end -->

## Connections
- [[example()]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_32