#!/bin/sh
# Engine'ni alohida IBus nusxasida tekshiradi: ish stolidagi klaviaturaga tegmaydi.
set -eu
cd "$(dirname "$0")/.."
if [ "${1:-}" != --inside ]; then
    T=$(mktemp -d)
    trap 'rm -rf "$T"' EXIT
    mkdir -m 700 "$T/run"
    env -u WAYLAND_DISPLAY -u DISPLAY GVFS_DISABLE_FUSE=1 XDG_CONFIG_HOME="$T/cfg" XDG_CACHE_HOME="$T/cache" \
        XDG_RUNTIME_DIR="$T/run" IBUS_ADDRESS="unix:path=$T/run/ibus.sock" \
        timeout 120 dbus-run-session -- "$PWD/scripts/test-engine.sh" --inside 2>"$T/log" ||
        { cat "$T/log" >&2; exit 1; }
    exit 0
fi
SOCK=${IBUS_ADDRESS#unix:path=}
ibus-daemon --address="$IBUS_ADDRESS" --panel disable --config disable --emoji-extension disable >/dev/null &
DAEMON=$!
timeout 5 sh -c 'until [ -S "$0" ]; do :; done' "$SOCK"
./build/ibus-engine-uzbek-new --dev >/dev/null &
ENGINE=$!
trap 'kill $ENGINE $DAEMON 2>/dev/null || true' EXIT
/usr/bin/python3 -I linux/test_engine.py
