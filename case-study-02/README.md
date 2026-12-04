# Case Study 2: Interrupt-driven HVAC Blower Control

This XMC1400 firmware receives blower commands through a CAN interrupt, drives the PWM and LED indicators, and uses a periodic 200 ms test transmitter in test mode.

- [Progress journal (Word)](report/HVAC_BCM_Case_Study_2_Progress_EN.docx): implementation, measurements, and test evidence.
- [Project files](project/): original firmware and DAVE descriptors, generated C sources, startup files, CMSIS and XMC libraries, and a standalone build script.

## Build the firmware

Install Python 3 and Arm GNU Toolchain for `arm-none-eabi`. Add the toolchain's `bin` directory to PATH or pass it with `--toolchain-bin`. From the repository root:

```sh
python case-study-02/project/build.py
python case-study-02/project/build.py --mode production --output case-study-02/project/build/production
```

The default build uses test mode and `-O2`, as in the original Debug configuration. Use `--optimization 0` for `-O0`. The script writes `HVAC_BCM_Key2.elf` and `HVAC_BCM_Key2.hex`. It does not flash the board.

Clean builds were verified on Windows with Arm GNU Toolchain 13.3.Rel1: test mode at O0 and O2, and production mode at O2. At O2 the vendor library emits warnings for fixed ROM addresses; the builds still finish. This check did not run the firmware on the board.

The checked-in generated sources support a command-line build without the private DAVE model. Editing DAVE APP settings or regenerating the sources requires the original model. See [Third-party notices](project/THIRD_PARTY.md) for bundled dependencies.
