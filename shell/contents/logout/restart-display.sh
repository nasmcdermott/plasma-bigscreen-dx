#!/bin/sh
# Restart the TV/display by powering it off, waiting briefly, then powering it
# back on. Supports CEC (cec-policy, preferred when available) and DDC/CI
# (ddcutil, used for displays without CEC or as a fallback). Force one path
# with RESTART_DISPLAY_METHOD=cec or RESTART_DISPLAY_METHOD=ddc.
set -u

log() {
    logger -t bigscreen-restart-display "$*" 2>/dev/null || true
}

POLICY=/usr/local/lib/cec-livingroom/cec-policy
if [ ! -x "$POLICY" ]; then
    POLICY=/usr/local/bin/cec-policy
fi
if [ ! -x "$POLICY" ]; then
    POLICY=""
fi

DDCUTIL=$(command -v ddcutil 2>/dev/null || true)
if [ -z "$DDCUTIL" ] && [ -x /usr/bin/ddcutil ]; then
    DDCUTIL=/usr/bin/ddcutil
fi

METHOD=${RESTART_DISPLAY_METHOD:-auto}
OFF_SECONDS=${RESTART_DISPLAY_OFF_SECONDS:-2}
DDC_WAKE_TRIES=${RESTART_DISPLAY_DDC_WAKE_TRIES:-20}

cec_standby() {
    [ -n "$POLICY" ] || return 1
    "$POLICY" standby --reason manual >/dev/null 2>&1
}

cec_wake() {
    [ -n "$POLICY" ] || return 1
    "$POLICY" wake --reason manual >/dev/null 2>&1
}

ddc_displays() {
    [ -n "$DDCUTIL" ] || return 1
    "$DDCUTIL" detect --brief 2>/dev/null | awk '$1 == "Display" { print $2 }'
}

# Set the MCCS Power Mode (VCP 0xD6) on every valid DDC/CI display.
# Values: 01 = on, 02 = standby, 04 = off.
ddc_power_mode() {
    mode="$1"
    [ -n "$DDCUTIL" ] || return 1
    displays=$(ddc_displays 2>/dev/null || true)
    if [ -z "$displays" ]; then
        # No display was enumerated as valid by detect; try the default
        # display anyway in case detect output is unusual.
        "$DDCUTIL" setvcp d6 "$mode" >/dev/null 2>&1
        return $?
    fi
    ok=0
    for display in $displays; do
        if "$DDCUTIL" --display "$display" setvcp d6 "$mode" >/dev/null 2>&1; then
            ok=1
        fi
    done
    [ "$ok" -eq 1 ]
}

ddc_off() {
    ddc_power_mode 04 || ddc_power_mode 02
}

ddc_wake_retries() {
    i=1
    while [ "$i" -le "$DDC_WAKE_TRIES" ]; do
        if ddc_power_mode 01; then
            return 0
        fi
        sleep 1
        i=$((i + 1))
    done
    return 1
}

if [ "$METHOD" != "ddc" ] && [ -n "$POLICY" ]; then
    log "turning TV off, then back on via CEC"
    if cec_standby; then
        sleep "$OFF_SECONDS"
        if cec_wake; then
            log "restart display complete via CEC"
            exit 0
        fi
        log "CEC wake failed"
        if [ "$METHOD" = "cec" ]; then
            exit 1
        fi
        # TV was switched off; try DDC power-on as a fallback.
        if [ -n "$DDCUTIL" ] && ddc_wake_retries; then
            log "restart display complete via DDC wake fallback"
            exit 0
        fi
        exit 1
    fi
    log "CEC standby failed"
    if [ "$METHOD" = "cec" ]; then
        exit 1
    fi
fi

if [ "$METHOD" != "cec" ] && [ -n "$DDCUTIL" ]; then
    log "restarting display via DDC/CI"
    if ddc_off; then
        sleep "$OFF_SECONDS"
        if ddc_wake_retries; then
            log "restart display complete via DDC/CI"
            exit 0
        fi
        log "DDC power-on failed"
    else
        log "DDC power-off unavailable (no DDC/CI display or unsupported VCP d6)"
    fi
fi

log "could not restart display (no working CEC or DDC/CI path)"
exit 1
