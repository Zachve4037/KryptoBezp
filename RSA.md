# RSA – aktuálna implementácia

## Cieľ

Program rieši úlohu RSA: z verejných parametrov `n`, `e` a zašifrovanej správy `y` vypočíta privátny exponent `d` a dešifruje pôvodnú správu `x`.

Používa knižnicu **Boost.Multiprecision (`cpp_int`)**, pretože niektoré vstupné čísla sú väčšie než rozsah bežných celočíselných typov v C++.

## Použité RSA vzťahy

RSA používa verejný kľúč `(n, e)` a privátny kľúč `(n, d)`.

1. Rozložíme modul:
   \[
   n = p \cdot q
   \]
2. Vypočítame Eulerovu funkciu:
   \[
   \varphi(n) = (p-1)(q-1)
   \]
3. Nájdeme privátny exponent `d` ako modulárnu inverziu:
   \[
   d \cdot e \equiv 1 \pmod{\varphi(n)}
   \]
4. Dešifrujeme správu:
   \[
   x = y^d \bmod n
   \]

## Použité funkcie

### `gcd(a, b)`

Vypočíta najväčší spoločný deliteľ dvoch čísel pomocou Euklidovho algoritmu. Pollard rho ho používa na hľadanie netriviálneho deliteľa čísla `n`.

### `pollardRho(n)`

Implementuje Pollardov rho algoritmus na hľadanie netriviálneho faktora čísla `n`.

Používa postupnosť definovanú vzťahom:

\[
f(x) = (x^2+c) \bmod n
\]

Premenná `x` postupuje o jeden krok a `y` o dva kroky. V každej iterácii sa počíta:

\[
d = \gcd(|x-y|, n)
\]

- Ak `d = 1`, algoritmus pokračuje.
- Ak `1 < d < n`, našiel sa faktor.
- Ak `d = n`, aktuálny pokus zlyhal a algoritmus skúsi inú hodnotu `c`.

Ide o jednoduchú implementáciu s pevnou počiatočnou hodnotou `x = 2`. Nemá časový limit ani pokročilé optimalizácie, preto môže byť pri väčších číslach pomalá.

### `factorize(n, p, q)`

Použije Pollard rho na nájdenie jedného faktora. Druhý faktor vypočíta ako `n / factor`.

### `eulerPhi(p, q)`

Vypočíta Eulerovu funkciu RSA modulu:

\[
\varphi(n) = (p-1)(q-1)
\]

Tento vzťah predpokladá, že `p` a `q` sú prvočísla.

### `extendedGcd(a, b, x, y)`

Rozšírený Euklidov algoritmus. Okrem najväčšieho spoločného deliteľa nájde koeficienty `x` a `y`, pre ktoré platí:

\[
a \cdot x + b \cdot y = \gcd(a,b)
\]

### `modInverse(e, phi)`

Vypočíta modulárnu inverziu verejného exponentu `e` modulo `phi`. Výsledkom je privátny exponent `d`.

Ak `gcd(e, phi) != 1`, modulárna inverzia neexistuje a funkcia vyhodí výnimku.

### `power(a, b, n)`

Vypočíta:

\[
a^b \bmod n
\]

Používa rýchle modulárne umocňovanie (square-and-multiply), takže nemusí vytvárať obrovské číslo `a^b`.

## Spracovanie zadaní v `main()`

V `main()` sú uložené prvé štyri príklady zo zadania. Každý obsahuje:

- `n` – RSA modul,
- `e` – verejný exponent,
- `y` – zašifrovanú správu.

Čísla sú vytvorené z textových reťazcov, napríklad:

```cpp
BigInt n("26660317901772261199");
```

Tým sa predíde pretečeniu vstavaného celočíselného typu ešte pred konverziou na `cpp_int`.

Program pre každý príklad postupne:

1. faktorizuje `n` na `p` a `q`,
2. vypočíta `phi(n)`,
3. vypočíta privátny exponent `d`,
4. dešifruje správu `x`,
5. vypíše všetky medzivýsledky.

## Doteraz overené výsledky

### Príklad 1

| Parameter | Hodnota |
|---|---:|
| `p` | `9889037` |
| `q` | `14092147` |
| `phi(n)` | `139357739111256` |
| `d` | `4125211924193` |
| Pôvodná správa `x` | `111111111111` |

### Príklad 2

| Parameter | Hodnota |
|---|---:|
| `p` | `4375108721` |
| `q` | `6093635519` |
| `phi(n)` | `26660317891303516960` |
| `d` | `17570010681649910753` |
| Pôvodná správa `x` | `222222222222` |

Prvé dva príklady boli úspešne faktorizované a dešifrované. Výsledok faktorizácie bol overený vynásobením `p * q` a porovnaním s pôvodným `n`.

Príklady 3 a 4 sú pridané do spoločného `main()`, ale ich výsledky zatiaľ nie sú potvrdené.

## Aktuálne obmedzenia

- Pollard rho je jednoduchá verzia bez časového limitu.
- Algoritmus nemá test prvočíselnosti ani rekurzívnu faktorizáciu; predpokladá, že `n` je súčinom dvoch prvočísel.
- Pri nevhodných parametroch môže faktorizácia trvať dlho.
- Výpočet `phi(n)` pomocou `(p-1)(q-1)` je správny za predpokladu, že `p` a `q` sú prvočísla.
- Program zatiaľ spracúva prvé štyri zadania; väčšie príklady sa budú riešiť neskôr.

## Použité technológie

- C++
- Boost.Multiprecision – `cpp_int`
- Euklidov algoritmus
- Rozšírený Euklidov algoritmus
- Pollard rho
- Rýchle modulárne umocňovanie
