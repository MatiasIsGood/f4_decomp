// src/f4staging/f4blk_140840000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140841c60
namespace f4m_140841c60 {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

class NiNode;

class NiAVObject {
public:
    void** vftable;
    uint8_t unk08[0x20];
    NiNode* m_parent;
};

struct NiNodeVtbl {
    void* slots[58];
    void (*AttachChild)(NiNode* apThis, NiAVObject* apChild, bool abFirstAvail);
    void* slots59_60[2];
    void (*DetachChild)(NiNode* apThis, NiAVObject* apChild);
};

class NiNode {
public:
    NiNodeVtbl* vftable;

    __forceinline void AttachChild(NiAVObject* apChild, bool abFirstAvail)
    {
        vftable->AttachChild(this, apChild, abFirstAvail);
    }

    __forceinline void DetachChild(NiAVObject* apChild)
    {
        vftable->DetachChild(this, apChild);
    }
};

class TESBoundObject {
public:
    void** vftable;
    uint64_t unk08;
    uint32_t uiFormFlags;

    __forceinline bool IsMarker() const
    {
        return ((uiFormFlags >> 28) & 1) != 0;
    }
};

class TESObjectREFR;

struct TESObjectREFRVtbl {
    void* slots[140];
    NiAVObject* (*Get3D)(const TESObjectREFR* apThis);
};

class TESObjectREFR {
public:
    TESObjectREFRVtbl* vftable;
    uint8_t unk08[0xd8];
    TESBoundObject* pObjectReference;

    __forceinline NiAVObject* Get3D() const
    {
        return vftable->Get3D(this);
    }
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    __forceinline operator T*() const { return m_pObject; }
    __forceinline T* operator->() const { return m_pObject; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    __forceinline uint32_t QSize() const { return size; }
    __forceinline T& operator[](uint32_t auiIndex) { return static_cast<T*>(data)[auiIndex]; }
};

namespace anon_140841c60 {

class MoveMapRefFunctor {
public:
    NiNode* pTargetNode;

    __forceinline BSContainer::ForEachResult operator()(TESObjectREFR* apRef)
    {
        if (apRef && apRef->pObjectReference->IsMarker()) {
            NiAVObject* p3D = apRef->Get3D();
            p3D->m_parent->DetachChild(p3D);
            pTargetNode->AttachChild(p3D, true);
        }
        return BSContainer::kContinue;
    }
};

class TESObjectCELL_Sub {
public:
    uint8_t unk00[0x70];
    BSTArray<NiPointer<TESObjectREFR> > ReferencesA;
    uint8_t unk88[0x38];
    BSSpinLock kSpinLock;

    BSContainer::ForEachResult ForEachReference(MoveMapRefFunctor& aFunc);
};

// src: PC_PDB_2019 0x140841c60
BSContainer::ForEachResult TESObjectCELL_Sub::ForEachReference(MoveMapRefFunctor& aFunc)
{
    BSAutoLock<BSSpinLock> lock(kSpinLock);
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (int32_t i = static_cast<int32_t>(ReferencesA.QSize()) - 1; i >= 0 && result == BSContainer::kContinue; --i) {
        result = aFunc(ReferencesA[static_cast<uint32_t>(i)]);
    }
    return result;
}

} // namespace anon_140841c60
}   // namespace f4m_140841c60
