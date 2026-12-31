
# NOTES
** tento dokument je vytvořený pouze pro ukládání dat které díky mojí paměti zlaté rybičky nedokážu udržet v hlavě. Nejspíš nebude dobře strukturovaný a je možné, že bude obsahovat chyby, gramatické chyby, nedokonlosti a vulgarizmy. **

# Obsah
- [Hardware](#hardware)
- [Software](#software)
---

# HARDWARE
BUCK
3,3V … https://cz.mouser.com/cs/ProductDetail/Texas-Instruments/TLV62568PDRLT?qs=0C8XhJW8e4oKFfzu2XrS3g%3D%3D
1,2V … stejný

VOLTAGE LEVEL TRANSLATOR	
4_pin … https://cz.mouser.com/en/ProductDetail/Texas-Instruments/SN74AXC4T774BQBR?qs=KUoIvG%2F9IlanPyIekKfmTQ%3D%3D
2_pin … https://cz.mouser.com/en/ProductDetail/Texas-Instruments/TCA39306DCUR?qs=Wj%2FVkw3K%252BMBjyHfLT3ea4A%3D%3D

DIODY
cervena … https://cz.mouser.com/en/ProductDetail/LITEON/LTST-C190KRKT?qs=kAD5fFa1n5VY3YYNWPC1Fg%3D%3D
zluta … https://cz.mouser.com/en/ProductDetail/LITEON/LTST-C190KSKT?qs=ebQBSvamkgydgzdxPGqIeg%3D%3D
zelena … https://cz.mouser.com/en/ProductDetail/LITEON/LTST-C190KGKT?qs=205qCy6M2Q%252BAdcgwUZktqw%3D%3D

## Poznámky
- piny pro logiku a vykonnou část je dostatecne deleni (více by bylo zbytečné)
- kabely na nucleo napajet a k PCB je pripojit konektorem JST-GH (koupit 10pin s druhou stranou volnou a dostatecne dlouhy kabel, aby se dal zkratit pa nozadovanou delku a zakroutit)
- je nutne pripajet odpor na spojeni kabelu s nucleem. Nutno vypočítat a dobře propojit (krátké nožičky a mechanicky odolné)
- PG je 3,3V pokud buck dava vice jak 95% pozadovane hodnoty a 0V pokud tam je pod 90% 
- u 4 pin transformatoru napeti si musim kontrolovat zda piny sedi s tim co obednavam. Muze se to menit. 

## TO DO
- Je potřeba nastavit R15 a C12 … kdyby tam nebyl ten odpor tak by mohl kondenzátor rozkmitat 

## KiCad poznámky
- d … posunuti dratu
- e … nastavení
- b … zaplnění oblastí 


# SOFTWARE

## Spuštění simulace
"cd /opt/ros/jazzy/share/mrs_multirotor_simulator/tmux/mrs_one_drone
./start.sh" ... zapne symulaci (presune se to do dir, kde je zkompilovaný program pro symulaci a dron.)

## Info
- vyuziva se ubuntu jelikoz nejlepe komunikujje s ROS 2 (robot operating system)
- ve slozce "/opt/ros/jazzy/" josu zkompilovane binarky

# ja na vizualizaci
- vytvorit node ktery mi bude symulovat prijimani dat z nuclea
- posilat marker na topic (bude obsahovat data v prostoru)
	- z nej budu odebirat jak v controleru tak ve bizualizaci
	- 
- prijimani dat z topicu (coz je spoj mezi nodes) si nastavim primo v GUI
- 

!!!
- zacatek kodu co mam upravovat je na radku 1354
	- hledat: ired orientation + throttle

# Co jsme si rekli
- 

# zkompilovani casti ve slozce
- prikaz: colcon build --allow-overriding mrs_uav_controllers --symlink-install 
	- musim ale byt ve spravne slozce
- natvrdo prekompilovat:  !!! sudo rm -rf install log build !!! 
	- jenom dyby prebuildeni nefungovalocolcon build --allow-overriding mrs_uav_controllers --symlink-install 

# Co udelat:
- chtelo by to nejaky pocitac na tery hodim linux
- distribuci linuxu nujdu u Vaska na gitu
	- https://github.com/vaclavriss/my_linux_setup
	- je to odlehcena verze ubuntu linuxu i s pluginy
- udelat si tmux cheat sheat s napovedama pro ovladani
	- idealne k tomu prihodit i druchy linux cheat sheat
- podivat se jestli notebook doma funguje a kdyztak ho rozchodit


# k psani prace

- pozor na citae a kvalitni clanky o ktere se opiram
- nejprve si sepsat o cem budu psat v bodech
- psat po castech, popsat blok informaci v celku a potom je spojit
- stejne dlouhe casti: Title, Abstract, Introsuction, Rest of the paper)
- odpovedet na otezky v README_thesis_tutorial.md pro introduction


# co bude v bakalarce

- pridat porovnani pristupu a duvod moji volby CBF, ...
