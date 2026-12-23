// src/f4staging/f4blk_140320000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140320580
namespace f4m_140320580 {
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

class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    uint32_t QLength() const;
    void* pData;
};

class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    float x;
    float y;
    float z;
};

class NiRefObject
{
public:
    virtual void Unk000();
    virtual void DeleteThis();
    uint32_t DecRefCount()
    {
        uint32_t count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0)
            DeleteThis();
        return count;
    }
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    volatile long m_uiRefCount;
};

template<class T> class NiPointer
{
public:
    NiPointer(T* apObject) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

struct BSTScatterTableDefaultKVStorage;
template<class K> struct BSTScatterTableDefaultHashPolicy;
template<class K, class V, class S> struct BSTScatterTableEntry;
template<class E> struct BSTScatterTableHeapAllocator;
template<class K, class V, class S, class H, class A, int N> struct BSTScatterTableTraits;

extern char DAT_1436d8ca8;
extern char DAT_1436d8cac;

template<class Traits> class BSTScatterTableBase
{
public:
    BSTScatterTableBase(void* apSentinel) : uiSize(0), uiFree(0), uiLastFree(0), pSentinel(apSentinel), pTable(0) {}
protected:
    ~BSTScatterTableBase();
public:
    uint32_t uiPad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pSentinel;
    uint64_t uiPad18;
    void* pTable;
};

struct BSTScatterTablePad
{
    uint64_t uiPad;
};

template<class Traits> class BSTHashMap_140320580 : public BSTScatterTablePad, public BSTScatterTableBase<Traits>
{
public:
    BSTHashMap_140320580(void* apSentinel) : BSTScatterTableBase<Traits>(apSentinel) {}
};

class NiObject;

typedef BSTScatterTableTraits<NiObject*, NiObject*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject*, NiObject*, BSTScatterTableDefaultKVStorage> >, 256> CloneMapTraits;
typedef BSTScatterTableTraits<NiObject*, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject*, bool, BSTScatterTableDefaultKVStorage> >, 256> ProcessMapTraits;

extern uint32_t DAT_145c08ea0;
extern char DAT_1438488fc;

class NiCloningProcess
{
public:
    NiCloningProcess(float afScale)
        : m_kCloneMap(&DAT_1436d8ca8), m_kProcessMap(&DAT_1436d8cac),
          m_eCopyType(DAT_145c08ea0), m_cAppendChar(DAT_1438488fc) { m_kScale.z = afScale; m_kScale.y = afScale; m_kScale.x = afScale; }
    BSTHashMap_140320580<CloneMapTraits> m_kCloneMap;
    BSTHashMap_140320580<ProcessMapTraits> m_kProcessMap;
    uint32_t m_eCopyType;
    char m_cAppendChar;
    NiPoint3 m_kScale;
};

class NiNode;

class NiObject : public NiRefObject
{
public:
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual NiNode* IsNode();
    NiObject* Clone(NiCloningProcess& arProcess);
};

class NiObjectNET : public NiObject
{
public:
    void FUN_141b97820(const BSFixedString& arName);
    void SetName(const BSFixedString& arName) { FUN_141b97820(arName); }
    uint8_t unk10[0xf8];
};

inline bool Bit_140320580(uint64_t f, int n) { return (f >> n) & 1; }

class NiAVObject : public NiObjectNET
{
public:
    NiNode* AsNode() { return Bit_140320580(m_uFlags, 14) ? IsNode() : 0; }
    uint64_t m_uFlags;
};

class NiNode : public NiAVObject
{
public:
};

enum ENUM_LOD_MULT { LOD_MULT_0 };

class BSFadeNode : public NiNode
{
public:
    BSFadeNode();
    static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0x10, true); }
    void SetLODMultType(ENUM_LOD_MULT aeType);
    uint8_t unk110[0xb0];
};

class TESObjectREFR
{
public:
    float GetScale() const;
};

namespace Workshop
{
    bool IsWorkshopItem(const TESObjectREFR& arRef);
    bool IsPowered(TESObjectREFR& arRef);
}

class BGSOpenCloseForm
{
public:
    static bool SetOpenState(TESObjectREFR* apRef, bool abOpen, bool abFlag);
};

class NiLight;
class BSLight;

class TESObjectLIGH
{
public:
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
    virtual const char* GetFormEditorID();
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
    virtual NiAVObject* Create3D(TESObjectREFR* apRequester);
    virtual void Clone3D(TESObjectREFR* apRequester, NiPointer<NiAVObject>& arsp3d);
    NiLight* GenDynamic(TESObjectREFR* apRef, NiAVObject* apObject, bool abA, bool abB, bool abC, NiPointer<BSLight>* apLight, float afValue, bool abD);
    uint8_t unk008[0x68];
    BSFixedString cModel;
    uint8_t unk078[0xdc];
    uint32_t uiFlags;
    const BSFixedString& GetModelString() const { return cModel; }
};

// src: PC_PDB_2019 0x140320580 (Shared/TESForms/Objects/TESLight.cpp)
void TESObjectLIGH::Clone3D(TESObjectREFR* apRequester, NiPointer<NiAVObject>& arsp3d)
{
    MemoryContextScope scope(0x64);
    arsp3d = 0;
    NiAVObject* p = Create3D(apRequester);
    NiPointer<NiAVObject> sp3D = p;
    if (p)
    {
        
        if (!cModel.QLength())
        {
            arsp3d = sp3D->AsNode();
            NiAVObject* p3D = arsp3d;
            if (p3D)
                p3D->SetName(BSFixedString(GetFormEditorID()));
        }
        float fScale = 1.0f;
        if (apRequester)
            fScale = apRequester->GetScale();
        NiCloningProcess cloneData(fScale);
        if (cModel.QLength())
        {
            arsp3d = static_cast<NiAVObject*>(sp3D->Clone(cloneData));
        }
        else if (!arsp3d)
        {
            BSFadeNode* pNode = new BSFadeNode;
            arsp3d = pNode;
            pNode->SetLODMultType(static_cast<ENUM_LOD_MULT>(10));
        }
        bool bGen = true;
        if (apRequester && Workshop::IsWorkshopItem(*apRequester))
            bGen = Workshop::IsPowered(*apRequester);
        else
            BGSOpenCloseForm::SetOpenState(apRequester, Bit_140320580(uiFlags, 5), true);
        if (bGen)
            GenDynamic(apRequester, arsp3d, false, false, false, 0, 0.0f, false);
    }
}
}   // namespace f4m_140320580

// @f4 0x1403208c0
namespace f4m_1403208c0 {
// src: modding community (TESObjectLIGH::UnClone3D, reconstructed 1.10.984 PDB, paired by vtable slot)
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // the thread's memory context

struct MemoryContextScope
{
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class TESObjectREFR;

class TESObjectLIGH
{
public:
    virtual ~TESObjectLIGH();
    virtual void UnClone3D(TESObjectREFR* reference);
};

void FUN_140323630(TESObjectLIGH* object, TESObjectREFR* reference);   // the base class's UnClone3D

void TESObjectLIGH::UnClone3D(TESObjectREFR* reference)
{
    MemoryContextScope scope(0x64);
    FUN_140323630(this, reference);
}
}   // namespace f4m_1403208c0
