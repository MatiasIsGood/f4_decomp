// src/f4staging/f4blk_1403e0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"

// @f4 0x1403e30d0
namespace f4m_1403e30d0 {
class ExtraDataList;
class TESObjectCELL;
class TESObjectREFR;
void FUN_1403e30d0(uint8_t *self,uint8_t *a1);
class ExtraDataList {
public:
    void SetPersistentCell(TESObjectCELL *);
};
class TESObjectCELL {
    friend void FUN_1403e30d0(uint8_t *self,uint8_t *a1);
public:
    bool GetPersistentCell() const;
    void RemoveReference(TESObjectREFR *);
private:
    void CellRefLockEnter();
    void CellRefLockLeave();
};
class TESObjectREFR {
public:
    void AddLight();
};

extern uint32_t DAT_1438cce04;
extern __declspec(thread) char DAT_146a8c6f9;
extern __declspec(thread) uint32_t DAT_146a8c9c0;
uint8_t * FUN_14000a8a0(uint8_t *, uint8_t *);
bool FUN_14000ab60(uint8_t *, uint8_t *);

uint32_t FUN_1403e5360(uint8_t *, uint8_t *);
char FUN_1403f4da0(uint8_t *);

inline bool bit_14(uint32_t f) { return (f >> 14) & 1; }

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
// Drops one reference of a reference-counted object and deletes it when none are left.
static __forceinline void DecRefCount(uint8_t *obj)
{
    if ((_InterlockedExchangeAdd((long *)(obj + 8), -1) - 1U & 0x3ff) == 0) {
        (*(void (**)(uint8_t *))(*(int64_t *)obj + 8))(obj);
    }
}

void FUN_1403e30d0(uint8_t *self,uint8_t *a1)
{
    int64_t v6;
    bool v7;
    char v8;
    uint32_t home_10;
    int64_t home_18;

    MemoryContextScope ctx0(0x67);
    if (!((a1 == (uint8_t *)0x0) || ((*(uint32_t *)(a1 + 0x28) & 0x3ff) != 0))) {
        home_10 = DAT_1438cce04;
    }
    else {
        FUN_14000a8a0((uint8_t *)&home_10,a1);
    }
    if ((a1 != (uint8_t *)0x0) && (*(int64_t *)(a1 + 0xe0) != 0)) {
        v7 = ((TESObjectCELL *)(self))->GetPersistentCell();
        if (v7) {
            ((TESObjectCELL *)((uint8_t *)self))->CellRefLockEnter();
            FUN_1403e5360 ((uint8_t *)(self + 0x70),a1);
            ((TESObjectCELL *)((uint8_t *)self))->CellRefLockLeave();
            home_18 = 0;
            FUN_14000ab60((uint8_t *)&home_10, (uint8_t *)&home_18);
            v6 = home_18;
            ((ExtraDataList *)(*(uint8_t **)(home_18 + 0x100)))->SetPersistentCell((TESObjectCELL *)(self));
            if (DAT_146a8c6f9 == '\0') {
                (*(void (**)(uint8_t *, bool))(*(int64_t *)self + 0x148))(self,true);
            }
            DecRefCount((uint8_t *)(v6 + 0x20));
        }
        else {
            if (*(uint8_t **)(a1 + 0xb8) != (uint8_t *)0x0) {
                ((TESObjectCELL *)(*(uint8_t **)(a1 + 0xb8)))->RemoveReference((TESObjectREFR *)(a1));
            }
            ((TESObjectCELL *)((uint8_t *)self))->CellRefLockEnter();
            FUN_1403e5360 ((uint8_t *)(self + 0x70),a1);
            (*(void (**)(uint8_t *, uint8_t *))(*(int64_t *)a1 + 0x5f8))(a1,self);
            ((TESObjectCELL *)((uint8_t *)self))->CellRefLockLeave();
            if (!bit_14(*(uint32_t *)(a1 + 0x10))) {
                v8 = FUN_1403f4da0(a1);
                if ((v8 == '\0') && (DAT_146a8c6f9 == '\0')) {
                    (*(void (**)(uint8_t *, bool))(*(int64_t *)self + 0x148))(self,true);
                }
            }
            ((TESObjectREFR *)(a1))->AddLight();
        }
    }
    return;
}
}   // namespace f4m_1403e30d0

// @f4 0x1403e3300
namespace f4m_1403e3300 {
// src: PC_PDB_2019 class layouts
class TESObject;
class TESObjectCELL;
class TESObjectLAND;
class NavMeshArray;
class ExtraDataList;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}
namespace ActorValueEvents {
struct ActorValueChangedEvent;
}

// src: PC_PDB_2019 class key and base; modding community reference count mask
class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: PC_PDB_2019 array bases
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](int index) const { return static_cast<const T*>(Allocator::data)[index]; }
};

// src: PC_PDB_2019 event sink and source names; modding community event source layout
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource {
    BSSpinLock lock;
    BSTArray<BSTEventSink<Event>*> sinks;
    BSTArray<BSTEventSink<Event>*> pendingRegisters;
    BSTArray<BSTEventSink<Event>*> pendingUnregisters;
    bool notifying;
};

// src: PC_PDB_2019 secondary bases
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

// src: PC_PDB_2019 class key and base; modding community full name component
class TESFullName : public BaseFormComponent {
    BSFixedString fullName;
};

// src: PC_PDB_2019 class name; modding community aligned position type
class __declspec(align(16)) NiPoint3A : public NiPoint3 {};

// src: PC_PDB_2019 reference data name; modding community position and rotation
struct OBJ_REFR {
    NiPoint3 angle;
    NiPoint3A location;
    TESObject* pObjectReference;
};

// src: PC_PDB_2019 reference bases and fields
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
    TESObjectCELL* pParentCell;
    OBJ_REFR data;

    bool IsDeleted() const
    {
        enum { kDeleted = 1 << 5 };  // src: modding community
        return (iFormFlags & kDeleted) != 0;
    }
};

// src: PC_PDB_2019 NiPointer template; modding community ownership semantics
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* object)
    {
        if (m_pObject != object) {
            if (object)
                object->IncRefCount();
            if (m_pObject)
                m_pObject->DecRefCount();
            m_pObject = object;
        }
        return *this;
    }

    T* get() const { return m_pObject; }

private:
    NiPointer(const NiPointer& other);
    NiPointer& operator=(const NiPointer& other);

    T* m_pObject;
};

// src: PC_PDB_2019 cell bases, fields and lock methods
class TESObjectCELL : public TESForm, public TESFullName {
public:
    TESObjectREFR* GetFirstRefr(TESObject* apObject, bool abSkipDeleted);

private:
    void CellRefLockEnter();
    void CellRefLockLeave();

    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    ExtraDataList* spExtraList;
    void* pCellData;
    TESObjectLAND* pCellLand;
    float fWaterHeight;
    NavMeshArray* pNavMeshes;
    BSTArray<NiPointer<TESObjectREFR> > ReferencesA;
};

// src: PC_PDB_2019 0x1403e3300
TESObjectREFR* TESObjectCELL::GetFirstRefr(TESObject* apObject, bool abSkipDeleted)
{
    NiPointer<TESObjectREFR> result;
    if (apObject) {
        CellRefLockEnter();
        for (int index = static_cast<int>(ReferencesA.size) - 1; index >= 0 && !result.get(); --index) {
            TESObjectREFR* reference = ReferencesA[index].get();
            if (reference) {
                reference->IncRefCount();
                TESObject* baseObject = reference->data.pObjectReference;
                if (baseObject && (!abSkipDeleted || !reference->IsDeleted()) && baseObject == apObject) {
                    result = reference;
                }
                reference->DecRefCount();
            }
        }
        CellRefLockLeave();
    }
    return result.get();
}
}   // namespace f4m_1403e3300

// @f4 0x1403e35c0
namespace f4m_1403e35c0 {
class Actor;
class BSLight;
class BSMultiBoundNode;
class BSShadowDirectionalLight;
class BSFaceGenAnimationData;
class BSFaceGenNiNode;
class BSFogProperty;
class NiAVObject;
class NiCamera;
class NiCollisionObject;
class NiExtraData;
class NiExtraDataContainer;
class NiLight;
class NiNode;
class NiTimeController;
class TESForm;
class TESObjectREFR;
struct REFR_LIGHT;

// src: PDB 1.10.155
class BSStringPool {
public:
    struct Entry;
};

extern BSFixedString DAT_1459d6e30;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        if (_InterlockedDecrement(&m_uiRefCount) == 0) {
            DeleteThis();
        }
    }

private:
    long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}

    ~NiPointer() {
        T* object = m_pObject;
        if (object) {
            object->DecRefCount();
        }
    }

    T* get() const { return m_pObject; }

private:
    T* m_pObject;
};

// The unused virtual slots preserve the inherited positions of the calls below.
class NiObject : public NiRefObject {
public:
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void slot_22();
    virtual void slot_23();
    virtual void slot_24();
    virtual void slot_25();
    virtual void slot_26();
    virtual void slot_27();
    virtual void slot_28();
    virtual void slot_29();
    virtual void slot_30();
    virtual void slot_31();
    virtual void slot_32();
    virtual void slot_33();
    virtual void slot_34();
    virtual void slot_35();
    virtual void slot_36();
    virtual void slot_37();
    virtual void slot_38();
    virtual void slot_39();
};

class NiExtraData : public NiObject {
    BSFixedString m_kName;
};

class NiObjectNET : public NiObject {
public:
    NiExtraData* GetExtraData(const BSFixedString& name) const;

private:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

class NiPoint4 {
    float m_pt[4];
};

class NiMatrix3 {
    NiPoint4 m_pEntry[3];
};

class NiTransform {
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiBound {
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiUpdateData {
public:
    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

class NiAVObject : public NiObjectNET {
public:
    virtual void slot_40();
    virtual void slot_41();
    virtual void slot_42();
    virtual void slot_43();
    virtual void slot_44();
    virtual void slot_45();
    virtual void slot_46();
    virtual void slot_47();
    virtual void UpdateDownwardPass(NiUpdateData& updateData, unsigned int flags);
    virtual void slot_49();
    virtual void slot_50();
    virtual void slot_51();
    virtual void slot_52();
    virtual void slot_53();
    virtual void slot_54();
    virtual void slot_55();
    virtual void slot_56();
    virtual void slot_57();

    NiNode* GetParent() { return m_pkParent; }
    bool HasLockedChildren() const { return (m_uFlags.Flags & LOCKED_CHILDREN) != 0; }

private:
    static const uint64_t LOCKED_CHILDREN = uint64_t(1) << 47;

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    struct {
        uint64_t Flags;
    } m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

class NiNode : public NiAVObject {
public:
    virtual void AttachChild(NiAVObject* child, bool firstAvail);
    virtual void InsertChildAt(unsigned int index, NiAVObject* child);
    virtual void DetachChild(NiAVObject* child);
    virtual void DetachChild(NiAVObject* child, NiPointer<NiAVObject>& detached);

private:
    class ChildArray {
    public:
        virtual ~ChildArray();

    private:
        NiPointer<NiAVObject>* m_pBase;
        unsigned short m_usMaxSize;
        unsigned short m_usSize;
        unsigned short m_usESize;
        unsigned short m_usGrowBy;
    };

    ChildArray m_kChildren;
    unsigned int DirtyState;
    float fMeshLODFadeAmount;
};

class BSFaceGenNiNode : public NiNode {
    NiMatrix3 BaseRotation;
    NiPointer<BSFaceGenAnimationData> spAnimationData;
    float fLastTime;

public:
    unsigned short usFlags;
};

class NiLight : public NiAVObject {};
class BSLight : public NiRefObject {};

struct REFR_LIGHT {
    NiPointer<NiLight> spLight;
    NiPointer<BSLight> spBSLight;
    float fWantDimmer;
};

class BSPortalGraph {
public:
    void DetachQAlwaysRenderChild(NiAVObject* node);
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : private Allocator, private BSTArrayBase {};

class BSDeferredDecal {
public:
    class BSDFDecal;
};

class BSNonReentrantSpinLock {
    unsigned int uiLock;
};

class ShadowSceneNode : public NiNode {
public:
    BSLight* AddLight(NiLight* light, bool dynamic);

private:
    bool bFrustumAddedToVis;
    float fStoredFarClip;
    unsigned int uiVisibleNonShadowLights;
    unsigned int uiVisibleShadowLights;
    unsigned int uiVisibleAmbientLights;
    BSTArray<NiPointer<BSLight> > lLightList;
    BSTArray<NiPointer<BSLight> > lShadowLightList;
    BSTArray<NiPointer<BSLight> > lAmbientLightList;
    BSTArray<NiPointer<BSLight> > lLightQueueAdd;
    BSTArray<NiPointer<BSLight> > lLightQueueRemove;
    BSSpinLock SSNLightQueueCrit;
    BSTArray<NiPointer<BSDeferredDecal::BSDFDecal> > DecalList;
    BSNonReentrantSpinLock DecalListLock;
    BSLight* pSunLight;
    BSLight* pCloudSunLight;
    BSShadowDirectionalLight* pSunShadowLight;
    BSLight* pLocalSunLight;
    NiPoint3 AverageLightPos;
    unsigned char cSceneGraphIndex;
    bool bDisableLightUpdate;
    bool bWireframe;
    bool bOpaqueWireframe;
    bool bAlwaysUpdateLights;
    NiPointer<BSFogProperty> spFog;

public:
    BSPortalGraph* pBSPortalGraph;
};

class BSShaderManager {
public:
    struct State {
        ShadowSceneNode* pShadowSceneNode[5];
    };
};

extern Actor* DAT_1459d6fd0;
extern BSShaderManager::State DAT_146721b70;

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual unsigned int GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent(TESForm* parent);
    virtual void CopyComponent(BaseFormComponent* from, TESForm* parent);
    virtual void CopyComponent(BaseFormComponent* from);
};

class TESFileArray;

class TESFileContainer {
    const TESFileArray* pArray;
};

enum ENUM_FORM_ID {
    ACHR_ID = 0x41
};

class TESForm : public BaseFormComponent {
public:
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void slot_22();
    virtual void slot_23();
    virtual void slot_24();
    virtual void slot_25();
    virtual void slot_26();
    virtual void slot_27();
    virtual void slot_28();
    virtual void slot_29();
    virtual void slot_30();
    virtual void slot_31();
    virtual void slot_32();
    virtual void slot_33();
    virtual void slot_34();
    virtual void slot_35();
    virtual void slot_36();
    virtual void slot_37();
    virtual void slot_38();
    virtual void slot_39();
    virtual void slot_40();
    virtual void slot_41();
    virtual void slot_42();
    virtual void slot_43();
    virtual void slot_44();
    virtual void slot_45();
    virtual void slot_46();
    virtual void slot_47();
    virtual void slot_48();
    virtual void slot_49();
    virtual void slot_50();
    virtual void slot_51();
    virtual void slot_52();
    virtual void slot_53();
    virtual void slot_54();
    virtual void slot_55();
    virtual void slot_56();
    virtual void slot_57();
    virtual void slot_58();
    virtual void slot_59();
    virtual void slot_60();
    virtual void slot_61();
    virtual void slot_62();
    virtual void slot_63();
    virtual void slot_64();
    virtual void slot_65();
    virtual void slot_66();
    virtual void slot_67();
    virtual void slot_68();
    virtual void slot_69();
    virtual void slot_70();
    virtual void slot_71();
    virtual void slot_72();
    virtual void slot_73();

    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class BSFixedStringCS {
    BSStringPool::Entry* pData;
};

class BGSLocalizedString {
    BSFixedStringCS StringData;
};

class TESFullName : public BaseFormComponent {
    BGSLocalizedString strFullName;
};

class ExtraDataList;
class TESObjectLAND;
class NavMeshArray;

class BGSWaterCollisionManager {
public:
    class AutoWater;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy>
class BSTSmartPointer {
    T* pObject;
};

namespace {

// The water update set's fields are needed for the following cell lock's layout.
struct WaterUpdateSetTraits {};
struct WaterUpdateScatterTraits {};
struct WaterUpdateHashPolicy {};
struct WaterUpdateAllocator {};
struct WaterUpdateEntry;

struct WaterUpdateScatterKernel : WaterUpdateScatterTraits, WaterUpdateHashPolicy {
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    WaterUpdateEntry* pTerminator;
};

struct WaterUpdateScatterTable : WaterUpdateScatterKernel, WaterUpdateAllocator {
    WaterUpdateEntry* pTable;
};

struct WaterUpdateSet : WaterUpdateSetTraits, WaterUpdateScatterTable {};

}  // namespace

class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSPortalGraph* GetPortalGraph() const;
    void AttachObjectToMultibounds(TESObjectREFR* apRef, bool attach, bool checkBounds);

private:
    void PerformCellNodeAttach(TESObjectREFR* apRef, NiNode* apParent, bool aMultiboundTest);

    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    void* pCellData;
    TESObjectLAND* pCellLand;
    float fWaterHeight;
    NavMeshArray* pNavMeshes;
    BSTArray<NiPointer<TESObjectREFR> > ReferencesA;
    BSTSmartPointer<BGSWaterCollisionManager::AutoWater, BSTSmartPointerIntrusiveRefCount> spAutoWater;
    WaterUpdateSet WaterSet;
    BSSpinLock kSpinLock;
};

class TESObjectREFR : public TESForm {
public:
    bool GetLight(REFR_LIGHT& lightData) const;
    bool GetEditorDead() const;

    virtual void slot_74();
    virtual void slot_75();
    virtual void slot_76();
    virtual void slot_77();
    virtual void slot_78();
    virtual void slot_79();
    virtual void slot_80();
    virtual void slot_81();
    virtual void slot_82();
    virtual void slot_83();
    virtual void slot_84();
    virtual void slot_85();
    virtual void slot_86();
    virtual void slot_87();
    virtual void slot_88();
    virtual void slot_89();
    virtual void slot_90();
    virtual void slot_91();
    virtual void slot_92();
    virtual void slot_93();
    virtual void slot_94();
    virtual void slot_95();
    virtual void slot_96();
    virtual void slot_97();
    virtual void slot_98();
    virtual void slot_99();
    virtual void slot_100();
    virtual void slot_101();
    virtual void slot_102();
    virtual void slot_103();
    virtual void slot_104();
    virtual void slot_105();
    virtual void slot_106();
    virtual void slot_107();
    virtual void slot_108();
    virtual void slot_109();
    virtual void slot_110();
    virtual void slot_111();
    virtual void slot_112();
    virtual void slot_113();
    virtual void slot_114();
    virtual void slot_115();
    virtual void slot_116();
    virtual void slot_117();
    virtual void slot_118();
    virtual void slot_119();
    virtual void slot_120();
    virtual void slot_121();
    virtual void slot_122();
    virtual void slot_123();
    virtual void slot_124();
    virtual void slot_125();
    virtual void slot_126();
    virtual void slot_127();
    virtual void slot_128();
    virtual void slot_129();
    virtual BSFaceGenNiNode* GetFaceNode();
    virtual void slot_131();
    virtual void slot_132();
    virtual void slot_133();
    virtual void slot_134();
    virtual void slot_135();
    virtual void slot_136();
    virtual void slot_137();
    virtual void slot_138();
    virtual void slot_139();
    virtual NiAVObject* Get3D() const;
};

class Actor : public TESObjectREFR {
public:
    void ReAddCasterLights(ShadowSceneNode& shadowSceneNode);
};

namespace {

class BSChildLockExtra : public NiExtraData {
public:
    class AutoLock {
    public:
        explicit AutoLock(NiAVObject* object) : pLock(nullptr) {
            if (object->HasLockedChildren()) {
                pLock = static_cast<BSChildLockExtra*>(object->GetExtraData(DAT_1459d6e30));
                if (pLock) {
                    pLock->Lock.Lock();
                }
            }
        }

        ~AutoLock() {
            if (pLock) {
                pLock->Lock.Unlock();
            }
        }

    private:
        BSChildLockExtra* pLock;
    };

private:
    BSSpinLock Lock;
};

class CellLock {
public:
    explicit CellLock(BSSpinLock* lock) : pLock(lock) { pLock->Lock(); }

    ~CellLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }

private:
    BSSpinLock* pLock;
};

}  // namespace

enum MEM_CONTEXT {
    MC_GAME_CELL = 0x67
};

extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : iOldMemContext(DAT_146a8c9c0) {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext() { DAT_146a8c9c0 = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

// src: PC_PDB_2019 0x1403e35c0
void TESObjectCELL::PerformCellNodeAttach(TESObjectREFR* apRef, NiNode* apParent, bool aMultiboundTest) {
    AutoMemContext context(MC_GAME_CELL);
    if (!apRef) {
        return;
    }
    {
        NiAVObject* node = apRef->Get3D();
        NiNode* parent = node ? node->GetParent() : nullptr;
        if (node && parent != apParent) {
            if (!GetPortalGraph()) {
                aMultiboundTest = false;
            }
            if (apParent) {
                if (parent) {
                    BSChildLockExtra::AutoLock first(apParent < parent ? apParent : parent);
                    BSChildLockExtra::AutoLock second(apParent < parent ? parent : apParent);
                    apParent->AttachChild(node, true);
                } else {
                    BSChildLockExtra::AutoLock only(apParent);
                    apParent->AttachChild(node, true);
                }
                if (aMultiboundTest && !apParent->IsMultiBoundNode()) {
                    CellLock guard(&kSpinLock);
                    AttachObjectToMultibounds(apRef, true, false);
                } else {
                    BSPortalGraph* graph = DAT_146721b70.pShadowSceneNode[0]->pBSPortalGraph;
                    if (graph) {
                        graph->DetachQAlwaysRenderChild(node);
                    }
                }
            } else {
                if (parent) {
                    BSChildLockExtra::AutoLock only(parent);
                    parent->DetachChild(node);
                }
                if (aMultiboundTest) {
                    CellLock guard(&kSpinLock);
                    AttachObjectToMultibounds(apRef, true, false);
                }
            }
            Actor* actor = apRef->cFormType == ACHR_ID ? static_cast<Actor*>(apRef) : nullptr;
            if (actor && actor != DAT_1459d6fd0) {
                REFR_LIGHT lightData;
                if (apRef->GetLight(lightData)) {
                    ShadowSceneNode* shadowSceneNode = DAT_146721b70.pShadowSceneNode[0];
                    shadowSceneNode->AddLight(lightData.spLight.get(), true);
                    actor->ReAddCasterLights(*shadowSceneNode);
                }
                if (actor->GetEditorDead()) {
                    BSFaceGenNiNode* face = actor->GetFaceNode();
                    if (face) {
                        face->usFlags |= 0x100;
                        NiUpdateData data;
                        data.fTime = 0.0f;
                        data.pCamera = nullptr;
                        data.Flags = 1;
                        data.RenderObjects = 0;
                        data.FadeNodeDepth = 0;
                        face->UpdateDownwardPass(data, 0);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1403e35c0

// @f4 0x1403e3a70
namespace f4m_1403e3a70 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
uint32_t FUN_14021f080(uint8_t *, uint8_t *);


class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
void FUN_1403e3a70(uint8_t *self, uint8_t *a2)
{

    MemoryContextScope ctx0(0x67);
    if (*(int64_t *)(self + 0xd0) != 0) {
        FUN_14021f080 ((uint8_t *)(*(int64_t *)(self + 0xd0) + 0x120),a2);
    }
    return;
}
}   // namespace f4m_1403e3a70

// @f4 0x1403e3ba0
namespace f4m_1403e3ba0 {
class TESObjectCELL;
class TESObjectCELL {
private:
    static void InitQueuedAttachSystem();
};

extern int64_t DAT_1459d6e70;
extern __declspec(thread) uint32_t DAT_146a8c9c0;
int64_t FUN_1403e88e0();

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x1403e3ba0
void TESObjectCELL::InitQueuedAttachSystem()
{
    bool v3;

    v3 = DAT_1459d6e70 == 0;
    MemoryContextScope ctx0(0x67);
    if (v3) {
        DAT_1459d6e70 = FUN_1403e88e0();
    }
    return;
}
}   // namespace f4m_1403e3ba0

// @f4 0x1403e3c90
namespace f4m_1403e3c90 {
class Handler_1403e5b50 {
public:
    void Dispatch(void* a_key, void* a_out);
};

class NiNode : public Handler_1403e5b50 {
public:
    bool IsFlagged() const { return ((flags >> 47) & 1) != 0; }

    uint8_t unk000[0x108];
    uint64_t flags;       // +0x108
};

struct Unused_1403e3c90 {};

extern BSSpinLock DAT_1459d6e38;
extern BSFixedString DAT_1459d6e30;

// (anonymous namespace)::LockChildAccess in the 2019 build's symbols (internal linkage, so it keeps its placeholder
// name here). Under the global lock: the first time, sets the node's flag bit 47 and creates its extra data.
void FUN_1403e3c90(NiNode& arNode)
{
    BSAutoLock<BSSpinLock> guard(DAT_1459d6e38);
    if (!arNode.IsFlagged()) {
        arNode.flags |= 0x800000000000ull;
        Unused_1403e3c90 out;
        arNode.Dispatch(&DAT_1459d6e30, &out);
    }
}
}   // namespace f4m_1403e3c90

// @f4 0x1403e3fb0
namespace f4m_1403e3fb0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 (class BSNonReentrantSpinLock, 4 bytes: the lock word); body as in verified work/140f8de20.
class BSNonReentrantSpinLock
{
public:
	void Lock()
	{
		// Q14: the spin counter as a brace-initialised POD local (by-value aggregate recipe) puts it in ebx, the lock pointer in rdi.
		struct SpinCount { uint32_t uiCount; };
		SpinCount kSpin = { 0 };
		while (_InterlockedCompareExchange((long*)&uiLock, 1, 0) != 0)
		{
			if (kSpin.uiCount < 10000)
			{
				++kSpin.uiCount;
				Sleep(0);
			}
			else
			{
				Sleep(1);
			}
		}
		_mm_mfence();
	}
	void Unlock()
	{
		_mm_mfence();
		_InterlockedExchange((long*)&uiLock, 0);
	}

	volatile uint32_t uiLock;
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* p = 0) : m_pObject(p) { if (m_pObject) m_pObject->IncRefCount(); }
	~NiPointer() { if (m_pObject) { unsigned int uiCount = _InterlockedDecrement((long*)&m_pObject->m_uiRefCount); if (!uiCount) m_pObject->DeleteThis(); } }
	T* m_pObject;
};

class NiNode;
class TESObjectREFR;
class QueuedCellAttach : public NiRefObject
{
public:
	using NiRefObject::DeleteThis;
};

class QueuedCellAttachManager
{
public:
	char pad00[0x50];
	BSNonReentrantSpinLock Lock;   // 0x50
};

// Anonymous-namespace members of QueuedCellAttachManager, written as free functions with the same ABI.
void FUN_1403e4940(QueuedCellAttachManager* apThis, TESObjectREFR& aChildRef, NiPointer<QueuedCellAttach>& arspOut);
void FUN_1403e46f0(QueuedCellAttachManager* apThis, const NiPointer<NiNode>& apParentNode, TESObjectREFR& aChildRef, bool aRunMultiboundTest);

// src: PC_PDB_2019 0x1403e3fb0
// `anonymous namespace'::QueuedCellAttachManager::QueueAttach(NiPointer<NiNode> const&, TESObjectREFR&, bool)
void FUN_1403e3fb0(QueuedCellAttachManager* apThis, const NiPointer<NiNode>& apParentNode, TESObjectREFR& aChildRef, bool aRunMultiboundTest)
{
	BSAutoLock<BSNonReentrantSpinLock> kLocker(apThis->Lock);
	NiPointer<QueuedCellAttach> spExisting;
	FUN_1403e4940(apThis, aChildRef, spExisting);
	FUN_1403e46f0(apThis, apParentNode, aChildRef, aRunMultiboundTest);
}
}   // namespace f4m_1403e3fb0
