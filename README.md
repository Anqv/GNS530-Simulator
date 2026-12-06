# Garmin GNS530 Simulator Panel

Ett hobbybygge som återger en **Garmin GNS530** med fysiska knappar, vred,
bakgrundsbelysning och en 5-tums skärm. Panelen styrs via **Sim Innovations
Air Manager 5.3** och fungerar mot både **X-Plane 12** och
**Microsoft Flight Simulator 2024**.

> Det här repot innehåller användarguide, agentinstruktioner och referenskopior
> av firmware samt Air Manager-skript. De "riktiga" filerna som Air Manager och
> Arduino använder ligger i dina respektive installationer – se
> [Projektstruktur](#projektstruktur).

---

## Innehåll

- [Översikt](#översikt)
- [Så hänger det ihop](#så-hänger-det-ihop)
- [Hårdvara](#hårdvara)
- [Programvara](#programvara)
- [Projektstruktur](#projektstruktur)
- [Kom igång](#kom-igång)
- [Skillnader: X-Plane 12 vs MSFS 2024](#skillnader-x-plane-12-vs-msfs-2024)
- [Knapp- och vredmappning](#knapp--och-vredmappning)
- [Felsökning](#felsökning)
- [Kända begränsningar / att göra](#kända-begränsningar--att-göra)
- [Referenser](#referenser)

---

## Översikt

Bygget består av tre delar som pratar med varandra:

| Del | Roll |
| --- | --- |
| **GNS530-panelen** | Fysisk ram med knappar, dubbla vred, COM/NAV-volym och bakgrundsbelysning. |
| **Arduino Mega Pro Mini** | Läser av alla knappar/vred och skickar händelser till Air Manager via USB. |
| **Raspberry Pi 4 + Air Manager Player** | Kör instrumentet (videoströmmen) på 5-tums skärmen och kör hårdvarufunktionen som äger Arduino-kortet. |
| **Simdator (Windows)** | Kör X-Plane 12 eller MSFS 2024 och Air Manager 5.3 som brygga mellan simulator och panel. |

Kort sagt: **knappar och vred går in i simulatorn**, och **simulatorns GNS530-bild
strömnas ut till den lilla skärmen**.

---

## Så hänger det ihop

```mermaid
flowchart LR
    subgraph SIM["Simdator (Windows)"]
        XP["X-Plane 12"]
        MSFS["MSFS 2024"]
        AM["Air Manager 5.3<br/>instrument + hårdvarufunktion"]
    end

    subgraph PI["Raspberry Pi 4"]
        AMP["Air Manager Player"]
        DISP["5\" skärm 640x480"]
    end

    subgraph HW["GNS530-panel"]
        BTN["Knappar & vred"]
        ARD["Arduino Mega Pro Mini<br/>(ATmega2560)"]
        LED["TLC59711<br/>bakgrundsbelysning"]
    end

    XP <-->|"datarefs / commands<br/>+ videoström"| AM
    MSFS <-->|"msfs_event<br/>+ videoström"| AM
    AM <-->|"nätverk"| AMP
    AMP --> DISP
    AMP <-->|"USB / SiMessagePort"| ARD
    ARD --> BTN
    ARD --> LED
```

### Dataflöde i praktiken

**In (knappar och vred):**

1. Du trycker på en knapp eller vrider på ett vred.
2. Arduino-firmware läser av händelsen och skickar ett meddelande
   (`message_id` + `payload`) via `SiMessagePort`.
3. Air Manager-hårdvarufunktionen (`hw-function-logic.lua`) tar emot
   meddelandet i `new_message()`.
4. Beroende på simulator skickas rätt kommando:
   - X-Plane 12: `xpl_command("sim/GPS/g430n1_...")`
   - MSFS 2024: `msfs_event("H:AS530_...")`

**Ut (bilden):**

1. Simulatorn renderar sin GNS530.
2. Air Manager instrumentet (`instrument-logic.lua`) plockar upp en videoström:
   - X-Plane 12: `xpl/GNS530_1` eller `xpl/GNS530_2`
   - MSFS 2024: `fs2024/WT530` (Working Title GNS530)
3. Strömmen skickas över nätet till Air Manager Player på Raspberry Pi:n.
4. Bilden visas på 5-tums skärmen (640×480).

> **Bakgrundsbelysning** sköts helt lokalt i firmware via en TLC59711-driver och
> går inte via simulatorn.

---

## Hårdvara

### Komponentlista

| Komponent | Notering |
| --- | --- |
| GNS530-ram med knappar och vred | Specialbyggd, nära nog identisk layout med riktiga GNS530. |
| Arduino Mega Pro Mini | ATmega2560-baserad, kopplas till Raspberry Pi 4 via USB. |
| Raspberry Pi 4 | Kör Air Manager Player. |
| 5-tums skärm | 640×480, kopplad till Raspberry Pi 4. |
| Adafruit TLC59711 | Driver för bakgrundsbelysning (data pin 38, clock pin 39). |
| Dubbla koncentriska vred | COM/NAV (vänster) och GPS (höger). |
| Volymvred | COM-volym och NAV-volym med tryckfunktion. |

### Pinout (Arduino Mega 2560)

**Knappar**

| Funktion | Kod | Pin |
| --- | --- | --- |
| COM FLIP | 300 | 33 |
| NAV FLIP | 310 | 36 |
| CDI | 400 | 26 |
| OBS | 410 | 27 |
| MSG | 420 | 28 |
| FPL | 430 | 29 |
| VNAV | 440 | 30 |
| PROC | 450 | 31 |
| RNG ▲ | 500 | 2 |
| RNG ▼ | 510 | 3 |
| DIRECT | 520 | 5 |
| MENU | 530 | 7 |
| CLR | 540 | 4 |
| ENT | 550 | 6 |

**Vred**

| Vred | Kod (steg) | Kod (tryck) | Pinnar |
| --- | --- | --- | --- |
| COM/NAV – stora vredet | 100 | 120 (delas) | A/B 47/46 |
| COM/NAV – lilla vredet | 110 | 120 (delas) | A/B 44/43 |
| COM/NAV – tryck | — | 120 | 45 |
| GPS – stora (höger) vredet | 200 | 220 (delas) | A/B 21/20 |
| GPS – lilla (höger) vredet | 210 | 220 (delas) | A/B 19/18 |
| GPS – tryck | — | 220 | 17 |
| COM-volym | 600 | 620 | A/B 34/35, tryck 32 |
| NAV-volym | 610 | 630 | A/B 42/41, tryck 37 |

**Bakgrundsbelysning (TLC59711)**

| Signal | Pin |
| --- | --- |
| Data | 38 |
| Clock | 39 |
| Antal kedjade kort | 1 |
| Intensitet | 32 |

> Notera att makronamnen i firmware (`..._INNER_PIN` / `..._OUTER_PIN`) är
> omvända jämfört med det faktiska beteendet. Se
> [Knapp- och vredmappning](#knapp--och-vredmappning) för den verkliga
> mappningen.

---

## Programvara

| Program | Version | Roll |
| --- | --- | --- |
| Air Manager | 5.3 | Instrument + hårdvarufunktion på simdatorn. |
| Air Manager Player | 5.3 | Kör instrument/hårdvara på Raspberry Pi 4. |
| X-Plane | 12 | Simulator (inbyggd GNS530, videoström via `xpl/GNS530_*`). |
| Microsoft Flight Simulator | 2024 | Simulator (Working Title GNS530, videoström via `fs2024/WT530`). |
| Arduino IDE | 2.x | För att kompilera och ladda upp firmware. |

**Air Manager-komponenter som används**

| Typ | UUID | Fil |
| --- | --- | --- |
| Instrument ("Garmin GNS 530 Stream only") | `d54d0d6f-f1bf-4e12-0d3f-d787292fbb36` | `instrument-logic.lua` |
| Hårdvarufunktion ("AQ GNS 530") | `1a0f1c97-7b4f-4d64-b818-b60d6a3dc895` | `hw-function-logic.lua` |

**Arduino-bibliotek som krävs**

- `si_message_port` (Sim Innovations)
- `TimerInterrupt`
- `Button` (Sim Innovations)
- `RotaryEncoder`
- `Adafruit_TLC59711`
- `Vector`

---

## Projektstruktur

```
GNS530-Simulator/
├─ README.md                         <- den här guiden
├─ AGENT.md                          <- instruktioner för AI-agenter
├─ arduino/
│  └─ GNS530/                        <- referenskopia av Arduino-sketchen
│     ├─ GNS530_SwitchBoard.ino
│     ├─ AirManagerMessage.cpp/.h
│     ├─ AMCodeDefinitions.h
│     ├─ buttonDefinitions.h
│     ├─ dualRotaryEncoder.cpp/.h
│     ├─ MyButton.cpp/.h
│     └─ timerSetup.h
├─ air-manager/
│  ├─ instrument-logic.lua           <- videoström-instrumentet
│  └─ hw-function-logic.lua          <- knapp/vred-mappningen
└─ docs/
   ├─ GNS530-Simulator-Guide.pdf     <- den här guiden som PDF
   └─ images/                        <- figurerna i PDF:en
```

Originalfilerna som används av programvaran ligger på:

| Fil | Originalplats |
| --- | --- |
| Instrument | `C:\Users\ander\Air Manager\instruments\OPEN_DIRECTORY\d54d0d6f-...\` |
| Hårdvarufunktion | `C:\Users\ander\Air Manager\hw_functions\OPEN_DIRECTORY\1a0f1c97-...\` |
| Firmware | `C:\Users\ander\OneDrive\Documents\Arduino\GNS530_SwitchBoard\` |

Kopiorna i repot är **referens/spegling** – ändra alltid originalet och synka hit.

---

## Kom igång

### Snabbstart (TL;DR)

1. Ladda upp `arduino/GNS530/GNS530_SwitchBoard.ino` till Arduino Mega Pro Mini.
2. Anslut Arduino till Raspberry Pi 4 via USB.
3. Starta Air Manager 5.3 på simdatorn och Air Manager Player på Pi:n.
4. Lägg till instrumentet (videoström) på Pi:ns panel.
5. Lägg till hårdvarufunktionen och bind den till `ARDUINO_MEGA2560_A`.
6. Starta X-Plane 12 eller MSFS 2024, ladda in i cockpit och flyg.

### 1. Raspberry Pi 4 + Air Manager Player

1. Installera Raspberry Pi OS och **Air Manager Player 5.3** på Pi:n.
2. Se till att Pi:n och simdatorn är på **samma lokala nätverk**.
3. Koppla in 5-tums skärmen och ställ in rätt upplösning (640×480 eller den
   upplösning panelen är byggd för).
4. Anslut Arduino Mega Pro Mini till Pi:n via USB.
5. Starta Air Manager Player – den ska automatiskt hitta Air Manager på
   simdatorn. Ange annars simdatorns IP-adress manuellt.

> **Drivrutin:** Arduino Mega Pro Mini använder ofta en CP210x-USB-brygga.
> Om kortet inte dyker upp som serieport på Pi:n, kontrollera att rätt
> USB-serial-drivrutin finns.

### 2. Arduino Mega Pro Mini

1. Öppna `GNS530_SwitchBoard.ino` i Arduino IDE.
2. Installera biblioteken som listas under [Programvara](#programvara).
3. Välj board: **Arduino Mega or Mega 2560** (ATmega2560).
4. Välj rätt port och ladda upp.
5. Öppna seriemonitorn (115200) om du vill se debug-utskrifter.

> Skissen använder Timer1 som 1 ms-tick för att polla knappar och vred.
> Timer0 är reserverad av Arduino (millis/delay) och får inte användas.

Firmware identifierar sig mot Air Manager som:

- Enhet: `SI_MESSAGE_PORT_DEVICE_ARDUINO_MEGA_2560`
- Kanal: `A`
- Air Manager-hårdvaru-id: `ARDUINO_MEGA2560_A`

### 3. Air Manager 5.3 på simdatorn

1. Installera Air Manager 5.3.
2. Kör **Flight Simulator Plugins**-installeraren så att rätt plugin hamnar i
   X-Plane 12 och/eller MSFS 2024. I nätverkssetuper ska installeraren köras på
   **den dator där simulatorn är installerad**.
3. Lägg till instrumentet *"Garmin GNS 530 Stream only"* (UUID `d54d0d6f-...`)
   på den panel som körs på Raspberry Pi:n.
4. Lägg till hårdvarufunktionen *"AQ GNS 530"* (UUID `1a0f1c97-...`).
5. Bind hårdvarufunktionen till Arduino-kortet `ARDUINO_MEGA2560_A`.
6. Ställ in instrumentets/hårdvarufunktionens egenskaper:
   - **Streaming**: `true` (aktiverar videoströmmen).
   - **Unit**: `1` eller `2` (vilken GNS530-enhet som avses).

> **Viktigt:** I nuvarande version tvingar hårdvarufunktionen `Unit` till **1**
> (se `g_unit = 1` längst ned i `hw-function-logic.lua`). Unit 2 fungerar alltså
> inte fullt ut förrän den raden tas bort/ändras.

### 4. Koppla mot simulator

#### X-Plane 12

1. Starta X-Plane 12 och ladda in en flygning (stå i cockpit, inte på menyn).
2. Starta Air Manager – den ansluter automatiskt till X-Plane på samma dator
   eller via nätverket.
3. Kontrollera att videoströmmen `xpl/GNS530_1` (eller `_2`) dyker upp under
   **Development → Video streams**.
4. Vrid på ett vred och verifiera att GNS530 i simulatorn reagerar.

#### MSFS 2024

1. Starta MSFS 2024 och ladda in i cockpit med ett flygplan som har GNS530
   (Working Title-versionen).
2. Installera Flight Simulator Plugins så att MSFS 2024-bryggan finns.
3. Starta Air Manager och välj MSFS-anslutningen (SimConnect).
4. Kontrollera videoströmmen `fs2024/WT530` under **Development → Video streams**.
5. Testa knappar/vred mot simulatorn.

> **Pop-out som reserv:** Om videoströmmen inte fungerar kan du poppa ut
> GNS530-panelen i MSFS och lägga den på en skärm. Knappar och vred fungerar
> ändå via hårdvarufunktionen. (Se även den inbyggda varningstexten i
> instrumentet – den är skriven för en äldre version och säger att streaming
> bara fungerar i X-Plane 12. I Air Manager/Player 5.3 finns dock stöd för
> texturstreaming även från MSFS 2024.)

### 5. Daglig startsekvens

1. Slå på panelen (bakgrundsbelysningen testas vid boot).
2. Starta Raspberry Pi:n med Air Manager Player.
3. Starta simdatorn, Air Manager och simulatorn.
4. Ladda in i cockpit.
5. Verifiera ett par knappar och ett vred.

---

## Skillnader: X-Plane 12 vs MSFS 2024

| Område | X-Plane 12 | MSFS 2024 |
| --- | --- | --- |
| **Videoström** | `xpl/GNS530_1` / `xpl/GNS530_2` (inbyggd GNS530) | `fs2024/WT530` (Working Title GNS530) |
| **Bild på Pi:n** | Fungerar via videoström | Fungerar via videoström i AM/AP 5.3; pop-out på desktop som reserv |
| **Kommandon** | `xpl_command("sim/GPS/g430n1_...")` | `msfs_event("H:AS530_...")` |
| **Enhet 1/2** | `g430n1` vs `g430n2` | Samma `AS530`-event för båda (enhetsnummer ingår inte) |
| **COM-volym** | `..._cvol_up` / `..._cvol_dn` | Ej implementerat (utkommenterat) |
| **NAV-volym** | `..._vvol_up` / `..._vvol_dn` | `K:NAV1_VOLUME_INC` / `K:NAV1_VOLUME_DEC` |
| **CLR långtryck** | `BEGIN`/`END` + 2 s timer | `fs2020_event("H:AS530_CLR_Push_Long")` – bör vara `msfs_event` i FS2024 |
| **Tredjepart (RXP GNS)** | `RXP/GNS/...` skickas parallellt | Används inte |
| **Touch/input på ström** | — | Kan skickas vidare till simulatorn (AM 5.3) |

### Viktigt att veta

- **X-Plane använder `g430n`-kommandon även för GNS530.** Det är normalt –
  X-Plane återanvänder GNS430/530-kommandosetet.
- **`msfs_event` fungerar för både FS2020 och FS2024**, medan `fs2020_event`
  bara är avsett för FS2020. Därför är CLR-långtrycket i MSFS 2024 en känd
  svag punkt (se [Kända begränsningar](#kända-begränsningar--att-göra)).
- **RNG-knapparna** mappas till `AS530_RNG_Dezoom` (RNG ▲) respektive
  `AS530_RNG_Zoom` (RNG ▼). Kontrollera riktningen i din flygplansmodell om den
  känns omvänd.
- **MSFS-enhetsnummer:** `H:AS530_*`-eventen innehåller inget enhetsnummer, så
  Unit 1/2 skiljs inte åt i MSFS på samma sätt som i X-Plane.

---

## Knapp- och vredmappning

Varje fysisk händelse skickas som ett `message_id` med `payload`:

- **Knappar:** `payload = 1` vid tryck, `payload = 0` vid släpp.
- **Vred:** `payload = 1` medurs, `payload = -1` moturs.

> Koderna definieras i `arduino/GNS530/AMCodeDefinitions.h` och måste alltid matcha
> `air-manager/hw-function-logic.lua`.

### Knappar

| Funktion | Kod | X-Plane-kommando | MSFS-event |
| --- | --- | --- | --- |
| COM FLIP | 300 | `sim/radios/com{n}_standy_flip` + `RXP/GNS/CFLP_{n}` | `H:AS530_COMSWAP_Push` |
| NAV FLIP | 310 | `sim/radios/nav{n}_standy_flip` + `RXP/GNS/VFLP_{n}` | `H:AS530_NAVSWAP_Push` |
| CDI | 400 | `sim/GPS/g430n{n}_cdi` + `RXP/GNS/CDI_{n}` | `H:AS530_CDI_Push` |
| OBS | 410 | `sim/GPS/g430n{n}_obs` + `RXP/GNS/OBS_{n}` | `H:AS530_OBS_Push` |
| MSG | 420 | `sim/GPS/g430n{n}_msg` + `RXP/GNS/MSG_{n}` | `H:AS530_MSG_Push` |
| FPL | 430 | `sim/GPS/g430n{n}_fpl` + `RXP/GNS/FPL_{n}` | `H:AS530_FPL_Push` |
| VNAV | 440 | `sim/GPS/g430n{n}_vnav` + `RXP/GNS/VNAV_{n}` | `H:AS530_VNAV_Push` |
| PROC | 450 | `sim/GPS/g430n{n}_proc` + `RXP/GNS/PROC_{n}` | `H:AS530_PROC_Push` |
| RNG ▲ | 500 | `sim/GPS/g430n{n}_zoom_in` + `RXP/GNS/RUP_{n}` | `H:AS530_RNG_Dezoom` |
| RNG ▼ | 510 | `sim/GPS/g430n{n}_zoom_out` + `RXP/GNS/RDN_{n}` | `H:AS530_RNG_Zoom` |
| DIRECT | 520 | `sim/GPS/g430n{n}_direct` + `RXP/GNS/DTO_{n}` | `H:AS530_DirectTo_Push` |
| MENU | 530 | `sim/GPS/g430n{n}_menu` + `RXP/GNS/MNU_{n}` | `H:AS530_MENU_Push` |
| CLR | 540 | `sim/GPS/g430n{n}_clr` BEGIN/END + `RXP/GNS/CLR_{n}` | `H:AS530_CLR_Push` (lång: `..._Push_Long`) |
| ENT | 550 | `sim/GPS/g430n{n}_ent` + `RXP/GNS/ENT_{n}` | `H:AS530_ENT_Push` |

### Vred

| Fysisk funktion | Kod | X-Plane-kommando | MSFS-event |
| --- | --- | --- | --- |
| COM/NAV stora vredet | 100 | `..._coarse_up/down` | `H:AS530_LeftLargeKnob_Right/Left` |
| COM/NAV lilla vredet | 110 | `..._fine_up/down` | `H:AS530_LeftSmallKnob_Right/Left` |
| COM/NAV tryck | 120 | `..._nav_com_tog` + `RXP/GNS/COM_PUSH_{n}` | `H:AS530_LeftSmallKnob_Push` |
| GPS höger stora vred | 200 | `..._chapter_up/dn` + `RXP/GNS/GPS_OUTR_CW/CCW_{n}` | `H:AS530_RightLargeKnob_Right/Left` |
| GPS höger lilla vred | 210 | `..._page_up/dn` + `RXP/GNS/GPS_INNR_CW/CCW_{n}` | `H:AS530_RightSmallKnob_Right/Left` |
| GPS tryck | 220 | `..._cursor` + `RXP/GNS/GPS_PUSH_{n}` | `H:AS530_RightSmallKnob_Push` |
| COM-volym | 600 | `..._cvol_up/dn` | – |
| NAV-volym | 610 | `..._vvol_up/dn` | `K:NAV1_VOLUME_INC/DEC` |
| COM-volym tryck | 620 | – | – |
| NAV-volym tryck | 630 | – | – |

`{n}` = enhetsnummer (1 eller 2). Se dock begränsningen kring `Unit` ovan.

---

## Felsökning

| Symptom | Trolig orsak | Åtgärd |
| --- | --- | --- |
| Ingen bild på 5-tums skärmen | Videoström ej vald/aktiverad | Kontrollera **Development → Video streams** och att *Streaming* är `true`. |
| Bilden är svart i MSFS | Fel ström eller plugin saknas | Kontrollera `fs2024/WT530` och att Flight Simulator Plugins är installerat. |
| Arduino hittas inte | Drivrutin/port | Kontrollera CP210x-driver och att rätt serieport är vald. |
| Knappar gör inget | Fel hårdvaru-id | Bind hårdvarufunktionen till `ARDUINO_MEGA2560_A`. |
| Bara vissa knappar fungerar | Koden matchar inte Lua | Jämför `AMCodeDefinitions.h` med `hw-function-logic.lua`. |
| Fel enhet styrs (Unit 2) | `g_unit` tvingas till 1 | Ta bort/ändra `g_unit = 1` i `hw-function-logic.lua`. |
| CLR långtryck fungerar ej i MSFS | `fs2020_event` används | Byt till `msfs_event` i CLR-timern. |
| COM-volym gör inget i MSFS | Ej implementerat | Använd `K:`-event eller komplettera koden. |
| Vred reagerar omvänt | Riktning i firmware/kommando | Byt plats på A/B-pinnar eller invertera `m_dir`. |
| Panelen "hänger sig" | Minnesfel i firmware | Se `sw[10]`-buggen under kända begränsningar. |

---

## Kända begränsningar / att göra

Dessa punkter är identifierade i nuvarande kod och bör åtgärdas för en stabil
och komplett panel:

1. **`Unit` ignoreras i hårdvarufunktionen.** `g_unit = 1` sätts ovillkorligt
   längst ned i `hw-function-logic.lua`, vilket gör att Unit 2 alltid beter sig
   som Unit 1.
2. **CLR långtryck i MSFS 2024** använder `fs2020_event(...)`. Byt till
   `msfs_event(...)` för FS2024-kompatibilitet.
3. **Array-overflow i `MyButton`.** `Button *sw[10]` används för 14 knappar
   (`c_noOfButton = 14`). Utöka arrayen till minst 15 för att undvika
   minneskorruption.
4. **MSFS COM-volym** är utkommenterad och saknar implementation.
5. **MSFS-enhetsnummer** ingår inte i `H:AS530_*`-eventen, så Unit 1/2 skiljs
   inte åt.
6. **Metadata i `info.xml`** för hårdvarufunktionen anger `compatibleXPL` och
   `compatibleFS2020` som `false` trots att funktionen stöder båda.
7. **Inbyggd varningstext** i instrumentet säger att streaming bara fungerar i
   X-Plane 12. Med AM/AP 5.3 fungerar även MSFS 2024-texturstreaming – texten
   bör uppdateras.
8. **RNG-riktning** (`RNG_UP` → `AS530_RNG_Dezoom`, `RNG_DOWN` →
   `AS530_RNG_Zoom`) bör verifieras mot aktuell flygplansmodell.

---

## Referenser

- Air Manager dokumentation: <https://docs.siminnovations.com/air_manager_5/>
- Air Manager API – video streams: <https://docs.siminnovations.com/development/api/nodes/video_stream/video_stream_add/>
- Air Manager API – `msfs_event`: <https://docs.siminnovations.com/development/api/msfs/msfs_event/>
- Flight Simulator Plugins: <https://wiki.siminnovations.com/index.php/Flight_Simulator_Plugins_Installation>
- Sim Innovations: <https://siminnovations.com/air-manager/>

---

*Byggt av Anders (Anqv). Lycka till med flygningen!*
