# Dokumentacja techniczna silnika 3D

## 1. Wprowadzenie

Projekt `Silnik3D` to mały, kompletny silnik renderowania 3D czasu
rzeczywistego. Został napisany w C++17 i korzysta z:

- **OpenGL 3.3 Core** — renderowanie,
- **GLFW 3.3.8** — okno, kontekst OpenGL, wejście,
- **GLAD** — ładowanie funkcji OpenGL,
- **GLM 0.9.9.8** — matematyka (wektory, macierze, transformacje),
- **stb_image** — ładowanie tekstur,
- **stb_easy_font** — prosty HUD tekstowy.

Kod został podzielony na bibliotekę silnika (`silnik3d`), osobne demo
technologiczne (`demo`) oraz prostą grę (`game`). Biblioteka nie zawiera
funkcji `main` — punkty wejścia znajdują się w `demo/src/main.cpp`
i `game/src/main.cpp`.

## 2. Struktura katalogów

```text
include/
  core/
    Application.h      # pętla aplikacji, hooki onStart/onUpdate/onRender
    Window.h           # GLFW + kontekst OpenGL 3.3
    Input.h            # klawiatura, mysz, scroll, tryb kursora
    Time.h             # delta time, FPS, limit klatek
  graphics/
    Camera.h           # kamera FPS
    Shader.h           # program GLSL + uniformy
    Mesh.h             # VAO/VBO/EBO, format Vertex
    Texture.h          # tekstury 2D, PNG + proceduralne
    Material.h         # parametry powierzchni
    Light.h            # światło kierunkowe/punktowe/reflektorowe
    Renderer.h         # kolejka rysowania, światła, shadery sceny
    Hud.h              # tekst 2D i prostokąty
  math/
    Transform.h        # pozycja, obrót, skala
  scene/
    Node.h             # węzeł grafu sceny
    Entity.h           # węzeł z siatką i materiałem
    LightNode.h        # węzeł światła
    Scene.h            # korzeń sceny
    Primitives.h       # generatory prymitywów
src/                   # pliki .cpp odpowiadające nagłówkom
demo/
  include/DemoApp.h, OrbitingNode.h
  src/main.cpp, DemoApp.cpp, OrbitingNode.cpp
  assets/textures/*.png
game/
  include/SlopeGame.h
  src/main.cpp, SlopeGame.cpp
  README.md
external/
  glad/                # dołączony generator GLAD
  stb/                 # stb_image.h, stb_easy_font.h
docs/
  DOKUMENTACJA.md
  SPRAWOZDANIE.md
  screenshot.png       # zrzut demo
  slope_screenshot.png # zrzut gry
```

## 3. Architektura

### 3.1 `Application`

`Application` jest bazową klasą aplikacji. W konstruktorze:

1. inicjalizuje GLFW,
2. tworzy `Window` (kontekst OpenGL),
3. podpina `Input` do okna,
4. tworzy `Renderer` i kompiluje shadery.

Pętla `run()` wykonuje:

```text
pollEvents -> input.update -> time.update -> onUpdate -> onRender
           -> swapBuffers -> aktualizacja tytułu okna
```

Klasa udostępnia chronione hooki:

- `onStart()` — po utworzeniu kontekstu, przed pierwszą klatką,
- `onUpdate(float dt)` — logika i animacje,
- `onRender()` — rysowanie,
- `onResize(int, int)` — reakcja na zmianę rozmiaru.

Demo dziedziczy po `Application`:

```cpp
class DemoApp : public Application {
protected:
    void onStart() override;
    void onUpdate(float dt) override;
    void onRender() override;
};
```

Dzięki temu silnik nie zna szczegółów konkretnej gry.

### 3.2 `Window`, `Input`, `Time`

`Window`:

- tworzy okno 3.3 Core, kontekst i ładuje GLAD,
- ustawia callback rozmiaru framebuffera,
- zarządza V-Sync (`glfwSwapInterval`),
- udostępnia rozmiar framebuffera i proporcje,
- może przechwycić kursor (`GLFW_CURSOR_DISABLED`).

`Input`:

- instaluje callbacki GLFW (`glfwSetWindowUserPointer` wskazuje na `Input`),
- przechowuje aktualny stan klawiszy i przycisków myszy,
- w `update()` wyznacza zbocza: `wasKeyPressed`, `wasKeyReleased`,
- akumuluje deltę myszy i scroll między klatkami,
- obsługuje `GLFW_RAW_MOUSE_MOTION`, jeśli jest dostępne.

`Time`:

- liczy `deltaTime` (z ograniczeniem do 0,25 s po pauzie),
- liczy FPS w oknach 0,5 s,
- realizuje opcjonalny limit FPS (0 = brak),
- na Windows wywołuje `timeBeginPeriod(1)`, aby limit 120/144/240 FPS był
  precyzyjny (domyślna rozdzielczość timera to ok. 15,6 ms); do spania używa
  `Sleep(1)`, ponieważ `std::this_thread::sleep_for(1ms)` w MinGW potrafi
  spać ~15,6 ms i zaniżać limit.

### 3.3 Scena i hierarchia klas

```text
Node
├── Entity          (siatka + materiał, renderowalny)
├── LightNode       (światło, pozycja/kierunek z transformacji)
└── OrbitingNode    (demo: obrót wokół osi Y)

Scene
└── root : Node
    ├── OrbitingNode "EarthOrbit"
    │   └── Node "EarthSystem"
    │       ├── Entity "Earth"
    │       └── OrbitingNode "MoonOrbit"
    │           └── Entity "Moon"
    └── ...
```

`Node` przechowuje:

- `Transform` (pozycja, obrót Eulera w stopniach, skala),
- wskaźnik na rodzica (bez własności),
- listę dzieci (`std::shared_ptr<Node>`),
- flagę widoczności,
- metody `update()` i `render()`.

`Node::render()` liczy macierz świata:

```text
world = parentWorld * localTransform
```

a następnie przekazuje ją dzieciom. To automatycznie realizuje hierarchię
transformacji: obrót rodzica obraca także dzieci.

`Entity` dodaje siatkę (`Mesh`) i materiał (`Material`) oraz w `renderSelf()`
przekazuje się do `Renderer::submit()`.

`LightNode` w `renderSelf()` przekazuje światło i macierz świata do
`Renderer::submitLight()`, dzięki czemu światło może być dzieckiem dowolnego
obiektu (np. punktowe światło przy torusie w demo).

### 3.4 `Transform`

Kolejność składania macierzy:

```text
M = T * Rz * Ry * Rx * S
```

- `position` — translacja,
- `rotation` — kąty Eulera w stopniach (X, Y, Z),
- `scale` — skala,

Dostępne są `getLocalMatrix()`, `getForward()`, `getRight()`, `getUp()` oraz
operacje `translate`, `rotate`, `scaleBy`, `reset`.

### 3.5 `Camera`

Kamera FPS przechowuje pozycję oraz kąty yaw/pitch. Wektory `front`, `right`,
`up` są wyliczane po każdej zmianie orientacji. Obsługuje:

- ruch po osiach lokalnych (WASD) i świecie (Q/E),
- mnożnik prędkości (sprint),
- obrót myszą z ograniczeniem pitch do ±89°,
- zoom przez zmianę FOV (scroll),
- `lookAt(target)`,
- `reset(...)` i presety widoków.

Macierz widoku: `glm::lookAt(position, position + front, up)`.
Macierz projekcji: `glm::perspective(radians(fov), aspect, near, far)`.

### 3.6 `Mesh` i `Primitives`

Format wierzchołka:

```cpp
struct Vertex {
    glm::vec3 position;
    glm::vec3 normal;
    glm::vec2 texCoord;
};
```

`Mesh` tworzy VAO, VBO i EBO oraz konfiguruje atrybuty 0/1/2. Indeksy są typu
`uint32_t`.

`Primitives` generuje:

| Funkcja | Opis |
| --- | --- |
| `generateCube` | 6 ścian, poprawne normalne i UV |
| `generateSphere` | siatka sferyczna (slices × stacks) |
| `generatePlane` | płaszczyzna XZ z podziałem |
| `generateCylinder` | bok + górna i dolna podstawa |
| `generateCone` | powierzchnia boczna + podstawa |
| `generateTorus` | torus (major/minor segments) |

Wszystkie siatki mają spójne uzwojenie CCW (zgodne z `glFrontFace(GL_CCW)`)
i normalne skierowane na zewnątrz.

### 3.7 `Texture`, `Material`, `Light`

`Texture`:

- ładuje PNG/JPG przez `stb_image` (4 kanały RGBA),
- generuje mipmapy,
- obsługuje `GL_REPEAT` / `GL_CLAMP_TO_EDGE` oraz filtrowanie,
- potrafi utworzyć teksturę proceduralną: szachownicę lub kolor jednolity.

`Material` zawiera:

- `baseColor` (vec4),
- `specularColor`, `shininess`, `specularStrength`,
- `emissive`, `emissiveStrength`,
- `texture` (shared_ptr),
- `uvScale` (tiling).

`Light` opisuje typ (`Directional`, `Point`, `Spot`), kolor, intensywność,
zasięg oraz dla reflektora kąty wewnętrzny/zewnętrzny. Pozycja i kierunek są
wyliczane z macierzy świata `LightNode`.

### 3.8 `Renderer` i potok renderowania

Renderer działa dwufazowo:

1. **Zbieranie** — `Scene::render()` przechodzi drzewo węzłów:
   - `Entity` trafia do kolejki `DrawItem { entity, modelMatrix }`,
   - `LightNode` trafia do listy świateł z macierzą świata.
2. **Rysowanie** — `Renderer::drawQueue()`:
   - ustawia widok/projekcję i uniformy świateł,
   - dla każdego obiektu ustawia model, normalną macierz
     `transpose(inverse(mat3(model)))`, materiał i teksturę,
   - wywołuje `Mesh::draw()`.

Obsługiwane ustawienia (`RenderSettings`):

- `lighting` — oświetlenie ON/OFF,
- `flatShading` — cieniowanie płaskie/gładkie,
- `textures` — tekstury ON/OFF,
- `wireframe` — tryb siatki,
- `cullFace` — backface culling,
- `fog` — mgła liniowa,
- `ambientStrength`, `clearColor`, `fogColor`, `fogStart`, `fogEnd`.

#### Model oświetlenia

Dla każdego światła liczony jest model Blinn-Phong:

```text
diffuse  = max(dot(N, L), 0)
specular = pow(max(dot(N, H), 0), shininess) * specularStrength
color    = ambient + (diffuse * albedo + specular * specularColor)
           * lightColor * intensity
```

gdzie `H = normalize(L + V)`. Dla świateł punktowych i reflektorowych
stosowane jest tłumienie:

```text
attenuation = 1 / (1 + 0.14*d + 0.07*d^2)
window      = clamp(1 - d^2 / range^2, 0, 1)
```

Reflektor dodatkowo mnoży wynik przez współczynnik stożka liczoną z kątów
`innerCutoff`/`outerCutoff`.

#### Cieniowanie płaskie

Zamiast tworzyć osobną siatkę z normalnymi per-face, shader wykorzystuje
pochodne:

```glsl
vec3 faceNormal = normalize(cross(dFdx(vFragPos), dFdy(vFragPos)));
```

Normalna jest wyrównywana do normalnej interpolowanej, aby uniknąć odwrócenia.
Pozwala to przełączać cieniowanie gładkie/płaskie jednym uniformem `uFlatShading`
(klawisz `F`).

#### Emisja

Składnik `uEmissive * uEmissiveStrength` jest dodawany po oświetleniu. Dzięki
temu Słońce i neonowy torus świecą nawet przy wyłączonym oświetleniu.

### 3.9 `Hud`

`Hud` używa `stb_easy_font`, które generuje czworokąty tekstu. Czworokąty są
rozszerzane do trójkątów i rysowane jednym shaderem 2D w przestrzeni ekranu
(`glm::ortho`). HUD pokazuje:

- FPS, V-Sync, limit FPS, rozdzielczość,
- stan oświetlenia, cieniowania i tekstur,
- stan mgły, cullingu, wireframe'u i pauzy,
- skróty klawiszowe.

## 4. Cykl klatki

```text
glfwPollEvents()
  └─ callbacki: klawisze, mysz, scroll, resize
Input::update()
  └─ zbocza klawiszy, delta myszy
Time::update()
  └─ limit FPS, delta, FPS
onUpdate(dt)
  ├─ obsługa klawiszy (przełączniki, kamera)
  └─ Scene::update(dt)  (OrbitingNode, animacje)
Renderer::render(scene, camera)
  ├─ Scene::render(renderer)  (kolejka + światła)
  ├─ glClear
  ├─ uploadLights
  └─ drawQueue
onRender() w demo
  └─ HUD
glfwSwapBuffers()
```

## 5. Wejście i sterowanie kamerą

- `Input::wasKeyPressed()` jest używane do przełączników (jedno zdarzenie),
- `Input::isKeyDown()` do ruchu ciągłego,
- `Application` zamyka okno po `Esc`,
- `Tab` przełącza tryb kursora,
- mysz jest używana tylko w trybie przechwyconym,
- scroll zmienia FOV.

## 6. Zmienna szybkość odświeżania

Dostępne są dwa niezależne mechanizmy:

1. **V-Sync** (`V`) — `glfwSwapInterval(1/0)`.
2. **Limit FPS** (`O`) — pętla `Time::update()` czeka do osiągnięcia
   docelowego czasu klatki.

Na Windows `timeBeginPeriod(1)` zapewnia rozdzielczość timera 1 ms, co jest
konieczne dla limitów 120/144/240 FPS. Bez tego systemowy sleep potrafi
wydłużyć klatkę do ~15 ms i limit 30 FPS dawałby w praktyce ~21 FPS.
Dodatkowo na MinGW samo `std::this_thread::sleep_for(1ms)` okazało się zgrubne
(~15 ms mimo `timeBeginPeriod`), dlatego limiter korzysta z `Sleep(1)`, a
ostatni ułamek milisekundy dosypia w pętli busy-wait. Zmierzone wartości:
limit 30 → ~29 FPS, 60 → ~55 FPS, 120 → ~116 FPS, 240 → ~220 FPS.

## 7. Teksturowanie

- Ścieżka tekstur jest przekazywana do demo przez
  `DEMO_ASSET_DIR=".../demo/assets"`.
- Jeśli plik nie zostanie znaleziony, `Texture::createCheckerboard()` tworzy
  teksturę zastępczą, więc demo uruchomi się także bez assetów.
- `Material::uvScale` pozwala powtarzać teksturę (np. podłoże 18×18).
- Przełącznik `T` wyłącza próbkowanie tekstury w shaderze (`uUseTexture`).

## 8. Demo technologiczne

Demo przedstawia Układ Słoneczny oraz stanowisko z prymitywami:

- **Słońce** — sfera z materiałem emisyjnym + punktowe światło w węźle,
- **Merkury, Wenus, Ziemia, Mars** — sfery na pivotach `OrbitingNode`,
- **Księżyc** — dziecko `EarthSystem` (hierarchia),
- **Pierścień Marsa** — torus jako dziecko planety,
- **Sześcian** — teksturowany, z mniejszym sześcianem-dzieckiem,
- **Walec + stożek** — stanowisko metalowe,
- **Neonowy torus** — emisja + punktowe światło wędrujące z obiektem,
- **Podłoże** — duża płaszczyzna z teksturą szachownicy,
- **Reflektor** — światło spot nad sceną,
- **Światło kierunkowe** — chłodne światło wypełniające.

Hierarchia planety:

```text
OrbitingNode "EarthOrbit"
└── Node "EarthSystem"
    ├── Entity "Earth" (skala 0.62)
    └── OrbitingNode "MoonOrbit"
        └── Entity "Moon" (offset 1.25)
```

Dzięki temu Księżyc krąży wokół Ziemi, a Ziemia wokół Słońca — bez ręcznego
liczenia pozycji w każdej klatce.

## 9. Gra „Slope 3D”

W katalogu `game/` znajduje się samodzielna gra zręcznościowa inspirowana
grą **Slope**. Powstała jako test tego, czy silnik nadaje się do zbudowania
prostej gry, a nie tylko do prezentacji sceny. Gra dziedziczy po `Application`
tak samo jak demo i korzysta wyłącznie z publicznego API biblioteki.

### 9.1 Zasady

- kula toczy się po nieskończonym, pochyłym torze o trzech pasach,
- prędkość startowa 12 m/s rośnie z dystansem do 32 m/s,
- co jakiś czas pojawia się rząd jednej lub dwóch czerwonych przeszkód,
- zawsze pozostaje co najmniej jeden wolny pas,
- kolizja kończy bieg; `R` restartuje grę, `P` pauzuje, `Esc` wychodzi,
- HUD pokazuje dystans, rekord i aktualną prędkość.

### 9.2 Nieskończony tor

Kula nie przesuwa się w osi Z — stoi w `z = 0`. Zamiast tego świat jedzie
w jej stronę:

- kafelki podłoża przesuwają się w `+Z` i po przekroczeniu progu wracają
  na koniec toru,
- rzędy przeszkód przesuwają się tak samo; po minięciu kamery są losowane
  od nowa (`randomizeRow`) i odkładane na koniec,
- neonowe paski na torze również się przesuwają i zapętlają.

Dzięki temu geometria jest stała i niewielka, a tor wydaje się nieskończony.

### 9.3 Scena i kamera

Cały tor jest dzieckiem węzła `TrackRoot` obróconego o −10° wokół osi X.
Kula, podłoże, bariery i przeszkody dziedziczą to nachylenie. Kamera jest
liczona ręcznie: pozycja i cel w przestrzeni toru są obracane tą samą macierzą
nachylenia, kamera śledzi kulę w osi X z wygładzeniem wykładniczym, a FOV
rośnie z prędkością (62° → 70°). Kula obraca się proporcjonalnie do przebytej
drogi (`kąt = dystans / promień`).

### 9.4 Kolizje

Kolizja jest liczona w płaszczyźnie XZ jako okrąg kontra prostokąt:

```text
nearestX = clamp(ballX, obstacleX - halfX, obstacleX + halfX)
nearestZ = clamp(0,      rowZ - halfZ,      rowZ + halfZ)
kolizja, gdy (ballX - nearestX)^2 + nearestZ^2 < (0.9 * promień)^2
```

Promień kolizji jest nieco mniejszy od promienia kuli (0,72 vs 0,8), żeby gra
była bardziej wyrozumiała. Po kolizji kula czerwienieje, świat się zatrzymuje,
a HUD pokazuje napis „KONIEC GRY”.

### 9.5 Wykorzystane elementy silnika

Gra używa tych samych klas co demo: `Node`/`Entity`, `LightNode`,
`Primitives`, `Material`, `Texture` (tekstury proceduralne), `Hud`,
`RenderSettings` (mgła, ambient, culling) oraz `Time`/`Input`. Nie wymaga
żadnych plików assetów — wszystkie tekstury są generowane w kodzie.

Pełny opis parametrów i sterowania znajduje się w `game/README.md`.

## 10. Budowanie i zależności

`CMakeLists.txt`:

- pobiera GLFW i GLM przez `FetchContent`,
- buduje `glad` z `external/glad/src/glad.c`,
- tworzy bibliotekę `silnik3d`,
- tworzy target `demo` oraz target `game`,
- linkuje `opengl32` i `winmm` na Windows,
- linkuje oba programy statycznie z `libstdc++`/`libgcc` (MinGW), aby nie
  wymagały kopiowania DLL.

Pierwsza konfiguracja wymaga internetu. Kolejne buildy korzystają z
`cmake-build-*/_deps`.

## 11. Rozszerzanie silnika

### Dodanie własnego obiektu

```cpp
auto mesh = std::make_shared<Mesh>();
std::vector<Vertex> vertices;
std::vector<std::uint32_t> indices;
Primitives::generateSphere(1.0f, 48, 28, vertices, indices);
mesh->setup(vertices, indices);

auto material = Material::create(glm::vec4(0.2f, 0.8f, 1.0f, 1.0f), 64.0f, 0.6f);
auto entity = std::make_shared<Entity>("Moja kula", mesh, material);
entity->transform().position = glm::vec3(0.0f, 2.0f, 0.0f);
scene.getRoot().addChild(entity);
```

### Dodanie własnego zachowania

```cpp
class Spinner : public Node {
public:
    using Node::Node;
protected:
    void updateSelf(float dt) override {
        transform().rotation.y += 90.0f * dt;
    }
};
```

### Dodanie nowego prymitywu

1. Dodaj deklarację w `include/scene/Primitives.h`.
2. Zaimplementuj generator w `src/scene/Primitives.cpp`.
3. Pamiętaj o normalnych, UV i uzwojeniu CCW.
4. Użyj funkcji w demo lub własnej scenie.

### Możliwe dalsze rozszerzenia

- shadow mapping (cienie),
- normal mapping i PBR,
- ładowanie modeli (Assimp),
- post-processing (HDR, bloom, SSAO),
- system cząstek,
- fizyka i kolizje,
- serializacja sceny,
- menedżer zasobów i hot-reload shaderów.

## 12. Znane ograniczenia

- brak cieni (shadow mapping) — zaimplementowano cieniowanie, nie cienie,
- brak przezroczystości i sortowania obiektów,
- brak animacji szkieletowych,
- HUD korzysta z prostego fontu ASCII (bez polskich znaków diakrytycznych),
- jeden typ materiału (Blinn-Phong), bez PBR,
- brak ładowania modeli z plików.

## 13. Rozwiązywanie problemów

| Problem | Rozwiązanie |
| --- | --- |
| `as: unknown option -- gdwarf-5` | `g++` i `as` pochodzą z różnych MinGW — użyj jednego toolchainu (np. Bundled MinGW w CLion). |
| Brakujące `libstdc++-6.dll` | Demo jest linkowane statycznie; jeśli budujesz własny target, dodaj `-static-libgcc -static-libstdc++` lub uruchamiaj z CLion. |
| Czarne tekstury | Sprawdź, czy `DEMO_ASSET_DIR` wskazuje na `demo/assets`; w razie braku plików włączone są tekstury proceduralne. |
| Brak internetu przy pierwszym buildzie | GLFW/GLM są pobierane przez `FetchContent`; można wcześniej przygotować `_deps` lub użyć lokalnej instalacji. |
| Niski FPS przy limicie 30 | Upewnij się, że działa `timeBeginPeriod(1)` (Windows) — jest wywoływane w `Time`, a limiter używa `Sleep(1)` zamiast `sleep_for`. |
