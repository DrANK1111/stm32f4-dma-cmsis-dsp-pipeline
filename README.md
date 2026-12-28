# Real-Time Sensor Acquisition & Digital Filtering Pipeline (STM32F4)

A deterministic, bare-metal embedded digital signal processing (DSP) pipeline engineered for the **STM32F411CEU6 (ARM Cortex-M4F)**. Built in **STM32CubeIDE**, this project demonstrates block-based DMA buffer ingestion, real-time Finite Impulse Response (FIR) low-pass filtering, and Root-Mean-Square (RMS) signal energy estimation without OS scheduling jitter.

---

## Key Engineering Features
* **Deterministic Block Processing (`DMA_BUFFER_SIZE = 64`):** Processes contiguous sample frames cleanly, mirroring hardware timer-triggered ADC + DMA circular buffer architectures.
* **8-Tap Normalized FIR Low-Pass Filter:** Attenuates high-frequency sensor and switching noise while preserving underlying low-frequency physical signals.
* **Real-Time RMS Energy Computation:** Computes frame-level signal energy (`sqrtf(sum_sq / N)`) for condition monitoring, vibration thresholding, and biomedical/industrial analytics.
* **Cortex-M4F Hardware Ready:** Structured for single-precision floating-point (`float32_t`) execution and seamless drop-in migration to ARM's `arm_fir_f32` CMSIS-DSP intrinsics.
* **SWD Step-Debugging & Memory Inspection:** Configured for real-time watch-expression profiling via ST-Link V2 in STM32CubeIDE.

---

## Signal Processing Pipeline

```text
+-----------------------+      Block Capture      +-------------------------+

|  Noisy Input Signal   | ----------------------> |   DMA Acquisition Buf   |
|  sin(t) + 0.35*sin(9t)|    (64-Sample Frame)    |   dma_adc_buffer[64]    |
+-----------------------+                         +-------------------------+
                                                               |
                                                               v
+-----------------------+      Frame Energy       +-------------------------+

|  RMS Energy Metric    | <---------------------- |  8-Tap FIR Low-Pass     |
|  signal_rms (float)   |    filtered_output[64]  |  Filter Convolution     |
+-----------------------+                         +-------------------------+
```

---

## Target Hardware & Debug Wiring

* **MCU:** STMicroelectronics **STM32F411CEU6** (WeAct Studio Black Pill — 100 MHz ARM Cortex-M4F, 512 KB Flash, 128 KB SRAM)
* **Debugger:** Waveshare **ST-Link V2** (SWD Interface)

| ST-Link V2 Pin | STM32F411 Black Pill Pin | Function |
| :--- | :--- | :--- |
| **3.3V** | `3V3` | 3.3V Target Power (Do not connect USB simultaneously) |
| **GND** | `GND` | Common Ground |
| **SWDIO** | `SWDIO` | Serial Wire Debug Data I/O |
| **SWCLK** | `SWCLK` | Serial Wire Debug Clock |

---

## Build & Debug Instructions

### Prerequisites
* **IDE:** STM32CubeIDE 2.2.0+ (ARM GCC Toolchain)
* **Hardware:** STM32F411CEU6 Board + ST-Link V2 Debugger

### Steps
1. Clone this repository:
   ```bash
   git clone https://github.com
   ```
2. Open **STM32CubeIDE**, go to **File > Open Projects from File System...**, and select the cloned `stm32f4-dma-cmsis-dsp-pipeline` directory.
3. Click the **Build (Hammer)** icon to compile (`0 errors`).
4. Connect your ST-Link V2, click **Debug (Bug icon)**, and add `dma_adc_buffer`, `filtered_output`, and `signal_rms` to the **Live Expressions** panel to inspect real-time filtering.

---

## Roadmap
- [x] Bare-metal STM32F411CEUx project structure & memory configuration
- [x] Block-based 8-tap FIR low-pass filter & RMS energy pipeline
- [ ] Hardware TIM2 + ADC1 DMA circular buffer integration on physical Black Pill
- [ ] ARM CMSIS-DSP (`arm_fir_f32` & `arm_rms_f32`) cycle-count benchmarking via DWT counter
- [ ] PulseView GPIO toggle timing verification (< 50 µs frame latency target)

---
## Author
**Dr. Nalini Anand (Ph.D., ECE)** — *Embedded Systems & Firmware Consultant (STM32, ESP32, FreeRTOS, Edge DSP)*
