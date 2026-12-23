// src/f4staging/f4blk_1407d0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "Setting.h"
#include <intrin.h>

// @f4 0x1407d1080
namespace f4m_1407d1080 {
class NiAVObject;
class NiNode;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;

struct NiMatrix3 { float m_entry[3][4]; }; // Three rows of four floats.
struct NiTransform { NiMatrix3 m_Rotate; NiPoint3 m_Translate; float m_fScale; };
struct NiBound { NiPoint3 m_kCenter; float m_fRadius; };

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    long DecRefCount()
    {
        long lRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (lRefCount == 0)
            DeleteThis();
        return lRefCount;
    }

    long m_uiRefCount;   // +0x08
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class NiObject : public NiRefObject {};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* m_pkExtraData;
};

template <class T, class Owner>
struct NiTFlags
{
    T flags;
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTFlags<uint64_t, NiAVObject> m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};


template <class T>
struct NiTObjectArray
{
    virtual ~NiTObjectArray();
    T* m_pBase;
    uint16_t m_usMaxSize, m_usSize, m_usESize;
};

class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

namespace BSResource { enum ErrorCode : int; }
namespace BSModelDB
{
    struct DBTraits
    {
        struct ArgsType
        {
            ArgsType() : uiUnknown00(0), uiUnknown04(0), bFlag0(true), bFlag1(false), bFlag2(true), bFlag3(true), bFlag4(false), bFlag5(true) {}
            unsigned int uiUnknown00;
            unsigned int uiUnknown04;
            bool bFlag0 : 1;
            bool bFlag1 : 1;
            bool bFlag2 : 1;
            bool bFlag3 : 1;
            bool bFlag4 : 1;
            bool bFlag5 : 1;
        };
    };

    BSResource::ErrorCode Demand(const char*, NiPointer<NiNode>&, const DBTraits::ArgsType&);
}

class BSShaderUtil
{
public:
    static void SetTexturesCanDegrade(NiAVObject*, bool);
};

int BSsprintf(char*, size_t, const char*, ...);
void FUN_141b10fd0(BSTArrayHeapAllocator*);
void FUN_141b10d00(BSTArrayBase*);

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray
{
public:
    BSTArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    Allocator allocator;
    BSTArrayBase base;
};

class BGSAutoWater;
extern BGSAutoWater* DAT_1458d0ab8; // pInstanceS

template<class T> struct BSTSingletonSDMOpStaticBuffer {};
template<class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template<class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template<class T, template<class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > >
{
    BSTSingletonSDM() { DAT_1458d0ab8 = static_cast<T*>(this); }
};

class BSMultiBoundAABB;
class BGSAutoWater : public BSTSingletonSDM<BGSAutoWater, BSTSingletonSDMOpStaticBuffer>
{
public:
    BGSAutoWater();
    BSTArray<NiPointer<BSMultiBoundAABB> > MultiBoundsA;
    NiPointer<NiAVObject> spDefaultCellWaterObject;
    NiPointer<NiAVObject> spDefaultCellWaterRipplesObject;
};

// src: PC_PDB_2019 0x1407d1080
BGSAutoWater::BGSAutoWater()
{
    MemoryContextScope context(34);
    NiPointer<NiNode> spModel;
    char pFilename[260]; // Windows mesh path buffer.
    BSsprintf(pFilename, sizeof(pFilename), "%s\\Water\\DefaultProceduralWater.NIF", "Meshes");
    BSModelDB::Demand(pFilename, spModel, BSModelDB::DBTraits::ArgsType());
    spDefaultCellWaterObject = spModel && spModel->m_kChildren.m_usESize ?
        spModel->m_kChildren.m_pBase[0].m_pObject : 0;

    BSsprintf(pFilename, sizeof(pFilename), "%s\\Water\\DefaultWaterRipples.NIF", "Meshes");
    BSModelDB::Demand(pFilename, spModel, BSModelDB::DBTraits::ArgsType());
    spDefaultCellWaterRipplesObject = spModel;
    BSShaderUtil::SetTexturesCanDegrade(spModel, false);
}
}   // namespace f4m_1407d1080

// @f4 0x1407d12f0
namespace f4m_1407d12f0 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_1407d12f0
{
    uint32_t saved;
    ScopedMemoryContext_1407d12f0(uint32_t v) throw() { saved = DAT_146a8c9c0; DAT_146a8c9c0 = v; }
    ~ScopedMemoryContext_1407d12f0() throw() { DAT_146a8c9c0 = saved; }
};

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis() throw();

    NiObject* Clone() throw();

    uint32_t m_uiRefCount;      // 0x08
};

class NiAVObject : public NiObject
{
};

class BSMultiBoundAABB : public NiObject
{
};

template <class T>
class NiPointer
{
public:
    ~NiPointer() throw()
    {
        T* p = m_pObject;
        if (p && AtomicDecrement((long*)&p->m_uiRefCount) == 0)
            p->DeleteThis();
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

class TESObjectCELL
{
public:
    bool HasWater() const { return (sCellFlags >> 1) & 1; }

    char pad00[0x40];
    unsigned short sCellFlags;      // 0x40
};

class BGSAutoWater
{
public:
    void GeneratePlaceableWaterForCell(TESObjectCELL* apCell);

private:
    void GenerateMultibounds(TESObjectCELL* apCell) throw();
    void GeneratePlaceableWater(TESObjectCELL* apCell, NiAVObject* apWater) throw();

public:
    char pad00[0x08];
    BSTArray<NiPointer<BSMultiBoundAABB> > MultiBoundsA;    // 0x08
    NiPointer<NiAVObject> spDefaultCellWaterObject;         // 0x20
    NiPointer<NiAVObject> spDefaultCellWaterRipplesObject;  // 0x28
};

// src: PC_PDB_2019 0x1407d12f0
void BGSAutoWater::GeneratePlaceableWaterForCell(TESObjectCELL* apCell)
{
    ScopedMemoryContext_1407d12f0 scope(0x22);
    if (apCell && apCell->HasWater())
    {
        NiAVObject* pWater = (NiAVObject*)spDefaultCellWaterObject.m_pObject->Clone();
        if (pWater)
        {
            GenerateMultibounds(apCell);
            GeneratePlaceableWater(apCell, pWater);
            BSTArray<NiPointer<BSMultiBoundAABB> >& array = MultiBoundsA;
            NiPointer<BSMultiBoundAABB>* items = (NiPointer<BSMultiBoundAABB>*)array.data;
            if (items)
            {
                uint32_t count = array.size;
                if (count)
                {
                    size_t n = count;
                    do
                    {
                        items->~NiPointer<BSMultiBoundAABB>();
                        ++items;
                        --n;
                    } while (n);
                }
                array.Deallocate();
                array.size = 0;
            }
        }
    }
}
}   // namespace f4m_1407d12f0

// @f4 0x1407d19c0
namespace f4m_1407d19c0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};

class MemoryManager
{
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    void Set(float afX, float afY, float afZ) { x = afX; y = afY; z = afZ; }
     
    float x;
    float y;
    float z;
};

extern const NiPoint3 DAT_145c08da0;

class NiRefObject
{
public:
    virtual void DeleteThis0();
    virtual void DeleteThis();
    uint32_t DecRefCount()
    {
        uint32_t count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0)
            DeleteThis();
        return count;
    }
    volatile long m_uiRefCount;
};

template<class T> class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                _InterlockedIncrement(&apObject->m_uiRefCount);
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

struct NiUpdateData
{
    NiUpdateData() : fTime(0.0f), pCamera(0), uiFlags(0), uiUnk18(0) {}
    float fTime;
    void* pCamera;
    uint64_t uiFlags;
    uint32_t uiUnk18;
};

class NiAVObject : public NiRefObject
{
public:
    void Update(NiUpdateData& arData);
    uint8_t unk10[0x50];
    NiPoint3 m_kTranslate;
    uint8_t unk6c[0x9c];
    uint64_t m_uFlags;
};

class NiNode_1407d19c0 : public NiAVObject
{
public:
};

class BSFadeNode
{
public:
    BSFadeNode();
    static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0x10, true); }
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual void AttachChild(void* apChild, bool abFlag);
    uint8_t unk008[0x58];
    NiPoint3 m_kTranslate;
    uint8_t unk06c[0x9c];
    void SetLocalTranslate(const NiPoint3& arPt) { m_kTranslate = arPt; }
    uint64_t m_uFlags;
    uint8_t unk110[0x90];
    float fCurrentFade;
    uint8_t unk1a4[0x1c];
};

class BSMultiBoundShape : public NiRefObject
{
public:
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void SetCenter(const NiPoint3& arCenter);
};

class BSMultiBoundAABB : public BSMultiBoundShape
{
public:
    BSMultiBoundAABB();
    static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0x10, true); }
    uint8_t unk10[0x20];
    NiPoint3 kHalfExtents;
    uint8_t unk3c[4];
};

class BSMultiBound : public NiRefObject
{
public:
    BSMultiBound();
    static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    uint8_t unk10[8];
    NiPointer<BSMultiBoundShape> spShape;
};

class BSMultiBoundNode : public NiRefObject
{
public:
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual void AttachChild(void* apChild, bool abFlag);
    BSMultiBoundNode();
    static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0x10, true); }
    uint8_t unk10[0x130];
    NiPointer<BSMultiBound> spMultiBound;
    uint8_t unk148[8];
};

class TESObjectACTI;
class TESWaterForm
{
public:
    TESObjectACTI* GetProceduralWater();
};

class TESObjectLAND
{
public:
    NiPoint3 GetWorldOffsetForBlock(int aiBlock);
};

class TESObjectREFR;
class TESObjectCELL
{
public:
    float GetExteriorWaterHeight();
    TESObjectLAND* GetLand();
    TESWaterForm* GetWaterType() const;
    void AddReference(TESObjectREFR* apRef, bool abFlag);
};

class TESForm
{
public:
    void SetTemporary();
    virtual void Unk000();
    uint8_t unk008[0xc];
    uint32_t uiFormID;
    uint8_t unk018[8];
};

class TESObjectREFR : public TESForm
{
public:
    TESObjectREFR();
    static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0x10, true); }
    void RegisterWithPrecomputedVisibility() const;
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual void Unk1d0();
    virtual void Unk1d8();
    virtual void Unk1e0();
    virtual void Unk1e8();
    virtual void Unk1f0();
    virtual void Unk1f8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2a0();
    virtual void Unk2a8();
    virtual void Unk2b0();
    virtual void Unk2b8();
    virtual void Unk2c0();
    virtual void Unk2c8();
    virtual void Unk2d0();
    virtual void Unk2d8();
    virtual void Unk2e0();
    virtual void Unk2e8();
    virtual void Unk2f0();
    virtual void Unk2f8();
    virtual void Unk300();
    virtual void Unk308();
    virtual void Unk310();
    virtual void Unk318();
    virtual void Unk320();
    virtual void Unk328();
    virtual void Unk330();
    virtual void Unk338();
    virtual void Unk340();
    virtual void Unk348();
    virtual void Unk350();
    virtual void Unk358();
    virtual void Unk360();
    virtual void Unk368();
    virtual void Unk370();
    virtual void Unk378();
    virtual void Unk380();
    virtual void Unk388();
    virtual void Unk390();
    virtual void Unk398();
    virtual void Unk3a0();
    virtual void Unk3a8();
    virtual void Unk3b0();
    virtual void Unk3b8();
    virtual void Unk3c0();
    virtual void Unk3c8();
    virtual void Unk3d0();
    virtual void Unk3d8();
    virtual void Unk3e0();
    virtual void Unk3e8();
    virtual void Unk3f0();
    virtual void Unk3f8();
    virtual void Unk400();
    virtual void Unk408();
    virtual void Unk410();
    virtual void Unk418();
    virtual void Unk420();
    virtual void Unk428();
    virtual void Unk430();
    virtual void Unk438();
    virtual void Set3D(BSFadeNode* apNode, bool abFlag);
    virtual void Unk448();
    virtual void Unk450();
    virtual void Unk458();
    virtual void Unk460();
    virtual void Unk468();
    virtual void Unk470();
    virtual void Unk478();
    virtual void Unk480();
    virtual void Unk488();
    virtual void Unk490();
    virtual void Unk498();
    virtual void Unk4a0();
    virtual void Unk4a8();
    virtual void Unk4b0();
    virtual void Unk4b8();
    virtual void Unk4c0();
    virtual void Unk4c8();
    virtual void Unk4d0();
    virtual void Unk4d8();
    virtual void Unk4e0();
    virtual void Unk4e8();
    virtual void Unk4f0();
    virtual void Unk4f8();
    virtual void Unk500();
    virtual void Unk508();
    virtual void Unk510();
    virtual void Unk518();
    virtual void Unk520();
    virtual void Unk528();
    virtual void Unk530();
    virtual void Unk538();
    virtual void Unk540();
    virtual void Unk548();
    virtual void SetObjectReference(TESObjectACTI* apObject);
    uint8_t unk020[0xb0];
    void SetLocation(const NiPoint3& arPt) { kLocation = arPt; }
    NiPoint3 kLocation;
    uint8_t unkdc[0x34];
};

namespace BSPreCulledObjects
{
    void UpdateIDto3DMap(uint32_t auiFormID, NiAVObject* apObject);
}

class TaskQueueInterface
{
public:
    void QueueHavokInit(TESObjectREFR* apRef);
};
extern TaskQueueInterface* DAT_145ac64f0;

void ProcessForwardableRequest(void* apObject, void* apData);

typedef void (*SetObjectReferenceFn)(TESObjectREFR*, TESObjectACTI*);
typedef void (*Set3DFn)(TESObjectREFR*, BSFadeNode*, bool);
typedef void (*SetCenterFn)(BSMultiBoundAABB*, const NiPoint3&);
typedef void (*AttachChildFn)(void*, void*, bool);

template<class F> inline F VFn(void* apObject, uint32_t auiOffset)
{
    return reinterpret_cast<F>((*reinterpret_cast<void***>(apObject))[auiOffset / 8]);
}

class BGSAutoWater
{
private:
    void GeneratePlaceableWater(TESObjectCELL* apCell, NiAVObject* apWater);
};

// src: PC_PDB_2019 0x1407d19c0 (Shared/Water/BGSAutoWater.cpp)
void BGSAutoWater::GeneratePlaceableWater(TESObjectCELL* apCell, NiAVObject* apWater)
{
    MemoryContextScope scope(0x22);
     
    TESObjectREFR* pRef = new TESObjectREFR;
    float fHeight = apCell->GetExteriorWaterHeight();
    float fY = apCell->GetLand()->GetWorldOffsetForBlock(0).y;
    float fX = apCell->GetLand()->GetWorldOffsetForBlock(0).x;
    
    pRef->SetObjectReference(apCell->GetWaterType()->GetProceduralWater());
    BSFadeNode* pNode = new BSFadeNode;
    pNode->m_uFlags |= 0x8000;
    pNode->fCurrentFade = 1.0f;
    pRef->Set3D(pNode, true);
     pNode->m_kTranslate.Set(fX, fY, fHeight);
    pRef->kLocation.Set(fX, fY, fHeight);
    
    BSMultiBoundAABB* pAABB = new BSMultiBoundAABB;
    pAABB->SetCenter(DAT_145c08da0);
    pAABB->kHalfExtents.x = 2048.0f;
    pAABB->kHalfExtents.y = 2048.0f;
    pAABB->kHalfExtents.z = 0.0f;
    BSMultiBound* pBound = new BSMultiBound;
    pBound->spShape = pAABB;
    BSMultiBoundNode* pMBNode = new BSMultiBoundNode;
    pMBNode->spMultiBound = pBound;
    
    pNode->AttachChild(pMBNode, true);
    pMBNode->AttachChild(apWater, true);
    NiUpdateData tmp; 
    ProcessForwardableRequest(pNode, &tmp);
    apCell->AddReference(pRef, false);
    pRef->SetTemporary();
    BSPreCulledObjects::UpdateIDto3DMap(pRef->uiFormID, 0);
    pRef->RegisterWithPrecomputedVisibility();
    DAT_145ac64f0->QueueHavokInit(pRef);
    
}
}   // namespace f4m_1407d19c0
