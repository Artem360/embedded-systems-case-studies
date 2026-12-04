# Case Study 1: HVAC Blower Control

The firmware receives a blower speed command over CAN and indicates the selected speed using LEDs on the Infineon XMC1400 Boot Kit.

- [Work journal (Word)](report/HVAC_BCM_Work_Journal_EN.docx): implementation and test evidence.
- [Project files](project/): application source, DAVE-generated C sources, startup files, CMSIS and XMC libraries, original DAVE project descriptors, and a standalone build script.

## Build the firmware

Install Python 3 and the Arm GNU Toolchain for the `arm-none-eabi` target. Add the toolchain's `bin` directory to PATH or pass it explicitly with `--toolchain-bin`. From the repository root:

```sh
python case-study-01/project/build.py
```

The script compiles for the XMC1404-Q064x0200 and writes `HVAC_BCM_Key1.elf` and `HVAC_BCM_Key1.hex` to `project/build/`. Use `--output` to choose another directory.

The checked-in generated sources are enough for this command-line build. The private DAVE model, workspace caches, and existing build outputs are not included. Editing the APP configuration or regenerating the DAVE sources requires the original DAVE project model. Building does not flash the board.

A clean build was verified on Windows with Arm GNU Toolchain 13.3.Rel1. No hardware run is implied by this build check.

## Third-party code

Vendor files retain their original copyright and licence notices. See [Third-party notices](project/THIRD_PARTY.md).
