// src/f4staging/f4blk_1401c0000_3_f4_mbsscraparray-bstarrayheap-bstarray-nipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSHandleRefObject.h"
#include "BSIntrusiveRefCounted.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include <new>

// @f4 0x1401c3a10
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_1401c3a10 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiNode;
class NiAVObject;
class BSGeometry;
class BSTriShape;
class TESObjectREFR;
class TESObjectCELL;
class TESNPC;
class AIProcess;
class Actor;
class HandleManager;
class BSClothExtraData;
class BipedAnim;
class hclBSWorld;
class TESObjectARMA;
struct BIPOBJECT;

template <class THandleObject, class THandleType = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public THandleType
{
public:
    BSPointerHandle(const BSPointerHandle& aRhs) { this->iBits = aRhs.iBits; }
};

enum BIPED_OBJECT
{
    BIPED_OBJECT_NONE = -1
};

namespace BSVisit
{
    enum BSVisitControl
    {
        BSVISIT_CONTINUE = 0,
        BSVISIT_STOP = 1
    };
}

namespace BSContainer
{
    enum ForEachResult
    {
        FOREACH_STOP = 0,
        FOREACH_CONTINUE = 1
    };
}

template <class TPointerObject>
class NiPointer
{
public:
    NiPointer(TPointerObject* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(TPointerObject* apObject)
    {
        if (m_pObject != apObject)
        {
            TPointerObject* pOldObject = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldObject)
                pOldObject->DecRefCount();
        }
        return *this;
    }
    operator TPointerObject*() const { return m_pObject; }
    TPointerObject* operator->() const { return m_pObject; }
    bool operator!=(const NiPointer& ptr) const { return m_pObject != ptr.m_pObject; }

    TPointerObject* m_pObject;
};

template <class TElement, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    typedef BSTArrayAllocatorFunctor<TAllocator> AllocatorFunctor;

    explicit BSTArray(uint32_t auiCount)
    {
        InitialReserve(AllocatorFunctor(this), auiCount, sizeof(TElement));
    }
    ~BSTArray()
    {
        TElement* pItems = static_cast<TElement*>(this->QBuffer());
        if (pItems)
        {
            uint32_t uiSize = size;
            for (uint32_t uiIndex = 0; uiIndex < uiSize; ++uiIndex)
                pItems[uiIndex].~TElement();
            this->Deallocate();
            size = 0;
        }
    }
    template <class TItem>
    void Add(const TItem& arItem)
    {
        uint32_t uiIndex = AddUninitialized(AllocatorFunctor(this), this->QAllocSize(), sizeof(TElement));
        if (uiIndex != uint32_t(-1))
            new (static_cast<TElement*>(this->QBuffer()) + uiIndex) TElement(arItem);
    }
    TElement* begin() { TElement* pBegin = 0; if (size) pBegin = static_cast<TElement*>(this->QBuffer()); return pBegin; }
    TElement* end() { TElement* pEnd = 0; if (size) pEnd = static_cast<TElement*>(this->QBuffer()) + size; return pEnd; }
    template <class TFunctor>
    BSContainer::ForEachResult ForEach(TFunctor& arFunctor)
    {
        TElement* pIter = begin();
        TElement* pEnd = end();
        for (; pIter != pEnd; ++pIter)
        {
            if (arFunctor(*pIter) != BSContainer::FOREACH_CONTINUE)
                return BSContainer::FOREACH_STOP;
        }
        return BSContainer::FOREACH_CONTINUE;
    }
};

template <class TElement>
class BSScrapArray : public BSTArray<TElement, BSScrapArrayAllocator>
{
public:
    explicit BSScrapArray(uint32_t auiCount) : BSTArray<TElement, BSScrapArrayAllocator>(auiCount) {}
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0x10, true); }
    static void operator delete(void* pvMem);

    virtual void unknown010();   // slot 2 (+0x10)
    virtual void unknown018();   // slot 3 (+0x18)
    virtual NiNode* IsNode();   // slot 4 (+0x20)
    virtual void unknown028();   // slot 5 (+0x28)
    virtual void unknown030();   // slot 6 (+0x30)
    virtual void unknown038();   // slot 7 (+0x38)
    virtual BSGeometry* IsGeometry();   // slot 8 (+0x40)
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;   // 0x10
    NiObject* m_spControllers;   // 0x18
    void* pExtra;   // 0x20
};

struct NiBound
{
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;   // 0x28
    NiTransform m_kLocal;   // 0x30
    NiTransform m_kWorld;   // 0x70
    NiBound m_kWorldBound;   // 0xb0
    NiTransform m_kPreviousWorld;   // 0xc0
    NiObject* m_spCollisionObject;   // 0x100
    uint64_t m_uFlags;   // 0x108
    uint64_t uiUserData;   // 0x110
    float fFadeAmount;   // 0x118
    unsigned char eMultType;   // 0x11c
    unsigned char cMeshLODFadingLevel;   // 0x11d
    unsigned char ucCurrentMeshLODLevel;   // 0x11e
    unsigned char ucPreviousMeshLODLevel;   // 0x11f
};

template <class TNiTArrayElement, class TNiTArrayAllocator>
class NiTArray
{
public:
    virtual ~NiTArray();

    void Compact();
    // Q14: Gamebryo NiTArray::UpdateSize form
    void UpdateSize()
    {
        while (m_usSize > 0)
        {
            if (m_pBase[m_usSize - 1] != TNiTArrayElement(0))
                break;
            m_usSize--;
        }
    }
    unsigned int GetSize() const { return m_usSize; }
    TNiTArrayElement& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    TNiTArrayElement* m_pBase;   // 0x8
    unsigned short m_usMaxSize;   // 0x10
    unsigned short m_usSize;   // 0x12
    unsigned short m_usESize;   // 0x14
    unsigned short m_usGrowBy;   // 0x16
};

template <class TNewElement>
class NiTNewInterface
{
};

template <class TNiTObjectArrayElement>
class NiTObjectArray : public NiTArray<TNiTObjectArrayElement, NiTNewInterface<TNiTObjectArrayElement> >
{
};

class NiNode : public NiAVObject
{
public:
    NiNode(unsigned int uiChildArraySize);

    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);   // slot 58 (+0x1d0)
    virtual void unknown1d8();   // slot 59 (+0x1d8)
    virtual void unknown1e0();   // slot 60 (+0x1e0)
    virtual void DetachChild(NiAVObject* apChild);   // slot 61 (+0x1e8)

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;   // 0x120
    unsigned int DirtyState;   // 0x138
    float fMeshLODFadeAmount;   // 0x13c
};

namespace BSSkin
{
    class Instance : public NiObject
    {
    public:
        BSTArray<NiAVObject*, BSTArrayHeapAllocator> Bones;   // 0x10
        BSTArray<NiTransform*, BSTArrayHeapAllocator> WorldTransforms;   // 0x28
        void* spSkinData;   // 0x40
        NiAVObject* pRootParent;   // 0x48
    };
}

class BSGeometry : public NiAVObject
{
public:
    NiBound kModelBound;   // 0x120
    NiObject* spEffectState;   // 0x130
    NiObject* spShaderProperty;   // 0x138
    BSSkin::Instance* spSkinInstance;   // 0x140
};

class BSTriShape : public BSGeometry
{
};

class TESModel
{
public:
    virtual ~TESModel();   // slot 0 (+0x0)
    virtual void unknown008();   // slot 1 (+0x8)
    virtual void unknown010();   // slot 2 (+0x10)
    virtual void unknown018();   // slot 3 (+0x18)
    virtual void unknown020();   // slot 4 (+0x20)
    virtual void unknown028();   // slot 5 (+0x28)
    virtual void unknown030();   // slot 6 (+0x30)
    virtual const char* GetModel() const;   // slot 7 (+0x38)

    BSFixedString cModel;   // 0x8
    void* pTextures;   // 0x10
    void* pMaterialSwaps;   // 0x18
    void* pFaceGenData;   // 0x20
    unsigned int uiTextureCount;   // 0x28
    unsigned char ucFlags;   // 0x2c
};

struct BIPOBJECT
{
    TESForm* pParent;   // 0x0
    void* pInstanceData;   // 0x8
    TESForm* pPart;   // 0x10
    TESObjectARMA* pAddon;   // 0x18
    TESModel* pPartModel;   // 0x20
    NiAVObject* pPartClone;   // 0x28
    void* pModExtra;   // 0x30
    void* pHitEffect;   // 0x38
    uint64_t unk40;   // 0x40
    uint64_t unk48;   // 0x48
    uint64_t unk50;   // 0x50
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    void GetTransform(NiTransform& arTransform) const;

    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4a0();
    virtual void unknown4a8();
    virtual void unknown4b0();
    virtual void unknown4b8();
    virtual void unknown4c0();
    virtual void unknown4c8();
    virtual void unknown4d0();
    virtual void unknown4d8();
    virtual void unknown4e0();
    virtual void unknown4e8();
    virtual void unknown4f0();
    virtual void unknown4f8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5a0();
    virtual void unknown5a8();
    virtual void unknown5b0();
    virtual void unknown5b8();
    virtual void unknown5c0();
    virtual void unknown5c8();
    virtual void unknown5d0();
    virtual void unknown5d8();
    virtual void unknown5e0();
    virtual void unknown5e8();
    virtual void unknown5f0();
    virtual void unknown5f8();
    virtual void unknown600();
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();
    virtual void unknown630();
    virtual void unknown638();
    virtual void unknown640();
    virtual void unknown648();
    virtual void unknown650();
    virtual void unknown658();
    virtual void unknown660();
    virtual void unknown668();
    virtual void unknown670();
    virtual void unknown678();
    virtual void unknown680();
    virtual void unknown688();
    virtual void unknown690();
    virtual void unknown698();
    virtual void unknown6a0();
    virtual void unknown6a8();
    virtual void unknown6b0();
    virtual void unknown6b8();
    virtual void unknown6c0();
    virtual void unknown6c8();
    virtual void unknown6d0();
    virtual void unknown6d8();
    virtual void unknown6e0();
    virtual void unknown6e8();
    virtual void unknown6f0();
    virtual void unknown6f8();
    virtual void unknown700();
    virtual void unknown708();
    virtual void unknown710();
    virtual void unknown718();
    virtual void unknown720();
    virtual void unknown728();
    virtual void unknown730();
    virtual void unknown738();
    virtual void unknown740();
    virtual void unknown748();
    virtual bool unknown750(unsigned int auiFlag);   // slot 234 (+0x750)

    uint64_t unk030;   // 0x30
    uint64_t unk038;   // 0x38
    uint64_t unk040;   // 0x40
    uint64_t unk048;   // 0x48
    uint64_t unk050;   // 0x50
    uint64_t unk058;   // 0x58
    uint64_t unk060;   // 0x60
    uint64_t unk068;   // 0x68
    uint64_t unk070;   // 0x70
    uint64_t unk078;   // 0x78
    uint64_t unk080;   // 0x80
    uint64_t unk088;   // 0x88
    uint64_t unk090;   // 0x90
    uint64_t unk098;   // 0x98
    uint64_t unk0a0;   // 0xa0
    uint64_t unk0a8;   // 0xa8
    uint64_t unk0b0;   // 0xb0
    TESObjectCELL* pParentCell;   // 0xb8
};

class AIProcess
{
public:
    BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable>* GetBoneScaleMap(Actor& arActor, bool abFirstPerson, NiAVObject* apObject) const;
    void RefreshClothExtraDataCache(const Actor& arActor);
};

class Actor : public TESObjectREFR
{
public:
    TESNPC* GetNPC() const;
    int GetSex() const;

    uint64_t unk0c0;   // 0xc0
    uint64_t unk0c8;   // 0xc8
    uint64_t unk0d0;   // 0xd0
    uint64_t unk0d8;   // 0xd8
    uint64_t unk0e0;   // 0xe0
    uint64_t unk0e8;   // 0xe8
    uint64_t unk0f0;   // 0xf0
    uint64_t unk0f8;   // 0xf8
    uint64_t unk100;   // 0x100
    uint64_t unk108;   // 0x108
    uint64_t unk110;   // 0x110
    uint64_t unk118;   // 0x118
    uint64_t unk120;   // 0x120
    uint64_t unk128;   // 0x128
    uint64_t unk130;   // 0x130
    uint64_t unk138;   // 0x138
    uint64_t unk140;   // 0x140
    uint64_t unk148;   // 0x148
    uint64_t unk150;   // 0x150
    uint64_t unk158;   // 0x158
    uint64_t unk160;   // 0x160
    uint64_t unk168;   // 0x168
    uint64_t unk170;   // 0x170
    uint64_t unk178;   // 0x178
    uint64_t unk180;   // 0x180
    uint64_t unk188;   // 0x188
    uint64_t unk190;   // 0x190
    uint64_t unk198;   // 0x198
    uint64_t unk1a0;   // 0x1a0
    uint64_t unk1a8;   // 0x1a8
    uint64_t unk1b0;   // 0x1b0
    uint64_t unk1b8;   // 0x1b8
    uint64_t unk1c0;   // 0x1c0
    uint64_t unk1c8;   // 0x1c8
    uint64_t unk1d0;   // 0x1d0
    uint64_t unk1d8;   // 0x1d8
    uint64_t unk1e0;   // 0x1e0
    uint64_t unk1e8;   // 0x1e8
    uint64_t unk1f0;   // 0x1f0
    uint64_t unk1f8;   // 0x1f8
    uint64_t unk200;   // 0x200
    uint64_t unk208;   // 0x208
    uint64_t unk210;   // 0x210
    uint64_t unk218;   // 0x218
    uint64_t unk220;   // 0x220
    uint64_t unk228;   // 0x228
    uint64_t unk230;   // 0x230
    uint64_t unk238;   // 0x238
    uint64_t unk240;   // 0x240
    uint64_t unk248;   // 0x248
    uint64_t unk250;   // 0x250
    uint64_t unk258;   // 0x258
    uint64_t unk260;   // 0x260
    uint64_t unk268;   // 0x268
    uint64_t unk270;   // 0x270
    uint64_t unk278;   // 0x278
    uint64_t unk280;   // 0x280
    uint64_t unk288;   // 0x288
    uint64_t unk290;   // 0x290
    uint64_t unk298;   // 0x298
    uint64_t unk2a0;   // 0x2a0
    uint64_t unk2a8;   // 0x2a8
    uint64_t unk2b0;   // 0x2b0
    uint64_t unk2b8;   // 0x2b8
    uint64_t unk2c0;   // 0x2c0
    uint64_t unk2c8;   // 0x2c8
    uint64_t unk2d0;   // 0x2d0
    uint64_t unk2d8;   // 0x2d8
    uint64_t unk2e0;   // 0x2e0
    uint64_t unk2e8;   // 0x2e8
    uint64_t unk2f0;   // 0x2f0
    uint64_t unk2f8;   // 0x2f8
    AIProcess* pCurrentProcess;   // 0x300
};

class TESObjectARMA
{
public:
    TESModel* GetFacebonesTESModel(int aeSex);
};

NiNode* DemandFaceBonesModel(const char* apModelName);
extern BSSpinLock DAT_1458d4b30;
extern const float DAT_142c48d60;

class TESNPC
{
public:
    void ScaleFaceBones(NiAVObject* apObject, bool abScale) const;
    void BakeChargenMorphs(NiNode* apNode, NiNode* apFaceBones, const BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable>* apBoneScaleMap);
};

class bhkWorld
{
public:
    uint64_t unk000;   // 0x0
    uint64_t unk008;   // 0x8
    uint64_t unk010;   // 0x10
    uint64_t unk018;   // 0x18
    uint64_t unk020;   // 0x20
    uint64_t unk028;   // 0x28
    uint64_t unk030;   // 0x30
    uint64_t unk038;   // 0x38
    uint64_t unk040;   // 0x40
    uint64_t unk048;   // 0x48
    uint64_t unk050;   // 0x50
    uint64_t unk058;   // 0x58
    uint64_t unk060;   // 0x60
    uint64_t unk068;   // 0x68
    uint64_t unk070;   // 0x70
    uint64_t unk078;   // 0x78
    uint64_t unk080;   // 0x80
    uint64_t unk088;   // 0x88
    uint64_t unk090;   // 0x90
    uint64_t unk098;   // 0x98
    uint64_t unk0a0;   // 0xa0
    uint64_t unk0a8;   // 0xa8
    uint64_t unk0b0;   // 0xb0
    uint64_t unk0b8;   // 0xb8
    uint64_t unk0c0;   // 0xc0
    uint64_t unk0c8;   // 0xc8
    uint64_t unk0d0;   // 0xd0
    uint64_t unk0d8;   // 0xd8
    uint64_t unk0e0;   // 0xe0
    uint64_t unk0e8;   // 0xe8
    uint64_t unk0f0;   // 0xf0
    uint64_t unk0f8;   // 0xf8
    uint64_t unk100;   // 0x100
    uint64_t unk108;   // 0x108
    uint64_t unk110;   // 0x110
    uint64_t unk118;   // 0x118
    uint64_t unk120;   // 0x120
    uint64_t unk128;   // 0x128
    uint64_t unk130;   // 0x130
    uint64_t unk138;   // 0x138
    uint64_t unk140;   // 0x140
    hclBSWorld* pClothWorld;   // 0x148
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

class BSClothExtraData
{
public:
    void SetWorld(hclBSWorld* apWorld);
};

namespace BSClothUtils
{
    BSClothExtraData* CreateClothFor3d(NiAVObject& arObject, const char* apName, const NiTransform& arTransform, NiAVObject* apSkeleton);
}

class BGSDismembermentManager
{
public:
    void AddFinalizeDismembermentObject(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahActor, NiAVObject* apObject, bool abA, bool abB);
};
extern BGSDismembermentManager* DAT_1458d4bd0;
extern const char DAT_142c4bb83[];

template <class HandleType> class BSPointerHandleManager;
template <> class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

template <class TManagerObject, class TManager>
class BSPointerHandleManagerInterface
{
public:
    // Q14: proven handle-lookup body made visible so the caller knows the out-pointer does not escape
    static bool GetSmartPointer(BSPointerHandle<TManagerObject, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<TManagerObject>& spSmartPointerOut)
    {
        if (aHandle.iBits)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[uiEntryIndex];
            spSmartPointerOut = static_cast<TManagerObject*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return static_cast<TManagerObject*>(spSmartPointerOut) != 0;
    }
};

class DoAdjustSkinComplexion
{
public:
    DoAdjustSkinComplexion(BIPED_OBJECT aeBipedObject, BIPOBJECT* apObjects, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahActor)
        : eBipedObject(aeBipedObject), pObjects(apObjects), hActor(ahActor)
    {
    }
    BSVisit::BSVisitControl operator()(NiAVObject* apObject);

    BIPED_OBJECT eBipedObject;   // 0x0
    BIPOBJECT* pObjects;   // 0x8
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActor;   // 0x10
};

namespace BSVisit
{
    // Q14: the template's body, inlined at its first level as the game does
    template <class TFunctor>
    BSVisitControl TraverseScenegraphGeometries(NiAVObject* apObject, TFunctor& arFunctor)
    {
        BSVisitControl eResult = BSVISIT_CONTINUE;
        if (apObject)
        {
            BSGeometry* pGeometry = apObject->IsGeometry();
            if (pGeometry)
                return arFunctor(pGeometry);
            NiNode* pNode = apObject->IsNode();
            if (pNode)
            {
                unsigned int uiSize = pNode->m_kChildren.GetSize();
                for (unsigned int i = 0; i < uiSize; ++i)
                {
                    if (eResult == BSVISIT_STOP)
                        break;
                    eResult = TraverseScenegraphGeometries(pNode->m_kChildren.GetAt(i), arFunctor);
                }
            }
        }
        return eResult;
    }
}

struct FaceBoneFlagVisitor_1401c6ea0
{
};

struct BoneScaleVisitor_1401c6d20
{
    TESNPC* pNPC;
    BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable>* pBoneScaleMap;
};

BSVisit::BSVisitControl FUN_1401c6ea0(NiAVObject* apObject, FaceBoneFlagVisitor_1401c6ea0& arFunctor);
BSVisit::BSVisitControl FUN_1401c6d20(NiAVObject* apObject, BoneScaleVisitor_1401c6d20& arFunctor);

class BipedAnim : public BSIntrusiveRefCounted
{
public:
    NiAVObject* AttachSkinnedObject(NiNode* apNode, NiNode* apParentNode, BIPED_OBJECT aeBipedObject, bool abFirstPerson);
    void LoadFaceBonesModel(BIPED_OBJECT aeBipedObject, NiPointer<NiNode>& arspFaceBones);
    void HideShowSkinParts(BSTriShape* apShape, BIPED_OBJECT aeBipedObject, bool abFirstPerson);

    NiNode* pRoot;   // 0x8
    BIPOBJECT object[44];   // 0x10
    BIPOBJECT bufferedObjects[44];   // 0xf30
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActorRef;   // 0x1e50
};

// Q14: stand-in for the lambda the bone walk calls (its operator() is out of line in the game)
struct BoneBinder_1401c4fc0
{
    BSContainer::ForEachResult FUN_1401c4fc0(NiAVObject*& arpBone);
    BSContainer::ForEachResult operator()(NiAVObject*& arpBone) { return FUN_1401c4fc0(arpBone); }

    BipedAnim* pBiped;
    BSSkin::Instance** ppskin;
    unsigned int* puiBone;
};

// Q14: stand-in body for the same-unit loader defined ahead of the target (the game's is out of line); it only
// assigns the out-pointer
void BipedAnim::LoadFaceBonesModel(BIPED_OBJECT aeBipedObject, NiPointer<NiNode>& arspFaceBones)
{
    arspFaceBones = 0;
    DAT_1458d4b30.Lock();
    TESObjectARMA* pAddon = object[aeBipedObject].pAddon;
    if (pAddon)
    {
        NiPointer<TESObjectREFR> spactorRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hActorRef, spactorRef);
        if (spactorRef)
        {
            Actor* pActor = spactorRef->cFormType == 0x41 ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spactorRef)) : 0;
            if (pActor)
            {
                TESModel* pModel = pAddon->GetFacebonesTESModel(pActor->GetSex());
                if (pModel)
                    arspFaceBones = DemandFaceBonesModel(pModel->GetModel());
            }
        }
    }
    DAT_1458d4b30.Unlock();
}

// src: PC_PDB_2019 0x1401c3a10
NiAVObject* BipedAnim::AttachSkinnedObject(NiNode* apNode, NiNode* apParentNode, BIPED_OBJECT aeBipedObject, bool abFirstPerson)
{
    NiAVObject* pResult = 0;
    NiNode* pAttachNode = apParentNode;
    NiPointer<TESObjectREFR> spactorRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hActorRef, spactorRef);
    if (!spactorRef)
        return 0;

    apNode->m_kChildren.Compact();
    apNode->m_kChildren.UpdateSize();

    Actor* pActor = spactorRef->cFormType == 0x41 ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spactorRef)) : 0;
    if (aeBipedObject != -1 && object[aeBipedObject].pPartModel && (object[aeBipedObject].pPartModel->ucFlags & 1) && pActor)
    {
        NiPointer<NiNode> spfaceBones;
        LoadFaceBonesModel(aeBipedObject, spfaceBones);
        if (spfaceBones)
        {
            TESNPC* pNPC = pActor->GetNPC();
            FUN_1401c6ea0(spfaceBones, FaceBoneFlagVisitor_1401c6ea0());
            pNPC->ScaleFaceBones(spfaceBones, true);
            pNPC->BakeChargenMorphs(apNode, spfaceBones, 0);
            AIProcess* pProcess = pActor->pCurrentProcess;
            if (pProcess)
            {
                BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable>* pBoneScaleMap = pProcess->GetBoneScaleMap(*pActor, false, 0);
                if (!pBoneScaleMap)
                    pBoneScaleMap = pProcess->GetBoneScaleMap(*pActor, true, 0);
                if (pBoneScaleMap)
                {
                    BoneScaleVisitor_1401c6d20 kScaleVisitor = { pNPC, pBoneScaleMap };
                    FUN_1401c6d20(apNode, kScaleVisitor);
                }
            }
        }
    }

    NiNode* pSkeleton = pRoot;
    const char* pName = (aeBipedObject != -1 && object[aeBipedObject].pPartModel) ? object[aeBipedObject].pPartModel->GetModel() : DAT_142c4bb83;
    NiTransform actorTransf;
    actorTransf.m_fScale = DAT_142c48d60;
    spactorRef->GetTransform(actorTransf);
    bool bClothCreated = false;
    BSClothExtraData* pCloth = BSClothUtils::CreateClothFor3d(*apNode, pName, actorTransf, pSkeleton);
    if (pCloth)
    {
        bClothCreated = true;
        TESObjectCELL* pCell = spactorRef->pParentCell;
        if (pCell)
        {
            bhkWorld* pWorld = pCell->GetHavokWorld();
            if (pWorld)
                pCloth->SetWorld(pWorld->pClothWorld);
        }
    }

    apNode->m_kLocal.m_Translate = NiPoint3::ZERO;
    unsigned short usSkinned = 0;
    for (unsigned int i = 0; usSkinned < 2 && i < apNode->m_kChildren.GetSize(); ++i)
    {
        NiAVObject* pChild = apNode->m_kChildren.GetAt(i);
        if (pChild)
        {
            BSGeometry* pGeometry = pChild->IsGeometry();
            if (pGeometry && pGeometry->spSkinInstance)
                ++usSkinned;
        }
    }

    if (apParentNode && usSkinned >= 2)
    {
        pAttachNode = new NiNode(0);
        apParentNode->AttachChild(pAttachNode, true);
        pResult = pAttachNode;
    }

    BSScrapArray<NiPointer<NiAVObject> > TempBoneArray(apNode->m_kChildren.GetSize());
    for (unsigned int i = 0; i < apNode->m_kChildren.GetSize(); ++i)
    {
        NiAVObject* pChild = apNode->m_kChildren.GetAt(i);
        if (pChild && !pChild->IsGeometry())
        {
            TempBoneArray.Add(pChild);
            apNode->DetachChild(pChild);
            continue;
        }

        DoAdjustSkinComplexion m(aeBipedObject, object, hActorRef);
        BSVisit::TraverseScenegraphGeometries(pChild, m);
        BSSkin::Instance* pskin = pChild ? static_cast<BSGeometry*>(pChild)->spSkinInstance : 0;
        if (pskin)
        {
            if (!pResult)
                pResult = pChild;
            unsigned int uiBone = 0;
            BoneBinder_1401c4fc0 kBinder = { this, &pskin, &uiBone };
            pskin->Bones.ForEach(kBinder);
            if (pAttachNode)
            {
                if (pActor && pActor->unknown750(0x800))
                    DAT_1458d4bd0->AddFinalizeDismembermentObject(hActorRef, pChild, false, false);
                pskin->pRootParent = apParentNode;
                pAttachNode->AttachChild(pChild, true);
            }
            HideShowSkinParts(static_cast<BSTriShape*>(pChild), aeBipedObject, abFirstPerson);
        }
    }

    if (bClothCreated && pActor && pActor->pCurrentProcess)
        pActor->pCurrentProcess->RefreshClothExtraDataCache(*pActor);

    apNode->m_kChildren.Compact();
    apNode->m_kChildren.UpdateSize();
    return pResult;
}
}   // namespace f4m_1401c3a10
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
