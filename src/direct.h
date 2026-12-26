#pragma once
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <string>

namespace Discord {
struct Endpoint {
    std::string path;
    bool log = false;
    bool forward = false;
    bool reuse = true;
    bool jpegUploads = true;
    bool early = true;
    bool warmup = true;
    unsigned warmupSeconds = 30;
    int gap = 500;
    bool load(FILE *config);
};

enum Failure { File = -1, Seed = -2, Trust = -3, DNS = -4, Connect = -5,
               TLS = -6, Send = -7, Response = -8, Config = -9, Queue = -10 };
struct Metrics {
    int64_t seed=0, dns=0, roots=0, tcp=0, tls=0, send=0, response=0;
    int64_t seedStart=0, seedOpen=0, seedRead=0, seedPrepare=0, seedSeek=0;
    int64_t seedWrite=0, seedFlush=0, seedClose=0;
    int64_t bodyBegin=0, bodyEnd=0;
    long bytes=0;
    bool reused=false, kept=false, stale=false;
    uintptr_t stackTop=0;
    unsigned stackSample=0;
};
struct Session;
struct PairConnection {
    Session *saved = nullptr;
    PairConnection() = default;
    PairConnection(const PairConnection &) = delete;
    PairConnection &operator=(const PairConnection &) = delete;
    ~PairConnection();
    void clear();
};
int upload(const Endpoint &endpoint, FILE *image, const char *extension, bool tv,
           const std::atomic<bool> &stop, int64_t (*clockMs)(), const char *seedFile,
           PairConnection *pair=nullptr, bool first=false, Metrics *metrics=nullptr,
           const char *memory=nullptr, long memorySize=0);
}
