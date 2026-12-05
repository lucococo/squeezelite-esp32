#!/bin/bash
# Rebuild the full web UI (components/wifi-manager/webapp) inside the ESP-IDF docker image.
# Regenerates webapp/dist, webapp/webpack.c and webapp/webapp.cmake (re-run after each upstream rebase).
# Usage, from the LucaudioESP32 repo root:
#   docker run --rm -v "${PWD}:/repo" -v lucaudio_webapp_node_modules:/repo/Software/squeezelite-esp32/components/wifi-manager/webapp/node_modules \
#     -w /repo/Software/squeezelite-esp32 sle118/squeezelite-esp32-idfv448:4.4.8 bash tools-lucaudio/build_webapp.sh [install]
set -o pipefail
cd components/wifi-manager/webapp || exit 1
if [ "$1" = "install" ] || [ ! -d node_modules/webpack ]; then
  echo "== npm install"
  npm install --no-audit --no-fund 2>&1 | tail -40 || exit 2
fi
echo "== npm run build"
npm run build 2>&1 | tail -60
