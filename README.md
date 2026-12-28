# Detekce překážek a vyhýbání se jim pomocí 3D dToF LiDAR senzoru na palubě bezpilotního letounu

**Autor:** Kryštof Kuča  
**Vedoucí práce:** Ing. Václav Riss

Tento repozitář obsahuje veškerá hardwarová a softwarová data k bakalářské práci, která se zabývá integrací moderního 3D dToF (Direct Time-of-Flight) LiDAR senzoru **VL53L9CX** (až 54×42 zón, až 100 Hz, FoV 55°×42°, dosah < 5 cm až 8,8 m) na palubu bezpilotního letounu (UAV) za účelem detekce překážek a vyhýbání se jim v prostředí **ROS 2 (MRS UAV System)**.

> **Rychlý přehled aktuálního stavu:**  
> * **Hardware:** Kompletní návrh vlastního SMD plošného spoje v KiCad 8 (`lidar_pcb/`) včetně dokumentace a PDF náhledu; před výrobou, osazením a otestováním.  
> * **Software / simulace:** Běžící MRS simulace v ROS 2 Jazzy s automatickým spouštěním `lidar_sim_node` (geometrická překážka stromu).  
> * **Antikolizní logika:** První funkční MVP v modulu `safety_filter.hpp` napojeném na `Se3Controller` (zastavení před překážkou); plná dynamika vyhnutí a přechod na `PointCloud2` jsou rozpracovány.

---

## Obsah

* [Struktura repozitáře](#struktura-repozitáře)
* [Hardware: Návrh vlastního PCB](#hardware-návrh-vlastního-pcb)
  * [Hlavní komponenty a princip fungování](#hlavní-komponenty-a-princip-fungování)
  * [Klíčová pravidla návrhu (PCB Layout Rules)](#klíčová-pravidla-návrhu-pcb-layout-rules)
  * [Jak otevřít hardwarový projekt (KiCad 8)](#jak-otevřít-hardwarový-projekt-kicad-8)
* [Software: Architektura a simulace (STM32 a ROS 2)](#software-architektura-a-simulace-stm32-a-ros-2)
  * [Rozdělení výpočtu: STM32 vs. palubní PC](#rozdělení-výpočtu-stm32-vs-palubní-pc)
  * [Simulace senzoru (lidar_sim_node)](#simulace-senzoru-lidar_sim_node)
  * [Antikolizní filtr (safety_filter.hpp v Se3Controller)](#antikolizní-filtr-safety_filterhpp-v-se3controller)
* [Jak spustit simulaci a vizualizaci](#jak-spustit-simulaci-a-vizualizaci)
  * [Požadavky a prostředí](#požadavky-a-prostředí)
  * [Spuštění krok za krokem](#spuštění-krok-za-krokem)
  * [Aliasy a rychlé ovládání](#aliasy-a-rychlé-ovládání)
  * [Údržba, Git a řešení častých problémů](#údržba-git-a-řešení-častých-problémů)
* [Postup práce a plán (Roadmap)](#postup-práce-a-plán-roadmap)
* [Užitečné odkazy](#užitečné-odkazy)

---

## Struktura repozitáře

```text
Bakalarka/
├── lidar_pcb/                          # Kompletní hardwarový návrh PCB (KiCad 8)
│   ├── libs/                           # Lokální knihovny součástek, symbolů a 3D modelů (SnapEDA)
│   ├── lidar_pcb.kicad_pro             # Hlavní konfigurační soubor KiCad projektu
│   ├── lidar_pcb.kicad_sch             # Zdrojový soubor schématu
│   ├── lidar_pcb.kicad_pcb             # Zdrojový soubor návrhu plošného spoje
│   └── lidar_pcb.pdf                   # Rychlý náhled zapojení v PDF (nevyžaduje KiCad)
├── software/
│   ├── mrs_one_drone/                  # Konfigurace tmuxinator simulace (start.sh, session.yml, config/, rviz.rviz)
│   └── ros_ws/                         # ROS 2 Jazzy workspace (build/, install/, log/, src/)
│       └── src/
│           ├── lidar_sim/              # Simulace senzoru VL53L9CX (src/lidar_sim_node.cpp)
│           ├── mrs_uav_controllers/    # Upravený Se3Controller + vlastní include/safety_filter.hpp
│           └── mrs_core_examples/
├── datasheets/                         # Datasheety součástek (VL53L9CX aj.)
├── dokumentace/                        # Poznámky (notes.md) a přehled příkazů (linux_cheat_s.md)
│   └── lidar_pcb.kicad_pcb             # Submodul repozitáře pro bakalářskou práci
├── mechanics/                          # (Plánováno) 3D modely (STL/STEP) pro uchycení na rám dronu
├── run_sim.sh                          # Pomocný skript v kořeni projektu
├── .gitignore                          # Ignorované soubory pro Git (zálohy KiCadu, build artefakty aj.)
└── README.md                           # Tento soubor s popisem projektu
```

---

## Hardware: Návrh vlastního PCB

Jelikož senzor **VL53L9CX** vyžaduje specifické napájení a komunikační rozhraní, je pro něj navržen dedikovaný plošný spoj. Návrh je optimalizován pro nasazení na dron – požadovaných napěťových úrovní je kvůli snížení spotřeby a ztrátového tepla dosaženo využitím step-down měničů, deska využívá výhradně SMD součástky pro minimalizaci hmotnosti a rozměrů a konektor **JST-GH** s mechanickou západkou odolnou proti vibracím.

### Hlavní komponenty a princip fungování

1. **Senzor (`U1` – VL53L9CX):**
   * Hlavní měřicí prvek (3D dToF LiDAR, až 54×42 zón, až 100 Hz, FoV 55°×42°, dosah < 5 cm až 8,8 m).
   * Komunikuje přes vysokorychlostní sběrnici **I3C** (až 12,5 MHz).
   * Vyžaduje přesný externí hodinový signál `AP_CLK` (až 27 MHz) a řízení piny `XSHUT` (zapnutí), `SYNC_IN` (synchronizace snímků) a `INTR` (přerušení pro mastera).

2. **Napájení (Step-Down měniče `U2`, `U3` – TLV62568P):**
   * Senzor se vyznačuje vysokými a velmi rychlými špičkovými odběry (až stovky mA) během záblesků VCSEL laseru.
   * Z palubních 5 V dronu jsou lokálně generovány dvě nezávislé napěťové úrovně:
     * **3,3 V:** pro analogové obvody (`AVDD`) a napájení laseru (`VBAT_LDD`, `VBAT_RX`).
     * **1,2 V:** pro digitální jádro senzoru (`DVDD`) a komunikaci s masterem (`IOVDD`).
   * Použití účinných buck měničů místo lineárních LDO stabilizátorů minimalizuje generované teplo i energetickou spotřebu, což je pro přesnost dToF senzorů kritické.

3. **Převodníky logických úrovní (Level Shifters `U4`, `U5`):**
   * Piny senzoru pracují primárně na **1,2 V** logice (pin `IOVDD`), zatímco řídicí jednotka / mikrokontrolér obvykle využívá **3,3 V** logiku.
   * **TXB0102 (`U5`):** obousměrný rychlý převod pro komunikační linky I3C (`SDA`, `SCL`).
   * **TXB0104 (`U4`):** převod pro hardwarové řídicí signály a hodiny (`AP_CLK`, `XSHUT`, `SYNC_IN`, `INTR`).

### Klíčová pravidla návrhu (PCB Layout Rules)

Při návrhu plošného spoje byla dodržována aplikační pravidla předepsaná výrobcem:

* **Sjednocená referenční zem (Solid GND Plane):** Deska využívá jedinou společnou GND rovinu (litou měď) na spodní vrstvě bez řezání nebo izolování země pod měniči. Zajišťuje odvod tepla a eliminuje vznik parazitních smyček (antén) pro 27MHz signály.
* **Termální management:** Senzor VL53L9CX generuje teplo (zejména v náročnějších režimech, např. „Gaming“). Středové pady (`B4–B9`, `D4–D9`) jsou připojeny přímo na velkou plochu GND pomocí sítě termálních prokovených otvorů (vias), které využívají desku jako chladič.
* **Striktní blokování napájení (Decoupling):** Kvůli výrazným (až 50%) proudovým špičkám laseru jsou předepsané blokovací keramické SMD kondenzátory (`10 µF`, `4,7 µF`, `1 µF` s dielektrikem `X5R`/`X7R`) umístěny v řádu milimetrů přímo u napájecích pinů senzoru.
* **Minimalizace „Hot Loops“:** Stíněné výkonové SMD tlumivky a vstupní kondenzátory `4,7 µF` jsou umístěny bezprostředně u spínacích pinů měničů TLV62568P, aby se vysokofrekvenční spínací šum nešířil do citlivých částí LiDARu.

### Jak otevřít hardwarový projekt (KiCad 8)

1. Nainstalujte [KiCad EDA](https://www.kicad.org/) (verze 8.0.x nebo novější).
2. Naklonujte repozitář:
   ```bash
   git clone [https://github.com/TheKrystof007/Bakalarka.git](https://github.com/TheKrystof007/Bakalarka.git)
   ```
3. Otevřete `lidar_pcb/lidar_pcb.kicad_pro` v aplikaci KiCad.
4. Schéma je v `lidar_pcb/lidar_pcb.kicad_sch` a návrh plošného spoje v `lidar_pcb/lidar_pcb.kicad_pcb`. Lokální knihovny (`libs/`) jsou relativně nalinkované, takže projekt se otevře bez chybějících závislostí.
5. Pro rychlou kontrolu bez instalace KiCadu je k dispozici `lidar_pcb/lidar_pcb.pdf`.

---

## Software: Architektura a simulace (STM32 a ROS 2)

### Rozdělení výpočtu: STM32 vs. palubní PC

Plnohodnotná 3D mapa (**OctoMap**) je pro běžný mikrokontrolér STM32 paměťově i výpočetně nevhodná:

| Parametr | Hodnota / odhad | Poznámka |
| :--- | :--- | :--- |
| 1 surový snímek VL53L9CX (54×42, 4 pole) | **~14,4 KB** (`14 742 B`) | Samotné vyčtení snímku problém není |
| Lokální OctoMap (6×6×4 m, voxel 10 cm) | **144 000 voxelů** (~**700 KB RAM**) | Při 20 % obsazení ~35 000 uzlů × ~20 B; při 5 cm už 4–6 MB |
| Typická RAM běžného STM32 (F4/G4) | **128–192 KB RAM** | Mapa se fyzicky nevejde (přetečení 4–6×) |
| Raycasting (2 268 paprsků × ~40 voxelů) | **~53 ms CPU / snímek** (170 MHz) | Bez rezervy na I3C, filtraci a přenos; navíc nutná synchronizace polohy dronu |

**Zvolený tok dat (Edge → ROS 2):**
1. **STM32 (Edge předzpracování):** Vyčítá data přes I3C, filtruje šum a přepočítává blízké zóny na souřadnice `[x, y, z]` pomocí předpočítané tabulky (LUT) do kompaktního binárního formátu (např. `int16_t` v milimetrech). Data odešle přes **UART / SPI / FDCAN pouze jako událost (event)** ve chvíli, kdy detekuje překážku v blízkosti – nezatěžuje tak hlavní smyčku nulovými hodnotami z prázdných snímků.
2. **Palubní PC (ROS 2 bridge):** Přijme paket, přidá časovou značku a vypublikuje standardní zprávu **`sensor_msgs/msg/PointCloud2`**. Případné skládání dat z více senzorů i transformaci do světa řeší až ROS 2 přes **TF2** bez posílání polohy dronu zpět do STM32.
3. **Mapování a vyhýbání (Palubní PC):** Konzumuje jednotný `PointCloud2` proud (stejný pro simulaci i budoucí reálný hardware).

### Simulace senzoru (`lidar_sim_node`)

* Soubor: `software/ros_ws/src/lidar_sim/src/lidar_sim_node.cpp`
* **Geometrie prostředí:** Překážka stromu je popsána matematicky přímo v pevném rámu `uav1/fixed_origin` (kmen = válec o poloměru `0,3 m` do výšky `2,5 m`, koruna = koule o poloměru `1,0 m` ve výšce `3,2 m` na pozici `[5.0, 8.0]`).
* **Věrné omezení senzoru:** Pomocí **TF2** (`uav1/fcu` vůči `uav1/fixed_origin`) uzel v každém kroku propouští pouze body v dosahu **0,05–8,8 m**, v zorném poli **55°×42°** a na přivrácené straně povrchu (*back-face culling* přes normálu).
* **Formát dat a paměť mimo zorné pole:**
  * Simulátor posílá vždy jen **aktuální snímek** (aby se choval stejně jako reálný VL53L9CX).
  * Cílovým formátem pro simulaci i reálný bridge je **`sensor_msgs/msg/PointCloud2`** (v RViz2 pak stačí nastavit vysoký `Decay Time`, aby naskenované body zůstaly svítit i po odklonění dronu).
  * Aktuální verze kódu zatím publikuje viděné body na topic **`/uav1/lidar_sim/marker`** jako `visualization_msgs/msg/Marker` (typ `POINTS`, `marker.lifetime = 0.2 s`).

### Antikolizní filtr (`safety_filter.hpp` v `Se3Controller`)

* Soubor: `software/ros_ws/src/mrs_uav_controllers/include/safety_filter.hpp` (header-only `inline` funkce bez závislostí na MRS, vstupy předávané jako `const &` bez kopírování dat).
* **Místo zásahu:** V `src/se3_controller.cpp` (uvnitř metody `SE3Controller(...)`) se funkce volá těsně **za výpočtem celkového vektoru řídicí síly `f`** (`position_feedback + velocity_feedback + integral_feedback + feed_forward`) a **před existujícími pojistkami** (`if (f(2) < 0)`, `sanitizeDesiredForce(...)`, saturace `throttle`), takže všechny ochrany kontroléru platí i pro upravený vektor. *(Platí pro výstupní režimy `ATTITUDE`, `ATTITUDE_RATE`, `CONTROL_GROUP` a `ACTUATORS_CMD`; větev `ACCELERATION_HDG` se vrací dříve.)*
* **Závislosti:** Do `CMakeLists.txt` i `package.xml` balíčku `mrs_uav_controllers` je doplněna závislost `visualization_msgs` (pro odběr `/uav1/lidar_sim/marker`).
* **Aktuální chování (MVP):** Samotná logika vyhýbání se teprve ladí. Současná verze pouze detekuje nejbližší nebezpečný bod v dynamické brzdné vzdálenosti (`stop_distance + v² / (2 · a_max)`), odebere složku síly `f` mířící k překážce a přidá brzdnou sílu úměrnou rychlosti směrem k objektu (dron se zastaví), bez řešení pokročilé dynamiky nebo hledání nejbližšího bezpečného vektoru pro oblet.

---

## Jak spustit simulaci a vizualizaci

### Požadavky a prostředí

* **OS a middleware:** Ubuntu 24.04, ROS 2 Jazzy, MRS UAV System (předkompilován v `/opt/ros/jazzy/`).
* **Testované prostředí:** MacBook Pro 2017 (Intel, 8 GB RAM) v UTM VM (optimalizováno s nižší alokací zdrojů).
* **Spouštěč:** `tmuxinator` (konfigurace v `software/mrs_one_drone/session.yml`, společné `pre_window` nastavuje `UAV_NAME=uav1`, `UAV_TYPE=x500`, `USE_SIM_TIME="true"`, `RMW_IMPLEMENTATION=rmw_zenoh_cpp`).

### Spuštění krok za krokem

1. **Překlad vlastních balíčků** *(nutné jen po úpravě C++ kódu; samotný MRS simulátor se nepřekládá)*:
   ```bash
   cd ~/Bakalarka/software/ros_ws
   colcon build --packages-select lidar_sim mrs_uav_controllers --symlink-install
   source install/setup.bash
   ```
2. **Spuštění celé simulace jedním příkazem:**
   ```bash
   sim
   ```
   Příkaz sám vytvoří `tmux` session (není nutné být předem v `tmux`) a spustí `router`, `simulator`, `hw_api`, `core`, `status`, `takeoff`, `commands`, `rviz`, `reconfigure`, `layout` i vlastní uzel `lidar_sim` (ten čeká na `waitForCore` a sám si načte `~/Bakalarka/software/ros_ws/install/setup.bash`).
3. **Zobrazení překážky ve vizualizaci (RViz2):**
   * Zkontroluj, že **Fixed Frame** v RViz2 je nastaven na `uav1/fixed_origin`.
   * Přidej display **Marker** (po přechodu na nový formát **PointCloud2**) s topicem `/uav1/lidar_sim/marker`.
   * Body stromu se vykreslí ve chvíli, kdy se dron dívá směrem k `[5.0, 8.0]` (FoV 55°×42°, dosah 0,05–8,8 m).
   * *Tip pro perzistenci bodů mimo zorné pole:* po přechodu na `PointCloud2` nastav v RViz2 u tohoto displaye parametr **Decay Time** (např. na `60` s).

### Aliasy a rychlé ovládání

Pro pohodlnou práci jsou v `~/.bashrc` nastaveny zkratky (po úpravě `~/.bashrc` vždy spusť `source ~/.bashrc`):

| Alias | Účel | Nastavení / použití |
| :--- | :--- | :--- |
| `sim` | Spustí kompletní simulaci včetně RViz2 a `lidar_sim_node` z jakékoli složky | `alias sim='cd ~/Bakalarka/software/mrs_one_drone && ./start.sh'` |
| `lcompile` | Přeloží balíček `lidar_sim` v `~/Bakalarka/software/ros_ws/` | Po každé změně v `lidar_sim_node.cpp` |
| `lrun` | Ručně spustí `lidar_sim_node` | Pro samostatné testování mimo `tmux` |

### Údržba, Git a řešení častých problémů

* **Restart simulace po úpravě `session.yml`:**
  ```bash
  tmux kill-server
  sim
  ```
* **RViz se nespustil / chyba v `session.yml`:** YAML je přísně citlivý na odsazení – používej **pouze mezery** (nikdy tabulátory): `- <okno>:` má **2 mezery**, `layout:` / `panes:` **6 mezer**, příkaz pod `panes:` **8 mezer**. Konkrétní chybu lze zkontrolovat přepnutím na záložku `rviz` ve spodní liště `tmux`.
* **Ověření správného workspace pro `lidar_sim`:**
  ```bash
  ros2 pkg prefix lidar_sim
  # Očekávaný výstup: /home/kucak/Bakalarka/software/ros_ws/install/lidar_sim
  ```
* **Commit v Gitu z libovolné podsložky:**
  ```bash
  git add -A && git commit -m "popis změn"
  ```
  *(Příkaz `git add .` přidává pouze soubory v aktuální složce – např. ze `software/mrs_one_drone/` vynechá změny v `ros_ws/` i `dokumentace/`.)*

---

## Postup práce a plán (Roadmap)

**Fáze 1: Hardware a návrh PCB (KiCad 8)**
- [x] Výběr senzoru VL53L9CX a návrh napájecí i komunikační koncepce (buck měniče TLV62568P, level shiftery TXB0102/TXB0104, JST-GH)
- [x] Návrh elektrického schématu (`lidar_pcb.kicad_sch`)
- [x] Výběr SMD komponent a přiřazení pouzder (Footprints + lokální knihovny SnapEDA)
- [x] Návrh plošného spoje (`lidar_pcb.kicad_pcb`) – souvislá GND rovina, termální vias, decoupling, minimalizace „hot loops“
- [x] Export rychlého náhledu zapojení do PDF (`lidar_pcb.pdf`)
- [x] Přidání kontrolních LED a finální kontrola pravidel (ERC / DRC)
- [ ] Výroba PCB a osazení prototypu součástkami v přetavovací peci
- [ ] Hardwarové oživení a proměření napájecích větví (3,3 V a 1,2 V)

**Fáze 2: Firmware a komunikace (STM32)**
- [x] Výběr architektury a číselné ověření limitů STM32
- [x] Návrh event-driven přenosu (filtrování a odeslání dat pouze při detekci blízké překážky)
- [ ] Integrace I3C driveru na řídicí jednotce (STM32)
- [ ] Spolehlivé a rychlé vyčítání surových dat ze senzoru VL53L9CX
- [ ] Předzpracování, filtrace šumu a přepočet zón na `[x, y, z]` přes LUT (kompaktní binární paket)
- [ ] Odesílání událostí přes UART / SPI / FDCAN do ROS 2 bridge uzlu na palubním PC
- [ ] Implementace různých profilů skenování (např. *Precision mode* vs. *Ambient mode*)
- [ ] Návrh a nasazení komprese dat pro budoucí zapojení více LiDAR senzorů současně

**Fáze 3: Simulace a vizualizace (ROS 2)**
- [x] Konfigurace prostředí Ubuntu 24.04 + ROS 2 Jazzy + MRS UAV System (optimalizace pro UTM VM)
- [x] Automatizace spouštění (`session.yml`, aliasy `sim`, `lcompile`, `lrun`)
- [x] Základní C++ uzel `lidar_sim_node` s geometrickou překážkou stromu v rámci `uav1/fixed_origin`
- [ ] Omezení výstupu na zorné pole VL53L9CX (55°×42°), dosah (0,05–8,8 m) a odvrácenou stranu (*back-face culling*) přes TF2
- [ ] Přechod výstupu `lidar_sim_node` z `visualization_msgs/msg/Marker` na `sensor_msgs/msg/PointCloud2`
- [ ] Vizuální ukládání naskenovaných bodů mimo FoV pomocí vysokého `Decay Time` v RViz2
- [ ] Rozšíření scény o další překážky a testovací scénáře

**Fáze 4: Antikolizní algoritmus, mapování a letové zkoušky**
- [x] Analýza palubního řízení MRS (`Se3Controller` – identifikace zásahu do vektoru řídicí síly `f`)
- [x] Vytvoření odděleného modulu `safety_filter.hpp` a napojení do `se3_controller.cpp` (včetně doplnění závislosti `visualization_msgs`)
- [x] První funkční MVP: odebrání složky síly k překážce a brzdění podle dynamické brzdné dráhy
- [ ] Oprava a odladění reakce na objekt zjištěných při prvních testech
- [ ] Přepnutí vstupu `safety_filter.hpp` na `sensor_msgs/msg/PointCloud2` (a případně větev pro `ACCELERATION_HDG`)
- [ ] Implementace plného vyhnutí (zohlednění dynamiky dronu a hledání nejbližšího bezpečného vektoru)
- [ ] Integrace 3D mapování na palubním PC (např. OctoMap / lokální voxel grid)
- [ ] Otestování reálných vlastností VL53L9CX (vliv okolního světla, teploty a dosahu)
- [ ] Letové zkoušky a finální ladění systému v reálném prostředí

---

## Užitečné odkazy

* **KiCad EDA:** [https://www.kicad.org/](https://www.kicad.org/)
* **RViz2 Marker display types (ROS 2 Jazzy):** [docs.ros.org — Marker Display types](https://docs.ros.org/en/jazzy/Tutorials/Intermediate/RViz/Marker-Display-types/Marker-Display-types.html)
* **Definice zpráv OctoMap (`octomap_msgs`, ROS 2 Jazzy):** [docs.ros.org — octomap_msgs](https://docs.ros.org/en/jazzy/p/octomap_msgs/)
* **Definice senzorových zpráv (`sensor_msgs`, vč. `PointCloud2`):** [doc.edgefirst.ai — sensor_msgs](https://doc.edgefirst.ai/latest/perception/api/sensor_msgs/)
* **Odkaz na repo bakalařske prace:** [https://github.com/TheKrystof007/Bakalarka_text](https://github.com/TheKrystof007/Bakalarka_text)