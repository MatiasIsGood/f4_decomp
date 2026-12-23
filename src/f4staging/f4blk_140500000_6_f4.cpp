// src/f4staging/f4blk_140500000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x1405061e0
namespace f4m_1405061e0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

class TESBoundObject;

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    struct Stack;

    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: its items at 0x58, its lock at 0x78)
class BGSInventoryList
{
public:
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    unsigned int uiPad70;
    float fCachedWeight;
    BSReadWriteLock rwLock;
};

class TESContainer;
class Actor;
class ScriptLocals;

// src: PC_PDB_2019 (TESObjectREFR: form type at 0x1a, pInventoryList at 0xf8)
class TESObjectREFR
{
public:
    enum
    {
        FORM_TYPE_ACHR = 0x41,
    };

    char cTESForm[0x1a];
    unsigned char eFormType;
    char cTESObjectREFR[0xdd];
    BGSInventoryList* pInventoryList;
};

TESContainer* FUN_1404011f0(TESObjectREFR* apRef);   // TESObjectREFR::HasContainer

// src: PC_PDB_2019 (SCRIPT_PARAMETER, 16 bytes)
struct SCRIPT_PARAMETER
{
    const char* pParamName;
    unsigned int eParamType;
    bool bOptional;
};

// A heap string.  src: PC_PDB_2019 (BSStringT<char, -1, DynamicMemoryManagementPol>)
class BSString
{
public:
    BSString() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSString()
    {
        char* pBuffer = pString;
        if (pBuffer)
            MemoryManager::Instance().Deallocate(pBuffer, false);
    }

    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

// Prints the inventory of a reference to the console.  src: PC_PDB_2019 (DisplayInventoryFunctor)
class DisplayInventoryFunctor
{
public:
    DisplayInventoryFunctor(TESObjectREFR* apRef, unsigned int auiFlags)
        : pActor(apRef->eFormType == TESObjectREFR::FORM_TYPE_ACHR ? reinterpret_cast<Actor*>(apRef) : 0), uiFlags(auiFlags)
    {
    }
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);

    BSString kText;
    Actor* pActor;
    unsigned int uiFlags;
};

// The container lambda: visits the base container's objects through the scratch item.
struct ContainerObjectVisitor
{
    BGSInventoryItem& rScratchItem;
    DisplayInventoryFunctor& rFunctor;
};

void FUN_140514670(TESContainer* apContainer, const ContainerObjectVisitor& arFunctor);   // TESContainer::ForEachContainerObject<lambda>

// src: PC_PDB_2019 (Script, 128 bytes)
class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset,
                                TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                ScriptLocals* apScriptLocals, ...);
    static bool ShowInventoryFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
                                      TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals,
                                      float& afReturnValue, unsigned int& auiOffset);
};

// The ShowInventory console command: lists the reference's inventory.
// src: PC_PDB_2019 0x1405061e0
bool Script::ShowInventoryFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
                                   TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals,
                                   float& afReturnValue, unsigned int& auiOffset)
{
    unsigned int iflags = 0;
    if (apRefObject && ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iflags))
    {
        DisplayInventoryFunctor displayInventory(apRefObject, iflags);
        BGSInventoryList* pList = apRefObject->pInventoryList;
        if (pList)
        {
            BSAutoReadLock kLock(pList->rwLock);
            for (BSTArray<BGSInventoryItem>::const_iterator it = pList->data.begin(), itEnd = pList->data.end(); it != itEnd; ++it)
            {
                if (displayInventory(*it) != BSContainer::Continue)
                    break;
            }
        }
        else
        {
            TESContainer* pContainer = FUN_1404011f0(apRefObject);
            if (pContainer)
            {
                ContainerObjectVisitor kVisitor = { BGSInventoryItem::GetScratchItem(), displayInventory };
                FUN_140514670(pContainer, kVisitor);
            }
        }
    }
    return true;
}
}   // namespace f4m_1405061e0
