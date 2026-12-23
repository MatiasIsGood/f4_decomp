// src/f4staging/f4blk_140330000_e_f4_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <xmmintrin.h>

// @f4 0x14033e510
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_14033e510 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class BSGeometry;
class BSMultiBoundNode;
class BSFadeNode;
class BSPortalGraph;
class bhkWorld;
struct bhkIAddToWorld;
class NiNode;
class NiSwitchNode;
class NiRTTI;
class NiCamera;
class TESWorldSpace;
class TESObjectCELL;
struct LOADED_REF_DATA;
class BGSInventoryList;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}
namespace ActorValueEvents {
struct ActorValueChangedEvent;
}

// src: PC_PDB_2019 (class key; members not in the shared header yet)
namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

// A reference-counting smart pointer.  src: PC_PDB_2019 (class key; only the layout is used here)
template <class T, class RefCount>
class BSTSmartPointer {
public:
    T* pObject;
};

struct BSTSmartPointerIntrusiveRefCount;
class ExtraDataList;
class NiCollisionObject;
class NiExtraData;
class NiTimeController;
class TESObjectLAND;
class NavMeshArray;
class BGSLightingTemplate;

int BSsprintf(char* apBuffer, size_t auiSize, const char* apFormat, ...);

namespace BSContainer {
enum ForEachResult { STOP = 0, CONTINUE = 1 };
}

namespace BSVisit {
enum BSVisitControl { BSVISIT_CONTINUE = 0, BSVISIT_STOP = 1 };
}

// A smart pointer that holds a reference on a NiRefObject.  src: Gamebryo
template <class T>
class NiPointer {
public:
    NiPointer(T* apObject = nullptr) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& aPtr) : m_pObject(aPtr.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// A Gamebryo array: the item buffer, its allocated size and the used slots.  src: Gamebryo (NiTArray)
template <class T>
class NiTArray {
public:
    virtual ~NiTArray();

    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int uiIndex) { return m_pBase[uiIndex]; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// A dynamic array on the heap.  src: PC_PDB_2019 (class key)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T* begin() { return !size ? nullptr : static_cast<T*>(QBuffer()); }
    T* end() { return !size ? nullptr : static_cast<T*>(QBuffer()) + size; }
};

// One row of a matrix: four floats, copied one by one.  src: Gamebryo (NiPoint4)
class NiPoint4 {
public:
    NiPoint4& operator=(const NiPoint4& aRow)
    {
        x = aRow.x;
        y = aRow.y;
        z = aRow.z;
        w = aRow.w;
        return *this;
    }
    float x, y, z, w;
};

// src: Gamebryo (NiMatrix3: three rows of four floats in this engine)
class NiMatrix3 {
public:
    class NiPoint3A operator*(const NiPoint3& aPoint) const;

    NiMatrix3& operator=(const NiMatrix3& aMatrix)
    {
        for (int i = 0; i < 3; ++i)
            entry[i] = aMatrix.entry[i];
        return *this;
    }

    NiPoint4 entry[3];
};

// A 16-byte aligned point, worked on with SSE.  src: PC_PDB_2019 (class key)
class __declspec(align(16)) NiPoint3A {
public:
    NiPoint3A() {}
    NiPoint3A operator-(const NiPoint3A& aPoint) const
    {
        NiPoint3A result;
        _mm_store_ps(&result.x, _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&aPoint.x)));
        return result;
    }

    union {
        struct {
            float x;
            float y;
            float z;
            float w;
        };
        __m128 m128;
    };
};

inline NiPoint3A NiMatrix3::operator*(const NiPoint3& aPoint) const
{
    NiPoint3A result;
    result.x = entry[0].x * aPoint.x + entry[1].x * aPoint.y + entry[2].x * aPoint.z;
    result.y = entry[0].y * aPoint.x + entry[1].y * aPoint.y + entry[2].y * aPoint.z;
    result.z = entry[0].z * aPoint.x + entry[1].z * aPoint.y + entry[2].z * aPoint.z;
    return result;
}

// src: Gamebryo (NiTransform)
class NiTransform {
public:
    NiTransform() : m_fScale(1.0f) {}
    NiTransform operator*(const NiTransform& aXform) const;
    NiTransform& operator=(const NiTransform& aXform)
    {
        m_Rotate = aXform.m_Rotate;
        m_Translate = aXform.m_Translate;
        m_fScale = aXform.m_fScale;
        return *this;
    }

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// The arguments of a scene graph update.  src: Gamebryo (NiUpdateData)
class NiUpdateData {
public:
    NiUpdateData() : fTime(0.0f), pCamera(nullptr), uiFlags(0), unresolved_18(0) {}

    float fTime;   // 0x0
    NiCamera* pCamera;   // 0x8
    uint64_t uiFlags;   // 0x10
    uint32_t unresolved_18;   // 0x18
};

// src: RTTI and the vtables of NiObject, NiAVObject, NiNode and BSGeometry
class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;   // slot 2
    virtual NiNode* IsNode();   // slot 4 (the const overload below takes slot 3)
    virtual const NiNode* IsNode() const;   // slot 3
    virtual NiSwitchNode* IsSwitchNode();   // slot 5
    virtual BSFadeNode* IsFadeNode();   // slot 6
    virtual BSMultiBoundNode* IsMultiBoundNode();   // slot 7
    virtual BSGeometry* IsGeometry();   // slot 8

    NiObject* Clone();
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0x10, true); }
};

// A bounding sphere.  src: Gamebryo (NiBound)
class NiBound {
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiObjectNET : public NiObject {
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraData** m_ppkExtra;
};

class NiAVObject : public NiObjectNET {
public:
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
    virtual void unresolved_vfunc_31();
    virtual void unresolved_vfunc_32();
    virtual void unresolved_vfunc_33();
    virtual void unresolved_vfunc_34();
    virtual void unresolved_vfunc_35();
    virtual void unresolved_vfunc_36();
    virtual void unresolved_vfunc_37();
    virtual void unresolved_vfunc_38();
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();
    virtual void unresolved_vfunc_41();
    virtual void unresolved_vfunc_42();
    virtual void unresolved_vfunc_43();
    virtual void unresolved_vfunc_44();
    virtual void unresolved_vfunc_45();
    virtual void unresolved_vfunc_46();
    virtual void unresolved_vfunc_47();
    virtual void unresolved_vfunc_48();
    virtual void unresolved_vfunc_49();
    virtual void unresolved_vfunc_50();
    virtual void unresolved_vfunc_51();
    virtual void UpdateWorldData(NiUpdateData* apData);   // slot 52
    virtual void unresolved_vfunc_53();
    virtual void unresolved_vfunc_54();
    virtual void unresolved_vfunc_55();
    virtual void unresolved_vfunc_56();
    virtual void unresolved_vfunc_57();

    void Update(NiUpdateData& arData);

    NiNode* m_pkParent;   // 0x28
    NiTransform m_kLocal;   // 0x30
    NiTransform m_kWorld;   // 0x70
    NiBound m_kWorldBound;   // 0xb0
    NiTransform m_kPreviousWorld;   // 0xc0
    NiPointer<NiCollisionObject> m_spCollisionObject;   // 0x100
    uint64_t m_uFlags;   // 0x108
    uint64_t uiUserData;   // 0x110
    float fFadeAmount;   // 0x118
    unsigned char eMultType;   // 0x11c
    unsigned char cMeshLODFadingLevel;   // 0x11d
    unsigned char ucCurrentMeshLODLevel;   // 0x11e
    unsigned char ucPreviousMeshLODLevel;   // 0x11f
};

class NiNode : public NiAVObject {
public:
    explicit NiNode(unsigned int auiChildArraySize);
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);   // slot 58

    NiTArray<NiPointer<NiAVObject> > m_kChildren;   // 0x120
    volatile long DirtyState;   // 0x138
    float fMeshLODFadeAmount;   // 0x13c
};

class BSGeometry : public NiAVObject {};

// NiObjectNET::SetName (0x141b97810)
void FUN_141b97810(NiObjectNET* apObject, const BSFixedString& arName);

namespace {
struct AttachReferenceFunctor;
struct UpdateGeometryFunctor;
}

namespace BSVisit {
// TraverseScenegraphGeometries<lambda> itself: the game's out-of-line copy (0x1403415f0), which the call below recurses into.
BSVisitControl FUN_1403415f0(NiAVObject* apObject, const UpdateGeometryFunctor& arFunctor);

// Visits every geometry under an object.  src: PC_PDB_2019 (BSVisit::TraverseScenegraphGeometries)
template <class F>
BSVisitControl TraverseScenegraphGeometries(NiAVObject* apObject, const F& arFunctor)
{
    BSVisitControl result = BSVISIT_CONTINUE;
    if (!apObject)
        return result;
    BSGeometry* pgeometry = apObject->IsGeometry();
    if (pgeometry)
        return arFunctor(pgeometry);
    NiNode* pnode = apObject->IsNode();
    if (pnode) {
        unsigned int uiCount = pnode->m_kChildren.GetSize();
        for (unsigned int i = 0; i < uiCount; ++i) {
            if (result == BSVISIT_STOP)
                break;
            result = FUN_1403415f0(pnode->m_kChildren.GetAt(i), arFunctor);
        }
    }
    return result;
}
}

class BSPortalGraph {
public:
    void AttachAlwaysRenderChild(NiAVObject* apChild);
};

class bhkWorld {
public:
    bool AddObjects(NiAVObject* apObject, bool abRecurse, bool abForce, unsigned int auiGroup, bool abActivate,
                    const bhkIAddToWorld* apAddToWorld);
};

namespace BSPrecomputedVisibility {
class MultiCellVisibilityData {
public:
    void RegisterDynamicObject(NiAVObject* apObject);
};
}

// The 3D a loaded cell keeps.  src: PC_PDB_2019 (struct key); only CombinedGeometry (0xc0) is read here, the fields
// before it are not identified yet.
struct LOADED_CELL_DATA {
    void* unresolved_00;
    void* unresolved_08;
    void* unresolved_10;
    BSTArray<NiPointer<NiAVObject> > unresolved_18;
    BSTArray<NiPointer<NiAVObject> > unresolved_30;
    BSTArray<NiPointer<NiAVObject> > unresolved_48;
    BSTArray<NiPointer<NiAVObject> > unresolved_60;
    BSTArray<NiPointer<NiAVObject> > unresolved_78;
    BSTArray<NiPointer<NiAVObject> > unresolved_90;
    BSTArray<NiPointer<NiAVObject> > unresolved_a8;
    BSTArray<NiPointer<NiAVObject> > CombinedGeometry;   // 0xc0: the cell's precombined objects (reasoned name)
};

class TESFullName : public BaseFormComponent {
public:
    BSFixedString strFullName;
};

// A hash set (BSTScatterTable).  src: PC_PDB_2019 (class key); its fields are not used here.
template <class T>
class BSTSet {
public:
    uint64_t unresolved_00;
    uint32_t unresolved_08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    void* pSentinel;
    void* unresolved_20;
    void* pEntries;
};

namespace BGSWaterCollisionManager {
class AutoWater;
class BGSWaterUpdateI;
}

// src: PC_PDB_2019 (layout)
class TESObjectCELL : public TESForm, public TESFullName {
public:
    template <class F>
    BSContainer::ForEachResult ForEachReference(const F& afunctor);
    BSPortalGraph* GetPortalGraph() const;
    NiNode* GetAttachedTransitionCell(const BSFixedString& arName) const;
    void AddAttachedTransitionCell(NiNode* apNode);
    bhkWorld* GetbhkWorld() const;
    bool IsInterior() const { return (sCellFlags & 1) != 0; }

    BSSpinLock GrassCreateLock;   // 0x30
    BSSpinLock GrassTaskLock;   // 0x38
    unsigned short sCellFlags;   // 0x40
    unsigned short sCellGameFlags;   // 0x42
    unsigned char cCellState;   // 0x44
    bool bAutoWaterLoaded;   // 0x45
    bool bCellDetached;   // 0x46
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;   // 0x48
    void* pCellData;   // 0x50
    TESObjectLAND* pCellLand;   // 0x58
    float fWaterHeight;   // 0x60
    NavMeshArray* pNavMeshes;   // 0x68
    BSTArray<NiPointer<TESObjectREFR> > ReferencesA;   // 0x70
    BSTSmartPointer<BGSWaterCollisionManager::AutoWater, BSTSmartPointerIntrusiveRefCount> spAutoWater;   // 0x88
    BSTSet<BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI, BSTSmartPointerIntrusiveRefCount> > WaterSet;   // 0x90
    BSSpinLock kSpinLock;   // 0xc0
    TESWorldSpace* pWorldSpace;   // 0xc8
    LOADED_CELL_DATA* pLoadedData;   // 0xd0
    BGSLightingTemplate* pLightingTemplate;   // 0xd8
};

// TESObjectCELL::ForEachReference<lambda> (0x140340fb0)
BSContainer::ForEachResult FUN_140340fb0(TESObjectCELL* apCell, const AttachReferenceFunctor& afunctor);

template <class F>
inline BSContainer::ForEachResult TESObjectCELL::ForEachReference(const F& afunctor)
{
    return FUN_140340fb0(this, afunctor);
}

// The teleport a door leads to.  src: PC_PDB_2019 (class key); the field names are reasoned (GetTeleportCell reads the
// handle at 0x8).
class DoorTeleportData {
public:
    TESObjectCELL* GetTransitionCell() const { return pTransitionCell; }

    TESObjectCELL* pTransitionCell;   // 0x0: the door's transition cell (reasoned name)
    uint32_t hLinkedDoor;   // 0x8
};

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class T>
class BSTEventSource {
public:
    BSTArray<BSTEventSink<T>*> eventSinks;
    BSTArray<BSTEventSink<T>*> pendingRegisters;
    BSTArray<BSTEventSink<T>*> pendingUnregisters;
    uint64_t lock;
    bool bNotifying;
};

class BSHandleRefObject : public NiRefObject {};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

// src: PC_PDB_2019 (layout)
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    DoorTeleportData* GetTeleport() const;
    TESWorldSpace* GetWorldSpace() const;
    void GetTransform(NiTransform& arTransform) const;
    NiAVObject* Get3DObject() const;

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};

class TESObjectDOOR {
public:
    static void AttachTransitionCell(TESObjectREFR& arDoorRef);
};

class TES {
public:
    bool IsCellLoaded(TESObjectCELL* apCell, bool abCheckAttached);
    void PreloadInterior(TESObjectCELL* apCell);
    void PreloadWorld(TESWorldSpace* apWorld, int aiX, int aiY, bool abForce);

    // 0x00-0x57 are not identified yet.
    void* unresolved_00;
    void* unresolved_08;
    void* unresolved_10;
    void* unresolved_18;
    void* unresolved_20;
    void* unresolved_28;
    void* unresolved_30;
    void* unresolved_38;
    void* unresolved_40;
    void* unresolved_48;
    void* unresolved_50;
    TESObjectCELL* pInteriorCell;   // 0x58: the loaded interior cell (reasoned name)
};

class ModelLoader {
public:
    bool IsFileQueuedForCell(TESObjectCELL* apCell, bool abCheckAll);
};

enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_HIGH = 5 };

class IOManager {
public:
    void LoadQueuedPriority(IO_TASK_PRIORITY aePriority);
};

extern TES* DAT_145aa4288;
extern ModelLoader* DAT_1458cee90;
extern IOManager* DAT_145fff088;
extern BSPrecomputedVisibility::MultiCellVisibilityData* DAT_1458d0aa8;
extern TESObjectREFR* DAT_1459d6fd0;

namespace {
// The delta from the door's own cell to its transition cell (0x14033fa30): returns the reference the transition is anchored to.
TESObjectREFR* FUN_14033fa30(NiTransform& arDeltaTransform, TESObjectREFR& arDoorRef);
bool ShouldRefMoveWithTransCell(TESForm& arForm);
// Moves a reference that goes along with the transition cell (0x14033fce0).
void FUN_14033fce0(const NiTransform& arDeltaTransform, TESObjectREFR& arAnchorRef, TESObjectREFR& arDoorRef, TESObjectREFR* apRef);

// The cell index of a coordinate.
inline float FloorCoordinate(float afValue)
{
    float fresult = static_cast<float>(static_cast<int>(afValue));
    return afValue - fresult >= 0.0f ? fresult : fresult - 1.0f;
}


// Clones each reference of the transition cell into the transition node, or moves it along with the cell (the game's
// lambda in AttachTransitionCell; its call operator is the game's 0x1403400a0).
struct AttachReferenceFunctor {
    AttachReferenceFunctor(NiTransform& arDeltaTransform, TESObjectREFR*& arpAnchorRef, TESObjectREFR& arDoorRef, bool& arbNewNode,
                           NiNode*& arpNode, NiUpdateData& arUpdateData, bhkWorld*& arpWorld)
        : rDeltaTransform(arDeltaTransform), rpAnchorRef(arpAnchorRef), rDoorRef(arDoorRef), rbNewNode(arbNewNode), rpNode(arpNode),
          rUpdateData(arUpdateData), rpWorld(arpWorld)
    {
    }
    BSContainer::ForEachResult operator()(TESObjectREFR* apRef) const
    {
        if (apRef != DAT_1459d6fd0) {
            if (ShouldRefMoveWithTransCell(*apRef)) {
                FUN_14033fce0(rDeltaTransform, *rpAnchorRef, rDoorRef, apRef);
            } else if (rbNewNode && apRef != rpAnchorRef && apRef->Get3DObject()) {
                NiPointer<NiAVObject> spclone = static_cast<NiAVObject*>(apRef->Get3DObject()->Clone());
                rpNode->AttachChild(spclone, true);
                spclone->Update(rUpdateData);
                rpWorld->AddObjects(spclone, true, true, 0, true, nullptr);
            }
        }
        return BSContainer::CONTINUE;
    }

    NiTransform& rDeltaTransform;
    TESObjectREFR*& rpAnchorRef;
    TESObjectREFR& rDoorRef;
    bool& rbNewNode;
    NiNode*& rpNode;
    NiUpdateData& rUpdateData;
    bhkWorld*& rpWorld;
};

// Refreshes the world data of each geometry of a cloned combined object (the game's lambda in AttachTransitionCell).
struct UpdateGeometryFunctor {
    BSVisit::BSVisitControl operator()(BSGeometry* apGeometry) const
    {
        apGeometry->UpdateWorldData(nullptr);
        return BSVisit::BSVISIT_CONTINUE;
    }
};
}

// src: PC_PDB_2019 0x14033e510
void TESObjectDOOR::AttachTransitionCell(TESObjectREFR& arDoorRef)
{
    DoorTeleportData* pteleport = arDoorRef.GetTeleport();
    TESObjectCELL* ptransdoor = pteleport ? pteleport->GetTransitionCell() : nullptr;
    if (!ptransdoor)
        return;

    if (DAT_145aa4288->pInteriorCell != ptransdoor) {
        if (!DAT_145aa4288->IsCellLoaded(ptransdoor, false) || DAT_1458cee90->IsFileQueuedForCell(ptransdoor, true)) {
            DAT_145aa4288->PreloadInterior(ptransdoor);
            DAT_145fff088->LoadQueuedPriority(IO_TASK_PRIORITY_HIGH);
        }
    } else {
        TESObjectCELL* pcell = arDoorRef.pParentCell;
        if (!pcell || !DAT_145aa4288->IsCellLoaded(pcell, false) || DAT_1458cee90->IsFileQueuedForCell(pcell, true)) {
            if (pcell && pcell->IsInterior()) {
                DAT_145aa4288->PreloadInterior(pcell);
                DAT_145fff088->LoadQueuedPriority(IO_TASK_PRIORITY_HIGH);
            } else if (TESWorldSpace* pworld = arDoorRef.GetWorldSpace()) {
                DAT_145aa4288->PreloadWorld(pworld, static_cast<int>(FloorCoordinate(arDoorRef.data.Location.x)) >> 12,
                                            static_cast<int>(FloorCoordinate(arDoorRef.data.Location.y)) >> 12, false);
                DAT_145fff088->LoadQueuedPriority(IO_TASK_PRIORITY_HIGH);
            }
        }
    }

    NiTransform deltatrans;
    TESObjectREFR* trans = FUN_14033fa30(deltatrans, arDoorRef);
    if (!trans)
        return;

    char pname[260];
    BSsprintf(pname, sizeof(pname), "TransitionCell%08X", arDoorRef.iFormID);
    BSFixedString name(pname);
    NiNode* pnode = nullptr;
    BSPortalGraph* pportalGraph = arDoorRef.pParentCell->GetPortalGraph();
    pnode = arDoorRef.pParentCell->GetAttachedTransitionCell(name);
    bool bnewnode = false;
    NiUpdateData ud;
    if (!pnode) {
        pnode = new NiNode(0);
        FUN_141b97810(pnode, name);
        pportalGraph->AttachAlwaysRenderChild(pnode);
        NiTransform reftrans;
        trans->GetTransform(reftrans);
        NiTransform newtrans;
        newtrans = reftrans * deltatrans;
        NiPoint3A location = arDoorRef.data.Location - deltatrans.m_Rotate * reftrans.m_Translate;
        NiTransform& rlocal = pnode->m_kLocal;
        rlocal.m_Rotate = newtrans.m_Rotate;
        rlocal.m_Translate.x = location.x;
        rlocal.m_Translate.y = location.y;
        rlocal.m_Translate.z = location.z;
        rlocal.m_fScale = newtrans.m_fScale;
        pnode->Update(ud);
        bnewnode = true;
    }

    bhkWorld* phkworld = arDoorRef.pParentCell->GetbhkWorld();
    ptransdoor->ForEachReference(AttachReferenceFunctor(deltatrans, trans, arDoorRef, bnewnode, pnode, ud, phkworld));

    if (bnewnode) {
        // Q14: the node and the world are read once, into their own variables, before the loop.
        bhkWorld* pworld = phkworld;
        NiNode* pparent = pnode;
        LOADED_CELL_DATA* ploaded = ptransdoor->pLoadedData;
        if (ploaded) {
            // Q14: a one-element array keeps the iterator in memory, as the game's code does (its twin
            // DetachCombinedObjectArt 0x1403b42e0 does the same).
            NiPointer<NiAVObject>* it[1] = {ploaded->CombinedGeometry.begin()};
            NiPointer<NiAVObject>* end = ploaded->CombinedGeometry.end();
            for (; it[0] != end; ++it[0]) {
                NiAVObject* pobject = *it[0];
                if (pobject) {
                    NiPointer<NiAVObject> spobject = pobject;
                    NiAVObject* pclone = static_cast<NiAVObject*>(spobject->Clone());
                    NiPointer<NiAVObject> spclone = pclone;
                    pparent->AttachChild(pclone, true);
                    spclone->Update(ud);
                    BSVisit::TraverseScenegraphGeometries(spclone, UpdateGeometryFunctor());
                    pworld->AddObjects(spclone, true, true, 0, true, nullptr);
                }
            }
        }
        DAT_1458d0aa8->RegisterDynamicObject(pnode);
        arDoorRef.pParentCell->AddAttachedTransitionCell(pnode);
    }
}
}   // namespace f4m_14033e510
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
