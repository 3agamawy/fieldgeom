---
source_file: "tools/check_view.sh"
type: "code"
community: "Community 191"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_191
---

# check_view.sh

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tools/check_view.sh](vscode://file/C:/Users/3agamawy/fieldgeom/tools/check_view.sh) · 44 lines

Recent commits:

- 2026-12-06 · `098ece88e` · fg view: shaded surface for shape files, legends with scales, layout
- 2026-12-03 · `b3f32cb1a` · tools: headless check of view pages, census over a set of model files

Opening comment:

```bash
# Opens pages written by `fg view` in a headless browser and prints what each page says about
# itself (status, edges, segments, placed parts, picked edge, panels that cover each other). With
# -s it also takes a picture, with -w it sets the size of the page (default 1400,900).
#   tools/check_view.sh [-s <folder for pictures>] [-w <width>,<height>]
#                       <page.html[#colour=..&pick=..]>...
# Needs Microsoft Edge. A check by hand, not a test: the build machines may have no browser.
# With FG_GPU=1 the page is drawn by the real graphics card: use it with #turn=60 for timings.
```

> [!abstract]- Full source (44 lines)
> ```bash
> #!/usr/bin/env bash
> # Opens pages written by `fg view` in a headless browser and prints what each page says about
> # itself (status, edges, segments, placed parts, picked edge, panels that cover each other). With
> # -s it also takes a picture, with -w it sets the size of the page (default 1400,900).
> #   tools/check_view.sh [-s <folder for pictures>] [-w <width>,<height>]
> #                       <page.html[#colour=..&pick=..]>...
> # Needs Microsoft Edge. A check by hand, not a test: the build machines may have no browser.
> # With FG_GPU=1 the page is drawn by the real graphics card: use it with #turn=60 for timings.
> set -u
> edge="/c/Program Files (x86)/Microsoft/Edge/Application/msedge.exe"
> [ -x "$edge" ] || { echo "Microsoft Edge was not found at $edge" >&2; exit 1; }
> shots=""
> size="1400,900"
> while :; do
>   case "${1:-}" in
>     -s) shots="$2"; shift 2; mkdir -p "$shots" ;;
>     -w) size="$2"; shift 2 ;;
>     *) break ;;
>   esac
> done
> profile="$(mktemp -d)"
> common=(--headless=new "--user-data-dir=$(cygpath -m "$profile")" "--window-size=$size" --hide-scrollbars)
> if [ "${FG_GPU:-}" != 1 ]; then
>   # Virtual time lets the page settle, but it also stops the page's own clock.
>   common+=(--enable-unsafe-swiftshader --virtual-time-budget=4000)
> fi
> bad=0
> number=0
> for page in "$@"; do
>   file="${page%%#*}"
>   hash=""; [ "$file" != "$page" ] && hash="#${page#*#}"
>   url="file:///$(cygpath -m "$(realpath "$file")")$hash"
>   body="$("$edge" "${common[@]}" --dump-dom "$url" 2>/dev/null | grep -o '<body[^>]*>' | head -1)"
>   echo "$(basename "$file")$hash: ${body:-no page}"
>   case "$body" in *'data-fg-status="ok"'*) ;; *) bad=1 ;; esac
>   case "$body" in *'data-fg-overlaps="none"'*) ;; *) bad=1 ;; esac
>   if [ -n "$shots" ]; then
>     number=$((number + 1))
>     "$edge" "${common[@]}" \
>       --screenshot="$(cygpath -m "$shots")/$(basename "$file")-${size/,/x}-$number.png" "$url" >/dev/null 2>&1
>   fi
> done
> rm -rf "$profile"
> exit $bad
> ```
<!-- context:end -->

## Connections
- [[check_view.sh script]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_191