#!/bin/sh
# Seeds /config with the default .conf files on first run, then starts the given command.
set -e
mkdir -p /config /logs
for f in authserver worldserver playerbots; do
    if [ ! -f "/config/$f.conf" ]; then
        cp "/opt/wow/etc/$f.conf.dist" "/config/$f.conf"
        echo "Created /config/$f.conf from the default template"
    fi
done
exec "$@"
