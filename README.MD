# Allexos
## A Custom, Bare-Metal Real-Time Operating System for Cortex-M
![allexos](images/allexos.jpeg)

## 1. Overview
   Allexos is a preemptive, priority-based Real-Time Operating System (RTOS) with FPU support, developed from scratch without any library dependencies.
   While currently ported for the STM32F4 (Cortex-M4F), the architecture is designed for the broader ARM Cortex-M family (M3/M4/M7), relying on standard core features common across the architecture.
   The project follows a "Bare-Metal" philosophy:
* The Kernel: Written in pure C and Assembly without external dependencies (No HAL, No Standard Library), focusing on absolute determinism, memory safety, and minimal footprint.
## 2. Key Features

### Kernel Core
* Preemptive Scheduler: 5 priority levels (Idle, Low, Medium, High, and Critical). Tasks with equal priority use Round-Robin time-slicing (active tasks are re-queued at the tail of the ready list after yield/slice logic).
* Timebase: Uses the standard periodic SysTick timer available on all Cortex-M cores for maximum portability.
* Determinism: Critical scheduling and IPC operations are O(1). Non-critical operations have O(n) linked list traversal algorithms and are bounded by the maximum number of tasks (N = 128).
* Synchronization:
  * Mutexes: Implements Priority Inheritance to prevent unbounded priority inversion.
  * Semaphores: Binary and Counting support with "Direct Handover" for immediate task waking.
  * Message Queues: Efficient data delivery between tasks.
* Memory Safety:
  * Dynamic task allocation is done only during boot/initialization.
  * Zero Runtime Allocation: All primitives uses static allocation only. Eliminates heap fragmentation risks; all operations use static allocations for RTOS primitives.
  * CCM Support: Optimized to use Core Coupled Memory for critical TCBs and Stacks on chips that have fast memory.
  * Memory Model: Generic flat memory model compatible with M3/M4. Does not currently implement specific maintenance operations for Cortex-M7 L1 Cache.
  * API Flexibility: Explicit control over memory placement via allexos_add_fast_task (CCM) or allexos_add_task (Standard RAM).
### Extensibility
* Vendor Agnostic Design: Board-specific configurations are isolated within allexos_config.h and the BSP layer, keeping the core kernel logic fully decoupled from vendor hardware. By relying exclusively on standard Cortex-M architectural features (SysTick and PendSV), the kernel maintains compatibility with virtually any Cortex-M microcontroller (ST, NXP, TI, Microchip).
* BSP Layer: Board Support Package handles peripherals (clock initialization, chip-specific memory map), making it easy to port to TivaC, Kinetis, or LPC.
* Freestanding: Implements its own minimal kstdlib (custom itoa, string tools) to avoid Newlib bloat.
* Configurable: Includes a configuration file to make usage easy and customizable. If the board is supported, the user needs to modify only 2 files to run: the Config file and the Makefile.
## 3. Performance & Metrics (System Facts)
Metrics collected on **STM32F407 Discovery @ 168MHz** without using compiler optimizations.

| Metric | Measured Value | Notes |
| :--- | :--- | :--- |
| **Context Switch** | **3.5 µs** | Verified via Oscilloscope (Lazy FPU Stacking active). |
| **Kernel Flash** | **~10.5 KB** | Includes Vector Table, Scheduler, IPC & BSP. |
| **Kernel Static RAM** | **~264 Bytes** | Baseline RAM usage before task creation. |
| **System Jitter** | **< 10 µs** | Verified via High-Fidelity Audio/Wave Generator output stability. |

## 4. Architecture & Design
The system is architected to be Vendor Agnostic, ensuring that the core kernel logic works across different silicon manufacturers (ST, NXP, TI), while being natively optimized for the Cortex-M architecture.
![Architecture](images/arch.png)


* Cortex-M Native: The Scheduler interacts directly with PendSV and SysTick for maximum performance on ARMv7-M, bypassing heavy abstraction layers.
* Vendor Agnostic Core: The scheduler logic (kernel/) creates a uniform environment regardless of the underlying silicon vendor.
>For a deep dive into internal algorithms (Intrusive Lists, Lazy Stacking), read docs/architecture.md (To be uploaded).

## 5. The Demo: Audio/Wave Generator & Telemetry
### Video: [Youtube video Demo](https://youtu.be/6LOgN8lRNYQ)
To validate the RTOS under heavy load, a demanding real-time application was developed: A Wave Generator With Full Stack Telemetry.
This application leverages the kernel hooks where it tracks context switches, system ticks, memory usage, and task data, sending this data to a companion Android App. 

### High-Fidelity Wave Generator Engine
* 96kHz Sample Rate: Waveforms (Sine, Square, Triangle, and Sawtooth) generated via software calculations and LUT, outputted via DMA Double-Buffering.
* Zero-Copy Pipeline: The CPU computes buffers only when signaled by the DMA interrupt and RTOS Semaphore synchronization, handing CPU time over to other tasks otherwise.
* **Interactive HMI:** Features interrupt-driven Potentiometers (Frequency/Amplitude) and Buttons (Waveform Select, Coarse/Fine Mode). Real-time parameters are visualized on a Character Display.
* **Thread-Safe State:** System configuration (frequency, wave type) is stored in a shared struct protected by a **Mutex**. This ensures atomic updates between the Input Task (Writer) and the Generator/Display Tasks (Readers), preventing data inconsistency.

![Audio Pipeline](images/gen.png)

### Full-Stack Telemetry & Control
  Beyond the kernel, the project features a complete monitoring loop involving STM32 -> ESP8266 -> Android.

![Telemetry](images/tele.png)

* Custom Protocol: A lightweight, manually serialized JSON protocol (Zero-Alloc) transmits CPU Load, Memory Stats, and Task Data.
* Native Android App: A Jetpack Compose app renders data on a custom Canvas.
  The "Remote Stress Injection"
  A closed-loop control feature to prove scheduler robustness:
1. User taps "Enable Stress" on Android.
2. RTOS activates a low-priority "Stress Task" (Math calculations, No Yield).
3. Result: CPU Load hits 100%, but Wave Generator remains stable. This visually proves the Preemptive Scheduler is working correctly.
## 6. Project Structure
```
/
├── kernel/          # Core RTOS Logic (Scheduler w/ Inline ASM, IPC, Memory) - Vendor Agnostic
├── port/            # Port Layer (NVIC Setup & Architecture specific definitions)
├── bsp/             # Board Support (Startup, Clock Init, Linker Script)
├── tasks/           # Demo Application (Audio/Wave Generator Engine, Telemetry, Stress Task)
├── driver/          # Hardware Drivers (Timer, GPIO, UART, etc)
├── config/          # allexos_config.h & allexos_api.h(System Configuration & System API)
├── tools/           # Android Companion App Source Code
├── docs/            # Technical documentation (to be included)
├── main.c           # Entry point & Task Creation
└── makefile         # Build System
```
>Note: driver/ and tasks/ are application only folders, not necessary to run the kernel only

## 7. Roadmap & Future Improvements

The project is currently in **v1.0**. 
Future development aims to introduce architectural enhancements for stricter isolation and broader hardware support:

* **API Abstraction Layer (v2):** Implementation of a unified API to strictly decouple User Tasks from direct Kernel symbol access.
* **Architecture Separation:** Moving inline assembly (PendSV and SysTick) from `scheduler.c` to a dedicated `arch/` directory to facilitate porting to other architectures, making allexos fully hardware agnostic thru BSP.
* **Tickless Idle:** Support for dynamic SysTick suppression to improve power efficiency in battery-powered applications.

## 8. Getting Started

### System Requirements


Ensure you have the following tools installed and accessible in your system PATH before proceeding.

* **Toolchain:** [Arm GNU Toolchain](https://developer.arm.com/downloads/-/arm-gnu-toolchain-downloads)

* **Build System:** GNU Make

* **Windows Users:** This project is designed to run in a Unix-like environment. I recommend using [MSYS2](https://www.msys2.org/) (specifically the MinGW 64-bit terminal) to run make.

* **Flash Tool:** [STM32CubeProgrammer](https://www.st.com/en/development-tools/stm32cubeprog.html)

### Hardware support

* **STM32F4 Discovery (STM32F407G-DISC1):** The default target for the demo application.

* **STM32F401 NUCLEO-64:** BSP is available in the source.

### Dependencies

  * The **RTOS Kernel** is freestanding and does not require external libraries.
  * The **Audio/Wave Generator Demo** uses [libopencm3](https://github.com/libopencm3/libopencm3). The default repository configuration assumes the usage of this library, if you want to use the Kernel only, skip the Lib open configuration and set OS_USES_LIB_OPEN_CM3 to zero in the allexos_config.h file.

### Build & Flash Instructions

Follow these steps to compile and flash the project:

1. **Clone the Repository**


2. **Setup libopencm3 (For Demo App)**

If running the demo, you must initialize and build the library first:

Clone or download libopencm3.

Open your terminal inside the libopencm3 folder.

Run make to build the library binaries, the project will not compile if the library itself is not built.

3. **Configure Paths**

Open the Makefile in the root of this project and update the following variables to match your local setup:

**LIBOPENCM3_DIR:** Path to the built libopencm3 folder.

**PROGRAMMER_CLI:** Path to your STM32_Programmer_CLI executable.

Example: C:/Users/Name/STM32_Programmer_CLI.exe

4. System Configuration

Verify allexos_config.h to customize system parameters or leave the defaults to run the standard demo.

5.  **Compile:**
    ```bash
    make
    ```
6.  **Compile And Flash:**
    ```bash
    make flash
    ```

   Author: Allex Franc
