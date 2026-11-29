<!--
| Date | Summary | Reason | Ticket | Model |
| 2026-11-29 | Define the first release scope and development stages. | Record the selected variables and the order of evaluation, insertion and preview. | | GPT-6.2-sol |
| 2026-11-29 | Record the F7 directory name template proposal. | Preserve requirements, examples and open design choices for the 0.17 development branch. | | GPT-6 |
-->

# F7 – proměnné v názvu nového adresáře

**Stav k 29. listopadu 2026:** návrh k diskusi. Vývojová větev `feature/f7-directory-variables` ve forku `majklvi/salamander` vychází z upstreamové větve `release/5.0-samandarin-0.17`. Odkazy na zdrojový kód níže vedou na revizi, proti které byl návrh ověřen. [Výchozí commit 0e9401c18](https://github.com/KRtkovo-eu-AI/salamander/commit/0e9401c18bc17b7d24db069e93160b82d1fa36d2)

## Co má uživatel získat

Uživatel opakovaně vytváří adresář s dnešním datem. Do F7 jednou zadá `<YYYY>-<MM>-<DD>`. Dne 29. listopadu 2026 vznikne `2026-11-29`. Následující den vybere **stejnou položku historie** a vznikne `2026-11-30`.

- **Zápis.** Znaky `<` a `>` ohraničují jméno proměnné. V běžném názvu adresáře ve Windows jsou zakázané. Zpětné lomítko slouží v cestě jako oddělovač adresářů. Před proměnnou se nepíše žádný zvláštní prefix.
- **Skládání názvu.** Proměnné lze kombinovat s běžným textem i psát těsně za sebe. Původní příklad `<YYYY>-<MM><DD>` dává `2026-1129`. Druhou pomlčku ve výsledku `2026-11-29` určuje druhá pomlčka v šabloně.
- **Historie.** Pole i jeho historie obsahují původní šablonu. Při každém použití se hodnoty vyhodnotí znovu. Stávající nastavení ukládání historie se vztahuje i na šablony.
- **Výběr a zpětná vazba.** Uživatel může proměnnou vybrat myší bez znalosti jejího zápisu nebo klávesové zkratky. Při psaní i při výběru šablony z historie má vidět výsledný název ještě před potvrzením.
- **Běžné použití F7.** Kdo napíše `Faktury` a stiskne Enter, má dostat dnešní vzhled dialogu, ovládání i výsledek. Šipka uvnitř pole dál otevírá historii. V běžném stavu nemá být prázdný řádek vyhrazený pro náhled.

## Plán první verze

### Výběr 13 proměnných

| Skupina | Proměnné pro první verzi |
| --- | --- |
| Datum a jeho části | `<DATE>`, `<YYYY>`, `<YY>`, `<MM>`, `<DD>` |
| Slovní názvy | `<MONTHNAME>`, `<DAYNAME>` |
| Čas a jeho části | `<TIME>`, `<HH>`, `<MIN>`, `<SS>` |
| Uživatel a počítač | `<USER>`, `<PC>` |

Číselné hodnoty mají pevný formát. Slovní názvy se řídí místním nastavením Windows. Z dalších kandidátů mají přednost `<OTHERFOLDER>` a `<BASENAME>`, protože využívají práci se dvěma panely a položkou pod kurzorem.

### Pořadí vývoje

1. **Vyhodnocení šablony a historie.** Začít na místních a síťových cestách Windows včetně UNC. Při potvrzení použít jediný snímek místního času pro všechny časové proměnné. V poli a historii zachovat původní šablonu a výslednou cestu předat stávajícímu vytváření adresářů. Neznámou nebo nedokončenou proměnnou oznámit před vytvořením prvního adresáře a umožnit opravu původního zadání. Ověřit běžný název `Faktury`, použití stejné šablony z historie další den a proměnné ve více částech cesty, například `Fotky\<YYYY>\<MM>`.
2. **Nabídka proměnných.** Do místní nabídky pole přidat položku **Vložit proměnnou ▸**. U každé volby zobrazit lokalizovaný popis, zápis a příklad hodnoty. Výběr vloží zápis na místo kurzoru nebo nahradí označený text. Samostatné tlačítko podle pluginu Renamer, našeptávání po `<` a zkratka `Ctrl+mezerník` jsou kandidáty pro další rozšíření po dokončení základního ovládání.
3. **Živý náhled.** Použít stejné vyhodnocení jako při potvrzení. Po první úplné proměnné ukázat pod polem výsledek a přepočítat jej při psaní i při výběru z historie. Po odstranění poslední proměnné řádek zmizí. Při stisku OK se místní čas načte znovu, takže při potvrzení po půlnoci se použije nové datum.

První verze je hotová, až lze vybrat datum pravým tlačítkem, ihned vidět výsledný název a druhý den použít stejnou položku historie pro nové datum. Zadání běžného názvu bez proměnných má mít stejný vzhled a postup jako současné F7.

## Katalog navržených proměnných

Tabulky zachycují všech 24 návrhů včetně kandidátů pro další rozšíření. Ukázky používají neděli **29. listopadu 2026 ve 14:07:05**, české místní nastavení Windows, přihlášeného uživatele `petr` a počítač `ORION`. Krátké anglické názvy umožňují sdílet šablony mezi jazykovými verzemi. Popisy v nabídce mají být lokalizované.

### Datum a čas

| Zápis | Navržený význam | Příklad výsledku |
| --- | --- | --- |
| `<DATE>` | Dnešní místní datum ve formátu rok-měsíc-den | `2026-11-29` |
| `<YYYY>` | Čtyřmístný kalendářní rok | `2026` |
| `<YY>` | Poslední dvě číslice roku | `26` |
| `<MM>` | Dvojmístný měsíc | `11` |
| `<MONTHNAME>` | Samostatný název měsíce podle místního nastavení Windows | `listopad` |
| `<DD>` | Dvojmístný den v měsíci | `29` |
| `<DAYNAME>` | Název dne v týdnu podle místního nastavení Windows | `neděle` |
| `<TIME>` | Místní čas ve 24hodinovém formátu s pomlčkami vhodnými pro název adresáře | `14-07-05` |
| `<HH>` | Dvojmístná hodina (00–23) | `14` |
| `<MIN>` | Dvojmístná minuta | `07` |
| `<SS>` | Dvojmístná sekunda | `05` |
| `<YESTERDAY>` | Včerejší místní datum | `2026-11-28` |
| `<TOMORROW>` | Zítřejší místní datum | `2026-11-30` |
| `<Q>` | Číslo kalendářního čtvrtletí | `4` |
| `<ISOWEEK>` | Dvojmístné číslo týdne podle ISO | `48` |
| `<ISOYEAR>` | Rok, do něhož patří ISO týden | `2026` |

Pevný zápis `<DATE>` se při řazení podle názvu řadí chronologicky. Šablona `<MM> - <MONTHNAME>` dává `11 - listopad`, `<YYYY>-Q<Q>` dává `2026-Q4`. Pro týdenní výkazy slouží dvojice `<ISOYEAR>-W<ISOWEEK>`. Například 1. ledna 2027 ještě patří do `2026-W53`.

### Uživatel, počítač, panely a číslování

Aktivní panel v příkladu zobrazuje `D:\Zakázky\Alfa`, protější panel `E:\Fotky\Island`. Kurzor stojí na souboru `Rozpočet.v2.xlsx`, který byl naposledy změněn 24. listopadu 2026.

| Zápis | Navržený význam | Příklad výsledku |
| --- | --- | --- |
| `<USER>` | Přihlašovací jméno uživatele Windows | `petr` |
| `<PC>` | Název tohoto počítače | `ORION` |
| `<FOLDER>` | Název složky otevřené v aktivním panelu | `Alfa` |
| `<PARENT>` | Název složky o úroveň výš v aktivním panelu | `Zakázky` |
| `<OTHERFOLDER>` | Název složky otevřené v protějším panelu | `Island` |
| `<BASENAME>` | Název položky pod kurzorem. U souboru se vynechá poslední přípona, u adresáře se použije celý název. | `Rozpočet.v2` |
| `<MODDATE>` | Místní datum poslední změny položky pod kurzorem | `2026-11-24` |
| `<SEQ3>` | První volné trojmístné číslo od `001` pro danou šablonu v cílové složce | `003`, pokud `Export-001` a `Export-002` již existují a `Export-003` je volný |

Příklady použití:

| Šablona | Co uživatel získá |
| --- | --- |
| `Záloha_<DATE>_<USER>` | `Záloha_2026-11-29_petr` |
| `<OTHERFOLDER> - originály` | `Island - originály` při přípravě cíle pro soubory z protějšího panelu |
| `<BASENAME> - přílohy` | `Rozpočet.v2 - přílohy` vedle vybraného souboru |
| `Export_<DATE>_<SEQ3>` | První dvě použití dají `Export_2026-11-29_001` a `Export_2026-11-29_002`. Další den začne stejná položka historie na `Export_2026-11-30_001`, pokud je jméno volné. |
| `Fotky\<YYYY>\<MM>` | Při podpoře proměnných ve více částech cesty vznikne `Fotky\2026\11`. |

## Výběr proměnné a živý náhled

### Pravé tlačítko v poli názvu

Pro zachování dnešního vzhledu vychází z diskuse jako preferovaný návrh **doplnit standardní místní nabídku pole o „Vložit proměnnou ▸“**. Šipka vyjadřuje, že se výběr otevře v podnabídce. Příkazy pro úpravu textu, například Kopírovat a Vložit, zůstanou dostupné. Podnabídka může přímo nabídnout nejčastější položky s ukázkou aktuální hodnoty.

```text
Vložit proměnnou ▸   Dnešní datum       <DATE>   2026-11-29
                     Aktuální čas       <TIME>   14-07-05
                     Jméno uživatele    <USER>   petr
                     ───────────────────────────────────
                     Další části data a času           ▸
                     Počítač a uživatel                ▸
                     Složky a soubory v panelech       ▸
                     Číslování                         ▸
```

Výběr vloží zápis proměnné na místo kurzoru nebo nahradí označenou část textu. Za vloženou uzavírací závorkou lze ihned dál psát. Například po výběru „Dnešní datum“ za textem `Záloha_` bude v poli `Záloha_<DATE>`. Pouhé otevření a zavření nabídky obsah pole nezmění.

### Psaní a klávesnice

Navržená nabídka při napsání `<` vychází ze stejného seznamu jako místní nabídka. S každým znakem se zužuje. Po napsání `<M` může nabídnout například `<MM>` s hodnotou `11`, `<MONTHNAME>` s hodnotou `listopad` a `<MIN>` s hodnotou `07`. Uživatel může celý zápis dopsat ručně. Při výběru z nabídky se dokončí rozepsaná proměnná.

Návrh ovládání počítá s výběrem myší nebo šipkami, potvrzením výběru Tabem a zavřením nabídky klávesou Escape. Dokud je nabídka otevřená, první Escape zavře pouze ji. `Ctrl+mezerník` by mohl otevřít celý seznam i v prázdném poli. Způsoby otevření by popsala stávající nápověda F1.

### Náhled, historie a oprava vstupu

```text
Vytvořit adresář

Název adresáře
[ Záloha_<DATE>_<USER>                          ▾ ]

Výsledný název   Záloha_2026-11-29_petr

                    [ OK ]  [ Storno ]  [ Nápověda ]
```

Po první úplné proměnné se pod polem objeví jeden řádek s výsledkem celé šablony. Přepočítá se při dalších úpravách i ihned po výběru z historie. Po smazání poslední proměnné řádek zmizí a pole `Faktury` se chová jako při běžném F7.

Rozepsané `<DA` může dál nabízet dokončení. U uzavřeného překlepu `<DTA>` by se u pole zobrazilo například „Neznámá proměnná `<DTA>`“. Při potvrzení je třeba zkontrolovat celou šablonu ještě před vytvořením prvního adresáře. Případná chyba má vrátit uživatele k původnímu zadání, které může opravit.

### Další varianta ovládání myší

Plugin Hromadné přejmenování má vedle polí „Search for“ a „Replace with“ samostatná malá tlačítka se šipkou pro vložení fragmentu. Stejný vzor by ve F7 mohl nabídnout viditelný vstup i člověku, který místní nabídku neotevře. [Tlačítka a vkládání v pluginu Renamer](https://github.com/KRtkovo-eu-AI/salamander/blob/0e9401c18bc17b7d24db069e93160b82d1fa36d2/src/plugins/renamer/rendlg.cpp#L2037-L2065)

```text
Název adresáře
[ Záloha_                                  ▾ ] [ ▸ ]
```

Vnitřní šipka `▾` patří historii. Samostatné tlačítko `▸` s popiskem „Vložit proměnnou“ by otevřelo tutéž nabídku. Tato varianta je snáze objevitelná, ale přidává trvale viditelný prvek i při běžném zadání. Plán první verze počítá s místní nabídkou.

## Co umožňuje současná implementace

| Zjištění ve zdrojích 0.17 | Důsledek pro návrh |
| --- | --- |
| Sdílený dialog při potvrzení čte text z pole a přidává ho do historie. F7 předává vlastní `Configuration.CreateDirHistory`, jejíž ukládání řídí stávající nastavení. [Pole a historie](https://github.com/KRtkovo-eu-AI/salamander/blob/0e9401c18bc17b7d24db069e93160b82d1fa36d2/src/dialogs3.cpp#L1019-L1038) · [Uložení konfigurace](https://github.com/KRtkovo-eu-AI/salamander/blob/0e9401c18bc17b7d24db069e93160b82d1fa36d2/src/mainwnd2.cpp#L3984-L3989) | Šablona se vejde do současného formátu historie. F7 může vyhodnotit pracovní kopii textu a ponechat originál pro historii a opakování po chybě. |
| Disková větev po potvrzení upraví oddělovače, zpracuje název a určí úplnou cestu. Umí relativní i absolutní cesty a dokáže vytvořit chybějící mezilehlé adresáře. [Obsluha F7](https://github.com/KRtkovo-eu-AI/salamander/blob/0e9401c18bc17b7d24db069e93160b82d1fa36d2/src/fileswn5.cpp#L3875-L3926) · [Nápověda](https://github.com/KRtkovo-eu-AI/salamander/blob/0e9401c18bc17b7d24db069e93160b82d1fa36d2/help/src/hh/salamand/dlgboxes_mkdir.htm#L24-L30) | Přirozené místo pro vyhodnocení je před zpracováním cesty. Délku, platnost a položku, na kterou se po vytvoření přesune kurzor, je třeba posoudit podle výsledku. Záleží i na zachování Unicode v dlouhých cestách a jménech. |
| F7 už odvozuje z cílové cesty, zda zobrazit štít správce, a při vytváření kontroluje odpovídající rodičovský adresář. [Vyhodnocení cíle](https://github.com/KRtkovo-eu-AI/salamander/blob/0e9401c18bc17b7d24db069e93160b82d1fa36d2/src/fileswn5.cpp#L3828-L3861) · [Kontrola při vytvoření](https://github.com/KRtkovo-eu-AI/salamander/blob/0e9401c18bc17b7d24db069e93160b82d1fa36d2/src/fileswn5.cpp#L3998-L4016) | I u šablony s proměnnou uprostřed cesty má náhled oprávnění pracovat se skutečným výsledným cílem. |
| F7 je dostupné na disku a v souborových systémech pluginů se službou `FS_SERVICE_CREATEDIR`. V běžném panelu archivu je vypnuté. Plugin může otevřít vlastní dialog nebo požádat hostitele o standardní dialog. FTP používá standardní dialog, Registr vlastní dialog pro vytvoření klíče. [Dostupnost](https://github.com/KRtkovo-eu-AI/salamander/blob/0e9401c18bc17b7d24db069e93160b82d1fa36d2/src/mainwnd1.cpp#L6932-L6933) · [Rozhraní pluginu](https://github.com/KRtkovo-eu-AI/salamander/blob/0e9401c18bc17b7d24db069e93160b82d1fa36d2/src/plugins/shared/spl_fs.h#L499-L517) · [FTP](https://github.com/KRtkovo-eu-AI/salamander/blob/0e9401c18bc17b7d24db069e93160b82d1fa36d2/src/plugins/ftp/fs5.cpp#L473-L482) · [Registr](https://github.com/KRtkovo-eu-AI/salamander/blob/0e9401c18bc17b7d24db069e93160b82d1fa36d2/src/plugins/regedt/fs3.cpp#L213-L235) | Přirozený první rozsah jsou diskové a síťové cesty Windows včetně UNC. Cizí souborový systém může připouštět doslovné úhlové závorky. Případná podpora pluginů proto vyžaduje vlastní rozhodnutí. |
| Jádro má vyhodnocování proměnných se syntaxí `$(Name)` a pomocnou funkci pro vkládání textu z nabídky. [Stávající syntaxe](https://github.com/KRtkovo-eu-AI/salamander/blob/0e9401c18bc17b7d24db069e93160b82d1fa36d2/src/salamdr2.cpp#L669-L715) · [Vkládání z nabídky](https://github.com/KRtkovo-eu-AI/salamander/blob/0e9401c18bc17b7d24db069e93160b82d1fa36d2/src/execute.cpp#L2004-L2118) | F7 potřebuje rozpoznat zápis `<NAME>`. Název s doslovným znakem `$` i ostatní použití sdíleného dialogu mají mít dnešní význam. Pro ovládání lze prověřit využití stávajících prvků. |

## Otevřené otázky před implementací

1. **Zápis proměnných.** Má záležet na velikosti písmen? Jak přesně ohlásit nedokončené `<DA`?
2. **Náhled při změně času.** Jak uživateli ukázat rozdíl mezi posledním náhledem a výsledkem při potvrzení, zejména přes půlnoc?
3. **Další ovládání.** Při případném doplnění klávesového výběru ověřit vhodnost zkratky `Ctrl+mezerník`.
4. **Pluginy.** Jak se zachovat v panelu pluginu, v jehož vlastních názvech mohou být úhlové závorky platné?
5. **Chybějící hodnoty při rozšíření.** Co má nabídka a náhled ukázat pro `<PARENT>` v kořeni nebo pro `<BASENAME>` bez použitelné položky pod kurzorem?
6. **Pořadové číslo při rozšíření.** U `<SEQ3>` upřesnit chování při obsazení jména mezi náhledem a potvrzením a při vyčerpání rozsahu `001` až `999`.
