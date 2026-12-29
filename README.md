# Krasts

Logu pārvaldnieks [River](https://codeberg.org/river/river) kompozitoram C++ valodā. Tā uzvedību iespējams mainīt ar C++ valodā rakstītiem spraudņiem.

<!--TODO: ekrānšāviņš-->

## Par projektu

### Kas tas ir
Kompozitors rūpējas par logu attēlošanu, kā arī nodrošina lietotāja ievades (peles, klaviatūras) apstrādāšanu, taču neizlemj logu atrašanās vietu uz ekrāna.

Par logu izvietojumu atbild logu pārvaldnieks (window manager).
Tradicionāli ar terminu "Wayland kompozitors" apraksta programmu, kas apvieno kompozitoru un logu pārvaldnieku vienā programmā.

River ir Wayland kompozitors, to īpašu padara tas, ka tas atdala logu pārvaldīšanu (Window Management) no kompozitora. Rezultātā var mainīt logu pārvaldniekus, neapstādinot kompozitoru, un pārvaldniekus var rakstīt arī augstāka līmeņa valodās, taču šajā projektā izmantots C++.

### Kāpēc
Iepriekš eksperimentēju ar bezgalīgas plaknes logu pārvaldnieku C valodā, izmantojot River. Sapratu, ka man nepatīk tāda veida logu pārvaldīšana, jo pārsvarā izvietoju vienu logu pa visu ekrānu, tāpēc pametu projektu. Gribēju turpināt eksperimentēt, bet to apgrūtināja nepieciešamība pielāgot visu kodu jaunam pārvaldīšanas veidam. Izmantojot spraudņus, eksperimentēšanai vajadzētu būt vienkāršākai.

### Pašreizējais stāvoklis
Programma pieslēdzas River, izvada kļūdu, ja River nav atrasts. Logi parādās uz ekrāna, pagaidām ar tastatūru var atvērt tikai "foot" termināli. Vēl jāpievieno: pagaidu izkārtojumi pirms spraudņiem (vēlāk spraudņu atbalsts), iestatījumi un sesijas stāvoklis, kuru saglabāt failā, lai atgrieztu pēc restarta.

## Uzstādīšana un palaišana
1. Būvēt vai instalēt River 0.5 vai jaunāku
    - Sekojot Build instrukcijām River lapā [šeit](https://codeberg.org/river/river);
    - Vai to instalējot ar pakešu pārvaldnieku savā distribūcijā, piemēram:
        - Arch `sudo pacman -S river`
        - Fedora (44+) `sudo dnf install river`
2. Instalēt Wayland, gcc, make, git un pkgconf (Fedora: `wayland-devel` un `gcc-c++`, un `libxkbcommon-devel` atkarībām)
    Pagaidām vajadzīgs arī foot terminālis
3. Klonēt repozitoriju: `git clone https://github.com/gasolyn/krasts.git`
4. Būvēt programmu:
    ```sh
    cd krasts
    make
    make run
    ```
    (ar make run komandu River atvērsies atsevišķā logā. Ja termināļa izvadē redzams `Connected to River!`, programma darbojas)
Pagaidām darbojas tikai šādas pogas:
    - Ctrl+Alt+Enter - atver "foot" termināli;
    - Ctrl+Alt+C - aizver logu;
    - Ctrl+Alt+Q - aizver programmu, paliek tikai River
Izmantoju Ctrl+Alt kombināciju, jo, ja izmantotu Super, tas konflikētu ar WM, kurā testēju River atsevišķā logā.

## MI izmantošana
- Lielā daļā vecā projekta radīšanā izmantoju MI. Šī projekta nolūkos tā kodu apskatīju, izmantojot MI, lai pārliecinātos, ka varu ņemt piemērus no vecā koda.
- Dokumentācijas gramatikas labojumi, angļu valodas IT terminu tulkojums latviešu valodā.
- Dažu C++ konceptu paskaidrošana (destruktori, C bibliotēku izmantošana C++ kodā).
- Protokolu 'new' argumenta nomainīšana, jo tas ir atslēgvards C++ (sed komanda: `sed -i 's/<arg name="new" /<arg name="new_mods" /' protocols/river-xkb-bindings-v1.xml`).
- Jaunu procesu pareiza startēšana, lai nerastos "defunct" procesi.
