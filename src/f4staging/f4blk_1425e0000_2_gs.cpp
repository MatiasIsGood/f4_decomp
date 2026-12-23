// src/f4staging/f4blk_1425e0000_2_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1425e2f70
namespace f4m_1425e2f70 {
// src: bnet::_impl::Memory::s_allocator symbol at 0x1465a34b8
namespace bnet {
class Allocator
{
public:
    void* (*allocate)(size_t size);
    void (*deallocate)(void* address);
};

namespace _impl {
class Memory
{
    static Allocator s_allocator;

public:
    static void* Allocate(size_t size) { return s_allocator.allocate(size); }
};
}
}

extern void (*DAT_1465a34c0)(void* address);
extern unsigned char DAT_1465a34f0;

// src: ??0Handle@@QEAA@PEAUSource@@@Z symbol at 0x1425ada70
struct Source;
class Handle
{
    Source* source;
    uint64_t status;
    void* subscription;

public:
    Handle() : source(0), status(0x7000000000069ULL), subscription(0) {}
    Handle(Source* source);
    ~Handle();
};

// src: ??0BnetRecordEntry@@QEAA@PEBDII@Z symbol at 0x1425e28a0, FixedString cleanup at 0x1425e29f0
template <size_t Capacity>
struct RecordString
{
    char* allocation;
    char* end;
    size_t capacity;
    size_t inlineLength;
    char inlineText[Capacity];

    ~RecordString() throw() // Q14: non-throwing dtor avoids an extra unwind state for Handle
    {
        if (allocation) {
            DAT_1465a34c0(allocation);
            allocation = 0;
            end = 0;
            capacity = 0;
        }
    }
};

class BnetRecordEntry
{
    RecordString<16> recordId;
    RecordString<32> version;
    RecordString<16> filename;
    unsigned int fileType;
    unsigned int fileIndex;

public:
    BnetRecordEntry(const char* name, unsigned int type, unsigned int index);
};

// src: RTTI for bnet::DownloadFlow (0x1438b7898) and bnet::Network (0x1438b66b0)
namespace bnet {
class DownloadFlow_FUN_14261b160;
typedef DownloadFlow_FUN_14261b160 DownloadFlow;
}

struct Source
{
    void* listeners;
};

struct Session;
struct DownloadCallback;

class JobDispenser
{
public:
    virtual void Pick() = 0;
};

class HttpConnectionProvider
{
public:
    virtual void Connect() = 0;
};

struct CallbackQueue
{
    void* storage;
};

struct DownloadContext
{
};

class JobPtr
{
    bnet::DownloadFlow* object;
    void (*deleter)(bnet::DownloadFlow*);

public:
    JobPtr(const JobPtr& other);
    ~JobPtr();
};

JobPtr FUN_1425aed20(bnet::DownloadFlow* flow);

class IJobCollection
{
public:
    virtual void AddJob(JobPtr job) = 0;
};

struct Network;
extern Network* DAT_1466a3978;

struct Network : JobDispenser, HttpConnectionProvider, IJobCollection
{
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    CallbackQueue callbacks;

    static Network& Get() { return *DAT_1466a3978; }
    virtual void AddJob(JobPtr job);
};

namespace bnet {
struct DownloadFlowState
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
};

class DownloadFlow_FUN_14261b160 : public DownloadFlowState, public Source
{
public:
    DownloadFlow_FUN_14261b160(const DownloadContext* context, unsigned char* allocator,
        HttpConnectionProvider* provider, const Session& session, const BnetRecordEntry& record,
        unsigned int platform, unsigned char* buffer, uint64_t offset, size_t size,
        CallbackQueue* const& callbacks, const DownloadCallback& callback);
};
}


unsigned int FUN_1425de000();

// src: reasoned from caller BSModsManager::OnDownloadBinaryData and bnet::DownloadFlow
Handle DownloadBinaryData(const Session& session, const char* name, unsigned int type,
    unsigned int index, size_t size, unsigned char* buffer, uint64_t offset,
    const DownloadCallback& callback)
{
    DownloadContext context;
    if (index == UINT32_MAX) {
        return Handle();
    }

    BnetRecordEntry record(name, type, index);
    const unsigned int platform = FUN_1425de000();
    Network* network = DAT_1466a3978;
    CallbackQueue* callbacks = &network->callbacks;
    void* memory = bnet::_impl::Memory::Allocate(0x101940);
    // Q14: forwarding locals match the inline Memory::New<DownloadFlow> parameter passing
    const DownloadCallback& completionCallback = callback;
    unsigned char* outputBuffer = buffer;
    const uint64_t downloadOffset = offset;
    const size_t outputSize = size;
    bnet::DownloadFlow* flow = new (memory) bnet::DownloadFlow(&context, &DAT_1465a34f0,
        network, session, record, platform, outputBuffer, downloadOffset, outputSize, callbacks, completionCallback);
    Network::Get().AddJob(FUN_1425aed20(flow));
    return Handle(flow);
}
}   // namespace f4m_1425e2f70
