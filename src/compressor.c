// Copyright (C) 2025 Robert Amstadt
// SPDX-License-Identifier: GPL-3.0-only

#include <lv2/core/lv2.h>
#include <math.h>
#include <stdint.h>
#include <stdlib.h>

#define DB_CO(g) ((g) > -90.0f ? powf(10.0f, (g) * 0.05f) : 0.0f)
#define CO_DB(v) (20.0f * log10f(v))

enum {
    COMP_IN_LEFT = 0,
    COMP_IN_RIGHT = 1,
    COMP_OUT_LEFT = 2,
    COMP_OUT_RIGHT = 3,
    COMP_THRESHOLD = 4,
    COMP_RATIO = 5,
    COMP_ATTACK = 6,
    COMP_RELEASE = 7,
    COMP_INPUT_GAIN = 8,
    COMP_OUTPUT_GAIN = 9,
    COMP_GR = 10
};

typedef struct {
    // Port buffers
    const float* input_left;
    const float* input_right;
    float* output_left;
    float* output_right;
    const float* threshold;
    const float* ratio;
    const float* attack;
    const float* release;
    const float* input_gain;
    const float* output_gain;
    float* gain_reduction;

    // Internal state
    float env;           // Envelope follower
    float gain;          // Current gain reduction
    double rate;         // Sample rate
} Compressor;

static LV2_Handle
instantiate(const LV2_Descriptor*     descriptor,
           double                     rate,
           const char*               bundle_path,
           const LV2_Feature* const* features)
{
    Compressor* comp = (Compressor*)calloc(1, sizeof(Compressor));
    comp->rate = rate;
    comp->env = 0.0f;
    comp->gain = 1.0f;
    return (LV2_Handle)comp;
}

static void
connect_port(LV2_Handle instance,
            uint32_t   port,
            void*      data)
{
    Compressor* comp = (Compressor*)instance;

    switch (port) {
    case COMP_IN_LEFT:
        comp->input_left = (const float*)data;
        break;
    case COMP_IN_RIGHT:
        comp->input_right = (const float*)data;
        break;
    case COMP_OUT_LEFT:
        comp->output_left = (float*)data;
        break;
    case COMP_OUT_RIGHT:
        comp->output_right = (float*)data;
        break;
    case COMP_THRESHOLD:
        comp->threshold = (const float*)data;
        break;
    case COMP_RATIO:
        comp->ratio = (const float*)data;
        break;
    case COMP_ATTACK:
        comp->attack = (const float*)data;
        break;
    case COMP_RELEASE:
        comp->release = (const float*)data;
        break;
    case COMP_INPUT_GAIN:
        comp->input_gain = (const float*)data;
        break;
    case COMP_OUTPUT_GAIN:
        comp->output_gain = (const float*)data;
        break;
    case COMP_GR:
        comp->gain_reduction = (float*)data;
        break;
    }
}

static void
activate(LV2_Handle instance)
{
    Compressor* comp = (Compressor*)instance;
    comp->env = 0.0f;
    comp->gain = 1.0f;
}

static void
run(LV2_Handle instance, uint32_t n_samples)
{
    Compressor* comp = (Compressor*)instance;

    const float* const input_l = comp->input_left;
    const float* const input_r = comp->input_right;
    float* const output_l = comp->output_left;
    float* const output_r = comp->output_right;

    const float threshold = *(comp->threshold);
    const float ratio = *(comp->ratio);
    const float attack_ms = *(comp->attack);
    const float release_ms = *(comp->release);
    const float input_gain_db = *(comp->input_gain);
    const float output_gain_db = *(comp->output_gain);

    const float input_gain = DB_CO(input_gain_db);
    const float output_gain = DB_CO(output_gain_db);
    const float attack_coef = expf(-1.0f / (comp->rate * attack_ms * 0.001f));
    const float release_coef = expf(-1.0f / (comp->rate * release_ms * 0.001f));

    float env = comp->env;
    float gain = comp->gain;

    for (uint32_t pos = 0; pos < n_samples; pos++) {
        // Apply input gain
        const float in_l = input_l[pos] * input_gain;
        const float in_r = input_r[pos] * input_gain;

        // Calculate envelope (peak detection)
        const float rect_l = fabsf(in_l);
        const float rect_r = fabsf(in_r);
        const float rect_max = rect_l > rect_r ? rect_l : rect_r;

        // Envelope follower
        if (rect_max > env) {
            env = rect_max + attack_coef * (env - rect_max);
        } else {
            env = rect_max + release_coef * (env - rect_max);
        }

        // Convert to dB
        const float env_db = CO_DB(env);

        // Compute gain reduction
        float gain_db = 0.0f;
        if (env_db > threshold) {
            gain_db = threshold + (env_db - threshold) / ratio - env_db;
        }

        // Smooth gain changes
        const float gain_target = DB_CO(gain_db);
        if (gain_target < gain) {
            gain = gain_target + attack_coef * (gain - gain_target);
        } else {
            gain = gain_target + release_coef * (gain - gain_target);
        }

        // Apply gain reduction and output gain
        output_l[pos] = in_l * gain * output_gain;
        output_r[pos] = in_r * gain * output_gain;
    }

    // Store state
    comp->env = env;
    comp->gain = gain;

    // Update gain reduction meter
    *(comp->gain_reduction) = -CO_DB(gain);
}

static void
cleanup(LV2_Handle instance)
{
    free(instance);
}

static const void*
extension_data(const char* uri)
{
    return NULL;
}

static const LV2_Descriptor descriptor = {
    "http://looperlative.com/plugins/stereo_compressor",
    instantiate,
    connect_port,
    activate,
    run,
    NULL,  // deactivate
    cleanup,
    extension_data
};

LV2_SYMBOL_EXPORT
const LV2_Descriptor*
lv2_descriptor(uint32_t index)
{
    return index == 0 ? &descriptor : NULL;
}
