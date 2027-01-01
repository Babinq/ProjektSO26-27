#!/bin/bash
LICZBA=${1:-100}
N=${2:-50}
LOG=logs/raport_muzeum.log

WYNIK=$(./bin/main "$LICZBA" "$N" | grep '^\[main\]')

ODMOWY=$(grep -c 'odmowa: zwiedzajacy' $LOG)
ZWROTY=$(grep -c 'zwrot biletu:' $LOG)
WESZLO=$(grep -c 'wszedl do muzeum' $LOG)
SPRZEDANE=$(echo "$WYNIK" | sed -n 's/.*sprzedanych biletow: \([0-9]*\).*/\1/p')

WPUSZCZENI=0
for NR in $(sed -n 's/.*odmowa: zwiedzajacy \([0-9]*\) .*/\1/p' $LOG); do
    if grep -q "\[zwiedzajacy $NR, .*wszedl do muzeum" $LOG; then
        WPUSZCZENI=$((WPUSZCZENI + 1))
    fi
done

echo "odmow z powodu bagazu: $ODMOWY"
echo "zwrotow w kasie: $ZWROTY"
echo "wpuszczonych mimo odmowy: $WPUSZCZENI"
echo "sprzedanych biletow po zwrotach: $SPRZEDANE, weszlo: $WESZLO"

if [ "$ODMOWY" -gt 0 ] && [ "$ODMOWY" -eq "$ZWROTY" ] && [ "$WPUSZCZENI" -eq 0 ] && [ "$SPRZEDANE" -eq "$WESZLO" ]; then
    echo "TEST ZALICZONY"
else
    echo "TEST NIEZALICZONY"
    exit 1
fi
