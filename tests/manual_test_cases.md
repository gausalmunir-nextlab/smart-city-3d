# Manual Test Cases — Smart City 3D Simulation

Build: `cmake -S . -B build -G Ninja && cmake --build build`, run `build/SmartCity3D.exe`.

"Automated" means the check was run with the command-line test options (`--log`, `--keys`, `--screenshot`)
during development; "Manual" rows must be checked by a person at the keyboard.

| ID | Test | Steps | Expected result | How checked | Result |
|---|---|---|---|---|---|
| TC-01 | Launch application | Run the executable | 1280×800 window "Smart City 3D Simulation" opens, city visible, no errors | Automated (screenshot) | Pass |
| TC-02 | Render city | Look at the isometric view | Roads, intersection, 14 buildings, park, trees, street lights, signals, cars visible | Automated (screenshot 01) | Pass |
| TC-03 | Camera movement | Hold W/A/S/D, Q/E, arrows, PgUp/PgDn; drag the mouse | Camera moves/rotates smoothly; cannot go below y = 1.5 or beyond ±100 | Manual | |
| TC-04 | Camera presets | Press 1, 2, 3 | Front, top and isometric views; HUD camera mode updates | Automated (`--keys "2@…"`, screenshots 03/04) | Pass |
| TC-05 | Vehicle movement | Watch for 30 s | 10 cars follow their lanes, some turn right; cars leaving the city reappear at the far side | Automated (`--log`) | Pass |
| TC-06 | Wheel animation | Watch a moving car close up; then a stopped car | Wheels spin while moving, stop when the car stops | Automated (`--log`: wheel angle constant while speed = 0) | Pass |
| TC-07 | Red signal | Watch an approach while its light is red | Cars stop with the front bumper on the stop line; following cars queue 6.5 units apart | Automated (`--log`: stops at ±12.3, queue at ±18.8, ±25.3) | Pass |
| TC-08 | Green signal | Wait for the light to turn green | Queued cars accelerate and cross | Automated (`--log`) | Pass |
| TC-09 | Yellow signal | Watch the change green → yellow | Far cars stop; cars too close to stop continue through | Automated: 80 s `--log` run — far cars stopped, no car crossed on red; `--keys "t@2.7"` — car 1.8 units from the line kept going on yellow | Pass |
| TC-10 | Day mode | Press M | Blue sky, bright sunlight, lamps off | Automated (screenshot 01) | Pass |
| TC-11 | Night mode | Press N | Sky fades to dark with stars in ~2 s, windows and lamps light up, headlight beams | Automated (screenshots 02/05) | Pass |
| TC-12 | Pause | Press P | Cars, wheels, signal countdown and fountain stop; camera still moves | Automated (`--pause --log`) | Pass |
| TC-13 | Resume | Press P again | Everything continues from where it stopped | Manual | |
| TC-14 | Reset | Press R | Cars back at start positions, speed ×1.00, NS GREEN 10 s, day mode, initial camera, RUNNING | Automated (`--keys "r@5"`) | Pass |
| TC-15 | HUD | Look at the HUD; press H twice | Status, environment, camera, vehicle count, signal states + countdown, controls; H hides/shows | Automated (screenshots) | Pass |
| TC-16 | Window resize | Resize / maximise the window | Image is not stretched; HUD stays in the corners | Manual | |
| TC-17 | Manual signal | Press T repeatedly; press Y | T: GREEN → YELLOW → other GREEN; Y: countdown freezes (MANUAL) | Automated (`--keys "t@2,t@3.5,y@7"`) | Pass |
| TC-18 | Speed control | Press ] and [ | Speed multiplier changes in 0.25 steps (0.25–3.0) | Automated (`--keys "]@7"`) | Pass |
| TC-19 | No conflicting greens | Run 40 s with `--log` | Shutdown line reports "Conflicting green phases detected: no" | Automated | Pass |
| TC-20 | Invalid input | Press random keys | Ignored, no crash | Manual | |

## Reproducing the automated checks

```bash
cd build
./SmartCity3D.exe --log --exit-after 40                       # TC-05..09, TC-19
./SmartCity3D.exe --log --pause --seconds 6 --screenshot p.bmp # TC-12
./SmartCity3D.exe --log --keys "t@2,t@3.5,r@5,n@6.5,2@6.5,y@7,]@7,p@9" --exit-after 11   # TC-04, 11, 14, 17, 18
./SmartCity3D.exe --view 2 --night --seconds 15 --screenshot night_top.bmp
```
