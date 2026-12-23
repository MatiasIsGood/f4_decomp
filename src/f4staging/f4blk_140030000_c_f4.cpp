// src/f4staging/f4blk_140030000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSExtraData.h"
#include <string.h>
#include "Actor.h"
#include "BSTArray.h"

// @f4 0x14003c3f0
namespace f4m_14003c3f0 {
// src: PC_PDB_2019 0x14003c3f0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member and layout names of the stand-in types; untouched ranges are gaps named by their offset)

class BSDataBufferHeapAllocator;

template <int TBufferKind, class TBufferAllocator>
class BSTDataBuffer
{
public:
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, false); }

    BSTDataBuffer(unsigned int auiSize) : pBuffer(0), uiSize(0) { _AllocateBuffer(auiSize); }
    ~BSTDataBuffer() { FreeBuffer(); }

    char* pBuffer;
    unsigned int uiSize;

private:
    char* _AllocateBlock(unsigned char aucType, unsigned int auiSize);
    void _AllocateBuffer(unsigned int auiSize);
    friend class BGSObjectInstanceExtra;

protected:
    void FreeBuffer();
};

class TESForm;

namespace BGSMod
{
    // src: PDB 1.10.155 (struct ObjectIndexData: its members)
    struct ObjectIndexData
    {
        unsigned int uiObjectID;
        unsigned char ucIndex;
        unsigned char ucRank;
        unsigned char bDisabled;
    };

    namespace Attachment
    {
        class Mod;

    }
}

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the captures, in their order and kind)
struct RemoveModVisit
{
    const BGSMod::Attachment::Mod*& apMod;
    unsigned char& aucAttachIndex;
    bool& bfound;
    unsigned int& uimodindex;
    unsigned int& uivalueindex;
};

// The wrapper lambda of ForEachModIndexData, written out as the closure the compiler generates, because the checker binds only placeholders.
struct lambda_8d96bcf017e00c69370ef7d2412a590f
{
    RemoveModVisit& finder;
};

class BGSObjectInstanceExtra : public BSExtraData
{
public:
    unsigned int RemoveMod(const BGSMod::Attachment::Mod* apMod, unsigned char aucAttachIndex);

    const BSTDataBuffer<1, BSDataBufferHeapAllocator>* pValues;
    unsigned short usItemIndex;
};

// BGSObjectInstanceExtra::ForEachModIndexData over the wrapper lambda (src: PDB 1.10.155): the shared map's name at this address is a placeholder-kind name, so the instance goes under its FUN_ name.
void FUN_140041150(const BGSObjectInstanceExtra* apThis, const lambda_8d96bcf017e00c69370ef7d2412a590f& arFunctor);

// src: PC_PDB_2019 0x14003c3f0
unsigned int BGSObjectInstanceExtra::RemoveMod(const BGSMod::Attachment::Mod* apMod, unsigned char aucAttachIndex)
{
    if (pValues)
    {
        unsigned int uivalueindex = 0;
        unsigned int uimodindex = 0;
        bool bfound = false;
        RemoveModVisit finder = { apMod, aucAttachIndex, bfound, uimodindex, uivalueindex };
        lambda_8d96bcf017e00c69370ef7d2412a590f functor = { finder };
        FUN_140041150(this, functor);
        if (bfound)
        {
            const BGSMod::ObjectIndexData* pIndexData;
            unsigned int uicount;
            const char* pdata = pValues->pBuffer;
            if (pdata)
            {
                const unsigned int* pheader = reinterpret_cast<const unsigned int*>(pdata + pValues->uiSize);
                if (pheader)
                {
                    unsigned int uioffset = 0;
                    for (unsigned int i = 0; i < 1; ++i, ++pheader)
                    {
                        unsigned char uctype = reinterpret_cast<const unsigned char*>(pheader)[3];
                        if (uctype == 0)
                        {
                            pIndexData = reinterpret_cast<const BGSMod::ObjectIndexData*>(pdata + uioffset);
                            uicount = (*pheader & 0xffffff) / sizeof(BGSMod::ObjectIndexData);
                            goto copyMods;
                        }
                        if (uctype == 0xff)
                            break;
                        uioffset += *pheader & 0xffffff;
                    }
                }
            }
            pIndexData = 0;
            uicount = 0;

        copyMods:
            unsigned int uinewcount = uicount - 1;
            unsigned int uinewsize = uinewcount * sizeof(BGSMod::ObjectIndexData);
            BSTDataBuffer<1, BSDataBufferHeapAllocator>* pnewvalues = 0;
            if (uinewsize)
            {
                pnewvalues = new BSTDataBuffer<1, BSDataBufferHeapAllocator>(uinewsize);
                char* pNewBuffer = pnewvalues->_AllocateBlock(0, uinewsize);
                if (uinewcount)
                {
                    char* pdest = pNewBuffer;
                    if (uimodindex)
                    {
                        memcpy_s(pdest, uinewsize, pIndexData, uimodindex * sizeof(BGSMod::ObjectIndexData));
                        pdest += uimodindex * sizeof(BGSMod::ObjectIndexData);
                    }
                    if (uimodindex < uinewcount)
                        memcpy_s(pdest,
                                 uinewsize - uimodindex * sizeof(BGSMod::ObjectIndexData), &pIndexData[uimodindex + 1],
                                 (uinewcount - uimodindex) * sizeof(BGSMod::ObjectIndexData));
                }
            }

            delete const_cast<BSTDataBuffer<1, BSDataBufferHeapAllocator>*>(pValues);
            pValues = pnewvalues;
            return uinewcount;
        }
        return -1;
    }
    return -1;
}
}   // namespace f4m_14003c3f0

// @f4 0x14003ca50
namespace f4m_14003ca50 {
class TESBoundObject;
class TBO_InstanceData;
class NiPoint3;
class BGSAttachParentArray;
class BaseFormComponent;
class TESObjectREFR;
struct AttachModFunctor;

namespace BGSMod { namespace Attachment { class Mod; } }

enum IO_TASK_PRIORITY {};

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();

    volatile int32_t iWriterThread;
    volatile uint32_t uiLockValue;
};

class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }

    BSReadWriteLock* pLock;
};

class BSAutoWriteLock
{
public:
    BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { if (pLock) pLock->UnlockWrite(); }

    BSReadWriteLock* pLock;
};

class BSExtraData
{
public:
    BSExtraData(uint8_t aeType) : pNext(0), usFlags(0), eType(aeType) {}
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t eType;
};

class BaseExtraList
{
public:
    BSExtraData* AddExtra(BSExtraData* apNewExtra);
    bool RemoveExtra(uint8_t aeType);
    BSExtraData* GetExtraData(uint8_t aeType) const;

    BSExtraData* pHead;
    BSExtraData** ppTail;
    uint8_t* pFlags;
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t aeType)
    {
        BSAutoReadLock lock(&ExtraReadWriteLock);
        return ExtraData.GetExtraData(aeType);
    }
    BSExtraData* AddExtra(BSExtraData* apNewExtra)
    {
        BSAutoWriteLock lock(&ExtraReadWriteLock);
        return ExtraData.AddExtra(apNewExtra);
    }
    bool RemoveExtra(uint8_t aeType)
    {
        BSAutoWriteLock lock(&ExtraReadWriteLock);
        return ExtraData.RemoveExtra(aeType);
    }
    TBO_InstanceData* CreateInstanceData(TESBoundObject* apObject, bool abGenerateName);

    void* pVTable;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraReadWriteLock;
};

class BGSObjectInstanceExtra : public BSExtraData
{
public:
    BGSObjectInstanceExtra() : BSExtraData(0x35), pValues(0) {}
    virtual ~BGSObjectInstanceExtra();

    void* operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }
    void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

    static bool AttachModToReference(TESObjectREFR& arRef, BGSMod::Attachment::Mod& arNewMod, unsigned int uiAttachIndex, unsigned int auiRank);
    void AddMod(const BGSMod::Attachment::Mod& arMod, uint8_t aucAttachIndex, uint8_t aucRank, bool abRemoveInvalid);
    uint32_t RemoveInvalidMods(const BGSAttachParentArray* apParents);
    void FUN_140040d50(AttachModFunctor** apFunctor) const;

    const void* pValues;
    uint16_t usItemIndex;
};

class TESForm
{
public:
    BaseFormComponent* FUN_140154b60(uint32_t auiType) const;
    template <class T> T* GetFormComponent() const { return (T*)FUN_140154b60(0x41505041); }
};

class TESBoundObject : public TESForm {};

class TESObjectREFR
{
public:
    virtual void Vf000(); virtual void Vf008(); virtual void Vf010(); virtual void Vf018();
    virtual void Vf020(); virtual void Vf028(); virtual void Vf030(); virtual void Vf038();
    virtual void Vf040(); virtual void Vf048(); virtual void Vf050(); virtual void Vf058();
    virtual void Vf060(); virtual void Vf068(); virtual void Vf070(); virtual void Vf078();
    virtual void Vf080(); virtual void Vf088(); virtual void Vf090(); virtual void Vf098();
    virtual void Vf0a0(); virtual void Vf0a8(); virtual void Vf0b0(); virtual void Vf0b8();
    virtual void Vf0c0(); virtual void Vf0c8(); virtual void Vf0d0(); virtual void Vf0d8();
    virtual void Vf0e0(); virtual void Vf0e8(); virtual void Vf0f0(); virtual void Vf0f8();
    virtual void Vf100(); virtual void Vf108(); virtual void Vf110(); virtual void Vf118();
    virtual void Vf120(); virtual void Vf128(); virtual void Vf130(); virtual void Vf138();
    virtual void Vf140(); virtual void Vf148(); virtual void Vf150(); virtual void Vf158();
    virtual void Vf160(); virtual void Vf168(); virtual void Vf170(); virtual void Vf178();
    virtual void Vf180(); virtual void Vf188(); virtual void Vf190(); virtual void Vf198();
    virtual void Vf1a0(); virtual void Vf1a8(); virtual void Vf1b0(); virtual void Vf1b8();
    virtual void Vf1c0(); virtual void Vf1c8(); virtual void Vf1d0(); virtual void Vf1d8();
    virtual void Vf1e0(); virtual void Vf1e8(); virtual void Vf1f0(); virtual void Vf1f8();
    virtual void Vf200(); virtual void Vf208(); virtual void Vf210(); virtual void Vf218();
    virtual void Vf220(); virtual void Vf228(); virtual void Vf230(); virtual void Vf238();
    virtual void Vf240(); virtual void Vf248(); virtual void Vf250(); virtual void Vf258();
    virtual void Vf260(); virtual void Vf268(); virtual void Vf270(); virtual void Vf278();
    virtual void Vf280(); virtual void Vf288(); virtual void Vf290(); virtual void Vf298();
    virtual void Vf2a0(); virtual void Vf2a8(); virtual void Vf2b0(); virtual void Vf2b8();
    virtual void Vf2c0(); virtual void Vf2c8(); virtual void Vf2d0(); virtual void Vf2d8();
    virtual void Vf2e0(); virtual void Vf2e8(); virtual void Vf2f0(); virtual void Vf2f8();
    virtual void Vf300(); virtual void Vf308(); virtual void Vf310(); virtual void Vf318();
    virtual void Vf320(); virtual void Vf328(); virtual void Vf330(); virtual void Vf338();
    virtual void Vf340(); virtual void Vf348(); virtual void Vf350(); virtual void Vf358();
    virtual void Vf360(); virtual void Vf368(); virtual void Vf370(); virtual void Vf378();
    virtual void Vf380(); virtual void Vf388(); virtual void Vf390(); virtual void Vf398();
    virtual void Vf3a0(); virtual void Vf3a8(); virtual void Vf3b0();
    virtual void Reset3D(uint32_t auiFlags);
    virtual void Vf3c0(); virtual void Vf3c8(); virtual void Vf3d0(); virtual void Vf3d8();
    virtual void Vf3e0(); virtual void Vf3e8(); virtual void Vf3f0(); virtual void Vf3f8();
    virtual void Vf400(); virtual void Vf408(); virtual void Vf410(); virtual void Vf418();
    virtual void Vf420(); virtual void Vf428(); virtual void Vf430(); virtual void Vf438();
    virtual void Set3D(void* apNode, bool abQueue3DTasks);
    virtual void Vf448(); virtual void Vf450(); virtual void Vf458();
    virtual void* Get3D() const;

    bool GetDisabled() const { return (iFormFlags >> 11) & 1; }

    uint64_t unk08;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t usInGameFormFlags;
    uint8_t cFormType;
    uint8_t unk1b;
    uint8_t unk1c[0xb8 - 0x1c];
    TESObjectCELL* pParentCell;
    uint8_t unkc0[0x20];
    TESBoundObject* pObjectReference;
    uint8_t unke8[0x8];
    void* pLoadedData;
    void* pInventoryList;
    ExtraDataList* spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};

class ModelLoader
{
public:
    bool FUN_1400e4680(const TESObjectREFR* apRef);
    bool IsReferenceQueued(const TESObjectREFR* apRef) { return FUN_1400e4680(apRef); }
    void QueueReference(TESObjectREFR* apRef, IO_TASK_PRIORITY aePriority, bool abForce);
};

class TES
{
public:
    bool IsCellLoaded(TESObjectCELL* apCell, bool abIgnoreBuffered);
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL* apCell, NiPoint3* apPos);
};

extern ModelLoader* DAT_1458cee90;
extern TES* DAT_145aa4288;

struct AttachModFunctor
{
    bool* pbAttached;
    BGSMod::Attachment::Mod* pMod;
};

bool BGSObjectInstanceExtra::AttachModToReference(TESObjectREFR& arRef, BGSMod::Attachment::Mod& arNewMod, unsigned int uiAttachIndex, unsigned int auiRank)
{
    TESBoundObject* pbaseObject = arRef.pObjectReference;
    BGSObjectInstanceExtra* pinstanceExtra = (BGSObjectInstanceExtra*)arRef.spExtraList->GetByType(0x35);
    if (!pinstanceExtra)
    {
        pinstanceExtra = new BGSObjectInstanceExtra;
        arRef.spExtraList->AddExtra(pinstanceExtra);
    }
    {
        BSAutoWriteLock lock(&arRef.spExtraList->ExtraReadWriteLock);
        pinstanceExtra->AddMod(arNewMod, (uint8_t)uiAttachIndex, (uint8_t)auiRank, true);
        pinstanceExtra->RemoveInvalidMods(pbaseObject->GetFormComponent<BGSAttachParentArray>());
    }
    bool battached = false;
    AttachModFunctor functor;
    functor.pbAttached = &battached;
    functor.pMod = &arNewMod;
    AttachModFunctor* pfunctor = &functor;
    pinstanceExtra->FUN_140040d50(&pfunctor);
    arRef.spExtraList->RemoveExtra(0xba);
    arRef.spExtraList->CreateInstanceData(pbaseObject, true);
    Actor* pactor = arRef.cFormType == 0x41 ? (Actor*)&arRef : 0;
    if (pactor)
    {
        arRef.Reset3D(0x37);
    }
    else if (arRef.pLoadedData || DAT_1458cee90->IsReferenceQueued(&arRef))
    {
        arRef.Set3D(0, true);
        arRef.iFormFlags |= 0x8000000;
        if (arRef.pParentCell && DAT_145aa4288->IsCellLoaded(arRef.pParentCell, false) && !arRef.Get3D()
            && !DAT_1458cee90->IsReferenceQueued(&arRef) && !arRef.GetDisabled())
        {
            ModelLoader* ploader = DAT_1458cee90;
            ploader->QueueReference(&arRef, DAT_145aa4288->GetCellPriority(arRef.pParentCell, 0), false);
        }
    }
    return battached;
}
}   // namespace f4m_14003ca50

// @f4 0x14003ce90
namespace f4m_14003ce90 {
class ActorValueInfo;
class BGSBodyPartData;
class NiNode;

namespace BGSMod
{
namespace Attachment
{
class Mod;
}
}

namespace BGSBodyPartDefs
{
enum LIMB_ENUM
{
    LIMB_NONE = -1
};
}

class BSFixedString
{
public:
    const char* data;
};

class NiAVObject
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual NiAVObject* GetObjectByName(const BSFixedString& name);
};

class NiNode : public NiAVObject
{
};

class NiTransform
{
public:
    NiTransform() : scale(1.0f) {}

    float rotate[12];
    float translate[3];
    float scale;
};

class BGSBodyPart
{
public:
    char pad00[0x48];
    BSFixedString partNode;
    char pad50[0x115 - 0x50];
    uint8_t limb;
};

class BGSBodyPartData
{
public:
    BGSBodyPart* GetBodyPart(const ActorValueInfo* actorValue) const;
};

class AIProcess
{
public:
    NiNode* GetDamageNode(BGSBodyPartDefs::LIMB_ENUM limb) const;
};

class Actor
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    virtual void Unk_48();
    virtual void Unk_49();
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void Unk_4F();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual void Unk_57();
    virtual void Unk_58();
    virtual void Unk_59();
    virtual void Unk_5A();
    virtual void Unk_5B();
    virtual void Unk_5C();
    virtual void Unk_5D();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void Unk_60();
    virtual void Unk_61();
    virtual void Unk_62();
    virtual void Unk_63();
    virtual void Unk_64();
    virtual void Unk_65();
    virtual void Unk_66();
    virtual void Unk_67();
    virtual void Unk_68();
    virtual void Unk_69();
    virtual void Unk_6A();
    virtual void Unk_6B();
    virtual void Unk_6C();
    virtual void Unk_6D();
    virtual void Unk_6E();
    virtual void Unk_6F();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void Unk_72();
    virtual void Unk_73();
    virtual void Unk_74();
    virtual void Unk_75();
    virtual void Unk_76();
    virtual void Unk_77();
    virtual void Unk_78();
    virtual void Unk_79();
    virtual void Unk_7A();
    virtual void Unk_7B();
    virtual void Unk_7C();
    virtual void Unk_7D();
    virtual void Unk_7E();
    virtual void Unk_7F();
    virtual void Unk_80();
    virtual void Unk_81();
    virtual void Unk_82();
    virtual void Unk_83();
    virtual void Unk_84();
    virtual void Unk_85();
    virtual void Unk_86();
    virtual void Unk_87();
    virtual void Unk_88();
    virtual void Unk_89();
    virtual void Unk_8A();
    virtual NiAVObject* Get3D(bool firstPerson);

    BGSBodyPartData* GetBodyPartData() const;
    void SetupDismembermentGoreTransform(const BGSBodyPart& bodyPart, const NiAVObject& node, float offset, NiTransform& transform);
    void ExplodeLimb(BGSBodyPartDefs::LIMB_ENUM limb, NiAVObject* node, const NiTransform& transform);

    char pad008[0x300 - 0x8];
    AIProcess* currentProcess;
};

class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : scrapHeap(0), data(0), capacity(0) {}
    void Deallocate();

    void* scrapHeap;
    void* data;
    uint32_t capacity;
};

void FUN_141b10d00(BSTArrayBase* array);
void FUN_141b10fc0(BSTArrayBase* array);
bool FUN_141b10d50(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray(uint32_t initialCapacity)
    {
        FUN_141b10d00(&static_cast<BSTArrayBase&>(*this));
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        FUN_141b10d50(&static_cast<BSTArrayBase&>(*this), functor, initialCapacity, sizeof(T));
    }

    ~BSTArray()
    {
        if (this->data) {
            Allocator::Deallocate();
            size = 0;
        }
        FUN_141b10fc0(&static_cast<BSTArrayBase&>(*this));
    }

    bool empty() const { return size == 0; }

    T* begin()
    {
        T* first = static_cast<T*>(this->data);
        if (!size) {
            first = 0;
        }
        return first;
    }
    T* end() { return !size ? 0 : static_cast<T*>(this->data) + size; }

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& target) const;
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray(uint32_t initialCapacity) : BSTArray<T, BSScrapArrayAllocator>(initialCapacity) {}
};

typedef BSScrapArray<const BGSMod::Attachment::Mod*> ModArray;

struct GatherLimbModsFunctor
{
    BGSBodyPart*& bodyPart;
    ModArray& mods;
};

struct HideModGeometryFunctor
{
    const BGSMod::Attachment::Mod*& mod;
};

bool FUN_1400401b0(NiAVObject* root, GatherLimbModsFunctor& functor);
bool FUN_1400403f0(NiAVObject* root, HideModGeometryFunctor& functor);

extern Actor* DAT_1459d6fd0;

class BGSObjectInstanceExtra
{
public:
    uint32_t RemoveMod(const BGSMod::Attachment::Mod* mod, uint8_t index);
    bool RemoveModsOnLimb(Actor& actor, const ActorValueInfo& limb, uint32_t& lastIndex, BSScrapArray<const BGSMod::Attachment::Mod*>* removedMods);
};

// src: PC_PDB_2019 0x14003ce90
bool BGSObjectInstanceExtra::RemoveModsOnLimb(Actor& actor, const ActorValueInfo& limb, uint32_t& lastIndex, BSScrapArray<const BGSMod::Attachment::Mod*>* removedMods)
{
    BGSBodyPartData* bodyPartData = actor.GetBodyPartData();
    if (bodyPartData) {
        BGSBodyPart* bodyPart = bodyPartData->GetBodyPart(&limb);
        if (bodyPart) {
            lastIndex = 0xFFFFFFFF;
            ModArray mods(32);
            NiAVObject* root = actor.Get3D(false);
            if (root && bodyPart) {
                GatherLimbModsFunctor gather = { bodyPart, mods };
                FUN_1400401b0(root, gather);
            }
            if (!mods.empty()) {
                for (const BGSMod::Attachment::Mod* mod : mods) {
                    lastIndex = RemoveMod(mod, 0xFF);
                }
                if (&actor == DAT_1459d6fd0) {
                    root = actor.Get3D(true);
                    if (root) {
                        for (const BGSMod::Attachment::Mod* mod : mods) {
                            if (mod) {
                                HideModGeometryFunctor hide = { mod };
                                FUN_1400403f0(root, hide);
                            }
                        }
                    }
                }
                NiAVObject* node = 0;
                if (root) {
                    node = root->GetObjectByName(bodyPart->partNode);
                }
                if (!node && actor.currentProcess) {
                    node = actor.currentProcess->GetDamageNode(static_cast<BGSBodyPartDefs::LIMB_ENUM>(bodyPart->limb));
                }
                if (node) {
                    NiTransform transform;
                    actor.SetupDismembermentGoreTransform(*bodyPart, *node, 0.0f, transform);
                    actor.ExplodeLimb(static_cast<BGSBodyPartDefs::LIMB_ENUM>(bodyPart->limb), node, transform);
                }
                if (removedMods) {
                    mods.CopyTo(*removedMods);
                }
            }
            return mods.size > 0;
        }
    }
    return false;
}
}   // namespace f4m_14003ce90
