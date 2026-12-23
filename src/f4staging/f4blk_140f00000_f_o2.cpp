// src/f4staging/f4blk_140f00000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSimpleList.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include <utility>

// @f4 0x140f0f090
namespace f4m_140f0f090 {
struct RefHolder_140f0f090
{
    virtual void Dummy0();
    virtual void Destroy() throw();
    volatile long refCount;
};

class TESObjectREFR_140f0f090
{
public:
    uint64_t field000;
    uint64_t field008;
    uint64_t field010;
    uint64_t field018;
    RefHolder_140f0f090 holder;     // 0x20
    uint64_t field030;
    uint64_t field038;
    uint64_t field040;
    uint64_t field048;
    uint64_t field050;
    uint64_t field058;
    uint64_t field060;
    uint64_t field068;
    uint64_t field070;
    uint64_t field078;
    uint64_t field080;
    uint64_t field088;
    uint64_t field090;
    uint64_t field098;
    uint64_t field0A0;
    uint64_t field0A8;
    uint64_t field0B0;
    uint64_t field0B8;
    uint64_t field0C0;
    uint64_t field0C8;
    uint64_t field0D0;
    uint64_t field0D8;
    uint64_t field0E0;
    uint64_t field0E8;
    uint64_t field0F0;
    uint64_t field0F8;
    uint64_t field100;
    uint64_t field108;
    uint64_t field110;
    uint64_t field118;
    uint64_t field120;
    uint64_t field128;
    uint64_t field130;
    uint64_t field138;
    uint64_t field140;
    uint64_t field148;
    uint64_t field150;
    uint64_t field158;
    uint64_t field160;
    uint64_t field168;
    uint64_t field170;
    uint64_t field178;
    uint64_t field180;
    uint64_t field188;
    uint64_t field190;
    uint64_t field198;
    uint64_t field1A0;
    uint64_t field1A8;
    uint64_t field1B0;
    uint64_t field1B8;
    uint64_t field1C0;
    uint64_t field1C8;
    uint64_t field1D0;
    uint64_t field1D8;
    uint64_t field1E0;
    uint64_t field1E8;
    uint64_t field1F0;
    uint64_t field1F8;
    uint64_t field200;
    uint64_t field208;
    uint64_t field210;
    uint64_t field218;
    uint64_t field220;
    uint64_t field228;
    uint64_t field230;
    uint64_t field238;
    uint64_t field240;
    uint64_t field248;
    uint64_t field250;
    uint64_t field258;
    uint64_t field260;
    uint64_t field268;
    uint64_t field270;
    uint64_t field278;
    uint64_t field280;
    uint64_t field288;
    uint64_t field290;
    uint64_t field298;
    uint64_t field2A0;
    uint64_t field2A8;
    uint64_t field2B0;
    uint64_t field2B8;
    uint64_t field2C0;
    uint64_t field2C8;
    uint32_t flags;                 // 0x2d0

    bool IsFlagged() const { return (flags >> 30) & 1; }
};

struct ConstIter_140f0f090 { explicit ConstIter_140f0f090(uint32_t* q) : p(q) {} ~ConstIter_140f0f090() {} uint32_t* p; };
struct Iter_140f0f090 : ConstIter_140f0f090 { explicit Iter_140f0f090(uint32_t* q) : ConstIter_140f0f090(q) {} };

struct Owner_140f0f090
{
    uint64_t field000;
    uint64_t field008;
    uint64_t field010;
    uint64_t field018;
    uint64_t field020;
    uint64_t field028;
    uint64_t field030;
    uint64_t field038;
    uint32_t* data;                 // 0x40
    uint64_t field048;
    uint32_t size;                  // 0x50

    uint32_t* begin() { return size == 0 ? 0 : data; }
    uint32_t* end() { return size == 0 ? 0 : data + size; }

    void FUN_140f0f090(void* target);
};

extern void* DAT_145aa4388;

void FUN_140023740(const uint32_t* handle, TESObjectREFR_140f0f090** out) throw();
void* FUN_140d7ed10(TESObjectREFR_140f0f090* refr) throw();
int FUN_140daa580(TESObjectREFR_140f0f090* refr, void* player, int mode) throw();
void FUN_140dfed60(TESObjectREFR_140f0f090* refr, void* player, int flag) throw();

void Owner_140f0f090::FUN_140f0f090(void* target)
{
    Iter_140f0f090 it(begin());
    uint32_t* last = end();
    for (; it.p != last; ++it.p)
    {
        uint32_t handle = *it.p;
        TESObjectREFR_140f0f090* out = 0;
        FUN_140023740(&handle, &out);
        TESObjectREFR_140f0f090* refr = out;
        if (refr)
        {
            if (refr->IsFlagged() && FUN_140d7ed10(refr) == target)
            {
                if (FUN_140daa580(refr, DAT_145aa4388, 3) > 0)
                    FUN_140dfed60(refr, DAT_145aa4388, 0);
            }
            RefHolder_140f0f090* h = &refr->holder;
            if (((_InterlockedExchangeAdd(&h->refCount, -1) - 1) & 0x3ff) == 0)
                h->Destroy();
        }
    }
}
}   // namespace f4m_140f0f090

// @f4 0x140f0f410
namespace f4m_140f0f410 {
// addr: 0x140f0f410
// src: PC_PDB_2019 0x140f0f410
// ProcessLists::ClearCachedFactionFightReactions (Game/ai/ProcessLists.cpp): every
// high-process actor and the player forget their cached faction fight reactions.

// src: modding community (NiRefObject)
class NiRefObject_140f0f410
{
public:
    virtual ~NiRefObject_140f0f410();
    virtual void DeleteThis();

    long m_uiRefCount;   // 08
};

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm_140f0f410
{
public:
    virtual ~TESForm_140f0f410();

    char unk08[0x20 - 0x08];
};

// src: PC_PDB_2019 (Actor, reduced: the handle reference count base sits at +0x20, low 10 bits of the count are references)
class Actor_140f0f410 : public TESForm_140f0f410, public NiRefObject_140f0f410
{
};

// src: PC_PDB_2019 (BSPointerHandle<Actor>)
struct ActorHandle_140f0f410
{
    uint32_t uiHandle;
};

// src: modding community (NiPointer<Actor>)
struct ActorPtr_140f0f410
{
    Actor_140f0f410* m_pObject;
};

// src: PC_PDB_2019 (ProcessLists, reduced to the field this function reads)
struct ProcessLists_140f0f410
{
    char unk00[0x40];
    ActorHandle_140f0f410* highActorHandles;   // 40
    uint64_t highActorCapacity;                // 48
    uint32_t highActorCount;                   // 50
};

extern Actor_140f0f410* DAT_145aa4388;   // the player singleton

// BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer
bool FUN_140023740(ActorHandle_140f0f410& arHandle, ActorPtr_140f0f410& arSmartPointer);
// Actor::ClearCachedFactionFightReaction
void FUN_140da35a0(Actor_140f0f410* apActor, bool abUnused);

void FUN_140f0f410(const ProcessLists_140f0f410* apThis)
{
    ActorHandle_140f0f410* it = !apThis->highActorCount ? 0 : apThis->highActorHandles;
    ActorHandle_140f0f410* last = !apThis->highActorCount ? 0 : apThis->highActorHandles + apThis->highActorCount;
    for (; it != last; ++it) {
        ActorHandle_140f0f410 hactor = *it;
        ActorPtr_140f0f410 spactor;
        spactor.m_pObject = 0;
        FUN_140023740(hactor, spactor);
        Actor_140f0f410* pActor = spactor.m_pObject;
        if (pActor) {
            FUN_140da35a0(pActor, false);
            NiRefObject_140f0f410* pRef = pActor;
            if ((_InterlockedDecrement(&pRef->m_uiRefCount) & 0x3ff) == 0)
                pRef->DeleteThis();
        }
    }
    FUN_140da35a0(DAT_145aa4388, false);
}
}   // namespace f4m_140f0f410

// @f4 0x140f0f740
namespace f4m_140f0f740 {
// Does nothing (an empty override or callback).
void FUN_140f0f740()
{
}
}   // namespace f4m_140f0f740

// @f4 0x140f0f750
namespace f4m_140f0f750 {
// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    uint32_t StartVariableSizedValue();
    void SaveVariableSizedValue(uint32_t auiValue, uint32_t auiPosition);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    // writes count copies of a value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 8) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                const T copy = aValue;
                const uint32_t uiSize = m_size + sizeof(T);
                if (uiSize > m_capacity)
                    ExpandBuffer(uiSize);
                *(T*)(m_buffer + m_size) = copy;
                m_size = uiSize;
            }
        }
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019
class Crime
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
};

// src: PC_PDB_2019
class ProcessLists
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    uint8_t pad000[0x18];                               // 00 event sink, singleton, MovementSyncSema
    float fCrimeUpdateTimer;                            // 18
    float fRemoveExcessDeadTimer;                       // 1c
    int32_t iNumberHighActors;                          // 20
    int32_t iNumberFullyEnabledHighActors;              // 24
    int32_t iCrimeNumber;                               // 28
    uint8_t pad02c[0xc0 - 0x2c];
    BSSimpleList<Crime*>* GlobalCrimeListArray[7];      // c0
    uint8_t pad0f8[0x200 - 0xf8];
    float fPlayerActionCommentTimer;                    // 200
    float fPlayerKnockObjectCommentTimer;               // 204
};

// src: PC_PDB_2019 0x140f0f750
void ProcessLists::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->Write(fPlayerActionCommentTimer);
    apSaveGameBuffer->Write(fPlayerKnockObjectCommentTimer);
    apSaveGameBuffer->Write(fCrimeUpdateTimer);
    apSaveGameBuffer->Write(iCrimeNumber);
    BSSimpleList<Crime*>** ppList = GlobalCrimeListArray;
    BSSimpleList<Crime*>** const ppEnd = ppList + 7;
    for (; ppList != ppEnd; ++ppList) {
        const BSSimpleList<Crime*>* pList = *ppList;
        uint32_t uiCount = 0;
        const uint32_t uiPosition = apSaveGameBuffer->StartVariableSizedValue();
        for (const BSSimpleList<Crime*>* pNode = pList; pNode; pNode = pNode->m_pkNext) {
            if (pNode->m_item) {
                pNode->m_item->SaveGame(apSaveGameBuffer);
                ++uiCount;
            }
        }
        apSaveGameBuffer->SaveVariableSizedValue(uiCount, uiPosition);
    }
}
}   // namespace f4m_140f0f750

// @f4 0x140f0f8a0
namespace f4m_140f0f8a0 {
// src: PC_PDB_2019
class MemoryManager
{
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apInstance, uint32_t* apState);
};

extern MemoryManager DAT_1438cc980;     // the memory manager singleton
extern uint32_t DAT_1438cce00;          // its initialization fence (2 = ready)

// src: reasoned name (the singleton accessor, inlined)
struct MemoryManagerAccess : MemoryManager
{
    static __forceinline MemoryManager& Get()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980;
    }
};

// src: PC_PDB_2019
class BGSLoadGameBuffer
{
public:
    uint32_t LoadVariableSizedValue();
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
};

// src: PC_PDB_2019
class Crime
{
public:
    Crime* FUN_140f4ff40();     // Crime::Crime (out of line)
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x88];
};

// src: reasoned name (initialises a new list node, inlined)
template <class T>
__forceinline BSSimpleList<T>* InitNode(void* apMemory, T aItem)
{
    BSSimpleList<T>* pNode = static_cast<BSSimpleList<T>*>(apMemory);
    pNode->m_item = aItem;
    pNode->m_pkNext = 0;
    return pNode;
}

// src: reasoned name (pushes an item to the front of a BSSimpleList, inlined)
template <class T>
__forceinline void PushFront(BSSimpleList<T>& arList, T aItem)
{
    if (aItem) {
        if (arList.m_item) {
            void* pMemory = MemoryManagerAccess::Get().Allocate(sizeof(BSSimpleList<T>), 0, false);
            BSSimpleList<T>* pNode = pMemory ? InitNode(pMemory, arList.m_item) : 0;
            pNode->m_pkNext = arList.m_pkNext;
            arList.m_pkNext = pNode;
            arList.m_item = aItem;
            return;
        }
        arList.m_item = aItem;
    }
}

// src: PC_PDB_2019
class ProcessLists
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad000[0x18];                               // 00 event sink, singleton, MovementSyncSema
    float fCrimeUpdateTimer;                            // 18
    float fRemoveExcessDeadTimer;                       // 1c
    int32_t iNumberHighActors;                          // 20
    int32_t iNumberFullyEnabledHighActors;              // 24
    int32_t iCrimeNumber;                               // 28
    uint8_t pad02c[0xc0 - 0x2c];
    BSSimpleList<Crime*>* GlobalCrimeListArray[7];      // c0
    uint8_t pad0f8[0x200 - 0xf8];
    float fPlayerActionCommentTimer;                    // 200
    float fPlayerKnockObjectCommentTimer;               // 204
};

// src: PC_PDB_2019 0x140f0f8a0
void ProcessLists::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    apLoadGameBuffer->LoadDataEndian(&fPlayerActionCommentTimer, sizeof(float), sizeof(float));
    apLoadGameBuffer->LoadDataEndian(&fPlayerKnockObjectCommentTimer, sizeof(float), sizeof(float));
    apLoadGameBuffer->LoadDataEndian(&fCrimeUpdateTimer, sizeof(float), sizeof(float));
    apLoadGameBuffer->LoadDataEndian(&iCrimeNumber, sizeof(int32_t), sizeof(int32_t));
    BSSimpleList<Crime*>** ppList = GlobalCrimeListArray;
    BSSimpleList<Crime*>** const ppEnd = ppList + 7;
    for (; ppList != ppEnd; ++ppList) {
        const uint32_t uiCount = apLoadGameBuffer->LoadVariableSizedValue();
        if (uiCount) {
            void* pMemory = MemoryManagerAccess::Get().Allocate(sizeof(BSSimpleList<Crime*>), 0, false);
            *ppList = pMemory ? InitNode<Crime*>(pMemory, 0) : 0;
            for (uint32_t i = 0; i < uiCount; ++i) {
                void* pCrimeMemory = MemoryManagerAccess::Get().Allocate(sizeof(Crime), 0, false);
                Crime* pCrime = pCrimeMemory ? static_cast<Crime*>(pCrimeMemory)->FUN_140f4ff40() : 0;
                pCrime->LoadGame(apLoadGameBuffer);
                PushFront(**ppList, pCrime);
            }
        }
    }
}
}   // namespace f4m_140f0f8a0

// @f4 0x140f0fa90
namespace f4m_140f0fa90 {
void FUN_140f06330();

void FUN_140f0fa90(void)
{
    FUN_140f06330();
    return;
}
}   // namespace f4m_140f0fa90

// @f4 0x140f0faa0
namespace f4m_140f0faa0 {
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char * apInstanceBuffer, unsigned int * apuiInitFence);
extern void FUN_141b0f2e0(MemoryManager *self, void * apMem, bool abAlignmentRequired);
class MemoryManager {
public:
    static void Free(void* mem) {
        if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(reinterpret_cast<MemoryManager*>(DAT_1438cc980), mem, false);
    }
};
class Crime {
public:
    ~Crime();
    static void operator delete(void* ptr) { MemoryManager::Free(ptr); }
};
typedef BSSimpleList<Crime*> CrimeList;
extern void FUN_1400aa840(CrimeList*);
class CrimeListNode : public CrimeList {
public:
    ~CrimeListNode() { FUN_1400aa840(this); }
    static void operator delete(void* mem) { MemoryManager::Free(mem); }
};
class BGSLoadGameBuffer;
class ProcessLists {
    char processingState[0x28];
    unsigned iCrimeNumber;
    char actorHandles[0x94];
    CrimeListNode* GlobalCrimeListArray[7];
    char effectsAndQueues[0x108];
    float fPlayerActionCommentTimer, fPlayerKnockObjectCommentTimer;
    int iCurrentLowActor, iCurrentMiddleHighActor, iCurrentMiddleLowActor;
public:
    void Revert(BGSLoadGameBuffer*);
};

// src: PC_PDB_2019 0x140f0faa0
void ProcessLists::Revert(BGSLoadGameBuffer*)
{
    fPlayerActionCommentTimer = fPlayerKnockObjectCommentTimer = 0.0f;
    iCrimeNumber = 0;
    for (auto& list : GlobalCrimeListArray) {
        while (list && list->m_item) {
            delete list->m_item;
            CrimeList* head = list;
            CrimeList* next = head->m_pkNext;
            if (next) {
                head->m_pkNext = next->m_pkNext;
                head->m_item = next->m_item;
                next->m_pkNext = nullptr;
                FUN_1400aa840(next);
                MemoryManager::Free(next);
            } else {
                head->m_item = nullptr;
            }
        }
        delete list;
        list = nullptr;
    }
    iCurrentLowActor = 0;
    iCurrentMiddleHighActor = 0;
    iCurrentMiddleLowActor = 0;
}
}   // namespace f4m_140f0faa0

// @f4 0x140f0fc20
namespace f4m_140f0fc20 {
class BSTempEffect;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};


class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiVersion);
    void SaveData(const uint32_t* apData, uint32_t auiSize, uint32_t auiVersion)
    {
        if (auiSize == sizeof(uint32_t))
        {
            uint32_t uiValue = *apData;
            uint32_t uiNewPosition = uiBufferPosition + auiSize;
            if (uiNewPosition > uiBufferSize)
                FUN_140d0a110(uiNewPosition);
            *reinterpret_cast<uint32_t*>(pBuffer + uiBufferPosition) = uiValue;
            uiBufferPosition = uiNewPosition;
        }
        else
        {
            SaveDataEndian(apData, auiSize, sizeof(uint32_t), auiVersion);
        }
    }

protected:
    void FUN_140d0a110(uint32_t auiSize);

public:
    char* pBuffer;               
    uint32_t uiBufferSize;       
    uint32_t uiBufferPosition;   
};

class BGSDecalManager
{
public:
    void FUN_140182000(BGSSaveGameBuffer* apSaveGameBuffer);
};
extern BGSDecalManager* DAT_1458d4660;   
extern uint32_t DAT_1437437b8;           

typedef BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> TempEffectArray;

namespace
{
    void FUN_140f13e00(BGSSaveGameBuffer* apSaveGameBuffer, TempEffectArray& arArray);
}


template <class T, template <class> class Policy = BSAutoLockDefaultPolicy>
class ScopedLock : public Policy<T>
{
public:
    explicit ScopedLock(T& lock) throw() : pLock(&lock) { Policy<T>::Lock(*pLock); }
    ~ScopedLock() throw() { if (pLock) Policy<T>::Unlock(*pLock); }
    ScopedLock& operator=(ScopedLock&& arOther) throw()
    {
        if (arOther.pLock != pLock)
            std::swap(pLock, arOther.pLock);
        return *this;
    }

    T* pLock;
};


class ProcessLists
{
public:
    // src: PC_PDB_2019 0x140f0fc20
    void SaveTempEffects(BGSSaveGameBuffer* apSaveGameBuffer) throw();

    char pad_0000[0xf8];
    TempEffectArray GlobalTempEffectA;   
    BSSpinLock GlobalEffectsLock;        
    TempEffectArray MagicEffectA;        
    BSSpinLock MagicEffectsLock;         
    TempEffectArray InterfaceEffectA;    
    BSSpinLock InterfaceEffectsLock;     
};


// src: PC_PDB_2019 0x140f0fc20
void ProcessLists::SaveTempEffects(BGSSaveGameBuffer* apSaveGameBuffer) throw()
{
    DAT_1458d4660->FUN_140182000(apSaveGameBuffer);
    const uint32_t uinextID = DAT_1437437b8;
    apSaveGameBuffer->SaveData(&uinextID, 4, 0);

    ScopedLock<BSSpinLock> lock(GlobalEffectsLock);
    FUN_140f13e00(apSaveGameBuffer, GlobalTempEffectA);
    lock = ScopedLock<BSSpinLock>(MagicEffectsLock);
    FUN_140f13e00(apSaveGameBuffer, MagicEffectA);
    lock = ScopedLock<BSSpinLock>(InterfaceEffectsLock);
    FUN_140f13e00(apSaveGameBuffer, InterfaceEffectA);
}
}   // namespace f4m_140f0fc20
