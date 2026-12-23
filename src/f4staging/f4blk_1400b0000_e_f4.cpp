// src/f4staging/f4blk_1400b0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSimpleList.h"

// @f4 0x1400be100
namespace f4m_1400be100 {
void FUN_141b10fd0(void*);
void FUN_141b10d00(void*);
struct A1 : BSTArrayHeapAllocator { A1() { FUN_141b10fd0(this); } };
struct B1 : BSTArrayBase { B1() { FUN_141b10d00(this); } };
struct Arr : A1, B1 {};
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraGuardedRefData : BSExtraData { Arr arr; ExtraGuardedRefData(); virtual ~ExtraGuardedRefData(); };
ExtraGuardedRefData::ExtraGuardedRefData() : BSExtraData(0x78) {}
}   // namespace f4m_1400be100

// @f4 0x1400be7d0
namespace f4m_1400be7d0 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

struct SayOnceTopicInfos;

void FUN_1400d29f0(BSSimpleList<SayOnceTopicInfos*>* pList);

inline void DeleteNode(BSSimpleList<SayOnceTopicInfos*>* pNode)
{
    if (pNode)
    {
        FUN_1400d29f0(pNode);
        MemoryManager::GetSingleton().Deallocate(pNode, false);
    }
}

inline void RemoveHead(BSSimpleList<SayOnceTopicInfos*>* pList)
{
    BSSimpleList<SayOnceTopicInfos*>* pNext = pList->m_pkNext;
    if (pNext)
    {
        pList->m_pkNext = pNext->m_pkNext;
        pList->m_item = pNext->m_item;
        pNext->m_pkNext = 0;
        DeleteNode(pNext);
    }
    else
    {
        pList->m_item = 0;
    }
}

class BSExtraData
{
public:
    virtual ~BSExtraData() {}

    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cType;
};

class ExtraSayTopicInfoOnceADay : public BSExtraData
{
public:
    virtual ~ExtraSayTopicInfoOnceADay();

    BSSimpleList<SayOnceTopicInfos*>* pListofSaidOnceTopicInfos;
};

// src: PC_PDB_2019 0x1400be7d0
ExtraSayTopicInfoOnceADay::~ExtraSayTopicInfoOnceADay()
{
    BSSimpleList<SayOnceTopicInfos*>* pList = pListofSaidOnceTopicInfos;
    while (pList && pList->m_item)
    {
        SayOnceTopicInfos* pInfo = pList->m_item;
        RemoveHead(pList);
        MemoryManager::GetSingleton().Deallocate(pInfo, false);
    }

    DeleteNode(pListofSaidOnceTopicInfos);
}
}   // namespace f4m_1400be7d0

// @f4 0x1400be9d0
namespace f4m_1400be9d0 {
class TESTopic;
class DialogueItem;
class BGSDialogueBranch;
class BGSSoundOutput;
class BGSSoundCategory;
class NiControllerSequence;
class LipSynchAnim;

namespace LipSynchAnimDB
{
    struct DBTraits;
}

namespace BSResource
{
    // Common base of the entries a resource database hands out. // src: PC_PDB_2019
    struct EntryBase
    {
    };

    // Helpers shared by every resource database. // src: PC_PDB_2019
    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    // Per-database traits; CArgs carries the request arguments into the entry. // src: PC_PDB_2019
    template <class T_DBTraits, class T_EntryDB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    // One loaded resource of type T. // src: PC_PDB_2019
    template <class T, class T_CArgs>
    class Entry : public EntryBase
    {
    };

    // A locked queue of entries. // src: PC_PDB_2019
    template <class T_Entry>
    class EntryQueue
    {
    public:
        void Push(T_Entry* apEntry);

        // Field names reasoned: a lock word, then the head and the tail link of the list.
        uint32_t uiLock;
        T_Entry* pHead;
        T_Entry** ppTail;
    };

    // N rotating queues; an entry pushed with offset k lands k buckets after the current one.
    // src: PC_PDB_2019 (EntryBucketQueue<T,N>::Push)
    template <class T_Entry, uint32_t N>
    class EntryBucketQueue
    {
    public:
        void Push(T_Entry* apEntry, uint32_t auiOffset)
        {
            // Q14: the offset is copied, then the current bucket added, as the game's out-of-line Push (0x1400dabd0) does.
            uint32_t uiBucket = auiOffset;
            uiBucket += uiCurrentBucket;
            Buckets[uiBucket % N].Push(apEntry);
        }

        EntryQueue<T_Entry> Buckets[N];
        volatile uint32_t uiCurrentBucket;
    };

    template <class T_DBTraits>
    class EntryDB;

    typedef Entry<LipSynchAnim*, EntryDBTraits<LipSynchAnimDB::DBTraits, EntryDB<LipSynchAnimDB::DBTraits> >::CArgs> LipEntry;

    // State shared by the databases of one entry type. // src: PC_PDB_2019
    template <class T_Traits>
    struct EntryDBBase : public EntryDBBaseUtil
    {
        // An entry whose last handle went away waits one turn of the release queue.
        void Release(LipEntry* apEntry)
        {
            if (ReleaseEntryAction(apEntry))
            {
                ReleaseQueue.Push(apEntry, 1);
            }
        }

        uint8_t pad0[0x2600];
        EntryBucketQueue<LipEntry, 2> ReleaseQueue;
    };

    // src: RTTI (the first base of EntryDB)
    class IEntryDB
    {
    public:
        uint8_t pad0[0x100];
    };

    // A resource database. // src: PC_PDB_2019
    template <class T_DBTraits>
    class EntryDB : public IEntryDB, public EntryDBBase<EntryDBTraits<T_DBTraits, EntryDB<T_DBTraits> > >
    {
    public:
        static EntryDB* QInstance();
    };
}

// BSResource::EntryDB<LipSynchAnimDB::DBTraits>::pinstanceS
extern BSResource::EntryDB<LipSynchAnimDB::DBTraits>* DAT_1458d0790;

namespace BSResource
{
    template <class T_DBTraits>
    EntryDB<T_DBTraits>* EntryDB<T_DBTraits>::QInstance()
    {
        return DAT_1458d0790;
    }

    // Handle that keeps an entry of a resource database alive. // src: PC_PDB_2019
    template <class T_Entry, class T_EntryDB>
    class RHandleType
    {
    public:
        ~RHandleType()
        {
            Release(pEntry);
        }

        T_Entry* pEntry;

    private:
        static void Release(T_Entry* apEntry)
        {
            if (apEntry)
            {
                T_EntryDB::QInstance()->Release(apEntry);
            }
        }
    };
}

// Handle of a playing sound. The type and its 8-byte size are from PC_PDB_2019 (ExtraSayToTopicInfo::SoundHandle);
// the field names are reasoned.
class BSSoundHandle
{
public:
    uint32_t uiSoundID;
    bool bAssumeSuccess;
    uint8_t eState;
};

// Base of every piece of extra data attached to a reference. // src: RTTI (??_7BSExtraData@@6B@)
// Its 0x18-byte size follows from ExtraSayToTopicInfo's first field; the field names are reasoned.
class BSExtraData
{
public:
    virtual ~BSExtraData() {}

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

// The topic a reference is saying, with its voice and lip-sync state. // src: PC_PDB_2019
class ExtraSayToTopicInfo : public BSExtraData
{
public:
    virtual ~ExtraSayToTopicInfo();

    TESTopic* pTopic;
    DialogueItem* pItem;
    BGSDialogueBranch* pExclusiveBranch;
    BSSoundHandle SoundHandle;
    const BGSSoundOutput* pSoundOutput;
    const BGSSoundCategory* pCategory;
    float fVoiceTimer;
    float fVoiceLengthTotal;
    bool bVoicePaused;
    bool bVoiceDone;
    unsigned int SoundID;
    NiControllerSequence* pTalkingSequence;
    BSResource::RHandleType<BSResource::LipEntry, BSResource::EntryDB<LipSynchAnimDB::DBTraits> > hLipFile;
};

// src: PC_PDB_2019 0x1400be9d0
ExtraSayToTopicInfo::~ExtraSayToTopicInfo()
{
    pItem = nullptr;
}
}   // namespace f4m_1400be9d0

// @f4 0x1400beef0
namespace f4m_1400beef0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's allocation context for the lifetime of the scope.
struct Unknown1400beef0ContextScope {
    explicit Unknown1400beef0ContextScope(uint32_t value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~Unknown1400beef0ContextScope() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
public:
    bool LoadFormID(uint32_t& arFormID);
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
};

// A save game being read, form by form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

// The base of every form.  src: PC_PDB_2019 TESForm
class TESForm {
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(uint32_t auiFormID);
};

class TESPackage;

// A BSTArray<TESPackage*, BSTArrayHeapAllocator>.  src: PC_PDB_2019 BGSRefAliasInstanceData::pInstancedPackagesA
class Unknown1400beef0PackageArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An alias of a quest.  src: PC_PDB_2019 BGSBaseAlias
class BGSBaseAlias {
public:
    virtual ~BGSBaseAlias();
};

// An alias of a quest that points at a reference.  src: PC_PDB_2019 BGSRefAlias
class BGSRefAlias : public BGSBaseAlias {
public:
    // The packages this alias gives the reference.  src: PC_PDB_2019 0x1400dac50 (BGSRefAlias::QAliasPackageArray)
    const Unknown1400beef0PackageArray* FUN_1400dac50() const;
};

// A quest.  src: PC_PDB_2019 TESQuest
class TESQuest : public TESForm {
public:
    BGSBaseAlias* GetAlias(uint32_t auiID) const;
};

// The quest alias a reference fills, and the packages it gets from it.  src: PC_PDB_2019 BGSRefAliasInstanceData
class BGSRefAliasInstanceData {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    TESQuest* pQuest;
    const BGSRefAlias* pAlias;
    const Unknown1400beef0PackageArray* pInstancedPackagesA;
};

// Reads the quest and the alias id from a save game and looks the alias and its packages up again.
// src: PC_PDB_2019 0x1400beef0
void BGSRefAliasInstanceData::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    Unknown1400beef0ContextScope scope(0x5e);
    uint32_t formID = 0;
    apLoadGameBuffer->LoadFormID(formID);
    pQuest = dynamic_cast<TESQuest*>(TESForm::GetFormByNumericID(formID));
    uint32_t iid = 0;
    apLoadGameBuffer->LoadDataEndian(&iid, sizeof(iid), sizeof(iid));
    if (pQuest) {
        pAlias = static_cast<const BGSRefAlias*>(pQuest->GetAlias(iid));
    }
    if (pAlias) {
        pInstancedPackagesA = pAlias->FUN_1400dac50();
    }
}
}   // namespace f4m_1400beef0
