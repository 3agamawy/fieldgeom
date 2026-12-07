---
source_file: "apps/fg/view_page.html"
type: "concept"
community: "Community 11"
location: "L704"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_11
---

# The page writes its counts and status into data attributes of the body for checks from outside

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:704-708](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:704)

```html
      data[o] = c[0]; data[o + 1] = c[1]; data[o + 2] = c[2]; data[o + 3] = 255;
    }
  }
  return { w, h, data, smooth };
}
```
<!-- context:end -->

## Connections
- [[ViewStats]] - `conceptually_related_to` [INFERRED]
- [[fgview_page.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_11