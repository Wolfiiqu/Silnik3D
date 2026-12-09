# Sprawozdanie z projektu — silnik gry 3D

**Temat:** Silnik gry 3D z demo technologicznym i grą „Slope 3D”
**Technologie:** C++17, OpenGL 3.3 Core, GLFW, GLAD, GLM
**Autor:** _[imię i nazwisko]_
**Data:** _[data]_

---

## 1. Streszczenie

Celem projektu było zbudowanie niewielkiego, ale kompletnego silnika gry 3D
oraz przygotowanie interaktywnego demo technologicznego. Silnik zapewnia
renderowanie prymitywów 3D, obsługę kamery i wejścia, hierarchię obiektów,
transformacje, oświetlenie, cieniowanie oraz teksturowanie. Demo przedstawia
Układ Słoneczny i stanowisko z prymitywami, a wszystkie efekty można włączać
i wyłączać w czasie rzeczywistym z klawiatury. Dodatkowo powstała prosta gra
zręcznościowa „Slope 3D”, w której kula toczy się po nieskończonym torze
i omija przeszkody. Do projektu dołączono dokumentację techniczną oraz
niniejsze sprawozdanie.

## 2. Cel i zakres

### 2.1 Cel

Stworzenie działającego silnika renderowania 3D, który:

- jest podzielony na czytelne moduły,
- pozwala budować sceny z obiektów i świateł,
- obsługuje interakcję w czasie rzeczywistym,
- demonstruje najważniejsze techniki grafiki 3D omawiane na zajęciach.

### 2.2 Zakres

W zakres weszły:

- warstwa okna i kontekstu OpenGL,
- pętla aplikacji z pomiarem czasu,
- obsługa klawiatury i myszy,
- kamera FPS,
- generowanie siatek prymitywów,
- graf sceny z hierarchią i transformacjami,
- materiały, tekstury i oświetlenie,
- cieniowanie gładkie i płaskie,
- HUD i demo technologiczne,
- prosta gra „Slope 3D” zbudowana na silniku,
- dokumentacja i sprawozdanie.

Poza zakresem znalazły się m.in. cienie (shadow mapping), PBR, animacje
szkieletowe, ładowanie modeli z plików i fizyka.

## 3. Realizacja wymagań

| Wymaganie | Realizacja | Status |
| --- | --- | --- |
| Obsługa klawiatury i myszy | `Input` — callbacki GLFW, zbocza klawiszy, delta myszy, scroll, przechwycony kursor, raw mouse motion | ✅ |
| Zmienna szybkość odświeżania | V-Sync (`V`) + limit FPS (`O`: 0/30/60/120/144/240), precyzyjny timer Windows | ✅ |
| Rysowanie prymitywów 3D | `Primitives`: sześcian, sfera, płaszczyzna, walec, stożek, torus; `Mesh` (VAO/VBO/EBO) | ✅ |
| Obsługa kamery | Kamera FPS: WASD + Q/E, mysz, sprint, scroll/FOV, `lookAt`, presety 1/2/3 | ✅ |
| Hierarchia klas | `Node` → `Entity`, `LightNode`; `Scene`; demo `OrbitingNode` | ✅ |
| Transformacje geometryczne | `Transform` (T·Rz·Ry·Rx·S), macierz lokalna i światowa, dziedziczenie przez rodzic → dziecko | ✅ |
| Oświetlenie | Blinn-Phong: kierunkowe, punktowe, reflektorowe; przełącznik `L` | ✅ |
| Cieniowanie | Gładkie/płaskie (`F`), flat shading przez pochodne w shaderze, klasyczny Blinn-Phong | ✅ |
| Teksturowanie obiektów | `Texture` (stb_image + proceduralne), UV, tiling, przełącznik `T` | ✅ |
| Demo technologiczne | Układ Słoneczny + stanowisko prymitywów + HUD | ✅ |
| Gra na silniku | „Slope 3D”: nieskończony tor, przeszkody, kolizje, HUD | ✅ |
| Sprawozdanie i dokumentacja | `docs/SPRAWOZDANIE.md`, `docs/DOKUMENTACJA.md`, `README.md` | ✅ |

## 4. Opis implementacji

### 4.1 Podział na moduły

Kod silnika znajduje się w `include/` i `src/` i został podzielony na:

- **core** — `Application`, `Window`, `Input`, `Time`,
- **graphics** — `Camera`, `Mesh`, `Shader`, `Texture`, `Material`, `Light`,
  `Renderer`, `Hud`,
- **math** — `Transform`,
- **scene** — `Node`, `Entity`, `LightNode`, `Scene`, `Primitives`.

Demo jest całkowicie oddzielone:

- `demo/include/` — `DemoApp.h`, `OrbitingNode.h`,
- `demo/src/` — `main.cpp`, `DemoApp.cpp`, `OrbitingNode.cpp`,
- `demo/assets/textures/` — tekstury PNG.

Gra również jest oddzielnym targetem:

- `game/include/` — `SlopeGame.h`,
- `game/src/` — `main.cpp`, `SlopeGame.cpp`,
- `game/README.md` — opis działania i parametrów.

### 4.2 Pętla aplikacji

`Application::run()` realizuje klasyczną pętlę gry:

```text
zbieranie zdarzeń → aktualizacja wejścia → aktualizacja czasu
→ logika → renderowanie → zamiana buforów
```

Klasy pochodne nadpisują `onStart`, `onUpdate` i `onRender`. Dzięki temu
demo nie musi znać szczegółów inicjalizacji okna i OpenGL.

### 4.3 Graf sceny

Scena jest drzewem węzłów. Każdy węzeł ma lokalny `Transform`; macierz świata
jest iloczynem macierzy rodzica i lokalnej. Pozwala to budować złożone układy
(np. Księżyc → Ziemia → Słońce) bez ręcznego przeliczania pozycji.

W demo użyto dodatkowej klasy `OrbitingNode`, która w `updateSelf()` obraca
węzeł wokół osi Y. Planety są dziećmi takich pivotów, a Księżyc jest dzieckiem
systemu Ziemi.

### 4.4 Renderowanie

Renderer w pierwszym przebiegu zbiera obiekty i światła ze sceny, a w drugim
rysuje je shaderem Blinn-Phong. Dla każdego obiektu ustawiane są:

- macierz modelu i normalna macierz,
- kolor bazowy, połysk, siła specular, emisja, tiling UV,
- tekstura (jeśli włączona),
- uniformy świateł.

Obsługiwane są 4 typy efektów przełączanych z klawiatury: oświetlenie,
cieniowanie, tekstury i mgła. Dodatkowo można włączyć wireframe i wyłączyć
backface culling.

### 4.5 Prymitywy

Wszystkie prymitywy generowane są proceduralnie, z normalnymi i UV:

- sześcian — 24 wierzchołki (6 ścian × 4),
- sfera — siatka biegunowa,
- płaszczyzna — siatka XZ,
- walec — bok + dwie podstawy,
- stożek — trójkąty boczne + podstawa,
- torus — parametryzacja major/minor.

Uzwojenie jest zgodne z CCW, co pozwala korzystać z backface cullingu.

### 4.6 Oświetlenie i cieniowanie

Model oświetlenia to Blinn-Phong z ambientem, dyfuzją i składnikiem specular.
Światła punktowe i reflektory mają tłumienie zależne od odległości i zasięgu.
Reflektor dodatkowo wycina stożek.

Cieniowanie płaskie jest realizowane w shaderze przez pochodne
`dFdx`/`dFdy` pozycji i wyliczenie normalnej ściany. Dzięki temu nie trzeba
duplikować siatek — wystarczy zmienić uniform `uFlatShading`.

### 4.7 Teksturowanie

Tekstury ładowane są przez `stb_image` z `demo/assets/textures`. Jeśli plik
nie istnieje, silnik generuje teksturę proceduralną (szachownicę), więc demo
jest odporne na brak assetów. Materiał może skalować UV, co wykorzystano do
powtarzania tekstury podłoża.

### 4.8 HUD

HUD wykorzystuje `stb_easy_font` i własny shader 2D. Pokazuje FPS, V-Sync,
limit FPS, rozdzielczość, stan wszystkich przełączników oraz skróty klawiszowe.
Czworokąty czcionki są rozszerzane do trójkątów, ponieważ OpenGL 3.3 Core nie
obsługuje `GL_QUADS`.

### 4.9 Gra „Slope 3D”

Gra jest osobnym targetem `game`, dziedziczy po `Application` i korzysta
wyłącznie z publicznego API silnika. Kula stoi w `z = 0`, a cały świat
(kafelki podłoża, neonowe paski i rzędy przeszkód) przesuwa się w jej stronę,
co daje wrażenie nieskończonego toru. Po minięciu kamery rzędy przeszkód są
losowane od nowa, z gwarancją co najmniej jednego wolnego pasa. Prędkość rośnie
z dystansem (12 → 32 m/s), a kolizje liczone są w płaszczyźnie XZ jako okrąg
kontra prostokąt. Kamera trzeciej osoby śledzi kulę z wygładzeniem, a FOV rośnie
razem z prędkością. Sterowanie: `A`/`D` lub strzałki, `R` — restart,
`P` — pauza, `Esc` — wyjście. HUD pokazuje dystans, rekord i prędkość.

## 5. Testy

### 5.1 Testy budowania

Testy wykonano na Windows z kompilatorem MinGW-w64 GCC 13.1, CMake/Ninja
(zestaw dołączony do CLion) oraz kartą NVIDIA GeForce MX130 (OpenGL 3.3).

| Test | Wynik |
| --- | --- |
| Konfiguracja CMake (MinGW GCC 13, Ninja) | ✅ |
| Kompilacja biblioteki `silnik3d` | ✅ |
| Linkowanie `demo.exe` | ✅ |
| Linkowanie `game.exe` | ✅ |
| Uruchomienie poza CLion (statyczny runtime) | ✅ |

### 5.2 Testy funkcjonalne

| Test | Oczekiwany wynik | Wynik |
| --- | --- | --- |
| Uruchomienie demo | Okno 1280×720, scena i HUD | ✅ |
| Ruch kamery WASD/QE | Kamera przesuwa się | ✅ |
| Mysz + Tab | Rozglądanie i zwalnianie kursora | ✅ |
| `L` | Oświetlenie ON/OFF | ✅ |
| `F` | Cieniowanie gładkie/płaskie | ✅ |
| `T` | Tekstury ON/OFF | ✅ |
| `V` | V-Sync ON/OFF, zmiana FPS | ✅ |
| `O` | Limit 30/60/120/144/240/0 FPS | ✅ |
| `X` | Wireframe | ✅ |
| `G` | Mgła | ✅ |
| `H` | Ukrycie/pokazanie HUD | ✅ |
| `P` | Pauza animacji | ✅ |
| `1/2/3` | Presety kamery | ✅ |
| Hierarchia | Księżyc krąży wokół Ziemi, Ziemia wokół Słońca | ✅ |
| Gra: uruchomienie | Okno, pochyły tor, kula i HUD | ✅ |
| Gra: `A`/`D` | Zmiana pasa, kula toczy się i przechyla | ✅ |
| Gra: kolizja | Czerwona kula, zatrzymanie świata, „KONIEC GRY” | ✅ |
| Gra: `R` / `P` | Restart / pauza i wznowienie | ✅ |
| Gra: prędkość | Dystans i prędkość rosną w trakcie jazdy | ✅ |

Dodatkowo zmierzono limiter FPS przy wyłączonym V-Sync (HUD): ustawione
30 → ok. 29 FPS, 60 → ok. 55 FPS, 120 → ok. 116 FPS, 240 → ok. 220 FPS,
bez limitu ok. 270–490 FPS (zależnie od kadru) przy 1280×720.

### 5.3 Testy wizualne

Sprawdzono poprawność:

- uzwojenia ścian (brak znikających ścian przy cullingu),
- normalnych (poprawne oświetlenie sześcianu, sfery, walca, stożka i torusa),
- tekstur (szachownica podłoża, skrzynia, planeta, metal),
- oświetlenia (ciepłe światło Słońca, chłodne światło kierunkowe, reflektor),
- emisji (Słońce i neonowy torus),
- cieniowania płaskiego (widoczne facetowanie sfery z bliska),
- gry „Slope 3D” (tocząca się kula, przeszkody, HUD, ekran końca gry).

## 6. Napotkane problemy i rozwiązania

### 6.1 Różne toolchainy MinGW

Podczas budowania pojawił się błąd:

```text
as: unknown option -- gdwarf-5
```

Przyczyną było użycie `g++` z CLion (GCC 13) i `as` ze starego MinGW
z Code::Blocks. Rozwiązanie: używanie jednego toolchainu (Bundled MinGW
w CLion) lub odpowiednie ustawienie `PATH`.

### 6.2 Brakujący `libstdc++-6.dll`

Uruchomienie `demo.exe` poza CLion kończyło się błędem brakującego punktu
wejścia biblioteki standardowej. Rozwiązanie: static linking
`-static-libgcc -static-libstdc++` w CMake.

### 6.3 Limit FPS na Windows

Systemowy `sleep` ma rozdzielczość ok. 15,6 ms, więc limit 30 FPS dawał
w praktyce ok. 21 FPS. Rozwiązanie: `timeBeginPeriod(1)` w `Time` oraz
`Sleep(1)` zamiast `std::this_thread::sleep_for(1ms)` (to drugie w MinGW
nadal spało ~15 ms), a na końcu dokładny busy-wait. Zmierzone limity:
30 → ~29 FPS, 60 → ~55 FPS, 120 → ~116 FPS, 240 → ~220 FPS.

### 6.4 `GL_QUADS` w OpenGL Core

`stb_easy_font` generuje czworokąty, a OpenGL 3.3 Core ich nie obsługuje.
Rozwiązanie: konwersja każdego czworokąta na dwa trójkąty przed wysłaniem
do GPU.

### 6.5 Uzwojenie siatek

Przy włączonym cullingu część ścian znikała, dopóki nie poprawiono kolejności
wierzchołków. Wszystkie generatory mają teraz spójne CCW i normalne na
zewnątrz.

## 7. Scenariusz prezentacji (do obrony)

1. Uruchom `demo.exe`.
2. Pokaż scenę i HUD — omów FPS, V-Sync i limit FPS.
3. Porusz kamerą (WASD + mysz), pokaż sprint i zoom.
4. Naciśnij `1`, `2`, `3` — presety widoków.
5. Naciśnij `L` — wyłącz/włącz oświetlenie.
6. Naciśnij `F` — porównaj cieniowanie gładkie i płaskie.
7. Naciśnij `T` — wyłącz tekstury.
8. Naciśnij `V` i `O` — pokaż zmianę V-Sync i limitu FPS (FPS w HUD).
9. Naciśnij `X` — wireframe; `G` — mgła.
10. Wskaż hierarchię: Księżyc krąży wokół Ziemi, Ziemia wokół Słońca.
11. Wskaż światła: punktowe Słońce, punktowe światło torusa, reflektor,
    światło kierunkowe.
12. Naciśnij `H` — ukryj HUD, pokaż czystą scenę.
13. Uruchom `game.exe` — pokaż grę „Slope 3D”.
14. Zagraj chwilę (`A`/`D`), pokaż rosnący dystans i prędkość w HUD.
15. Doprowadź do kolizji — pokaż ekran „KONIEC GRY” i restart (`R`).
16. Na koniec otwórz dokumentację i omów architekturę.

## 8. Wnioski

Projekt pozwolił przećwiczyć cały potok grafiki 3D: od utworzenia kontekstu
OpenGL, przez generowanie geometrii i transformacje, po oświetlenie,
cieniowanie i teksturowanie. Najważniejszym elementem architektury okazał się
graf sceny z dziedziczeniem transformacji — upraszcza on zarówno animacje
(planety i księżyce), jak i podpinanie świateł do obiektów.

Rozdzielenie silnika, demo i gry (`src/` vs `demo/src/` vs `game/src/`) sprawia,
że kod jest czytelny i możliwy do ponownego użycia. Gra „Slope 3D” pokazała, że
silnik wystarcza do zbudowania pełnej, grywalnej aplikacji bez modyfikowania
jego rdzenia. Dalszy rozwój powinien skupić się na cieniach (shadow mapping),
przezroczystości, modelach z plików, PBR i prostym systemie fizyki.

## 9. Bibliografia

1. Dokumentacja OpenGL 3.3 Core — https://www.khronos.org/opengl/
2. Dokumentacja GLFW — https://www.glfw.org/docs/latest/
3. Dokumentacja GLM — https://glm.g-truc.net/
4. LearnOpenGL — https://learnopengl.com/ (inspiracja dla Blinn-Phong i cullingu)
5. stb_image / stb_easy_font — https://github.com/nothings/stb

## 10. Załączniki

- `README.md` — szybki start i sterowanie,
- `docs/DOKUMENTACJA.md` — dokumentacja techniczna,
- `docs/screenshot.png` — zrzut ekranu demo,
- `docs/slope_screenshot.png` — zrzut ekranu gry,
- `game/README.md` — opis gry i parametrów,
- `CMakeLists.txt` — konfiguracja budowania,
- `demo/assets/textures/*.png` — tekstury demo.
