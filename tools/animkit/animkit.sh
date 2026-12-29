#!/usr/bin/env bash
#
# animkit -- the narrated animations of all three courses (Java, C++ and C).
#
#   tools/animkit/animkit.sh build <slug>...   docs/animation.html and its narration, for every
#                                              version of a structure in every language
#   tools/animkit/animkit.sh pages <slug>...   the same without voicing anything
#   tools/animkit/animkit.sh controls          the newest theme and audio controls in every page
#   tools/animkit/animkit.sh check             every page has the audio switch and the themes
#   tools/animkit/animkit.sh guides <slug>...  README.md, the explained story and its pictures, for the
#                                              projects without documents of their own ("guides all")
#   tools/animkit/animkit.sh missing           structures that still have no story
#
# One story, stories/<slug>.py, makes the pages of all versions and languages. It uses videokit's
# Python environment ($VIDEOKIT_HOME, default ~/.cache/videokit), which is set up on first use.
set -euo pipefail
HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
JAVA="$(cd "$HERE/../../dsa-gradle-java/tools" && pwd)"
"$JAVA/videokit/videokit.sh" help >/dev/null
export VIDEOKIT_HOME="${VIDEOKIT_HOME:-$HOME/.cache/videokit}"
PYTHONPATH="$HERE:$JAVA/dskit:$JAVA/videokit" exec "$VIDEOKIT_HOME/venv/bin/python" "$HERE/animkit.py" "$@"
