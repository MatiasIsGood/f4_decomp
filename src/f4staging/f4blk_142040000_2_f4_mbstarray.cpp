// src/f4staging/f4blk_142040000_2_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>

// @f4 0x142042430
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_142042430 {
#define BSTARRAY_SPECIAL_MEMBERS

// ---- strings, locks
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& aOther);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& aOther);
    bool operator==(const BSFixedString& aOther) const { return pData == aOther.pData; }
    const char* pData;
};
namespace BSCRC32 { void GenerateCRC(unsigned& aiCRC, unsigned __int64 aiValue, unsigned aiSeed); }
namespace InterfaceStrings { const BSFixedString& QTopMenu(); }
class BSReadWriteLock
{
public:
    void LockForRead();
    void LockForWrite();
    void UnlockRead();
    void UnlockWrite();
    unsigned uiWriterThread;
    unsigned uiLock;
};
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& aLock) : pLock(&aLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }
private:
    BSReadWriteLock* pLock;
};
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock& aLock) : pLock(&aLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }
private:
    BSReadWriteLock* pLock;
};
extern BSReadWriteLock DAT_1465774b0;     // the menu stack's lock
extern BSReadWriteLock DAT_1465774b8;     // the menu map's lock
extern BSSpinLock DAT_1465774c0;          // held while a menu changes its movie
extern __declspec(thread) unsigned DAT_146a8c9c0;

// Tags the allocations of one scope with a memory context.
class MemoryContextScope
{
public:
    explicit MemoryContextScope(unsigned auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
private:
    unsigned uiPrevious;
};

// ---- menus
namespace Scaleform
{
class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();
    void AddRef();
    void Release();
    long iRefCount;
};
template <class T> class Ptr
{
public:
    Ptr() : pObject(nullptr) {}
    Ptr(const Ptr& aOther) : pObject(aOther.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    Ptr& operator=(const Ptr& aOther)
    {
        if (aOther.pObject)
            aOther.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = aOther.pObject;
        return *this;
    }
    // Takes over an object that already counts this reference.
    void Take(T* apObject)
    {
        if (pObject)
            pObject->Release();
        pObject = apObject;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    T* pObject;
};
}
enum UI_MESSAGE_TYPE { UIM_UPDATE = 0, UIM_SHOW = 1, UIM_RESHOW = 2, UIM_HIDE = 3, UIM_FORCE_HIDE = 4, UIM_SCALEFORM_EVENT = 7, UIM_USER_EVENT = 11 };
enum UI_MESSAGE_RESULTS { UIR_PASS_ON = 2, UIR_HANDLED = 0, UIR_IGNORE = 1 };
enum UI_DEPTH_PRIORITY {};
namespace UserEvents { enum INPUT_CONTEXT_ID { CONTEXT_NONE = 0x22 }; }
class ControlMap
{
public:
    void PushInputContext(UserEvents::INPUT_CONTEXT_ID aeContext);
    bool PopInputContext(UserEvents::INPUT_CONTEXT_ID aeContext);
};
class UIMessage
{
public:
    UIMessage(const BSFixedString& aMenu, UI_MESSAGE_TYPE aeType);
    virtual ~UIMessage();
    void SetMenuAndType(const BSFixedString& aMenu, UI_MESSAGE_TYPE aeType);
    const BSFixedString& QMenu() const { return Menu; }
    UI_MESSAGE_TYPE QType() const { return eType; }
    BSFixedString Menu;
    UI_MESSAGE_TYPE eType;
};
struct MenuFlags
{
    bool IsSet(unsigned auiFlag) const { return (uiFlags & auiFlag) > 0; }
    unsigned uiFlags;
};
class IMenu : public Scaleform::RefCountVImpl
{
public:
    virtual ~IMenu();
    virtual void Unknown1();
    virtual void Unknown2();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    virtual void Unknown4();
    virtual void Unknown5();
    virtual void Unknown6();
    virtual void Unknown7();
    virtual void Unknown8();
    virtual void Unknown9();
    virtual void UnknownA();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    void SetCaptureThreadID();
    unsigned char unknown010[0x40];
    BSFixedString MenuName;
    MenuFlags Flags;
    unsigned unknown05C;
    unsigned unknown060;
    unsigned char cDepth;
    unsigned char unknown065[3];
    UserEvents::INPUT_CONTEXT_ID eInputContext;
};
struct UIMenuEntry
{
    UIMenuEntry() : pCreate(nullptr), pStaticUpdate(nullptr) {}
    Scaleform::Ptr<IMenu> spMenu;
    IMenu* (*pCreate)(const UIMessage& arMessage);
    void (*pStaticUpdate)();
};

// ---- arrays
class IteratorBase { public: ~IteratorBase() {} };
template <class T> class BSTArrayIterator : public IteratorBase
{
public:
    BSTArrayIterator() {}
    BSTArrayIterator(T* apItem) : pItem(apItem) {}
    BSTArrayIterator(const BSTArrayIterator& aOther) : pItem(aOther.pItem) {}
    ~BSTArrayIterator() {}
    T& operator*() const { return *pItem; }
    T* operator->() const { return pItem; }
    BSTArrayIterator& operator++() { ++pItem; return *this; }
    BSTArrayIterator& operator--() { --pItem; return *this; }
    bool operator!=(const BSTArrayIterator& aOther) const { return pItem != aOther.pItem; }
    T* pItem;
};
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    T* QItems() { return static_cast<T*>(this->data); }
    const T* QItems() const { return static_cast<const T*>(this->data); }
    bool empty() const { return size == 0; }
    iterator begin() { return iterator(size == 0 ? nullptr : QItems()); }
    iterator end() { return iterator(size == 0 ? nullptr : QItems() + size); }
    iterator rbegin() { return iterator(size == 0 ? nullptr : QItems() + (size - 1)); }
    iterator rend() { return iterator(size == 0 ? nullptr : QItems() - 1); }
    unsigned Add(const T& aItem);
    void Remove(unsigned auiIndex, unsigned auiCount);
    void RemoveFast(unsigned auiIndex, unsigned auiCount);
    int Find(const T& aItem) const
    {
        int iindex = -1;
        for (unsigned i = 0; i < size && iindex == -1; ++i)
            if (QItems()[i] == aItem)
                iindex = i;
        return iindex;
    }
};
namespace std
{
template <class T> struct default_delete { void operator()(T* ap) const { delete ap; } };
template <class T, class D = default_delete<T> > class unique_ptr
{
public:
    ~unique_ptr()
    {
        if (pObject)
            D()(pObject);
    }
    T& operator*() const { return *pObject; }
    T* get() const { return pObject; }
    T* pObject;
};
}
// The block of a small array: its first items are inside the array itself.
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();
};
template <int SIZE> class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    struct Header
    {
        Header() : uiCapacity(0) {}
        unsigned uiCapacity : 31;
        unsigned bLocal : 1;
    };
    BSTSmallArrayHeapAllocator() { Block.bLocal = 1; }
    void* QBuffer() { return Block.bLocal ? static_cast<void*>(cBuffer) : pHeap; }
    Header Block;
    union
    {
        void* pHeap;
        unsigned char cBuffer[SIZE];
    };
};
template <class T, int COUNT> class BSTSmallArray : public BSTSmallArrayHeapAllocator<COUNT * sizeof(T)>, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    ~BSTSmallArray()
    {
        if (this->Block.bLocal || this->pHeap) {
            DestroyItems();
            this->Deallocate();
            size = 0;
        }
    }
    T* QItems() { return static_cast<T*>(this->QBuffer()); }
    bool empty() const { return size == 0; }
    iterator begin() { return iterator(size == 0 ? nullptr : QItems()); }
    iterator end() { return iterator(size == 0 ? nullptr : QItems() + size); }
    void DestroyItems()
    {
        T* const items = QItems();
        const unsigned uicount = size;
        for (unsigned i = 0; i < uicount; ++i)
            items[i].~T();
    }
    void Clear()
    {
        if (this->Block.bLocal || this->pHeap) {
            DestroyItems();
            size = 0;
        }
    }
};
typedef BSTSmallArray<std::unique_ptr<UIMessage>, 64> MessageArray;
class UIMessageQueue { public: void CopyOutCurrentMessages(MessageArray& arMessages); };

// ---- the menu map
struct NoOpPrevious {};
struct MenuTableEntry
{
    BSFixedString Key;
    UIMenuEntry Value;
    MenuTableEntry* pNext;
};
class MenuTable
{
public:
    class iterator
    {
    public:
        iterator() : pEntry(nullptr), pLast(nullptr) {}
        bool IsEmpty() const { return pEntry < pLast && !pEntry->pNext; }
        void Skip()
        {
            for (;;) {
                if (!IsEmpty())
                    return;
                ++pEntry;
            }
        }
        iterator& operator++()
        {
            do
                ++pEntry;
            while (pEntry < pLast && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const iterator& aOther) const { return pEntry != aOther.pEntry; }
        MenuTableEntry* pEntry;
        MenuTableEntry* pLast;
    };
    iterator begin()
    {
        iterator result;
        if (pEntries) {
            result.pEntry = pEntries;
            result.pLast = pEntries + uiCapacity;
            result.Skip();
        }
        return result;
    }
    iterator end()
    {
        iterator result;
        if (pEntries)
            result.pEntry = result.pLast = pEntries + uiCapacity;
        return result;
    }
    static unsigned Hash(const BSFixedString& aKey)
    {
        unsigned ihash;
        BSCRC32::GenerateCRC(ihash, reinterpret_cast<unsigned __int64>(aKey.pData), 0);
        return ihash;
    }
    MenuTableEntry* Find(const BSFixedString& aKey)
    {
        const unsigned ihash = Hash(aKey);
        MenuTableEntry* presult = nullptr;
        if (pEntries) {
            MenuTableEntry* pentry = &pEntries[ihash & (uiCapacity - 1)];
            if (pentry && pentry->pNext) {
                do {
                    if (pentry->Key == aKey) {
                        presult = pentry;
                        break;
                    }
                    pentry = pentry->pNext;
                } while (pentry && pentry != pSentinel);
            }
        }
        return presult;
    }
    bool FUN_142046a80(MenuTableEntry* apEntries, unsigned aiHash, const BSFixedString& aKey, const UIMenuEntry& aValue, NoOpPrevious& aPrevious);
    void FUN_142049dd0();
    void SetAt(const BSFixedString& aKey, const UIMenuEntry& aValue)
    {
        NoOpPrevious previous;
        const unsigned ihash = Hash(aKey);
        for (;;) {
            MenuTableEntry* const pentries = pEntries;
            if (FUN_142046a80(pentries, ihash, aKey, aValue, previous))
                break;
            FUN_142049dd0();
        }
    }
    unsigned unknown000;
    unsigned uiCapacity;
    unsigned uiFree;
    unsigned uiLastFree;
    MenuTableEntry* pSentinel;
    void* unknown018;
    MenuTableEntry* pEntries;
};

// ---- events
class MenuOpenCloseEvent
{
public:
    MenuOpenCloseEvent(const BSFixedString& aMenu, bool abOpening) : Menu(aMenu), bOpening(abOpening) {}
    BSFixedString Menu;
    bool bOpening;
};
class MenuModeChangeEvent
{
public:
    MenuModeChangeEvent(const BSFixedString& aMenu, bool abEntering) : Menu(aMenu), bEntering(abEntering) {}
    BSFixedString Menu;
    bool bEntering;
};
class MenuModeCounterChangedEvent
{
public:
    MenuModeCounterChangedEvent(const BSFixedString& aMenu, bool abIncremented) : Menu(aMenu), bIncremented(abIncremented) {}
    BSFixedString Menu;
    bool bIncremented;
};
struct BlurEvent { unsigned uiState; };
template <class T> class BSTEventSource
{
public:
    void Notify(const T& aEvent);
    unsigned char unknown000[0x58];
};
class BSTGlobalEvent
{
public:
    template <class T> class EventSource
    {
    public:
        EventSource(void* apOwner);
        unsigned char unknown000[0x10];
        BSTEventSource<T> Source;
    };
    unsigned char unknown000[0x10];
    unsigned char Sources[1];
};
extern BSTGlobalEvent::EventSource<BlurEvent>* DAT_145adc510;
extern unsigned char DAT_145adc520[];
extern BSTGlobalEvent* DAT_1458cec18;
class BSSystemUtility
{
public:
    static BSSystemUtility& QInstance();
    void RequireMinimumProcessorResources(bool abRequire);
};
class BSGFxEventBuffer { public: void ClearEventBuffers(); };
extern UIMessageQueue* DAT_1458d0ac8;
extern ControlMap* DAT_1459da210;
extern BSGFxEventBuffer* DAT_145aa46f8;
inline BSTGlobalEvent::EventSource<BlurEvent>* QBlurSource()
{
    if (!DAT_145adc510)
        DAT_145adc510 = new (DAT_145adc520) BSTGlobalEvent::EventSource<BlurEvent>(DAT_1458cec18->Sources);
    return DAT_145adc510;
}
inline void NotifyBlur(unsigned auiState)
{
    BlurEvent event = { auiState };
    QBlurSource()->Source.Notify(event);
}

// ---- the user interface
typedef BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator> MenuArray;
typedef BSTArrayIterator<Scaleform::Ptr<IMenu> > MenuIterator;
void FUN_142045180(MenuArray& arMenus);
struct AtomicCount
{
    void operator++() { _InterlockedIncrement(reinterpret_cast<long*>(&uiValue)); }
    void operator--() { _InterlockedDecrement(reinterpret_cast<long*>(&uiValue)); }
    unsigned uiValue;
};
class UI
{
public:
    void ProcessMessages();
    // The top menu below a depth.
    void GetTopMenu(Scaleform::Ptr<IMenu>& arMenu, UI_DEPTH_PRIORITY aeBelow)
    {
        BSAutoReadLock lock(DAT_1465774b0);
        arMenu.Take(nullptr);
        for (MenuIterator it = MenuStack.rbegin(); !arMenu && it != MenuStack.rend(); --it) {
            if ((*it)->cDepth < aeBelow)
                arMenu = *it;
        }
    }
    void BeginMenuStateChange();
    void EndMenuStateChange() { DAT_1465774c0.Unlock(); }
    void RefreshCursor();
protected:
    void AddToMenuStack(UIMenuEntry& arEntry);
    void OnMenuStackChanged();
    void RemoveMenuEntry(const BSFixedString& aMenu);
    bool GetMenuOpen(IMenu* apMenu, MenuIterator& arWhere);
    __forceinline bool FindOpenMenu(IMenu* apMenu, MenuIterator& arWhere)
    {
        BSAutoReadLock lock(DAT_1465774b0);
        bool bfound = false;
        for (MenuIterator it = MenuStack.begin(); !bfound && !MenuStack.empty() && it != MenuStack.end(); ++it) {
            if (*it == apMenu) {
                arWhere = it;
                bfound = true;
            }
        }
        return bfound;
    }
    __forceinline bool IsMenuOpen(IMenu* apMenu)
    {
        BSAutoReadLock lock(DAT_1465774b0);
        bool bfound = false;
        for (MenuIterator it = MenuStack.begin(); !bfound && !MenuStack.empty() && it != MenuStack.end(); ++it) {
            if (*it == apMenu)
                bfound = true;
        }
        return bfound;
    }
    __forceinline void GetMenu(const BSFixedString& aMenu, Scaleform::Ptr<IMenu>& arMenu)
    {
        UIMenuEntry entry;
        BSAutoReadLock lock(DAT_1465774b8);
        if (MenuTableEntry* const pentry = MenuMap.Find(aMenu))
            entry = pentry->Value;
        arMenu = entry.spMenu;
    }
    __forceinline bool RemoveFromMenuStack(Scaleform::Ptr<IMenu> aspMenu)
    {
        MenuIterator where;
        const bool bopen = GetMenuOpen(aspMenu, where);
        if (bopen) {
            {
                BSAutoWriteLock lock(DAT_1465774b0);
                MenuStack.Remove(static_cast<unsigned>(where.pItem - MenuStack.QItems()), 1);
            }
            aspMenu->OnRemovedFromMenuStack();
            OnMenuStackChanged();
        }
        return bopen;
    }
    __forceinline void NotifyMenuMode(const BSFixedString& aMenu, unsigned auiOldMode)
    {
        bool bentering;
        if (auiOldMode == 0) {
            if (uiMenuMode == 0)
                return;
            bentering = true;
        } else {
            if (uiMenuMode != 0)
                return;
            bentering = false;
        }
        MenuModeChangeEvent newMenuModeEvent(aMenu, bentering);
        ModeChangeSource.Notify(newMenuModeEvent);
    }
    unsigned char unknown000[0x18];
    BSTEventSource<MenuOpenCloseEvent> OpenCloseSource;
    BSTEventSource<MenuModeChangeEvent> ModeChangeSource;
    BSTEventSource<MenuModeCounterChangedEvent> ModeCounterSource;
    unsigned char unknown120[0x58];
    BSTArray<BSFixedString, BSTArrayHeapAllocator> ReleasedMoviesA;
    MenuArray MenuStack;
    unsigned __int64 unknown1A8;
    MenuTable MenuMap;
    BSSpinLock ProcessMessagesLock;
    unsigned uiMenuMode;
    AtomicCount uiItemMenuMode;
    AtomicCount PauseMenuDisableCt;
    unsigned uiFreezeFrameMenuBG;
    unsigned uiFreezeFramePause;
    unsigned uiSavingDisabled;
    unsigned uiDisablesCompanion;
    unsigned uiLargeCacheRenderModeCount;
    unsigned MovementToDirectionalCount;
    unsigned char unknown204[0x44];
    bool bMenuSystemVisible;
    bool bClosingAllMenus;
};

// Works through the queued messages (at most 16 rounds, because menus queue new ones): shows and hides menus and hands
// the other messages down the menu stack; then updates the menus on top.
void UI::ProcessMessages() // src: PC_PDB_2019 0x142042430
{
    MemoryContextScope context(0x42);
    {
        BSAutoWriteLock lock(DAT_1465774b0);
        FUN_142045180(MenuStack);
    }
    BSAutoLock<BSSpinLock> processLock(ProcessMessagesLock);
    {
        BSAutoReadLock lock(DAT_1465774b8);
        for (MenuTable::iterator it = MenuMap.begin(), last = MenuMap.end(); it != last; ++it) {
            if (it.pEntry->Value.pStaticUpdate)
                it.pEntry->Value.pStaticUpdate();
        }
    }
    MessageArray messagesA;
    DAT_1458d0ac8->CopyOutCurrentMessages(messagesA);
    for (unsigned uiround = 0; !messagesA.empty() && uiround < 16; ++uiround) {
        for (MessageArray::iterator iter = messagesA.begin(), last = messagesA.end(); iter != last; ++iter) {
            UIMessage& message = **iter;
            const unsigned uioldMenuMode = uiMenuMode;
            Scaleform::Ptr<IMenu> spcurrMenu;
            if (message.QMenu() == InterfaceStrings::QTopMenu())
                GetTopMenu(spcurrMenu, static_cast<UI_DEPTH_PRIORITY>(0x15));
            else
                GetMenu(message.QMenu(), spcurrMenu);
            if (!spcurrMenu && message.QType() != UIM_SHOW)
                continue;
            switch (message.QType()) {
            case UIM_SHOW: {
                UIMenuEntry menuEntry;
                {
                    BSAutoReadLock lock(DAT_1465774b8);
                    if (MenuTableEntry* const pentry = MenuMap.Find(message.QMenu()))
                        menuEntry = pentry->Value;
                }
                if (!menuEntry.spMenu) {
                    if (menuEntry.pCreate) {
                        BeginMenuStateChange();
                        menuEntry.spMenu.Take(menuEntry.pCreate(message));
                        menuEntry.spMenu->MenuName = message.QMenu();
                        EndMenuStateChange();
                        BSAutoWriteLock lock(DAT_1465774b8);
                        MenuMap.SetAt(message.QMenu(), menuEntry);
                    }
                } else {
                    menuEntry.spMenu->SetCaptureThreadID();
                }
                const bool bopen = IsMenuOpen(menuEntry.spMenu);
                if (menuEntry.spMenu) {
                    if (!bopen) {
                        BeginMenuStateChange();
                        const UI_MESSAGE_RESULTS eresult = menuEntry.spMenu->ProcessMessage(message);
                        EndMenuStateChange();
                        if (eresult != UIR_IGNORE) {
                            AddToMenuStack(menuEntry);
                            if (menuEntry.spMenu->Flags.IsSet(1)) {
                                ++uiMenuMode;
                                MenuModeCounterChangedEvent event(message.QMenu(), true);
                                ModeCounterSource.Notify(event);
                            }
                            if (menuEntry.spMenu->Flags.IsSet(0x20000))
                                BSSystemUtility::QInstance().RequireMinimumProcessorResources(true);
                            if (menuEntry.spMenu->Flags.IsSet(0x4000000))
                                ++uiLargeCacheRenderModeCount;
                            if (menuEntry.spMenu->Flags.IsSet(0x2000))
                                ++uiItemMenuMode;
                            if (menuEntry.spMenu->Flags.IsSet(0x80))
                                ++PauseMenuDisableCt;
                            if (menuEntry.spMenu->Flags.IsSet(0x20))
                                ++uiFreezeFrameMenuBG;
                            if (menuEntry.spMenu->Flags.IsSet(0x400000))
                                NotifyBlur(0);
                            if (!menuEntry.spMenu->Flags.IsSet(0x800))
                                ++uiSavingDisabled;
                            if (menuEntry.spMenu->Flags.IsSet(0x1000000))
                                ++uiFreezeFramePause;
                            if (!menuEntry.spMenu->Flags.IsSet(0x800000))
                                ++uiDisablesCompanion;
                            if (menuEntry.spMenu->Flags.IsSet(0x8000000))
                                ++MovementToDirectionalCount;
                            if (menuEntry.spMenu->Flags.IsSet(8)) {
                                DAT_1459da210->PushInputContext(static_cast<UserEvents::INPUT_CONTEXT_ID>(1));
                                DAT_1459da210->PushInputContext(static_cast<UserEvents::INPUT_CONTEXT_ID>(2));
                            }
                            if (menuEntry.spMenu->eInputContext != UserEvents::CONTEXT_NONE)
                                DAT_1459da210->PushInputContext(menuEntry.spMenu->eInputContext);
                            RefreshCursor();
                            MenuOpenCloseEvent newOpenCloseEvent(message.QMenu(), true);
                            OpenCloseSource.Notify(newOpenCloseEvent);
                            NotifyMenuMode(message.QMenu(), uioldMenuMode);
                            const int iindex = ReleasedMoviesA.Find(message.QMenu());
                            if (iindex != -1)
                                ReleasedMoviesA.RemoveFast(iindex, 1);
                        } else if (!menuEntry.spMenu->Flags.IsSet(2)) {
                            RemoveMenuEntry(message.QMenu());
                            menuEntry.spMenu.Take(nullptr);
                            spcurrMenu.Take(nullptr);
                        }
                    } else {
                        message.SetMenuAndType(message.QMenu(), UIM_RESHOW);
                        BeginMenuStateChange();
                        menuEntry.spMenu->ProcessMessage(message);
                        EndMenuStateChange();
                    }
                }
                break;
            }
            case UIM_HIDE:
            case UIM_FORCE_HIDE: {
                BeginMenuStateChange();
                const UI_MESSAGE_RESULTS eresult = spcurrMenu->ProcessMessage(message);
                EndMenuStateChange();
                if (eresult != UIR_IGNORE) {
                    const bool bremoved = RemoveFromMenuStack(spcurrMenu);
                    if (bremoved) {
                        const MenuFlags& flags = spcurrMenu->Flags;
                        if (flags.IsSet(1)) {
                            --uiMenuMode;
                            MenuModeCounterChangedEvent event(message.QMenu(), false);
                            ModeCounterSource.Notify(event);
                        }
                        if (flags.IsSet(0x20000))
                            BSSystemUtility::QInstance().RequireMinimumProcessorResources(false);
                        if (flags.IsSet(0x2000))
                            --uiItemMenuMode;
                        if (flags.IsSet(0x80) && PauseMenuDisableCt.uiValue > 0)
                            --PauseMenuDisableCt;
                        if (flags.IsSet(0x20))
                            --uiFreezeFrameMenuBG;
                        if (flags.IsSet(0x400000))
                            NotifyBlur(1);
                        if (flags.IsSet(0x4000000) && uiLargeCacheRenderModeCount)
                            --uiLargeCacheRenderModeCount;
                        if (!flags.IsSet(0x800))
                            --uiSavingDisabled;
                        if (flags.IsSet(0x1000000))
                            --uiFreezeFramePause;
                        if (!flags.IsSet(0x800000))
                            --uiDisablesCompanion;
                        if (flags.IsSet(0x8000000) && MovementToDirectionalCount)
                            --MovementToDirectionalCount;
                        if (spcurrMenu->eInputContext != UserEvents::CONTEXT_NONE)
                            DAT_1459da210->PopInputContext(spcurrMenu->eInputContext);
                        if (flags.IsSet(8)) {
                            DAT_1459da210->PopInputContext(static_cast<UserEvents::INPUT_CONTEXT_ID>(1));
                            DAT_1459da210->PopInputContext(static_cast<UserEvents::INPUT_CONTEXT_ID>(2));
                        }
                    }
                    if (!spcurrMenu->Flags.IsSet(2) || message.QType() == UIM_FORCE_HIDE) {
                        if (ReleasedMoviesA.Find(message.QMenu()) == -1)
                            ReleasedMoviesA.Add(message.QMenu());
                    }
                    RefreshCursor();
                    if (bremoved) {
                        MenuOpenCloseEvent newOpenCloseEvent(message.QMenu(), false);
                        OpenCloseSource.Notify(newOpenCloseEvent);
                        NotifyMenuMode(message.QMenu(), uioldMenuMode);
                    }
                }
                break;
            }
            default: {
                UI_MESSAGE_RESULTS eresult = UIR_PASS_ON;
                const bool bevent = message.QType() == UIM_SCALEFORM_EVENT || message.QType() == UIM_USER_EVENT;
                MenuIterator where;
                if (FindOpenMenu(spcurrMenu, where)) {
                    BSAutoReadLock lock(DAT_1465774b0);
                    for (; where != MenuStack.rend() && (eresult == UIR_PASS_ON || bevent); --where) {
                        BeginMenuStateChange();
                        eresult = (*where)->ProcessMessage(message);
                        EndMenuStateChange();
                        if ((*where)->Flags.IsSet(0x10) && !bevent)
                            eresult = UIR_IGNORE;
                    }
                } else {
                    BeginMenuStateChange();
                    spcurrMenu->ProcessMessage(message);
                    EndMenuStateChange();
                }
                break;
            }
            }
        }
        messagesA.Clear();
        DAT_1458d0ac8->CopyOutCurrentMessages(messagesA);
    }
    DAT_145aa46f8->ClearEventBuffers();
    bClosingAllMenus = false;
    Scaleform::Ptr<IMenu> sptopMenu;
    UIMessage topMenuUpdateMessage(InterfaceStrings::QTopMenu(), UIM_UPDATE);
    GetTopMenu(sptopMenu, static_cast<UI_DEPTH_PRIORITY>(15));
    if (sptopMenu) {
        MenuIterator where;
        if (FindOpenMenu(sptopMenu, where)) {
            UI_MESSAGE_RESULTS eresult = UIR_PASS_ON;
            for (; where != MenuStack.rend() && eresult == UIR_PASS_ON; --where) {
                if ((*where)->Flags.IsSet(0x100)) {
                    BeginMenuStateChange();
                    eresult = (*where)->ProcessMessage(topMenuUpdateMessage);
                    EndMenuStateChange();
                }
                if ((*where)->Flags.IsSet(0x10))
                    eresult = UIR_IGNORE;
            }
        }
    }
}
}   // namespace f4m_142042430
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
