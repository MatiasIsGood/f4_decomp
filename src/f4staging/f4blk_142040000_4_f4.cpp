// src/f4staging/f4blk_142040000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdarg.h>
#include "MemoryManager.h"
#include "Setting.h"
#include <memory>
#include "BSTArray.h"
#include <new>
#include <stdlib.h>
#include "BSSpinLock.h"

// @f4 0x142044260
namespace f4m_142044260 {
// src: PC_PDB_2019 0x142044260

namespace BSStringPool {
    class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;   // 0x0
};

enum UI_MESSAGE_TYPE {};

class UIMessage {
protected:
    UIMessage();
public:
    virtual ~UIMessage();
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

    unsigned char unknown8[0x18 - 8];
};

class IUIMessageData : public UIMessage {
};

class DynamicMemoryManagementPol;

template <class T, int A, class P>
class BSStringT {
public:
    BSStringT() : pString(0), usLen(0), usMaxLen(0) {}
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

    T* pString;                // 0x0
    unsigned short usLen;      // 0x8
    unsigned short usMaxLen;   // 0xa
};

class BSUIMessageData : public IUIMessageData {
public:
    BSUIMessageData() : pString(0), fData(0.0f) {}
    virtual ~BSUIMessageData();

    static void SendUIMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, unsigned int auiData);

    BSStringT<char, -1, DynamicMemoryManagementPol>* pString;   // 0x18
    BSFixedString FixedString;                                 // 0x20
    union {
        unsigned int uiData;
        void* pData;
        float fData;
        bool bData;
    };                                                         // 0x28
};

class UIMessageQueue {
public:
    template <class T>
    void AddMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, std::unique_ptr<T>& apData);
};

extern UIMessageQueue* DAT_1458d0ac8;   // the queue singleton
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
int PrintFormattedV(void* apBuffer, char* apFormat, char* apArgs);

namespace InterfaceStrings {
    const BSFixedString& QLoadingMenu();
}

class UI {
public:
    static void DisplayLoadingText(const char* apFormat, ...);
};

void UI::DisplayLoadingText(const char* apFormat, ...)
{
    MemoryContextScope kContext(0x42);
    BSUIMessageData* pMessage = new BSUIMessageData;
    std::unique_ptr<BSUIMessageData> pdata(pMessage);
    pMessage->pString = new BSStringT<char, -1, DynamicMemoryManagementPol>;
    va_list kArgs;
    va_start(kArgs, apFormat);
    PrintFormattedV(pMessage->pString, const_cast<char*>(apFormat), kArgs);
    va_end(kArgs);
    UIMessageQueue* pQueue = DAT_1458d0ac8;
    pQueue->AddMessage(InterfaceStrings::QLoadingMenu(), (UI_MESSAGE_TYPE)0, pdata);
}
}   // namespace f4m_142044260

// @f4 0x1420447e0
namespace f4m_1420447e0 {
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
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// Walks the elements from the last to the first.
template <class T>
class BSTArrayReverseIterator
{
public:
    explicit BSTArrayReverseIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayReverseIterator() {}
    bool operator!=(const BSTArrayReverseIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayReverseIterator& operator++()
    {
        --pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayReverseIterator<T> rbegin() { return BSTArrayReverseIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + (size - 1)); }
    BSTArrayReverseIterator<T> rend() { return BSTArrayReverseIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) - 1); }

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

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
};

namespace Scaleform
{
    // src: Scaleform (RefCountVImpl: the reference count of virtual Scaleform objects)
    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void AddRef();
        void Release();

        int iRefCount;
    };

    // src: Scaleform (Ptr: a counted pointer)
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(const Ptr& arOther)
        {
            if (arOther.pObject)
                arOther.pObject->AddRef();
            pObject = arOther.pObject;
        }
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }
        Ptr& operator=(const Ptr& arOther)
        {
            if (arOther.pObject)
                arOther.pObject->AddRef();
            if (pObject)
                pObject->Release();
            pObject = arOther.pObject;
            return *this;
        }
        Ptr& operator=(T* apObject)
        {
            if (apObject)
                apObject->AddRef();
            if (pObject)
                pObject->Release();
            pObject = apObject;
            return *this;
        }
        T* operator->() const { return pObject; }
        T* GetPtr() const { return pObject; }

        T* pObject;
    };
}

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    bool operator==(const BSFixedString& arRhs) const { return pData == arRhs.pData; }

    void* pData;
};

extern unsigned int DAT_1458d4178;   // the first-use flags of the empty string below
extern BSFixedString DAT_1458d4170;  // "empty"; src: PC_PDB_2019 data names
extern const char DAT_142c4bb83[];   // ""
void __cdecl FUN_142b57d10();        // destroys it at exit

// The shared empty string, made on first use.
inline const BSFixedString& QEmptyString()
{
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        atexit(FUN_142b57d10);
    }
    return DAT_1458d4170;
}

// src: PC_PDB_2019 (IMenu: its name at 0x50, its flags at 0x58, its depth priority at 0x64)
class IMenu : public Scaleform::RefCountVImpl
{
public:
    enum
    {
        kUsesCursor = 0x200,                // flag names assumed
        kTopmostRenderedMenu = 0x40000,
    };

    virtual void unresolved_vfunc_01();
    virtual void unresolved_vfunc_02();
    virtual void unresolved_vfunc_03();
    virtual void unresolved_vfunc_04();
    virtual void unresolved_vfunc_05();
    virtual void unresolved_vfunc_06();
    virtual void unresolved_vfunc_07();
    virtual void SetIsTopButtonBar(bool abIsTop);                                  // slot 8 (name assumed)
    virtual void OnMenuStackChanged(const BSFixedString& asTopMenuName, bool abPassesTopMenu);   // slot 9

    char cData10[0x40];
    BSFixedString sMenuName;          // 0x50
    unsigned int uiMenuFlags;         // 0x58
    char cData5c[0x8];
    unsigned char ucDepthPriority;    // 0x64
};

extern BSReadWriteLock DAT_1465774b0;   // UI::menuStackLock

// src: PC_PDB_2019 (UI: MenuStack at 0x190)
class UI
{
public:
    void OnMenuStackChanged();

    char cData[0x190];
    BSTArray<Scaleform::Ptr<IMenu> > MenuStack;
};

// Tells the open menus the stack changed: the topmost menu that uses the cursor, and which menus are at or above it.
// src: PC_PDB_2019 0x1420447e0
void UI::OnMenuStackChanged()
{
    Scaleform::Ptr<IMenu> spCursorMenu;
    {
        BSAutoReadLock kLock(&DAT_1465774b0);
        bool bTopFound = false;
        for (BSTArrayReverseIterator<Scaleform::Ptr<IMenu> > it = MenuStack.rbegin(); it != MenuStack.rend(); ++it)
        {
            IMenu* pMenu = (*it).GetPtr();
            if (!spCursorMenu.GetPtr() && (pMenu->uiMenuFlags & IMenu::kUsesCursor) > 0)
                spCursorMenu = *it;
            if ((pMenu->uiMenuFlags & IMenu::kTopmostRenderedMenu) > 0 && pMenu->ucDepthPriority < 16)
            {
                if (!bTopFound)
                {
                    bTopFound = true;
                    pMenu->SetIsTopButtonBar(bTopFound);
                }
                else
                    pMenu->SetIsTopButtonBar(false);
            }
        }
    }
    bool bPassed = !spCursorMenu.GetPtr();
    const BSFixedString& sTopMenuName = spCursorMenu.GetPtr() ? spCursorMenu->sMenuName : QEmptyString();
    {
        BSAutoReadLock kLock(&DAT_1465774b0);
        for (BSTArray<Scaleform::Ptr<IMenu> >::const_iterator it = MenuStack.begin(), itEnd = MenuStack.end(); it != itEnd; ++it)
        {
            Scaleform::Ptr<IMenu> spMenu = *it;
            if (spMenu->sMenuName == sTopMenuName)
                bPassed = true;
            spMenu->OnMenuStackChanged(sTopMenuName, bPassed);
        }
    }
}
}   // namespace f4m_1420447e0

// @f4 0x1420449c0
namespace f4m_1420449c0 {
class BSFixedString {
    const void* pData;
};

namespace Scaleform {
class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
private:
    long RefCount;
};

template <class C>
class Ptr {
public:
    C* operator->() const { return pObject; }
private:
    C* pObject;
};

namespace GFx {
class Value {
    class ObjectInterface;
    ObjectInterface* pObjectInterface;
    enum ValueType : int;
    ValueType Type;
    union ValueUnion { void* pData; } mValue;
    uint64_t DataAux;
};
class Movie;
}
}

class SWFToCodeFunctionHandler : public Scaleform::RefCountVImpl {
};

class InputEvent {
public:
    enum HANDLED_RESULT { kHandledStop = 2 };   // enumerator name is a guess

    virtual ~InputEvent();
    int eDevice;                // INPUT_DEVICE
    int _DeviceID;
    int eEventType;             // INPUT_EVENT_TYPE
    InputEvent* pNext;
    unsigned int uiTimeCode;
    mutable HANDLED_RESULT eHandled;   // guess: mutable, since the queue is passed as const and this is written
};

class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    void HandleInputEvent(const InputEvent* apEvent);
private:
    bool bUnknown08;    // meaning unknown
};

// Flag name is a guess: a menu with it set stops the event from reaching the menus below it.
enum {
    kBlocksFurtherInput = 0x10
};

class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    Scaleform::GFx::Value MenuObj;
    Scaleform::Ptr<Scaleform::GFx::Movie> pUIMovie;
    BSFixedString CustomRendererName;
    BSFixedString MenuName;
    unsigned int uiMenuFlags;
};

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    ~BSTArrayIterator() {}
    BSTArrayIterator& operator=(const BSTArrayIterator& aRhs) { if (this != &aRhs) pEntry = aRhs.pEntry; return *this; }
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator--() { --pEntry; return *this; }
    T& operator*() const { return *pEntry; }
    T* operator->() const { return pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator rbegin() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + (size - 1)); }
    iterator rend() { return iterator(size == 0 ? 0 : static_cast<T*>(data) - 1); }
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
};

extern BSReadWriteLock DAT_1465774b0;   // MenuStackRWLock
extern BSSpinLock DAT_1465774c0;        // GFxStateChangeLock

// Its vtable has one slot, the pure PerformInputProcessing.  src: RTTI (vtable)
class BSInputEventReceiver {
protected:
    virtual void PerformInputProcessing(const InputEvent* apQueueHead) = 0;
private:
    unsigned int uiUnknown08;       // meaning unknown
};

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template <class T, template <class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > > {};

template <class Event>
class BSTEventSink;

template <class Event>
class BSTEventSource {
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    signed char cNotifying;
};

struct MenuOpenCloseEvent;
struct MenuModeChangeEvent;
struct MenuModeCounterChangedEvent;
struct TutorialEvent;

class UI : public BSInputEventReceiver,
           public BSTSingletonSDM<UI, BSTSingletonSDMOpStaticBuffer>,
           public BSTEventSource<MenuOpenCloseEvent>,
           public BSTEventSource<MenuModeChangeEvent>,
           public BSTEventSource<MenuModeCounterChangedEvent>,
           public BSTEventSource<TutorialEvent> {
public:
    void BeginMenuStateChange();
protected:
    virtual void PerformInputProcessing(const InputEvent* apQueueHead);

    BSTArray<BSFixedString> ReleasedMoviesA;
    BSTArray<Scaleform::Ptr<IMenu> > MenuStack;
};

// src: PC_PDB_2019 0x1420449c0
void UI::PerformInputProcessing(const InputEvent* apQueueHead)
{
    BSTArray<Scaleform::Ptr<IMenu> >::iterator iter(0);
    DAT_1465774b0.LockForRead();
    for (; apQueueHead; apQueueHead = apQueueHead->pNext) {
        for (iter = MenuStack.rbegin(); apQueueHead->eHandled != InputEvent::kHandledStop && iter != MenuStack.rend(); --iter) {
            BeginMenuStateChange();
            (*iter)->HandleInputEvent(apQueueHead);
            DAT_1465774c0.Unlock();
            if (((*iter)->uiMenuFlags & kBlocksFurtherInput) > 0)
                apQueueHead->eHandled = InputEvent::kHandledStop;
        }
    }
    DAT_1465774b0.UnlockRead();
}
}   // namespace f4m_1420449c0

// @f4 0x142044c80
namespace f4m_142044c80 {
class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    void* pData;
};

// the empty string literal "" the static below is built from (the terminator of another literal in the image)
extern const char DAT_142c4bb83[];
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
void FUN_142b57d10();

// Q14: the function-local static "empty" of the engine's empty-string accessor written out by hand, because the
// shared symbol map has no name for its guard yet
inline const BSFixedString& EmptyString()
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        atexit(FUN_142b57d10);
    }
    return DAT_1458d4170;
}

namespace BSCRC32 {
void GenerateCRC(uint32_t& aruiCRC, unsigned __int64 auiData, uint32_t auiSeed);
}

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    uint32_t uiLock;
};

class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { pLock->UnlockRead(); }

    BSReadWriteLock* pLock;
};

extern BSReadWriteLock DAT_1465774b8;
extern BSSpinLock DAT_1465774c0;

namespace Scaleform {
class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    void AddRef();
    void Release();

    int RefCount;
};

template <class T>
class Ptr {
public:
    Ptr() : pObject(0) {}
    Ptr(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    Ptr& operator=(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = src.pObject;
        return *this;
    }
    Ptr& operator=(T* pOther)
    {
        if (pOther)
            pOther->AddRef();
        if (pObject)
            pObject->Release();
        pObject = pOther;
        return *this;
    }
    T* operator->() const { return pObject; }
    operator bool() const { return pObject != 0; }

    T* pObject;
};
}

class IMenu : public Scaleform::RefCountVImpl {
public:
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual bool PassesRenderConditionText(int aeContext, const BSFixedString& arCondition) const;

    void SetCaptureThreadID();
    void DisplayMenu(bool abDisplay);
    void ShutdownRendering();
    bool IsShutdownRenderingComplete();
};

// Q14: stand-in for the array iterator. Its user-written copy constructor matters: the engine passes this class to
// BSTArray::RemoveAt through memory, and with it the compiler keeps a by-value iterator parameter on the stack
template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* apItem) : pItem(apItem) {}
    BSTArrayIterator(const BSTArrayIterator& arOther) : pItem(arOther.pItem) {}
    T& operator*() const { return *pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pItem != arOther.pItem; }

    T* pItem;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    bool QEmpty() const { return size == 0; }
    iterator begin() { return iterator(QEmpty() ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(QEmpty() ? 0 : static_cast<T*>(this->data) + size); }
    __forceinline void Clear()
    {
        if (this->data) {
            T* pItem = static_cast<T*>(this->data);
            for (unsigned __int64 uiCount = size; uiCount; --uiCount, ++pItem)
                pItem->~T();
            size = 0;
        }
    }
    __forceinline void Remove(uint32_t auiIndex, uint32_t auiCount = 1)
    {
        if (size == auiCount) {
            Clear();
        } else {
            T* pItem = static_cast<T*>(this->data) + auiIndex;
            for (unsigned __int64 uiCount = auiCount; uiCount; --uiCount, ++pItem)
                pItem->~T();
            MoveItems(this->data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }
    // Removes the item the iterator is at and returns an iterator at the item that follows it
    __forceinline iterator RemoveAt(iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pItem - static_cast<T*>(this->data));
        Remove(uiIndex);
        if (QEmpty())
            return iterator(0);
        return iterator(static_cast<T*>(this->data) + uiIndex);
    }
};

class UIMenuEntry {
public:
    UIMenuEntry() : pCreate(0), pStaticUpdate(0) {}

    Scaleform::Ptr<IMenu> spMenu;
    void* pCreate;
    void* pStaticUpdate;
};

// Q14: stand-in for BSTHashMap<BSFixedString, UIMenuEntry>, with only the lookup this function has inline
class MenuHashMap {
public:
    struct Entry {
        BSFixedString kKey;
        UIMenuEntry kValue;
        Entry* pNext;
    };

    Entry* Find(const BSFixedString& arKey) const
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        Entry* pFound = 0;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->kKey == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool GetAt(const BSFixedString& arKey, UIMenuEntry& arValue) const
    {
        Entry* pEntry = Find(arKey);
        if (pEntry) {
            arValue = pEntry->kValue;
            return true;
        }
        return false;
    }

    void* unk00;
    uint32_t unk08;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    Entry* pSentinel;
    void* unk20;
    Entry* pEntries;
};

struct Unk40 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
};

class UI {
public:
    void RemoveMoviesQueuedForRemoval();
    void BeginMenuStateChange();
    void EndMenuStateChange() { DAT_1465774c0.Unlock(); }
    void RemoveMenuEntry(const BSFixedString& arName);
    // Q14: the loop of RemoveMoviesQueuedForRemoval. Its original name and exact form are not known; the code only
    // comes out the same when the loop's iterator is a by-value parameter of an inline function like this one
    __forceinline void RemoveQueuedMovies(BSTArrayIterator<BSFixedString> aIter)
    {
        while (aIter != ReleasedMoviesA.end()) {
            Scaleform::Ptr<IMenu> spMenu;
            UIMenuEntry menuEntry;
            {
                BSAutoReadLock lock(DAT_1465774b8);
                MenuMap.GetAt(*aIter, menuEntry);
            }
            if (menuEntry.spMenu) {
                BeginMenuStateChange();
                spMenu = menuEntry.spMenu;
                spMenu->ShutdownRendering();
                if (spMenu->PassesRenderConditionText(0, EmptyString()))
                    spMenu->DisplayMenu(false);
                if (spMenu->IsShutdownRenderingComplete()) {
                    spMenu->SetCaptureThreadID();
                    RemoveMenuEntry(*aIter);
                    spMenu = 0;
                    aIter = ReleasedMoviesA.RemoveAt(aIter);
                } else {
                    ++aIter;
                }
                EndMenuStateChange();
            } else {
                aIter = ReleasedMoviesA.RemoveAt(aIter);
            }
        }
    }

    Unk40 unk000;
    Unk40 unk040;
    Unk40 unk080;
    Unk40 unk0C0;
    Unk40 unk100;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    BSTArray<BSFixedString> ReleasedMoviesA;
    BSTArray<Scaleform::Ptr<IMenu> > MenuStack;
    MenuHashMap MenuMap;
};

// src: PC_PDB_2019 0x142044c80
void UI::RemoveMoviesQueuedForRemoval()
{
    RemoveQueuedMovies(ReleasedMoviesA.begin());
}
}   // namespace f4m_142044c80
