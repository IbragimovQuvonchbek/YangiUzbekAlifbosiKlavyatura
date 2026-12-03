#!/bin/sh
# Yig'ish vositalarini loyiha ichiga tayyorlaydi. Root kerak emas, tizim o'zgarmaydi.
set -eu
cd "$(dirname "$0")/.."
[ -d .venv ] || python3 -m venv .venv
.venv/bin/pip install -q cmake ninja
# Paket ro'yxati loyiha ichida alohida yangilanadi (tizimnikiga tegilmaydi).
mkdir -p .deps/debs .deps/root .deps/lists/partial .deps/cache
APT="-o Dir::State::Lists=$PWD/.deps/lists -o Dir::Cache=$PWD/.deps/cache -o Debug::NoLocking=1"
apt-get $APT update -qq
(cd .deps/debs && apt-get $APT download libibus-1.0-dev libgio-2.0-dev)
for f in .deps/debs/*.deb; do dpkg-deb -x "$f" .deps/root; done
