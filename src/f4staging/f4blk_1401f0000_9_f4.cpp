// src/f4staging/f4blk_1401f0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x1401f9090
namespace f4m_1401f9090 {
class BGSKeyword;
class TESObjectREFR;
class PlayerCharacter;

extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

extern void FUN_141b10d00(BSTArrayBase* self);
extern void FUN_141b10fc0(BSTArrayBase* self);
extern void FUN_141b114b0(void* self);

struct ScrapFunctor {
    const void* const* vtable;
    void* allocator;
};

template <class T>
class BSScrapArray {
public:
    BSScrapArray() : allocator(0), data(0), capacity(0) { FUN_141b10d00(&base); }
    ~BSScrapArray()
    {
        if (data) {
            FUN_141b114b0(this);
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }
    void* allocator;
    T* data;
    uint32_t capacity;
    uint32_t pad;
    BSTArrayBase base;
};

class BGSLocation {
public:
    static void CollectLinkedLocations(const BGSLocation& arLoc, const BGSKeyword& arKey, BSScrapArray<BGSLocation*>& arOutArray);
    BGSLocation* FindLocationWithKeyword(const BGSKeyword* apKeyword);
};

class BSHandleRefObject {
public:
    virtual void Unk00();
    virtual void Destroy();
    long refCount;
};

class TESObjectREFR {
public:
    __forceinline void IncRef() { _InterlockedIncrement(&handleRef.refCount); }
    __forceinline void DecRef() { BSHandleRefObject* h = &handleRef; if ((_InterlockedDecrement(&h->refCount) & 0x3ff) == 0) h->Destroy(); }
    BGSLocation* GetCurrentLocation() const;
    char pad00[0x20];
    BSHandleRefObject handleRef;
};

class PlayerCharacter {
public:
    char pad00[0x28];
    long refCount;
    void DecRef();
    __forceinline void IncRef() { _InterlockedIncrement(&refCount); }
};

template <class T>
class NiPointer {
public:
    NiPointer() : ptr(0) {}
    __forceinline NiPointer(T* p)
    {
        if (p)
            p->IncRef();
        ptr = p;
    }
    __forceinline NiPointer(const NiPointer& other) : ptr(other.ptr)
    {
        if (ptr) {
            ptr->IncRef();
            ptr = other.ptr;
        }
    }
    __forceinline ~NiPointer() { T* p = ptr; if (p) p->DecRef(); }
    operator T*() const { return ptr; }
    T* operator->() const { return ptr; }
    T* ptr;
};


extern __declspec(noalias) bool FUN_14000ac90(const void* aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut);
extern __declspec(noalias) void FUN_140212650(TESObjectREFR& arWorkShop, NiPointer<TESObjectREFR>& arspOutWorkshopCont);
extern unsigned int FUN_14021ecb0(BSScrapArray<NiPointer<TESObjectREFR> >* self, NiPointer<PlayerCharacter> aP0);

extern BGSKeyword* DAT_1458e01e0;
extern BGSKeyword* DAT_1458dffb0;
extern BSTArrayHeapAllocator DAT_1458e09b0;
extern BSTArrayBase DAT_1458e09c0;
extern PlayerCharacter* DAT_145aa4388;

namespace Workshop {
// src: PC_PDB_2019 0x1401f9090
void AddOtherContainers(BSScrapArray<NiPointer<TESObjectREFR> >& arOutContainersA, const BGSLocation* apCurrLoc, bool aSkipPlayer)
{
    if (apCurrLoc && DAT_1458e01e0) {
        BSScrapArray<BGSLocation*> linkedlocA;
        BGSLocation::CollectLinkedLocations(*apCurrLoc, *DAT_1458e01e0, linkedlocA);
        if (linkedlocA.base.size) {
            unsigned* data = static_cast<unsigned*>(DAT_1458e09b0.data);
            unsigned size = DAT_1458e09c0.size;
            unsigned* it = !size ? 0 : data;
            unsigned* end = 0;
            if (size)
                end = data + size;
            for (; it != end; ++it) {
                NiPointer<TESObjectREFR> spworkshop;
                FUN_14000ac90(it, spworkshop);
                if (spworkshop) {
                    if (spworkshop->GetCurrentLocation()) {
                        BGSLocation* found = spworkshop->GetCurrentLocation()->FindLocationWithKeyword(DAT_1458dffb0);
                        if (found) {
                            uint32_t idx = 0xffffffff;
                            uint32_t n = linkedlocA.base.size;
                            for (uint32_t i = 0; i < n && idx == 0xffffffff; ++i) {
                                if (linkedlocA.data[i] == found)
                                    idx = i;
                            }
                            if (idx != 0xffffffff) {
                                NiPointer<TESObjectREFR> spcont;
                                FUN_140212650(*spworkshop, spcont);
                                if (spcont) {
                                    uint32_t capacity = arOutContainersA.capacity;
                                    ScrapFunctor functor;
                                    functor.vtable = DAT_142c49db8;
                                    functor.allocator = &arOutContainersA;
                                    uint32_t index = arOutContainersA.base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, 8);
                                    functor.vtable = DAT_142c496c8;
                                    if (index != 0xffffffff) {
                                        NiPointer<TESObjectREFR>* slot = &arOutContainersA.data[index];
                                        if (slot)
                                            new (slot) NiPointer<TESObjectREFR>(spcont);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (!aSkipPlayer)
        FUN_14021ecb0(&arOutContainersA, NiPointer<PlayerCharacter>(DAT_145aa4388));
}
}
}   // namespace f4m_1401f9090
