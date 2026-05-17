# TuffDodge

**Joc tip arcade rulat pe Raspberry Pi Pico 2W.**

Ești o navă spațială care se află în partea de jos a ecranului. Asteroizii/Obstacolele cad din partea de sus.  
Scopul tau e să te ferești si să supraviețuiești cât mai mult.  
Ai vieți limitate.

## Cum Functionează
```
INPUT (MPU-6050 / Joystick / Butoane)
        |
        |
    GAME LOGIC
— mișcă nava, generează obstacole, detectează coliziuni, actualizează scor/vieți
        |
        |-------------------------------------------
        |                                          |
    RENDERER                                    LCD DISPLAY (128 x 128)
-Terminal PC 60×60 caractere prin USB               - Scor + Vieți
                                   
                                                       
```

---

## Componente hardware

| Componentă                                                                                                                                                                | Interfață          | Rol |
|---------------------------------------------------------------------------------------------------------------------------------------------------------------------------|--------------------|-----|
| [Raspberry Pi Pico 2W](https://www.optimusdigital.ro/en/raspberry-pi-boards/13327-raspberry-pi-pico-2-w.html?search_query=5056561803975&results=1)                        | tba ( to be added) | tba |
| [LCD TFT 1.44″ 128×128](https://www.optimusdigital.ro/en/lcds/870-144-lcd-module-128x128-px-red.html?search_query=0104110000008190&results=1)                             | SPI + DMA          | tba |
| Terminal PC                                                                                                                                                               | USB CDC            | tba |
| [MPU-6050](https://www.optimusdigital.ro/en/inertial-sensors/13611-mpu6050-accelerometer-and-gyroscope-module-soldered-pins.html?search_query=0104110000093479&results=1) | I2C                | tba |
| [Joystick analogic](https://www.optimusdigital.ro/en/touch-sensors/742-ps2-joystick-breakout.html?search_query=0104110000006585&results=1)                                | ADC                | tba |
| [5× Butoane tactile](https://www.optimusdigital.ro/en/buttons-and-switches/1119-6x6x6-push-button.html?search_query=0104210000010862&results=1)                           | GPIO IRQ           | tba |
| [Buzzer pasiv 3V](https://www.optimusdigital.ro/en/buzzers/12247-3-v-or-33v-passive-buzzer.html?search_query=0104210000081527&results=1)                                                                                                                                                       | PWM                | tba |
| Rezistențe + condensatori                                                                                                                                                 | Filtru Rc          | tba |



## Structura proiectului

```
TuffDodge/
├── CMakeLists.txt
├── pico_sdk_import.cmake        <-- copiat din SDK 
├── flash.sh
└── src/
    ├── main.c
    ├── game/
    │   ├── game.c / game.h     
    │   └── render.c / render.h  
    └── drivers/
        ├── lcd/
        │   └── lcd_spi.c / lcd_spi.h    
        ├── mpu6050/
        │   └── mpu6050.c / mpu6050.h    
        ├── joystick/
        │   └── joystick.c / joystick.h  
        ├── buttons/
        │   └── buttons.c / buttons.h   
        └── buzzer/
            └── buzzer.c / buzzer.h    
```

## Setup


> Proiectul a fost facut pe o distribuție Linux bazată pe `Debian 13 "Trixie"`,
dacă folosești altă distribuție bazată pe Debian ( Ubuntu, Linux Mint, Pop!_OS), pașii de mai jos
sunt identici. Pe distribuții non-Debian denumirile
pachetele pot diferi.

### 1. Dependențe sistem

```bash
sudo apt install cmake git python3 build-essential
```

### 2. ARM GNU Toolchain 13.3

Descarcă arhiva de la ARM și extrage-o într-un folder. În acest exemplu a fost instalat în `~/opt/arm-toolchain/bin`.

```bash
cd /tmp
wget https://developer.arm.com/-/media/Files/downloads/gnu/13.3.rel1/binrel/arm-gnu-toolchain-13.3.rel1-x86_64-arm-none-eabi.tar.xz

sudo mkdir -p ~/opt/arm-toolchain/
sudo tar -xf arm-gnu-toolchain-13.3.rel1-x86_64-arm-none-eabi.tar.xz \
    -C ~/opt/arm-toolchain --strip-components=1
```

### 3. Raspberry Pi Pico SDK 2.1.1

În acest exemplu SDK-ul a fost clonat în `~/Documents/SM`
```bash
cd ~/Documents/SM
git clone --branch 2.1.1 --depth 1 \
    https://github.com/raspberrypi/pico-sdk.git

cd pico-sdk
git submodule update --init --recursive
```

### 4. Clonează proiectul

Proiectul a fost clonat tot în `~/Documents/SM`

```bash
cd ~/Documents/SM   # sau folderul tău
git clone https://github.tuiasi.ro/SM26/Proiect_TUFF_SM.git
cd Proiect_TUFF_SM
```

### 5. Copiază pico_sdk_import.cmake

Copiază fișierul din SDK în rădăcina proiectului:

```bash
cp ~/Documents/SM/pico-sdk/external/pico_sdk_import.cmake .
```

### 6. Modifică căile din CMakeLists.txt

`CMakeLists.txt` conține căi hardcodate spre instalările de pe mașina originală.  
Editează primele 3 linii și înlocuiește cu căile tale:

```cmake
set(PICO_SDK_PATH "~/Documents/SM/pico-sdk")       # ← schimbă cu calea ta
set(PICO_BOARD "pico2_w")
set(PICO_TOOLCHAIN_PATH "~/opt/arm-toolchain/bin") # ← schimbă cu calea ta
```

### 7. Compilare

Din rădăcina proiectului (`~/Documents/SM/Proiect_TUFF_SM`):

```bash
mkdir cmake-build-pico2w && cd cmake-build-pico2w
cmake ..
make
```

> `cmake-build-pico2w` este numele folderului în care vor fi fișierele generate . **Dacă schimbi numele, editează și linia `UF2_FILE` din `flash.sh`** ca să pointeze spre noul folder.

Rezultatul compilării: `cmake-build-pico2w/TuffDodge.uf2`

### 8. Încărcarea fisierului .uf2 pe  Pico

1. Ține apăsat butonul **BOOTSEL** de pe Pico
2. Conectează cablul USB
3. Pico apare ca drive `RP2350`

**Metoda automată** ruleaza scriptul flash.sh:

```bash
./flash.sh
```

Scriptul verifică existența `.uf2`, detectează dacă Pico e montat și copiază automat.  
Dacă Pico nu e detectat afișează mesaj de eroare în terminal.

> Dacă placa se montează la o altă cale decât `/run/media/$USER/RP2350`, editează linia `MOUNT_POINT` din `flash.sh` cu calea corectă.

**Metoda manuală**

Copiază fișierul .uf2 direct pe placa montată:
```bash
cp cmake-build-pico2w/TuffDodge.uf2 /run/media/$USER/RP2350/
```

> Dacă se dorește să se reîncarce alt fișier .uf2 pe placă se deconectează usb-ul din laptop fară nicio frică si se reiau pașii de la partea 8

### 9. Conectează terminalul

Jocul se afișează într-un emulator de terminal conectat la portul serial USB al Pico.  
Folosește `minicom` sau `screen`:

```bash
# Găsește portul
ls /dev/ttyACM*

# Conectează-te
minicom -b 115200 -D /dev/ttyACM0
# sau
screen /dev/ttyACM0 115200
# sau
cat /dev/ttyACM0
```