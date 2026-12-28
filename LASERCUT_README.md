# SolarDry — 3 mm Cast Acrylic Laser-Cut Enclosure Kit (`R2000 DXF`)

**CAD File:** [`SolarDry_LaserCut_3mm_Acrylic.dxf`](./SolarDry_LaserCut_3mm_Acrylic.dxf) *(Units: Millimeters `mm`, AutoCAD `R2000`)*  
**Preview Sheet:** [`SolarDry_LaserCut_Layout_Preview.png`](./SolarDry_LaserCut_Layout_Preview.png)  
**Target Material:** `3.0 mm` Cast Acrylic Sheet (minimum sheet envelope: **`692 × 496 mm`**; fits cleanly on a standard `700 × 500 mm` or `900 × 600 mm` CO₂ laser bed).

---

## 1. Layers & Laser Cutting Setup
| Layer Name | DXF Color | Operation | Notes |
|---|---|---|---|
| `CUT` | Red (`#FF0000`, ACI `1`) | Vector Through-Cut | Closed polylines & circles only (zero duplicate/overlapping lines). |
| `ENGRAVE` | Blue (`#0000FF`, ACI `5`) | Light Vector Etch / Score | Part IDs (`A1`–`D3`), solar locator guide on `B1`, and outer sheet boundary (disable sheet boundary cut!). |

---

## 2. Engineering & Kerf Assumptions
1. **Material Thickness:** `3.0 mm` cast acrylic (remember cast acrylic varies by `±0.2 mm`; tab/slot depth is `3.0 mm` so joints sit flush).
2. **Laser Kerf Compensation:** Assumes **`0.12 mm` total kerf adjustment per mating feature (`±0.06 mm` per cut edge)**, matching standard `0.1–0.2 mm` CO₂ laser kerf:
   - Structural tabs are drawn **`+0.12 mm` wider** than nominal.
   - Mating slots/notches are drawn **`-0.12 mm` narrower** than nominal so joints press-fit snugly without wobbling before gluing.
3. **3D-to-2D Adaptations:**
   - The 3D-printed raised internal ledges were converted into **through-wall rectangular tabs (`16 × 3 mm`)** locking `C1` directly into `A4` and `A5`.
   - The 3D-printed snap lip on the lid was converted into a **2-piece laminated lid (`B1` + `B2`)**, allowing the lid to lift off easily to load agarbatti sticks while self-centering inside the `210 × 170 mm` chamber.
   - The `B4` solar panel locator collar glues cleanly onto `B1` using the engraved alignment rectangle.
   - **Floor Solar Absorber:** Line the inside face of `A1` with matte black chart paper (or black acrylic paint) so light entering through `B3` warms the chamber.

---

## 3. Parts List (15 Pieces Total)

| Label | Qty | Outer Dimensions (mm) | Description |
|---|---:|---|---|
| **`A1`** | 1 | `216 × 176` | Bottom Floor Plate with perimeter edge notches for all 4 walls |
| **`A2`** | 1 | `216 × 96` | Front Wall with `3×` intake slots (`42 × 4 mm`) + `DHT11` notch (`20 × 16 mm`) |
| **`A3`** | 1 | `216 × 96` | Back Wall (interlocking bottom tabs + corner notches) |
| **`A4`** | 1 | `176 × 96` | Left Wall with `2×` rack through-slots (`16 × 3 mm`) |
| **`A5`** | 1 | `176 × 96` | Right Wall with `Ø36 mm` fan bore (`4× M3` at `32 mm` pitch), `13 × 20 mm` SPST slot, `12 × 8 mm` wire slot, `2×` rack slots |
| **`B1`** | 1 | `220 × 180` | Top Lid Outer Plate with `164 × 106 mm` window cutout + `Ø8 mm` solar wire hole |
| **`B2`** | 1 | `209.4 × 169.4` | Lid Inner Alignment Ring (`164 × 106 mm` inner window; glues beneath `B1`) |
| **`B3`** | 1 | `176 × 118` | Clear Acrylic Window Pane (glues over `B1`'s `164 × 106 mm` opening) |
| **`B4`** | 1 | `80 × 55` | Solar Panel Locator Collar (`72.4 × 48.4 mm` inner cutout; glues onto `B1` back shelf) |
| **`C1`** | 1 | `215.6 × 126` | Internal Rack Platform with `4×` side tabs + convection airflow cutout + comb slots |
| **`C2`, `C3`** | 2 | `126 × 18` | Slotted Agarbatti Comb Ribs (`6×` stick notches per rib) |
| **`D1`** | 1 | `120 × 42` | Compact Packer Base Plate |
| **`D2`, `D3`** | 2 | `120 × 28` | Compact Packer Side Walls with `24 mm` center tie/rubber-band notch |

---

## 4. Recommended Adhesive & Safety
* **Best Adhesives for Cast Acrylic:**
  * **Solvent Cement (Fastest & Strongest):** **IPS Weld-On 3** or **Weld-On 4** (water-thin capillary cement; wicked into dry-fitted joints with a needle applicator bottle) or **Weld-On 16** (thick gel, fills tiny gaps).
  * **Alternative:** **UV-Cure Acrylic Adhesive** (cures in seconds under a UV flashlight; cleaner for beginners).
  * *(Avoid standard cyanoacrylate/superglue on clear windows—it fogs acrylic white!)*
* **Ventilation Warning:** Apply solvent cement **sparingly** using a needle applicator in a **well-ventilated area** (or near an exhaust hood) and wear nitrile gloves.

---

## 5. Step-by-Step Assembly Instructions

> **Golden Rule:** Dry-fit the entire box first (with masking tape holding corners) **before** applying any cement! Peel protective film off inner/glued faces right before bonding.

### Step 1 — Assemble the Internal Stick Rack (`C1`, `C2`, `C3`)
1. Insert the **2 bottom tabs** of **`C2`** and **`C3`** into the matching rectangular slots on **`C1`** (`X = 28 mm` and `X = 178.6 mm`).
2. Wick a drop of acrylic cement into the 4 joints and hold square (`90°`) for 30 seconds. Set aside.

### Step 2 — Assemble the Main Chamber Walls (`A1`, `A2`, `A3`, `A4`, `A5`)
1. Glue matte black chart paper onto the top face of **`A1`** (keep the outer `3 mm` perimeter notches clear so tabs seat fully).
2. Stand **Front Wall `A2`** onto the front edge of **`A1`** (align its 5 bottom tabs into `A1`'s front notches) and **Back Wall `A3`** onto `A1`'s back edge.
3. Slide the **Rack Platform `C1`** tabs into the `2×` through-slots of **Left Wall `A4`** and **Right Wall `A5`** (`Z = 27–30 mm`) *before* closing the box!
4. Lock **Left Wall `A4`** and **Right Wall `A5`** into place:
   - Their `3×` bottom tabs drop into `A1`'s left/right edge notches.
   - Their `3×` front and `3×` back vertical tabs snap into the vertical corner notches of **`A2`** and **`A3`**.
   - At the same time, ensure **`C1`**'s 4 tabs remain seated through both `A4` and `A5`.
5. Hold the assembled box square with painter's tape/corner clamps, then wick Weld-On 3/4 cleanly along every finger-joint seam.

### Step 3 — Assemble the Removable Top Lid (`B1`, `B2`, `B3`, `B4`)
1. Center **`B2`** (inner alignment ring) under **`B1`** so both `164 × 106 mm` window openings align flush, then bond **`B2`** to the underside of **`B1`**. *(This creates a `3 mm` drop-in lip that keeps the lid centered on the box without gluing the lid shut.)*
2. Center **`B3`** (clear window pane) on top of **`B1`** covering the `164 × 106 mm` opening (`6 mm` overlap on all 4 sides) and bond around the perimeter.
3. Align **`B4`** (solar panel collar) onto the engraved rectangle at the back-top of **`B1`** (centered over the `Ø8 mm` wire hole) and bond cleanly.

### Step 4 — Assemble the Compact Packer (`D1`, `D2`, `D3`)
1. Push the `2×` bottom tabs of **`D2`** and **`D3`** into the matching edge notches on **`D1`** (`PACK_SLOTS` at `X = 16–36` and `84–104 mm`) and bond.
2. Bond the assembled packer cleanly onto the outside left wall (`A4`) or keep it as a detachable side tray.

### Step 5 — Clamping, Drying & Edge Finishing
* **Clamping & Cure Time:** Use painter's/masking tape or light spring clamps—do **not** over-tighten clamps or you'll squeeze solvent out and weaken the weld. Handle gently after **10–15 minutes**; wait **2–4 hours** (24 hours for full structural strength) before mounting heavy components.
* **Edge Finishing:** Lightly wet-sand any laser-frosted edges with **400 → 800 → 1200 grit** wet sandpaper. *(Only flame-polish **cast** acrylic edges briefly with a propane/butane torch if needed—**never** flame-polish after applying solvent cement, as stress-crazing/cracking will occur!)*
