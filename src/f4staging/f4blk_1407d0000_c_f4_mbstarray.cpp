// src/f4staging/f4blk_1407d0000_c_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <string.h>
#include <new>

// @f4 0x1407dcca0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1407dcca0 {
#define BSTARRAY_SPECIAL_MEMBERS
// src: PC_PDB_2019 0x1407dcca0

class Actor;
class BGSWaterAudio;
class BSTriShape;
class NiCollisionObject;
class NiExtraDataContainer;
class NiNode;
class NiTimeController;
class TESObjectCELL;
class TESWaterDisplacement;
class TESWaterForm;
class TESWaterNormals;
class TESWaterObject;
class TESWaterReflections;
class TESWorldSpace;
class WadingWaterData;

namespace BSStringPool {
    class Entry;
}

class BSFixedString {
public:
    explicit BSFixedString(const char* apString);

    static void* operator new(size_t aSize) {
        return MemoryManager::Instance().Allocate(aSize, 0, false);
    }

    BSStringPool::Entry* pData;
};

template <class T, class TAllocator = BSTArrayHeapAllocator>
class BSTArray : public TAllocator, public BSTArrayBase {
public:
    ~BSTArray();
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject);

    template <class U>
    NiPointer& operator=(U* apObject) {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T>
class NiTArray {
public:
    virtual ~NiTArray();

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTObjectArray : public NiTArray<T> {};

struct NiPoint2 {
    float x;
    float y;
};

struct NiMatrix3 {
    float entry[3][4];
};

struct NiTransform {
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

struct NiBound {
    NiPoint3 center;
    float radius;
};

template <class TStorage, class TParent>
struct NiTFlags {
    TStorage Flags;
};

class NiObject : public NiRefObject {
public:
    virtual void NiObjSlot02();
    virtual void NiObjSlot03();
    virtual void NiObjSlot04();
    virtual void NiObjSlot05();
    virtual void NiObjSlot06();
    virtual NiNode* IsNode();
};

class NiObjectNET : public NiObject {
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

class NiAVObject : public NiObjectNET {
public:
    virtual void AvSlot08();
    virtual void AvSlot09();
    virtual void AvSlot10();
    virtual void AvSlot11();
    virtual void AvSlot12();
    virtual void AvSlot13();
    virtual void AvSlot14();
    virtual void AvSlot15();
    virtual void AvSlot16();
    virtual void AvSlot17();
    virtual void AvSlot18();
    virtual void AvSlot19();
    virtual void AvSlot20();
    virtual void AvSlot21();
    virtual void AvSlot22();
    virtual void AvSlot23();
    virtual void AvSlot24();
    virtual void AvSlot25();
    virtual void AvSlot26();
    virtual void AvSlot27();
    virtual void AvSlot28();
    virtual void AvSlot29();
    virtual void AvSlot30();
    virtual void AvSlot31();
    virtual void AvSlot32();
    virtual void AvSlot33();
    virtual void AvSlot34();
    virtual void AvSlot35();
    virtual void AvSlot36();
    virtual void AvSlot37();
    virtual void AvSlot38();
    virtual void AvSlot39();
    virtual void AvSlot40();
    virtual void AvSlot41();
    virtual void AvSlot42();
    virtual void AvSlot43();
    virtual void AvSlot44();
    virtual void AvSlot45();
    virtual void AvSlot46();
    virtual void AvSlot47();
    virtual void AvSlot48();
    virtual void AvSlot49();
    virtual void AvSlot50();
    virtual void AvSlot51();
    virtual void AvSlot52();
    virtual void AvSlot53();
    virtual void AvSlot54();
    virtual void AvSlot55();
    virtual void AvSlot56();
    virtual void AvSlot57();

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

class BSTriShape : public NiAVObject {};

class NiNode : public NiAVObject {
public:
    explicit NiNode(unsigned int auiNumChildren);
    virtual void AttachChild(NiAVObject* apkChild, bool abFirstAvail);

    static void* operator new(size_t aSize) {
        return MemoryManager::Instance().Allocate(aSize, 16, true);
    }

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    unsigned int DirtyState;
    float fMeshLODFadeAmount;
};

template <>
inline NiPointer<NiNode>& NiPointer<NiNode>::operator=(NiNode* apObject) {
    NiNode* pOld = m_pObject;
    if (pOld != apObject) {
        if (apObject) {
            apObject->IncRefCount();
        }
        m_pObject = apObject;
        if (pOld) {
            pOld->DecRefCount();
        }
    }
    return *this;
}

template <unsigned int UI_BITS, unsigned int UI_TAG_BITS>
class BSUntypedPointerHandle {
public:
    unsigned int uiHandle;
};

template <class T, class THandle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    THandle kHandle;
};

void* NiMalloc(size_t auiSize);

template <class T>
class NiTPointerAllocator {};

template <class TKey, class TVal>
class NiTMapItem {
public:
    NiTMapItem* m_pkNext;
    TKey m_key;
    TVal m_val;
};

template <class TAllocator, class TKey, class TVal>
class NiTMapBase {
public:
    explicit NiTMapBase(unsigned int auiHashSize)
        : m_uiHashSize(auiHashSize)
        , m_uiCount(0) {
        m_ppkHash = static_cast<NiTMapItem<TKey, TVal>**>(NiMalloc(m_uiHashSize * sizeof(NiTMapItem<TKey, TVal>*)));
        memset(m_ppkHash, 0, m_uiHashSize * sizeof(NiTMapItem<TKey, TVal>*));
    }

    virtual ~NiTMapBase();
    virtual unsigned int KeyToHashIndex(TKey aKey) const;
    virtual bool IsKeysEqual(TKey aKey1, TKey aKey2) const;
    virtual void SetValue(NiTMapItem<TKey, TVal>* apkItem, TKey aKey, TVal aVal);
    virtual void ClearValue(NiTMapItem<TKey, TVal>* apkItem);
    virtual NiTMapItem<TKey, TVal>* NewItem() = 0;
    virtual void DeleteItem(NiTMapItem<TKey, TVal>* apkItem) = 0;

    unsigned int m_uiHashSize;
    NiTMapItem<TKey, TVal>** m_ppkHash;
    unsigned int m_uiCount;
};

template <class TKey, class TVal>
class NiTPointerMap : public NiTMapBase<NiTPointerAllocator<size_t>, TKey, TVal> {
public:
    explicit NiTPointerMap(unsigned int auiHashSize)
        : NiTMapBase<NiTPointerAllocator<size_t>, TKey, TVal>(auiHashSize) {}

    virtual ~NiTPointerMap();
    virtual NiTMapItem<TKey, TVal>* NewItem();
    virtual void DeleteItem(NiTMapItem<TKey, TVal>* apkItem);
};

template <class T>
class NiTPointerListSingleThread {
public:
    NiTPointerListSingleThread() {
        m_uiCount = 0;
        m_pkHead = 0;
        m_pkTail = 0;
    }

    void* m_pkHead;
    void* m_pkTail;
    unsigned int m_uiCount;
};

namespace BSResource {
    enum ErrorCode {
        kNone = 0
    };
}

enum ENUM_LOD_MULT {
    kLODMultNone = 0
};

namespace BSModelDB {
    struct DBTraits {
        struct ArgsType {
            ENUM_LOD_MULT eLODFadeMult;
            unsigned int uiLoadLevel;
            bool bPrepareAfterLoad : 1;
            bool bFaceGenModel : 1;
            bool bUseErrorMarker : 1;
            bool bPerformProcess : 1;
            bool bCreateFadeNode : 1;
            bool bLoadTextures : 1;
        };
    };

    BSResource::ErrorCode Demand(const char* apFilename, NiPointer<NiNode>& arModel, const DBTraits::ArgsType& arArgs);
}

namespace BSPrecomputedVisibility {
    class MultiCellVisibilityData {
    public:
        void RegisterDynamicObject(NiAVObject* apObject);
    };
}

class BGSAutoWater {
public:
    static BSTriShape* CreateQuad(float afWidth, float afHeight, unsigned int auiSubdivs, bool abNormals, bool abUVs);
};

class BGSWaterAudio {
public:
    BGSWaterAudio();
};

class GridCellArray;
class GridDistantArray;
namespace BSResource {
    namespace Archive2 {
        struct StreamOpenedEvent;
    }
}
struct PositionPlayerEvent;

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

class TES
    : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>
    , public BSTEventSink<PositionPlayerEvent> {
public:
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
};

int BSsprintf(char* apDest, size_t auiSize, const char* apFormat, ...);

class TESWaterSystem;

extern "C" {
    extern TESWaterSystem* DAT_1458d0ab0;
    extern NiPoint2 DAT_145c08fd8;
    extern bool DAT_1438c8270;
    extern unsigned int DAT_14374a818;
    extern unsigned int DAT_14374a830;
    extern float DAT_14374a7d0;
    extern TES* DAT_145aa4288;
    extern BSPrecomputedVisibility::MultiCellVisibilityData* DAT_1458d0aa8;
    extern BGSWaterAudio* DAT_145a57a20;
    extern unsigned char DAT_145a57b40[256];
}

template <class T>
struct BSTSingletonSDMBase {
    BSTSingletonSDMBase() {
        DAT_1458d0ab0 = static_cast<T*>(this);
    }
    unsigned char ucSingletonTag;
};

struct BSSpinLockInit : public BSSpinLock {
    BSSpinLockInit() {
        owningThread = 0;
        lockCount = 0;
    }
};

class TESWaterSystem : public BSTSingletonSDMBase<TESWaterSystem> {
public:
    TESWaterSystem();

    BSFixedString* pTag;
    int iAccumulationCount;
    int iGlobalGetWaterGeometryCount;
    BSTArray<NiPointer<TESWaterObject>, BSTArrayHeapAllocator> WaterObjects;
    BSTArray<NiPointer<TESWaterReflections>, BSTArrayHeapAllocator> WaterReflections;
    BSTArray<NiPointer<TESWaterNormals>, BSTArrayHeapAllocator> WaterNormals;
    BSTArray<NiPointer<TESWaterDisplacement>, BSTArrayHeapAllocator> WaterDisplacements;
    float fBlendTimer;
    NiPoint2 fLastDisplaceOffset;
    NiPointer<NiNode> spWaterRoot;
    TESWaterForm* pCurrentWaterType;
    unsigned int uiNumExteriorReflectionsAllowed;
    unsigned int uiNumInteriorReflectionsAllowed;
    TESWorldSpace* pCustomWorldSpace;
    bool bWaterEnabled;
    int iLODWaterObjects;
    bool bUnderWater;
    bool bPartiallyUnderWater;
    bool bWaterVisible;
    unsigned int iLastFrameCounter;
    float fCameraWaterHeight;
    bool bForceWaterUpdate;
    bool bDisplayWaterSoundPlacement;
    bool bForceWaterSettings;
    bool bWaterRipplesEnabled;
    bool bClearDisplacementSimulation;
    int iMaxActorDisplacement;
    int iActiveWaterGroups;
    float fTimeSinceLastRipplePlaced;
    NiTPointerMap<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, WadingWaterData*> WadingWaterMap;
    NiTPointerListSingleThread<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > > ActorsInWaterList;
    bool bSkipNextUpdate;
    TESObjectCELL* pLastWaterCell;
    BSSpinLockInit WaterLock;
    NiPointer<NiAVObject> spDefaultDisplacementWaterObject;
};

// src: PC_PDB_2019 0x1407dcca0
TESWaterSystem::TESWaterSystem()
    : iAccumulationCount(0)
    , fLastDisplaceOffset(DAT_145c08fd8)
    , pCurrentWaterType(0)
    , pCustomWorldSpace(0)
    , bWaterEnabled(false)
    , iLODWaterObjects(0)
    , bUnderWater(false)
    , bPartiallyUnderWater(false)
    , bWaterVisible(false)
    , iLastFrameCounter(0)
    , fCameraWaterHeight(0.0f)
    , WadingWaterMap(37) {
    fBlendTimer = 0.0f;
    DAT_1438c8270 = false;
    bClearDisplacementSimulation = true;

    if (!spWaterRoot) {
        spWaterRoot = new NiNode(0);
        DAT_145aa4288->pObjRoot->AttachChild(spWaterRoot, true);
        DAT_1458d0aa8->RegisterDynamicObject(spWaterRoot);
    }

    pTag = new BSFixedString("WATER");
    uiNumExteriorReflectionsAllowed = DAT_14374a818;
    uiNumInteriorReflectionsAllowed = DAT_14374a830;
    fTimeSinceLastRipplePlaced = 10.0f;
    pLastWaterCell = 0;
    bSkipNextUpdate = false;
    bDisplayWaterSoundPlacement = false;
    bForceWaterSettings = false;
    bForceWaterUpdate = true;
    iMaxActorDisplacement = 8;
    iActiveWaterGroups = 0;

    char pfilename[260];
    NiPointer<NiNode> spmodel;
    BSsprintf(pfilename, sizeof(pfilename), "%s\\Water\\Water2048.NIF", "Meshes");

    BSModelDB::DBTraits::ArgsType kArgs;
    kArgs.eLODFadeMult = kLODMultNone;
    kArgs.uiLoadLevel = 0;
    kArgs.bPrepareAfterLoad = true;
    kArgs.bFaceGenModel = false;
    kArgs.bUseErrorMarker = true;
    kArgs.bPerformProcess = true;
    kArgs.bCreateFadeNode = false;
    kArgs.bLoadTextures = true;
    BSModelDB::Demand(pfilename, spmodel, kArgs);

    if (spmodel && spmodel->m_kChildren.m_usESize != 0) {
        NiAVObject* pChild = spmodel->m_kChildren.m_pBase[0];
        if (pChild && pChild->IsNode()) {
            NiNode* pChildNode = static_cast<NiNode*>(pChild);
            if (pChildNode->m_kChildren.m_usESize != 0) {
                spDefaultDisplacementWaterObject = pChildNode->m_kChildren.m_pBase[0].m_pObject;
            }
        }
    }

    if (!spDefaultDisplacementWaterObject) {
        float fSize = DAT_14374a7d0;
        spDefaultDisplacementWaterObject = BGSAutoWater::CreateQuad(fSize, fSize, 1, true, false);
    }

    if (!DAT_145a57a20) {
        DAT_145a57a20 = new (DAT_145a57b40) BGSWaterAudio();
    }
}
}   // namespace f4m_1407dcca0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
