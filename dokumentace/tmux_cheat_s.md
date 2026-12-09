# Základní zkratky a příkazy pro práci s `tmux`

Všechny klávesové zkratky uvnitř `tmux` se zadávají ve dvou krocích: nejprve stiskneš a pustíš řídicí zkratku **`Ctrl + b`** (tzv. *prefix*) a hned poté stiskneš příslušnou klávesu.

### Záložky (Windows) – přepínání mezi uzly simulace
* `Ctrl + b` následně `0` až `9` – přepnutí na konkrétní záložku podle čísla (např. `4` pro status, `5` pro takeoff, `7` pro rviz)
* `Ctrl + b` následně `n` – přepnutí na další záložku (*next*)
* `Ctrl + b` následně `p` – přepnutí na předchozí záložku (*previous*)
* `Ctrl + b` následně `w` – zobrazení interaktivního seznamu všech záložek a panelů (výběr šipkami + `Enter`)
* `Ctrl + b` následně `c` – vytvoření nové prázdné záložky (*create*)

### Panely (Panes) – rozdělení obrazovky v jedné záložce
* `Ctrl + b` následně `%` – rozdělení aktuálního okna svisle (vedle sebe)
* `Ctrl + b` následně `"` – rozdělení aktuálního okna vodorovně (pod sebe)
* `Ctrl + b` následně `šipka` – přesun kurzoru mezi jednotlivými panely
* `Ctrl + b` následně `z` – zvětšení aktivního panelu na celou obrazovku / návrat zpět (*zoom*)
* `Ctrl + b` následně `x` – zavření aktivního panelu (potvrdit klávesou `y`)

### Posouvání textu (rolování logů)
* `Ctrl + b` následně `[` – vstup do režimu prohlížení a kopírování (pak lze rolovat šipkami, `PageUp`/`PageDown` nebo kolečkem myši)
* `q` – ukončení režimu prohlížení a návrat do živého terminálu

### Ukončení a odpojení relace
* `Ctrl + b` následně `K` (velké K, tedy `Shift + K`) – **kompletní vypnutí celé MRS simulace** (specifická zkratka v MRS konfiguraci)
* `Ctrl + b` následně `d` – odpojení od relace (*detach*), simulace dál běží na pozadí
* `Ctrl + b` následně `&` – zavření celé aktuální záložky (potvrdit klávesou `y`)

### Příkazy pro správu relací z běžného terminálu
* `tmux ls` – výpis všech aktuálně běžících `tmux` relací na pozadí
* `tmux attach` (nebo `tmux a`) – znovupřipojení k běžící relaci na pozadí
* `tmux kill-server` – tvrdé ukončení všech `tmux` relací a procesů na pozadí (kompletní reset simulace)
