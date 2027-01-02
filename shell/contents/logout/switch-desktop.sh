#!/bin/sh
# Switch this Plasma session from Bigscreen to the regular Plasma Desktop.
set -u

if [ -x "$HOME/.local/bin/plasma-bigscreen-swap-session" ]; then
    exec "$HOME/.local/bin/plasma-bigscreen-swap-session" desktop
fi
exec /usr/bin/plasma-bigscreen-swap-session desktop
