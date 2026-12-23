// src/f4staging/f4blk_1413c0000_0_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"

// @f4 0x1413c0ef0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1413c0ef0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS


class HandleManager;
class MapMarkerData;
class TESWorldSpace;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    ~BSScrapArray() {
        if (QBuffer()) {
            Deallocate();
            size = 0;
        }
    }
    T* begin() { return size == 0 ? 0 : reinterpret_cast<T*>(QBuffer()); }
    T* end() { return size == 0 ? 0 : reinterpret_cast<T*>(QBuffer()) + size; }
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(ObjectRefHandle& arHandle, NiPointer<T>& arOut);
};

class MapMarkerData {
public:
    bool GetHidden() const;
    bool GetVisible() const;
    void SetVisible(bool abVisible);
};

class TESWorldSpace {
public:
    void BuildMapMarkerList(BSScrapArray<ObjectRefHandle>& arOut, bool abFlag);
};

namespace TravelMarkerStateChange {
    void NotifyOfChange(const ObjectRefHandle& arHandle, const MapMarkerData* apData, unsigned int auiFlags, bool abVisible);
}

extern "C" {
    MapMarkerData* FUN_14047fcc0(TESObjectREFR* apRef);
}

// Reveals all non-hidden map markers in a worldspace and notifies travel marker listeners.
// src: reasoned name
int FUN_1413c0ef0(void* apUnused, TESWorldSpace* apWorldSpace) {
    (void)apUnused;
    TESWorldSpace* pWorldSpace = apWorldSpace;
    apWorldSpace = 0; // Q14: release parameter home slot [rsp+0x78] for handle
    BSScrapArray<ObjectRefHandle> markers;
    pWorldSpace->BuildMapMarkerList(markers, false);
    ObjectRefHandle* it = markers.begin();
    ObjectRefHandle* end = markers.end();
    auto step = [&]() { // Q14: keep iterator address-taken so MSVC spills it to [rsp+0x80]
        ObjectRefHandle handle = *it;
        NiPointer<TESObjectREFR> spRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spRef);
        TESObjectREFR* pRef = spRef.m_pObject;
        if (pRef) {
            MapMarkerData* pMarker = FUN_14047fcc0(pRef);
            if (pMarker && !pMarker->GetHidden()) {
                bool bWasHidden = !pMarker->GetVisible();
                pMarker->SetVisible(true);
                pRef->AddChange(static_cast<int>(0x80000000u));
                TravelMarkerStateChange::NotifyOfChange(handle, pMarker, 0, bWasHidden);
            }
            pRef->DecRefCount();
        }
    };
    for (; it != end; ++it) {
        step();
    }
    return 1;
}
}   // namespace f4m_1413c0ef0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
