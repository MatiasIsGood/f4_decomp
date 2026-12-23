// src/f4staging/f4blk_1424e0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x1424ef0d0
namespace f4m_1424ef0d0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_142c692d0[];
}

void FUN_1424ef0d0(void* self)
{
    *(void**)self = DAT_142c692d0;
}
}   // namespace f4m_1424ef0d0

// @f4 0x1424ef0f0
namespace f4m_1424ef0f0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_142c692a0[];
}

void FUN_1424ef0f0(void* self)
{
    *(void**)self = DAT_142c692a0;
}
}   // namespace f4m_1424ef0f0

// @f4 0x1424ef110
namespace f4m_1424ef110 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14302f020[];
}

void FUN_1424ef110(void* self)
{
    *(void**)self = DAT_14302f020;
}
}   // namespace f4m_1424ef110

// @f4 0x1424ef130
namespace f4m_1424ef130 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14302f020[];
}

void FUN_1424ef130(void* self)
{
    *(void**)self = DAT_14302f020;
}
}   // namespace f4m_1424ef130

// @f4 0x1424ef150
namespace f4m_1424ef150 {
class MovementControllerNullDataTracker;

void FUN_1424ef150(MovementControllerNullDataTracker*)
{
}
}   // namespace f4m_1424ef150

// @f4 0x1424ef160
namespace f4m_1424ef160 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_142c692d0[];
}

void FUN_1424ef160(void* self)
{
    *(void**)self = DAT_142c692d0;
}
}   // namespace f4m_1424ef160

// @f4 0x1424ef180
namespace f4m_1424ef180 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_142c692d0[];
}

void FUN_1424ef180(void* self)
{
    *(void**)self = DAT_142c692d0;
}
}   // namespace f4m_1424ef180

// @f4 0x1424ef1a0
namespace f4m_1424ef1a0 {
struct Self_1424ef1a0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void** GetKey();
};

// Answers whether the object exists and the key its third virtual function reports equals the key given.
bool FUN_1424ef1a0(Self_1424ef1a0* object, void* const* key)
{
    if (object && *object->GetKey() == *key) {
        return true;
    }
    return false;
}
}   // namespace f4m_1424ef1a0

// @f4 0x1424ef1e0
namespace f4m_1424ef1e0 {
struct ObjectKey
{
    uint64_t value;
};

struct KeyedObject
{
    virtual ~KeyedObject();
    virtual const ObjectKey& GetKey() const;
};

bool FUN_1424ef1e0(const KeyedObject* object, const ObjectKey& key)
{
    return object && object->GetKey().value == key.value;
}
}   // namespace f4m_1424ef1e0

// @f4 0x1424ef220
namespace f4m_1424ef220 {
// src: reasoned (an object whose key is returned by slot 1)
class Keyed_1424ef220
{
public:
    virtual void         Unk00();
    virtual const void** GetKey(); // slot 1
};

// Whether the object exists and its key equals the given key.
bool FUN_1424ef220(Keyed_1424ef220* object, const void* const* key)
{
    if (object && *object->GetKey() == *key)
        return true;
    return false;
}
}   // namespace f4m_1424ef220

// @f4 0x1424ef290
namespace f4m_1424ef290 {
struct Tagged_1424ef290 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Notify();
};

// Calls the seventh virtual function of the object the tagged pointer refers to (bit 0 masked off); returns 1.
uint32_t FUN_1424ef290(uintptr_t* tagged)
{
    reinterpret_cast<Tagged_1424ef290*>(*tagged & ~static_cast<uintptr_t>(1))->Notify();
    return 1;
}
}   // namespace f4m_1424ef290

// @f4 0x1424ef2b0
namespace f4m_1424ef2b0 {
struct Tagged_1424ef2b0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Notify();
};

// Masks bit 0 off the tagged pointer, calls the seventh virtual function of the object it refers to, and returns 1.
uint32_t FUN_1424ef2b0(uintptr_t* tagged)
{
    reinterpret_cast<Tagged_1424ef2b0*>(*tagged & ~static_cast<uintptr_t>(1))->Notify();
    return 1;
}
}   // namespace f4m_1424ef2b0

// @f4 0x1424ef2d0
namespace f4m_1424ef2d0 {
extern void* DAT_14302f110;
extern void* DAT_142c496c8;
extern uint32_t FUN_141b10d80(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void FUN_141b41d70(void* a1, void* a2);

struct Functor_1424ef2d0 {
    void* m_o00;
    void* m_o08;
};

uint32_t FUN_1424ef2d0(void* a1, void* a2, uint64_t a3) {
    Functor_1424ef2d0 functor;
    functor.m_o00 = &DAT_14302f110;
    functor.m_o08 = a1;
    uint32_t idx = FUN_141b10d80((char*)a1 + 0xb8, &functor, *(uint32_t*)a1 & 0x7FFFFFFF, 0x10);
    functor.m_o00 = &DAT_142c496c8;
    if (idx != 0xFFFFFFFF) {
        char* base = (*(uint32_t*)a1 & 0x80000000) ? ((char*)a1 + 8) : *(char**)((char*)a1 + 8);
        char* elem = base + (uint64_t)idx * 0x10;
        if (elem) {
            FUN_141b41d70(elem, a2);
            *(uint64_t*)(elem + 8) = a3;
        }
    }
    return idx;
}
}   // namespace f4m_1424ef2d0

// @f4 0x1424ef380
namespace f4m_1424ef380 {
// BSTArray<BSTSmartPointer<MovementArbiter,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::Add<MovementArbiter *>  // src: PDB 1.10.155

// `vftable' of BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
extern const unsigned char DAT_142c49db8[];

class ScrapHeap;  // src: PDB 1.10.155

// MovementArbiter  // src: PDB 1.10.155
struct MovementArbiter
{
    void* vtable;            // 0x00
    volatile long refCount;  // 0x08
};

// BSScrapArrayAllocator  // src: PDB 1.10.155
struct BSScrapArrayAllocator
{
    ScrapHeap* pScrapHeap;
    MovementArbiter** pBuffer;
    uint32_t uiAllocSize;
};

// BSTArray<BSTSmartPointer<MovementArbiter,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ArbiterArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapAllocatorFunctor
{
    const void* __vftable;
    BSScrapArrayAllocator* pAllocator;
};

uint32_t FUN_1424ef380(ArbiterArray* self, MovementArbiter* aP0)
{
    ScrapAllocatorFunctor functor;
    functor.__vftable = (const void*)DAT_142c49db8;
    functor.pAllocator = &self->allocator;
    uint32_t uiAllocSize = self->allocator.uiAllocSize;
    uint32_t result = self->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor), uiAllocSize, 8);
    if (result != 0xFFFFFFFF)
    {
        MovementArbiter** dest = &self->allocator.pBuffer[result];
        if (dest != nullptr)
        {
            *dest = aP0;
            if (aP0 != nullptr)
                _InterlockedIncrement(&aP0->refCount);
        }
    }
    return result;
}
}   // namespace f4m_1424ef380

// @f4 0x1424ef3f0
namespace f4m_1424ef3f0 {
// The heap block of a scrap array (memory from the thread's scrap heap).  src: RTTI (class key from
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;

    uint32_t GetCapacity() const { return capacity; }
};

// A 16-byte item: a pointer and a 32-bit value.
struct ScrapPairItem {
    void* first;      // 00
    uint32_t second;  // 08

    ScrapPairItem(void* a_first, uint32_t a_second) : first(a_first), second(a_second) {}
};

// A scrap array of such items.
struct ScrapPairArray_1424ef3f0 : BSScrapArrayAllocator {
    BSTArrayBase base;

    uint32_t FUN_1424ef3f0(void* a_first, uint32_t a_second);
};

// Appends an item built from the two values; returns its index, or 0xFFFFFFFF when the array could not grow.
uint32_t ScrapPairArray_1424ef3f0::FUN_1424ef3f0(void* a_first, uint32_t a_second)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(ScrapPairItem));
    if (index != 0xFFFFFFFF)
        new (&static_cast<ScrapPairItem*>(data)[index]) ScrapPairItem(a_first, a_second);
    return index;
}
}   // namespace f4m_1424ef3f0

// @f4 0x1424ef640
namespace f4m_1424ef640 {
// src: PC_PDB_2019 0x1424ef640
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Adopt(BSTSmallArrayHeapAllocatorCore& arOther, unsigned int auiSize, unsigned int auiItemSize, unsigned int auiLocalSize);
    unsigned int uiCapacityAndFlag;
    unsigned int pad04;
};

class MovementAgent_1424ef640
{
public:
    virtual void DeleteThis(unsigned int auiFlags);
    long uiRefCount;
    void DecRef() { if (_InterlockedDecrement(&uiRefCount) == 0) DeleteThis(1); }
};

namespace MovementControllerAI
{
    class ActiveAgentSmartPtr
    {
    public:
        ~ActiveAgentSmartPtr()
        {
            pAgent = (MovementAgent_1424ef640*)((unsigned __int64)pAgent & ~(unsigned __int64)1);
            if (pAgent)
                pAgent->DecRef();
        }
        MovementAgent_1424ef640* pAgent;
    };
}

template <class T, unsigned int N> class BSTSmallArray : public BSTSmallArrayHeapAllocatorCore
{
public:
    union
    {
        T* pHeap;
        char cBuffer[N * sizeof(T)];
    };
    unsigned int uiSize;

    T* GetData() { return (uiCapacityAndFlag >> 31) ? (T*)cBuffer : pHeap; }
    template <unsigned int M> void Adopt(BSTSmallArray<T, M>& arOther);
};

template <class T, unsigned int N> template <unsigned int M> void BSTSmallArray<T, N>::Adopt(BSTSmallArray<T, M>& arOther)
{
    if (GetData())
    {
        unsigned int uiCount = uiSize;
        T* p = GetData();
        if (uiCount)
        {
            unsigned __int64 n = uiCount;
            do
            {
                p->~T();
                ++p;
            } while (--n);
        }
        uiSize = 0;
    }
    BSTSmallArrayHeapAllocatorCore::Adopt(arOther, arOther.uiSize, sizeof(T), N * sizeof(T));
    uiSize = arOther.uiSize;
    arOther.uiSize = 0;
}

template void BSTSmallArray<MovementControllerAI::ActiveAgentSmartPtr, 1>::Adopt<1>(BSTSmallArray<MovementControllerAI::ActiveAgentSmartPtr, 1>&);
}   // namespace f4m_1424ef640

// @f4 0x1424ef6f0
namespace f4m_1424ef6f0 {
// MovementArbiter: intrusive reference count at offset +8. // src: PDB 1.10.155
struct MovementArbiter
{
    virtual ~MovementArbiter() {}
    long uiRefCount;
};

// ActiveArbiterSmartPtr: a pointer with a tag bit stored in its low bit. // src: PDB 1.10.155
struct ActiveArbiterSmartPtr
{
    unsigned __int64 storage;
};

// BSTSmallArrayHeapAllocatorCore::<unnamed_type_Buffer> // src: PDB 1.10.155
union SmallArrayBuffer
{
    unsigned char internal[8];
    ActiveArbiterSmartPtr* pExternal;
};

// BSTSmallArrayHeapAllocatorCore // src: PDB 1.10.155
struct SmallArrayCore
{
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    SmallArrayBuffer Buffer;
};

// BSTSmallArray<MovementControllerAI::ActiveArbiterSmartPtr,2> // src: PDB 1.10.155
struct ActiveArbiterArray
{
    union
    {
        SmallArrayCore Core;
        unsigned char BufferSpaceExtension[24];
    } ExtendedBuffer;
    unsigned int size;
};

// BSTSmallArrayHeapAllocatorCore::Adopt // src: PDB 1.10.155
void FUN_141b11c50(SmallArrayCore* core, SmallArrayCore* other, unsigned int count,
                   unsigned int elementSize, unsigned int inlineCapacity);

// BSTSmallArray<MovementControllerAI::ActiveArbiterSmartPtr,2>::Adopt<2> // src: PC_PDB_2019 0x1424ef6f0
void FUN_1424ef6f0(ActiveArbiterArray* arArray, ActiveArbiterArray* arOther)
{
    unsigned int flags = *reinterpret_cast<unsigned int*>(arArray);
    SmallArrayCore* core = &arArray->ExtendedBuffer.Core;
    ActiveArbiterSmartPtr* pBuffer = reinterpret_cast<ActiveArbiterSmartPtr*>(&core->Buffer);
    ActiveArbiterSmartPtr* pExternal = pBuffer;
    if ((flags >> 31) == 0)
        pExternal = core->Buffer.pExternal;

    if (pExternal != nullptr)
    {
        unsigned int count = arArray->size;
        if ((flags >> 31) == 0)
            pBuffer = core->Buffer.pExternal;
        if (count != 0)
        {
            __int64 iSize = count;
            do
            {
                pBuffer->storage &= ~static_cast<unsigned __int64>(1);
                MovementArbiter* pObject = reinterpret_cast<MovementArbiter*>(pBuffer->storage);
                if (pObject != nullptr && _InterlockedDecrement(&pObject->uiRefCount) == 0)
                    delete pObject;
                ++pBuffer;
            } while (--iSize != 0);
        }
        arArray->size = 0;
    }

    FUN_141b11c50(core, &arOther->ExtendedBuffer.Core, arOther->size, 8, 16);
    arArray->size = arOther->size;
    arOther->size = 0;
}
}   // namespace f4m_1424ef6f0

// @f4 0x1424ef7a0
namespace f4m_1424ef7a0 {
void FUN_141b11c50(void* target, void* source, uint32_t first, uint32_t second, uint32_t itemSize);

// Calls the shared small-array copy FUN_141b11c50 for 8-byte items, with every other argument passed through.
void FUN_1424ef7a0(void* target, void* source, uint32_t first, uint32_t second)
{
    FUN_141b11c50(target, source, first, second, 8);
}
}   // namespace f4m_1424ef7a0

// @f4 0x1424ef7c0
namespace f4m_1424ef7c0 {
void FUN_141b11c50(void* target, void* source, uint32_t first, uint32_t second, uint32_t itemSize);

// Calls the shared small-array copy FUN_141b11c50 for 16-byte items, with every other argument passed through.
void FUN_1424ef7c0(void* target, void* source, uint32_t first, uint32_t second)
{
    FUN_141b11c50(target, source, first, second, 0x10);
}
}   // namespace f4m_1424ef7c0

// @f4 0x1424ef9b0
namespace f4m_1424ef9b0 {
struct FixedStr_FUN_141b41d70 {
    FixedStr_FUN_141b41d70(const FixedStr_FUN_141b41d70& o) throw();
    void* data;
};

struct Entry_1424ef9b0 {
    FixedStr_FUN_141b41d70 name;
    void* value;
    Entry_1424ef9b0(const FixedStr_FUN_141b41d70& n, void* v) throw() : name(n), value(v) {}
};

struct EntryArray_1424ef9b0 {
    uint32_t flags;             // bit 31: inline storage
    uint32_t pad;
    union {
        Entry_1424ef9b0* heapData;
        char inlineData[8];
    };

    void FUN_1424ef9b0(uint32_t index, uint32_t count, const FixedStr_FUN_141b41d70& name, void* value);
};

void EntryArray_1424ef9b0::FUN_1424ef9b0(uint32_t index, uint32_t count, const FixedStr_FUN_141b41d70& name, void* value)
{
    Entry_1424ef9b0* base = (flags & 0x80000000) ? (Entry_1424ef9b0*)inlineData : heapData;
    Entry_1424ef9b0* p = base + index;
    for (uint32_t i = 0; i < count; ++i, ++p)
        new (p) Entry_1424ef9b0(name, value);
}
}   // namespace f4m_1424ef9b0

// @f4 0x1424efc00
namespace f4m_1424efc00 {
class BSFixedString;
class MovementAgent;
class MovementControllerAI {
public:
    class ActiveAgentSmartPtr {
        uintptr_t taggedAgent;
    public:
        operator const MovementAgent*() const {
            return reinterpret_cast<const MovementAgent*>(taggedAgent & ~uintptr_t(1));
        }
    };
};
template<unsigned N>
class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity;
    union {
        void* heap;
        unsigned char local[N];
    } storage;
};
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const {
        const void* entries = (this->capacity & 0x80000000u) ? this->storage.local : this->storage.heap;
        return static_cast<const T*>(entries)[index];
    }
};
template<class T, class F, class A, class V>
// src: PC_PDB_2019 0x1424efc00
unsigned Find(const BSTArray<T, A>& arArray, const V& arValue, unsigned aiStartIndex, F& arFunctor) {
    unsigned found = ~0u;
    unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        if (arFunctor(arArray[i], arValue))
            found = i;
    }
    return found;
}
typedef MovementControllerAI::ActiveAgentSmartPtr AgentPtr;
typedef bool AgentPredicate(const MovementAgent*, const BSFixedString&);
typedef BSTSmallArrayHeapAllocator<8> AgentAllocator;
template unsigned Find<AgentPtr, AgentPredicate, AgentAllocator, BSFixedString>(
    const BSTArray<AgentPtr, AgentAllocator>&, const BSFixedString&, unsigned, AgentPredicate&);
}   // namespace f4m_1424efc00

// @f4 0x1424efca0
namespace f4m_1424efca0 {
struct TaggedPointerArray_1424efca0 {
    uint32_t flags;                  
    uint32_t unk04;                  
    union {
        uintptr_t* heapItems;
        uintptr_t inlineItems[2];
    };
    BSTArrayBase base;               
};

typedef bool (*FindPredicate_1424efca0)(void* item, void* context);

uint32_t FUN_1424efca0(TaggedPointerArray_1424efca0* array, void* context, uint32_t startIndex, FindPredicate_1424efca0 predicate)
{
    uint32_t count = array->base.size;
    uint32_t found = UINT32_MAX;

    for (uint32_t index = startIndex; index < count && found == UINT32_MAX; ++index)
    {
        uintptr_t* slots;
        if (array->flags & 0x80000000)
            slots = array->inlineItems;
        else
            slots = array->heapItems;
        void* item = reinterpret_cast<void*>(slots[index] & ~static_cast<uintptr_t>(1));
        if (predicate(item, context))
            found = index;
    }

    return found;
}
}   // namespace f4m_1424efca0

// @f4 0x1424efd40
namespace f4m_1424efd40 {
// src: PC_PDB_2019 0x1424efd40
// MovementControllerAI::ForEachAgentMapping
//   <unsigned int (BSTTuple<unsigned int,unsigned int> const&),
//    BSContainer::ForEachResult (MovementControllerAI::ActiveAgentSmartPtr&),
//    BSTTuple<unsigned int,unsigned int> >

namespace BSContainer
{
    enum ForEachResult
    {
        ForEachResult_Continue = 1,
        ForEachResult_Stop = 2
    };
}

template<class A, class B>
struct BSTTuple
{
    A first;
    B second;
};

template<class T>
class BSScrapArray
{
public:
    char pad0[8];
    T* m_pData;
    char pad10[8];
    unsigned int m_uiSize;
    char pad1c[4];
};

class MovementControllerAI
{
public:
    class ActiveAgentSmartPtr
    {
    public:
        void* m_pAgent;
    };

    class SmallAgentsArray
    {
    public:
        unsigned int m_uiFlags;
        unsigned int m_uiSize;
        ActiveAgentSmartPtr* m_pData;
    };

    char pad0[0x30];
    SmallAgentsArray spAgentsA;

    template<class F1, class F2, class T>
    bool ForEachAgentMapping(F1& arMappingFunctor, F2& arModifyFunctor,
                             BSScrapArray<T> const& arMappingArray);
};

template<class F1, class F2, class T>
bool MovementControllerAI::ForEachAgentMapping(F1& arMappingFunctor, F2& arModifyFunctor,
                                               BSScrapArray<T> const& arMappingArray)
{
    BSContainer::ForEachResult result = BSContainer::ForEachResult_Continue;
    unsigned int i = 0;
    if (arMappingArray.m_uiSize > 0)
    {
        do
        {
            if (result != BSContainer::ForEachResult_Continue)
                break;
            unsigned int idxTmp = i;
            T const* pBase = arMappingArray.m_pData;
            unsigned int index = arMappingFunctor(*(pBase + idxTmp));
            SmallAgentsArray& arr = spAgentsA;
            ActiveAgentSmartPtr* pAgents =
                (arr.m_uiFlags & 0x80000000u)
                    ? (ActiveAgentSmartPtr*)((char*)&arr + 8)
                    : arr.m_pData;
            result = arModifyFunctor(pAgents[index]);
            ++i;
        } while (i < arMappingArray.m_uiSize);
    }
    return result == BSContainer::ForEachResult_Continue;
}

typedef unsigned int MappingFn(BSTTuple<unsigned int, unsigned int> const&);
typedef BSContainer::ForEachResult ModifyFn(MovementControllerAI::ActiveAgentSmartPtr&);

template bool MovementControllerAI::ForEachAgentMapping<MappingFn, ModifyFn,
    BSTTuple<unsigned int, unsigned int> >(MappingFn&, ModifyFn&,
    BSScrapArray<BSTTuple<unsigned int, unsigned int> > const&);
}   // namespace f4m_1424efd40

// @f4 0x1424efdd0
namespace f4m_1424efdd0 {
struct Handler_1424efdd0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20(uint64_t value) = 0;
};

struct DispatchContext_1424efdd0 {
    uint8_t unk00[0x30];      
    uint32_t flags;           
    uintptr_t* handlers;      
};

struct ItemArray_1424efdd0 {
    uint8_t unk00[0x08];      
    uint64_t* items;          
    uint8_t unk10[0x08];      
    uint32_t count;           
};

bool FUN_1424efdd0(DispatchContext_1424efdd0* context,
                   uint32_t (*callback)(uint64_t* item),
                   uint64_t* argument,
                   ItemArray_1424efdd0* array)
{
    for (uint32_t i = 0; i < array->count; ++i) {
        uint64_t* items = array->items;
        uint32_t index = callback(&items[i]);
        uintptr_t* table = (context->flags & 0x80000000)
            ? reinterpret_cast<uintptr_t*>(&context->handlers)
            : context->handlers;
        Handler_1424efdd0* handler =
            reinterpret_cast<Handler_1424efdd0*>(table[index] & ~uintptr_t(1));
        handler->unk20(*argument);
    }
    return true;
}
}   // namespace f4m_1424efdd0

// @f4 0x1424efe60
namespace f4m_1424efe60 {
struct DispatchState_1424efe60 {
    uint8_t unk00[0x30];          
    uint32_t flags;               
    union {
        uint64_t* indirectTable;  
        uint64_t inlineTable[2];  
    };
};

struct ListElement_1424efe60 {
    uint64_t value;               
};

struct ItemList_1424efe60 {
    uint8_t unk00[0x08];          
    ListElement_1424efe60* items; 
    uint8_t unk10[0x08];          
    uint32_t count;               
};

int FUN_1424f1730(void* context, uint64_t target);

bool FUN_1424efe60(DispatchState_1424efe60* state,
                    uint64_t (*callback)(ListElement_1424efe60* element),
                    void* context,
                    ItemList_1424efe60* list)
{
    int result = 1;
    for (uint32_t i = 0; i < list->count; ++i) {
        if (result != 1)
            break;
        ListElement_1424efe60* items = list->items;
        uint64_t selector = callback(&items[i]);
        uint64_t* table;
        if (state->flags & 0x80000000u)
            table = state->inlineTable;
        else
            table = state->indirectTable;
        result = FUN_1424f1730(context, table[(uint32_t)selector] & ~1ull);
    }
    return result == 1;
}
}   // namespace f4m_1424efe60

// @f4 0x1424efef0
namespace f4m_1424efef0 {
struct IdArray : BSTArrayHeapAllocator, BSTArrayBase {};

struct IdList {
    void* owner;
    IdArray ids;
};

struct SmallArray {
    uint32_t capacity;
    void* data;
    uint32_t IsInline() const { return capacity >> 31; }
    uint64_t* Data() { return IsInline() ? (uint64_t*)&data : (uint64_t*)data; }
};

int FUN_1424f1860(void* context, void* slot);

bool FUN_1424efef0(uint8_t* self, uint32_t (*lookup)(uint32_t), void* context, IdList* list)
{
    int result = 1;
    for (uint32_t i = 0; i < list->ids.size && result == 1; ++i) {
        uint32_t* items = (uint32_t*)list->ids.data;
        uint32_t index = lookup(items[i]);
        SmallArray* table = (SmallArray*)(self + 0x30);
        result = FUN_1424f1860(context, table->Data() + index);
    }
    return result == 1;
}
}   // namespace f4m_1424efef0

// @f4 0x1424eff80
namespace f4m_1424eff80 {
struct SourceItem
{
    uint64_t value;
};

struct TargetItem
{
    uint64_t value;
};

// Small array of targets: inline storage at 0x18 when bit 31 of the flags is set, otherwise a heap pointer there.
struct TargetSmallArray
{
    uint8_t unknown00[0x10];
    uint32_t capacityAndFlags;  // 0x10
    uint32_t pad14;
    union
    {
        TargetItem* heapItems;
        TargetItem localItems[1];
    };  // 0x18
};

// Holder of the source items: a BSTArray at 0x08.
struct SourceList
{
    uint64_t unknown00;
    BSTArrayHeapAllocator allocator;  // 0x08
    BSTArrayBase base;                // 0x18
};

typedef uint32_t (*IndexFunction)(SourceItem* item);
typedef int (*VisitFunction)(TargetItem* item);

// Maps every source item to a target index and visits that target; stops at the first result other than 1.
bool FUN_1424eff80(TargetSmallArray* targets, IndexFunction indexOf, VisitFunction visit, SourceList* sources)
{
    int result = 1;
    for (uint32_t i = 0; i < sources->base.size && result == 1; ++i)
    {
        SourceItem* sourceItems = static_cast<SourceItem*>(sources->allocator.data);
        uint32_t index = indexOf(&sourceItems[i]);
        TargetItem* items = (targets->capacityAndFlags & 0x80000000) ? targets->localItems : targets->heapItems;
        result = visit(&items[index]);
    }
    return result == 1;
}
}   // namespace f4m_1424eff80
