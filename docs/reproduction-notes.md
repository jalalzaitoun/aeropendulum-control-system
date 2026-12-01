# Reproduction and review notes

This draft preserves original source files and distinguishes simulation from hardware evidence. The following items require author review before public release or reproduction:

- The archived transition-test sketch refers to `time_45` without an active declaration found in the supplied sketch. It also retains a 30-degree setpoint; the mechanism for switching to 45 degrees is not established by this file. Locate the exact firmware revision used in the recorded transition test, or clearly identify the archive as incomplete.
- The original PID gains differ slightly between the report and the two archived sketches. Verify the parameters against the actual recorded runs; do not silently reconcile them.
- The SMC script uses `Xr = 15` in a model containing `sin(x(1))`. Confirm reference-angle units and consistency with the physical system before interpreting results.
- Review the augmented state-space reference input in `finalylqr.m` before reporting tracking results. The archived script sets `Bcl = Bi + Br`; verify that the reference and plant-input channels match the intended equations.
- The Arduino firmware contains a blocking serial-start wait. Confirm startup behavior and verify motor-off/failsafe handling, encoder scaling and voltage compatibility, ESC calibration, timing and output constraints before use.
- MATLAB and Arduino code were inspected statically only, not compiled or executed. Videos and plots do not constitute independent verification of every controller.
- Original report includes personal acknowledgments. Obtain permission and check privacy before public distribution. Verify thesis, code-template and library attribution, and any university or supervisor publication requirements. Review video frames for personal information.
- The original video archives and MRAC photographs remain with the author; this repository uses compressed video copies and does not include the MRAC photographs.

- Hardware correction: the author confirms A2212 1500 KV, 30 A ESC and 12 V DC motor supply. The original report lists 1000 KV; it is retained unchanged. The encoder photo identifies OPKON PRI 50AR8, 1024 P/R, push-pull, and the author confirms operation at 5 V with A/B channels. Exact supply topology and wiring remain unverified.
