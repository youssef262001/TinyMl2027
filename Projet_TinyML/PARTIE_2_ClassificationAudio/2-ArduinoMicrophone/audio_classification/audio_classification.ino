
/*
 * TinyML2027 - Audio Classification
 * Arduino Nano 33 BLE Sense (original)
 * Edge Impulse - Continuous audio inference
 * Output: JSON over USB Serial for Node-RED
 */

#define EIDSP_QUANTIZE_FILTERBANK 0
#define EI_CLASSIFIER_SLICES_PER_MODEL_WINDOW 4

#include <PDM.h>
#include <TinyML2027-Audio-KWS_inferencing.h>

// --------------------------------------------------
// Audio buffers
// --------------------------------------------------

typedef struct {
    signed short *buffers[2];
    unsigned char buf_select;
    unsigned char buf_ready;
    unsigned int buf_count;
    unsigned int n_samples;
} inference_t;

static inference_t inference;

static bool record_ready = false;
static signed short *sampleBuffer = nullptr;

static bool debug_nn = false;

static int print_results =
    -(EI_CLASSIFIER_SLICES_PER_MODEL_WINDOW);

// --------------------------------------------------
// Function declarations
// --------------------------------------------------

static bool microphone_inference_start(uint32_t n_samples);
static bool microphone_inference_record(void);
static void microphone_inference_end(void);

static void pdm_data_ready_inference_callback(void);

static int microphone_audio_signal_get_data(
    size_t offset,
    size_t length,
    float *out_ptr
);

// --------------------------------------------------
// Setup
// --------------------------------------------------

void setup()
{
    Serial.begin(115200);

    run_classifier_init();

    if (!microphone_inference_start(EI_CLASSIFIER_SLICE_SIZE)) {
        Serial.println(
            "{\"error\":\"Microphone initialization failed\"}"
        );

        while (1) {
            delay(1000);
        }
    }

    Serial.println("{\"status\":\"ready\"}");
}

// --------------------------------------------------
// Main inference loop
// --------------------------------------------------

void loop()
{
    if (!microphone_inference_record()) {
        Serial.println(
            "{\"error\":\"Audio recording failed\"}"
        );
        return;
    }

    signal_t signal;

    signal.total_length = EI_CLASSIFIER_SLICE_SIZE;
    signal.get_data = &microphone_audio_signal_get_data;

    ei_impulse_result_t result = {0};

    EI_IMPULSE_ERROR error = run_classifier_continuous(
        &signal,
        &result,
        debug_nn
    );

    if (error != EI_IMPULSE_OK) {
        Serial.print("{\"error\":\"Inference failed\",\"code\":");
        Serial.print((int)error);
        Serial.println("}");
        return;
    }

    // Wait for a complete continuous-inference window
    if (++print_results >= EI_CLASSIFIER_SLICES_PER_MODEL_WINDOW) {

        size_t best_index = 0;
        float best_score = 0.0f;

        // Find the class with the highest confidence
        for (size_t ix = 0; ix < EI_CLASSIFIER_LABEL_COUNT; ix++) {

            float score = result.classification[ix].value;

            if (score > best_score) {
                best_score = score;
                best_index = ix;
            }
        }

        // Send one JSON object per line to Node-RED
        Serial.print("{\"prediction\":\"");
        Serial.print(result.classification[best_index].label);
        Serial.print("\",\"confidence\":");
        Serial.print(best_score, 5);
        Serial.println("}");

        print_results = 0;
    }
}

// --------------------------------------------------
// PDM callback
// --------------------------------------------------

static void pdm_data_ready_inference_callback(void)
{
    int bytesAvailable = PDM.available();

    if (bytesAvailable <= 0) {
        return;
    }

    int bytesRead = PDM.read(
        (char *)&sampleBuffer[0],
        bytesAvailable
    );

    if (record_ready) {

        for (int i = 0; i < (bytesRead >> 1); i++) {

            inference.buffers[inference.buf_select]
                [inference.buf_count++] = sampleBuffer[i];

            if (inference.buf_count >= inference.n_samples) {

                inference.buf_select ^= 1;
                inference.buf_count = 0;
                inference.buf_ready = 1;
            }
        }
    }
}

// --------------------------------------------------
// Initialize microphone and audio buffers
// --------------------------------------------------

static bool microphone_inference_start(uint32_t n_samples)
{
    inference.buffers[0] =
        (signed short *)malloc(n_samples * sizeof(signed short));

    if (inference.buffers[0] == nullptr) {
        return false;
    }

    inference.buffers[1] =
        (signed short *)malloc(n_samples * sizeof(signed short));

    if (inference.buffers[1] == nullptr) {
        free(inference.buffers[0]);
        return false;
    }

    sampleBuffer =
        (signed short *)malloc(
            (n_samples >> 1) * sizeof(signed short)
        );

    if (sampleBuffer == nullptr) {
        free(inference.buffers[0]);
        free(inference.buffers[1]);
        return false;
    }

    inference.buf_select = 0;
    inference.buf_count = 0;
    inference.n_samples = n_samples;
    inference.buf_ready = 0;

    PDM.onReceive(&pdm_data_ready_inference_callback);

    PDM.setBufferSize(
        (n_samples >> 1) * sizeof(int16_t)
    );

    // Mono microphone at the model sampling frequency
    if (!PDM.begin(1, EI_CLASSIFIER_FREQUENCY)) {

        free(inference.buffers[0]);
        free(inference.buffers[1]);
        free(sampleBuffer);

        inference.buffers[0] = nullptr;
        inference.buffers[1] = nullptr;
        sampleBuffer = nullptr;

        return false;
    }

    PDM.setGain(127);

    record_ready = true;

    return true;
}

// --------------------------------------------------
// Wait for a complete audio slice
// --------------------------------------------------

static bool microphone_inference_record(void)
{
    if (inference.buf_ready == 1) {
        return false;
    }

    while (inference.buf_ready == 0) {
        delay(1);
    }

    inference.buf_ready = 0;

    return true;
}

// --------------------------------------------------
// Convert audio samples to float for Edge Impulse
// --------------------------------------------------

static int microphone_audio_signal_get_data(
    size_t offset,
    size_t length,
    float *out_ptr
)
{
    numpy::int16_to_float(
        &inference.buffers[inference.buf_select ^ 1][offset],
        out_ptr,
        length
    );

    return 0;
}

// --------------------------------------------------
// Stop microphone and release memory
// --------------------------------------------------

static void microphone_inference_end(void)
{
    PDM.end();

    free(inference.buffers[0]);
    free(inference.buffers[1]);
    free(sampleBuffer);
}

// --------------------------------------------------
// Check model sensor compatibility
// --------------------------------------------------

#if !defined(EI_CLASSIFIER_SENSOR) || \
    EI_CLASSIFIER_SENSOR != EI_CLASSIFIER_SENSOR_MICROPHONE

#error "Invalid model for current sensor."

#endif
