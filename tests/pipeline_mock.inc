#include "sd_warmup.h"
#include "discord.h"
#include "runtime_options.h"
#include "direct.h"
#include "frame_trace.h"
#include <algorithm>
#include <cassert>
#include <chrono>
#include <cstring>
#include <deque>
#include <fstream>
#include <mutex>
#include <thread>
#include <vector>

struct OSThread {};
struct OSMessage { void *message{}; unsigned args[3]{}; };
struct OSMessageQueue { std::mutex lock; std::deque<OSMessage> items; };
constexpr int OS_MESSAGE_FLAGS_NONE=0, OS_MESSAGE_FLAGS_BLOCKING=1;
constexpr int FS_IO_QUEUE_COMMAND_STOP=1, FS_IO_QUEUE_COMMAND_PROCESS_FS_COMMAND=2;
struct FSIOThreadData { OSMessageQueue queue; };
static std::atomic<int> reject{0};
bool OSSendMessage(OSMessageQueue *q,OSMessage *m,int flags){
    std::lock_guard guard(q->lock);
    if(!flags && reject.load()>0){--reject;return false;}
    q->items.push_back(*m);
    return true;
}
bool OSReceiveMessage(OSMessageQueue *q,OSMessage *m,int flags){
    for(;;){
        {
            std::lock_guard guard(q->lock);
            if(!q->items.empty()){ *m=q->items.front(); q->items.pop_front(); return true; }
        }
        if(!flags)return false;
        std::this_thread::yield();
    }
}
int64_t OSGetSystemTime(){
    using namespace std::chrono;
    return duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count();
}
#define OSTicksToMilliseconds(x) (x)
#define OSMillisecondsToTicks(x) (x)
void OSSleepTicks(int){std::this_thread::sleep_for(std::chrono::milliseconds(1));}
#define DEBUG_FUNCTION_LINE_ERR(...) assert(false)
struct NMColor {int a,b,c,d;};
static std::atomic<int> greens{0},reds{0},saveErrors{0},saved{0},released{0};
template<class... T> void NotificationModule_AddInfoNotificationEx(T...){++greens;}
void NotificationModule_AddErrorNotification(const char*){++reds;}
static std::string sent;
static bool netFail=false;
namespace Discord {
PairConnection::~PairConnection()=default;
void PairConnection::clear(){}
int upload(const Endpoint&,FILE *f,const char *ext,bool tv,const std::atomic<bool>&,
    int64_t(*)(),const char*,PairConnection*,bool,Metrics*,const char *data,long length){
    assert(!f && !strcmp(ext,"jpg") && length==1 && *data==(tv?'T':'G'));
    sent+=*data;
    return netFail ? 503:200;
}
}
// BODY_UPLOAD

constexpr int GX2_SCAN_TARGET_TV=1,IMAGE_OUTPUT_FORMAT_PNG=1,COLOR_RED=0;
struct SaveScreenshotMessage {
    bool hasNotification;
    int scanTarget,width,height,pitch,format,outputFormat,convertRGBtoSRGB,time,quality,notificationHandle;
    uint32_t uploadPair;
    char *sourceBuffer;
    Discord::CaptureTiming timing;
};
using gdImagePtr=char*;
int destroyed=0,unmapped=0;
void gdImageDestroy(char *p){++destroyed;free(p);}
void MEMFreeToMappedMemory(void *p){++unmapped;free(p);}
bool getPath(int screen,int,std::string &p,int){p=screen==1?"tv.png":"pad.png";return true;}
static bool allocationFailure=false;
char *preparePicture(char *buf,int,int,int,int,int,int,Discord::CaptureTiming &t){
    if(allocationFailure && *buf=='G'){allocationFailure=false;return nullptr;}
    t.convertEnd=OSGetSystemTime();
    return strdup(buf);
}
void prepareJpeg(char *p,Discord::UploadImage &jpeg){
    jpeg.size=1;
    jpeg.data=decltype(jpeg.data)(strdup(p),[](void *ptr){free(ptr);++released;});
}
static bool failSD=false,holdSD=false;
bool writePicture(const std::string&,char *im,int,int,int,int,Discord::CaptureTiming &t){
    t.encoding=OSGetSystemTime();
    if(holdSD && *im=='T'){
        const auto start=OSGetSystemTime();
        while(greens+reds<2 && OSGetSystemTime()-start<2000) OSSleepTicks(1);
        assert(greens+reds==2 && !saved && released==2);
    }
    OSSleepTicks(5);
    t.closed=OSGetSystemTime();
    return !failSD || *im!='T';
}
std::string string_format(const char *s,const char*){return s;}
void NotificationModule_UpdateDynamicNotificationText(int,const char*){}
void NotificationModule_FinishDynamicNotification(int,double){++saved;}
void NotificationModule_UpdateDynamicNotificationBackgroundColor(int,int){++saveErrors;}
void NotificationModule_FinishDynamicNotificationWithShake(int,double,double){}
static int completed=0;
void markSaveComplete(int){++completed;}
// BODY_FILES

void check(bool reversed,bool early,bool diskError,bool networkError,bool retry,bool lowMemory,bool logging=true,bool overlay=true){
    using namespace Discord;
    (void)slots;
    completed=destroyed=unmapped=0;
    RuntimeOptions::fileLogging.store(true);
    RuntimeOptions::setMode(logging?RuntimeOptions::FromFile:RuntimeOptions::Off);
    sent.clear();
    greens=reds=saveErrors=saved=released=0;
    failSD=diskError;netFail=networkError;allocationFailure=lowMemory;
    holdSD=early && !retry && !lowMemory;
    remove("debug-v04.log");
    OSThread mock;
    worker=&mock;stopping=false;setEnabled(true);
    endpoint.early=early;endpoint.log=true;endpoint.forward=false;
    FSIOThreadData fs;
    for(int i=0;i<2;i++){
        auto *m=static_cast<SaveScreenshotMessage*>(calloc(1,sizeof(SaveScreenshotMessage)));
        m->scanTarget= i==int(reversed)?1:2;
        m->width=i?854:1920; m->height=i?480:1080;
        m->sourceBuffer=strdup(m->scanTarget==1?"T":"G");
        m->hasNotification=overlay;
        m->outputFormat=1;m->uploadPair=8;m->timing.request=OSGetSystemTime();
        OSMessage msg{m,{2}};OSSendMessage(&fs.queue,&msg,1);
    }
    OSMessage stopFS{nullptr,{1}};OSSendMessage(&fs.queue,&stopFS,1);
    reject=retry?1:0;
    std::thread uploader([]{run(0,0);});
    fsIOThreadCallback(0,&fs);
    for(int i=0;i<2500 && greens+reds!=2;++i) OSSleepTicks(1);
    stopping=true;OSMessage stop{};OSSendMessage(&queue,&stop,1);
    uploader.join();
    assert(sent=="TG" && released==2);
    assert(destroyed==2 && unmapped==2);
    assert(saved==(overlay ? 2-int(failSD) : 0) && saveErrors==int(failSD));
    assert(greens==(netFail?0:2) && reds==(netFail?2:0));
    std::ifstream f("debug-v04.log");
    std::string row;int rows=0;
    while(getline(f,row)){
        assert(row.find("ram_jpeg=1 ")!=std::string::npos);
        assert(row.find("build=070 ")!=std::string::npos);
        assert(row.find("open_first_ms=")!=std::string::npos && row.find("seed_close_ms=")!=std::string::npos);
        assert(row.find("title_id=0005000012345678 game=Example_Game ")!=std::string::npos);
        assert(row.find("width=1920 height=1080 ")!=std::string::npos || row.find("width=854 height=480 ")!=std::string::npos);
        ++rows;
        bool tv=row.find("screen=TV ")!=std::string::npos;
        assert(row.find(tv && failSD?"sd_ok=0 ":"sd_ok=1 ")!=std::string::npos);
        if(!retry) assert(row.find(early?"early=1 ":"early=0 ")!=std::string::npos);
        if(holdSD && !failSD && !netFail) assert(row.find("accepted_before_save=1 ")!=std::string::npos);
    }
    assert(rows==(logging?2:0) && completed==2);
    if(!logging)assert(!f.is_open());
    assert(queue.items.empty() && fs.queue.items.empty());
    for(const auto &entry:logs) assert(!entry.job);
    worker=nullptr;
}
void verifyWarmupQueue(bool cancel){
    remove("debug-v04.log");
    RuntimeOptions::setMode(RuntimeOptions::On);
    FSIOThreadData fs;
    SDWarmup::pending.arm(30);
    assert(!SDWarmup::pending.due(42) && SDWarmup::pending.due(30042));
    OSMessage warm{nullptr,{SDWarmup::command}},stop{nullptr,{1}};
    OSSendMessage(&fs.queue,&warm,1);
    if(cancel) SDWarmup::pending.cancel();
    OSSendMessage(&fs.queue,&stop,1);
    fsIOThreadCallback(0,&fs);
    assert(fs.queue.items.empty());
    std::ifstream log("debug-v04.log");
    if(cancel) assert(!log.is_open());
    else {
        std::string row;
        assert(getline(log,row) && row.find("event=sd_warmup build=070 ok=1")!=std::string::npos);
        assert(!getline(log,row));
    }
}
void verifyExit(){
    using namespace Discord;
    OSThread mock;
    worker=&mock;
    stopping=false;
    setEnabled(true);
    sent.clear();
    released=0;
    CaptureTiming t{};
    UploadImage img{};
    char pixel[]="T";
    prepareJpeg(pixel,img);
    auto held=enqueue("tv.png",true,47,t,img,true);
    assert(held && !img.data);
    requestStop();
    assert(!enqueue("tv.png",true,48,t,img,false));
    held->publish(t,true);
    held.reset();
    OSMessage stop{};
    OSSendMessage(&queue,&stop,1);
    run(0,0);
    assert(sent.empty() && released==1 && queue.items.empty());
    worker=nullptr;
}
int main(){
    verifyExit();
    RuntimeOptions::identify(0x0005000012345678ULL,"Example Game");
    verifyWarmupQueue(false);
    verifyWarmupQueue(true);
    Discord::Endpoint parsed;
    for (const auto *option: {"early_upload = false","sd_warmup = true","early_upload = true"}) {
        FILE *ini=tmpfile();
        assert(ini);
        fprintf(ini,"[server]\n%s\n[destinations]\ndefault = 12345678-abcd-4321-8888-123456789abc\n",option);
        assert(parsed.load(ini) && parsed.early==(strcmp(option,"early_upload = false")!=0));
        fclose(ini);
    }
    check(false,true,false,false,false,false);
    check(true,true,false,false,false,false);
    check(false,true,true,false,false,false);
    check(false,true,false,true,false,false);
    check(false,false,false,false,false,false);
    check(false,true,false,false,true,false);
    check(false,true,false,false,false,true);
    check(true,true,false,false,false,false,false);
    check(false,true,false,false,false,false,true,false);
    for(int i=0;i<30;i++)check(i%2,true,i%5==0,i%3==0,false,false,i%2);
    puts("39 paired captures passed, including logging off and 30 stress cases");
}
