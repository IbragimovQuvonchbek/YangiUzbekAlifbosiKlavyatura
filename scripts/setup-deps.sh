#!/bin/sh
# Yig'ish vositalarini loyiha ichiga tayyorlaydi. Root kerak emas, tizim o'zgarmaydi.
set -eu
cd "$(dirname "$0")/.."
[ -d .venv ] || python3 -m venv .venv
.venv/bin/pip install -q cmake ninja
mkdir -p .deps/debs .deps/root
(cd .deps/debs && apt-get download libibus-1.0-dev libglib2.0-dev)
for f in .deps/debs/*.deb; do dpkg-deb -x "$f" .deps/root; done
