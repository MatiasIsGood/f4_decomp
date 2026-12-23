// src/f4staging/f4blk_142040000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTEventSource.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include <string.h>

// @f4 0x1420440d0
namespace f4m_1420440d0 {
extern "C" {
    signed int __fastcall FUN_141b10930(__int64 a1);
    void __fastcall FUN_141b10bf0(__int64 a1);
    __int64 __fastcall FUN_1420493f0(__int64 a1, __int64 a2);
    __int64 __fastcall FUN_1420496f0(__int64 a1, __int64 a2);
    void* __fastcall FUN_141b41d70(void* a1, __int64* a2) throw();
    void __fastcall FUN_141b41e60(void* a1) throw();
}

namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed) throw();
}

// The shared BSFixedString header declares only pData, so equality is a free operator here.
inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs)
{
    return arLhs.pData == arRhs.pData;
}

// The shared BSReadWriteLock header declares no methods, so LockForRead/UnlockRead are called by FUN_ names above.

namespace Scaleform {
    // src: Scaleform SDK (class and member names)
    class RefCountVImpl {
    public:
        virtual ~RefCountVImpl() throw();

        void AddRef() throw();
        void Release() throw();
    };

    // src: Scaleform SDK (class name)
    template <class T>
    class Ptr {
    public:
        Ptr() : pObject(nullptr) {}
        Ptr(const Ptr& arPtr) throw() : pObject(arPtr.pObject)
        {
            if (pObject) {
                pObject->AddRef();
            }
        }
        ~Ptr() throw()
        {
            if (pObject) {
                pObject->Release();
            }
        }
        Ptr& operator=(const Ptr& arPtr) throw()
        {
            if (arPtr.pObject) {
                arPtr.pObject->AddRef();
            }
            if (pObject) {
                pObject->Release();
            }
            pObject = arPtr.pObject;
            return *this;
        }

        operator T*() const { return pObject; }
        T* operator->() const { return pObject; }

        T* pObject;
    };
}

// src: PC_PDB_2019 (class and member names).  Reasoned layout.
class IMenu : public Scaleform::RefCountVImpl {
public:
    void ReleaseMenu();

    uint8_t unk08[0x58 - 0x08];
    uint32_t uiMenuFlags;  // 58
};

// src: PC_PDB_2019 (class and member names).  Reasoned layout.
struct UIMenuEntry {
    Scaleform::Ptr<IMenu> spMenu;  // 00
    void* pCreateFunc;             // 08
    void* pStaticUpdateFunc;       // 10
};

// The engine's hash map (BSTScatterTable): buckets of { key, value, next }, chains end at a sentinel.
// src: PC_PDB_2019 (class name).  Reasoned layout of the members used here.
template <class K, class V>
class BSTHashMap {
public:
    struct Entry {
        K key;
        V value;
        Entry* pNext;
    };

    Entry* Find(const K& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pData), 0);
        Entry* pFound = nullptr;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            const bool bHasChain = pEntry && pEntry->pNext;
            if (bHasChain) {
                do {
                    if (pEntry->key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    unsigned int uiSize;      // 00
    unsigned int uiCapacity;  // 04
    unsigned int uiFree;      // 08
    unsigned int uiLastFree;  // 0C
    Entry* pSentinel;         // 10
    void* pAllocator;         // 18
    Entry* pEntries;          // 20
};

extern BSReadWriteLock DAT_1465774b8;  // UI's menu map lock

// The shared BSTEventSource header declares no Notify, so Notify is called by FUN_ names above.

// src: PC_PDB_2019 (class and member names)
class MenuModeChangeEvent {
public:
    MenuModeChangeEvent(const BSFixedString& arMenuName, bool abEnteringMenuMode) throw()
    {
        FUN_141b41d70(&sMenuName, (__int64*)&arMenuName);
        bEnteringMenuMode = abEnteringMenuMode;
    }

    ~MenuModeChangeEvent() throw()
    {
        FUN_141b41e60(&sMenuName);
    }

    BSFixedString sMenuName;
    bool bEnteringMenuMode;
};

// src: PC_PDB_2019 (class and member names)
class MenuModeCounterChangedEvent {
public:
    MenuModeCounterChangedEvent(const BSFixedString& arMenuName, bool abIncrementing) throw()
    {
        FUN_141b41d70(&sMenuName, (__int64*)&arMenuName);
        bIncrementing = abIncrementing;
    }

    ~MenuModeCounterChangedEvent() throw()
    {
        FUN_141b41e60(&sMenuName);
    }

    BSFixedString sMenuName;
    bool bIncrementing;
};

// src: PC_PDB_2019 (class and member names).  Reasoned layout.
class UI {
public:
    void UpdateMenuMode(const BSFixedString& arName, bool abEnable);

protected:
    void RemoveMenuEntry(const BSFixedString& arName);

public:
    uint8_t unk00[0x70];
    BSTEventSource<MenuModeChangeEvent> kMenuModeChangeSource;               // 070
    BSTEventSource<MenuModeCounterChangedEvent> kMenuModeCounterChangeSource;  // 0C8
    uint8_t unk120[0x1B0 - 0x120];
    BSTHashMap<BSFixedString, UIMenuEntry> kMenuMap;  // 1B0
    uint8_t unk1D8[0x1E0 - 0x1D8];
    union {
        uint32_t uiMenuMode;       // 1E0
        uint32_t uiMenuModeCopy;   // 1E0
    };
};

// src: PC_PDB_2019 0x1420440d0
void UI::UpdateMenuMode(const BSFixedString& arName, bool abEnable)
{
    typedef BSTHashMap<BSFixedString, UIMenuEntry>::Entry Entry;
    IMenu* pMenu = nullptr;
    Entry* pEntry;
    FUN_141b10930((__int64)&DAT_1465774b8);
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(arName.pData), 0);
    auto findEntry = [&]() -> Entry* {
        Entry* pFound = nullptr;
        if (kMenuMap.pEntries) {
            Entry* pCur = &kMenuMap.pEntries[uiHash & (kMenuMap.uiCapacity - 1)];
            if (pCur && pCur->pNext) {
                do {
                    if (pCur->key == arName) {
                        pFound = pCur;
                        break;
                    }
                    pCur = pCur->pNext;
                } while (pCur && pCur != kMenuMap.pSentinel);
            }
        }
        return pFound;
    };
    pEntry = findEntry();
    if (pEntry) {
        if (pEntry->value.spMenu.pObject) {
            pEntry->value.spMenu.pObject->AddRef();
        }
        pMenu = pEntry->value.spMenu.pObject;
    }
    FUN_141b10bf0((__int64)&DAT_1465774b8);
    if (pMenu) {
        const bool bPausesGame = (pMenu->uiMenuFlags & 1) > 0;
        if (bPausesGame != abEnable) {
            const uint32_t uiOldMenuMode = uiMenuMode;
            if (abEnable) {
                pMenu->uiMenuFlags |= 1;
                ++uiMenuMode;
                FUN_1420496f0((__int64)&kMenuModeCounterChangeSource, (__int64)&MenuModeCounterChangedEvent(arName, true));
            } else {
                pMenu->uiMenuFlags &= ~1u;
                --uiMenuMode;
                FUN_1420496f0((__int64)&kMenuModeCounterChangeSource, (__int64)&MenuModeCounterChangedEvent(arName, false));
            }
            bool bEnteringMenuMode;
            if (uiOldMenuMode == 0) {
                uint32_t uiCurMenuMode = [&]() -> uint32_t {
                    if (abEnable) {
                        return uiMenuMode;
                    }
                    return uiMenuModeCopy;
                }();
                if (uiCurMenuMode == 0) {
                    goto Release;
                }
                bEnteringMenuMode = true;
            } else {
                if (uiMenuMode != 0) {
                    goto Release;
                }
                bEnteringMenuMode = false;
            }
            FUN_1420493f0((__int64)&kMenuModeChangeSource, (__int64)&MenuModeChangeEvent(arName, bEnteringMenuMode));
        }
    Release:
        pMenu->Release();
    }
}
}   // namespace f4m_1420440d0

// @f4 0x142044640
namespace f4m_142044640 {
// src: PC_PDB_2019 0x142044640

class IMenu;

namespace Scaleform {

template <class T>
class Ptr {
public:
    T* pObject;
    T* operator->() const { return pObject; }
};

}

class IMenu {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
};

struct UIMenuEntry {
    Scaleform::Ptr<IMenu> spMenu;
    void* pfCreate;
    void* pfStaticUpdate;
};

struct BSReadWriteLock {
    void LockForWrite();
    void UnlockWrite();
    uint64_t unk00;
};

template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { T* items = static_cast<T*>(data); return items[index]; }
    bool Insert(uint32_t index, const T& item);
    uint32_t Add(const T& item);
};

class UI {
protected:
    void AddToMenuStack(UIMenuEntry& menuEntry);
    void OnMenuStackChanged();
private:
    uint8_t unk000[0x190];
public:
    BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator> MenuStack;
};

extern BSReadWriteLock DAT_1465774b0;

int FUN_142045150(UIMenuEntry& menuEntry, Scaleform::Ptr<IMenu>& stackItem);

void UI::AddToMenuStack(UIMenuEntry& menuEntry)
{
    DAT_1465774b0.LockForWrite();

    BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator>* stack = &MenuStack;
    uint32_t index = 0xFFFFFFFFu;
    if (stack->size != 0) {
        uint32_t last = stack->size - 1;
        uint32_t lo = 0;
        uint32_t hi = last;
        if (last != 0) {
            Scaleform::Ptr<IMenu>* items = static_cast<Scaleform::Ptr<IMenu>*>(stack->data);
            while (lo != hi) {
                uint32_t mid = lo + (hi - lo) / 2;
                if (FUN_142045150(menuEntry, items[mid]) < 0) {
                    if (mid <= lo)
                        break;
                    hi = mid - 1;
                } else {
                    lo = mid + 1;
                }
            }
        }
        index = lo;
        if (FUN_142045150(menuEntry, MenuStack[index]) >= 0) {
            if (index == last)
                index = 0xFFFFFFFFu;
            else
                index++;
        }
    }
    if (index == 0xFFFFFFFFu)
        stack->Add(menuEntry.spMenu);
    else
        stack->Insert(index, menuEntry.spMenu);

    DAT_1465774b0.UnlockWrite();

    menuEntry.spMenu->Unk0B();
    OnMenuStackChanged();
}
}   // namespace f4m_142044640

// @f4 0x142044740
namespace f4m_142044740 {
struct BSReadWriteLock {
    void UnlockWrite();
};

extern BSReadWriteLock DAT_1465774b0;

bool FUN_142045010(void* self, void* item, void** out);
void FUN_141b109b0(void* lock);
void FUN_142049ee0(void* arr, int64_t index, int flag);
void FUN_1420447e0(void* self);
void FUN_14210ec90(void* item);

struct ItemBase {
    void** vtbl;
};

struct Item {
    ItemBase* base;
};

struct Manager {
    uint8_t data[0x190];
    uint8_t* array;
};

bool FUN_142044740(Manager* self, Item* item)
{
    void* found;
    bool result = FUN_142045010(self, item->base, &found);
    if (result)
    {
        FUN_141b109b0(&DAT_1465774b0);
        uint8_t** arr = &self->array;
        FUN_142049ee0(arr, ((uint8_t*)found - *arr) >> 3, 1);
        DAT_1465774b0.UnlockWrite();
        ItemBase* b = item->base;
        ((void(*)(ItemBase*))b->vtbl[12])(b);
        FUN_1420447e0(self);
    }
    if (item->base)
    {
        FUN_14210ec90(item->base);
    }
    return result;
}
}   // namespace f4m_142044740

// @f4 0x142044af0
namespace f4m_142044af0 {
class BSReadWriteLock {
public:
    void LockForRead() throw();
    void UnlockRead() throw();
    void LockForWrite() throw();
    void UnlockWrite() throw();
    unsigned int uiWriterThread;
    volatile unsigned int uiLockCount;
};

class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock &arLock) throw() : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() throw() { pLock->UnlockRead(); }
    BSReadWriteLock *pLock;
};

class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock &arLock) throw() : pLock(&arLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() throw() { pLock->UnlockWrite(); }
    BSReadWriteLock *pLock;
};

extern BSReadWriteLock DAT_1465774b8;

extern void FUN_141b10830(unsigned int &aiCRC, unsigned __int64 auiData, unsigned int aInitialValue) throw();

class BSFixedString {
public:
    const char *pString;
    bool operator==(const BSFixedString &arRhs) const throw() { return pString == arRhs.pString; }
};

namespace Scaleform {
class RefCountVImpl {
public:
    void AddRef() throw();
    void Release() throw();
};
template <class C> class Ptr {
public:
    Ptr() throw() : pObject(0) {}
    Ptr(const Ptr &arRhs) throw() : pObject(arRhs.pObject) {
        if (pObject)
            pObject->AddRef();
    }
    ~Ptr() throw() {
        if (pObject)
            pObject->Release();
    }
    Ptr &operator=(const Ptr &arRhs) throw() {
        if (arRhs.pObject)
            arRhs.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = arRhs.pObject;
        return *this;
    }
    Ptr &operator=(C *apObject) throw() {
        if (apObject)
            apObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = apObject;
        return *this;
    }
    C *operator->() const throw() { return pObject; }
    operator C *() const throw() { return pObject; }
    C *pObject;
};
}

class IMenu : public Scaleform::RefCountVImpl {
public:
    void ReleaseMenu() throw();
};

struct UIMenuEntry {
    UIMenuEntry() throw() : pCreate(0), pMovie(0) {}
    Scaleform::Ptr<IMenu> spMenu;
    void *pCreate;
    void *pMovie;
};

struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S> struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry *next;
    BSTScatterTableEntry(const K &aKey, const V &aValue, BSTScatterTableEntry *apNext) throw()
        : key(aKey), value(aValue), next(apNext) {}
    void Init(const K &aKey, const V &aValue, BSTScatterTableEntry *apNext) throw() {
        new (this) BSTScatterTableEntry(aKey, aValue, apNext);
    }
};
template <class K, class V, class S, class H, class A, unsigned N> struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef BSTScatterTableEntry<K, V, S> Entry;
};
template <class Traits> class BSTScatterTableKernel {
public:
    typedef typename Traits::Key K;
    typedef typename Traits::Value V;
    typedef typename Traits::Entry Entry;
    struct NoOpPreviousValueFunctor {};
    unsigned int traits, capacity, freeCount, lastFree;
    Entry *sentinel;
    void *allocator;
    Entry *entries;
    static unsigned int Hash(const K &key) throw() {
        unsigned int hash;
        FUN_141b10830(hash, *(const unsigned __int64 *)&key, 0);
        return hash;
    }
    Entry *GetNewEntry(Entry *apTable) throw();
    template <class Previous>
    bool SetAt(Entry *apTable, unsigned int auiHashValue, const K &aKey, const V &aValue, Previous &arPreviousValueHandler) throw() {
        if (!apTable)
            return false;
        Entry *pTarget = &apTable[auiHashValue & (capacity - 1)];
        if (!pTarget->next) {
            pTarget->Init(aKey, aValue, sentinel);
            --freeCount;
            return true;
        }
        for (Entry *pEntry = pTarget; pEntry != sentinel; pEntry = pEntry->next) {
            if (pEntry->key == aKey) {
                pEntry->value = aValue;
                return true;
            }
        }
        Entry *pFresh = GetNewEntry(apTable);
        if (!pFresh)
            return false;
        Entry *pHome = &apTable[Hash(pTarget->key) & (capacity - 1)];
        if (pHome == pTarget) {
            pFresh->Init(aKey, aValue, pTarget->next);
            pTarget->next = pFresh;
        } else {
            while (pHome->next != pTarget)
                pHome = pHome->next;
            memcpy(pFresh, pTarget, sizeof(Entry));
            pHome->next = pFresh;
            pTarget->Init(aKey, aValue, sentinel);
        }
        return true;
    }
    __forceinline Entry *Find(const K &key) const throw() {
        unsigned int hash = Hash(key);
        Entry *found = 0;
        if (entries) {
            Entry *entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }
    __forceinline bool GetAt(const K &key, V &value) const throw() {
        Entry *found = Find(key);
        if (found) {
            value = found->value;
            return true;
        }
        return false;
    }
};
template <class Traits> class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
    typedef BSTScatterTableKernel<Traits> Kernel;
    void Rehash() throw();

public:
    __forceinline void SetAt(const typename Traits::Key &key, const typename Traits::Value &value) throw() {
        unsigned int hash = Kernel::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor previous;
        while (!Kernel::SetAt(this->entries, hash, key, value, previous))
            Rehash();
    }
};

typedef BSTScatterTableEntry<BSFixedString, UIMenuEntry, BSTScatterTableDefaultKVStorage> MenuEntry;
typedef BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, UIMenuEntry, BSTScatterTableDefaultKVStorage,
                                                  BSTScatterTableDefaultHashPolicy<BSFixedString>,
                                                  BSTScatterTableHeapAllocator<MenuEntry>, 8> > MenuTable;

class UI {
public:
    void RemoveMenuEntry(const BSFixedString &arMenuName);

    char bases[0x178];
    char ReleasedMoviesA[0x18];
    char MenuStack[0x18];
    unsigned __int64 MenuMapPad;
    MenuTable MenuMap;
};

// src: PC_PDB_2019 0x142044af0
void UI::RemoveMenuEntry(const BSFixedString &arMenuName) {
    UIMenuEntry menuEntry;
    {
        BSAutoReadLock lock(DAT_1465774b8);
        MenuMap.GetAt(arMenuName, menuEntry);
    }
    if (menuEntry.spMenu)
        menuEntry.spMenu->ReleaseMenu();
    menuEntry.spMenu = 0;
    BSAutoWriteLock lock(DAT_1465774b8);
    MenuMap.SetAt(arMenuName, menuEntry);
}
}   // namespace f4m_142044af0
