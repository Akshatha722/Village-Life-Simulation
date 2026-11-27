# Project Progress: Village Life - A Day and Night Simulation

## Project Overview
* **Title**: Village Life: A Day and Night Simulation
* **Language**: C++17
* **Graphics API**: OpenGL with FreeGLUT
* **Platform**: Windows 10/11 (MSVC & CMake)
* **Resolution**: 1280 x 720 (Orthographic 2D Projection)

---

## Phase Checklist & Milestones

### Phase 1: Project Setup & Graphics Window
- [x] C++17 modular project structure.
- [x] CMake configuration (`CMakeLists.txt`) with MSVC toolchain support.
- [x] Zero-dependency native Win32 FreeGLUT backend (`glut_win32.cpp`) for robust execution without external DLL dependencies.
- [x] OpenGL 4.6 compatibility context with double-buffering, smooth shading, and alpha blending.
- [x] Window lifecycle management, 60 FPS animation timer, and clean ESC key exit handling.

---

### Phase 2: Natural Environment & Architecture

#### Feature 1: Natural Village Landscape (Completed)
- [x] **Smooth Blue Sky Gradient**: Multi-stop sky gradient from deep azure zenith to horizon haze.
- [x] **Distant Mountain Ranges**: Layered mountain peaks with sunlit faces, shaded slopes, and ridge highlight lines.
- [x] **Lush Green Foothills**: Rolling green foothill contours bridging the mountains and fields.
- [x] **Agricultural Fields (*Khet*)**:
  - Lush green paddy crop plots with furrow lines.
  - Golden-green wheat/mustard plots with striation patterns.
  - Freshly cultivated tilled earth plot.
  - Earthen field boundaries (*medh* bunds).
- [x] **Village Ground**: Undulating meadow and earthy rural ground planes.
- [x] **Winding Dirt Road**: Natural perspective-broadening earthen path with darker borders and wheel/foot trails.
- [x] **Meandering River & Sandy Banks**:
  - Gradient blue/cyan flowing water with shoreline sandbanks.
  - Water surface ripples.
- [x] **Village Footbridge**:
  - Arched rustic wooden bridge crossing the river.
  - Heavy timber support pillars standing in the water with contact shadows.
  - Detailed bridge deck planks and wooden guard railings with vertical posts.

#### Feature 2: Village Flora, Houses & Fences (Completed)
- [x] **Traditional Indian Village Cottages**:
  - Terracotta red/burnt orange clay tiled roofs (*khaprail*) with ridge caps and detailed tile fluting.
  - Adobe/mud plaster walls with red oxide plinth base.
  - Front verandahs (*aangan* / *oatla*) with carved wooden support pillars.
  - Double paneled teak wood front doors with brass handles.
  - Wooden framed windows with traditional vertical iron/wood safety grills and open shutters.
  - Rooftop clay chimneys.
  - Arranged naturally along the road with perspective scaling (House 1 foreground, House 2 & 4 midground/river, House 3 near fields).
- [x] **Sacred Tulsi Vrindavan**:
  - Stepped terracotta altar pedestal with central lamp niche (*diyasthana*), lush basil foliage, and purple flower spikes in front of House 1.
- [x] **Majestic Banyan Tree (*Bargad*)**:
  - Thick gnarled trunk with textured bark, strong spreading lateral branches.
  - Hanging aerial prop roots (*jata*) cascading to the ground.
  - Multi-tiered dense leaf canopy with layered light/shade highlights.
- [x] **Neem Trees (*Azadirachta indica*)**:
  - Upright textured trunks with feathery fine-leaf canopy clumps near fields and cottages.
- [x] **Coconut Palms (*Nariyal*)**:
  - Tall curved ringed trunks with clusters of coconuts beneath the crown.
  - Radiating arched palm fronds with detailed leaflet comb texture along the riverbank and bridge.
- [x] **Fences and Flower Beds**:
  - Rustic wooden picket fences enclosing cottage courtyards.
  - Lush flowering shrub beds with marigold orange, hibiscus red, and jasmine yellow blooms.

#### Feature 3: Celestial Bodies & Sky Cycle (Pending)
- [ ] Moving sun with radial glowing corona.
- [ ] Moving moon with soft lunar glow.
- [ ] Twinkling star field with sine-modulated alpha scintillation.
- [ ] Drifting layered clouds.

#### Feature 5: Diurnal Cycle & Lighting Automation (Pending)
- [ ] Morning, Afternoon, Evening, and Night color interpolation.
- [ ] Automatic streetlight illumination at night/dusk.
- [ ] Interior house window lights turning ON at night.

#### Feature 6: Animations & Interactive Controls (Pending)
- [ ] Flapping birds flying across the sky.
- [ ] Chimney smoke wavering upwards.
- [ ] Interactive controls: Start, Pause, Reset, Phase jump (Morning, Afternoon, Evening, Night).
