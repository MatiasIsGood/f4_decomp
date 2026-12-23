// src/f4staging/f4blk_142600000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"

// @f4 0x142606000
namespace f4m_142606000 {
extern void* (*DAT_1465a34b8)(size_t);
class _FUN_142672860 { public: _FUN_142672860(void*,void*,unsigned int,void*,void*); };
_FUN_142672860* FUN_142606000(void* first,void* second,const unsigned int& third,void* const& fourth,void* fifth) {
 return new(DAT_1465a34b8(0x22668)) _FUN_142672860(first,second,third,fourth,fifth);
}
}   // namespace f4m_142606000

// @f4 0x142606090
namespace f4m_142606090 {
typedef void* (*AllocateFunction)(size_t size);
extern AllocateFunction DAT_1465a34b8;   // the library's allocation hook

struct Context_FUN_142606090;
struct Settings_FUN_142606090;
struct Listener_FUN_142606090;

// A large object of the library, built through the library's allocation hooks.
class Instance_FUN_142670bf0 {
public:
    Instance_FUN_142670bf0(Context_FUN_142606090* context, Settings_FUN_142606090* settings, int id, Listener_FUN_142606090* listener);

    uint8_t data[0x22668];
};

// Creates an instance; null when the allocation fails.
Instance_FUN_142670bf0* FUN_142606090(Context_FUN_142606090* context, Settings_FUN_142606090* settings, const int& id, Listener_FUN_142606090* listener)
{
    return new (DAT_1465a34b8(sizeof(Instance_FUN_142670bf0))) Instance_FUN_142670bf0(context, settings, id, listener);
}
}   // namespace f4m_142606090

// @f4 0x142606110
namespace f4m_142606110 {
extern void* (*DAT_1465a34b8)(size_t);

class Object_FUN_142674510
{
public:
    Object_FUN_142674510(void* a, void* b, void* c, void* d);

    char data[0x22668];
};

Object_FUN_142674510* FUN_142606110(void* a, void* b, void* c, void* d)
{
    return new (DAT_1465a34b8(sizeof(Object_FUN_142674510))) Object_FUN_142674510(a, b, c, d);
}
}   // namespace f4m_142606110

// @f4 0x142606200
namespace f4m_142606200 {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void FUN_142606200(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace f4m_142606200

// @f4 0x142606210
namespace f4m_142606210 {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void FUN_142606210(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace f4m_142606210

// @f4 0x142606220
namespace f4m_142606220 {
extern "C" void* FUN_1426062b0(void* a1, void* a2, int a3, int a4, void* a5);

struct Item
{
    char pad00[8];
    int field;
};

struct ZeroLocal
{
    volatile int value;
    char pad[12];
};

// src: PDB 1.10.155
void* FUN_142606220(void* a1, void* a2, Item* a3, void* a4)
{
    ZeroLocal zero;
    zero.value = 0;
    FUN_1426062b0(a1, a2, a3->field, 0, a4);
    return a1;
}
}   // namespace f4m_142606220

// @f4 0x142606250
namespace f4m_142606250 {
struct Buffer {
    const void* data;
    uint32_t size;
};

struct Handle {
    void* object;
    ~Handle();
};

Handle FUN_1426062b0(void* owner, uint32_t size, void* context, void* callback);

Handle FUN_142606250(void* owner, const Buffer& buffer, void* context, void* callback)
{
    return FUN_1426062b0(owner, buffer.size, context, callback);
}
}   // namespace f4m_142606250

// @f4 0x142606280
namespace f4m_142606280 {
struct RequestHandle
{
    void* request;
    ~RequestHandle();
};

RequestHandle FUN_1426062b0(void* owner, uint32_t size, void* context, void* callback);

RequestHandle FUN_142606280(void* owner, uint32_t size, void* callback)
{
    return FUN_1426062b0(owner, size, 0, callback);
}
}   // namespace f4m_142606280

// @f4 0x1426062b0
namespace f4m_1426062b0 {
// src: inferred bnet request helper 0x1426062b0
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

namespace FUN_142672860 {
struct Obj {
    Obj(void* b, const Temp& t, unsigned int c, void* d, void* e);
};
}

bnet::AsyncOperationProxy FUN_1426062b0(void* b, unsigned int c, void* d, void* e)
{
    return DAT_1466a3978->FUN_1425f5910(
        FUN_1425e0700::Holder(
            new (DAT_1465a34b8(0x22668)) FUN_142672860::Obj(b, Temp(), c, d, e)));
}
}   // namespace f4m_1426062b0

// @f4 0x1426063d0
namespace f4m_1426063d0 {
extern void* (*DAT_1465a34b8)(size_t);

void operator delete(void*, void*) throw();

namespace bnet {
class AsyncOperationProxy {
public:
    uint64_t data[2];

    ~AsyncOperationProxy();
};
}

struct EmptyTag {
};

namespace FUN_142670bf0 {
struct RequestObject {
    uint8_t storage[0x22668];

    void* operator new(size_t, void* memory) {
        return memory;
    }

    RequestObject(const void* requestData, const EmptyTag* tag, uint32_t flags, const void* callback);
};
}

namespace FUN_1425e0700 {
struct ScopedRequest {
    void* ptr;
    void (*deleter)(void*);

    ScopedRequest(FUN_142670bf0::RequestObject* obj);

    ~ScopedRequest() {
        if (deleter) {
            deleter(ptr);
        }
    }
};
}


struct FlowManager {
    bnet::AsyncOperationProxy FUN_1425f5910(const FUN_1425e0700::ScopedRequest& request);
};

extern FlowManager* DAT_1466a3978;

bnet::AsyncOperationProxy FUN_1426063d0(const void* requestData, uint32_t flags, const void* callback) {
    EmptyTag tag;
    return DAT_1466a3978->FUN_1425f5910(
        FUN_1425e0700::ScopedRequest(
            new (DAT_1465a34b8(sizeof(FUN_142670bf0::RequestObject)))
                FUN_142670bf0::RequestObject(requestData, &tag, flags, callback)));
}
}   // namespace f4m_1426063d0

// @f4 0x142606490
namespace f4m_142606490 {
extern void* (*DAT_1465a34b8)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    namespace FUN_142674510
    {
        struct Job
        {
            Job(const void* apArg1, Tag akTag, const void* apArg2, const void* apArg3);

            char data[0x22668];
        };
    }
    using FUN_142674510::Job;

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
AsyncOperationProxy FUN_142606490(const void* apArg1, const void* apArg2, const void* apArg3)
{
    return DAT_1466a3978->FUN_1425f5910(JobPtr(new (DAT_1465a34b8(sizeof(Job)))
        Job(apArg1, Tag(), apArg2, apArg3)));
}
}
}   // namespace f4m_142606490

// @f4 0x142606550
namespace f4m_142606550 {
int FUN_14259b6d0(const char* str, const char* ref);

extern const char DAT_142f0f440[];
extern const char DAT_142c71b68[];
extern const char DAT_142d16da4[];

struct Match {
    int result;
    uint8_t matched;
};

struct Scratch {
    volatile int v;
    int a;
    int b;
    int c;
};

void* FUN_142606550(void* self, const char* ref)
{
    Match* match = (Match*)self;
    Scratch s;
    s.v = 0;
    int r;

    r = FUN_14259b6d0(DAT_142f0f440, ref);
    if (r == 0) {
        match->matched = 1;
        (&match->result)[0] = r;
        return match;
    }

    r = FUN_14259b6d0(DAT_142c71b68, ref);
    if (r == 0) {
        (&match->matched)[0] = 1;
        match->result = 1;
        return match;
    }

    r = FUN_14259b6d0(DAT_142d16da4, ref);
    if (r == 0) {
        (&match->matched)[0] = 1;
        match->result = 2;
        return match;
    }

    match->matched = 0;
    return match;
}
}   // namespace f4m_142606550

// @f4 0x142606630
namespace f4m_142606630 {
class DynamicMemoryManagementPol
{
};

template <class T, int N, class Policy>
class BSStringT
{
public:
    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;

    BSStringT(const T* apString)
        : pString(0)
        , sLen(0)
        , sMaxLen(0)
    {
        Set(apString, 0);
    }
    ~BSStringT();

    bool Set(const T* apString, unsigned __int64 auiLength);
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

namespace BSPlatform
{
class BSEntitlement
{
public:
    enum Status
    {
        kStatus_Unknown = 3
    };

    int iEntitlementId;
    int iMappingId;
    Status eStatus;
    BSString sName;
    BSString sDescription;

    BSEntitlement();
};

// src: PC_PDB_2019 0x142606630
BSEntitlement::BSEntitlement()
    : iEntitlementId(0)
    , iMappingId(0)
    , eStatus(kStatus_Unknown)
    , sName("")
    , sDescription("")
{
}
}
}   // namespace f4m_142606630

// @f4 0x1426066a0
namespace f4m_1426066a0 {
class DynamicMemoryManagementPol;

template <typename T, int Size, typename Policy>
class BSStringT
{
public:
    BSStringT();
    ~BSStringT();

    bool Set(const char* string, size_t length);

    char* m_data;
    uint16_t m_dataLen;
    uint16_t m_bufLen;
};

namespace bnet
{
namespace Entitlements
{
class Item;
}
}

namespace BSPlatform
{
class BSEntitlement
{
public:
    enum Status
    {
        kStatus_Invalid = 0
    };

    BSEntitlement(const bnet::Entitlements::Item& arItem);
    void SetEntitlement(const bnet::Entitlements::Item& arItem);

    int64_t iEntitlementId;
    Status eStatus;
    BSStringT<char, -1, DynamicMemoryManagementPol> sName;
    BSStringT<char, -1, DynamicMemoryManagementPol> sDescription;
};
}

extern const char DAT_142c4bb83;

template <typename T, int Size, typename Policy>
BSStringT<T, Size, Policy>::BSStringT()
{
    m_data = 0;
    *(uint32_t*)&m_dataLen = 0;
    Set(&DAT_142c4bb83, 0);
}

// src: PC_PDB_2019 0x1426066a0
BSPlatform::BSEntitlement::BSEntitlement(const bnet::Entitlements::Item& arItem)
    : iEntitlementId(0),
      eStatus((Status)3),
      sName(),
      sDescription()
{
    SetEntitlement(arItem);
}
}   // namespace f4m_1426066a0

// @f4 0x142606730
namespace f4m_142606730 {
struct Source_142606730 {
    uint32_t a;
    uint32_t pad04;
    uint32_t b;
    char pad0c[0x120 - 0x0c];
    const char* name1;
    char pad128[8];
    const char* end1;
    char pad138[8];
    char buf1[0x38];
    const char* name2;
    char pad180[8];
    const char* end2;
    char pad190[8];
    char buf2[0x138];
    uint32_t mode;
};

extern const char DAT_142c4bb83[];

void FUN_140044040(void* dst, const char* src, int flags);

struct Dest_142606730 {
    uint32_t a;
    uint32_t b;
    uint32_t mode;
    uint32_t pad;
    char first[0x10];
    char second[0x10];
};

void FUN_142606730(Dest_142606730* self, const Source_142606730* src)
{
    *(uint64_t*)&self->a = 0;
    self->mode = 3;
    FUN_140044040(self->first, DAT_142c4bb83, 0);
    FUN_140044040(self->second, DAT_142c4bb83, 0);
    self->a = src->a;
    self->b = src->b;
    switch (src->mode) {
    case 0:
        self->mode = 0;
        break;
    case 1:
        self->mode = 1;
        break;
    case 2:
        self->mode = 2;
        break;
    default:
        self->mode = 3;
        break;
    }
    const char* n1 = src->name1;
    if (src->end1 == n1)
        n1 = src->buf1;
    FUN_140044040(self->first, n1, 0);
    const char* n2 = src->name2;
    if (src->end2 == n2)
        n2 = src->buf2;
    FUN_140044040(self->second, n2, 0);

}
}   // namespace f4m_142606730

// @f4 0x142606820
namespace f4m_142606820 {
// The allocator policy used by the engine's string type.
class DynamicMemoryManagementPol {};

// Minimal stand-in for the engine string: 16 bytes, with the Set entry point
// declared so calls bind to the shared symbol.
template <class CharT, int Capacity, class Allocator>
class BSStringT {
public:
    bool Set(const char* src, unsigned __int64 count);
    char storage[16];
};

extern "C" char DAT_142c4bb83[];

// The object holds two 32-bit descriptors at +0/+4, a tag at +8 and two
// strings at +0x10/+0x20.
struct TargetObject {
    uint32_t firstDescriptor;
    uint32_t secondDescriptor;
    uint32_t tag;
    char padding[4];
    BSStringT<char, -1, DynamicMemoryManagementPol> first;
    BSStringT<char, -1, DynamicMemoryManagementPol> second;
};

// FUN_142606820
bool FUN_142606820(TargetObject* self)
{
    self->firstDescriptor = 0;
    self->secondDescriptor = 0;
    self->tag = 3;
    self->first.Set(DAT_142c4bb83, 0);
    return self->second.Set(DAT_142c4bb83, 0);
}
}   // namespace f4m_142606820

// @f4 0x142606c80
namespace f4m_142606c80 {
extern void* (*DAT_1465a34b8)(size_t);

namespace bnet { namespace EventLog {
struct EventTime {
    int64_t ticks;
};

struct LogEventRequest_FUN_142676b30 {
    LogEventRequest_FUN_142676b30(const void* context, uint64_t productId, const char* path,
                                 uint64_t eventType, uint64_t reason, EventTime timestamp,
                                 const char* persistentUuid, const char* buid, const void* callback);
};
} }

// src: REASONED Allocates and constructs bnet::EventLog::LogEventRequest.
bnet::EventLog::LogEventRequest_FUN_142676b30* CreateLogEventRequest(
    const void* context, const uint64_t& productId, const char* const& path,
    const uint64_t& eventType, const uint64_t& reason, const bnet::EventLog::EventTime& timestamp,
    const char* const& persistentUuid, const char* const& buid, const void* callback)
{
    return new (DAT_1465a34b8(0x23628)) bnet::EventLog::LogEventRequest_FUN_142676b30(
        context, productId, path, eventType, reason, timestamp, persistentUuid, buid, callback);
}
}   // namespace f4m_142606c80

// @f4 0x142606db0
namespace f4m_142606db0 {
// A three-pointer block that owns its first pointer.
struct OwnedBlock
{
    void* data;       // 0x00
    void* unk08;      // 0x08
    void* unk10;      // 0x10
};

// Deallocator the engine publishes for these blocks.
extern void (*DAT_1465a34c0)(void*);

// Releases the owned block and clears the three pointers.
void FUN_142606db0(OwnedBlock* block)
{
    if (block->data != nullptr)
    {
        DAT_1465a34c0(block->data);
        block->data = nullptr;
        block->unk08 = nullptr;
        block->unk10 = nullptr;
    }
}
}   // namespace f4m_142606db0

// @f4 0x142606de0
namespace f4m_142606de0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_142606de0(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142606de0

// @f4 0x142606e10
namespace f4m_142606e10 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_142606e10(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142606e10

// @f4 0x142606e40
namespace f4m_142606e40 {
// A text buffer with 1800 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer_142606e40
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[1800];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void FUN_1426074b0(const char* a_text, unsigned long long a_length);
	TextBuffer_142606e40* FUN_142606e40(const TextBuffer_142606e40& a_other);
};

TextBuffer_142606e40* TextBuffer_142606e40::FUN_142606e40(const TextBuffer_142606e40& a_other)
{
	Clear();
	FUN_1426074b0(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace f4m_142606e40

// @f4 0x142606e90
namespace f4m_142606e90 {
// A text buffer with 1800 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer_142606e90
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[1800];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void FUN_1426074b0(const char* a_text, unsigned long long a_length);
	TextBuffer_142606e90* FUN_142606e90(const TextBuffer_142606e90& a_other);
};

TextBuffer_142606e90* TextBuffer_142606e90::FUN_142606e90(const TextBuffer_142606e90& a_other)
{
	Clear();
	FUN_1426074b0(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace f4m_142606e90

// @f4 0x142606ee0
namespace f4m_142606ee0 {
// A text buffer with 1800 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer_142606ee0
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[1800];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void FUN_1426074b0(const char* a_text, unsigned long long a_length);
	TextBuffer_142606ee0* FUN_142606ee0(const TextBuffer_142606ee0& a_other);
};

TextBuffer_142606ee0* TextBuffer_142606ee0::FUN_142606ee0(const TextBuffer_142606ee0& a_other)
{
	Clear();
	FUN_1426074b0(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace f4m_142606ee0

// @f4 0x142606f30
namespace f4m_142606f30 {
void FUN_142607250(void* apThis);

void* FUN_142606f30(void* apThis)
{
	FUN_142607250(apThis);
	return apThis;
}
}   // namespace f4m_142606f30
