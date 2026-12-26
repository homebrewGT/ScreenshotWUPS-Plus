#pragma once
#include <atomic>
#include <string>
#include <cstdint>

namespace RuntimeOptions {
enum : uint32_t { FromFile=0, On=1, Off=2 };
inline std::atomic<uint32_t> logMode{FromFile};
// Set at application start, then read only until both workers have joined.
inline uint64_t titleId=0;
inline std::string game;
inline void identify(uint64_t id, const std::string &name) {
    titleId=id;
    game=name.empty() ? "unknown" : name;
    for (auto &c:game) if (c<=' ' || c=='=') c='_';
}
inline std::atomic<uint32_t> warmMode{FromFile}, warmDelay{0};
inline unsigned validDelay(unsigned seconds) {
    return seconds==15 || seconds==30 || seconds==45 || seconds==60 || seconds==90 ? seconds : 0;
}
inline unsigned delayFor(bool configured, unsigned seconds) {
    const auto mode=warmMode.load(), choice=validDelay(warmDelay.load());
    if (mode==Off || (mode!=On && !configured)) return 0;
    return choice ? choice : seconds;
}
inline std::atomic<bool> fileLogging{false};
inline void setMode(uint32_t mode) { logMode.store(mode<=Off ? mode : FromFile); }
inline bool logging() {
    const auto mode=logMode.load();
    return mode==On || (mode==FromFile && fileLogging.load());
}

// One writer on the swap hook. Ignore isolated stalls. Use the shorter
// success duration only after two consecutive slow frame intervals.
struct Cadence {
    uint32_t last=0;
    bool seen=false, previousSlow=false;
    std::atomic<bool> slow{false};
    void reset() {
        seen=previousSlow=false;
        slow.store(false);
    }
    void sample(uint32_t now) {
        const bool longGap=seen && now-last>=200;
        const bool compact=longGap && previousSlow;
        if (compact!=slow.load(std::memory_order_relaxed))
            slow.store(compact,std::memory_order_relaxed);
        previousSlow=longGap;
        last=now;
        seen=true;
    }
    float successSeconds() const { return slow.load(std::memory_order_relaxed) ? 0.5f : 2.0f; }
};
inline Cadence cadence;
}
