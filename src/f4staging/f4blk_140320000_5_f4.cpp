// src/f4staging/f4blk_140320000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"

// @f4 0x1403252b0
namespace f4m_1403252b0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};



class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    uint32_t QLength() const;
    const char* QString() const;
    void* pData;
};

template<class T> class NiPointer
{
public:
    NiPointer(T* apObject) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { T* p = m_pObject; if (p) p->DecRefCount(); }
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

template<class Traits> class BSTHashMap_1403252b0 : public BSTScatterTablePad, public BSTScatterTableBase<Traits>
{
public:
    BSTHashMap_1403252b0(void* apSentinel) : BSTScatterTableBase<Traits>(apSentinel) {}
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
    BSTHashMap_1403252b0<CloneMapTraits> m_kCloneMap;
    BSTHashMap_1403252b0<ProcessMapTraits> m_kProcessMap;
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
    void FUN_141b97810(const BSFixedString& arName);
    void FUN_141b97820(const BSFixedString& arName);
    void SetName(const BSFixedString& arName) { FUN_141b97820(arName); }
    uint8_t unk10[0xf8];
};

inline bool Bit_1403252b0(uint64_t f, int n) { return (f >> n) & 1; }

class NiAVObject : public NiObjectNET
{
public:
    NiNode* AsNode() { return Bit_1403252b0(m_uFlags, 14) ? IsNode() : 0; }
    uint64_t m_uFlags;
};

class NiNode : public NiAVObject
{
public:
    virtual void UnkN038();
    virtual void UnkN040();
    virtual void UnkN048();
    virtual void UnkN050();
    virtual void UnkN058();
    virtual void UnkN060();
    virtual void UnkN068();
    virtual void UnkN070();
    virtual void UnkN078();
    virtual void UnkN080();
    virtual void UnkN088();
    virtual void UnkN090();
    virtual void UnkN098();
    virtual void UnkN0a0();
    virtual void UnkN0a8();
    virtual void UnkN0b0();
    virtual void UnkN0b8();
    virtual void UnkN0c0();
    virtual void UnkN0c8();
    virtual void UnkN0d0();
    virtual void UnkN0d8();
    virtual void UnkN0e0();
    virtual void UnkN0e8();
    virtual void UnkN0f0();
    virtual void UnkN0f8();
    virtual void UnkN100();
    virtual void UnkN108();
    virtual void UnkN110();
    virtual void UnkN118();
    virtual void UnkN120();
    virtual void UnkN128();
    virtual void UnkN130();
    virtual void UnkN138();
    virtual void UnkN140();
    virtual void UnkN148();
    virtual void UnkN150();
    virtual void UnkN158();
    virtual void UnkN160();
    virtual void UnkN168();
    virtual void UnkN170();
    virtual void UnkN178();
    virtual void UnkN180();
    virtual void UnkN188();
    virtual void UnkN190();
    virtual void UnkN198();
    virtual void UnkN1a0();
    virtual void UnkN1a8();
    virtual void UnkN1b0();
    virtual void UnkN1b8();
    virtual void UnkN1c0();
    virtual void UnkN1c8();
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);
};

enum ENUM_LOD_MULT { LOD_MULT_0 };

class BSFadeNode : public NiNode
{
public:
    BSFadeNode();
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0x10, true); }
    void SetLODMultType(ENUM_LOD_MULT aeType);
    uint8_t unk110[0xb0];
};


class NiNode;

namespace BSModelDB
{
    namespace DBTraits
    {
        struct ArgsType
        {
            ArgsType() : pUnk00(0) { bFlag0 = 1; bFlag1 = 0; bFlag2 = 1; bFlag3 = 1; bFlag4 = 0; bFlag5 = 1; }
            void* pUnk00;
            uint8_t bFlag0 : 1;
            uint8_t bFlag1 : 1;
            uint8_t bFlag2 : 1;
            uint8_t bFlag3 : 1;
            uint8_t bFlag4 : 1;
            uint8_t bFlag5 : 1;
            uint8_t bFlag6 : 1;
            uint8_t bFlag7 : 1;
        };
    }
}

namespace BSResource
{
    enum ErrorCode { kNone };
}

namespace BSModelDB
{
    BSResource::ErrorCode Demand(const char* apName, NiPointer<NiNode>& arspModel, const DBTraits::ArgsType& arArgs);
}

extern const char DAT_142c5a050[8];

class TESObjectREFR;

class TESBoundObject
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
    void Clone3DMarker(TESObjectREFR*, NiPointer<NiAVObject>& arps3d, const BSFixedString& arMarkerName, const char* apMarkerFileName, float afScale);
};

// src: PC_PDB_2019 0x1403252b0 (Shared/TESForms/Objects/TESObject.cpp)
void TESBoundObject::Clone3DMarker(TESObjectREFR*, NiPointer<NiAVObject>& arps3d, const BSFixedString& arMarkerName, const char* apMarkerFileName, float afScale)
{
    MemoryContextScope scope(0x64);
    arps3d = 0;
    NiPointer<NiNode> spmodel = 0;
    char pmessage[0x104];
    strcpy_s(pmessage, 0x104, DAT_142c5a050);
    strcat_s(pmessage, 0x104, apMarkerFileName);
    BSModelDB::Demand(pmessage, spmodel, BSModelDB::DBTraits::ArgsType());
    if (spmodel)
    {
        NiCloningProcess cloneData(afScale);
        NiObject* pclone = spmodel->Clone(cloneData);
        if (arMarkerName.QString())
            static_cast<NiObjectNET*>(pclone)->FUN_141b97810(arMarkerName);
        arps3d = pclone->IsNode();
        if (!arps3d)
        {
            BSFadeNode* pnode = new BSFadeNode;
            arps3d = pnode;
            pnode->AttachChild(static_cast<NiAVObject*>(pclone), true);
        }
        arps3d->SetName(BSFixedString(GetFormEditorID()));
    }
}
}   // namespace f4m_1403252b0
