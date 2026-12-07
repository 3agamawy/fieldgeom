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

From [[fgview_page.html|apps/fg/view_page.html]] · [apps/fg/view_page.html:704-728](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_page.html:704)

```html
          const tone = flat ? mix(...(d < 0 ? INSIDE : OUTSIDE), 0.5) : distanceColour(d);
          c = mix(tone, [20, 23, 28], ((px >> 2) + (py >> 2)) % 2 ? 0.5 : 0.12);
        }
      } else if (layer === 'distance') {
        const d = (s.value[k00] * (1 - fx) + s.value[k10] * fx) * (1 - fy) +
                  (s.value[k01] * (1 - fx) + s.value[k11] * fx) * fy;
        c = distanceColour(d);
        const f = Math.abs(d) / sliceStep;
        if (Math.abs(f - Math.round(f)) * sliceStep < line) c = mix(c, [20, 23, 28], 0.4);
        if (Math.abs(d) < 1.5 * line) c = [255, 255, 255];
      } else if (layer === 'bound') {
        // The largest bound of the four samples around: a bound is never drawn smaller than it is.
        c = boundColour(Math.max(s.bound[k00], s.bound[k10], s.bound[k01], s.bound[k11])) ||
            CHEQUER(px, py);
      } else if (layer === 'status') {
        c = STATUS_COLOUR[s.status[near]] || STATUS_COLOUR[2];
      } else {
        c = s.patch[near] ? hue(s.patch[near]) : [60, 62, 70];
      }
      const o = (py * w + px) * 4;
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