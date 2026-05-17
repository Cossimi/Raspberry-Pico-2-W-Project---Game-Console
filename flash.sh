#!/bin/bash

PROJECT_DIR="$(cd "$(dirname "$0")" && pwd)"

UF2_FILE="${PROJECT_DIR}/cmake-build-pico2w/TuffDodge.uf2"

echo "========================================"
echo "Flash TuffDodge pe Raspberry Pi Pico"
echo "---------------------------------------------------"

if [ -f "$UF2_FILE" ]; then
    echo "GĂSIT: Fișierul .uf2 este pregătit pentru transfer."
    echo "------------------------------------------------------"
else
    echo "EROARE: Nu s-a găsit fișierul .uf2 la:"
    echo "   $UF2_FILE"
    echo "   -> Rulează comanda de Build mai întâi!"
    echo "========================================"
    exit 1
fi

echo "Se încarcă executabilul pe placă folosind picotool..."
# Folosim picotool pentru a încărca și executa programul
picotool load -x "$UF2_FILE" -f

if [ $? -eq 0 ]; then
    echo "---------------------------------------------------"
    echo "SUCCES: Fișierul a fost încărcat."
    echo "Placa rulează acum TuffDodge."
else
    echo "---------------------------------------------------"
    echo "EROARE: Încărcarea a eșuat."
    echo "   -> Asigură-te că placa Pico este conectată."
    echo "   -> Dacă e necesar, scoate cablul USB, ține apăsat"
    echo "      butonul alb BOOTSEL și introdu cablul la loc."
    echo "========================================"
    exit 1
fi

echo "========================================"