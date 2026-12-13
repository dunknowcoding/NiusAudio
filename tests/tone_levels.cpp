#include <cassert>
#include <climits>

#include "../src/core/NiusAudioMath.h"

int main() {
    uint16_t mean = 111, peak = 222;
    size_t calls = 0;
    auto oneWindow = [&](int16_t *samples, size_t n) -> size_t {
        const int16_t sample = (calls++ == 0) ? INT16_MIN : 1200;
        for (size_t i = 0; i < n; ++i) {
            samples[i] = sample;
        }
        return n;
    };
    assert(niusAudioCaptureToneLevels(oneWindow, &mean, &peak));
    assert(calls == 4 && mean == 9092 && peak == 32768);

    calls = 0;
    auto noData = [&](int16_t *, size_t) -> size_t { ++calls; return 0; };
    assert(!niusAudioCaptureToneLevels(noData, &mean, &peak));
    assert(calls == 1 && mean == 9092 && peak == 32768);

    calls = 0;
    auto partial = [&](int16_t *samples, size_t n) -> size_t {
        const size_t count = (++calls == 2) ? 3 : n;
        for (size_t i = 0; i < count; ++i) {
            samples[i] = 0;
        }
        return count;
    };
    assert(!niusAudioCaptureToneLevels(partial, &mean, &peak));
    assert(calls == 2 && mean == 9092 && peak == 32768);

    auto silence = [](int16_t *samples, size_t n) -> size_t {
        for (size_t i = 0; i < n; ++i) {
            samples[i] = 0;
        }
        return n;
    };
    assert(niusAudioCaptureToneLevels(silence, &mean, &peak));
    assert(mean == 0 && peak == 0);
}
