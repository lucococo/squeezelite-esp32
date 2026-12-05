#!/bin/bash
# Build Lucaudio firmware variants inside the ESP-IDF docker image.
# Usage:
#   cd to the LucaudioESP32 repo root (so git works inside the container), then:
#   docker run --rm -v "${PWD}:/repo" -w /repo/Software/squeezelite-esp32 sle118/squeezelite-esp32-idfv448:4.4.8 bash tools-lucaudio/build_variants.sh [8MB] [4MB]
git config --global --add safe.directory '*'
variants="${*:-8MB 4MB}"
rc=0
for v in $variants; do
  case $v in
    8MB) cfg=build-scripts/Lucaudio-sdkconfig.defaults ;;
    4MB)  cfg=build-scripts/Lucaudio-4MB-sdkconfig.defaults ;;
    *) echo "unknown variant $v"; rc=1; continue ;;
  esac
  dir=build_$v
  mkdir -p $dir
  # copy only when the defaults changed, then force reconfigure
  if ! cmp -s "$cfg" $dir/sdkconfig.src; then cp "$cfg" $dir/sdkconfig; cp "$cfg" $dir/sdkconfig.src; fi
  idf.py -B $dir -D SDKCONFIG=$dir/sdkconfig reconfigure build > $dir/build.log 2>&1
  r=$?
  echo "== $v: exit $r"
  grep -E "too small|FAILED|error:|Project build complete" $dir/build.log | head -5
  [ $r -ne 0 ] && rc=$r
done
exit $rc
