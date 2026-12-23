// src/f4staging/f4blk_142610000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <algorithm>
#include <cstring>
#include <memory>

// @f4 0x142612020
namespace f4m_142612020 {
struct BufferRange
{
    char* begin;
    char* end;
    char* capacityEnd;
};

extern void (*DAT_1465a34c0)(void* buffer);

void FUN_142612020(BufferRange* range)
{
    if (range->begin)
    {
        DAT_1465a34c0(range->begin);
        range->begin = 0;
        range->end = 0;
        range->capacityEnd = 0;
    }
}
}   // namespace f4m_142612020

// @f4 0x142612050
namespace f4m_142612050 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_142612050(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142612050

// @f4 0x142612080
namespace f4m_142612080 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_142612080(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142612080

// @f4 0x1426120b0
namespace f4m_1426120b0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_1426120b0(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1426120b0

// @f4 0x1426120e0
namespace f4m_1426120e0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1426120e0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426120e0

// @f4 0x142612120
namespace f4m_142612120 {
struct Details;

__int64 __fastcall FUN_142612150(Details* self);
__int64 __fastcall FUN_1426121d0(Details* self);

struct Details {
    char pad[0x238];
    int state;
};

// bnet::VCCS::Fulfillment::Details::~Details  // src: PDB 1.10.155
void __fastcall FUN_142612120(Details* self) {
    int state = self->state;
    if (state != 0x7FFFFFFF) {
        switch (state) {
            case 0: FUN_142612150(self); break;
            case 1: FUN_1426121d0(self); break;
        }
    }
}
}   // namespace f4m_142612120

// @f4 0x142612150
namespace f4m_142612150 {
extern uint64_t (*DAT_1465a34c0)(uint64_t);

void FUN_142612150(uint64_t arg1)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x1e8);
    if (!(value131 == 0)) {
        DAT_1465a34c0(value131);
        *reinterpret_cast<uint64_t*>(arg1 + 0x1e8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x1f0) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x1f8) = static_cast<uint64_t>(0);
    }
    const uint64_t value541 = *reinterpret_cast<const uint64_t*>(arg1 + 0x68);
    if (!(value541 == 0)) {
        DAT_1465a34c0(value541);
        *reinterpret_cast<uint64_t*>(arg1 + 0x68) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x70) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x78) = static_cast<uint64_t>(0);
    }
    const uint64_t value811 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value811 == 0)) {
        DAT_1465a34c0(value811);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x18) = static_cast<uint64_t>(0);
    }
}
}   // namespace f4m_142612150

// @f4 0x1426121d0
namespace f4m_1426121d0 {
extern uint64_t (*DAT_1465a34c0)(uint64_t);

void FUN_1426121d0(uint64_t arg1)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x68);
    if (!(value131 == 0)) {
        DAT_1465a34c0(value131);
        *reinterpret_cast<uint64_t*>(arg1 + 0x68) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x70) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x78) = static_cast<uint64_t>(0);
    }
    const uint64_t value421 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (!(value421 == 0)) {
        DAT_1465a34c0(value421);
        *reinterpret_cast<uint64_t*>(arg1 + 0x30) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x38) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x40) = static_cast<uint64_t>(0);
    }
    const uint64_t value691 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value691 == 0)) {
        DAT_1465a34c0(value691);
        *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    }
}
}   // namespace f4m_1426121d0

// @f4 0x142612240
namespace f4m_142612240 {
// src: reasoned -- tagged record; state at +0x238 selects destructor and
// copy-constructor variants in this assignment operator.
struct Record {
    char m_pad[0x238];
    int  m_state;
};
extern "C" {
    void FUN_142612150(void* p);
    void FUN_1426121d0(void* p);
}
struct StringRecord_142611f30 {
    char m_pad[0x230];
    StringRecord_142611f30(const StringRecord_142611f30& other);
};
namespace FUN_142611de0 { struct Obj { Obj(const Obj& other); }; }

enum { INVALID_STATE = 0x7fffffff };

Record* FUN_142612240(Record* self, const Record* src)
{
    if (self->m_state != INVALID_STATE) {
        switch (self->m_state) {
        case 0: FUN_142612150(self); break;
        case 1: FUN_1426121d0(self); break;
        }
    }
    int state = src->m_state;
    self->m_state = state;
    if (state != INVALID_STATE) {
        switch (state) {
        case 0: { void* q = self; new (q) FUN_142611de0::Obj(*(const FUN_142611de0::Obj*)src); (void)q; } break;
        case 1: { void* q = self; new (q) StringRecord_142611f30(*(const StringRecord_142611f30*)src); (void)q; } break;
        }
    }
    return self;
}
}   // namespace f4m_142612240

// @f4 0x1426122e0
namespace f4m_1426122e0 {
// src: reasoned -- tagged record; state at +0x238 selects destructor and
// copy-constructor variants in this assignment operator.
struct Record {
    char m_pad[0x238];
    int  m_state;
};
extern "C" {
    void FUN_142612150(void* p);
    void FUN_1426121d0(void* p);
}
struct StringRecord_142611f30 {
    char m_pad[0x230];
    StringRecord_142611f30(const StringRecord_142611f30& other);
};
namespace FUN_142611de0 { struct Obj { Obj(const Obj& other); }; }

enum { INVALID_STATE = 0x7fffffff };

Record* FUN_1426122e0(Record* self, const Record* src)
{
    if (self->m_state != INVALID_STATE) {
        switch (self->m_state) {
        case 0: FUN_142612150(self); break;
        case 1: FUN_1426121d0(self); break;
        }
    }
    int state = src->m_state;
    self->m_state = state;
    if (state != INVALID_STATE) {
        switch (state) {
        case 0: { void* q = self; new (q) FUN_142611de0::Obj(*(const FUN_142611de0::Obj*)src); (void)q; } break;
        case 1: { void* q = self; new (q) StringRecord_142611f30(*(const StringRecord_142611f30*)src); (void)q; } break;
        }
    }
    return self;
}
}   // namespace f4m_1426122e0

// @f4 0x142612380
namespace f4m_142612380 {
void FUN_142612150(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142612380(void* apArg1, int apArg2)
{
    FUN_142612150(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142612380

// @f4 0x1426123b0
namespace f4m_1426123b0 {
void FUN_1426121d0(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1426123b0(void* apArg1, int apArg2)
{
    FUN_1426121d0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1426123b0

// @f4 0x1426123e0
namespace f4m_1426123e0 {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern char DAT_1430383c0[];
extern void FUN_142577820(int32_t level, const char* tag, const char* msg);

struct DynFixedString_1426123e0 {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x10];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0xf);
    }

    // src: reasoned name (append character range to inline-or-heap fixed string)
    void Append(const char* src, size_t count);
};

extern void FUN_14259b0e0(DynFixedString_1426123e0* self, size_t needed);

void DynFixedString_1426123e0::Append(const char* src, size_t count) {
    if (src) {
        if (count == 0) {
            return;
        }
        bool isHeap = (m_heapEnd - m_heapStart) != 0;
        size_t newLen = m_length + count;
        if (isHeap || newLen > Capacity()) {
            FUN_14259b0e0(this, newLen + 1);
            if (!isHeap) {
                memcpy(m_heapStart, m_inlineBuf, m_length + 1);
                m_inlineBuf[0] = '\0';
            }
            memcpy(m_heapStart + m_length, src, count);
            m_heapStart[newLen] = '\0';
            m_length = newLen;
        } else {
            size_t copyLen = std::min(Capacity() - m_length, count);
            memcpy(m_inlineBuf + m_length, src, copyLen);
            m_length += copyLen;
            m_inlineBuf[m_length] = '\0';
        }
    } else if (count != 0) {
        if (DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
            FUN_142577820(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
    }
}
}   // namespace f4m_1426123e0

// @f4 0x142612520
namespace f4m_142612520 {
extern "C" {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];
void FUN_142577820(int32_t level, const char* file, const char* msg);
void FUN_14259b0e0(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
        FUN_142577820(4, DAT_1430383c0, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 79;
    }

    void FUN_142612520(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[80];
};

void FixedString::FUN_142612520(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                FUN_14259b0e0(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(DAT_14303b180);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace f4m_142612520

// @f4 0x142612800
namespace f4m_142612800 {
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

void* FUN_142612800(void* self, const char* ref)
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
}   // namespace f4m_142612800

// @f4 0x1426128e0
namespace f4m_1426128e0 {
void operator delete(void*, void*) throw();

namespace bnet {
class AsyncOperationProxy {
public:
    void* value;
    ~AsyncOperationProxy();
};
}

extern void* (*DAT_1465a34b8)(size_t size);   // bnet allocator hook
extern void (*DAT_1465a34c0)(void* memory);   // bnet free hook

// Empty tag object (no data).
struct Tag_142612a10 {
    char* FUN_14264bc40() const;
};

class UpdateFirstPartyEntitlementRequest {
public:
    UpdateFirstPartyEntitlementRequest(void* target, void* tag, unsigned int id, void* data, void* context, void* data2);
    static void* operator new(size_t size, void* memory) { return memory; }
    char storage[0x22668];
};

struct JobHolder_142612a10 {
    ~JobHolder_142612a10()
    {
        if (destroy)
            destroy(object);
    }
    void* object;
    void (*destroy)(void*);
};

struct JobPtr_142612a10 {
    JobPtr_142612a10(JobHolder_142612a10&& other) : object(other.object), destroy(other.destroy)
    {
        other.object = 0;
        other.destroy = 0;
    }
    ~JobPtr_142612a10()
    {
        if (destroy)
            destroy(object);
        object = 0;
    }
    void* object;
    void (*destroy)(void*);
};



struct Service_142612a10 {
    bnet::AsyncOperationProxy FUN_1425f5910(JobPtr_142612a10&& job);
};

extern Service_142612a10* DAT_1466a3978;

uint32_t FUN_1425de000();
void* FUN_1425df9b0(void* source);
JobHolder_142612a10 FUN_142611870(UpdateFirstPartyEntitlementRequest* job);

bnet::AsyncOperationProxy FUN_1426128e0(void* source, void* data, void* data2)
{
    Tag_142612a10 tag;
    char* base = tag.FUN_14264bc40();
    void* context = base + 0xb0;
    uint32_t id = FUN_1425de000();
    void* target = FUN_1425df9b0(source);
    void* memory = DAT_1465a34b8(sizeof(UpdateFirstPartyEntitlementRequest));
    return DAT_1466a3978->FUN_1425f5910(FUN_142611870(new (memory) UpdateFirstPartyEntitlementRequest(target, &tag, id, data, context, data2)));
}
}   // namespace f4m_1426128e0

// @f4 0x142612a10
namespace f4m_142612a10 {
void operator delete(void*, void*) throw();

namespace bnet {
class AsyncOperationProxy {
public:
    void* value;
    ~AsyncOperationProxy();
};
}

extern void* (*DAT_1465a34b8)(size_t size);   // bnet allocator hook
extern void (*DAT_1465a34c0)(void* memory);   // bnet free hook

// Empty tag object (no data).
struct Tag_142612a10 {
    char* FUN_14264bc40() const;
};

class Job_FUN_14268a6c0 {
public:
    Job_FUN_14268a6c0(void* target, const Tag_142612a10& tag, uint32_t id, void* context, void* data);
    static void* operator new(size_t size, void* memory) { return memory; }
    char storage[0x22668];
};

struct JobHolder_142612a10 {
    ~JobHolder_142612a10()
    {
        if (destroy)
            destroy(object);
    }
    void* object;
    void (*destroy)(void*);
};

struct JobPtr_142612a10 {
    JobPtr_142612a10(JobHolder_142612a10&& other) : object(other.object), destroy(other.destroy)
    {
        other.object = 0;
        other.destroy = 0;
    }
    ~JobPtr_142612a10()
    {
        if (destroy)
            destroy(object);
        object = 0;
    }
    void* object;
    void (*destroy)(void*);
};



struct Service_142612a10 {
    bnet::AsyncOperationProxy FUN_1425f5910(JobPtr_142612a10&& job);
};

extern Service_142612a10* DAT_1466a3978;

uint32_t FUN_1425de000();
void* FUN_1425df9b0(void* source);
JobHolder_142612a10 FUN_142611870(Job_FUN_14268a6c0* job);

bnet::AsyncOperationProxy FUN_142612a10(void* source, void* data)
{
    Tag_142612a10 tag;
    char* base = tag.FUN_14264bc40();
    void* context = base + 0xb0;
    uint32_t id = FUN_1425de000();
    void* target = FUN_1425df9b0(source);
    void* memory = DAT_1465a34b8(sizeof(Job_FUN_14268a6c0));
    return DAT_1466a3978->FUN_1425f5910(FUN_142611870(new (memory) Job_FUN_14268a6c0(target, tag, id, context, data)));
}
}   // namespace f4m_142612a10

// @f4 0x142612b90
namespace f4m_142612b90 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142612b90(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142612b90

// @f4 0x142612c50
namespace f4m_142612c50 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142612d30(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_142612c50(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142612d30);
}
}   // namespace f4m_142612c50

// @f4 0x142612c80
namespace f4m_142612c80 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142612d60(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_142612c80(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142612d60);
}
}   // namespace f4m_142612c80

// @f4 0x142612cd0
namespace f4m_142612cd0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142612cd0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142612cd0

// @f4 0x142612d00
namespace f4m_142612d00 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142612d00(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142612d00

// @f4 0x142612d30
namespace f4m_142612d30 {
// Polymorphic object allocated through a replaceable free hook.
class HookedObject
{
public:
    virtual ~HookedObject();
};

extern void (*DAT_1465a34c0)(void* memory);

// Destroys the object and hands its memory to the free hook.
void FUN_142612d30(HookedObject* object)
{
    if (object)
    {
        object->~HookedObject();
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142612d30

// @f4 0x142612d60
namespace f4m_142612d60 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142612d60(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142612d60

// @f4 0x142612d90
namespace f4m_142612d90 {
extern void* (*DAT_1465a34b8)(size_t);
// Opaque request type; its constructor is known by address and the caller supplies the full allocation extent.
class _FUN_14268b730 { public: _FUN_14268b730(void*,void*,void*,bool,void*); };
_FUN_14268b730* FUN_142612d90(void* first,void* const& second,void* const& third,const bool& fourth,void* fifth) {
 return new(DAT_1465a34b8(0x22668)) _FUN_14268b730(first,second,third,fourth,fifth);
}
}   // namespace f4m_142612d90

// @f4 0x142612e20
namespace f4m_142612e20 {
extern void* (*DAT_1465a34b8)(size_t);
class _FUN_14268b640 { public: _FUN_14268b640(void*,void*,void*,void*); };
_FUN_14268b640* FUN_142612e20(void* first,void* const& second,void* const& third,void* fourth) {
 return new(DAT_1465a34b8(0x22668)) _FUN_14268b640(first,second,third,fourth);
}
}   // namespace f4m_142612e20

// @f4 0x142612ea0
namespace f4m_142612ea0 {
// src: reasoned. Bethesda.net factory: allocates a VCCS catalog GetItem request job (0x22668 bytes) through the
// library's allocation hook and constructs it from the session, the item id, the count, the flag and the listener.
// The request's constructor is unnamed in the symbol map (its vtable is ??_7GetItemRequest@Catalog@VCCS@bnet@@6B@),
// so the class sits in a FUN_<address> namespace.

extern void* (*DAT_1465a34b8)(unsigned __int64 size);   // bnet allocation hook

namespace bnet
{
    namespace FUN_14268b920
    {
        // The catalog GetItem request job; its constructor is unnamed in the symbol map.
        struct GetItemRequest
        {
            GetItemRequest(void* apSession, const char* apItemId, int aiCount, bool abFlag, void* apListener);

            char data[0x22668];
        };
    }
    using FUN_14268b920::GetItemRequest;

    GetItemRequest* FUN_142612ea0(void* apSession, const char* const& arItemId, const int& arCount, const bool& arFlag,
                                  void* apListener)
    {
        return new (DAT_1465a34b8(sizeof(GetItemRequest))) GetItemRequest(apSession, arItemId, arCount, arFlag, apListener);
    }
}
}   // namespace f4m_142612ea0

// @f4 0x142612f30
namespace f4m_142612f30 {
extern "C" void* (*DAT_1465a34b8)(unsigned int);
struct _FUN_14268b830
{
    char storage[0x22668];
    static void* operator new(unsigned __int64 n, void* p) { return p; }
    static void operator delete(void* p, void*) {}
    _FUN_14268b830(void*, void*, unsigned int, void*);
};
_FUN_14268b830* FUN_142612f30(void* a1, void** a2, unsigned int* a3, void* a4)
{
    return new (DAT_1465a34b8(0x22668u)) _FUN_14268b830(a1, *a2, *a3, a4);
}
}   // namespace f4m_142612f30

// @f4 0x142612fb0
namespace f4m_142612fb0 {
// src: PC_PDB_2019 (custom allocator and construction helper)
extern "C" void* (*DAT_1465a34b8)(unsigned int);

struct _FUN_14268bb00
{
    char storage[0x22668];
    static void* operator new(unsigned __int64 n, void* p) { return p; }
    static void operator delete(void* p, void*) {}
    _FUN_14268bb00(void*, unsigned int, unsigned char, void*);
};

// FUN_142612fb0: real name unknown (flagged: Q9).
_FUN_14268bb00* FUN_142612fb0(void* a1, unsigned int* a2, unsigned char* a3, void* a4)
{
    return new (DAT_1465a34b8(0x22668u)) _FUN_14268bb00(a1, *a2, *a3, a4);
}
}   // namespace f4m_142612fb0
