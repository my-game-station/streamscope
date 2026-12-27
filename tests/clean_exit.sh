#!/bin/bash
# Every end of a session must have status 0 and leave no file behind. Needs a GPU, vkcube and pipewire.
#   clean_exit.sh STREAMSCOPE [ROUNDS [OPTION...]]     options go to Streamscope: --prefer-vk-device 10de:2204
# An empty shader cache keeps the shader thread busy, as in a first or short session. The nested
# backend runs inside a headless Streamscope, so nothing appears on the desktop.
set -u
streamscope=$(realpath "$1") rounds=${2:-20}; shift; shift
ulimit -c 0
dir=$(mktemp -d); mkdir -m 700 "$dir/run" "$dir/hl"
export XDG_RUNTIME_DIR=$dir/run XDG_CONFIG_HOME=$dir XDG_CACHE_HOME=$dir XDG_DATA_HOME=$dir
export MYGS_STREAMSCOPE=1 __GL_SHADER_DISK_CACHE_PATH=$dir/shaders MESA_SHADER_CACHE_DIR=$dir/shaders
unset DISPLAY WAYLAND_DISPLAY
cat > "$dir/pipewire.conf" <<'C'
context.properties = { core.daemon = true core.name = pipewire-0 support.dbus = false }
context.spa-libs = { support.* = support/libspa-support audio.convert.* = audioconvert/libspa-audioconvert }
context.modules = [
 { name = libpipewire-module-protocol-native } { name = libpipewire-module-metadata }
 { name = libpipewire-module-client-node } { name = libpipewire-module-adapter }
 { name = libpipewire-module-access args = { access.socket = { pipewire-0 = "unrestricted" } } }
 { name = libpipewire-module-link-factory }
]
C
pipewire -c "$dir/pipewire.conf" > "$dir/pipewire.log" 2>&1 & pipewire=$!
for _ in $(seq 50); do [ -S "$dir/run/pipewire-0" ] && break; sleep .1; done
size="-W 1920 -H 1080 -w 1920 -h 1080 -r 60 $*"
setsid "$streamscope" --backend headless --expose-wayland $size -- sh -c "echo \$WAYLAND_DISPLAY > '$dir/desktop'; exec sleep 3600" > "$dir/desktop.log" 2>&1 & desktop=$!
for _ in $(seq 100); do [ -s "$dir/desktop" ] && break; sleep .1; done
files() { find "$dir/run" "$dir/hl" | grep -vE "gamescope-[0-9]+(-ei)?(\.lock)?$|/dconf" | sort; }
failed=0
for backend in headless wayland; do for end in game close; do
  bad=0; before=$(files)
  for _ in $(seq "$rounds"); do
    rm -rf "$dir/shaders"; mkdir -p "$dir/shaders"
    [ $backend = wayland ] && shell="WAYLAND_DISPLAY=$(cat "$dir/desktop")" || shell="-u WAYLAND_DISPLAY"
    [ $end = game ] && game="vkcube --c 20" || game=vkcube
    env $shell MYGS_STREAMSCOPE_HIGHLIGHT_SOCKET="$dir/hl/socket" \
      setsid "$streamscope" --backend $backend --expose-wayland $size -- $game > "$dir/log" 2>&1 & pid=$!
    [ $end = close ] && { sleep 1.5; kill -TERM $pid; } 2>/dev/null
    ( sleep 30; kill -KILL -- -$pid ) 2>/dev/null & limit=$!
    wait $pid; status=$?; kill $limit 2>/dev/null; wait $limit 2>/dev/null
    kill -KILL -- -$pid 2>/dev/null
    if [ $status != 0 ]; then bad=$((bad+1)); echo "status $status: $(grep -a -A3 'fatal signal' "$dir/log" | tr '\n' ' ' | cut -c1-300)"; fi
    grep -qa "Primary child shut down\|vkcube\|swapchain" "$dir/log" || { bad=$((bad+1)); echo "the game never started"; }
  done
  left=$(comm -13 <(echo "$before") <(files))
  [ -z "$left" ] || { bad=$((bad+1)); echo "left behind: $left"; }
  echo "$backend, ended by the $end: $bad of $rounds not clean"; failed=$((failed+bad))
done; done 2> >(grep -v "core dumped\|Segmentation\|Aborted\|Terminated\|Killed" >&2)
kill -TERM -- -$desktop; wait $desktop 2>/dev/null; kill $pipewire; wait $pipewire 2>/dev/null
rm -rf "$dir"
[ $failed = 0 ]
