# Tendon-driven robot hand

A 3D printed robot hand with five fingers pulled by fishing-line tendons and driven by micro servos in the forearm. I designed and printed the original hand and got it working.

## The original build

| Printed hand | Working, with servos in the forearm |
|---|---|
| ![Printed hand](images/hand-printed.jpg) | ![Working hand](images/hand.jpg) |

## The redesign

The original design files were lost, so the CAD here is a **redesign made afterwards**, based on photos of the original. It is not the original file, and **it has not been printed or tested yet**.

| Open | Grip |
|---|---|
| ![Redesign render](images/render-front.png) | ![Grip pose render](images/render-grip.png) |

- 5 fingers: 3 joints each, 2 on the thumb
- Flexor and extensor tendon channels in every segment
- Forearm shell with cradles for five 9 g micro servos

## Files

| Path | Contents |
|---|---|
| `cad/hand-assembly.step` | Full assembly, opens in SolidWorks and other CAD tools |
| `cad/stl/` | Printable parts |
| `cad/source/` | Parametric sources (Partdown) |
| `firmware/hand_control/` | Arduino code: open, fist, point, count, single finger |

## Parts to print

| File | Quantity |
|---|---|
| `palm.stl`, `forearm.stl` | 1 each |
| Finger segments and tips | One of each entry in the table below |

Finger segments, from the palm outwards:

| Finger | First | Middle | Tip |
|---|---|---|---|
| Index | segment_34mm | segment_26mm | tip_21mm |
| Middle | segment_38mm | segment_28mm | tip_22mm |
| Ring | segment_35mm | segment_26mm | tip_21mm |
| Little | segment_28mm | segment_22mm | tip_19mm |
| Thumb | segment_30mm | | tip_26mm |

## Assembly notes

- Joint pins: 1.75 mm filament cut to length
- Palm to forearm: two M3 screws through the forearm end wall into the palm
- Each servo horn pulls the front line to close the finger and the back line to open it

## Before you build

Print one finger first and check the fit of the joints and the line channels. The servo cradles are sized for a common 9 g servo without its mounting tabs, so check yours. Have someone qualified check the design before use.

## Code

The Arduino sketch was written afterwards for this redesign. Upload it, open the Serial Monitor at 115200 baud and send `o`, `f`, `p`, `c` or `s <finger> <percent>`.

## Wiring used by the sketch
| Finger | Thumb | Index | Middle | Ring | Little |
|---|---|---|---|---|---|
| Arduino pin | 3 | 5 | 6 | 9 | 10 |

Power the servos from a separate 5 V supply and connect its ground to the Arduino.

---

**Aws Gharaibeh** · Mechatronics engineering student · [All my projects](https://github.com/awsalgharaibeh) · [LinkedIn](https://www.linkedin.com/in/aws-gharaibeh-ba1755332/) · [Email](mailto:awsalgharaibeh@gmail.com)
