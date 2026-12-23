// src/f4staging/f4blk_140c80000_f_f4_mbsscraparray-bstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSTEventSink.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "TESForm.h"
#include <new>

// @f4 0x140c8f7f0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140c8f7f0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// The engine's global deallocation, through its memory manager
// src: PC_PDB_2019 0x140003110 (the parameter apPtr)
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x140c8f7f0 (function name and the local menusToCheck)
// src: PDB 1.10.155 (class, struct, enumeration, enumerator, member, method and template argument names, the layouts of
// the stand-in types and the names of the globals; untouched ranges are gaps named by their offset)

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (enumeration MEM_CONTEXT, the enumerator the code sets)
enum MEM_CONTEXT
{
    MC_AUDIO_SOUND = 0x2f
};

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(DAT_146a8c9c0);
        DAT_146a8c9c0 = memContext;
    }
    void Leave() { DAT_146a8c9c0 = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

// src: PC_PDB_2019 0x141b41d70, 0x141b41e60 (the copy constructor and the destructor); src: PDB 1.10.155 (its member)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString);
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (enumeration BSEventNotifyControl)
enum BSEventNotifyControl
{
    Continue = 0,
    Stop = 1
};

class BGSSoundCategory;

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PDB 1.10.155 (struct template BSTSetKeyValuePolicy: the item, the destructor, QKey and QValue)
template <class TLookup, class TStored>
struct BSTSetKeyValuePolicy
{
    ~BSTSetKeyValuePolicy() {}

    const TLookup& QKey() const { return Item; }
    const TStored& QValue() const { return Item; }

    TLookup Item;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the storage policy base, the link, the destructor, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    ~BSTScatterTableEntry() { pNext = 0; }

    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator: Deallocate)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
    void Deallocate(TEntry* apBlock) const { MemoryManager::Instance().Deallocate(apBlock, false); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup LookupType;
    typedef TStored StoredType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members and the static NoOpFunctor)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::EntryType EntryType;

    // src: PDB 1.10.155 (BSTScatterTableKernel<...>::NoOpFunctor, the static member that does nothing; no map name)
    static void FUN_14054f730(const typename TTraits::LookupType&, const typename TTraits::StoredType&);
    // src: PC_PDB_2019 0x140c9c910 (the instance for BGSSoundCategory*)
    static void NoOpFunctor(const typename TTraits::LookupType&, const typename TTraits::StoredType&);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table, SetAtImpl, ClearImpl and KillTable)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::EntryType EntryType;

protected:
    // src: PC_PDB_2019 0x140551010 (the instance for BSFixedString)
    bool SetAtImpl(const typename TTraits::LookupType& aKey, const typename TTraits::StoredType& aValue);

    void ClearImpl(bool abFreeMemory) { KillTable(BSTScatterTableKernel<TTraits>::NoOpFunctor, abFreeMemory); }

private:
    // src: PC_PDB_2019 0x140541080 (the instance for BSFixedString)
    template <class TFunctor>
    void KillTable(TFunctor& aFunctor, bool abFreeMemory)
    {
        EntryType* pEntry = pTable;
        if (pEntry)
        {
            unsigned int uiCount = this->uiSize;
            while (uiCount--)
            {
                if (pEntry->pNext)
                {
                    aFunctor(pEntry->QKey(), pEntry->QValue());
                    pEntry->~EntryType();
                }
                ++pEntry;
            }
            if (abFreeMemory)
            {
                this->Deallocate(pTable);
                this->uiSize = 0;
                pTable = 0;
            }
        }
        else
        {
            this->uiSize = 0;
        }
        this->uiFree = this->uiSize;
        this->uiLastFree = this->uiSize;
    }

public:
    EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: the base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy,
          template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>,
                                                                             TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTSetTraits; the typedef name is ours)
template <class TLookup, template <class> class THashPolicy, template <class> class TAllocator>
struct BSTSetTraits
{
    typedef BSTScatterTable<TLookup, TLookup, BSTSetKeyValuePolicy, THashPolicy, TAllocator, 8> TableType;
};

// src: PDB 1.10.155 (class template BSTSetBase: the bases, GetIsElement, AddElement and Clear)
template <class TTraits>
class BSTSetBase : public TTraits, protected TTraits::TableType
{
public:
    typedef typename TTraits::TableType::LookupType LookupType;

    // src: PC_PDB_2019 0x140bc0830 (the instance for BSFixedString)
    bool GetIsElement(const LookupType& arElem) const;

    bool AddElement(const LookupType& arElem) { return this->SetAtImpl(arElem, arElem); }

    void Clear(bool abFreeMemory) { this->ClearImpl(abFreeMemory); }
};

// src: PDB 1.10.155 (class template BSTSet: the base)
template <class TLookup, template <class> class THashPolicy>
class BSTSet : public BSTSetBase<BSTSetTraits<TLookup, THashPolicy, BSTScatterTableHeapAllocator> >
{
};

// The string sets' instance of the kernel's NoOpFunctor has no shared-map name, so this instance's ClearImpl
// names its placeholder (src: PDB 1.10.155 for ClearImpl and NoOpFunctor).
template <>
inline void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, BSTSetKeyValuePolicy,
                                                      BSTScatterTableDefaultHashPolicy<BSFixedString>,
                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, BSTSetKeyValuePolicy> >,
                                                      8> >::ClearImpl(bool abFreeMemory)
{
    KillTable(BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, BSTSetKeyValuePolicy,
                                                          BSTScatterTableDefaultHashPolicy<BSFixedString>,
                                                          BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, BSTSetKeyValuePolicy> >,
                                                          8> >::FUN_14054f730,
              abFreeMemory);
}

// src: PDB 1.10.155 (class template BSTArrayConstIterator: the member, the protected constructor the array uses, the
// destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class template BSTArrayIterator: the base, the protected constructor the array uses, the
// destructor, the dereference and the increment)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

protected:
    BSTArrayIterator(T* apItem) : BSTArrayConstIterator<T>(apItem) {}

public:
    ~BSTArrayIterator() {}

    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
};

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: the constructor, the destructor, begin,
// end, operator[], AddUninitialized, Add and Clear)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    unsigned int Add(const T& arItem)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff) new (&(*this)[uiIndex]) T(arItem);
        return uiIndex;
    }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }
};

// BSScrapArrayAllocator is the shared header's scrap-heap allocator (BSScrapArray.h).

// src: PDB 1.10.155 (class template BSScrapArray: the base)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
};

// src: PDB 1.10.155 (members, the constructor)
class MenuModeCounterChangedEvent
{
public:
    MenuModeCounterChangedEvent(const BSFixedString& arMenuName, bool abIncrementing) : MenuName(arMenuName), Incrementing(abIncrementing) {}

    BSFixedString MenuName;
    bool Incrementing;
};

struct MenuOpenCloseEvent;
struct MenuModeChangeEvent;
struct TutorialEvent;
struct BGSHotloadCompletedEvent;

// src: PDB 1.10.155 (class template BSTEventSource: the lock, the sink arrays and RegisterSink)
template <class TEvent>
class BSTEventSource
{
public:
    // src: PC_PDB_2019 0x140c9d640 (the instance for MenuModeCounterChangedEvent)
    void RegisterSink(BSTEventSink<TEvent>* apSink);

    BSSpinLock mLock;
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pSinksA;
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pPendingRegistersA;
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pPendingUnregistersA;
    unsigned char cNotifying;
};

// src: PDB 1.10.155 (struct template BSTSingletonSDMOpStaticBuffer)
template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

// src: PDB 1.10.155 (struct template BSTSDMTraits; the typedef name is ours)
template <class T, class TOperations>
struct BSTSDMTraits
{
    typedef TOperations OperationsType;
};

// src: PDB 1.10.155 (struct template BSTSingletonSDMBase: its traits base and its private storage-operations base)
template <class TTraits>
struct BSTSingletonSDMBase : public TTraits, private TTraits::OperationsType
{
};

// src: PDB 1.10.155 (struct template BSTSingletonSDM: the singleton base)
template <class T, template <class> class TOperations>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, TOperations<T> > >
{
};

class InputEvent;

// src: PDB 1.10.155 (the input receiver: its base, its member and its virtual function)
class BSInputEventReceiver
{
public:
    virtual void PerformInputProcessing(const InputEvent* apEvent) = 0;

    unsigned int uiCurrInputTimeCount;
};

// src: PC_PDB_2019 0x142042160 (GetMenuOpen); src: PDB 1.10.155 (bases; the size, 0x250)
class UI : public BSInputEventReceiver,
           public BSTSingletonSDM<UI, BSTSingletonSDMOpStaticBuffer>,
           public BSTEventSource<MenuOpenCloseEvent>,
           public BSTEventSource<MenuModeChangeEvent>,
           public BSTEventSource<MenuModeCounterChangedEvent>,
           public BSTEventSource<TutorialEvent>
{
public:
    bool GetMenuOpen(const BSFixedString& arMenuName);

    uint8_t unknown178[0xd8];
};

class TESObjectList;

// src: PDB 1.10.155 (bases, members; the form arrays)
class TESDataHandler : public BSTEventSource<BGSHotloadCompletedEvent>,
                       public BSTSingletonSDM<TESDataHandler, BSTSingletonSDMOpStaticBuffer>
{
public:
    // src: PDB 1.10.155 (member template)
    template <class TFunctor>
    void ForEachFormOfType(ENUM_FORM_ID aeType, TFunctor& arFunc);

    TESObjectList* pObjectList;
    BSTArray<TESForm*, BSTArrayHeapAllocator> pFormArrayA[159];
};

namespace SettingHandlerMap
{
    // src: PC_PDB_2019 0x141c91bd0
    void InstallSettingHandler(Setting* apSetting, void (*apHandler)(const Setting& arSetting));
}

namespace InterfaceStrings
{
    // src: PC_PDB_2019 0x14204aad0, 0x14204ab30, 0x14204bc10, 0x14204a830, 0x14204a890, 0x14204ab90, 0x14204b130,
    // 0x14204b670, 0x14204b7f0, 0x14204c2d0, 0x14204c3f0, 0x14204c570, 0x14204c7b0, 0x14204b1f0, 0x14204b970,
    // 0x14204bd90, 0x14204acb0, 0x14204ba90 (the menu name getters)
    const BSFixedString& QConsole();
    const BSFixedString& QConsoleNativeUIMenu();
    const BSFixedString& QPauseMenu();
    const BSFixedString& QBarterMenu();
    const BSFixedString& QBookMenu();
    const BSFixedString& QContainerMenu();
    const BSFixedString& QExamineMenu();
    const BSFixedString& QLevelUpMenu();
    const BSFixedString& QLockpickingMenu();
    const BSFixedString& QSleepWaitMenu();
    const BSFixedString& QSPECIALMenu();
    const BSFixedString& QTerminalMenu();
    const BSFixedString& QTutorialMenu();
    const BSFixedString& QFaderMenu();
    const BSFixedString& QMainMenu();
    const BSFixedString& QPipboyOpeningSequenceMenu();
    const BSFixedString& QCreationClubMenu();
    const BSFixedString& QMessageBoxMenu();
}

// Globals with no shared-map names, each read through its placeholder (src: PDB 1.10.155 for their names and types).
extern BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> DAT_143787eb0;  // MenuModeHandler::PausesRadio
extern BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> DAT_143787ee0;  // MenuModeHandler::PlayerIgnoresMenu
extern BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> DAT_143787f10;  // MenuModeHandler::AudioIgnoresMenu
extern BSTSet<BGSSoundCategory*, BSTScatterTableDefaultHashPolicy> DAT_143787f40;  // MenuModeHandler::PausableUICats
extern SettingT<INISettingCollection> DAT_143787df8;  // fMenuModeFadeOutTime
extern SettingT<INISettingCollection> DAT_143787e10;  // fMenuModeFadeInTime
extern TESDataHandler* DAT_1458cf080;  // TESDataHandler's pinstanceS (src: PDB 1.10.155)
extern UI* DAT_1458d0898;              // UI's pinstanceS (src: PDB 1.10.155)


// The lambda of this function, written out as the closure the compiler generates (its constructor and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda of InitSDM)
struct SoundCategoryFormVisit
{
    SoundCategoryFormVisit() {}
    BSContainer::ForEachResult FUN_140c8fd80(TESForm* apForm) const;
};

// src: PDB 1.10.155 (TESDataHandler::ForEachFormOfType, the instance for this function's lambda; the game inlines it)
template <>
inline void TESDataHandler::ForEachFormOfType<SoundCategoryFormVisit>(ENUM_FORM_ID aeType, SoundCategoryFormVisit& arFunc)
{
    for (TESForm* pForm : pFormArrayA[aeType])
    {
        if (pForm && arFunc.FUN_140c8fd80(pForm) == BSContainer::Stop)
            break;
    }
}

namespace
{
    namespace MenuModeHandler
    {
        // HandleMenuFadeOutIniChange (src: PDB 1.10.155): the shared map has no name at this address.
        void FUN_140c8f7b0(const Setting& arSetting);
        // HandleMenuFadeInIniChange (src: PDB 1.10.155): the shared map has no name at this address.
        void FUN_140c8f7d0(const Setting& arSetting);

        // src: PDB 1.10.155 (base; the size, 0x8)
        class MenuModeCounterListener : public BSTEventSink<MenuModeCounterChangedEvent>
        {
        public:
            virtual BSEventNotifyControl ProcessEvent(const MenuModeCounterChangedEvent& aEvt,
                                                      BSTEventSource<MenuModeCounterChangedEvent>* __formal);
        };

        extern MenuModeCounterListener DAT_143787ea8;  // MenuModeHandler::MenuListener

        // src: PC_PDB_2019 0x140c8f7f0
        void InitSDM()
        {
            AutoMemContext memContext(MC_AUDIO_SOUND, false, __FILE__, __LINE__);

            DAT_143787eb0.Clear(false);
            DAT_143787eb0.AddElement(InterfaceStrings::QConsole());
            DAT_143787eb0.AddElement(InterfaceStrings::QConsoleNativeUIMenu());
            DAT_143787eb0.AddElement(InterfaceStrings::QPauseMenu());

            DAT_143787ee0.Clear(false);
            DAT_143787ee0.AddElement(InterfaceStrings::QBarterMenu());
            DAT_143787ee0.AddElement(InterfaceStrings::QBookMenu());
            DAT_143787ee0.AddElement(InterfaceStrings::QContainerMenu());
            DAT_143787ee0.AddElement(InterfaceStrings::QExamineMenu());
            DAT_143787ee0.AddElement(InterfaceStrings::QLevelUpMenu());
            DAT_143787ee0.AddElement(InterfaceStrings::QLockpickingMenu());
            DAT_143787ee0.AddElement(InterfaceStrings::QSleepWaitMenu());
            DAT_143787ee0.AddElement(InterfaceStrings::QSPECIALMenu());
            DAT_143787ee0.AddElement(InterfaceStrings::QTerminalMenu());
            DAT_143787ee0.AddElement(InterfaceStrings::QTutorialMenu());

            DAT_143787f10.Clear(false);
            DAT_143787f10.AddElement(InterfaceStrings::QFaderMenu());
            DAT_143787f10.AddElement(InterfaceStrings::QMainMenu());
            DAT_143787f10.AddElement(InterfaceStrings::QPipboyOpeningSequenceMenu());
            DAT_143787f10.AddElement(InterfaceStrings::QCreationClubMenu());

            SettingHandlerMap::InstallSettingHandler(&DAT_143787df8, &FUN_140c8f7b0);
            SettingHandlerMap::InstallSettingHandler(&DAT_143787e10, &FUN_140c8f7d0);

            DAT_143787f40.Clear(false);

            DAT_1458cf080->ForEachFormOfType(static_cast<ENUM_FORM_ID>(134), SoundCategoryFormVisit());  // SNCT_ID

            BSScrapArray<BSFixedString> menusToCheck;
            menusToCheck.Add(InterfaceStrings::QConsole());
            menusToCheck.Add(InterfaceStrings::QConsoleNativeUIMenu());
            menusToCheck.Add(InterfaceStrings::QMessageBoxMenu());

            for (BSFixedString& menuName : menusToCheck)
            {
                if (DAT_1458d0898->GetMenuOpen(menuName))
                {
                    MenuModeCounterChangedEvent event(menuName, true);
                    DAT_143787ea8.ProcessEvent(event, 0);
                }
            }

            DAT_1458d0898->BSTEventSource<MenuModeCounterChangedEvent>::RegisterSink(&DAT_143787ea8);
        }
    }
}
}   // namespace f4m_140c8f7f0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
