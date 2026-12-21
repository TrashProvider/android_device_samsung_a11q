#!/system/bin/sh
# Sync OS version & security patch props from installed /system and /vendor
# so QTI Keymaster 4.0 matches the ROM's verified patch level during FBE v2 decrypt.

export PATH=/sbin:/system/bin:$PATH

LOG="/tmp/prepdecrypt.log"
log() {
    echo "[prepdecrypt] $*" >> "$LOG"
}

log "Starting prepdecrypt.sh..."

# Fallback defaults matching installed Android 14 GSI + LOS 20 m11q vendor
DEFAULT_OSVER="14"
DEFAULT_PATCHLEVEL="2024-12-01"
DEFAULT_VENDOR_PATCH="2022-03-01"

osver=""
patchlevel=""
vendor_patch=""

# Wait briefly for TWRP to finish mapping dynamic partitions in /dev/block/mapper
i=0
while [ $i -lt 30 ] && [ ! -e /dev/block/mapper/system ]; do
    sleep 0.1
    i=$((i + 1))
done

if [ -e /dev/block/mapper/system ]; then
    mkdir -p /s
    if mount -t ext4 -o ro /dev/block/mapper/system /s 2>>"$LOG" || mount -o ro /dev/block/mapper/system /s 2>>"$LOG"; then
        for propfile in /s/system/build.prop /s/build.prop; do
            if [ -f "$propfile" ]; then
                osver=$(grep -m1 '^ro\.build\.version\.release=' "$propfile" | cut -d= -f2 | tr -d '\r')
                patchlevel=$(grep -m1 '^ro\.build\.version\.security_patch=' "$propfile" | cut -d= -f2 | tr -d '\r')
                log "Read from $propfile: osver=$osver patchlevel=$patchlevel"
                break
            fi
        done
        umount /s 2>>"$LOG"
    else
        log "WARN: Failed to mount /dev/block/mapper/system"
    fi
    rmdir /s 2>/dev/null
else
    log "WARN: /dev/block/mapper/system not present"
fi

if [ -e /dev/block/mapper/vendor ]; then
    mkdir -p /v
    if mount -t ext4 -o ro /dev/block/mapper/vendor /v 2>>"$LOG" || mount -o ro /dev/block/mapper/vendor /v 2>>"$LOG"; then
        if [ -f /v/build.prop ]; then
            vendor_patch=$(grep -m1 '^ro\.vendor\.build\.security_patch=' /v/build.prop | cut -d= -f2 | tr -d '\r')
            log "Read from /v/build.prop: vendor_patch=$vendor_patch"
        fi
        umount /v 2>>"$LOG"
    else
        log "WARN: Failed to mount /dev/block/mapper/vendor"
    fi
    rmdir /v 2>/dev/null
else
    log "WARN: /dev/block/mapper/vendor not present"
fi

[ -z "$osver" ] && osver="$DEFAULT_OSVER"
[ -z "$patchlevel" ] && patchlevel="$DEFAULT_PATCHLEVEL"
[ -z "$vendor_patch" ] && vendor_patch="$DEFAULT_VENDOR_PATCH"

log "Applying resetprop: release=$osver security_patch=$patchlevel vendor_patch=$vendor_patch"
resetprop ro.build.version.release "$osver"
resetprop ro.build.version.release_or_codename "$osver"
resetprop ro.build.version.security_patch "$patchlevel"
resetprop ro.vendor.build.security_patch "$vendor_patch"

setprop crypto.ready 1
log "Done! crypto.ready=1"
exit 0
