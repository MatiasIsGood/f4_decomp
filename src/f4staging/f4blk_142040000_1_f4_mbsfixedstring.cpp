// src/f4staging/f4blk_142040000_1_f4_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSReadWriteLock.h"
#include "BSTArray_inst.h"

// @f4 0x142041d60
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_142041d60 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

namespace Scaleform {
class RefCountVImpl {
  public:
    virtual ~RefCountVImpl();
    // Both reference operations call the base implementation directly.
    void AddRef();
    void Release();
};

template <class T> class Ptr {
  public:
    T *pObject;

    Ptr(const Ptr &rhs) {
        if (rhs.pObject)
            rhs.pObject->AddRef();
        pObject = rhs.pObject;
    }
    ~Ptr() {
        if (pObject)
            pObject->Release();
    }
    T *operator->() const { return pObject; }
};
} // namespace Scaleform

class UIMessage;
enum MENU_RENDER_CONTEXT { kMenuDelete };
// The menu dispatch and reference count both use the primary base.
class IMenu : public Scaleform::RefCountVImpl {
  public:
    virtual void Call();
    virtual void MapCodeObjectFunctions();
    virtual unsigned ProcessMessage(UIMessage &);
    virtual void AdvanceMovie(float, uint64_t);
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual bool PassesRenderConditionText(MENU_RENDER_CONTEXT, const BSFixedString &) const;
    virtual void SetIsTopButtonBar(bool);
    virtual void OnMenuStackChanged(const BSFixedString &, bool);
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    void SetCaptureThreadID();
    void ShutdownRendering();
    void DisplayMenu(bool);
    void ReleaseMenu();
};

typedef Scaleform::Ptr<IMenu> MenuPtr;
struct UIMenuEntry {
    MenuPtr spMenu;
    IMenu *(*pfCreate)(const UIMessage &);
    void (*pfStaticUpdate)();
};

extern void FUN_142048de0(const BSFixedString &, const UIMenuEntry &);

struct MenuMap {
    struct Entry {
        BSFixedString key;
        UIMenuEntry value;
        Entry *next;
        static bool empty(const Entry *current, const Entry *end) {
            return current < end && !current->next;
        }
    };
    struct Cursor {
        Entry *item;
    };
    uint32_t hashPolicy[3];
    uint32_t capacity, freeCount, lastFree;
    Entry *sentinel;
    void *allocator;
    Entry *entries;

    Entry *end() const { return entries ? entries + capacity : 0; }
    __forceinline void clear() {
        Cursor cursor = {entries};
        if (cursor.item) {
            for (unsigned remaining = capacity; remaining; ++cursor.item) {
                --remaining;
                if (cursor.item->next) {
                    FUN_142048de0(cursor.item->key, cursor.item->value);
                    cursor.item->next = 0;
                    cursor.item->value.~UIMenuEntry();
                    cursor.item->key.~BSFixedString();
                }
            }
        } else {
            capacity = 0;
        }
        freeCount = capacity;
        lastFree = capacity;
    }
};

class BSTArrayIteratorBase {
  public:
    ~BSTArrayIteratorBase() {}
};

class MenuArray : public BSTArray<MenuPtr, BSTArrayHeapAllocator> {
  public:
    struct iterator : BSTArrayIteratorBase {
        MenuPtr *pItem;
        iterator(MenuPtr *item) : pItem(item) {}
        bool operator!=(const iterator &rhs) const { return pItem != rhs.pItem; }
    };
    MenuPtr *items() { return static_cast<MenuPtr *>(data); }
    __forceinline iterator begin() {
        if (!size)
            return iterator(0);
        return iterator(items());
    }
    __forceinline iterator end() {
        if (!size)
            return iterator(0);
        return iterator(items() + size);
    }
    __forceinline iterator RemoveFast(iterator it) {
        unsigned index = static_cast<unsigned>(it.pItem - items());
        unsigned remaining = size - index - 1;
        unsigned moved = remaining < 1 ? remaining : 1;
        items()[index].~MenuPtr();
        MoveItems(data, index, size - moved, moved, sizeof(MenuPtr));
        --size;
        if (!size)
            return iterator(0);
        return iterator(items() + index);
    }
};

extern BSReadWriteLock DAT_1465774b0, DAT_1465774b8;
extern void FUN_141b109b0(BSReadWriteLock *);
extern void FUN_141b10c00(BSReadWriteLock *);
class BSAutoWriteLock {
    BSReadWriteLock *pLock;

  public:
    explicit BSAutoWriteLock(BSReadWriteLock *lock) : pLock(lock) {
        if (pLock)
            FUN_141b109b0(pLock);
    }
    ~BSAutoWriteLock() {
        if (pLock)
            FUN_141b10c00(pLock);
    }
    bool owns_lock() const { return pLock != 0; }
};

namespace BSGraphics {
class Renderer;
}
extern BSGraphics::Renderer DAT_1461e0900;
extern void FUN_141d0b390(BSGraphics::Renderer *);
extern void FUN_141d0b3b0(BSGraphics::Renderer *);
extern const char DAT_142c4bb83[];
inline const BSFixedString &BSShaderDataEmptyPath() {
    static BSFixedString empty(DAT_142c4bb83);
    return empty;
}

class UI {
  public:
    char inputAndEventSources[0x178];
    BSTArray<BSFixedString, BSTArrayHeapAllocator> ReleasedMoviesA;
    MenuArray MenuStack;
    struct MenuMap MenuMap;
    void PreShutdown_ForceCloseAllMenus();
};

// src: PC_PDB_2019 0x142041d60
void UI::PreShutdown_ForceCloseAllMenus() {
    {
        BSAutoWriteLock stackLock(&DAT_1465774b0);
        MenuArray::iterator it = MenuStack.begin();
        while (stackLock.owns_lock() && it != MenuStack.end()) {
            (*it.pItem)->OnRemovedFromMenuStack();
            it = MenuStack.RemoveFast(it);
        }
    }

    BSAutoWriteLock mapLock(&DAT_1465774b8);
    MenuMap::Cursor cursor = {0};
    MenuMap::Entry *last = 0;
    if (MenuMap.entries) {
        cursor.item = MenuMap.entries;
        last = MenuMap.entries + MenuMap.capacity;
        while (MenuMap::Entry::empty(cursor.item, last))
            ++cursor.item;
    }
    while (cursor.item != MenuMap.end()) {
        if (cursor.item) {
            MenuPtr menu = cursor.item->value.spMenu;
            if (menu.pObject) {
                menu->SetCaptureThreadID();
                menu->ShutdownRendering();
                if (menu->PassesRenderConditionText(kMenuDelete, BSShaderDataEmptyPath())) {
                    FUN_141d0b390(&DAT_1461e0900);
                    menu->DisplayMenu(false);
                    FUN_141d0b3b0(&DAT_1461e0900);
                }
                menu->ReleaseMenu();
            }
        }
        do {
            ++cursor.item;
        } while (cursor.item < last && !cursor.item->next);
    }
    MenuMap.clear();
}
}   // namespace f4m_142041d60
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
