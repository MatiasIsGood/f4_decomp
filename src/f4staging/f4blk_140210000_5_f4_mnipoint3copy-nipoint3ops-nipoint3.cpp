// src/f4staging/f4blk_140210000_5_f4_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x140215050
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140215050 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class TESBoundObject;
class TESObjectCELL;
class TESWorldSpace;
class TESObjectREFR;
class TESDataHandler;

extern float DAT_1458dfe44;               // fallback placement distance when bound XY size is non-positive
extern NiPoint3 DAT_145c08da0;            // default placement angle
extern TESDataHandler* DAT_1458cf080;     // TESDataHandler singleton

// src: PC_PDB_2019 (class name). Typed wrapper over BSUntypedPointerHandle<21, 5>.
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

extern ObjectRefHandle DAT_1458df96c;     // current workshop placement reference handle

// src: PC_PDB_2019 (class name). Reasoned intrusive refcount field at offset 0.
class ExtraDataList {
public:
    ~ExtraDataList();

    static void operator delete(void* apMem)
    {
        MemoryManager::Instance().Deallocate(apMem, false);
    }

    long iRefCount;
};

// Intrusive ref-counted pointer for ExtraDataList inside NEW_REFR_DATA.
struct ExtraDataListSmartPtr {
    ExtraDataListSmartPtr() : pPtr(nullptr) {}
    __forceinline ~ExtraDataListSmartPtr()
    {
        ExtraDataList* p = pPtr;
        if (p && _InterlockedDecrement(&p->iRefCount) == 0) {
            delete p;
        }
    }

    ExtraDataList* pPtr;
};

// src: PC_PDB_2019 (struct name). Reasoned layout of fields initialized before CreateReferenceAtLocation.
struct NEW_REFR_DATA {
    NEW_REFR_DATA(const NiPoint3& arLocation, const NiPoint3& arAngle, TESBoundObject* apObject, TESObjectCELL* apInterior, TESWorldSpace* apWorld)
        : kLocation(arLocation)
        , kAngle(arAngle)
        , pObject(apObject)
        , pInterior(apInterior)
        , pWorld(apWorld)
        , pReference(nullptr)
        , pAddMarker(nullptr)
        , pUnk48(nullptr)
        , spExtra()
        , pUnk58(nullptr)
        , pUnk60(nullptr)
        , bForcePersist(false)
        , bClearStillLoading(false)
        , bInitiallyDisabled(false)
        , bIsTemp(true)
        , bUnk6C(false)
        , bUnk6D(false)
    {}

    virtual void HandleExterior();

    NiPoint3 kLocation;             // 0x08
    NiPoint3 kAngle;                // 0x14
    TESBoundObject* pObject;        // 0x20
    TESObjectCELL* pInterior;       // 0x28
    TESWorldSpace* pWorld;          // 0x30
    TESObjectREFR* pReference;      // 0x38
    void* pAddMarker;               // 0x40
    void* pUnk48;                   // 0x48
    ExtraDataListSmartPtr spExtra;  // 0x50
    void* pUnk58;                   // 0x58
    void* pUnk60;                   // 0x60
    bool bForcePersist;             // 0x68
    bool bClearStillLoading;        // 0x69
    bool bInitiallyDisabled;        // 0x6a
    bool bIsTemp;                   // 0x6b
    bool bUnk6C;                    // 0x6c
    bool bUnk6D;                    // 0x6d
};

// src: PC_PDB_2019 (class and member names).
class TESBoundObject {
public:
    float GetBoundXYSize() const;
};

// src: PC_PDB_2019 (class and member names).
class TESDataHandler {
public:
    ObjectRefHandle CreateReferenceAtLocation(NEW_REFR_DATA& arData);
};

namespace Workshop {

// src: PC_PDB_2019 (struct name). Reasoned layout of camera look origin/direction and cell/worldspace pointers.
struct ContextData {
    NiPoint3 kLookPos;          // 0x00
    NiPoint3 kLookDir;          // 0x0c
    uint64_t uiUnk18;           // 0x18
    TESObjectCELL* pCell;       // 0x20
    TESWorldSpace* pWorldSpace; // 0x28
};

// Spawns a temporary workshop placement reference 1000 units below the look point and stores its handle.
void InitializePlacementReference(const ContextData& arContext, TESBoundObject& arObject)
{
    NiPoint3 kPos = (arObject.GetBoundXYSize() > 0.0f)
        ? (arContext.kLookPos + arContext.kLookDir * arObject.GetBoundXYSize())
        : (arContext.kLookPos + arContext.kLookDir * DAT_1458dfe44);
    kPos.z -= 1000.0f;

    NEW_REFR_DATA kData(kPos, DAT_145c08da0, &arObject, arContext.pCell, arContext.pWorldSpace);
    DAT_1458df96c = DAT_1458cf080->CreateReferenceAtLocation(kData);
}

} // namespace Workshop
}   // namespace f4m_140215050
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
