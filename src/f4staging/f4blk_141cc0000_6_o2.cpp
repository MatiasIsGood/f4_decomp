// src/f4staging/f4blk_141cc0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <new>

// @f4 0x141cc60c0
namespace f4m_141cc60c0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();
    const char* data;
};

struct RefStream_141cc60c0
{
    virtual void Destroy(uint32_t flags) throw();
    virtual void Pad1() throw();
    virtual void Close() throw();
    char pad08[4];
    volatile long refs;     // 0x0c
};

struct StreamPtr_141cc60c0
{
    ~StreamPtr_141cc60c0() throw()
    {
        RefStream_141cc60c0* s = stream;
        if (s)
        {
            long old = s->refs;
            long expected, desired;
            do
            {
                expected = old;
                desired = expected - 0x1000;
                old = _InterlockedCompareExchange(&s->refs, desired, expected);
            } while (old != expected);
            if ((desired & 0xfffff000) == 0)
                s->Destroy(1);
        }
    }
    RefStream_141cc60c0* stream;
};
struct BSIOStreamTraits;

namespace BSTIOStream
{
    template <class T>
    class TOStream
    {
    public:
        virtual ~TOStream() throw() {}
        StreamPtr_141cc60c0 stream;    // 0x08
        char pad10[8];
        BSFixedString_FUN_141b41e60 name;   // 0x18
    };
}

class BSOStream : public BSTIOStream::TOStream<BSIOStreamTraits>
{
public:
    virtual ~BSOStream() throw();
};

BSOStream::~BSOStream() throw()
{
    RefStream_141cc60c0* s = stream.stream;
    if (s)
    {
        long old, desired;
        do
        {
            old = s->refs;
            desired = old & 0xfffffff1;
        } while (_InterlockedCompareExchange(&s->refs, desired, old) != old);
        s->Close();
    }
}
}   // namespace f4m_141cc60c0

// @f4 0x141cc6190
namespace f4m_141cc6190 {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arRhs);
    const char* pData;
};

struct BSIOStreamTraits;

namespace BSTIOStream {

struct StreamRefCounted
{
    char pad0[0xc];
    volatile long iRefCount;

    void IncRef()
    {
        long iCur = iRefCount;
        long iExpected;
        do
        {
            iExpected = iCur;
            iCur = _InterlockedCompareExchange(&iRefCount, iExpected + 0x1000, iExpected);
        } while (iCur != iExpected);
    }
};

struct StreamPtr
{
    StreamPtr(const StreamPtr& aRhs) : p(aRhs.p) { if (aRhs.p) aRhs.p->IncRef(); }
    StreamRefCounted* p;
};

struct StreamBase
{
    StreamPtr spStream;
    bool bFlag;
    BSFixedString kName;
};

template <class T> class TIStream : public StreamBase
{
public:
    TIStream(const StreamBase& aRhs);
    virtual ~TIStream();
};

// src: PC_PDB_2019 0x141cc6190
template <class T> TIStream<T>::TIStream(const StreamBase& aRhs) : StreamBase(aRhs)
{
}

template TIStream<BSIOStreamTraits>::TIStream(const StreamBase&);

}
}   // namespace f4m_141cc6190

// @f4 0x141cc61f0
namespace f4m_141cc61f0 {
namespace BSResource {
class Stream {
public:
    virtual ~Stream();
    void IncRef() {
        long cur = refCount;
        long old;
        do {
            old = cur;
            cur = _InterlockedCompareExchange(&refCount, old + 0x1000, old);
        } while (cur != old);
    }
    uint32_t totalSize;
    volatile long refCount;
};
}

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p) { p->IncRef(); }
};

template <class T, template <class> class RefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& r) : pObj(r.pObj) {
        if (r.pObj)
            RefCount<T>::Acquire(r.pObj);
    }
    T* pObj;
};

class BSFixedString {
public:
    BSFixedString(const BSFixedString& rhs);
    void* data;
};

struct BSIOStreamTraits {
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;
    bool bValid;
    BSFixedString FileName;
};

namespace BSTIOStream {
template <class Traits>
class TOStream : public Traits {
public:
    TOStream(const Traits& aRhs);
    virtual ~TOStream();
};

// src: PC_PDB_2019 0x141cc61f0
template <class Traits>
TOStream<Traits>::TOStream(const Traits& aRhs) : Traits(aRhs)
{
}

template TOStream<BSIOStreamTraits>::TOStream(const BSIOStreamTraits& aRhs);
}
}   // namespace f4m_141cc61f0

// @f4 0x141cc6250
namespace f4m_141cc6250 {
// Stand-in for the string member at +0x10 (copied by the callee).
struct FixedStrHandle {
    void* handle;
};

// Stand-in for the refcounted target: the count lives in the upper 16 bits of refBits.
struct RefTarget {
    int32_t unk00;
    int32_t unk04;
    int32_t unk08;
    int32_t refBits;   // +0x0c
};

struct RefHandle {
    RefTarget*     target;  // +0x00
    uint8_t        flag;    // +0x08
    FixedStrHandle name;    // +0x10
};

FixedStrHandle* FUN_141b41d70(FixedStrHandle* dst, const FixedStrHandle* src);

RefHandle* FUN_141cc6250(RefHandle* dst, const RefHandle* src)
{
    dst->target = src->target;
    RefTarget* t = src->target;
    if (t != NULL) {
        uint32_t cur = (uint32_t)t->refBits;
        uint32_t exp;
        do {
            exp = cur;
            cur = (uint32_t)_InterlockedCompareExchange((long*)&t->refBits,
                                                        (long)(exp + 0x1000),
                                                        (long)exp);
        } while (cur != exp);
    }
    dst->flag = src->flag;
    FUN_141b41d70(&dst->name, &src->name);
    return dst;
}
}   // namespace f4m_141cc6250

// @f4 0x141cc6320
namespace f4m_141cc6320 {
class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();
    const char* data;
};

struct RefStream_141cc6320
{
    virtual void Destroy(uint32_t flags) throw();
    char pad08[4];
    volatile long refs;     // 0x0c
};

struct StreamPtr_141cc6320
{
    ~StreamPtr_141cc6320() throw()
    {
        RefStream_141cc6320* s = stream;
        if (s)
        {
            long old = s->refs;
            long expected, desired;
            do
            {
                expected = old;
                desired = expected - 0x1000;
                old = _InterlockedCompareExchange(&s->refs, desired, expected);
            } while (old != expected);
            if ((desired & 0xfffff000) == 0)
                s->Destroy(1);
        }
    }
    RefStream_141cc6320* stream;
};
struct BSIOStreamTraits;

namespace BSTIOStream
{
    template <class T>
    class TOStream
    {
    public:
        virtual ~TOStream() throw() {}
        StreamPtr_141cc6320 stream;    // 0x08
        char pad10[8];
        BSFixedString_FUN_141b41e60 name;   // 0x18
    };

    template class TOStream<BSIOStreamTraits>;
}

void FUN_141cc6320(BSTIOStream::TOStream<BSIOStreamTraits>* stream) throw()
{
    stream->BSTIOStream::TOStream<BSIOStreamTraits>::~TOStream();
}
}   // namespace f4m_141cc6320

// @f4 0x141cc6390
namespace f4m_141cc6390 {
// Destructor of the engine fixed string type (src: RTTI).
void FUN_141b41e60(void *self);

// Stand-in for the refcounted object held by the first member. Slot 0 is the
// virtual destructor; the count is kept in steps of 0x1000 in the high bits.
class RefCountedObject {
public:
    virtual void Release(int freeMemory);
    int unk08;
    long refCount;
};

// Stand-in holder: one refcounted pointer at +0x00 and a fixed string at +0x10.
struct RefCountedHolder {
    RefCountedObject *ref;
    int unk08;
    int unk0C;
    char name[0x10];
};

void FUN_141cc6390(RefCountedHolder *self)
{
    FUN_141b41e60(self->name);

    RefCountedObject *obj = self->ref;
    if (obj == 0) {
        return;
    }

    long expected = obj->refCount;
    long desired;
    long prev;
    do {
        prev = expected;
        desired = prev - 0x1000;
        expected = _InterlockedCompareExchange(&obj->refCount, desired, prev);
    } while (expected != prev);

    if ((desired & 0xfffff000) == 0) {
        obj->Release(1);
    }
}
}   // namespace f4m_141cc6390

// @f4 0x141cc63f0
namespace f4m_141cc63f0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();
    const char* data;
};

struct RefStream_141cc63f0
{
    virtual void Destroy(uint32_t flags) throw();
    char pad08[4];
    volatile long refs;     // 0x0c
};

struct StreamPtr_141cc63f0
{
    ~StreamPtr_141cc63f0() throw()
    {
        RefStream_141cc63f0* s = stream;
        if (s)
        {
            long old = s->refs;
            long expected, desired;
            do
            {
                expected = old;
                desired = expected - 0x1000;
                old = _InterlockedCompareExchange(&s->refs, desired, expected);
            } while (old != expected);
            if ((desired & 0xfffff000) == 0)
                s->Destroy(1);
        }
    }
    RefStream_141cc63f0* stream;
};
struct BSIOStreamTraits;

namespace BSTIOStream
{
    template <class T>
    class TIStream
    {
    public:
        virtual ~TIStream() throw() {}
        static void operator delete(void* memory) throw()
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, memory, false);
        }
        void* FUN_141cc63f0(uint32_t flags) throw();

        StreamPtr_141cc63f0 stream;    // 0x08
        char pad10[8];
        BSFixedString_FUN_141b41e60 name;   // 0x18
    };

    template <class T>
    void* TIStream<T>::FUN_141cc63f0(uint32_t flags) throw()
    {
        this->TIStream<T>::~TIStream();
        if (flags & 1)
            operator delete(this);
        return this;
    }
    template class TIStream<BSIOStreamTraits>;
}
}   // namespace f4m_141cc63f0

// @f4 0x141cc6490
namespace f4m_141cc6490 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();
    const char* data;
};

struct RefStream_141cc6490
{
    virtual void Destroy(uint32_t flags) throw();
    char pad08[4];
    volatile long refs;     // 0x0c
};

struct StreamPtr_141cc6490
{
    ~StreamPtr_141cc6490() throw()
    {
        RefStream_141cc6490* s = stream;
        if (s)
        {
            long old = s->refs;
            long expected, desired;
            do
            {
                expected = old;
                desired = expected - 0x1000;
                old = _InterlockedCompareExchange(&s->refs, desired, expected);
            } while (old != expected);
            if ((desired & 0xfffff000) == 0)
                s->Destroy(1);
        }
    }
    RefStream_141cc6490* stream;
};
struct BSIOStreamTraits;

namespace BSTIOStream
{
    template <class T>
    class TOStream
    {
    public:
        virtual ~TOStream() throw() {}
        static void operator delete(void* memory) throw()
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, memory, false);
        }
        void* FUN_141cc6490(uint32_t flags) throw();

        StreamPtr_141cc6490 stream;    // 0x08
        char pad10[8];
        BSFixedString_FUN_141b41e60 name;   // 0x18
    };

    template <class T>
    void* TOStream<T>::FUN_141cc6490(uint32_t flags) throw()
    {
        this->TOStream<T>::~TOStream();
        if (flags & 1)
            operator delete(this);
        return this;
    }
    template class TOStream<BSIOStreamTraits>;
}
}   // namespace f4m_141cc6490

// @f4 0x141cc6530
namespace f4m_141cc6530 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141cc5dc0(void*, int);

void* FUN_141cc6530(void* apArg1, int apArg2)
{
    FUN_141cc5dc0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141cc6530

// @f4 0x141cc6590
namespace f4m_141cc6590 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141cc60c0(void*, int);

void* FUN_141cc6590(void* apArg1, int apArg2)
{
    FUN_141cc60c0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141cc6590

// @f4 0x141cc6620
namespace f4m_141cc6620 {
extern unsigned char DAT_146098d50[];
extern unsigned char DAT_146098d58[];
extern unsigned char DAT_146098d60[];
extern unsigned char DAT_146098d68[];
extern unsigned char DAT_146098d70[];
void FUN_141b41e70(void*, const char*);

void FUN_141cc6620()
{
    FUN_141b41e70(DAT_146098d50, "Front");
    FUN_141b41e70(DAT_146098d58, "Rear");
    FUN_141b41e70(DAT_146098d60, "Right");
    FUN_141b41e70(DAT_146098d68, "Left");
    FUN_141b41e70(DAT_146098d70, "Other");
}
}   // namespace f4m_141cc6620

// @f4 0x141cc6690
namespace f4m_141cc6690 {
extern uint64_t DAT_146098d50[5];

uint32_t FUN_141cc6690(const uint64_t* key)
{
    uint32_t i;
    for (i = 0; i < 5; ++i)
        if (DAT_146098d50[i] == *key)
            break;
    uint32_t result = 0;
    if (i < 5)
        result = 1u << i;
    return result;
}
}   // namespace f4m_141cc6690

// @f4 0x141cc6750
namespace f4m_141cc6750 {
uint64_t FUN_141b8f960();
class DispatchInterface141cc6750_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141cc6750_58 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t FUN_141cc6750(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    FUN_141b8f960();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141cc6750_31*>(value2)->Invoke(arg1 + 0x18, 4);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    outputValue1 = 0;
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141cc6750_58*>(value6)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1), 4);
    *reinterpret_cast<uint64_t*>(value6 + 0x8) = (*reinterpret_cast<const uint64_t*>(value6 + 0x8) + callResult3);
    return callResult3;
}
}   // namespace f4m_141cc6750

// @f4 0x141cc67d0
namespace f4m_141cc67d0 {
uint64_t FUN_141b8f9f0();
class DispatchInterface141cc67d0_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141cc67d0_58 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t FUN_141cc67d0(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    FUN_141b8f9f0();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141cc67d0_31*>(value2)->Invoke(arg1 + 0x18, 4);
    outputValue1 = 0;
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141cc67d0_58*>(value7)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1), 4);
    *reinterpret_cast<uint64_t*>(value7 + 0x8) = (*reinterpret_cast<const uint64_t*>(value7 + 0x8) + callResult3);
    return callResult3;
}
}   // namespace f4m_141cc67d0

// @f4 0x141cc6850
namespace f4m_141cc6850 {
class BSFurnitureMarkerNode;

BSFurnitureMarkerNode* FUN_141cc6850(BSFurnitureMarkerNode* self)
{
    return self;
}
}   // namespace f4m_141cc6850

// @f4 0x141cc6980
namespace f4m_141cc6980 {
struct Object_141cc6980 {
    float unk00;
    float unk04;
    float unk08;
    uint64_t unk10;
    float unk18;
    uint32_t unk1c;
};

struct Reader_141cc6980 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual uint64_t unk28(void* buffer, uint32_t size) = 0;
    uint64_t position;
};

struct Stream_141cc6980 {
    uint8_t unk00[0x398];
    Reader_141cc6980* reader;
};

struct ExtraData_141cc6980 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Object_141cc6980* entries;
};

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

void FUN_141b96400(void* object, void* stream);
void FUN_14031a6a0(Object_141cc6980** entries, uint32_t count);
void FUN_141b8f960(Object_141cc6980* entry, Stream_141cc6980* stream);

void FUN_141cc6980(ExtraData_141cc6980* self, Stream_141cc6980* stream)
{
    FUN_141b96400(self, stream);

    Reader_141cc6980* reader = stream->reader;
    uint32_t count;
    reader->position += reader->unk28(&count, 4);

    if (count == 0)
        return;

    FUN_14031a6a0(&self->entries, count);

    Object_141cc6980 item;
    item.unk1c = -1;
    item.unk00 = DAT_145c08da0;
    item.unk04 = DAT_145c08da4;
    item.unk08 = DAT_145c08da8;
    item.unk10 = 0;
    item.unk18 = 0.0f;

    uint32_t index = 0;
    while (index < count) {
        FUN_141b8f960(&item, stream);

        reader = stream->reader;
        reader->position += reader->unk28(&item.unk18, 4);

        uint32_t skipped = 0;
        reader = stream->reader;
        reader->position += reader->unk28(&skipped, 4);

        Object_141cc6980* dest = &self->entries[index];
        dest->unk00 = item.unk00;
        dest->unk04 = item.unk04;
        dest->unk08 = item.unk08;
        dest->unk18 = item.unk18;
        dest->unk10 = item.unk10;
        dest->unk1c = item.unk1c;

        ++index;
    }
}
}   // namespace f4m_141cc6980

// @f4 0x141cc6af0
namespace f4m_141cc6af0 {
void FUN_141b96440();

void FUN_141cc6af0(void)
{
    FUN_141b96440();
    return;
}
}   // namespace f4m_141cc6af0

// @f4 0x141cc6b00
namespace f4m_141cc6b00 {
void FUN_141b96450();

void FUN_141cc6b00(void)
{
    FUN_141b96450();
    return;
}
}   // namespace f4m_141cc6b00

// @f4 0x141cc6b10
namespace f4m_141cc6b10 {
class StreamWriter_141cc6b10 {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual uint64_t Write(const void* buffer, uint32_t size);

    uint64_t unk08;
};

// src: RTTI
class NiStream {
public:
    uint64_t unk000, unk008, unk010, unk018;
    uint64_t unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058;
    uint64_t unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098;
    uint64_t unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8;
    uint64_t unk0e0, unk0e8, unk0f0, unk0f8;
    uint64_t unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158;
    uint64_t unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198;
    uint64_t unk1a0, unk1a8, unk1b0, unk1b8;
    uint64_t unk1c0, unk1c8, unk1d0, unk1d8;
    uint64_t unk1e0, unk1e8, unk1f0, unk1f8;
    uint64_t unk200, unk208, unk210, unk218;
    uint64_t unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258;
    uint64_t unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298;
    uint64_t unk2a0, unk2a8, unk2b0, unk2b8;
    uint64_t unk2c0, unk2c8, unk2d0, unk2d8;
    uint64_t unk2e0, unk2e8, unk2f0, unk2f8;
    uint64_t unk300, unk308, unk310, unk318;
    uint64_t unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358;
    uint64_t unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398;
    StreamWriter_141cc6b10* writer;
};

struct Marker_141cc6b10 {
    uint64_t unk00, unk08, unk10;
    uint32_t value18;
    uint32_t unk1c;
};

void FUN_141b8f9f0(Marker_141cc6b10* marker, NiStream* stream);

// src: RTTI
class NiExtraData {
public:
    uint64_t unk00, unk08, unk10;

    void SaveBinary(NiStream& stream);
};

static inline void WriteBytes(NiStream* stream, const void* buffer, uint32_t size)
{
    StreamWriter_141cc6b10* writer = stream->writer;
    writer->unk08 += writer->Write(buffer, size);
}

static inline void WriteValue(NiStream* stream, uint32_t value)
{
    WriteBytes(stream, &value, 4);
}

// src: RTTI
class BSFurnitureMarkerNode : public NiExtraData {
public:
    Marker_141cc6b10* markers;
    uint64_t unk20;
    uint32_t markerCount;

    void FUN_141cc6b10(NiStream* stream);
};

void BSFurnitureMarkerNode::FUN_141cc6b10(NiStream* stream)
{
    SaveBinary(*stream);
    uint32_t count = markerCount;
    WriteBytes(stream, &count, 4);
    for (uint32_t i = 0; i < count; i++) {
        Marker_141cc6b10* marker = &markers[i];
        FUN_141b8f9f0(marker, stream);
        WriteBytes(stream, &marker->value18, 4);
        WriteValue(stream, 0);
    }
}
}   // namespace f4m_141cc6b10

// @f4 0x141cc6be0
namespace f4m_141cc6be0 {
void FUN_141b964e0();

void FUN_141cc6be0(void)
{
    FUN_141b964e0();
    return;
}
}   // namespace f4m_141cc6be0

// @f4 0x141cc6d00
namespace f4m_141cc6d00 {
// src: PC_PDB_2019 0x141cc6d00 (BSFurnitureMarkerNode::FindBSFurnitureMarkerNode)
struct RTTIEntry
{
    void*      data;
    RTTIEntry* next;
};

struct NiObjectNET;
struct NiFixedName;

extern RTTIEntry DAT_146098d78;
extern NiFixedName DAT_146098d88;

struct ListOwner
{
    virtual void*      Unknown0();
    virtual void*      Unknown1() throw();
    virtual RTTIEntry* GetList();
};

ListOwner* FUN_141b97a10(NiObjectNET* object, NiFixedName* name) throw();

inline bool HasEntry(ListOwner* owner)
{
    RTTIEntry* entry = owner->GetList();
    if (entry != nullptr)
    {
        do
        {
            if (entry == &DAT_146098d78)
                return true;
            entry = entry->next;
        } while (entry);
    }
    return false;
}

inline ListOwner* DynamicCast(ListOwner* owner)
{
    if (!owner)
        return 0;
    return HasEntry(owner) ? owner : 0;
}

ListOwner* FUN_141cc6d00(NiObjectNET* object)
{
    ListOwner* result = 0;

    if (object)
        result = DynamicCast(FUN_141b97a10(object, &DAT_146098d88));

    return result;
}
}   // namespace f4m_141cc6d00

// @f4 0x141cc6d80
namespace f4m_141cc6d80 {
bool FUN_141b10f40(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& functor,
                   uint32_t capacity, uint32_t count, uint32_t itemSize);

struct Arr { BSTArrayHeapAllocator allocator; BSTArrayBase base; };

void FUN_141cc6d80(Arr* self, uint32_t count) {
    uint32_t need = self->base.size + count;
    uint32_t cap = self->allocator.capacity;
    if (need <= cap) return;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&self->allocator);
    FUN_141b10f40(&self->base, functor, cap, need, 0x20);
}
}   // namespace f4m_141cc6d80

// @f4 0x141cc6dc0
namespace f4m_141cc6dc0 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};
class BGSKeyword;
class BSFurnitureMarker {
public:
    NiPoint3 position;
    BGSKeyword* actorMustHaveKeyword;
    float heading;
    unsigned allowedAnimations;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0>
    void ConstructItems(unsigned, unsigned, P0);
};

template<> template<>
// src: PC_PDB_2019 0x141cc6dc0
void BSTArray<BSFurnitureMarker, BSTArrayHeapAllocator>::ConstructItems<const BSFurnitureMarker&>(
    unsigned aiStartIndex, unsigned aiCount, const BSFurnitureMarker& aP0)
{
    BSFurnitureMarker* next = static_cast<BSFurnitureMarker*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSFurnitureMarker(aP0);
}
}   // namespace f4m_141cc6dc0
