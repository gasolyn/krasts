# Krasts

Logu pārvaldnieks [River](https://codeberg.org/river/river) kompozitoram C++ valodā. Tā uzvedību iespējams mainīt ar C++ valodā rakstītiem spraudņiem.

<!--TODO: ekrānšāviņš-->

## Par projektu

### Kas tas ir
Kompozitors rūpējas par logu attēlošanu, taču neizlemj to atrašanās vietu uz ekrāna, kā arī nodrošina lietotāja ievades (peles, klaviatūras) apstrādāšanu.

Par logu izvietojumu atbild logu pārvaldnieks (window manager).
Tradicionāli ar terminu "Wayland kompozitors" apraksta programmu, kas apvieno kompozitoru un logu pārvaldnieku vienā programmā.

River ir Wayland kompozitors, to īpašu padara tas, ka tas atdala logu pārvaldīšanu (Window Management) no kompozitora. Rezultātā var mainīt logu pārvaldniekus, neapstādinot kompozitoru, un pārvaldniekus var rakstīt arī augstāka līmeņa valodās, taču šajā projektā izmantots C++.

### Kāpēc
Iepriekš eksperimentēju ar bezgalīgas plaknes logu pārvaldnieku C valodā, izmantojot River. Sapratu, ka man nepatīk tāda veida logu pārvaldīšana, jo pārsvarā izvietoju vienu logu pa visu ekrānu, tāpēc pametu projektu. Gribēju turpināt eksperimentēt, bet to apgrūtināja nepieciešamība pielāgot visu kodu jaunam pārvaldīšanas veidam. Izmantojot spraudņus, eksperimentēšanai vajadzētu būt vienkāršākai.

## MI izmantošana
- Lielā daļā vecā projekta radīšanā izmantoju MI. Šī projekta nolūkos tā kodu apskatīju, izmantojot MI, lai pārliecinātos, ka varu ņemt piemērus no vecā koda.
- Dokumentācijas gramatikas labojumi, angļu valodas IT terminu tulkojums latviešu valodā.
- Dažu C++ konceptu paskaidrošana (destruktori, C bibliotēku izmantošana C++ kodā)
- Protokolu 'new' argumenta nomainīšana, jo tas ir atslēgvards C++ (sed komanda: `sed -i 's/<arg name="new" /<arg name="new_mods" /' protocols/river-xkb-bindings-v1.xml`)
