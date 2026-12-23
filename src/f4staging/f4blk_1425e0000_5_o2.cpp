// src/f4staging/f4blk_1425e0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdarg.h>
#include <vector>
#include <stdint.h>
#include <xutility>
#include <cstdarg>

// @f4 0x1425e5000
namespace f4m_1425e5000 {
// src: string "/ugc-content/unfollow", reasoned name bnet::UgcContentUnfollow (0x1425e5000)
extern void* (*DAT_1465a34b8)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    struct Session;
    struct SessionRef
    {
        Session* pSession;
    };

    namespace FUN_1426249a0
    {
        struct Job
        {
            Job(Session* apSession, Tag akTag, const void* apArg1, const char* apPath, int aiMethod, const void* apArg2);

            char data[0x22668];
        };
    }
    using FUN_1426249a0::Job;

    namespace FUN_1425e0700
    {
    struct JobPtr
    {
        JobPtr(Job* apJob);
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };
    }
    using FUN_1425e0700::JobPtr;

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    struct JobManager
    {
        AsyncOperationProxy FUN_1425f5910(const JobPtr& arJob);
    };
}

extern bnet::JobManager* DAT_1466a3978;

namespace bnet
{
AsyncOperationProxy UgcContentUnfollow(const SessionRef& arSession, const void* apArg1, const void* apArg2)
{
    Session* pSession = arSession.pSession;
    return DAT_1466a3978->FUN_1425f5910(JobPtr(new (DAT_1465a34b8(sizeof(Job)))
        Job(pSession, Tag(), apArg1, "/ugc-content/unfollow", 3, apArg2)));
}
}
}   // namespace f4m_1425e5000

// @f4 0x1425e5450
namespace f4m_1425e5450 {
// src: string in the exe ("/ugc-content/unsubscribe"), reasoned name bnet::UgcContentUnsubscribe.
// Queues the Bethesda.net unsubscribe request job (0x22668 bytes) on the global job manager and returns its proxy.

extern void* (*DAT_1465a34b8)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    struct Session;
    struct SessionRef
    {
        Session* pSession;
    };

    namespace FUN_1426249a0
    {
        struct Job
        {
            Job(Session* apSession, Tag akTag, const void* apArg1, const char* apPath, int aiMethod, const void* apArg2);

            char data[0x22668];
        };
    }
    using FUN_1426249a0::Job;

    namespace FUN_1425e0700
    {
    struct JobPtr
    {
        JobPtr(Job* apJob);
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };
    }
    using FUN_1425e0700::JobPtr;

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    class Network
    {
    public:
        AsyncOperationProxy FUN_1425f5910(const JobPtr& arJob);
    };
}

extern bnet::Network* DAT_1466a3978;

namespace bnet
{
AsyncOperationProxy UgcContentUnsubscribe(const SessionRef& arSession, const void* apArg1, const void* apArg2)
{
    Session* pSession = arSession.pSession;
    return DAT_1466a3978->FUN_1425f5910(JobPtr(new (DAT_1465a34b8(sizeof(Job)))
        Job(pSession, Tag(), apArg1, "/ugc-content/unsubscribe", 3, apArg2)));
}
}
}   // namespace f4m_1425e5450

// @f4 0x1425e5520
namespace f4m_1425e5520 {
struct OptionalCharPtr {
    const char* pValue;
    bool bHasValue;
    OptionalCharPtr(const char* apValue) { bHasValue = true; pValue = apValue; }
    OptionalCharPtr(const OptionalCharPtr& arOther) : pValue(arOther.pValue), bHasValue(arOther.bHasValue) {}
};

extern void* (*DAT_1465a34b8)(size_t);

namespace bnet {
class AsyncOperationProxy {
public:
    void* unk00;
    AsyncOperationProxy(const AsyncOperationProxy& arOther);
    ~AsyncOperationProxy();
};

class UgcUpdateReleaseNoteRequest {
public:
    UgcUpdateReleaseNoteRequest(const void* a1, const void* a2, const char* a3, const char* a4, const char* a5, OptionalCharPtr a6, const void* a7);
    static void* operator new(size_t, void* apMem) { return apMem; }
    static void operator delete(void*, void*) {}
    char aRequestData[0x22668];
};
}

struct RequestHolder {
    void* pObject;
    void (*pfnRelease)(void* apObject);
    ~RequestHolder()
    {
        if (pfnRelease)
            pfnRelease(pObject);
        pObject = 0;
    }
};

RequestHolder FUN_1425e0700(bnet::UgcUpdateReleaseNoteRequest* apRequest);

class Context {
public:
    bnet::AsyncOperationProxy FUN_1425f5910(const RequestHolder& arHolder);
};
extern Context* DAT_1466a3978;

struct Empty4 {
    char unk00;
};

bnet::AsyncOperationProxy FUN_1425e5520(const void* a1, const char* a3, const char* a4, const char* a5, const char* a6, const void* a7)
{
    Empty4 kUnused;
    return DAT_1466a3978->FUN_1425f5910(FUN_1425e0700(new (DAT_1465a34b8(sizeof(bnet::UgcUpdateReleaseNoteRequest))) bnet::UgcUpdateReleaseNoteRequest(a1, &kUnused, a3, a4, a5, a6, a7)));
}
}   // namespace f4m_1425e5520

// @f4 0x1425e5620
namespace f4m_1425e5620 {
extern void* (*DAT_1465a34b8)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    struct Optional
    {
        Optional() : bHasValue(false) {}
        Optional(const Optional& arOther) : pValue(arOther.pValue), bHasValue(arOther.bHasValue) {}

        void* pValue;
        bool bHasValue;
    };

    struct Session;

    namespace FUN_14263f580
    {
        struct Job
        {
            Job(Session* apSession, Tag akTag, const void* apArg1, const void* apArg2, const void* apArg3,
                Optional akOptional, const void* apArg4);

            char data[0x22668];
        };
    }
    using FUN_14263f580::Job;

    namespace FUN_1425e0700
    {
    struct JobPtr
    {
        JobPtr(Job* apJob);
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };
    }
    using FUN_1425e0700::JobPtr;

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    struct JobManager
    {
        AsyncOperationProxy FUN_1425f5910(const JobPtr& arJob);
    };
}

extern bnet::JobManager* DAT_1466a3978;

namespace bnet
{
AsyncOperationProxy FUN_1425e5620(Session* apSession, const void* apArg1, const void* apArg2, const void* apArg3,
    const void* apArg4)
{
    return DAT_1466a3978->FUN_1425f5910(JobPtr(new (DAT_1465a34b8(sizeof(Job)))
        Job(apSession, Tag(), apArg1, apArg2, apArg3, Optional(), apArg4)));
}
}
}   // namespace f4m_1425e5620

// @f4 0x1425e5710
namespace f4m_1425e5710 {
// src: reasoned (bnet::UgcContentUploadRequest builder, 0x1425e5710)
namespace bnet {
class AsyncOperationProxy {
public:
    void* a;
    void* b;
    void* c;
    void* d;
    ~AsyncOperationProxy();
};
}

namespace {
struct Temp {
    Temp() {}
};
}

namespace FUN_1425e0700 {
struct Holder {
    void* obj;
    void (*fn)(void*);
    Holder(void* p);
    ~Holder() { if (fn) fn(obj); obj = 0; }
};
}

extern "C" {
    extern void* (*DAT_1465a34b8)(unsigned long long);
}

struct Global {
    bnet::AsyncOperationProxy FUN_1425f5910(const FUN_1425e0700::Holder& r);
};
extern Global* DAT_1466a3978;

namespace FUN_142627e60 {
struct Obj {
    Obj(void* b, const Temp& t, void* c, void* d, void* e, void* f, void* g);
};
}

bnet::AsyncOperationProxy FUN_1425e5710(void* b, void* c, void* d, void* e, void* f, void* g)
{
    return DAT_1466a3978->FUN_1425f5910(
        FUN_1425e0700::Holder(
            new (DAT_1465a34b8(0x22680)) FUN_142627e60::Obj(b, Temp(), c, d, e, f, g)));
}
}   // namespace f4m_1425e5710

// @f4 0x1425e5a80
namespace f4m_1425e5a80 {
extern void* (*DAT_1465a34b8)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    struct Session;

    namespace FUN_142628de0
    {
        struct Job
        {
            Job(Session* apSession, Tag akTag, const void* apArg1, const void* apArg2, const void* apArg3,
                const void* apArg4, const void* apArg5);

            char data[0x22680];
        };
    }
    using FUN_142628de0::Job;

    namespace FUN_1425e0700
    {
    struct JobPtr
    {
        JobPtr(Job* apJob);
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };
    }
    using FUN_1425e0700::JobPtr;

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    struct JobManager
    {
        AsyncOperationProxy FUN_1425f5910(const JobPtr& arJob);
    };
}

extern bnet::JobManager* DAT_1466a3978;

namespace bnet
{
AsyncOperationProxy FUN_1425e5a80(Session* apSession, const void* apArg1, const void* apArg2, const void* apArg3,
    const void* apArg4, const void* apArg5)
{
    return DAT_1466a3978->FUN_1425f5910(JobPtr(new (DAT_1465a34b8(sizeof(Job)))
        Job(apSession, Tag(), apArg1, apArg2, apArg3, apArg4, apArg5)));
}
}
}   // namespace f4m_1425e5a80

// @f4 0x1425e5b60
namespace f4m_1425e5b60 {
// src: reasoned (bnet request builder, 0x1425e5b60)
namespace bnet {
class AsyncOperationProxy {
public:
    void* a;
    void* b;
    void* c;
    void* d;
    ~AsyncOperationProxy();
};
}

namespace {
struct Temp {
    Temp() {}
};
}

namespace FUN_1425e0700 {
struct Holder {
    void* obj;
    void (*fn)(void*);
    Holder(void* p);
    ~Holder() { if (fn) fn(obj); obj = 0; }
};
}

extern "C" {
    extern void* (*DAT_1465a34b8)(unsigned long long);
}

struct Global {
    bnet::AsyncOperationProxy FUN_1425f5910(const FUN_1425e0700::Holder& r);
};
extern Global* DAT_1466a3978;

namespace FUN_14263ddc0 {
struct Obj {
    Obj(void* a, const Temp& t, unsigned long long b, void* c, void* d, void* e, void* f);
};
}

bnet::AsyncOperationProxy FUN_1425e5b60(void* a, unsigned long long b, void* c, void* d, void* e, void* f)
{
    return DAT_1466a3978->FUN_1425f5910(
        FUN_1425e0700::Holder(
            new (DAT_1465a34b8(0x22680)) FUN_14263ddc0::Obj(a, Temp(), b, c, d, e, f)));
}
}   // namespace f4m_1425e5b60

// @f4 0x1425e5c50
namespace f4m_1425e5c50 {
void FUN_1425e5d90(void* apThis, const char* apFormat, va_list aArgs);

void* FUN_1425e5c50(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	FUN_1425e5d90(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace f4m_1425e5c50

// @f4 0x1425e5c80
namespace f4m_1425e5c80 {
struct ByteBuffer
{
    uint8_t* begin;
    uint8_t* end;
    uint8_t* limit;

    size_t Capacity() const { return limit - begin; }
    size_t MaxSize() const { return std::allocator<uint8_t>().max_size(); }
};

extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];

void FUN_142577820(int32_t level, const char* format, ...);
void FUN_142598ad0(ByteBuffer* buffer, size_t capacity);

void FUN_1425e5c80(ByteBuffer* buffer, size_t requested)
{
    if (requested > 32)
    {
        if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0)
            FUN_142577820(4, DAT_1430383c0, DAT_14303b180);

        if (buffer->Capacity() < requested)
        {
            if (buffer->MaxSize() < requested)
                std::_Xlength_error("vector<T> too long");
            FUN_142598ad0(buffer, requested);
        }
    }
}
}   // namespace f4m_1425e5c80

// @f4 0x1425e5d10
namespace f4m_1425e5d10 {
uint64_t FUN_142598ad0();

extern unsigned char DAT_142c67f50[];

uint64_t FUN_1425e5d10(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!((value1 - value2) >= arg2)) {
        if (!(arg2 <= 0xffffffffffffffffULL)) {
            std::_Xlength_error(reinterpret_cast<const char*>(reinterpret_cast<uintptr_t>(DAT_142c67f50)));
        }
        return FUN_142598ad0();
    }
    return (value1 - value2);
}
}   // namespace f4m_1425e5d10

// @f4 0x1425e5d50
namespace f4m_1425e5d50 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1425e5d50(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425e5d50

// @f4 0x1425e5d90
namespace f4m_1425e5d90 {
extern int FUN_14259bb30(char* dst, size_t dstSize, const char* fmt, va_list args);

struct DynFixedString_1425e5d90 {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x20];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x1f);
    }

    char* Data() {
        return (m_heapEnd - m_heapStart) ? m_heapStart : m_inlineBuf;
    }

    // src: reasoned name (format string with va_list into inline-or-heap fixed string)
    int FormatV(const char* fmt, va_list args);
};

extern void FUN_1425e5c80(DynFixedString_1425e5d90* self, size_t needed);

int DynFixedString_1425e5d90::FormatV(const char* fmt, va_list args) {
    int needed = FUN_14259bb30(0, 0, fmt, args);
    if (needed >= 0) {
        size_t neededSize = static_cast<size_t>(needed);
        if (neededSize > Capacity()) {
            FUN_1425e5c80(this, neededSize + 1);
        }
        int written = FUN_14259bb30(Data(), Capacity() + 1, fmt, args);
        if (written >= 0 && static_cast<size_t>(written) <= Capacity()) {
            m_length = static_cast<size_t>(written);
            return written;
        }
        m_length = Capacity();
        return -1;
    }
    return needed;
}
}   // namespace f4m_1425e5d90

// @f4 0x1425e5f50
namespace f4m_1425e5f50 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x58];
	unsigned __int64 u60;
	unsigned __int64 u68;
	unsigned __int64 u70;
	unsigned __int64 u78;
	unsigned __int64 u80;
	unsigned __int64 u88;
	unsigned __int64 u90;
};

struct Arg1
{
	char pad00[0x60];
	unsigned __int64 u60;
	unsigned __int64 u68;
	unsigned __int64 u70;
	unsigned __int64 u78;
	unsigned __int64 u80;
	unsigned __int64 u88;
	unsigned __int64 u90;
};

extern void* DAT_14304af38[];
void FUN_1425e6440();

Object* FUN_1425e5f50(Object* apThis, Arg1* apArg1)
{
	FUN_1425e6440();
	apThis->pVtable = DAT_14304af38;
	unsigned __int64 v0 = apArg1->u60;
	apArg1->u60 = 0;
	apThis->u60 = v0;
	apThis->u68 = apArg1->u68;
	unsigned __int64 v1 = apArg1->u70;
	apArg1->u70 = 0;
	apThis->u70 = v1;
	apThis->u78 = apArg1->u78;
	apThis->u80 = apArg1->u80;
	apThis->u88 = apArg1->u88;
	apThis->u90 = apArg1->u90;
	apArg1->u68 = 0;
	apArg1->u78 = 0;
	apArg1->u80 = 0;
	apArg1->u88 = 0;
	apArg1->u90 = 0;
	return apThis;
}
}   // namespace f4m_1425e5f50
