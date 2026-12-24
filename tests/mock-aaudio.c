/*
 * Host-only mock. Sequences of AAudio results are supplied via MOCK_OPEN,
 * MOCK_START, MOCK_READ and MOCK_WRITE. The token "stop" delivers SIGTERM
 * during the operation and then returns an error like an interrupted stream.
 */
#include <aaudio/AAudio.h>
#include <assert.h>
#include <signal.h>
#include <stdlib.h>
#include <string.h>

struct AAudioStreamBuilder { int32_t channels; };
struct AAudioStream { int32_t channels; int open; };
static AAudioStreamBuilder mock_builder;
static AAudioStream mock_stream;
static int32_t total_written;

static aaudio_result_t next_result(const char *name, const char **rest, int32_t fallback) {
    if (!*rest) {
        const char *env = getenv(name);
        *rest = env ? env : "";
    }
    if (**rest == '\0') return fallback;
    const char *token = *rest;
    const char *end = strchr(token, ',');
    *rest = end ? end + 1 : token + strlen(token);
    if (strncmp(token, "stop", 4) == 0) {
        raise(SIGTERM);
        return AAUDIO_ERROR_INTERNAL;
    }
    return (aaudio_result_t)strtol(token, NULL, 10);
}

static void verify_written(void) {
    assert(!mock_stream.open);
    const char *expected = getenv("MOCK_EXPECT_WRITTEN");
    if (expected) assert(total_written == atoi(expected));
}

aaudio_result_t AAudio_createStreamBuilder(AAudioStreamBuilder **builder) {
    *builder = &mock_builder;
    mock_builder.channels = 1;
    return AAUDIO_OK;
}
aaudio_result_t AAudioStreamBuilder_delete(AAudioStreamBuilder *builder) {
    (void)builder;
    return AAUDIO_OK;
}
#define NOOP_SETTER(name) \
    void name(AAudioStreamBuilder *builder, int32_t value) { (void)builder; (void)value; }
NOOP_SETTER(AAudioStreamBuilder_setDirection)
NOOP_SETTER(AAudioStreamBuilder_setSampleRate)
NOOP_SETTER(AAudioStreamBuilder_setFormat)
NOOP_SETTER(AAudioStreamBuilder_setPerformanceMode)
NOOP_SETTER(AAudioStreamBuilder_setUsage)
NOOP_SETTER(AAudioStreamBuilder_setContentType)
NOOP_SETTER(AAudioStreamBuilder_setInputPreset)
void AAudioStreamBuilder_setChannelCount(AAudioStreamBuilder *builder, int32_t value) {
    builder->channels = value;
}

aaudio_result_t AAudioStreamBuilder_openStream(AAudioStreamBuilder *builder, AAudioStream **stream) {
    static const char *rest;
    static int registered;
    aaudio_result_t result = next_result("MOCK_OPEN", &rest, AAUDIO_OK);
    if (!registered) {
        assert(atexit(verify_written) == 0);
        registered = 1;
    }
    assert(!mock_stream.open);
    *stream = NULL;
    if (result == AAUDIO_OK) {
        mock_stream.channels = builder->channels;
        mock_stream.open = 1;
        *stream = &mock_stream;
    }
    return result;
}
int32_t AAudioStream_getFramesPerBurst(AAudioStream *stream) { (void)stream; return 120; }
int32_t AAudioStream_getBufferCapacityInFrames(AAudioStream *stream) { (void)stream; return 2400; }
int32_t AAudioStream_setBufferSizeInFrames(AAudioStream *stream, int32_t frames) { (void)stream; return frames; }
aaudio_result_t AAudioStream_requestStart(AAudioStream *stream) {
    static const char *rest;
    assert(stream->open);
    return next_result("MOCK_START", &rest, AAUDIO_OK);
}
aaudio_result_t AAudioStream_requestStop(AAudioStream *stream) { assert(stream->open); return AAUDIO_OK; }
aaudio_result_t AAudioStream_requestPause(AAudioStream *stream) { assert(stream->open); return AAUDIO_OK; }
aaudio_result_t AAudioStream_requestFlush(AAudioStream *stream) { assert(stream->open); return AAUDIO_OK; }
aaudio_result_t AAudioStream_close(AAudioStream *stream) {
    assert(stream->open);
    stream->open = 0;
    return AAUDIO_OK;
}
aaudio_result_t AAudioStream_read(AAudioStream *stream, void *buffer, int32_t frames, int64_t timeout) {
    static const char *rest;
    (void)timeout;
    assert(stream->open);
    aaudio_result_t result = next_result("MOCK_READ", &rest, AAUDIO_ERROR_INTERNAL);
    assert(result <= frames);
    if (result > 0) memset(buffer, 0x5a, (size_t)result * stream->channels * sizeof(int16_t));
    return result;
}
aaudio_result_t AAudioStream_write(AAudioStream *stream, const void *buffer, int32_t frames, int64_t timeout) {
    static const char *rest;
    (void)buffer;
    (void)timeout;
    assert(stream->open);
    aaudio_result_t result = next_result("MOCK_WRITE", &rest, frames);
    assert(result <= frames);
    if (result > 0) total_written += result;
    return result;
}
const char *AAudio_convertResultToText(aaudio_result_t result) {
    (void)result;
    return "mock AAudio error";
}

/* The production permission retry must not invoke Termux on the test host. */
int system(const char *command) { (void)command; return -1; }
