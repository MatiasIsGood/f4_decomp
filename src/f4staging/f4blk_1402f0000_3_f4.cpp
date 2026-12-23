// src/f4staging/f4blk_1402f0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "TESObjectREFR.h"

// @f4 0x1402f3360
namespace f4m_1402f3360 {
class NiObject;
class NiAVObject;
class NiNode;
class NiCloningProcess;
class TBO_InstanceData;
class BGSMaterialSwap;

namespace BSResource
{
enum ErrorCode
{
    kNone = 0
};
}

namespace BSTextureDB
{
class QueuedHandles;
}

class NiObject : public NiRefObject
{
public:
    void DeleteThis() override;

    NiObject* Clone(NiCloningProcess& arProcess);
};

class NiAVObject : public NiObject
{
};

class NiNode : public NiAVObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        // Q14: local copy keeps the destructor null-check separate from the caller's check
        T* pObject = m_pObject;
        if (pObject != nullptr)
            pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            if (apObject != nullptr)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldObject != nullptr)
                pOldObject->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator bool() const { return m_pObject != nullptr; }

private:
    T* m_pObject;
};

extern const unsigned char DAT_1436d8ca8[];
extern const unsigned char DAT_1436d8cac[];
extern unsigned int DAT_145c08ea0;
extern unsigned char DAT_1438488fc;

struct BSTScatterTableDefaultKVStorage;
template <class T> struct BSTScatterTableDefaultHashPolicy;
template <class TKey, class TValue, class TStorage> struct BSTScatterTableEntry;
template <class TEntry> struct BSTScatterTableHeapAllocator;
template <class TKey, class TValue, class TStorage, class THash, class TAlloc, unsigned int uiMinSize>
struct BSTScatterTableTraits;

template <class TTraits>
class BSTScatterTableBase
{
    friend class NiCloningProcess;
protected:
    BSTScatterTableBase(const void* apSentinel)
        : uiCapacity(0)
        , uiFree(0)
        , uiGood(0)
        , pSentinel(apSentinel)
        , pEntries(nullptr)
    {}
    ~BSTScatterTableBase();

public:
    uint32_t uiPad00;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    const void* pSentinel;
    void* pAllocatorPad;
    void* pEntries;
};

typedef BSTScatterTableBase<
    BSTScatterTableTraits<
        NiObject*,
        NiObject*,
        BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<NiObject*>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject*, NiObject*, BSTScatterTableDefaultKVStorage> >,
        256> > CloneMapTable;

typedef BSTScatterTableBase<
    BSTScatterTableTraits<
        NiObject*,
        bool,
        BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<NiObject*>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject*, bool, BSTScatterTableDefaultKVStorage> >,
        256> > ProcessMapTable;

class NiCloningProcess
{
public:
    NiCloningProcess()
        : pkCloneMap(DAT_1436d8ca8)
        , pkProcessMap(DAT_1436d8cac)
        , eCopyType(DAT_145c08ea0)
        , cAppendChar(DAT_1438488fc)
    {}

    void* pCloneMapPrefix;
    CloneMapTable pkCloneMap;
    void* pProcessMapPrefix;
    ProcessMapTable pkProcessMap;
    uint32_t eCopyType;
    uint8_t cAppendChar;
    NiPoint3 Scale;
};

class TESFullName : public BaseFormComponent
{
public:
    BSFixedString cFullName;
};

class TESDescription : public BaseFormComponent
{
public:
    uint32_t uiFileOffset;
    uint32_t uiChunkOffset;
    uint32_t unk10;
    uint32_t unk14;
};

class BGSModelMaterialSwap : public BaseFormComponent
{
public:
    virtual const char* GetModel() const;

    static void SwapMaterials(
        NiAVObject* apObject,
        const BGSModelMaterialSwap* apModelMaterialSwap,
        const BGSMaterialSwap* apMaterialSwap,
        const TBO_InstanceData* apInstanceData,
        BSTextureDB::QueuedHandles* apQueuedHandles);

    BSFixedString cModel;
};

TESObjectREFR* FUN_140408580(NiAVObject* apObject);
float FUN_1403f8540(const TESObjectREFR* apReference);

namespace BSModelDB
{
namespace DBTraits
{
struct ArgsType
{
    ArgsType()
        : uiLODFadeMult(0)
        , bBit0(true)
        , bBit1(false)
        , bBit2(true)
        , bBit3(true)
        , bBit4(false)
        , bBit5(true)
    {}

    uint64_t uiLODFadeMult;
    uint8_t bBit0 : 1;
    uint8_t bBit1 : 1;
    uint8_t bBit2 : 1;
    uint8_t bBit3 : 1;
    uint8_t bBit4 : 1;
    uint8_t bBit5 : 1;
};
}

BSResource::ErrorCode Demand(const char* apName, NiPointer<NiNode>& arOut, const DBTraits::ArgsType& arArgs);
}

namespace BSConnectPoint
{
struct ConnectData
{
    NiNode* pParent;
    NiNode* pChild;
    const char* pSuffix;
    unsigned int uiSourceFormID;
    bool bRec;
};

bool Connect(const ConnectData& arData);
}

namespace BGSMod
{
namespace Attachment
{
class Mod : public TESForm, public TESFullName, public TESDescription, public BGSModelMaterialSwap
{
public:
    bool TryAttach3DRecurse(NiNode* apRoot, const char* apSuffix, const TBO_InstanceData* apBaseInstanceData) const;
};
}
}

// src: PC_PDB_2019 0x1402f3360
bool BGSMod::Attachment::Mod::TryAttach3DRecurse(NiNode* apRoot, const char* apSuffix, const TBO_InstanceData* apBaseInstanceData) const
{
    bool bResult = false;
    if (apRoot)
    {
        BSModelDB::DBTraits::ArgsType args;
        NiPointer<NiNode> spobject;

        if (cModel.QLength() != 0)
        {
            if (BSModelDB::Demand(GetModel(), spobject, args) == BSResource::kNone)
            {
                TESObjectREFR* pRef = FUN_140408580(apRoot);
                float fScale = pRef != nullptr ? FUN_1403f8540(pRef) : 1.0f;

                NiCloningProcess cloneData;
                cloneData.Scale.x = cloneData.Scale.y = cloneData.Scale.z = fScale;

                spobject = static_cast<NiNode*>(spobject->Clone(cloneData));
            }
        }

        if (spobject)
        {
            BGSModelMaterialSwap::SwapMaterials(spobject.get(), this, nullptr, apBaseInstanceData, nullptr);

            BSConnectPoint::ConnectData cdata;
            cdata.pParent = apRoot;
            cdata.pChild = spobject.get();
            cdata.pSuffix = apSuffix;
            cdata.uiSourceFormID = iFormID;
            cdata.bRec = true;

            if (BSConnectPoint::Connect(cdata))
                bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_1402f3360
