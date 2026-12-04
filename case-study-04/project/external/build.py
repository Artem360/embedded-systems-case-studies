"""Build the Case Study 4 firmware with Arm GNU Toolchain (no IDE required)."""
import argparse
from pathlib import Path
import subprocess

ROOT = Path(__file__).resolve().parent
SOURCES = [
    "BlowerSpeedCtrl.c",
    "BlowerTest.c",
    "CanRx.c",
    "main.c",
    "ExternalCan.c",
    "FanControl.c",
    "Dave/Generated/DAVE.c",
    "Dave/Generated/ADC_MEASUREMENT/adc_measurement.c",
    "Dave/Generated/ADC_MEASUREMENT/adc_measurement_conf.c",
    "Dave/Generated/ANALOG_IO/analog_io.c",
    "Dave/Generated/ANALOG_IO/analog_io_conf.c",
    "Dave/Generated/CAN_NODE/can_node.c",
    "Dave/Generated/CAN_NODE/can_node_conf.c",
    "Dave/Generated/CLOCK_XMC1/clock_xmc1.c",
    "Dave/Generated/CLOCK_XMC1/clock_xmc1_conf.c",
    "Dave/Generated/CMSIS_RTOS/cmsis_rtos.c",
    "Dave/Generated/CMSIS_RTOS/cmsis_rtos_conf.c",
    "Dave/Generated/CMSIS_RTOS/FREERTOS/Source/cmsis_os1.c",
    "Dave/Generated/CMSIS_RTOS/FREERTOS/Source/cmsis_os2.c",
    "Dave/Generated/CMSIS_RTOS/FREERTOS/Source/os_systick.c",
    "Dave/Generated/CPU_CTRL_XMC1/cpu_ctrl_xmc1.c",
    "Dave/Generated/CPU_CTRL_XMC1/cpu_ctrl_xmc1_conf.c",
    "Dave/Generated/DIGITAL_IO/digital_io.c",
    "Dave/Generated/DIGITAL_IO/digital_io_conf.c",
    "Dave/Generated/FREERTOS/croutine.c",
    "Dave/Generated/FREERTOS/event_groups.c",
    "Dave/Generated/FREERTOS/freertos.c",
    "Dave/Generated/FREERTOS/heap.c",
    "Dave/Generated/FREERTOS/list.c",
    "Dave/Generated/FREERTOS/mpu_wrappers.c",
    "Dave/Generated/FREERTOS/queue.c",
    "Dave/Generated/FREERTOS/stream_buffer.c",
    "Dave/Generated/FREERTOS/tasks.c",
    "Dave/Generated/FREERTOS/timers.c",
    "Dave/Generated/FREERTOS/portable/GCC/port.c",
    "Dave/Generated/GLOBAL_ADC/global_adc.c",
    "Dave/Generated/GLOBAL_ADC/global_adc_conf.c",
    "Dave/Generated/GLOBAL_CAN/global_can.c",
    "Dave/Generated/GLOBAL_CAN/global_can_conf.c",
    "Dave/Generated/GLOBAL_CCU4/global_ccu4.c",
    "Dave/Generated/GLOBAL_CCU4/global_ccu4_conf.c",
    "Dave/Generated/INTERRUPT/interrupt.c",
    "Dave/Generated/INTERRUPT/interrupt_conf.c",
    "Dave/Generated/TIMER/timer.c",
    "Dave/Generated/TIMER/timer_conf.c",
    "Libraries/Newlib/syscalls.c",
    "Libraries/XMCLib/src/xmc1_eru.c",
    "Libraries/XMCLib/src/xmc1_flash.c",
    "Libraries/XMCLib/src/xmc1_gpio.c",
    "Libraries/XMCLib/src/xmc1_rtc.c",
    "Libraries/XMCLib/src/xmc1_scu.c",
    "Libraries/XMCLib/src/xmc_acmp.c",
    "Libraries/XMCLib/src/xmc_bccu.c",
    "Libraries/XMCLib/src/xmc_can.c",
    "Libraries/XMCLib/src/xmc_ccu4.c",
    "Libraries/XMCLib/src/xmc_ccu8.c",
    "Libraries/XMCLib/src/xmc_common.c",
    "Libraries/XMCLib/src/xmc_eru.c",
    "Libraries/XMCLib/src/xmc_gpio.c",
    "Libraries/XMCLib/src/xmc_i2c.c",
    "Libraries/XMCLib/src/xmc_i2s.c",
    "Libraries/XMCLib/src/xmc_ledts.c",
    "Libraries/XMCLib/src/xmc_math.c",
    "Libraries/XMCLib/src/xmc_pau.c",
    "Libraries/XMCLib/src/xmc_posif.c",
    "Libraries/XMCLib/src/xmc_prng.c",
    "Libraries/XMCLib/src/xmc_rtc.c",
    "Libraries/XMCLib/src/xmc_spi.c",
    "Libraries/XMCLib/src/xmc_uart.c",
    "Libraries/XMCLib/src/xmc_usic.c",
    "Libraries/XMCLib/src/xmc_vadc.c",
    "Libraries/XMCLib/src/xmc_wdt.c",
    "Startup/system_XMC1400.c",
    "Startup/startup_XMC1400.S"
]
INCLUDES = [
    "Libraries/XMCLib/inc",
    "Libraries/CMSIS/Include",
    "Libraries/CMSIS/Infineon/XMC1400_series/Include",
    ".",
    "Dave/Generated",
    "Libraries",
]
TARGET = ["-mcpu=cortex-m0", "-mthumb"]

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--toolchain-bin", type=Path, help="directory with arm-none-eabi executables (defaults to PATH)")
    parser.add_argument("--output", type=Path, default=ROOT / "build", help="build output directory")
    args = parser.parse_args()
    output = args.output.resolve()
    output.mkdir(parents=True, exist_ok=True)

    def call(tool, flags):
        name = f"arm-none-eabi-{tool}"
        binary = str(args.toolchain_bin.resolve() / name) if args.toolchain_bin else name
        subprocess.run([binary, *map(str, flags)], cwd=ROOT, check=True)

    objects = []
    for source in SOURCES:
        obj = output / Path(source).with_suffix(".o")
        obj.parent.mkdir(parents=True, exist_ok=True)
        flags = [*TARGET, "-DXMC1404_Q064x0200", "-g", "-gdwarf-2", "-Wall"]
        flags.extend("-I" + folder for folder in INCLUDES)
        if source.endswith(".c"):
            flags += ["-std=gnu99", "-O0", "-ffunction-sections", "-fdata-sections"]
        else:
            flags += ["-x", "assembler-with-cpp"]
        call("gcc", [*flags, "-c", source, "-o", obj])
        objects.append(obj)

    elf = output / "HVAC_BCM_Key4_External.elf"
    call("gcc", [*TARGET, "-T", "linker_script.ld", "-nostartfiles", "-Wl,--gc-sections",
                 "--specs=nano.specs", "--specs=nosys.specs", "-o", elf, *objects, "-lm"])
    call("objcopy", ["-O", "ihex", elf, output / "HVAC_BCM_Key4_External.hex"])
    call("size", [elf])

if __name__ == "__main__":
    main()
