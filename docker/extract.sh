#!/bin/sh
# One-time game data extraction from your own 5.4.8 (build 18414) enUS client.
# Mount the client folder (the one that contains Data/) at /client and an empty folder at /data.
# mmaps generation takes several hours.
set -e
cd /client
if [ ! -d Data ]; then
    echo "No Data/ folder in /client - mount your 5.4.8 client folder there." >&2
    exit 1
fi

echo "== 1/3 dbc, maps, cameras =="
mapextractor

echo "== 2/3 vmaps =="
vmap4extractor
mkdir -p vmaps
vmap4assembler Buildings vmaps

echo "== 3/3 mmaps (slow) =="
mkdir -p mmaps
mmaps_generator

mkdir -p /data
mv dbc maps cameras vmaps mmaps /data/
echo "Done. Game data is in ./data"
