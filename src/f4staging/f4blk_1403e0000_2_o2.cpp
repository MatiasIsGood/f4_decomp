// src/f4staging/f4blk_1403e0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1403e2220
namespace f4m_1403e2220 {
extern "C" {
    extern void FUN_1403e6010(void* rcx);
}

extern "C" void FUN_1403e2220(void* rcx)
{
    void* unk_d0 = *(void**)((uint8_t*)rcx + 0xD0);

    if (unk_d0 != nullptr)
    {
        void* adjusted_ptr = (uint8_t*)unk_d0 + 0x168;
        FUN_1403e6010(adjusted_ptr);
    }
}
}   // namespace f4m_1403e2220

// @f4 0x1403e2400
namespace f4m_1403e2400 {
// src: PC_PDB_2019 0x1403e2400

extern "C" __declspec(thread) unsigned int DAT_146a8c9c0;

struct NiRefObject {
    volatile long m_refCount;
    virtual void ReleaseRef();
    virtual void DecRef();
};

class TESObjectREFR {
public:
    void** m_vtable;
};
struct PrefHolder {
    TESObjectREFR* p;
    operator TESObjectREFR*() const { return p; }
    TESObjectREFR* operator->() const { return p; }
};
class HandleManager;

template <unsigned int IndexBits, unsigned int GenerationBits>
class BSUntypedPointerHandle {
public:
    unsigned int m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(BSPointerHandle const&);
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() throw() : m_pObject(0) {}
    operator T*() const { return m_pObject; }
    ~NiPointer() throw() {}
};

static inline void releaseRefr(TESObjectREFR* p) throw() {
    NiRefObject* rc = (NiRefObject*)((char*)p + 0x20);
    long old = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((old - 1) & 0x3ff) == 0)
        rc->DecRef();
}

template <class T, class M = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(
        BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
        NiPointer<T>& aOut) throw();
};

class TESObjectCELL {
public:
    char pad0[0xd0];
    struct LoadedCellData* m_pLoadedData;
    bool AddDecalRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) throw();
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

struct LoadedCellData {
    char pad0[0x138];
    BSTArray<uint32_t, BSTArrayHeapAllocator> ReferencesA;
};

struct AutoAllocContext {
    unsigned int prev;
    explicit AutoAllocContext(unsigned int value) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = value;
    }
    ~AutoAllocContext() { DAT_146a8c9c0 = prev; }
};

bool TESObjectCELL::AddDecalRef(
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef)
{
    AutoAllocContext context(0x67);
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spref);
    PrefHolder pref = { spref.m_pObject };

    bool result;
    if (m_pLoadedData && pref.p &&
        ((void* (__thiscall *)(TESObjectREFR*))pref.p->m_vtable[140])(pref.p)) {
        result = true;
        BSTArray<uint32_t, BSTArrayHeapAllocator>* refs = &m_pLoadedData->ReferencesA;
        BSTArrayBase* pbase = (BSTArrayBase*)((char*)refs + 0x10);
        uint32_t cap = refs->capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor((BSTArrayHeapAllocator*)refs);
        uint32_t index = pbase->AddUninitialized(functor, cap, 4);
        if (index != (uint32_t)-1) {
            uint32_t* p = (uint32_t*)refs->data + index;
            if (p) *p = ahRef.m_handle;
        }
    } else result = false;
    if (pref.p) releaseRefr(pref.p);
    return result;
}
}   // namespace f4m_1403e2400

// @f4 0x1403e2520
namespace f4m_1403e2520 {
extern __declspec(thread) int32_t DAT_146a8c9c0;

struct MemoryContextScope
{
    int32_t previousContext;

    void Enter(int32_t aiContext)
    {
        previousContext = DAT_146a8c9c0;
        DAT_146a8c9c0 = aiContext;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previousContext;
    }
};

template <int Bits, int Gen>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

class TESObjectREFR;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther)
    {
        this->m_handle = arOther.m_handle;
    }

    bool operator==(const BSPointerHandle& arOther) const
    {
        return this->m_handle == arOther.m_handle;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* QData() { return static_cast<T*>(this->data); }
    const T* QData() const { return static_cast<const T*>(this->data); }

    uint32_t Find(const T& arItem) const
    {
        uint32_t uiCount = this->size;
        uint32_t uiFound = 0xFFFFFFFF;
        for (uint32_t i = 0; i < uiCount && uiFound == 0xFFFFFFFF; ++i)
        {
            if (QData()[i] == arItem)
            {
                uiFound = i;
            }
        }
        return uiFound;
    }

    void RemoveFast(uint32_t auiIndex)
    {
        uint32_t uiTrailing = this->size - auiIndex - 1;
        uint32_t uiMoveCount = uiTrailing < 1 ? uiTrailing : 1;
        this->MoveItems(QData(), auiIndex, this->size - uiMoveCount, uiMoveCount, sizeof(T));
        --this->size;
    }
};

struct LOADED_CELL_DATA
{
    uint64_t cellDataHeader[0x138 / 8];
    BSTArray<BSPointerHandle<TESObjectREFR>, BSTArrayHeapAllocator> DecalRefsA;
};

class TESObjectCELL
{
public:
    uint64_t cellHeader[0xd0 / 8];
    LOADED_CELL_DATA* pLoadedData;

    void RemoveDecalRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
};

// src: PC_PDB_2019 0x1403e2520
void TESObjectCELL::RemoveDecalRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef)
{
    MemoryContextScope contextScope;
    contextScope.Enter(0x67);
    if (pLoadedData)
    {
        uint32_t uiIndex = pLoadedData->DecalRefsA.Find(ahRef);
        if (uiIndex != 0xFFFFFFFF)
        {
            pLoadedData->DecalRefsA.RemoveFast(uiIndex);
        }
    }
    contextScope.Leave();
}
}   // namespace f4m_1403e2520

// @f4 0x1403e2600
namespace f4m_1403e2600 {
uint64_t FUN_1403b6400(uint64_t, uint64_t);
uint64_t FUN_1403b6370(uint64_t);

extern unsigned char DAT_142c876b8[];

uint64_t FUN_1403e2600(uint64_t arg1)
{
    uint64_t outputValue1;
    outputValue1 = reinterpret_cast<uintptr_t>(DAT_142c876b8);
    FUN_1403b6400(arg1, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t callResult2 = FUN_1403b6370(reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult2;
}
}   // namespace f4m_1403e2600

// @f4 0x1403e2630
namespace f4m_1403e2630 {
struct TESObjectCELL;

struct DecalReferenceFunctor
{
    const void** vtable;
};

extern const void* DAT_142c876d0[];
extern bool DAT_146542c15;

void FUN_141d72080(bool enabled);
void FUN_1403b6400(TESObjectCELL* cell, DecalReferenceFunctor* visitor);
void FUN_1403b6370(DecalReferenceFunctor* visitor);

void FUN_1403e2630(TESObjectCELL* cell)
{
    const bool previous = DAT_146542c15;
    FUN_141d72080(true);

    DecalReferenceFunctor applyAllDecals = { DAT_142c876d0 };
    FUN_1403b6400(cell, &applyAllDecals);

    FUN_141d72080(previous);
    FUN_1403b6370(&applyAllDecals);
}
}   // namespace f4m_1403e2630

// @f4 0x1403e2690
namespace f4m_1403e2690 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's member at +0x1a8.  src: reasoned name
struct Part {
    char unknown000[0x1a8];
    Member member;
};

// An object with an optional part at +0xd0.  src: reasoned name
struct Owner {
    char unknown000[0xd0];
    Part* part;

    Member* FUN_1403e2690() const;
};

// The part's member, or the default when there is no part.
Member* Owner::FUN_1403e2690() const
{
    return part ? &part->member : 0;
}
}   // namespace f4m_1403e2690
