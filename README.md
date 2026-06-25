# 📟 Dvosmjerni Morseov Komunikator

![ESP32](https://img.shields.io/badge/ESP32-black?style=for-the-badge&logo=espressif)
![FreeRTOS](https://img.shields.io/badge/FreeRTOS-blue?style=for-the-badge)
![C](https://img.shields.io/badge/C_Language-00599C?style=for-the-badge&logo=c)
![ESP-IDF](https://img.shields.io/badge/ESP--IDF-E7352C?style=for-the-badge&logo=espressif)

Dvosmjerni Morseov komunikator je embedded projekt za **ESP-WROOM-32** mikrokontroler koji omogućuje unos, dekodiranje i kodiranje Morseova koda u stvarnom vremenu. Sustav koristi **FreeRTOS** za paralelno izvršavanje zadataka i organiziran je modularno, uz vlastite biblioteke i hardverske apstrakcije.

Projekt prikazuje nisko-razinsko upravljanje hardverom te razvoj vlastitih strujnih krugova i biblioteka umjesto gotovih Arduino rješenja.

---

## ✨ Značajke

- Unos Morseova koda putem fizičkog tipkala (mjerenje duljine pritiska).
- Kodiranje teksta unesenog preko serijskog monitora u Morseov kod.
- Dekodiranje Morseova koda natrag u tekst u stvarnom vremenu.
- Prikaz poruke na OLED zaslonu SSD1306 pomoću službenog upravljačkog programa.
- Zvučna signalizacija pomoću piezo buzzer-a.
- Vizualna signalizacija pomoću LED dioda upravljanih preko eksternog Shift Registra.
- Pametni algoritmi za automatsko prepoznavanje kraja riječi (4s) i rečenice (60s).

---

## 🛠️ Hardver

| Komponenta | Uloga u sustavu | ESP32 pin / sučelje |
|---|---|---|
| ESP-WROOM-32 | Glavna upravljačka jedinica | - |
| OLED SSD1306 0.96" | Prikaz teksta i simbola | I2C |
| Fizičko tipkalo | Ručni unos točaka i crtica | GPIO ulaz |
| Active buzzer | Zvučna reprodukcija Morseova koda | GPIO izlaz |
| SN74HC595N shift registar | Proširenje izlaza za LED diode | GPIO 25 (DS), GPIO 26 (STCP), GPIO 27 (SHCP) |
| LED diode | Vizualni prikaz Morseova koda | Izlazi Q0 i Q1 preko 220 Ω otpornika na GND |

---

## 📌 Pinovi

| Signal | ESP32 pin | Napomena |
|---|---:|---|
| I2C SCL | GPIO 22 | OLED zaslon |
| I2C SDA | GPIO 21 | OLED zaslon |
| Tipkalo | GPIO 5 | Interni pull-up |
| Buzzer | GPIO 17 | Zvučni signal |
| DS | GPIO 25 | Ulaz podatka u SN74HC595N |
| STCP | GPIO 26 | Latch signal |
| SHCP | GPIO 27 | Clock signal |

LED diode su spojene na izlaze **Q0** i **Q1** shift registra, preko otpornika od **220 Ω** na GND.

---

## ⚡ Elektronički sklopovi i proračuni

Projekt uključuje vlastito projektiranje i proračun strujnih krugova za rad s mikrokontrolerom. Korišteni su otpornici, diode i ostali pasivni elementi, a svi ključni elementi odabrani su tako da rade sigurno i stabilno zajedno s ESP-WROOM-32.

### 1. Proračun zaštitnog otpornika za LED diode

LED diode su spojene na izlaze shift registra SN74HC595N. Za standardne crvene LED diode uzet je pad napona približno 2.0 V, a ciljna struja oko 5 mA.

Prema Ohmovom zakonu:

$$R = \frac{V_{CC} - V_f}{I_f}$$

$$R = \frac{3.3V - 2.0V}{0.005A} = 260 \, \Omega$$

Odabran je standardni otpornik od **220 Ω** u stvarnoj izvedbi projekta.

### 2. Proračun struje tipkala

Tipkalo je spojeno s internim pull-up otpornikom mikrokontrolera. Kada je tipkalo pritisnuto, struja koja teče prema GND je vrlo mala i sigurna za rad mikrokontrolera.

$$I = \frac{V_{CC}}{R_{pullup}}$$

$$I = \frac{3.3V}{45000\Omega} \approx 0.073mA$$

### 3. Upravljanje izlazima

Za vizualnu i zvučnu signalizaciju koriste se GPIO izlazi i pripadajući otpornici. Projekt koristi SN74HC595N shift registar za proširenje izlaza i rasterećenje GPIO pinova mikrokontrolera. LED diode su spojene na izlaze Q0 i Q1 preko zaštitnih otpornika od 220 Ω na GND.

---

## ⚙️ Kako radi

1. Korisnik unosi Morseov kod pomoću tipkala.
2. Mikrokontroler mjeri trajanje pritiska i prepoznaje točku ili crticu.
3. Morseov kod se dekodira u tekst.
4. Tekst se prikazuje na OLED zaslonu.
5. Istovremeno se signalizira LED diodama i zvučnikom.
6. Korisnik može unijeti tekst i preko serijskog monitora.
7. Tekst se zatim kodira u Morseov kod i reproducira na izlazima.

---

## 📂 Struktura projekta

```text
MORS_KOMUNIKATOR/
├── components/
│   └── morse/                 
│       ├── CMakeLists.txt
│       ├── morse.c
│       └── morse.h
├── main/
│   ├── CMakeLists.txt
│   ├── idf_component.yml      
│   ├── main.c                 
│   ├── shift_register.c       
│   └── shift_register.h
├── managed_components/       
├── CMakeLists.txt
└── README.md
```

---

## 🔧 Build i flash

Prije pokretanja provjeri da je ESP-IDF pravilno instaliran i da je odabran točan serijski port.


### 1. Preuzimanje vanjskih ovisnosti (OLED)

Projekt koristi ESP Component Manager koji automatski čita idf_component.yml iz main/ foldera. Prije prvog pokretanja možete ručno dodati ovisnost naredbom:

```bash
idf.py add-dependency "espressif/ssd1306"
```
Nakon toga će se upravljački program automatski preuzeti prilikom idućeg buildanja projekta.

### 2. Odaberi target
```bash
idf.py set-target esp32
```

### 3. Konfiguriraj projekt
```bash
idf.py menuconfig
```

### 4. Build projekta
```bash
idf.py build
```

### 5. Flash na uređaj
```bash
idf.py -p PORT flash
```

Primjer:
```bash
idf.py -p COM4 flash
```

### 6. Pokreni monitor
```bash
idf.py -p PORT monitor
```

### 7. Build, flash i monitor u jednom koraku
```bash
idf.py -p PORT flash monitor
```

### 8. Izlaz iz monitora
Pritisni `Ctrl + ]`.

---

## 🚀 Korištenje

- Spoji hardver prema tablici pinova.
- Otvori projekt u VS Code-u s ESP-IDF ekstenzijom.
- Postavi target na `esp32`.
- Buildaj i flashaj firmware.
- Unosi Morse preko tipkala ili pošalji tekst preko serijskog monitora.
- Prati prikaz na OLED-u i signalizaciju na LED diodama i buzzer-u.

---

## 🧩 Biblioteke i komponente

Arhitektura softvera jasno razdvaja autorski kod napisan za potrebe ovog projekta od službenih tvorničkih rješenja.

### Vlastite (autorske) komponente

- `components/morse/` – Izolirana podkomponenta sustava zadužena za kompletnu dvosmjernu obradu Morseova koda, prevođenje znakova, asinhrono upravljanje međuspremnikom (bufferom) i dekodiranje u stvarnom vremenu.
- `main/shift_register.c` – Vlastiti nisko-razinski hardverski upravljački program (driver) koji implementira bit-banging protokol za serijsko slanje podataka u SN74HC595N čip radi rasterećenja GPIO pinova.

### Vanjske komponente (Dependencies)

- `espressif/ssd1306` – Službena i provjerena Espressif komponenta preuzeta iz ESP Component Registryja i definirana u `idf_component.yml`, korištena za stabilnu I2C komunikaciju s OLED zaslonom i ispis teksta.
---

## 🔮  Buduća proširenja

- Dodavanje dodatnih načina unosa.
- Poboljšanje dekodiranja i filtriranja grešaka.
- Implementacija dodatnih izlaznih efekata.
- Daljnje proširenje vlastitih hardverskih drivera.
- Mogućnost korištenja tranzistorskih sklopova za jače izlazne elemente.

---

## 📄 License

Projekt izrađen za potrebe kolegija na MATHOS-u

## 👩‍💻 Autorica

Ena Majer