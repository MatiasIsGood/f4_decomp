// src/f4staging/f4blk_1405e0000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1405e3b80
namespace f4m_1405e3b80 {
// src: modding community
struct BSHandleRefObject {
    virtual void Destroy();
    virtual void DeleteThis();

    long refCount;
};

// src: modding community
struct TESObjectREFR {
    void* formVtable;
    uint64_t formFlagsAndID;
    void* formEditorData;
    void* formData;
    BSHandleRefObject handleRefObject;
};

// src: modding community
template <class T>
struct NiPointer {
    NiPointer() : pointer(nullptr) {}

    void Release()
    {
        if (pointer) {
            BSHandleRefObject& handle = pointer->handleRefObject;
            if ((_InterlockedDecrement(&handle.refCount) & 0x3FF) == 0) {
                handle.DeleteThis();
            }
        }
    }

    T* pointer;
};

// src: reasoned name from the reference lookup
struct ReferenceHandle {
    uint32_t value;
};

// src: reasoned names from the reference comparison
struct ReferenceComparisonEntry {
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    ReferenceHandle referenceHandle;
};

struct ReferenceComparisonContext {
    TESObjectREFR* origin;
};

__declspec(noalias) bool FUN_14000ac90(const ReferenceHandle& handle, NiPointer<TESObjectREFR>& reference);
__declspec(noalias) float FUN_14040f620(TESObjectREFR* reference, TESObjectREFR* origin, bool useCenter, bool ignoreHeight);
extern const float DAT_142c48d68;

// src: reasoned name from comparing the results for two references
int CompareReferenceDistances(const ReferenceComparisonContext& context,
    const ReferenceComparisonEntry& first, const ReferenceComparisonEntry& second)
{
    ReferenceHandle firstHandle = first.referenceHandle;
    NiPointer<TESObjectREFR> firstReference;
    FUN_14000ac90(firstHandle, firstReference);

    const float unavailable = DAT_142c48d68;
    float firstDistance = firstReference.pointer
        ? FUN_14040f620(firstReference.pointer, context.origin, false, false)
        : unavailable;

    ReferenceHandle secondHandle = second.referenceHandle;
    NiPointer<TESObjectREFR> secondReference;
    FUN_14000ac90(secondHandle, secondReference);

    float secondDistance = secondReference.pointer
        ? FUN_14040f620(secondReference.pointer, context.origin, false, false)
        : unavailable;

    int result = 0;
    if (firstDistance != secondDistance) {
        if (firstDistance == unavailable) {
            result = 1;
        } else if (secondDistance == unavailable) {
            result = -1;
        } else {
            result = static_cast<int>(firstDistance - secondDistance);
        }
    }

    secondReference.Release();
    firstReference.Release();
    return result;
}
}   // namespace f4m_1405e3b80
