# Case Study 4: CAN Message Queue, ADC Sampling, and Fan Control

This XMC1400 project uses a CAN receive interrupt and a FreeRTOS message queue to deliver blower commands to a control task. A separate low-priority task samples the on-board potentiometer.

- [Progress journal (Word)](report/HVAC_BCM_Case_Study_4_Progress_EN.docx): loopback and ADC results, Tinkercad simulation, circuit assembly, and external stand observations.
- [Loopback project](project/loopback/): original internal CAN test version, with queue and ADC experiments.
- [External stand project](project/external/): physical CAN receive path and a fan-control output on P1.2. Internal test traffic is disabled in this version.

## Build the firmware

Install Python 3 and Arm GNU Toolchain for `arm-none-eabi`. Add the toolchain's `bin` directory to PATH or pass it with `--toolchain-bin`. From the repository root:

```sh
python case-study-04/project/loopback/build.py
python case-study-04/project/external/build.py
```

Each script targets the XMC1404-Q064x0200 with `-O0` and creates an ELF and Intel HEX under its own `build/` directory. It does not flash the board. The command-line builds use the generated DAVE sources and GCC FreeRTOS port. The private DAVE model, configuration caches and debugger files are not included.

## External stand status

The journal records external CAN reception and software duty requests, but the fan did not run during that session. The published external source applies the startup order identified in the journal: DAVE initialization, external CAN setup, then fan GPIO initialization. This prevents DAVE from overriding P1.2 after the fan GPIO is configured. A successful hardware retest of this change is not documented.

See the [third-party notices](project/external/THIRD_PARTY.md) for bundled libraries.

Both project variants were built successfully on Windows using Arm GNU Toolchain 13.3.Rel1. This was a build check, not a bench retest.
