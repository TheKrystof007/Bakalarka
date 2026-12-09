# Linux, ROS 2 a Git – Cheat-sheet pro vývoj (WSL 2)

Tento přehled shrnuje základní příkazy pro práci v terminálu Ubuntu (WSL 2), příkazy použité při nastavování prostředí, překlad ROS 2 balíčků pomocí `colcon` a verzování kódu přes `git`.

---

## 1. Základní pohyb a správa souborů

### Výpis obsahu složky (`ls`)
Zobrazí soubory a složky v aktuálním adresáři.
```bash
ls -la
```
* `ls` (*list*) – základní příkaz pro výpis obsahu složky.
* `-l` (*long*) – zobrazí podrobnosti (oprávnění, vlastníka, velikost, datum úpravy).
* `-a` (*all*) – zobrazí i skryté soubory začínající tečkou (např. `.bashrc`, `.gitignore`).

### Stromová struktura adresářů (`tree`)
Vykreslí přehlednou stromovou strukturu složek do zvolené hloubky.
```bash
tree -L 2 ~/BC
```
* `tree` – nástroj pro vykreslení stromu adresářů.
* `-L 2` (*level*) – omezí hloubku výpisu pouze na 2 úrovně podsložek.
* `~/BC` – cílová cesta (`~` je zkratka pro domovskou složku `/home/uzivatel`).

### Změna adresáře (`cd`) a zjištění aktuální cesty (`pwd`)
```bash
cd ~/BC/ros_ws/src
pwd
```
* `cd` (*change directory*) – přesune tě do zadané složky (`cd ..` = o úroveň výš, `cd ~` nebo jen `cd` = návrat do domovské složky).
* `pwd` (*print working directory*) – vypíše absolutní cestu ke složce, ve které se právě nacházíš.

### Vytváření složek (`mkdir`)
```bash
mkdir -p ~/BC/ros_ws/src
```
* `mkdir` (*make directory*) – vytvoří novou složku.
* `-p` (*parents*) – vytvoří i všechny nadřazené složky v cestě, pokud ještě neexistují (a nevyhodí chybu, pokud už složka existuje).

### Přesun, přejmenování (`mv`) a kopírování (`cp`)
```bash
mv ~/ros_ws ~/BC/
cp -r /opt/ros/jazzy/share/mrs_multirotor_simulator/tmux/mrs_one_drone ~/BC/
```
* `mv` (*move*) – přesune soubor/složku na nové místo, nebo ji přejmenuje (pokud zůstane ve stejné složce).
* `cp` (*copy*) – zkopíruje soubor.
* `-r` (*recursive*) – nutné při kopírování celých složek včetně jejich obsahu.

### Mazání souborů a složek (`rm`)
```bash
rm -rf ~/build ~/install ~/log
```
* `rm` (*remove*) – trvale smaže soubory (v Linuxu neexistuje koš!).
* `-r` (*recursive*) – smaže celou složku včetně všech podsložek a souborů.
* `-f` (*force*) – vynutí smazání bez dotazování na potvrzení u jednotlivých souborů.

### Symbolický odkaz (`ln -s`)
Vytvoří „zkratku“ (propojení) mezi složkou v tvém Git repozitáři a pracovním prostorem ROS 2, aniž bys soubory duplikoval.
```bash
ln -s ~/Bakalarka/software/ros2_packages/lidar_avoidance ~/BC/ros_ws/src/lidar_avoidance
```
* `ln` (*link*) – vytvoří odkaz na soubor nebo adresář.
* `-s` (*symbolic*) – vytvoří symbolický odkaz (obdoba zástupce ve Windows). Změny v jedné složce se okamžitě projeví v druhé.

---

## 2. Editace textu, vyhledávání a schránka (WSL ↔ Windows)

### Terminálový textový editor (`nano`)
Jednoduchý editor pro rychlé úpravy konfigurací přímo v terminálu.
```bash
nano ~/.bashrc
```
* `Ctrl + O` následně `Enter` – uloží změny do souboru (*Write Out*).
* `Ctrl + X` – ukončí editor `nano`.
* `Ctrl + W` – vyhledávání textu v souboru (*Where Is*).
* `Ctrl + K` – vyjme (smaže) celý aktuální řádek.

### Kopírování výstupu z Linuxu do schránky Windows (`iconv` + `clip.exe`)
Převede text z linuxového kódování (UTF-8) do kódování Windows (UTF-16LE) a pošle ho do schránky, abys ho mohl vložit přes `Ctrl + V` ve Windows (včetně české diakritiky).
```bash
cat soubor.txt | iconv -f utf-8 -t utf-16le | clip.exe
```
* `cat soubor.txt` – vypíše celý obsah souboru na standardní výstup.
* `|` (*pipe / roura*) – vezme výstup příkazu vlevo a pošle ho jako vstup příkazu vpravo.
* `iconv` – nástroj pro převod znakových sad.
* `-f utf-8` (*from*) – vstupní kódování textu je UTF-8 (standard v Linuxu).
* `-t utf-16le` (*to*) – výstupní kódování je UTF-16 Little Endian (vyžaduje schránka Windows, jinak se rozbije diakritika).
* `clip.exe` – nativní program Windows, který uloží přijatý vstup do systémové schránky.

### Hromadné nahrazení textu v souboru (`sed`)
Použili jsme při opravě cest v konfiguračním souboru `.bashrc` po přesunu workspace do složky `BC`.
```bash
sed -i 's|/home/kucak/ros_ws|/home/kucak/BC/ros_ws|g' ~/.bashrc
```
* `sed` (*stream editor*) – proudový editor pro úpravu textu bez otevírání souboru.
* `-i` (*in-place*) – uloží změny přímo do původního souboru (bez `-i` by se výsledek jen vypsal do terminálu).
* `'s|co|cim|g'` – příkaz pro nahrazení (*substitute*): najde řetězec `co` a nahradí ho za `cim`; oddělovač `|` je použit místo klasického `/` kvůli lomítkům v cestách; `g` (*global*) nahradí všechny výskyty na řádku.

### Výpis konce souboru (`tail`) a filtrování výstupu (`grep`)
```bash
tail -n 5 ~/.bashrc
ros2 pkg list | grep lidar
```
* `tail -n 5` – vypíše posledních 5 řádků souboru (hodí se pro kontrolu, zda se na konec souboru správně připsala konfigurace).
* `grep lidar` – vyfiltruje ze vstupu pouze řádky obsahující slovo `lidar`.

---

## 3. Systémová práva, konfigurace sítě a správa WSL

### Zápis do systémového souboru s právy správce (`echo` + `sudo tee`)
Použili jsme pro přidání pravidla upřednostňujícího IPv4 v `/etc/gai.conf` (oprava zasekávání stahování VS Code Serveru) a pro úpravu `~/.tmux.conf`.
```bash
echo "precedence ::ffff:0:0/96  100" | sudo tee -a /etc/gai.conf
```
* `echo "..."` – vypíše zadaný textový řetězec.
* `sudo` (*superuser do*) – spustí následující příkaz s právy administrátora (`root`).
* `tee` – přečte vstup z roury a zapíše ho jak do souboru, tak do terminálu (na rozdíl od přesměrování `>>`, které by selhalo, protože přesměrování v shellu neběží pod `sudo`).
* `-a` (*append*) – připojí text na konec souboru (bez `-a` by se celý soubor přepsal a smazal původní obsah).

### Nastavení `sudo` bez zadávání hesla a oprávnění souborů (`chmod`)
```bash
echo "kucak ALL=(ALL) NOPASSWD: ALL" | sudo tee /etc/sudoers.d/kucak-nopasswd
sudo chmod 0440 /etc/sudoers.d/kucak-nopasswd
```
* `chmod` (*change mode*) – mění přístupová práva k souboru.
* `0440` – práva pouze pro čtení (`4`) pro vlastníka a skupinu, žádná práva (`0`) pro ostatní uživatele (povinné bezpečnostní pravidlo pro soubory v `/etc/sudoers.d/`).

### Ukončení zaseknutých procesů a restart WSL
* `Ctrl + C` – pošle procesu signál k ukončení (`SIGINT`).
* `Ctrl + Z` a následně `kill -9 %1` – uspí běžící proces na pozadí a následně ho násilně ukončí (`SIGKILL`).
* `wsl --shutdown` *(spouští se ve Windows PowerShell / CMD)* – kompletně vypne virtuální stroj WSL 2 (pomáhá při zamrznutí jádra nebo sítě v Ubuntu).

---

## 4. ROS 2 a kompilace (`colcon`)

### Vytvoření nového C++ balíčku (`ros2 pkg create`)
```bash
ros2 pkg create --build-type ament_cmake lidar_sim --dependencies rclcpp visualization_msgs geometry_msgs
```
* `ros2 pkg create` – vygeneruje adresářovou kostru nového balíčku včetně konfiguračních souborů `package.xml` a `CMakeLists.txt`.
* `--build-type ament_cmake` – určuje, že balíček bude psaný v **C++** a pro překlad využije systém CMake (pro Python se používá `ament_python`).
* `lidar_sim` – název vytvářeného balíčku (a výsledné složky).
* `--dependencies ...` – seznam knihoven, na kterých uzel závisí (`rclcpp` = C++ API pro ROS 2, `visualization_msgs` = zprávy pro vykreslování v RViz, `geometry_msgs` = souřadnice bodů a vektorů).

### Překlad (kompilace) balíčků (`colcon build`)
Spouští se vždy z kořenové složky workspace (`~/BC/ros_ws`).
```bash
colcon build --packages-select lidar_sim --symlink-install
```
* `colcon build` – sestaví a zkompiluje balíčky ve složce `src/` a uloží výsledky do `build/` a `install/`.
* `--packages-select lidar_sim` – přeloží pouze vybraný balíček `lidar_sim` místo všech balíčků ve workspace (výrazně šetří čas).
* `--symlink-install` – místo kopírování souborů do `install/` vytvoří symbolické odkazy (u Python uzlů pak není nutné po každé úpravě kódu znovu kompilovat).

### Načtení zkompilovaného prostředí (`source`)
```bash
source ~/BC/ros_ws/install/setup.bash
```
* `source` – načte proměnné prostředí do aktuálního terminálu, aby ROS 2 věděl o tvých nově přeložených balíčcích a uzlech (přidává se na konec `~/.bashrc`, aby se spouštělo automaticky).

### Spouštění a diagnostika uzlů v běžícím systému
```bash
ros2 run lidar_sim lidar_sim_node
ros2 topic list
ros2 topic echo /uav1/lidar_sim/marker
ros2 topic hz /uav1/lidar_sim/marker
rqt_graph
```
* `ros2 run <balik> <uzel>` – spustí konkrétní zkompilovaný uzel ze zadaného balíčku.
* `ros2 topic list` – vypíše všechny aktivní komunikační kanály (topicy) v síti.
* `ros2 topic echo <topic>` – vypisuje v reálném čase obsah zpráv, které po daném topicu tečou.
* `ros2 topic hz <topic>` – měří a vypisuje frekvenci (v Hz), jakou na topic chodí zprávy.
* `rqt_graph` – otevře grafické okno se schématem všech běžících uzlů a topiců, které je propojují.

### Kontrola a instalace chybějících ROS 2 závislostí
```bash
ros2 pkg list | grep rclcpp
rosdep install --from-paths src --ignore-src -r -y
```
* `ros2 pkg list` – vypíše všechny balíčky, které ROS 2 v systému vidí (vlastní i systémové z `/opt/ros/jazzy`).
* `rosdep install ...` – projde soubory `package.xml` ve složce `src` a automaticky přes `apt` doinstaluje chybějící knihovny (`-r` = pokračovat i při chybě, `-y` = automaticky potvrdit instalaci).

---

## 5. Verzování kódu (`git` a GitHub)

### Stažení existujícího repozitáře (`git clone`)
```bash
git clone -b ros2 https://github.com/ctu-mrs/mrs_core_examples.git
```
* `git clone <url>` – stáhne celý vzdálený repozitář z GitHubu do nové složky.
* `-b ros2` (*branch*) – stáhne konkrétní větev repozitáře (v tomto případě větev určenou pro ROS 2).

### Inicializace nového repozitáře a propojení s GitHubem
Používá se pouze jednou při zakládání nového projektu.
```bash
git init
git branch -M main
git remote add origin https://github.com/TheKrystof007/Bakalarka.git
git push -u origin main
```
* `git init` – vytvoří v aktuální složce nový lokální Git repozitář (skrytou složku `.git`).
* `git branch -M main` – přejmenuje hlavní lokální větev na `main`.
* `git remote add origin <url>` – uloží adresu vzdáleného repozitáře na GitHubu pod zkratku `origin` (pokud ses překlepl, adresu přepíšeš pomocí `git remote set-url origin <nova_url>`).
* `git push -u origin main` – odešle data na `origin` do větve `main` a přepínačem `-u` (*--set-upstream*) uloží tuto vazbu jako výchozí (příště stačí psát jen `git push`).

### Každodenní pracovní cyklus (uložení a zálohování změn)
```bash
git status
git add .
git commit -m "Popis provedených změn"
git push
```
* `git status` – ukáže stav souborů (červeně = upravené/nové nepřipravené soubory, zeleně = soubory připravené ke commitu).
* `git add .` – přidá všechny změněné a nové soubory (kromě těch v `.gitignore`) do tzv. *staging area* (přípravy k uložení). Lze přidat i jen jeden konkrétní soubor: `git add README.md`.
* `git commit -m "..."` – vytvoří trvalý bod v historii (snímek) s povinným popisným komentářem (`-m` = *message*).
* `git push` – nahraje všechny lokální commity na GitHub.
* `git pull` – stáhne nejnovější změny z GitHubu do tvého počítače (pokud jsi něco upravil přímo na webu nebo na jiném PC).
