#!/bin/bash
LICZBA=${1:-120}
N=${2:-100}

./bin/main "$LICZBA" "$N" > /dev/null

awk '
/przydzial:|zwolnienie:/ {
    for (i = 1; i <= NF; i++) {
        if ($i == "plec") p = $(i+1)
        if ($i == "wiek") w = $(i+1)
        if ($i == "stanowisko") s = $(i+1)
        if ($i == "przepuscil") r = $(i+1)
    }
    d = /przydzial:/ ? 1 : -1
    osoby[s] += d
    if (w >= 18) dorosli[s, p] += d
    if (d == 1) { przydzialy++; if (r > maxr) maxr = r }
    if (osoby[s] > maxo) maxo = osoby[s]
    if (dorosli[s, "K"] > 0 && dorosli[s, "M"] > 0) mieszane++
}
END {
    printf "skontrolowanych: %d\n", przydzialy
    printf "max osob na stanowisku: %d (limit 3)\n", maxo
    printf "naruszen reguly plci: %d\n", mieszane
    printf "max przepuszczen: %d (limit 5)\n", maxr
    if (przydzialy > 0 && maxo <= 3 && mieszane == 0 && maxr <= 5) print "TEST ZALICZONY"
    else { print "TEST NIEZALICZONY"; exit 1 }
}' logs/raport_muzeum.log