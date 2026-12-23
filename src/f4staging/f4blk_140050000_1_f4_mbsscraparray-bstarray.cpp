// src/f4staging/f4blk_140050000_1_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "BSExtraData.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <new>

// @f4 0x1400517b0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1400517b0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class BGSKeyword;
class TESBoundObject;
class TESForm;
struct INSTANCE_FILTER;
class TBO_InstanceData;

namespace BGSMod
{
namespace Template
{
class Item;
class Items;
}
}

// src: PDB 1.10.155 (the pair of members)
template <class TFirst, class TSecond>
struct BSTTuple
{
    TFirst First;
    TSecond Second;
};

// src: PDB 1.10.155 (the two members, the four lock methods used and the size, 0x8)
class BSReadWriteLock
{
public:
    void LockForRead();
    void LockForWrite();
    void UnlockRead();
    void UnlockWrite();

    unsigned int uiWriterThread;
    volatile unsigned int uiLock;
};

// src: PDB 1.10.155 (the read lock policy of the scoped lock: its two static calls)
template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

// src: PDB 1.10.155 (the write lock policy of the scoped lock: its two static calls)
template <class T>
struct BSAutoLockWriteLockPolicy
{
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

// src: PDB 1.10.155 (enumeration MEM_CONTEXT, the enumerator used here)
enum MEM_CONTEXT
{
    MC_GAME_MISC = 0x57
};

// src: PDB 1.10.155 (the member and the four methods)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext()
    {
        Leave();
    }
    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(DAT_146a8c9c0);
        DAT_146a8c9c0 = static_cast<uint32_t>(memContext);
    }
    void Leave()
    {
        DAT_146a8c9c0 = static_cast<uint32_t>(iOldMemContext);
    }

    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (the scrap array over the kit's allocator and base: the counting constructor, Add, element access and the destructor)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
    BSScrapArray(unsigned int count)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        BSTArrayBase::InitialReserve(functor, count, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (this->data)
        {
            this->Deallocate();
            this->size = 0;
        }
    }

    unsigned int QSize() const { return this->size; }
    bool QEmpty() const { return this->size == 0; }
    T& operator[](unsigned int index) { return static_cast<T*>(this->data)[index]; }
    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }

    unsigned int Add(const T& item)
    {
        unsigned int index;
        {
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
            index = BSTArrayBase::AddUninitialized(functor, this->capacity, sizeof(T));
        }
        if (index != UINT32_MAX)
        {
            T* slot = static_cast<T*>(this->data) + index;
            if (slot)
                *slot = item;
        }
        return index;
    }
};

// src: PDB 1.10.155 (the members and the size, 0x28)
struct INSTANCE_FILTER
{
    INSTANCE_FILTER()
        : uiLevelOverride(0), cTierStartLevel(0), cAltLevelsPerTier(0), bEpic(false), KeywordChanceA()
    {
    }

    unsigned int uiLevelOverride;
    unsigned char cTierStartLevel;
    unsigned char cAltLevelsPerTier;
    bool bEpic;
    BSScrapArray<BSTTuple<BGSKeyword*, unsigned int> > KeywordChanceA;
};

// src: PDB 1.10.155 (HasExtra, AddExtra and the head, tail and flags members)
class BaseExtraList
{
public:
    bool HasExtra(unsigned char type) const;
    BSExtraData* AddExtra(BSExtraData* extra);

    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pFlags;
};

// src: PDB 1.10.155 (the extra list at 0x8, the lock and CreateInstanceData)
class ExtraDataList
{
public:
    TBO_InstanceData* CreateInstanceData(TESBoundObject* object, bool useDefault);

    uint8_t unknown000[0x8];
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

// src: PDB 1.10.155 (the size, 0x20)
class TESForm
{
public:
    uint8_t unknown000[0x20];
};

// src: PDB 1.10.155 (the base and the size, 0x68)
class TESBoundObject : public TESForm
{
public:
    uint8_t unknown020[0x48];
};

// src: PDB 1.10.155 (the base, the constructor, the values pointer and the item index)
class BGSObjectInstanceExtra : public BSExtraData
{
public:
    BGSObjectInstanceExtra(const BGSMod::Template::Item* item, TESForm* form, const INSTANCE_FILTER* filter);

    const void* pValues;
    unsigned short usItemIndex;
};

namespace BSRandom
{
    unsigned int UnsignedInt(unsigned int count);
}

BGSMod::Template::Items* FUN_140154b60(TESForm* form, unsigned int componentType); // TESForm::GetFormComponent

namespace BGSMod
{
namespace Template
{
// src: PDB 1.10.155 (the filter and level methods, the parent, level, tier and default members, the size, 0x38)
class Item
{
public:
    bool PassesFilter(const INSTANCE_FILTER& filter) const;
    bool CheckLevel(unsigned char level) const;
    bool QDefault() const { return bDefault; }

    uint8_t unknown000[0x30];
    unsigned short usParent;
    unsigned char cLevelMin;
    unsigned char cLevelMax;
    unsigned char cKeywords;
    unsigned char cTierStartLevel;
    unsigned char cAltLevelsPerTier;
    bool bDefault : 1;
    bool bFullNameEditorOnly : 1;
};

// src: PDB 1.10.155 (the item array at 0x8, the count and indexing, CreateInstanceDataForObjectAndExtra)
class Items
{
public:
    static bool CreateInstanceDataForObjectAndExtra(TESBoundObject& object, ExtraDataList& extra, const INSTANCE_FILTER* filter, bool useDefault);

    unsigned int QCount() const { return ItemA.size; }
    Item* operator[](unsigned int index) const { return static_cast<Item**>(ItemA.data)[index]; }

    uint8_t unknown000[0x8];
    BSTArray<Item*, BSTArrayHeapAllocator> ItemA;
};
}
}

// src: PC_PDB_2019 0x1400517b0
bool BGSMod::Template::Items::CreateInstanceDataForObjectAndExtra(TESBoundObject& arObject, ExtraDataList& arExtra, const INSTANCE_FILTER* apInstanceFilter, bool abUseDefault)
{
    AutoMemContext autoMemContext(MC_GAME_MISC, true, __FILE__, __LINE__); // Q14: the memory-context guard, kept for the bytes (the PDB lists no such local); 1049 B with it (exact), 1021 B without it
    bool result = false;

    bool hasExtra = false;
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(arExtra.ExtraRWLock);
        hasExtra = arExtra.ExtraData.HasExtra(0x35);
    }

    if (!hasExtra)
    {
        Items* pItems = FUN_140154b60(&arObject, 0x544a424f);
        if (pItems)
        {
            const unsigned int& uiCount = pItems->QCount(); // the item count, held by reference
            if (uiCount)
            {
                BSScrapArray<unsigned int> validItemsA(uiCount);
                BSScrapArray<unsigned int> defaultItemsA(uiCount);

                for (unsigned int i = 0; i < uiCount; ++i)
                {
                    Item* pItem = (*pItems)[i];
                    if (pItem)
                    {
                        if (pItem->QDefault())
                        {
                            defaultItemsA.Add(i);
                        }
                        else if (!abUseDefault)
                        {
                            bool bPassesFilter = false;
                            if (apInstanceFilter)
                            {
                                bPassesFilter = pItem->PassesFilter(*apInstanceFilter);
                            }
                            else
                            {
                                INSTANCE_FILTER tempfilter;
                                bPassesFilter = pItem->PassesFilter(tempfilter);
                            }

                            if (bPassesFilter)
                            {
                                if (apInstanceFilter)
                                    bPassesFilter = pItem->CheckLevel(static_cast<unsigned char>(apInstanceFilter->uiLevelOverride));
                                if (bPassesFilter)
                                    validItemsA.Add(i);
                            }
                        }
                    }
                }

                unsigned int uiSelectedItem;
                if (abUseDefault)
                {
                    if (defaultItemsA.QEmpty())
                        uiSelectedItem = 0;
                    else
                        uiSelectedItem = defaultItemsA[BSRandom::UnsignedInt(defaultItemsA.QSize())];
                }
                else
                {
                    if (validItemsA.QEmpty())
                    {
                        if (defaultItemsA.QEmpty())
                            uiSelectedItem = 0;
                        else
                            uiSelectedItem = defaultItemsA[BSRandom::UnsignedInt(defaultItemsA.QSize())];
                    }
                    else
                        uiSelectedItem = validItemsA[BSRandom::UnsignedInt(validItemsA.QSize())];
                }

                Item* pSelectedItem = (*pItems)[uiSelectedItem];
                void* pMemory = MemoryManager::Instance().Allocate(sizeof(BGSObjectInstanceExtra), 0, false);
                if (pMemory)
                {
                    BGSObjectInstanceExtra* pExtra = new (pMemory) BGSObjectInstanceExtra(pSelectedItem, &arObject, apInstanceFilter);
                    if (pExtra)
                    {
                        result = true;
                        {
                            BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> writeLock(arExtra.ExtraRWLock);
                            arExtra.ExtraData.AddExtra(pExtra);
                        }
                        arExtra.CreateInstanceData(&arObject, true);
                    }
                }
            }
        }
    }

    return result;
}
}   // namespace f4m_1400517b0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
