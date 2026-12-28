#include <stdint.h>
#include <math.h>

#if !defined(__SOFT_FP__) && defined(__ARM_FP)
  #warning "FPU is not initialized, but the project is compiling for an FPU. Please initialize the FPU before use."
#endif

#define DMA_BUFFER_SIZE     64
#define FIR_TAP_NUM         8

/* 8-Tap Low-Pass FIR Filter Coefficients (Normalized) */
static const float fir_coeffs[FIR_TAP_NUM] = {
    0.05f, 0.10f, 0.15f, 0.20f, 0.20f, 0.15f, 0.10f, 0.05f
};

static float dma_adc_buffer[DMA_BUFFER_SIZE];
static float filtered_output[DMA_BUFFER_SIZE];
static volatile float signal_rms = 0.0f;

/* Simulates a Timer-Triggered ADC DMA Block Transfer (Signal + High-Freq Noise) */
static void simulate_dma_adc_capture(float *buf, uint32_t len, uint32_t frame_idx) {
    for (uint32_t i = 0; i < len; i++) {
        float t = (float)(frame_idx * len + i) * 0.05f;
        float clean_signal = sinf(t);
        float hf_noise = 0.35f * sinf(9.0f * t);
        buf[i] = clean_signal + hf_noise;
    }
}

/* Real-Time FIR Filter + RMS Energy Calculation */
static void process_dsp_block(const float *in, float *out, uint32_t len) {
    float sum_sq = 0.0f;

    for (uint32_t n = 0; n < len; n++) {
        float acc = 0.0f;
        for (uint32_t k = 0; k < FIR_TAP_NUM; k++) {
            if (n >= k) {
                acc += fir_coeffs[k] * in[n - k];
            }
        }
        out[n] = acc;
        sum_sq += acc * acc;
    }
    signal_rms = sqrtf(sum_sq / (float)len);
}

int main(void) {
    uint32_t frame_counter = 0;

    while (1) {
        /* 1. Acquire block via Timer + DMA */
        simulate_dma_adc_capture(dma_adc_buffer, DMA_BUFFER_SIZE, frame_counter++);

        /* 2. Execute real-time FIR low-pass filter & RMS computation */
        process_dsp_block(dma_adc_buffer, filtered_output, DMA_BUFFER_SIZE);
    }
}
