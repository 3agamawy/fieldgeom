---
source_file: "python/test_readme.py"
type: "code"
community: "Community 32"
location: "L22"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_32
---

# example()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[test_readme.py]] · [python/test_readme.py:22](vscode://file/C:/Users/3agamawy/fieldgeom/python/test_readme.py:22)

````python
def example(name, language):
    """The fenced block that follows the marker <!-- readme-example: name -->."""
    found = re.search(
        r"<!-- readme-example: " + re.escape(name) + r" -->\s*```" + language + r"\n(.*?)\n```",
        readme, re.S)
    assert found, "the README has no example called " + name
    return found.group(1) + "\n"
````
<!-- context:end -->

## Connections
- [[The fenced block that follows the marker !-- readme-example name --.]] - `rationale_for` [EXTRACTED]
- [[test_readme.py]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_32