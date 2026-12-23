// src/f4staging/f4blk_141320000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <string.h>
#include "TESForm.h"

// @f4 0x141328a50
namespace f4m_141328a50 {
// src: PC_PDB_2019 0x140a18c60
class FixedLengthMemoryManagementPol {};

template <class Char, unsigned int Capacity, class MemoryPolicy>
class BSStringT {
public:
    BSStringT() : heapBuffer(0), length(0), capacity(0) {}
    int SPrintF(const char* format, ...);

private:
    Char localBuffer[Capacity]; // src: reasoned name for the inline string buffer
    Char* heapBuffer;
    unsigned short length;
    unsigned short capacity;
};

typedef BSStringT<char, 64, FixedLengthMemoryManagementPol> IndentedPrefix;

extern "C" const char DAT_142d8e0e0[];

// src: PC_PDB_2019, string lifetime operations
extern "C" void FUN_141b41ca0(BSFixedString* string);
extern "C" void FUN_141b41d70(BSFixedString* string, const BSFixedString& source);
extern "C" void FUN_141b41e60(BSFixedString* string);

namespace BSScript {
class Object;
class IVirtualMachine;

// src: PC_PDB_2019, cached error message interface
struct CachedErrorMessageDispatch;
extern "C" const CachedErrorMessageDispatch DAT_142d901b8;

// src: PC_PDB_2019, cached error message lifetime operations
class ICachedErrorMessage {
public:
    const CachedErrorMessageDispatch* dispatch;
};
}

extern "C" void FUN_14270a120(BSScript::ICachedErrorMessage* message);
extern "C" void FUN_14270a140(BSScript::ICachedErrorMessage* message);

namespace BSScript {
namespace Internal {
// src: reasoned name for the cached message that captures the line prefix
struct CachedPrefixMessage : ICachedErrorMessage {
    const char* const* capturedPrefix;
    BSFixedString cachedMessage;
};
}

// src: PC_PDB_2019 0x14270a8f0
class ErrorLogger;
}

extern "C" void FUN_14270a8f0(BSScript::ErrorLogger* logger, const BSScript::ICachedErrorMessage& message,
                    unsigned int severity);

class GameVM;
class HolotapeChatterEvent;
class HolotapePlayEvent;
class TESContainerChangedEvent;
class TESEquipEvent;

// src: PC_PDB_2019, inventory event sink bases
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

namespace GameScript {
class HandlePolicy;
namespace Internal { class InventoryFilter; }

// src: reasoned names for the inventory-filter map fields
struct InventoryFilterEntry {
    BSScript::Object* object;
    Internal::InventoryFilter* filter;
    InventoryFilterEntry* next;
};

struct InventoryFilterMap {
    uint64_t tableState;
    unsigned int sizeMask;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    const InventoryFilterEntry* sentinel;
    void* allocator;
    InventoryFilterEntry* table;
};

// src: reasoned names for the visitor's captures and return values
enum VisitResult { Stop, Continue };

struct LogInventoryFilter {
    unsigned __int64 object;
    BSFixedString script;
    BSScript::ErrorLogger* logger;
    const IndentedPrefix* indentedPrefix;
};

// src: PC_PDB_2019 0x141328a50
class InventoryEventHandler : public BSTEventSink<HolotapeChatterEvent>,
                              public BSTEventSink<HolotapePlayEvent>,
                              public BSTEventSink<TESContainerChangedEvent>,
                              public BSTEventSink<TESEquipEvent> {
public:
    void DumpEventInformationToLog(const char* apLinePrefix, unsigned __int64 aObject,
                                   const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const;

private:
    void* singletonState; // src: PC_PDB_2019, singleton base
    GameVM& rGameVM;
    HandlePolicy& rHandlePolicy;
    BSScript::IVirtualMachine* pVM;
    BSSpinLock InventoryFilterLock;
    InventoryFilterMap InventoryFilters;
};
}

extern "C" GameScript::VisitResult FUN_14132a3d0(const GameScript::LogInventoryFilter* visitor,
                                     BSScript::Object* const& object,
                                     GameScript::Internal::InventoryFilter* const& filter);

// src: PC_PDB_2019 0x141328a50
void GameScript::InventoryEventHandler::DumpEventInformationToLog(
    const char* apLinePrefix, unsigned __int64 aObject, const BSFixedString& aScriptName,
    BSScript::ErrorLogger& arLogger) const {
    IndentedPrefix indentedPrefix;
    indentedPrefix.SPrintF(DAT_142d8e0e0, apLinePrefix);

    const char* const linePrefix = apLinePrefix;
    BSScript::Internal::CachedPrefixMessage message;
    FUN_14270a120(&message);
    message.dispatch = &BSScript::DAT_142d901b8;
    message.capturedPrefix = &linePrefix;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(&arLogger, message, 0);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);

    BSSpinLock* lock = const_cast<BSSpinLock*>(&InventoryFilterLock);
    struct LockGuardState {
        BSSpinLock* lock;
    } guard = { lock };
    guard.lock->Lock();

    LogInventoryFilter logFilter;
    logFilter.object = aObject;
    FUN_141b41d70(&logFilter.script, aScriptName);
    logFilter.logger = &arLogger;
    logFilter.indentedPrefix = &indentedPrefix;

    const InventoryFilterEntry* current = 0;
    const InventoryFilterEntry* scanEnd = 0;
    if (InventoryFilters.table) {
        current = InventoryFilters.table;
        scanEnd = InventoryFilters.table + InventoryFilters.capacity;
        // Q14: Keep the scan state separate from advancing the entry.
        bool advance = true;
        while (advance) {
            advance = current < scanEnd && !current->next;
            if (advance) {
                ++current;
            }
        }
    }

    const InventoryFilterEntry* const end =
        InventoryFilters.table ? InventoryFilters.table + InventoryFilters.capacity : 0;
    VisitResult result = Continue;
    while (current != end && result == Continue) {
        result = FUN_14132a3d0(&logFilter, current->object, current->filter);
        do {
            ++current;
        } while (current < scanEnd && !current->next);
    }

    FUN_141b41e60(&logFilter.script);
    if (guard.lock) {
        guard.lock->Unlock();
    }
}
}   // namespace f4m_141328a50

// @f4 0x141328c00
namespace f4m_141328c00 {
class TESForm;
class BGSKeyword;
class TBO_InstanceData;
template <class T1, class T2> struct BSTTuple;
template <class T, class Allocator> class BSTArray;

namespace BGSTypedFormValuePair
{
union SharedVal;
unsigned int GetFormValue(BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* apArray, const TESForm* apForm);
}

typedef BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> FormValueArray;

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

enum ENUM_FORM_ID
{
    kKeywordType = 4,
    kComponentType = 8,
    kMiscObjectType = 0x23
};

class TESForm : public BaseFormComponent
{
public:
    void* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;

    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(cFormType); }
};

class BGSKeyword : public TESForm
{
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    static const BGSKeywordForm* GetFormAsKeywordFormConst(const TESForm* apForm);
};

class TESObjectREFR : public TESForm
{
public:
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    IKeywordFormBase keywordBase;
};

class TESObjectMISC : public TESForm
{
public:
    uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038;
    uint64_t unk040; uint64_t unk048; uint64_t unk050; uint64_t unk058;
    uint64_t unk060; uint64_t unk068; uint64_t unk070; uint64_t unk078;
    uint64_t unk080; uint64_t unk088; uint64_t unk090; uint64_t unk098;
    uint64_t unk0a0; uint64_t unk0a8; uint64_t unk0b0; uint64_t unk0b8;
    uint64_t unk0c0; uint64_t unk0c8; uint64_t unk0d0; uint64_t unk0d8;
    uint64_t unk0e0; uint64_t unk0e8; uint64_t unk0f0; uint64_t unk0f8;
    uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118;
    uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138;
    uint64_t unk140; uint64_t unk148; uint64_t unk150;
    FormValueArray* pFormValues;
};

// src: PC_PDB_2019 0x141328c00
bool SimpleFormPassesFilter(const TESForm& aBaseObjectToCheck, const TESObjectREFR* apRefrToCheck, const TESForm* apFormToCheckAgainst)
{
    bool bPasses = apFormToCheckAgainst != 0;
    if (bPasses)
    {
        if (aBaseObjectToCheck.iFormID == apFormToCheckAgainst->iFormID
            || (apRefrToCheck && apRefrToCheck->iFormID == apFormToCheckAgainst->iFormID))
        {
            bPasses = true;
        }
        else
        {
            bPasses = false;
            switch (apFormToCheckAgainst->GetFormType())
            {
            case kKeywordType:
                if (apRefrToCheck)
                {
                    bPasses = apRefrToCheck->keywordBase.HasKeyword(static_cast<const BGSKeyword*>(apFormToCheckAgainst), 0);
                }
                if (!bPasses)
                {
                    const BGSKeywordForm* pKeywords = BGSKeywordForm::GetFormAsKeywordFormConst(&aBaseObjectToCheck);
                    if (pKeywords)
                    {
                        bPasses = pKeywords->HasKeyword(static_cast<const BGSKeyword*>(apFormToCheckAgainst), 0);
                    }
                }
                break;
            case kComponentType:
                if (aBaseObjectToCheck.GetFormType() == kMiscObjectType)
                {
                    bPasses = BGSTypedFormValuePair::GetFormValue(static_cast<const TESObjectMISC&>(aBaseObjectToCheck).pFormValues, apFormToCheckAgainst) != 0;
                }
                break;
            default:
                break;
            }
        }
    }
    return bPasses;
}
}   // namespace f4m_141328c00

// @f4 0x141328cf0
namespace f4m_141328cf0 {
struct TESForm
{
    uint8_t pad0[0x1a];
    uint8_t cFormType;
};

struct TESObjectREFR;

bool FUN_141328c00(TESForm const* apBaseObjectToCheck, TESObjectREFR const* apRefrToCheck, TESForm const* apFormToCheckAgainst);
void FUN_14132be60(TESForm const* form, void** args);

namespace {
// src: PC_PDB_2019 0x141328cf0
bool FormPassesFilter(TESForm const* apBaseObjectToCheck, TESObjectREFR const* apRefrToCheck, TESForm const* apFormToCheckAgainst)
{
    bool bretVal = apFormToCheckAgainst == 0;
    if (bretVal || !apBaseObjectToCheck)
        return bretVal;
    if (apFormToCheckAgainst->cFormType == 0x5e)
    {
        void* args[3] = { &bretVal, &apBaseObjectToCheck, &apRefrToCheck };
        FUN_14132be60(apFormToCheckAgainst, args);
    }
    else
    {
        return FUN_141328c00(apBaseObjectToCheck, apRefrToCheck, apFormToCheckAgainst);
    }
    return bretVal;
}
}
}   // namespace f4m_141328cf0

// @f4 0x141328d80
namespace f4m_141328d80 {
struct CompareContext_141328d80
{
    uint8_t* result;
    struct Left_141328d80
    {
        uint8_t* value;
    }* left;
    struct Right_141328d80
    {
        uint8_t* value;
    }* right;
};

uint8_t FUN_141328c00(void* left, void* right);

bool FUN_141328d80(CompareContext_141328d80* context)
{
    uint8_t compared = FUN_141328c00(context->left->value, context->right->value);
    *context->result = compared;
    return *context->result == 0;
}
}   // namespace f4m_141328d80

// @f4 0x141328dc0
namespace f4m_141328dc0 {
// GameScript::Internal::InventoryFilter::AddFilter (0x141328dc0): adds a form's id (0 for none) to the filter set.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void Insert(uint32_t auiIndex, const T& arItem)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(this);
        if (InsertUninitialized(kFunctor, data, capacity, auiIndex, sizeof(T)))
        {
            T* pItem = &static_cast<T*>(data)[auiIndex];
            if (pItem)
                *pItem = arItem;
        }
    }
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

struct BSTSetKeyValuePolicy
{
};

template <class Key>
struct BSTSetEntry
{
    Key kKey;
    BSTSetEntry* pNext;
};

// The scatter table of a BSTSet.
template <class Key>
class BSTSetTable
{
public:
    typedef BSTSetEntry<Key> entry_type;

    void FUN_1400b3e50();   // Rehash

    // Adds the key unless it is already there; false if it was.
    __forceinline bool Insert(const Key& kKey)
    {
        unsigned int uiHash = BSTScatterTableDefaultHashPolicy<Key>()(kKey);
        for (;;)
        {
            entry_type* pTable = pEntries;
            if (pTable)
            {
                const unsigned int uiMask = uiCapacity - 1;
                entry_type* pBucket = &pTable[uiHash & (uiCapacity - 1)];
                if (!pBucket->pNext)
                {
                    pBucket->pNext = pSentinel;
                    pBucket->kKey = kKey;
                    --uiFree;
                    return true;
                }
                entry_type* pEntry = pBucket;
                do
                {
                    if (pEntry->kKey == kKey)
                        return false;
                    pEntry = pEntry->pNext;
                } while (pEntry != pSentinel);

                entry_type* pFree = 0;
                const unsigned int uiFreeCount = uiFree;
                if (uiFreeCount)
                {
                    do
                    {
                        uiGood = (uiGood - 1) & uiMask;
                        entry_type* pCandidate = &pTable[uiGood];
                        if (!pCandidate->pNext)
                            pFree = pCandidate;
                    } while (!pFree);
                    uiFree = uiFreeCount - 1;

                    entry_type* pHome = &pTable[BSTScatterTableDefaultHashPolicy<Key>()(pBucket->kKey) & (uiCapacity - 1)];
                    if (pBucket == pHome)
                    {
                        pFree->pNext = pBucket->pNext;
                        pFree->kKey = kKey;
                        pBucket->pNext = pFree;
                    }
                    else
                    {
                        entry_type* pPrev = pHome;
                        while (pPrev->pNext != pBucket)
                            pPrev = pPrev->pNext;
                        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
                        pPrev->pNext = pFree;
                        pBucket->pNext = pSentinel;
                        pBucket->kKey = kKey;
                    }
                    return true;
                }
            }
            FUN_1400b3e50();
        }
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;    // 04
    unsigned int uiFree;        // 08
    unsigned int uiGood;        // 0c
    entry_type* pSentinel;      // 10
    unsigned __int64 uiAllocatorPad;    // 18
    entry_type* pEntries;       // 20
};

template <class Key, template <class> class HashPolicy>
class BSTSet : public HashPolicy<Key>, public BSTSetKeyValuePolicy, public BSTSetTable<Key>
{
};


class BSIntrusiveRefCounted
{
public:
    volatile unsigned int uiRefCount;
};

namespace GameScript
{
    namespace Internal
    {
        class InventoryFilter : public BSIntrusiveRefCounted
        {
        public:
            void AddFilter(const TESForm* apFilterForm);

            BSTSet<unsigned int, BSTScatterTableDefaultHashPolicy> Filters;    // 08
        };
    }
}

// src: PC_PDB_2019 0x141328dc0
void GameScript::Internal::InventoryFilter::AddFilter(const TESForm* apFilterForm)
{
    if (apFilterForm)
    {
        const unsigned int uiFormID = apFilterForm->iFormID;
        Filters.Insert(uiFormID);
    }
    else
        Filters.Insert(0);
}
}   // namespace f4m_141328dc0
