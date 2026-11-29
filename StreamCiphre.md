# RC4 -- brute-force lúštenie
## Ako program funguje
1. Načítanie: Zašifrovaný súbor sa načíta v binárnom režime.
2. Hľadanie hesla: Program skúša všetky osemm miestne číselné heslá
   od 10000000 po 99999999.
3. RC4: Pre každé heslo inicializuje RC4 a generuje kľúčový prúd.
   Dešifrovanie vzniká operáciou XOR medzi šifrovaným bajtom a kľúčovým
   bajtom.
4. Kontrola: Najskôr overí prvých 64 bajtov ako UTF-8. Ak kontrola
   prejde, dešifruje celý súbor a overí celý text.
5. Výsledok: Pri nájdení hesla vypíše heslo a čas lúštenia a uloží
   dešifrovaný súbor. 
## Hlavné funkcie
- rc4_init() -- inicializuje a premieša stavové pole RC4.
- rc4_rand() -- vytvorí ďalší bajt kľúčového prúdu.
- decrypt() -- dešifruje obsah pomocou RC4 a XOR.
- readFile() / writeFile() -- načítajú a uložia binárne dáta.
- isValidUtf8() -- kontroluje správnosť UTF-8.
- looksLikeUtf8() -- rýchlo kontroluje prvých 64 bajtov.
- bruteForceFile() -- skúša heslá a uloží nájdený text.
  Program postupne spracuje všetky štyri vstupné súbory. Kontrola UTF-8
  slúži ako filter; správnosť hesla sa overí aj prečítaním výsledného
  textu.
