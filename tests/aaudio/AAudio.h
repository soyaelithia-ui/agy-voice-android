/* Minimal host-only AAudio declarations used by the two production shims. */
#ifndef TEST_AAUDIO_H
#define TEST_AAUDIO_H
#include <stdint.h>

typedef int32_t aaudio_result_t;
typedef struct AAudioStream AAudioStream;
typedef struct AAudioStreamBuilder AAudioStreamBuilder;

enum {
    AAUDIO_OK = 0,
    AAUDIO_ERROR_DISCONNECTED = -899,
    AAUDIO_ERROR_TIMEOUT = -885,
    AAUDIO_ERROR_INTERNAL = -896,
    AAUDIO_DIRECTION_INPUT = 1,
    AAUDIO_DIRECTION_OUTPUT = 0,
    AAUDIO_FORMAT_PCM_I16 = 1,
    AAUDIO_PERFORMANCE_MODE_LOW_LATENCY = 12,
    AAUDIO_USAGE_MEDIA = 1,
    AAUDIO_CONTENT_TYPE_SPEECH = 1,
    AAUDIO_INPUT_PRESET_VOICE_COMMUNICATION = 7,
    AAUDIO_INPUT_PRESET_VOICE_RECOGNITION = 6
};

aaudio_result_t AAudio_createStreamBuilder(AAudioStreamBuilder **builder);
aaudio_result_t AAudioStreamBuilder_delete(AAudioStreamBuilder *builder);
void AAudioStreamBuilder_setDirection(AAudioStreamBuilder *builder, int32_t value);
void AAudioStreamBuilder_setSampleRate(AAudioStreamBuilder *builder, int32_t value);
void AAudioStreamBuilder_setChannelCount(AAudioStreamBuilder *builder, int32_t value);
void AAudioStreamBuilder_setFormat(AAudioStreamBuilder *builder, int32_t value);
void AAudioStreamBuilder_setPerformanceMode(AAudioStreamBuilder *builder, int32_t value);
void AAudioStreamBuilder_setUsage(AAudioStreamBuilder *builder, int32_t value);
void AAudioStreamBuilder_setContentType(AAudioStreamBuilder *builder, int32_t value);
void AAudioStreamBuilder_setInputPreset(AAudioStreamBuilder *builder, int32_t value);
aaudio_result_t AAudioStreamBuilder_openStream(AAudioStreamBuilder *builder, AAudioStream **stream);
int32_t AAudioStream_getFramesPerBurst(AAudioStream *stream);
int32_t AAudioStream_getBufferCapacityInFrames(AAudioStream *stream);
int32_t AAudioStream_setBufferSizeInFrames(AAudioStream *stream, int32_t frames);
aaudio_result_t AAudioStream_requestStart(AAudioStream *stream);
aaudio_result_t AAudioStream_requestStop(AAudioStream *stream);
aaudio_result_t AAudioStream_requestPause(AAudioStream *stream);
aaudio_result_t AAudioStream_requestFlush(AAudioStream *stream);
aaudio_result_t AAudioStream_close(AAudioStream *stream);
aaudio_result_t AAudioStream_read(AAudioStream *stream, void *buffer, int32_t frames, int64_t timeout);
aaudio_result_t AAudioStream_write(AAudioStream *stream, const void *buffer, int32_t frames, int64_t timeout);
const char *AAudio_convertResultToText(aaudio_result_t result);

#endif
