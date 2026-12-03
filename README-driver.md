# MQ-7 driver

This was implemented using an MJE172 and MJE182 pair to provide high side control. The pair (and MQ-7) are powered from the 5V pin on a Wemos D1 Mini (board ID to the best of my knowledge.) A plain text diagram of the circuit looks like:

```text
+5V Rail
                         │
              ┌──────────┴──────────┐
              │                     │
             [R3] 1 kΩ              │ (Emitter)
              │                  ┌──┴──┐
              ├──────────────────┤  B  │ Q2: MJE172 (PNP)
              │                  └──┬──┘
             [R2] 680 Ω             │ (Collector)
              │                     ├───► High-Side Output (to 75 Ω Load)
              │ (Collector)         │
           ┌──┴──┐                  │  (Optional: 1N4148 / 1N5819 flyback
Q1: MJE182 │  B  ├───[R1] 1.5 kΩ ◄──┼───  diode to GND if load is inductive)
   (NPN)   └──┬──┘                  │
              │ (Emitter)          [RL] 75 Ω (Test/Typical Load)
              │                     │
             GND                   GND
```

The reference to the 75 Ω Load is a test load consisting of 2 150 Ω resistors in parallel. I did not add the "flyback diode"