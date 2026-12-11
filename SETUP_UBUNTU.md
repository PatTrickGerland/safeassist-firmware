# SafeAssist UWB - Setup & Erste Distanzmessung (Ubuntu)

Funktionierender Stand für Double-Sided Two-Way Ranging (DS-TWR) mit zwei nRF52-DK (PCA10040) und zwei Qorvo DWM3000 Shields.

## 1. Hardware-Vorbereitung
- Auf beiden DWM3000-Shields den Jumper J1 auf 3V3_Arduino stecken.
- Beide Boards klar als Initiator (...169) und Responder (...680) markieren.
- Boards beim Test mit ca. 0,5-2 m Abstand frei auf den Tisch legen.

## 2. Software-Setup unter Ubuntu
1. VS Code mit der Erweiterung "nRF Connect for VS Code" installieren.
2. Über die nRF Connect Extension exakt das nRF Connect SDK v3.4.2 inkl. passender Toolchain installieren.
3. SEGGER J-Link Software (Linux .deb) installieren, damit udev-Regeln für die nRF52-DKs eingerichtet sind.
4. Benutzer zur Gruppe dialout hinzufügen und neu anmelden: `sudo usermod -aG dialout $USER`

## 3. Bauen & Flashen
- Projektordner zephyr-dw3000-examples-master in VS Code (nRF Connect) öffnen.
- Rolle in CMakeLists.txt (Zeile 50/51) wählen:
  - Responder: `add_definitions(-DTEST_DS_TWR_RESPONDER)` aktivieren
  - Initiator: `add_definitions(-DTEST_DS_TWR_INITIATOR)` aktivieren
- Wichtig vor jedem Flashen: Offene RTT-Terminals in VS Code schließen (Mülleimer-Symbol), sonst blockiert J-Link die Verbindung.
- In VS Code unter Actions auf Build und danach auf Flash klicken.

## 4. Distanzmessung ablesen
- Bei DS-TWR berechnet und druckt nur der Responder die Entfernung; der Initiator bleibt nach WAKEUP PIN still.
- In VS Code unter Connected Devices das Responder-Board aufklappen -> RTT öffnen.
- Erwartete Ausgabe (ca. 1 Hz): `DIST: 1.00 m` (Float-Ausgabe ist in prj.conf über `CONFIG_PICOLIBC_IO_FLOAT=y` und `CONFIG_CBPRINTF_FP_SUPPORT=y` aktiviert).
