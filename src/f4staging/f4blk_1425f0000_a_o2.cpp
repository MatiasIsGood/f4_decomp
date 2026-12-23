// src/f4staging/f4blk_1425f0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <type_traits>
#include <algorithm>
#include <cstring>
#include <intrin.h>

// @f4 0x1425fa070
namespace f4m_1425fa070 {
extern void FUN_1425ec3a0(void*);
extern void FUN_1425afd50(void*);
extern void FUN_1429372a8(void*,unsigned __int64,int,void(*)(void*));
extern void FreeDefaultAlignedAllocation(void*);
namespace bnet {
class Job; template<class T> class UniquePtr;
template<class T> class IProducerConsumerQueue { public: virtual ~IProducerConsumerQueue(){} unsigned __int64 field08; };
}
struct __declspec(novtable) CompositeStorage {  unsigned __int64 field08; unsigned __int64 field10; unsigned __int64 field18; unsigned __int64 field20; unsigned __int64 field28; unsigned __int64 field30; unsigned __int64 field38; unsigned __int64 field40; unsigned __int64 field48; unsigned __int64 field50; unsigned __int64 field58; unsigned __int64 field60; unsigned __int64 field68; unsigned __int64 field70; unsigned __int64 field78; unsigned __int64 field80; unsigned __int64 field88; unsigned __int64 field90; unsigned __int64 field98; unsigned __int64 fielda0; unsigned __int64 fielda8; unsigned __int64 fieldb0; unsigned __int64 fieldb8; unsigned __int64 fieldc0; unsigned __int64 fieldc8; unsigned __int64 fieldd0; unsigned __int64 fieldd8; unsigned __int64 fielde0; virtual ~CompositeStorage(){FUN_1425ec3a0(this);} };
struct QueueEntry { unsigned __int64 field00,field08,field10,field18,field20,field28,field30,field38; };
struct Queue { bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job> > interface; QueueEntry entries[2]; ~Queue(){FUN_1429372a8(entries,sizeof(QueueEntry),2,FUN_1425afd50);} };
struct Record { CompositeStorage composite; Queue queue; };
void* FUN_1425fa070(Record* object,unsigned int flags) {
 object->~Record(); if(flags&1) FreeDefaultAlignedAllocation(object); return object;
}
}   // namespace f4m_1425fa070

// @f4 0x1425fa0f0
namespace f4m_1425fa0f0 {
void FUN_1425ec3a0(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1425fa0f0(void* apArg1, int apArg2)
{
    FUN_1425ec3a0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1425fa0f0

// @f4 0x1425fa120
namespace f4m_1425fa120 {
extern void FUN_1425ec3a0(void*);
extern void FUN_1425afd50(void*);
extern void FUN_1429372a8(void*,unsigned __int64,int,void(*)(void*));
extern void FreeDefaultAlignedAllocation(void*);
namespace bnet {
class Job; template<class T> class UniquePtr;
template<class T> class IProducerConsumerQueue { public: virtual ~IProducerConsumerQueue(){} unsigned __int64 field08; };
}
struct __declspec(novtable) CompositeStorage {  unsigned __int64 field08; unsigned __int64 field10; unsigned __int64 field18; unsigned __int64 field20; unsigned __int64 field28; unsigned __int64 field30; unsigned __int64 field38; unsigned __int64 field40; unsigned __int64 field48; unsigned __int64 field50; unsigned __int64 field58; unsigned __int64 field60; unsigned __int64 field68; unsigned __int64 field70; unsigned __int64 field78; unsigned __int64 field80; unsigned __int64 field88; unsigned __int64 field90; unsigned __int64 field98; unsigned __int64 fielda0; unsigned __int64 fielda8; unsigned __int64 fieldb0; unsigned __int64 fieldb8; unsigned __int64 fieldc0; unsigned __int64 fieldc8; unsigned __int64 fieldd0; unsigned __int64 fieldd8; unsigned __int64 fielde0; virtual ~CompositeStorage(){FUN_1425ec3a0(this);} };
struct QueueEntry { unsigned __int64 field00,field08,field10,field18,field20,field28,field30,field38; };
struct Queue { bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job> > interface; QueueEntry entries[2]; ~Queue(){FUN_1429372a8(entries,sizeof(QueueEntry),2,FUN_1425afd50);} };
struct Record { CompositeStorage composite; Queue queue; };
void* FUN_1425fa120(Record* object,unsigned int flags) {
 object->~Record(); if(flags&1) FreeDefaultAlignedAllocation(object); return object;
}
}   // namespace f4m_1425fa120

// @f4 0x1425fa1a0
namespace f4m_1425fa1a0 {
extern void FUN_1425ec3a0(void*);
extern void FUN_1425afd50(void*);
extern void FUN_1429372a8(void*,unsigned __int64,int,void(*)(void*));
extern void FreeDefaultAlignedAllocation(void*);
namespace bnet {
class Job; template<class T> class UniquePtr;
template<class T> class IProducerConsumerQueue { public: virtual ~IProducerConsumerQueue(){} unsigned __int64 field08; };
}
struct __declspec(novtable) CompositeStorage {  unsigned __int64 field08; unsigned __int64 field10; unsigned __int64 field18; unsigned __int64 field20; unsigned __int64 field28; unsigned __int64 field30; unsigned __int64 field38; unsigned __int64 field40; unsigned __int64 field48; unsigned __int64 field50; unsigned __int64 field58; unsigned __int64 field60; unsigned __int64 field68; unsigned __int64 field70; unsigned __int64 field78; unsigned __int64 field80; unsigned __int64 field88; unsigned __int64 field90; unsigned __int64 field98; unsigned __int64 fielda0; unsigned __int64 fielda8; unsigned __int64 fieldb0; unsigned __int64 fieldb8; unsigned __int64 fieldc0; unsigned __int64 fieldc8; unsigned __int64 fieldd0; unsigned __int64 fieldd8; unsigned __int64 fielde0; virtual ~CompositeStorage(){FUN_1425ec3a0(this);} };
struct QueueEntry { unsigned __int64 field00,field08,field10,field18,field20,field28,field30,field38; };
struct Queue { bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job> > interface; QueueEntry entries[2]; ~Queue(){FUN_1429372a8(entries,sizeof(QueueEntry),2,FUN_1425afd50);} };
struct Record { CompositeStorage composite; Queue queue; };
void* FUN_1425fa1a0(Record* object,unsigned int flags) {
 object->~Record(); if(flags&1) FreeDefaultAlignedAllocation(object); return object;
}
}   // namespace f4m_1425fa1a0

// @f4 0x1425fa220
namespace f4m_1425fa220 {
extern void FUN_1425ec3a0(void*);
extern void FUN_1425afd50(void*);
extern void FUN_1429372a8(void*,unsigned __int64,int,void(*)(void*));
extern void FreeDefaultAlignedAllocation(void*);
namespace bnet {
class Job; template<class T> class UniquePtr;
template<class T> class IProducerConsumerQueue { public: virtual ~IProducerConsumerQueue(){} unsigned __int64 field08; };
}
struct __declspec(novtable) CompositeStorage {  unsigned __int64 field08; unsigned __int64 field10; unsigned __int64 field18; unsigned __int64 field20; unsigned __int64 field28; unsigned __int64 field30; unsigned __int64 field38; unsigned __int64 field40; unsigned __int64 field48; unsigned __int64 field50; unsigned __int64 field58; unsigned __int64 field60; unsigned __int64 field68; unsigned __int64 field70; unsigned __int64 field78; unsigned __int64 field80; unsigned __int64 field88; unsigned __int64 field90; unsigned __int64 field98; unsigned __int64 fielda0; unsigned __int64 fielda8; unsigned __int64 fieldb0; unsigned __int64 fieldb8; unsigned __int64 fieldc0; unsigned __int64 fieldc8; unsigned __int64 fieldd0; unsigned __int64 fieldd8; unsigned __int64 fielde0; virtual ~CompositeStorage(){FUN_1425ec3a0(this);} };
struct QueueEntry { unsigned __int64 field00,field08,field10,field18,field20,field28,field30,field38; };
struct Queue { bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job> > interface; QueueEntry entries[2]; ~Queue(){FUN_1429372a8(entries,sizeof(QueueEntry),2,FUN_1425afd50);} };
struct Record { CompositeStorage composite; Queue queue; };
void* FUN_1425fa220(Record* object,unsigned int flags) {
 object->~Record(); if(flags&1) FreeDefaultAlignedAllocation(object); return object;
}
}   // namespace f4m_1425fa220

// @f4 0x1425fa2a0
namespace f4m_1425fa2a0 {
struct FUN_1425fa2a0_Owner;

struct FUN_1425fa2a0_Table
{
    void FUN_1425fa2c0(void* key, FUN_1425fa2a0_Owner** owner);
};

// Reasoned: registers this object in its table under the key.
struct FUN_1425fa2a0_Owner
{
    void FUN_1425fa2a0(void* key);

    uint8_t             unk00000[0x1a950];
    FUN_1425fa2a0_Table table; // 0x1a950
};

void FUN_1425fa2a0_Owner::FUN_1425fa2a0(void* key)
{
    FUN_1425fa2a0_Owner* self = this;
    table.FUN_1425fa2c0(key, &self);
}
}   // namespace f4m_1425fa2a0

// @f4 0x1425fa2c0
namespace f4m_1425fa2c0 {
extern void* (*DAT_1465a34b8)(size_t uiSize);

namespace bnet
{
class Job;
class Network;
class UserProcessor;

// src: reasoned from FUN_1425f8d40 (builds {object, deleter}), from the destructor FUN_1425f9d40 that the unwind
// code of this function calls (it tests the deleter, then empties the pointer) and from bnet::Network::Pick, which
// empties an element of a UniquePtr array field by field. The owning pointer, 0x10 bytes: the object at +0, the
// deleter function at +8.
template <class T>
class UniquePtr
{
public:
    UniquePtr() : m_ptr(nullptr), m_deleter(nullptr) {}
    UniquePtr(T* apPtr, void (*apDeleter)(T*)) : m_ptr(apPtr), m_deleter(apDeleter) {}

    // A copy of a non-const pointer hands the object over: the copy owns it from then on and the source is left
    // empty, as a queue entry moved out by Network::Pick is
    // Q14: the argument of IJobCollection::Submit is such a copy of the local pointer, which leaves it empty
    UniquePtr(UniquePtr& arOther) : m_ptr(arOther.m_ptr), m_deleter(arOther.m_deleter)
    {
        arOther.m_ptr = nullptr;
        arOther.m_deleter = nullptr;
    }

    ~UniquePtr()
    {
        if (m_deleter)
        {
            m_deleter(m_ptr);
            m_ptr = nullptr;
        }
    }

    T* Get() const { return m_ptr; }

private:
    T* m_ptr;
    void (*m_deleter)(T*);
};

// src: RTTI. The primary base of the flows and processors: 0x18 bytes; the IJobCollection subobject of a processor
// follows it at +0x18
class Job
{
public:
    virtual ~Job();

    void* unk08;
    void* unk10;
};

// src: RTTI. A collection of jobs. Its first slot queues a job (0x1425ecd40): it hands the owning pointer, taken
// by value, to the third slot of the object that the collection's Job slot 8 returns, then destroys the emptied
// argument
class IJobCollection
{
public:
    virtual void Submit(UniquePtr<UserProcessor> aProcessor);
};

// src: RTTI. Job at +0, IJobCollection at +0x18 (the constructor FUN_14264a1d0 stores both vtables); 0x1b8 bytes.
// The second constructor parameter points at the network pointer, which is kept at +0x1a8
class UserProcessor : public Job, public IJobCollection
{
public:
    UserProcessor(void* apUser, void* const* appNetwork);

    std::aligned_storage<0x178 - 0x20, 8>::type unk020;
    std::aligned_storage<0x188 - 0x178, 8>::type unk178; // built by FUN_14264c010 from apUser
    std::aligned_storage<0x190 - 0x188, 8>::type unk188; // built by FUN_142649ad0
    void* unk190;
    bool unk198;
    void* unk1a0;
    Network* unk1a8; // *appNetwork
    std::aligned_storage<0x1b8 - 0x1b0, 8>::type unk1b0;
};

// src: reasoned. bnet::Network (RTTI) holds the UserProcessorCollection at +0x1a950: FUN_1425fa2a0 adds 0x1a950
// to the network pointer that the global DAT_1466a3978 holds. The slot at +0x15d8 receives the job collection of
// the processor being added
class Network
{
public:
    std::aligned_storage<0x15d8, 8>::type unk000;
    IJobCollection* unk15d8;
};

// src: reasoned from the first parameter: an object whose first field is the network the processor works for
class User
{
public:
    Network* m_network;
};

// src: RTTI (??_7UserProcessorCollection@bnet@@6BJob@1@@ and ...IJobCollection@1@@): Job at +0, IJobCollection at
// +0x18
class UserProcessorCollection : public Job, public IJobCollection
{
public:
    void FUN_1425fa2c0(User* apUser, Network* const* appNetwork);
};
}

// src: reasoned from its body: calls the processor's first virtual slot with 0 and frees the memory
void FUN_1425f8e20(bnet::UserProcessor* apProcessor);

// src: reasoned from its body: wraps a processor in the owning pointer with the deleter FUN_1425f8e20.
// Q14: defined here as the game's own function rather than only declared: with its body in the file the call
// stays a call and the local pointer keeps its value across the store through the network
bnet::UniquePtr<bnet::UserProcessor> FUN_1425f8d40(bnet::UserProcessor* apProcessor)
{
    return bnet::UniquePtr<bnet::UserProcessor>(apProcessor, &FUN_1425f8e20);
}

// src: reasoned: creates the user's processor, publishes its job collection in the network's slot and queues the
// processor on this collection
void bnet::UserProcessorCollection::FUN_1425fa2c0(User* apUser, Network* const* appNetwork)
{
    UniquePtr<UserProcessor> pOwned = FUN_1425f8d40(
        new (DAT_1465a34b8(sizeof(UserProcessor))) UserProcessor(apUser, reinterpret_cast<void* const*>(appNetwork)));
    apUser->m_network->unk15d8 = pOwned.Get();
    Submit(pOwned);
}
}   // namespace f4m_1425fa2c0

// @f4 0x1425fa380
namespace f4m_1425fa380 {
extern "C" {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
void FUN_142577820(int32_t level, const char* file, const char* msg);
size_t FUN_14259b740(const char* str);
void FUN_1425fa3f0(void* self, const char* src, size_t count);
}

void FUN_1425fa380(void* self, const char* src) {
    if (!src) {
        if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
            FUN_142577820(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = FUN_14259b740(src);
    FUN_1425fa3f0(self, src, len);
}
}   // namespace f4m_1425fa380

// @f4 0x1425fa3f0
namespace f4m_1425fa3f0 {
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
        return diff ? (diff - 1) : 3;
    }

    void FUN_1425fa3f0(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[4];
};

void FixedString::FUN_1425fa3f0(const char* src, size_t count) {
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
}   // namespace f4m_1425fa3f0

// @f4 0x1425fa5e0
namespace f4m_1425fa5e0 {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern char DAT_1430383c0[];
extern void FUN_142577820(int32_t level, const char* tag, const char* msg);

struct FixedString_1425fa5e0 {
    uint64_t m_header;
    size_t m_length;
    char m_buf[0x25];

    // src: reasoned name (append character range to fixed-capacity string buffer)
    void Append(const char* src, size_t count);
};

void FixedString_1425fa5e0::Append(const char* src, size_t count) {
    if (src) {
        if (count == 0) {
            return;
        }
        if (m_length + count > static_cast<size_t>(0x24)) {
            if (DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
                FUN_142577820(4, DAT_1430383c0, "Source is bigger than available space on buffer");
            }
        }
        size_t copyLen = std::min(static_cast<size_t>(0x24) - m_length, count);
        memcpy(m_buf + m_length, src, copyLen);
        m_length += copyLen;
        m_buf[m_length] = '\0';
    } else if (count != 0) {
        if (DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
            FUN_142577820(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
    }
}
}   // namespace f4m_1425fa5e0

// @f4 0x1425fa6f0
namespace f4m_1425fa6f0 {
extern "C" {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
void FUN_142577820(int32_t level, const char* file, const char* msg);
size_t FUN_14259b740(const char* str);
void FUN_1425fa760(void* self, const char* src, size_t count);
}

void FUN_1425fa6f0(void* self, const char* src) {
    if (!src) {
        if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
            FUN_142577820(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = FUN_14259b740(src);
    FUN_1425fa760(self, src, len);
}
}   // namespace f4m_1425fa6f0

// @f4 0x1425fa760
namespace f4m_1425fa760 {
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
        return diff ? (diff - 1) : 64;
    }

    void FUN_1425fa760(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[65];
};

void FixedString::FUN_1425fa760(const char* src, size_t count) {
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
}   // namespace f4m_1425fa760

// @f4 0x1425faa10
namespace f4m_1425faa10 {
struct UniquePtr
{
    uint64_t m_pObject;
    uint64_t m_pDeleter;
};

struct Local
{
    volatile uint32_t value;
    uint32_t a;
    uint64_t b;
};

struct Caller
{
    UniquePtr FUN_1425faa10() const;
};

UniquePtr Caller::FUN_1425faa10() const
{
    Local local;
    local.value = 0;

    UniquePtr result;
    result.m_pObject = 0;
    result.m_pDeleter = 0;
    return result;
}
}   // namespace f4m_1425faa10

// @f4 0x1425faa30
namespace f4m_1425faa30 {
// Does nothing (an empty override or callback).
void FUN_1425faa30()
{
}
}   // namespace f4m_1425faa30

// @f4 0x1425faa40
namespace f4m_1425faa40 {
struct Object_1425faa40
{
    void FUN_1425faa40();

    uint8_t unk00[0x8];
    void (*callback)(void* context); // 0x08
    void* context; // 0x10
};

// Calls the callback with the context.
void Object_1425faa40::FUN_1425faa40()
{
    callback(context);
}
}   // namespace f4m_1425faa40

// @f4 0x1425faa50
namespace f4m_1425faa50 {
__declspec(noalias) void FUN_1425faee0(void*, void* __restrict);
void FUN_1425ec940(void*);
void FUN_142649b50(void*);

struct LockGuard
{
    void* mLock;

    LockGuard(void* owner) { FUN_1425faee0(owner, &mLock); }
    ~LockGuard() { if (mLock != 0) FUN_142649b50(mLock); }
};

void FUN_1425faa50(void* apArg1)
{
    LockGuard guard(apArg1);
    FUN_1425ec940(apArg1);
}
}   // namespace f4m_1425faa50

// @f4 0x1425faa90
namespace f4m_1425faa90 {
extern char DAT_142c4bb83;

struct StreamCursor_1425faa90
{
    void* unk00;
    void* unk08;
    void* unk10;
    uint64_t unk18;
    uint8_t unk20;
};

struct StreamHolder_1425faa90
{
    uint8_t unk00[0x1c7d8];
    StreamCursor_1425faa90 cursor;
};

int FUN_14259b6d0(void* buffer);
uint64_t FUN_14259b740(char* name);
void FUN_1425ab850(StreamCursor_1425faa90* cursor, char* name, uint64_t value);

void FUN_1425faa90(StreamHolder_1425faa90* holder)
{
    StreamCursor_1425faa90* cursor = &holder->cursor;
    void* source = cursor->unk00;
    if (cursor->unk10 == source)
    {
        source = &cursor->unk20;
    }

    if (FUN_14259b6d0(source) != 0)
    {
        return;
    }

    uint8_t* flag = &cursor->unk20;
    cursor->unk18 = 0;
    *flag = 0;
    cursor->unk08 = cursor->unk00;

    char* name = &DAT_142c4bb83;
    uint64_t hash = FUN_14259b740(name);
    FUN_1425ab850(cursor, name, hash);
}
}   // namespace f4m_1425faa90

// @f4 0x1425faaf0
namespace f4m_1425faaf0 {
class CallbackWrapper_1425faaf0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590ef0
{
public:
    ~FUN_142590ef0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_1425faaf0Ptr
{
public:
    ~CallbackWrapper_1425faaf0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_1425faaf0* m_ptr;
    void (*m_deleter)(CallbackWrapper_1425faaf0*);
};

CallbackWrapper_1425faaf0Ptr FUN_1425f8c00(const CallbackWrapper_1425faaf0& source);
FUN_142590ef0 FUN_1425f9070(CallbackWrapper_1425faaf0Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x1425faaf0.
class CallbackWrapper_1425faaf0
{
public:
    virtual FUN_142590ef0 Clone() const;
};

// src: PDB 1.10.155 0x1425faaf0
FUN_142590ef0 CallbackWrapper_1425faaf0::Clone() const
{
    return FUN_1425f9070(FUN_1425f8c00(*this));
}
}   // namespace f4m_1425faaf0

// @f4 0x1425fab50
namespace f4m_1425fab50 {
class FUN_1425fab50_Part
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual int64_t GetSize(); // 0x28
};

// Reasoned: the part's size (virtual 0x38 then 0x28) plus the extra size (0x38).
class FUN_1425fab50_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual FUN_1425fab50_Part* GetPart(); // 0x38

    int64_t FUN_1425fab50();

    uint8_t unk08[0x30];
    int64_t extra; // 0x38
};

int64_t FUN_1425fab50_Object::FUN_1425fab50()
{
    FUN_1425fab50_Part* part = GetPart();
    int64_t e = extra;
    return part->GetSize() + e;
}
}   // namespace f4m_1425fab50

// @f4 0x1425fab80
namespace f4m_1425fab80 {
extern "C" __declspec(noalias) void FUN_1425faee0(void* self, void* __restrict out);
extern "C" void FUN_1425ecbc0(void* self);
extern "C" void FUN_142649b50(void* lock);

struct Guard {
    void* state;
    Guard(void* self) { FUN_1425faee0(self, &state); }
    ~Guard() { if (state) FUN_142649b50(state); }
};

void FUN_1425fab80(void* self)
{
    Guard guard(self);
    try {
        FUN_1425ecbc0(self);
    } catch (...) {
    }
}
}   // namespace f4m_1425fab80

// @f4 0x1425fabc0
namespace f4m_1425fabc0 {
void FUN_1425faf10(const void* self, void* lock);
bool FUN_1425ecc30(const void* self);
void FUN_142649b60(void* lockPtr);

namespace bnet {
    namespace ta {
        struct ThreadSafe {};
    }

    namespace _detail {
        struct ScopedLock {
            void* ptr;
            ScopedLock(const void* owner) {
                FUN_1425faf10(owner, this);
            }
            ~ScopedLock() {
                if (ptr != nullptr) {
                    FUN_142649b60(ptr);
                }
            }
        };

        template <class T>
        class implComposite {
        public:
            virtual void v0() = 0;
            virtual void v1() = 0;
            virtual void v2() = 0;
            virtual void v3() = 0;
            virtual void v4() = 0;
            // src: RTTI (virtual slot 5 on bnet::_detail::implComposite<bnet::ta::ThreadSafe>)
            virtual bool FUN_1425fabc0();
        };

        template <class T>
        bool implComposite<T>::FUN_1425fabc0() {
            ScopedLock lock(this);
            return FUN_1425ecc30(this);
        }
    }
}

template bool bnet::_detail::implComposite<bnet::ta::ThreadSafe>::FUN_1425fabc0();
}   // namespace f4m_1425fabc0

// @f4 0x1425fac00
namespace f4m_1425fac00 {
struct Guard;
struct Record { unsigned __int64 field00; unsigned __int64 field08; unsigned int field10; long count; };
extern void FUN_1425faf10(Record*,Guard*);
extern bool FUN_1425ecc30(Record*);
extern void FUN_142649b60(void*);
struct Guard { void* lock; Guard(Record* object) { FUN_1425faf10(object,this); } ~Guard() { if(lock) FUN_142649b60(lock); } };
bool FUN_1425fac00(Record* object) {
 bool result;
 { Guard guard(object); result=FUN_1425ecc30(object); }
 return result && _InterlockedOr(&object->count,0) != 0;
}
}   // namespace f4m_1425fac00

// @f4 0x1425fac70
namespace f4m_1425fac70 {
struct Guard; class Record;
struct Entry { void* job; unsigned __int64 state; };
extern void FUN_1425faee0(Record*,Guard*);
extern void FUN_1425ecc80(Record*);
extern void FUN_142649b50(void*);
extern Entry* FUN_1425ecc90(Record*);
extern void FUN_142642890(void*);
struct Guard { void* lock; Guard(Record* r){FUN_1425faee0(r,this);} ~Guard(){if(lock) FUN_142649b50(lock);} };
class Record { public:
 virtual void method0(); virtual void method1(); virtual void method2(); virtual void method3(); virtual void method4(); virtual void method5(); virtual void Finish();
 unsigned __int64 field08,field10,field18; Entry* first; Entry* allocation; unsigned __int64 field30,field38; Entry local[1];
};
void FUN_1425fac70(Record* object) {
 { Guard guard(object); FUN_1425ecc80(object); }
 Entry* item=object->first==object->allocation ? object->local : object->first;
 for(;item!=FUN_1425ecc90(object);++item) FUN_142642890(item->job);
 object->Finish();
}
}   // namespace f4m_1425fac70

// @f4 0x1425fad00
namespace f4m_1425fad00 {
extern "C" __declspec(noalias) void FUN_1425faee0(void* self, void* __restrict out);
extern "C" unsigned int FUN_1425ecc80(void* self);
extern "C" void FUN_142649b50(void* lock);

struct Guard {
    void* state;
    Guard(void* self) { FUN_1425faee0(self, &state); }
    ~Guard() { if (state) FUN_142649b50(state); }
};

void FUN_1425fad00(void* self)
{
    Guard guard(self);
    try {
        FUN_1425ecc80(self);
    } catch (...) {
    }
}
}   // namespace f4m_1425fad00

// @f4 0x1425fada0
namespace f4m_1425fada0 {
extern int64_t DAT_1438b6b38;

struct FUN_1425fada0_Seconds
{
    FUN_1425fada0_Seconds() {}
    FUN_1425fada0_Seconds(const FUN_1425fada0_Seconds& o) : value(o.value) {}
    double value;
};

// Reasoned: the elapsed time in seconds (milliseconds / 1000).
struct FUN_1425fada0_Clock
{
    FUN_1425fada0_Seconds FUN_1425fada0() const;
};

FUN_1425fada0_Seconds FUN_1425fada0_Clock::FUN_1425fada0() const
{
    int64_t perSecond = 1000;
    FUN_1425fada0_Seconds s;
    s.value = (double)DAT_1438b6b38 / (double)perSecond;
    return s;
}
}   // namespace f4m_1425fada0

// @f4 0x1425fadd0
namespace f4m_1425fadd0 {
struct Obj {
    char m_pad_0x0[0x350];
    int m_value;
};

int FUN_1425fadd0(Obj* self) { return self->m_value; }
}   // namespace f4m_1425fadd0

// @f4 0x1425fade0
namespace f4m_1425fade0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1425fade0(Obj* self) { return (Obj*)((char*)self + 0xe8); }
}   // namespace f4m_1425fade0

// @f4 0x1425fadf0
namespace f4m_1425fadf0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1425fadf0(Obj* self) { return (Obj*)((char*)self + 0xe8); }
}   // namespace f4m_1425fadf0

// @f4 0x1425fae00
namespace f4m_1425fae00 {
// FUN_1425fae00: whether the 64-bit count at +0x1D8 is above zero.
// src: reasoned (name unknown)
struct Object_1425fae00 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t count;  // 1D8

    bool FUN_1425fae00();
};

bool Object_1425fae00::FUN_1425fae00()
{
    return count > 0;
}
}   // namespace f4m_1425fae00

// @f4 0x1425fae10
namespace f4m_1425fae10 {
// The part of an object's virtual table this routine reaches.  src: reasoned name
struct Vtbl
{
    char pad000[0x28];
    size_t (*m_pfn28)(void* aSelf);  // 0x28
    char pad030[0x08];
    void* (*m_pfn38)(void* aSelf);   // 0x38
};

// The object being measured.  src: reasoned name
struct Self
{
    Vtbl* m_pVtbl;  // 0x00
    char pad008[0x30];
    size_t m_p38;   // 0x38
};

// Reports whether the measured size is non-zero.
// src: reasoned name
bool FUN_1425fae10(Self* self)
{
    void* obj = self->m_pVtbl->m_pfn38(self);
    size_t offset = self->m_p38;
    size_t value = ((Vtbl*)*(void**)obj)->m_pfn28(obj);
    return (value + offset) != 0;
}
}   // namespace f4m_1425fae10

// @f4 0x1425fae40
namespace f4m_1425fae40 {
struct Node
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct SubObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual Node* unknown010();
    virtual void unknown018();
    virtual bool unknown020();
};

struct BigObject
{
    uint8_t unknown000[0x450];
    SubObject unknown450;
};

bool FUN_1425fae40(BigObject* object)
{
    SubObject* sub = &object->unknown450;
    if (sub->unknown020())
    {
        Node* node = sub->unknown010();
        if (node->unknown000 == node->unknown008)
            return false;
    }
    return true;
}
}   // namespace f4m_1425fae40

// @f4 0x1425faee0
namespace f4m_1425faee0 {
extern "C" void FUN_142649af0(void* apLock);

struct Mutex { char pad00[8]; };
struct Holder { char pad00[0xe0]; Mutex lock; };
struct Result { Mutex* ptr; };

struct ZeroLocal { volatile int value; char pad[12]; };

// src: PDB 1.10.155
Result* FUN_1425faee0(Holder* self, Result* out)
{
    Mutex* lock = &self->lock;
    ZeroLocal zero;
    zero.value = 0;
    out->ptr = lock;
    if (lock != 0)
        FUN_142649af0(lock);
    return out;
}
}   // namespace f4m_1425faee0

// @f4 0x1425faf10
namespace f4m_1425faf10 {
extern "C" void FUN_142649b00(void* apLock);

struct Mutex { char pad00[8]; };
struct Holder { char pad00[0xe0]; Mutex lock; };
struct Result { Mutex* ptr; };

struct ZeroLocal { volatile int value; char pad[12]; };

// src: PDB 1.10.155
Result* FUN_1425faf10(Holder* self, Result* out)
{
    Mutex* lock = &self->lock;
    ZeroLocal zero;
    zero.value = 0;
    out->ptr = lock;
    if (lock != 0)
        FUN_142649b00(lock);
    return out;
}
}   // namespace f4m_1425faf10

// @f4 0x1425fafc0
namespace f4m_1425fafc0 {
class CallbackWrapper_1425fafc0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590ef0
{
public:
    ~FUN_142590ef0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_1425fafc0Ptr
{
public:
    ~CallbackWrapper_1425fafc0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_1425fafc0* m_ptr;
    void (*m_deleter)(CallbackWrapper_1425fafc0*);
};

CallbackWrapper_1425fafc0Ptr FUN_1425f8ca0(CallbackWrapper_1425fafc0& source);
FUN_142590ef0 FUN_1425f9070(CallbackWrapper_1425fafc0Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x1425fafc0.
class CallbackWrapper_1425fafc0
{
public:
    virtual FUN_142590ef0 MakePtr();
};

// src: PDB 1.10.155 0x1425fafc0
FUN_142590ef0 CallbackWrapper_1425fafc0::MakePtr()
{
    return FUN_1425f9070(FUN_1425f8ca0(*this));
}
}   // namespace f4m_1425fafc0
