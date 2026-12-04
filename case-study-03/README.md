# Case Study 3: RTOS Scheduling for HVAC Blower Control

This XMC1400 project uses CMSIS-RTOS and FreeRTOS to schedule two blower tasks. The source snapshot runs the controller and test transmitter as separate tasks with blocking delays. The report also documents earlier scheduling experiments, timing, and CPU-load observations.

- [Report (Word)](report/HVAC_BCM_Case_Study_3_Report_EN_With_Images.docx)
- [Project files](project/): original firmware and DAVE descriptors, generated C sources, startup files, CMSIS, FreeRTOS, and XMC libraries.

## Build the firmware

Install Python 3 and Arm GNU Toolchain for `arm-none-eabi`. Add the toolchain's `bin` directory to PATH or pass it with `--toolchain-bin`. From the repository root:

```sh
python case-study-03/project/build.py
```

The script compiles for the XMC1404-Q064x0200 with `-O0` and writes `HVAC_BCM_Key3.elf` and `HVAC_BCM_Key3.hex` to `project/build/`. It does not flash the board. The command-line build uses the GCC FreeRTOS port. Editing the APP settings or regenerating the DAVE sources requires the original project model, which is not included.

A clean build was verified on Windows with Arm GNU Toolchain 13.3.Rel1. This did not repeat the hardware measurements in the report. See the [third-party notices](project/THIRD_PARTY.md).
