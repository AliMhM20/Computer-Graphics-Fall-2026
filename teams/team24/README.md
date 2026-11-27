# team24 · Central Prison (زندان مرکزی) — Phase 1: Build the Plot

> All code, assets, and documentation for **team24** reside strictly inside `teams/team24/`. No file outside this folder was modified.

## 1. Team Members & Plot Identity

| Name | Student ID | GitHub |
|---|---|---|
| Ali Mohammadi (علی محمدی) | `40331044` | `AliMhM20` |
| Mehrad Mahdavi (مهراد مهدوی) | `40224056` | `mehrabear` |

- **Plot ID**: `SV-6` (`80 × 100 m`, height limit `40 m`, read dynamically from `ctx.plot()`)
- **Assigned Place (`city/places.json`)**: Originally *Weather Station* — updated to **Central Prison (`زندان مرکزی` / `Central Prison`)** with Teaching Assistant approval (`team.json` updated accordingly).
- **The Concept in One Paragraph**:
  Plot `SV-6` models a complete, enterable maximum-security **Central Prison** in real-world architectural scale. Visitors arrive from the `+z` street entrance (`10.8 m` clear opening) between twin symmetrically mirrored **Security Gatehouses** (`SECURITY GATE`) with opposing pivoted boom barriers, continuing down a central concrete plaza toward the 2-story enterable **Administration & Visitation Building** (west wing, featuring a reception desk, walkable 13-step interior staircase to upper offices, and a floor-to-ceiling sealed **Visitation Hall** with 6 intercom phones) and the 3-story enterable **Cellblock** (`CELLBLOCK`) housing 18 furnished cells with open hinged iron doors, interior catwalk balconies with safety railings, and two dual-rail interior staircases. Two separate top-caged prisoner corridors branch off the front of the Cellblock: an east corridor leading safely down a steppable threshold into the fenced **Exercise Yard** (basketball court, bleachers, calisthenics/weight gym, and 4 payphone stalls), and a west perimeter corridor routing inmates directly into the sealed inmate side of the Visitation Hall. The compound is enclosed by a precast **Concrete Perimeter Security Wall** topped with concertina razor wire, guarded by four **truss Watchtowers** (`~14.4 m`), decorated asymmetrically with **recursive L-system trees** on the non-prisoner mowed lawns, anchored by a **glMultMatrixf sheared shelter**, and completed by **two symmetric checkered Water Towers** (`Ry` surfaces of revolution) in fenced rear enclosures.

---

## 2. Top-Down Annotated Site Plan

![Annotated Top-Down Site Plan](report/aerial_map.jpg)

Every region of the `80 × 100 m` plot is paved, curbed, or grassed using textured procedural mowing stripes (`createGrassTexture`), leaving **zero empty patches** larger than `20 × 20 m`, and linking the open `+z` street gate to all structures and interiors.

---

## 3. Minimum Requirements Checklist (جدول حداقل‌ها)

| Section & Requirement | Value in `team24` Plot | Source File(s) & Function(s) |
|---|---|---|
| **1 · Ground & Paths** (No empty patch `> 20×20 m`; gate links all main buildings) | Full `80 × 100 m` asphalt base + `256×256` procedurally textured striped lawn beds (`Front-W/E`, `West N/S`, `Yard`, `Rear`), `10.8 m` driveway, central plaza, patrol roads & 2 prisoner caged corridors | [`Perimeter.cpp`](src/Perimeter.cpp) (`createGrassTexture`, `drawGround`), [`MyZone.cpp`](src/MyZone.cpp) (`buildLawnLayout`) |
| **1 · Main Structures** (`>= 3` themed buildings, each `>= 8` parts, `>= 1` with `>= 2` floors or `> 8 m`) | **6 major assemblies**: ① 3-Story `Cellblock` (`12 m`, `> 80` parts), ② 2-Story `Admin & Visitation Building` (`8.2 m`), ③ 4× `Watchtowers` (`14.4 m` each, truss + cabin + searchlights), ④ 2× `Security Gatehouses`, ⑤ Fenced `Exercise Yard` + Court/Gym/Payphones, ⑥ 2× Checkered `Water Tower Compounds` (`13.7 m`) | [`Cellblock.cpp`](src/Cellblock.cpp), [`AdminBuilding.cpp`](src/AdminBuilding.cpp), [`Watchtower.cpp`](src/Watchtower.cpp), [`Gatehouse.cpp`](src/Gatehouse.cpp), [`Courtyard.cpp`](src/Courtyard.cpp) |
| **1 · Landmark Feature** (`>= 5` parts, `>= 4 m` tall, visible from street) | Twin facing `Security Gatehouses` + `14.4 m` corner `Watchtowers` + central `12 m` 3-story `Cellblock` & twin `13.7 m` checkered `Water Towers` framing the axis | [`Watchtower.cpp`](src/Watchtower.cpp) (`drawWatchtower`), [`Gatehouse.cpp`](src/Gatehouse.cpp) (`drawSecurityGatehouse`), [`Cellblock.cpp`](src/Cellblock.cpp) (`drawCellblock`) |
| **2 · Base Transforms** (`T`, `R`, `S`, non-uniform `S >= 3`, non-Y `R >= 1`) | Applied throughout all modules; non-uniform `glScalef` on walls, girders, slabs, signs, curbs; non-Y rotations on `drawBoomBarrier` (`Z`), `drawSearchlight` (`X`), `drawBasketballHoop` (`X`), perimeter Y-arms (`X`), and `drawRecursiveBranch` (`Z`) | [`Gatehouse.cpp`](src/Gatehouse.cpp#L254), [`Watchtower.cpp`](src/Watchtower.cpp#L320), [`Perimeter.cpp`](src/Perimeter.cpp#L323), [`Courtyard.cpp`](src/Courtyard.cpp#L488) |
| **3 · Pivot Rotation `T(p)·R·T(-p)`** (`>= 2` parts with inline comments) | **4 distinct parts**: ① East & West Boom Barriers (`drawBoomBarrier`), ② Gatehouse Booth Entry Doors (`drawOpenBoothDoor`), ③ Admin Entry Door (`drawPivotedEntryDoor`), ④ Cellblock Hinged Iron Cell Doors (`drawOpenCellDoor`) | [`Gatehouse.cpp`](src/Gatehouse.cpp#L68-L70), [`Gatehouse.cpp`](src/Gatehouse.cpp#L253-L255), [`AdminBuilding.cpp`](src/AdminBuilding.cpp#L483-L485), [`Cellblock.cpp`](src/Cellblock.cpp#L32-L34) |
| **4 · Geometry Reuse** (`>= 3` multi-part functions, `>= 5` varied instances) | **5 reused multi-part models**: ① `drawPrisonTree` (`7` instances, varied yaw & scale), ② `drawSecurityLampPost` (`12` instances, varied yaw & height), ③ `drawBarredWindowFrame` (`54+` instances across 3 building types), ④ `drawOpenCellDoor` & `drawPrisonCellFurniture` (`18` cells each), ⑤ `drawOfficeDeskSet` / `drawFencePostAssembly` | [`Courtyard.cpp`](src/Courtyard.cpp), [`BuildingShared.cpp`](src/BuildingShared.cpp), [`Cellblock.cpp`](src/Cellblock.cpp), [`MyZone.cpp`](src/MyZone.cpp) |
| **5 · Hand-Built Closed Shapes** (`>= 2` custom vertex shapes in use, `>= 1` with `>= 10` faces) | **5 closed CCW shapes**: ① `drawOctagonalTowerRoof` (`48` faces = `32` quads + `16` tris), ② `drawSteppedPorch` (`18` faces), ③ `drawWaterTower` Revolved Tank (`120` quads + `12` apex tris), ④ `drawConcertinaCoil` 3D helical wire, ⑤ `drawRecursiveBranch` + `drawLeafOctahedron` prisms (`glNormal3f(0,1,0)` set) | [`Watchtower.cpp`](src/Watchtower.cpp#L231), [`AdminBuilding.cpp`](src/AdminBuilding.cpp#L423), [`Courtyard.cpp`](src/Courtyard.cpp#L591) |
| **6 · 3-Level Hierarchy** (`>= 1` structure, `>= 3` levels, `>= 12` leaf parts) | `Cellblock`: Plot (`Render`) → Level 1 (`drawCellblock`) → Level 2 (`drawCellblockFloor`, 3 tiers) → Level 3 (`14–15` window frames + `6` cells/doors/furniture + balconies = `28+` leaves/floor) | [`Cellblock.cpp`](src/Cellblock.cpp#L406-L529), [`MyZone.cpp`](src/MyZone.cpp#L92) |
| **7 · Code Architecture & Check** | State separated from geometry in `PrisonTypes.h`; all classes inside `namespace team24`; `draw()` uses compiled display list and is strictly `const`; **PASS (0 failed, 0 warnings)** & **`lint ok`** | [`PrisonTypes.h`](src/PrisonTypes.h), [`MyZone.cpp`](src/MyZone.cpp) |

---

## 4. Math in Code (ریاضی در کد)

### A. Hierarchical Hand-Built Watchtower Roof Transform (`Watchtower.cpp` + `MyZone.cpp`)

To position the **South-West Watchtower** (`watchtowers[2] = {-35.70, +45.70, 135°}` in [`MyZone.cpp`](src/MyZone.cpp)) and elevate its hand-built 48-face roof ([`drawWatchtower`](src/Watchtower.cpp#L342-L355)), the active OpenGL ModelView stack evaluates:

$$M_{\text{roof}} = T(-35.70,\; 0,\; 45.70) \cdot R_y(135^\circ) \cdot T(0,\; 11.20,\; 0)$$

where:
- $T(0, 11.20, 0)$ places the octagonal eave origin cleanly on top of the cabin roof header (`kFloorTop + kLowerH + kWinH + kHeaderH = 8.55 + 1.05 + 1.28 + 0.32 = 11.20\text{ m}`),
- $R_y(135^\circ)$ rotates the entire tower in the horizontal XZ plane so its doorway and searchlights aim inward toward the center of the prison courtyard,
- $T(-35.70, 0, +45.70)$ moves the rotated tower to the SW perimeter corner inside plot `SV-6` (`halfW - 4.30 = 35.70`, `halfD - 4.30 = 45.70`).

Expanded explicitly:

$$M_{\text{roof}} = \begin{bmatrix} 1 & 0 & 0 & -35.70 \\ 0 & 1 & 0 & 0 \\ 0 & 0 & 1 & 45.70 \\ 0 & 0 & 0 & 1 \end{bmatrix} \begin{bmatrix} \cos 135^\circ & 0 & \sin 135^\circ & 0 \\ 0 & 1 & 0 & 0 \\ -\sin 135^\circ & 0 & \cos 135^\circ & 0 \\ 0 & 0 & 0 & 1 \end{bmatrix} \begin{bmatrix} 1 & 0 & 0 & 0 \\ 0 & 1 & 0 & 11.20 \\ 0 & 0 & 1 & 0 \\ 0 & 0 & 0 & 1 \end{bmatrix}$$

### B. Pivot Rotation Matrix $T(p)\cdot R_z(\theta)\cdot T(-p)$ (`Gatehouse.cpp`)

For the East Security Gatehouse boom barrier ([`drawBoomBarrier`](src/Gatehouse.cpp#L238-L256)), the arm must stay anchored at mechanical hinge $p = (-0.18,\; 0.94,\; 0.25)$ above the yellow housing pedestal while rotating upward by $\theta = -42^\circ$:

$$M_{\text{barrier}} = T(5.30,\; 0,\; 35.50) \cdot R_y(0^\circ) \cdot \underbrace{T(-0.18,\; 0.94,\; 0.25) \cdot R_z(-42^\circ) \cdot T(0.18,\; -0.94,\; -0.25)}_{\text{pivot rotation around hinge } p}$$

Here $T(-p)$ brings hinge $p$ to the origin, $R_z(-42^\circ)$ tilts the barrier bar upward along the $-x$ street opening, and $T(p)$ restores the hinge back onto the pedestal bolt without drifting vertically or horizontally.

---

## 5. Manual Vertex Calculation & Visual Verification (محاسبه‌ی دستی یک رأس)

We trace vertex `i = 3` on the top edge of the hand-built octagonal roof fascia (`eaveRadius = 2.60 m`, `yFasciaTop = 0.20 m`) in [`drawOctagonalTowerRoof`](src/Watchtower.cpp#L233-L283) on **SW Watchtower (`yawDeg = 135°`)**.

1. **Vertex in roof-local coordinates** ($\alpha = \frac{\pi}{8} + 3 \cdot \frac{2\pi}{8} = 157.5^\circ$):
   - $x_{\text{local}} = 2.60 \cos(157.5^\circ) = 2.60 \times (-0.923880) = -2.402087\text{ m}$
   - $y_{\text{local}} = 0.200000\text{ m}$
   - $z_{\text{local}} = -2.60 \sin(157.5^\circ) = -2.60 \times 0.382683 = -0.994977\text{ m}$

   $$v_{\text{local}} = (-2.4021,\; 0.2000,\; -0.9950,\; 1)^T$$

2. **Step 1 — Vertical offset $v_1 = T(0,\; 11.20,\; 0)\,v_{\text{local}}$**:

   $$v_1 = (-2.4021,\; 11.4000,\; -0.9950,\; 1)^T$$

3. **Step 2 — Tower yaw rotation $v_2 = R_y(135^\circ)\,v_1$** ($\cos 135^\circ = -0.707107,\; \sin 135^\circ = +0.707107$):
   - $x_2 = (-2.402087)(-0.707107) + (-0.994977)(+0.707107) = 1.698532 - 0.703555 = +0.994977\text{ m}$
   - $y_2 = 11.400000\text{ m}$
   - $z_2 = -(-2.402087)(+0.707107) + (-0.994977)(-0.707107) = 1.698532 + 0.703555 = +2.402087\text{ m}$

4. **Step 3 — Plot placement $v_{\text{plot}} = T(-35.70,\; 0,\; 45.70)\,v_2$**:

   $$v_{\text{plot}} = \begin{bmatrix} -35.70 + 0.994977 \\ 11.400000 \\ 45.70 + 2.402087 \\ 1 \end{bmatrix} = \begin{bmatrix} \mathbf{-34.7050} \\ \mathbf{11.4000} \\ \mathbf{+48.1021} \\ 1 \end{bmatrix}$$

When a bright red marker sphere was rendered directly at `(-34.7050f, 11.4000f, 48.1021f)` in plot coordinates, it landed dead-center on that exact octagonal fascia corner:

![Manual Vertex Calculation Check](report/vertex_verification.jpg)

---

## 6. Order-of-Transforms Experiment (آزمایش ترتیب تبدیل‌ها)

To verify non-commutativity of matrix multiplication, we swapped `T(p)` and `R_z(-42°)` inside [`Gatehouse.cpp`](src/Gatehouse.cpp#L253-L255):

| Case | Code Call Order | Resulting Product | Visual Outcome |
|---|---|---|---|
| **Correct Order** | `glTranslatef(p); glRotatef(-42); glTranslatef(-p);` | $T(p)\cdot R_z(-42^\circ)\cdot T(-p)$ | Pivots cleanly around bolt `p = (-0.18, 0.94, 0.25)` at pedestal top |
| **Swapped Order** | `glRotatef(-42); glTranslatef(p); glTranslatef(-p);` | $R_z(-42^\circ)\cdot T(p)\cdot T(-p) = R_z(-42^\circ)$ | Adjacent translations cancel to $I$, rotating around pedestal ground origin `(0,0,0)` so the hinge bolt and boom arm drop off the yellow pedestal housing |

![Order of Transforms Experiment](report/order_experiment.jpg)

---

## 7. Hierarchy Tree (درخت سلسله‌مراتب ۳ سطحی — بخش ۶)

The 3-story **Cellblock** ([`Cellblock.cpp`](src/Cellblock.cpp)) implements strict parent-to-child relative transformations across 3 nested levels, with `28+` leaf components per floor (`> 80` total leaf components):

![Cellblock 3-Level Coordinate Hierarchy Tree](report/hierarchy_diagram.png)

- **Parent Displacement Verification**: Modifying only `layout_.cellblock.x`, `z`, or `yawDeg` in `buildCellblockLayout()` moves all 3 floors, 18 furnished cells, 18 hinged barred doors, 40+ barred windows/glass panes, interior catwalks, both dual-rail staircases, entrance portal, and rooftop signboard together as a single rigid structure without touching a single child coordinate.

---

## 8. Showcase Views (تصاویر نمای صحنه)

| View | Screenshot |
|---|---|
| **Visitor Eye-Level Street Gate View (`street_gate.jpg`)** | ![Street Gate View](report/street_gate.jpg) |
| **Front Compound Overview (`front_overview.jpg`)** | ![Front Overview](report/front_overview.jpg) |
| **Night Illumination Overview (`night_view.jpg`)** | ![Night View](report/night_view.jpg) |

---

## 9. Optional Bonus Implementations (بخش امتیازی — تکمیل هر ۴ مورد)

All 4 optional extensions from Page 7 of the specification were implemented, verified cleanly within the `100,000`-vertex budget (`95,592` vertices), and benchmarked:

### ① Display List for All Static Geometry (+3 pts)
- **Location**: [`MyZone.cpp`](src/MyZone.cpp) — `PrisonZone::init()` (`glGenLists(1)`, `glNewList(staticDisplayList_, GL_COMPILE)` wrapping `renderStaticScene()`, `glEndList()`) and `PrisonZone::draw()` (`glCallList(staticDisplayList_)`).
- **Performance Benchmark (measured via `py tools\citylab.py check team24` on the final 95,592-vertex build)**:
  - **Without Display List** (immediate nested dispatch per frame): `draw() 0.96 ms average, 2.20 ms max`
  - **With Display List** (single compiled `glCallList`): **`draw() 0.00 ms average, 0.00 ms max`** (`>100×` CPU dispatch speedup while preserving identical feedback vertex count, textures, and transparent window pass).

### ② Arbitrary 4×4 Matrix via `glMultMatrixf` (+2 pts)
- **Location**: [`Courtyard.cpp`](src/Courtyard.cpp) — `drawShearedSecurityShelter()` (placed beside the plaza/Admin walkway at `x = -12.6, z = 24.0, yaw = 90°`).
- **Shear Matrix Math**: Applies a 4×4 Column-Major Shear transformation $Sh_{zy}(k)$ ($z' = z + k\cdot y$ with $k = 0.38$) so the vertical support stanchions slant forward by $\approx 20.8^\circ$ while keeping base footings and the cantilevered overhead canopy strictly horizontal:

$$M = \begin{bmatrix} 1 & 0 & 0 & 0 \\ 0 & 1 & 0 & 0 \\ 0 & 0.38 & 1 & 0 \\ 0 & 0 & 0 & 1 \end{bmatrix} \quad\Longrightarrow\quad \texttt{shearMatrix[16]} = \{ \underbrace{1,0,0,0}_{\text{col }0},\; \underbrace{0,1,\mathbf{0.38},0}_{\text{col }1},\; \underbrace{0,0,1,0}_{\text{col }2},\; \underbrace{0,0,0,1}_{\text{col }3} \}$$

- Every entry in `shearMatrix[16]`: indices `0, 5, 10, 15` = `1.0f` (diagonal), index **`6` (row 2, col 1)** = `0.38f` (YZ shear term), all remaining indices = `0.0f`.

### ③ Recursive L-System Fractal Trees (+3 pts)
- **Location**: [`Courtyard.cpp`](src/Courtyard.cpp) — `drawRecursiveBranch(int depth, float len, float radius, int branchIndex)` and `drawPrisonTree(float scale)` invoked on all **7 compound trees** (`layout_.trees` in [`MyZone.cpp`](src/MyZone.cpp)).
- **Recursion Depth & Exact Vertex Count**:
  - `depth` starts at `3` and recurses down `3 → 2 → 1 → 0` (**4 recursion levels**, branching factor `3` with `120°` azimuthal separation + `29°` twist and `28°/36°` outward tilt).
  - Total branches per tree: $\sum_{k=0}^{3} 3^k = 1 + 3 + 9 + 27 = \mathbf{40}$ closed 3-sided tapered prism branches (`18` feedback vertices each = `720` verts).
  - Leaf clusters at `depth == 0`: $3^3 = \mathbf{27}$ closed 4-triangle leaf tetrahedra (`12` feedback vertices each = `324` verts).
  - **Total per tree**: $720 + 324 = \mathbf{1{,}044}$ vertices × `7` trees = **7,308 vertices total** (zero simple placeholder trees remain).

### ④ Surface of Revolution via Manual $R_y(\theta)$ Matrix (+2 pts)
- **Location**: [`Courtyard.cpp`](src/Courtyard.cpp) — `drawWaterTower()` & `drawWaterTowerCompound(float cx, float cz)`, deployed symmetrically in fenced enclosures with open gates at `(±22.5, -44.7)` in the rear service lawn.
- **Rotation Computation**: Evaluates an 11-ring curved reservoir profile $(r_i, y_i)$ across `kSlices = 12` angular steps ($\theta_j = \frac{2\pi j}{12}$) explicitly via:

$$\begin{bmatrix} x_{i,j} \\ y_{i,j} \\ z_{i,j} \end{bmatrix} = R_y(\theta_j)\begin{bmatrix} r_i \\ y_i \\ 0 \end{bmatrix} = \begin{bmatrix} r_i \cos\theta_j \\ y_i \\ -r_i \sin\theta_j \end{bmatrix}$$

  with strict outward CCW quad winding and alternating sky-blue (`kTankBlue`) / crisp-white (`kBarrierWhite`) checkered tank segments above a 4-leg truss support frame, ladder, riser pipe, and ringed maintenance catwalk.

---

## 10. Controls, Check Metrics, Attribution & AI Disclosure

### Keyboard Controls (`Keys`)

| Key | Function |
|---|---|
| City defaults (`W A S D Q E`, `F1` help, `F3` perf stats, `F8` reset, `F12` screenshot) | Built-in CityLab navigation and diagnostics; all structures in Phase 1 are static and enterable by walking |

### Automated Check & Lint Verification Summary
- **`py tools\citylab.py check team24`**: **`result: PASS (0 failed, 0 warnings)`**
  - `folder size`: `1.0 MB in 28 files (limit 15 MB)`
  - `fast enough`: `draw() 0.00 ms on average, 0.00 ms at most`
  - `vertex budget`: `95 592 of 100 000 vertices per frame`
  - `stays inside the plot`: `every vertex is inside 80 x 100 m, up to 40 m`
  - `textures / colliders`: `4 of 16 textures, 279 colliders`
  - `the gate is open`: `a visitor can walk in through the 10 m gate`
  - `OpenGL usage`: `balanced glBegin/glEnd, push/pop and display lists`
- **`py tools\citylab.py lint team24`**: **`ok    18 source files, 1.0 MB, no rule broken`**

### Team Contribution, External Sources & AI Disclosure
- **Team Members**:
  - **Ali Mohammadi (`AliMhM20`, `40331044`)** & **Mehrad Mahdavi (`mehrabear`, `40224056`)**: Collaborated jointly on architectural layout planning, plot geometry design across Perimeter, Watchtowers, Gatehouses, Administration/Visitation Building, 3-Story Cellblock, Exercise Yard, Prisoner Corridors, and Phase 1 mathematical verification & documentation.
- **External Assets / Licences (`Sources and licences`)**: None — zero external images, 3D models (`OBJ`/`FBX`), or third-party assets were imported. All geometry and `RGBA` textures (mowed grass texture and 3 dynamic block-font signage textures) are generated procedurally in C++ inside `teams/team24/src/`.
- **AI Tool Usage Disclosure**: An AI coding assistant (Antigravity / Gemini) was used to help draft, refactor, verify matrix calculations, and optimize C++/OpenGL fixed-function code and `Pillow` annotation scripts for the diagrams under our review and testing.
