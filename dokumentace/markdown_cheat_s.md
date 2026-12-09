
# NOTES

** tento dokument je vytvořený pouze pro ukládání dat které díky mojí paměti zlaté rybičky nedokážu udržet v hlavě. Nejspíš nebude dobře strukturovaný a je možné, že bude obsahovat chyby, gramatické chyby, nedokonlosti a vulgarizmy. **

# Obsah
- [Tahák Markdown](#tahák-markdown)
    - [Základní formátování](#základní-formátování)
    - [Seznamy a odškrtávací body](#seznamy-a-odškrtávací-body)
    - [Bloky kódu](#bloky-kódu)
    - [Tabulky](#tabulky)
    - [Grafy a diagramy (Mermaid)](#grafy-a-diagramy-mermaid)
    - [Matematika (LaTeX)](#matematika-latex)
    - [Další vychytávky](#další-vychytávky)

---

# Tahák Markdown

Nápověda pro práci s Markdown. Popisuje základní symtax a pojmy formátu.

## Základní formátování

| Syntaxe | Výsledek / Funkce |
| :--- | :--- |
| `# H1` až `###### H6` | Nadpisy úrovně 1 až 6 |
| `**text**` | **Tučné písmo** |
| `*text*` | *Šikmé písmo (kurzíva)* |
| `***text***` | ***Tučná kurzíva*** |
| `~~text~~` | ~~Přeškrtnutý text~~ |
| `` `kód` `` | Inline kód v řádku |
| `[popisek](https://url.cz)` | Klikací odkaz |
| `[sekce](#název-nadpisu)` | Odkaz na nadpis v dokumentu |
| `![popisek](cesta/obrazek.png)` | Vložení obrázku |
| `> text` | Citace / zvýrazněný blok |
| `---` | Vodorovná oddělovací čára |
| `\*text\*` | Zpětné lomítko vypne formátování |

---

## Seznamy a odškrtávací body

**Odrážky a zanoření (odsazení 2 mezery nebo Tab):**
- Položka 1
  - Podpoložka 1.1
- Položka 2

**Číslovaný seznam:**
1. První krok
2. Druhý krok

**Odškrtávací body (Task list):**
- [ ] Neudělaný úkol
- [x] Hotový úkol

---

## Bloky kódu

**Terminál (`bash` / `sh`):**
```bash
g++ -Wall -Wextra -O2 main.cpp -o program
./program
```

**C++ (`cpp`):**
```cpp
#include <iostream>

int main() {
    std::cout << "Hello World\n";
    return 0;
}
```

---

## Tabulky

Zarovnání sloupců určují dvojtečky na druhém řádku (`:---` vlevo, `:---:` na střed, `---:` vpravo):

| Sloupec vlevo | Sloupec na střed | Sloupec vpravo |
| :--- | :---: | ---: |
| Data A | 10 | 100 Kč |
| Data B | 20 | 250 Kč |

---

## Grafy a diagramy (Mermaid)

**Vývojový diagram (Flowchart):**
```mermaid
flowchart LR
    A[Vstup] --> B{Podmínka?}
    B -->|Ano| C[Akce 1]
    B -->|Ne| D[Akce 2]
    C --> E((Konec))
    D --> E
```

**Sekvenční diagram (např. komunikace mezi moduly):**
```mermaid
sequenceDiagram
    Klient->>Server: Požadavek (GET)
    Server-->>Klient: Odpověď (200 OK)
```

---

## Matematika (LaTeX)

| Syntaxe | Výsledek / Funkce |
| :--- | :--- |
| `$E = mc^2$` | Vzorec v řádku |
| `$$\int_0^\infty e^{-x} dx = 1$$` | Samostatný centrovaný vzorec |

---

## Další vychytávky

**Sbalovací sekce (ideální na schování tohoto taháku nebo dlouhých logů):**
<details>
<summary>Klikni pro rozbalení</summary>

Tady může být jakýkoliv Markdown text, kód nebo obrázek (nech prázdný řádek pod `</summary>`).

</details>

**Barevné boxy / Callouts (GitHub, Obsidian):**
> [!NOTE]
> Běžná poznámka.

> [!TIP]
> Užitečný tip.

> [!WARNING]
> Varování před chybou nebo problémem.



**Poznámka pod čarou:**
Text s odkazem na poznámku[^1].

[^1]: Vysvětlení dole na stránce.
