---
source_file: "tools/check_view.sh"
type: "code"
community: "View Check Script"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/View_Check_Script
---

# check_view.sh

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tools/check_view.sh](vscode://file/C:/Users/3agamawy/fieldgeom/tools/check_view.sh) · 29 lines

Recent commits:

- 2026-12-03 · `b3f32cb` · tools: headless check of view pages, census over a set of model files

Opening comment:

```bash
# Opens pages written by `fg view` in a headless browser and prints what each page says about
# itself (status, edges, segments, placed parts, picked edge). With -s it also takes a picture.
#   tools/check_view.sh [-s <folder for pictures>] <page.html[#colour=..&pick=..]>...
# Needs Microsoft Edge. A check by hand, not a test: the build machines may have no browser.
```

> [!abstract]- Full source (29 lines)
> ```bash
> #!/usr/bin/env bash
> # Opens pages written by `fg view` in a headless browser and prints what each page says about
> # itself (status, edges, segments, placed parts, picked edge). With -s it also takes a picture.
> #   tools/check_view.sh [-s <folder for pictures>] <page.html[#colour=..&pick=..]>...
> # Needs Microsoft Edge. A check by hand, not a test: the build machines may have no browser.
> set -u
> edge="/c/Program Files (x86)/Microsoft/Edge/Application/msedge.exe"
> [ -x "$edge" ] || { echo "Microsoft Edge was not found at $edge" >&2; exit 1; }
> shots=""
> if [ "${1:-}" = "-s" ]; then shots="$2"; shift 2; mkdir -p "$shots"; fi
> profile="$(mktemp -d)"
> bad=0
> for page in "$@"; do
>   file="${page%%#*}"
>   hash=""; [ "$file" != "$page" ] && hash="#${page#*#}"
>   url="file:///$(cygpath -m "$(realpath "$file")")$hash"
>   body="$("$edge" --headless=new --user-data-dir="$profile" --enable-unsafe-swiftshader \
>     --virtual-time-budget=4000 --window-size=1400,900 --dump-dom "$url" 2>/dev/null |
>     grep -o '<body[^>]*>' | head -1)"
>   echo "$(basename "$file")$hash: ${body:-no page}"
>   case "$body" in *'data-fg-status="ok"'*) ;; *) bad=1 ;; esac
>   if [ -n "$shots" ]; then
>     "$edge" --headless=new --user-data-dir="$profile" --enable-unsafe-swiftshader \
>       --virtual-time-budget=4000 --window-size=1400,900 \
>       --screenshot="$(cygpath -m "$shots")/$(basename "$file").png" "$url" >/dev/null 2>&1
>   fi
> done
> rm -rf "$profile"
> exit $bad
> ```
<!-- context:end -->

## Connections
- [[check_view.sh script]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/View_Check_Script