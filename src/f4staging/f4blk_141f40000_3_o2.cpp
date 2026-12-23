// src/f4staging/f4blk_141f40000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141f43060
namespace f4m_141f43060 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_141f42f20(uint64_t, uint64_t);

void FUN_141f43060(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x90));
  if (value1 == 0) {
    return;
  }
  FUN_141f42f20((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141f43060

// @f4 0x141f433d0
namespace f4m_141f433d0 {
class hkBaseObject { public: virtual ~hkBaseObject() {} };
class __declspec(novtable) hkReferencedObject : public hkBaseObject {
public:
    virtual ~hkReferencedObject() {}
    virtual void v1();
    virtual void v2();
    virtual void deleteThisReferencedObject() const;   // 18
    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld + 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
        }
    }
    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld - 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
            if (static_cast<uint16_t>(lNew) == 0)
                deleteThisReferencedObject();
        }
    }
    union {
        mutable long m_refCountWord;
        struct { uint16_t m_referenceCount; uint16_t m_memSizeAndFlags; };
    };
};
template <class T>
class hkRefPtr {
public:
    __forceinline hkRefPtr& operator=(T* e) {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    T* m_pntr;
};
class hkaAnimatedSkeleton : public hkReferencedObject {};
class hkbAnimatedSkeletonGenerator {
public:
    void setAnimatedSkeleton(hkaAnimatedSkeleton* animatedSkeleton);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    hkRefPtr<hkaAnimatedSkeleton> m_animatedSkeleton;   // 88
};

// src: PC_PDB_2019 0x141f433d0
void hkbAnimatedSkeletonGenerator::setAnimatedSkeleton(hkaAnimatedSkeleton* animatedSkeleton) {
    m_animatedSkeleton = animatedSkeleton;
}
}   // namespace f4m_141f433d0

// @f4 0x141f43460
namespace f4m_141f43460 {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkbNode_FUN_1418bb890
{
public:
    hkbNode_FUN_1418bb890(hkFinishLoadedObjectFlag flag) throw();
    virtual void Update();
protected:
    unsigned char nodeState[0x50 - 8];
};

class hkbGeneratorPartitionInfo_FUN_141872490
{
public:
    hkbGeneratorPartitionInfo_FUN_141872490() throw();
    unsigned char info[0x38];
};

// src: RTTI.
class hkbGenerator : public hkbNode_FUN_1418bb890
{
public:
    hkbGenerator(hkFinishLoadedObjectFlag flag) throw() : hkbNode_FUN_1418bb890(flag) {}
    virtual void Update();
protected:
    hkbGeneratorPartitionInfo_FUN_141872490 m_partitionInfo;    // 0x50
};

// src: RTTI.
class hkbAnimatedSkeletonGenerator : public hkbGenerator
{
public:
    hkbAnimatedSkeletonGenerator(hkFinishLoadedObjectFlag flag) throw();
    virtual void Update();
    void* m_animatedSkeleton;   // 0x88
};

// src: PC_PDB_2019 0x141f43460
hkbAnimatedSkeletonGenerator::hkbAnimatedSkeletonGenerator(hkFinishLoadedObjectFlag flag) throw()
    : hkbGenerator(flag), m_animatedSkeleton(0)
{
    if (flag.m_finishing)
        nodeState[0x3b] = 0xe;
}
}   // namespace f4m_141f43460

// @f4 0x141f43500
namespace f4m_141f43500 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141f43500 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141f43500();
};

hkRefPtr_141f43500::~hkRefPtr_141f43500() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141f43500

// @f4 0x141f435c0
namespace f4m_141f435c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* m_heap;   // 58
};

class hkbGenerator {
public:
    virtual ~hkbGenerator();
};
class hkbAnimatedSkeletonGenerator : public hkbGenerator {
public:
    static void* operator new(size_t nbytes);
};

// src: PC_PDB_2019 0x141f435c0 (HK_DECLARE_CLASS_ALLOCATOR new)
void* hkbAnimatedSkeletonGenerator::operator new(size_t nbytes) {
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141f435c0

// @f4 0x141f435f0
namespace f4m_141f435f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141f435f0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f435f0

// @f4 0x141f43640
namespace f4m_141f43640 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_141f43640 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141f43640
template <>
void hkRefPtr<Obj_141f43640>::operator=(Obj_141f43640* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141f43640

// @f4 0x141f436e0
namespace f4m_141f436e0 {
extern void* (__stdcall *DAT_142c175d0)(unsigned long index);   // TlsGetValue import slot

extern unsigned long DAT_145b02960;     // hkMemoryRouter TLS index

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)DAT_142c175d0(DAT_145b02960); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class __declspec(novtable) hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long* refAndSize = (long*)&m_referenceCount;
            long expected;
            long updated;
            do
            {
                expected = *refAndSize;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(refAndSize, updated, expected) != expected);
            unsigned int count = updated & 0xffff;
            if (count == 0)
                deleteThisReferencedObject();
        }
    }

    short m_referenceCount;
    unsigned short m_memSizeAndFlags;
};

class hkaAnimatedSkeleton : public hkReferencedObject
{
public:
    char pad[0x10];
};

template <class T>
struct hkRefPtr
{
    ~hkRefPtr() throw()
    {
        T* p = m_pntr;
        if (p)
            p->removeReference();
        m_pntr = 0;
    }
    T* m_pntr;
};

class __declspec(novtable) hkbGenerator : public hkReferencedObject
{
public:
    virtual ~hkbGenerator() throw();
    char pad[0x88 - 0x10];
};

class __declspec(novtable) hkbAnimatedSkeletonGenerator : public hkbGenerator
{
public:
    virtual ~hkbAnimatedSkeletonGenerator() throw() {}

    static void operator delete(void* p)
    {
        hkReferencedObject* obj = (hkReferencedObject*)p;
        unsigned short flags = obj->m_memSizeAndFlags;
        int size = (flags == 0xffff) ? 0x90 : flags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* FUN_141f436e0(uint32_t flags);

    hkRefPtr<hkaAnimatedSkeleton> m_animatedSkeleton;   // 0x88
};

void* hkbAnimatedSkeletonGenerator::FUN_141f436e0(uint32_t flags)
{
    this->hkbAnimatedSkeletonGenerator::~hkbAnimatedSkeletonGenerator();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_141f436e0

// @f4 0x141f43da0
namespace f4m_141f43da0 {
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    hkReferencedObject();

    unsigned int m_memSizeAndRefCount;
};

inline hkReferencedObject::hkReferencedObject() : m_memSizeAndRefCount(0xffff0001)
{
}

class hkRemoteObjectClientSideListener
{
public:
    virtual ~hkRemoteObjectClientSideListener();
    hkRemoteObjectClientSideListener(void (*sendFunc)(hkReferencedObject*));

    void (*m_sendFunc)(hkReferencedObject*);
};

inline hkRemoteObjectClientSideListener::hkRemoteObjectClientSideListener(
    void (*sendFunc)(hkReferencedObject*))
    : m_sendFunc(sendFunc)
{
}

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray() : m_data(nullptr), m_size(0), m_capacityAndFlags(0x80000000) {}
};

template <class T>
class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(nullptr) {}

private:
    T* m_pntr;
};

class hkbClientCharacterState;
class hkbLinkedSymbolInfo;

struct hkStringMapOperations {};
struct hkContainerHeapAllocator {};

template <class OPS, class ALLOC>
class hkCachedHashMap
{
public:
    hkCachedHashMap(OPS ops) throw();

    unsigned char m_storage[24];
};

template <class K, class ALLOC>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, ALLOC>
{
public:
    hkStringMap() : hkCachedHashMap<hkStringMapOperations, ALLOC>(hkStringMapOperations()) {}
};

class hkbBehaviorClient : public hkReferencedObject, public hkRemoteObjectClientSideListener
{
public:
    hkbBehaviorClient(void (*sendFunc)(hkReferencedObject*));

    hkArray<hkRefPtr<hkbClientCharacterState> > m_characters;
    hkArray<hkRemoteObjectClientSideListener*> m_listeners;
    hkRefPtr<const hkbLinkedSymbolInfo> m_linkedSymbolInfo;
    hkStringMap<int, hkContainerHeapAllocator> m_eventNameToIdMap;
    hkStringMap<int, hkContainerHeapAllocator> m_variableNameToIdMap;
    unsigned char m_simulationState;
    unsigned char m_padding79_80[0x80 - 0x79];
    unsigned long long m_selectedCharacterId;
};

// src: PC_PDB_2019 0x141f43da0
hkbBehaviorClient::hkbBehaviorClient(void (*sendFunc)(hkReferencedObject*))
    : hkReferencedObject(),
      hkRemoteObjectClientSideListener(sendFunc),
      m_simulationState(0),
      m_selectedCharacterId(0)
{
}
}   // namespace f4m_141f43da0

// @f4 0x141f43fc0
namespace f4m_141f43fc0 {
struct StackObj20
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142e66840[];
void FUN_141a8eff0(void*, void*);

void FUN_141f43fc0(Object* apArg1)
{
    StackObj20 tmp;
    tmp.m8 = 0xffff0001;
    tmp.m10 = 0;
    tmp.m0 = DAT_142e66840;
    FUN_141a8eff0(&apArg1->m10, &tmp);
}
}   // namespace f4m_141f43fc0
