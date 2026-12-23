// src/f4staging/f4blk_142040000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <stdint.h>
#include <new>

// @f4 0x142046050
namespace f4m_142046050 {
void FUN_141b10930(BSSpinLock* a_lock);
void FUN_141b10bf0(BSSpinLock* a_lock);

extern BSSpinLock DAT_1465774b0;

// A reference-counted object that can be asked a question by kind.
struct Listener
{
	virtual void Vfunc00();
	virtual void Vfunc08();
	virtual void Vfunc10();
	virtual void Vfunc18();
	virtual void Vfunc20();
	virtual void Vfunc28();
	virtual void Vfunc30();
	virtual bool Query(uint32_t a_kind, void* a_argument);

	void FUN_14210ebf0();
	void FUN_14210ec90();
};

// What the visit is asked and where the answer goes.
struct QueryContext
{
	bool* m_found;
	void* m_argument;
};

// The array of listeners: a BSTArray of Listener pointers.
struct ListenerArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
	bool empty() const { return size == 0; }
	Listener** begin() const { return empty() ? 0 : (Listener**)data; }
	Listener** end() const { return empty() ? 0 : (Listener**)data + size; }
};

// The holder of the listener list.
struct ListenerOwner
{
	void* m_unk000;
	uint64_t m_unk008;
	uint64_t m_unk010;
	uint64_t m_unk018;
	uint64_t m_unk020;
	uint64_t m_unk028;
	uint64_t m_unk030;
	uint64_t m_unk038;
	uint64_t m_unk040;
	uint64_t m_unk048;
	uint64_t m_unk050;
	uint64_t m_unk058;
	uint64_t m_unk060;
	uint64_t m_unk068;
	uint64_t m_unk070;
	uint64_t m_unk078;
	uint64_t m_unk080;
	uint64_t m_unk088;
	uint64_t m_unk090;
	uint64_t m_unk098;
	uint64_t m_unk0a0;
	uint64_t m_unk0a8;
	uint64_t m_unk0b0;
	uint64_t m_unk0b8;
	uint64_t m_unk0c0;
	uint64_t m_unk0c8;
	uint64_t m_unk0d0;
	uint64_t m_unk0d8;
	uint64_t m_unk0e0;
	uint64_t m_unk0e8;
	uint64_t m_unk0f0;
	uint64_t m_unk0f8;
	uint64_t m_unk100;
	uint64_t m_unk108;
	uint64_t m_unk110;
	uint64_t m_unk118;
	uint64_t m_unk120;
	uint64_t m_unk128;
	uint64_t m_unk130;
	uint64_t m_unk138;
	uint64_t m_unk140;
	uint64_t m_unk148;
	uint64_t m_unk150;
	uint64_t m_unk158;
	uint64_t m_unk160;
	uint64_t m_unk168;
	uint64_t m_unk170;
	uint64_t m_unk178;
	uint64_t m_unk180;
	uint64_t m_unk188;
	ListenerArray m_listeners;

	void FUN_142046050(QueryContext* a_context);
};

// Asks each listener, under the global lock, until one answers yes.
void ListenerOwner::FUN_142046050(QueryContext* a_context)
{
	FUN_141b10930(&DAT_1465774b0);
	Listener** it = m_listeners.begin();
	Listener** end = m_listeners.end();
	for (; it != end; ++it)
	{
		if (*it)
			(*it)->FUN_14210ebf0();
		Listener* listener = *it;
		if (listener->Query(3, a_context->m_argument))
			*a_context->m_found = true;
		if (*a_context->m_found)
		{
			listener->FUN_14210ec90();
			break;
		}
		listener->FUN_14210ec90();
	}
	FUN_141b10bf0(&DAT_1465774b0);
}
}   // namespace f4m_142046050

// @f4 0x142046110
namespace f4m_142046110 {
extern char DAT_1465774b0;      // lock
void FUN_141b10930(void* lock);
void FUN_141b10bf0(void* lock);

void FUN_14210ebf0(void* object) throw();
void FUN_14210ec90(void* object) throw();

class Listener_142046110
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual bool Accepts(uint32_t type, void* data);        // 0x38
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Notify(void* data);                        // 0x88
};

struct HeldListener_142046110
{
    HeldListener_142046110(Listener_142046110* listener) : listener(listener)
    {
        if (listener)
            FUN_14210ebf0(listener);
    }
    ~HeldListener_142046110() { FUN_14210ec90(listener); }

    Listener_142046110* listener;
};

struct Event_142046110
{
    bool* handled;      // 0x00
    void* data;         // 0x08
};

class Dispatcher_142046110
{
public:
    void FUN_142046110(Event_142046110* event);

    char pad00[0x190];
    Listener_142046110** listeners;     // 0x190
    char pad198[0x8];
    uint32_t count;                     // 0x1A0

    Listener_142046110** begin() { return count == 0 ? 0 : listeners; }
    Listener_142046110** end() { return count == 0 ? 0 : listeners + count; }
};

void Dispatcher_142046110::FUN_142046110(Event_142046110* event)
{
    FUN_141b10930(&DAT_1465774b0);
    Listener_142046110** it = begin();
    Listener_142046110** last = end();
    for (; it != last; ++it)
    {
        if (*it)
            FUN_14210ebf0(*it);
        Listener_142046110* listener = *it;
        if (listener->Accepts(3, event->data))
        {
            *event->handled = true;
            listener->Notify(event->data);
        }
        FUN_14210ec90(listener);
    }
    FUN_141b10bf0(&DAT_1465774b0);
}
}   // namespace f4m_142046110

// @f4 0x1420461d0
namespace f4m_1420461d0 {
class BSFixedString;

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
};

namespace Scaleform {
class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    void AddRef();
    void Release();
};
}

class IMenu : public Scaleform::RefCountVImpl {
public:
    virtual ~IMenu();
    virtual void MenuSlot1();
    virtual void MenuSlot2();
    virtual void MenuSlot3();
    virtual void MenuSlot4();
    virtual void MenuSlot5();
    virtual void Render();
    virtual bool ShouldRender(int stage, const BSFixedString& name);
    void DisplayMenu(bool);
};

struct MenuStack {
    IMenu** entries;
    uint64_t allocation;
    uint32_t count;

    bool empty() const { return count == 0; }
    IMenu** begin() const { return empty() ? 0 : entries; }
    IMenu** end() const { return empty() ? 0 : entries + count; }
};

class UI {
public:
    unsigned char state[0x190];
    MenuStack menus;
};

class BSScaleformRenderer {
public:
    void BeginScene();
    void EndScene();
};

struct ScaleformManager {
    unsigned char state[0x18];
    BSScaleformRenderer* renderer;
};

extern ScaleformManager* DAT_1458de410;
extern BSReadWriteLock DAT_1465774b0;
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];
extern void FUN_142b57d10();
extern void FUN_141b41d40(BSFixedString*, const char*);
extern "C" int atexit(void (*callback)());

void FUN_1420461d0(UI* ui)
{
    DAT_1465774b0.LockForRead();
    for (IMenu** menu = ui->menus.begin(), **end = ui->menus.end(); menu != end; ++menu) {
        if (*menu)
            (*menu)->AddRef();
        IMenu* item = *menu;
        if ((DAT_1458d4178 & 1) == 0) {
            DAT_1458d4178 |= 1;
            FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
            atexit(FUN_142b57d10);
        }
        if (item->ShouldRender(5, DAT_1458d4170)) {
            DAT_1458de410->renderer->BeginScene();
            item->DisplayMenu(false);
            DAT_1458de410->renderer->EndScene();
        }
        item->Release();
    }
    DAT_1465774b0.UnlockRead();
}
}   // namespace f4m_1420461d0

// @f4 0x1420462d0
namespace f4m_1420462d0 {
class BSFixedString;

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
};

namespace Scaleform {
class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    void AddRef();
    void Release();
};
}

class IMenu : public Scaleform::RefCountVImpl {
public:
    virtual ~IMenu();
    virtual void MenuSlot1();
    virtual void MenuSlot2();
    virtual void MenuSlot3();
    virtual void MenuSlot4();
    virtual void MenuSlot5();
    virtual void Render();
    virtual bool ShouldRender(int stage, const BSFixedString& name);
    bool IsMenuDisplayEnabled() const;
};

struct MenuStack {
    IMenu** entries;
    uint64_t allocation;
    uint32_t count;

    bool empty() const { return count == 0; }
    IMenu** begin() const { return empty() ? 0 : entries; }
    IMenu** end() const { return empty() ? 0 : entries + count; }
};

class UI {
public:
    unsigned char state[0x190];
    MenuStack menus;
};

extern BSReadWriteLock DAT_1465774b0;
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];
extern void FUN_142b57d10();
extern void FUN_141b41d40(BSFixedString*, const char*);
extern "C" int atexit(void (*callback)());

void FUN_1420462d0(UI* ui)
{
    DAT_1465774b0.LockForRead();
    for (IMenu** menu = ui->menus.begin(), **end = ui->menus.end(); menu != end; ++menu) {
        if (*menu)
            (*menu)->AddRef();
        IMenu* item = *menu;
        if ((DAT_1458d4178 & 1) == 0) {
            DAT_1458d4178 |= 1;
            FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
            atexit(FUN_142b57d10);
        }
        if (item->ShouldRender(6, DAT_1458d4170) && item->IsMenuDisplayEnabled())
            item->Render();
        item->Release();
    }
    DAT_1465774b0.UnlockRead();
}
}   // namespace f4m_1420462d0

// @f4 0x1420463c0
namespace f4m_1420463c0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_1420463c0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1420463c0

// @f4 0x142046410
namespace f4m_142046410 {
// src: PC_PDB_2019 0x142046410
// FindFirstGreaterThanSorted<Scaleform::Ptr<IMenu>,int (Scaleform::Ptr<IMenu> const&,Scaleform::Ptr<IMenu> const&),BSTArrayHeapAllocator,Scaleform::Ptr<IMenu> >

class IMenu;

namespace Scaleform {
template <class T>
class Ptr {
public:
    T* pObject;
};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* QBuffer() const { return static_cast<const T*>(Allocator::data); }
    unsigned int QSize() const { return BSTArrayBase::size; }
    const T& operator[](uint32_t aiIndex) const { return *(QBuffer() + aiIndex); }
};

typedef int IMenuCompare(const Scaleform::Ptr<IMenu>&, const Scaleform::Ptr<IMenu>&);

template <class T, class Functor, class Allocator, class V>
unsigned int FindFirstGreaterThanSorted(const BSTArray<T, Allocator>& arArray, const V& arValue, Functor& arFunctor);

template <>
unsigned int FindFirstGreaterThanSorted<Scaleform::Ptr<IMenu>, IMenuCompare, BSTArrayHeapAllocator, Scaleform::Ptr<IMenu> >(
    const BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator>& arArray, const Scaleform::Ptr<IMenu>& arValue, IMenuCompare& arFunctor)
{
    unsigned int uiResult = 0xFFFFFFFF;
    unsigned int uiSize = arArray.QSize();
    if (uiSize != 0) {
        unsigned int uiLow = 0;
        unsigned int uiHigh = uiSize - 1;
        while (uiLow != uiHigh) {
            unsigned int uiMid = uiLow + ((uiHigh - uiLow) >> 1);
            if (arFunctor(arValue, arArray[uiMid]) < 0) {
                if (uiMid <= uiLow)
                    break;
                uiHigh = uiMid - 1;
            } else {
                uiLow = uiMid + 1;
            }
        }
        if (arFunctor(arValue, arArray[uiLow]) < 0) {
            uiResult = uiLow;
        } else if (uiLow == arArray.QSize() - 1) {
            uiResult = 0xFFFFFFFF;
        } else {
            uiResult = uiLow + 1;
        }
    }
    return uiResult;
}
}   // namespace f4m_142046410

// @f4 0x1420464d0
namespace f4m_1420464d0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    unsigned int GetSize() const { return size; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(Allocator::data)[auiIndex]; }

    // The index of the first element equal to arItem, or -1.
    unsigned int GetItemIndex(const T& arItem) const
    {
        unsigned int uiIndex = (unsigned int)-1;
        for (unsigned int i = 0; i < GetSize() && uiIndex == (unsigned int)-1; ++i)
        {
            if ((*this)[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs)
{
    return arLhs.pData == arRhs.pData;
}

// src: modding community (IMenu: the menu name at 0x50)
class IMenu
{
public:
    virtual ~IMenu();

    char cData[0x48];
    BSFixedString strMenuName;
};

namespace Scaleform
{
    // src: Scaleform (Ptr: a counted pointer)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }

        T* pObject;
    };
}

// The lambda in UI::GetMenuOpen that tests the open menus against a list of names.
class lambda_6c28e7ae4a850ec095e8f337ba7df0a8
{
public:
    BSContainer::ForEachResult operator()(const Scaleform::Ptr<IMenu>& arspMenu) const
    {
        const BSFixedString& rName = arspMenu->strMenuName;
        const BSTArray<BSFixedString>& rNames = rMenuNames;
        rbOpen = rNames.GetItemIndex(rName) != (unsigned int)-1;
        return rbOpen ? BSContainer::Stop : BSContainer::Continue;
    }

    bool& rbOpen;
    const BSTArray<BSFixedString>& rMenuNames;
};

// Visits the elements until the functor stops.
// src: PC_PDB_2019 0x1420464d0
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<Scaleform::Ptr<IMenu> >::ForEach<lambda_6c28e7ae4a850ec095e8f337ba7df0a8>(
    lambda_6c28e7ae4a850ec095e8f337ba7df0a8& functor);
}   // namespace f4m_1420464d0

// @f4 0x1420465c0
namespace f4m_1420465c0 {
extern "C" void FUN_14210f2b0(void* obj);
struct _1420465c0_Entry {
    uint64_t key;
    void* val;
    uint64_t pad10[2];
    _1420465c0_Entry* next;
};

struct _1420465c0_Iter {
    _1420465c0_Entry* cur;
    _1420465c0_Entry* end;

    _1420465c0_Iter(_1420465c0_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _1420465c0_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _1420465c0_Entry* entries;

    _1420465c0_Iter Begin() const {
        return _1420465c0_Iter(entries, cap);
    }

    _1420465c0_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x1420465c0
void _1420465c0_TraverseEntries(_1420465c0_Table* table) {
    _1420465c0_Iter it = table->Begin();
    _1420465c0_Entry* end = table->End();
    while (it.cur != end) {
        if (it.cur->val) {
            FUN_14210f2b0(it.cur->val);
        }
        it.Advance();
    }
}
}   // namespace f4m_1420465c0

// @f4 0x142046650
namespace f4m_142046650 {
struct _142046650_Entry {
    uint64_t key;
    uint64_t pad08[2];
    void (*cb)();
    _142046650_Entry* next;
};

struct _142046650_Iter {
    _142046650_Entry* cur;
    _142046650_Entry* end;

    _142046650_Iter(_142046650_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _142046650_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _142046650_Entry* entries;

    _142046650_Iter Begin() const {
        return _142046650_Iter(entries, cap);
    }

    _142046650_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x142046650
void _142046650_TraverseEntries(_142046650_Table* table) {
    _142046650_Iter it = table->Begin();
    _142046650_Entry* end = table->End();
    while (it.cur != end) {
        if (it.cur->cb) {
            it.cur->cb();
        }
        it.Advance();
    }
}
}   // namespace f4m_142046650

// @f4 0x1420466e0
namespace f4m_1420466e0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->pData); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->pData) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A registered menu.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (0x18 bytes)
struct UIMenuEntry {
    uint64_t data[3];
};

// A hash table: menu names to menu entries.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class MenuTable {
public:
    struct Entry {
        BSFixedString key;
        UIMenuEntry value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<`anonymous_namespace'::CloseAllMenusFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_1420466e0(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace {
// Closes each menu.  src: modding community (Buffout 4 PDB, name)
struct CloseAllMenusFunctor {
    // CloseAllMenusFunctor::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult FUN_142047f80(BSFixedString& key, UIMenuEntry& value);

    BSContainer::ForEachResult operator()(BSFixedString& key, UIMenuEntry& value) { return FUN_142047f80(key, value); }
};
}

// Calls the functor on each used entry until it says to stop.
template <>
void MenuTable::FUN_1420466e0<CloseAllMenusFunctor>(CloseAllMenusFunctor& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1420466e0

// @f4 0x142046780
namespace f4m_142046780 {
// src: PC_PDB_2019 0x142046780
namespace Scaleform
{
    class RefCountVImpl
    {
    public:
        void FUN_14210ebf0(); // RefCountVImpl::AddRef
        void FUN_14210ec90(); // RefCountVImpl::Release
    };
}

class BSFixedString
{
public:
    void* pData;
    bool operator==(const BSFixedString& o) const { return pData == o.pData; }
};

struct UIMenuEntry
{
    Scaleform::RefCountVImpl* pMenu;
    void* pCreate;
    unsigned __int64 uiFlags;
    UIMenuEntry& operator=(const UIMenuEntry& o)
    {
        if (o.pMenu)
            o.pMenu->FUN_14210ebf0();
        if (pMenu)
            pMenu->FUN_14210ec90();
        pMenu = o.pMenu;
        pCreate = o.pCreate;
        uiFlags = o.uiFlags;
        return *this;
    }
};

struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S> struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S, class H, class A, int N> struct BSTScatterTableTraits {};

template <class Traits> class BSTScatterTableKernel;

template <class K, class V, class S, class H, class A, int N>
class BSTScatterTableKernel<BSTScatterTableTraits<K, V, S, H, A, N> >
{
public:
    typedef BSTScatterTableEntry<K, V, S> Entry;
    unsigned int pad00;
    unsigned int uiCapacity;   // +0x04
    unsigned int uiFree;
    unsigned int uiGood;
    Entry* pSentinel;          // +0x10
    template <class T> bool GetAt(const Entry* apTable, unsigned int auiHashValue, const K& aKey, T& aValue) const;
};

template <class K, class V, class S, class H, class A, int N>
template <class T>
bool BSTScatterTableKernel<BSTScatterTableTraits<K, V, S, H, A, N> >::GetAt(const Entry* apTable, unsigned int auiHashValue, const K& aKey, T& aValue) const
{
    const Entry* pFound = 0;
    if (apTable)
    {
        const Entry* p = &apTable[auiHashValue & (uiCapacity - 1)];
        if (p && p->pNext)
        {
            do
            {
                if (p->key == aKey)
                {
                    pFound = p;
                    break;
                }
                p = p->pNext;
            } while (p && p != pSentinel);
        }
    }
    bool bFound = pFound != 0;
    if (bFound)
        aValue = pFound->value;
    return bFound;
}

typedef BSTScatterTableTraits<BSFixedString, UIMenuEntry, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, BSTScatterTableDefaultKVStorage> >, 8> Traits_142046780;
template bool BSTScatterTableKernel<Traits_142046780>::GetAt<UIMenuEntry>(const BSTScatterTableEntry<BSFixedString, UIMenuEntry, BSTScatterTableDefaultKVStorage>*, unsigned int, const BSFixedString&, UIMenuEntry&) const;
}   // namespace f4m_142046780

// @f4 0x142046830
namespace f4m_142046830 {
// The same machine code as IsInArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate>*>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator>&,BSTEventSink<MovementMessageUpdateRequestImmediate>*&,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>&) (0x14001d910); the declarations below are named after that copy's types.

struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTEventSink<MovementMessageUpdateRequestImmediate>*>: tells whether two items are the same.
struct BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor {
    bool operator()(const BSTEventSinkMovementMessageUpdateRequestImmediate* a, const BSTEventSinkMovementMessageUpdateRequestImmediate* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_142046830(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& array, BSTEventSinkMovementMessageUpdateRequestImmediate*& key, BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_142046830

// @f4 0x142046890
namespace f4m_142046890 {
// The same machine code as IsInArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate>*>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator>&,BSTEventSink<MovementMessageUpdateRequestImmediate>*&,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>&) (0x14001d910); the declarations below are named after that copy's types.

struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTEventSink<MovementMessageUpdateRequestImmediate>*>: tells whether two items are the same.
struct BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor {
    bool operator()(const BSTEventSinkMovementMessageUpdateRequestImmediate* a, const BSTEventSinkMovementMessageUpdateRequestImmediate* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_142046890(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& array, BSTEventSinkMovementMessageUpdateRequestImmediate*& key, BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_142046890

// @f4 0x1420468f0
namespace f4m_1420468f0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x4];
    int m4;
    int m8;
    int mc;
    uint8_t pad10[0x10];
    void* m20;
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8;
    uint8_t pad10[0x10];
    void* m20;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f450(void*, void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b41e60(void*);
void FUN_14210ec90(void*);

void FUN_1420468f0(Object* apArg1, void* apArg2, unsigned char apArg3)
{
    Object2* pTable = (Object2*)apArg1->m20;
    void* zero = nullptr;
    if (pTable != nullptr)
    {
        uint32_t count = (uint32_t)apArg1->m4;
        if (count != 0)
        {
            do
            {
                --count;
                if (pTable->m20 != zero)
                {
                    ((void (*)(void*, void*))apArg2)(pTable, (uint8_t*)pTable + 8);
                    (&pTable->m20)[0] = zero;
                    if (pTable->m8 != nullptr)
                    {
                        FUN_14210ec90(pTable->m8);
                    }
                    FUN_141b41e60(pTable);
                }
                pTable = (Object2*)((uint8_t*)pTable + 0x28);
            } while (count != 0);
        }
        if (apArg3 != 0)
        {
            Object2* block = (Object2*)apArg1->m20;
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, block, 0);
            apArg1->m4 = 0;
            apArg1->m20 = zero;
        }
    }
    else
    {
        apArg1->m4 = 0;
    }
    int value = apArg1->m4;
    apArg1->m8 = value;
    apArg1->mc = value;
}
}   // namespace f4m_1420468f0

// @f4 0x1420469e0
namespace f4m_1420469e0 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145adc510;
extern Owner* DAT_1458cec18;
extern Pool DAT_145adc520;
Owner* FUN_1412b8890(Pool* pool, Part* part);
void FUN_142048df0(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_1420469e0(Item* item)
{
    if (!DAT_145adc510)
        DAT_145adc510 = FUN_1412b8890(&DAT_145adc520, &DAT_1458cec18->part);
    FUN_142048df0(&DAT_145adc510->part, item);
}
}   // namespace f4m_1420469e0

// @f4 0x142046a30
namespace f4m_142046a30 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a600f8;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a60100;
Owner* FUN_140a024a0(Pool* pool, Part* part);
void FUN_1420490f0(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_142046a30(Item* item)
{
    if (!DAT_145a600f8)
        DAT_145a600f8 = FUN_140a024a0(&DAT_145a60100, &DAT_1458cec18->part);
    FUN_1420490f0(&DAT_145a600f8->part, item);
}
}   // namespace f4m_142046a30

// @f4 0x142046c10
namespace f4m_142046c10 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_142049dd0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_142046a80(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_142046c10(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_142046a80(table, table->entries, keyHash, key, value, extra)) {
        FUN_142049dd0(table);
    }
}
}   // namespace f4m_142046c10

// @f4 0x142046ca0
namespace f4m_142046ca0 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_142046ca0(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_142046ca0

// @f4 0x142046cc0
namespace f4m_142046cc0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_142046cc0: construct the array allocator and base, then return it.
void* FUN_142046cc0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_142046cc0

// @f4 0x142046ce0
namespace f4m_142046ce0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_142046ce0: construct the array allocator and base, then return it.
void* FUN_142046ce0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_142046ce0

// @f4 0x142046d00
namespace f4m_142046d00 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_142046d00: construct the array allocator and base, then return it.
void* FUN_142046d00(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_142046d00

// @f4 0x142046d20
namespace f4m_142046d20 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_142046d20: construct the array allocator and base, then return it.
void* FUN_142046d20(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_142046d20

// @f4 0x142046d40
namespace f4m_142046d40 {
extern "C" {
    void FUN_141b10d00(void* param);
}

struct TargetObject {
    uint32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
    uint64_t unk_field_43;
    uint64_t unk_field_44;
    uint64_t unk_field_45;
    uint64_t unk_field_46;
    uint64_t unk_field_47;
    uint64_t unk_field_48;
    uint64_t unk_field_49;
    uint64_t unk_field_50;
    uint64_t unk_field_51;
    uint64_t unk_field_52;
    uint64_t unk_field_53;
    uint64_t unk_field_54;
    uint64_t unk_field_55;
    uint64_t unk_field_56;
    uint64_t unk_field_57;
    uint64_t unk_field_58;
    uint64_t unk_field_59;
    uint64_t unk_field_60;
    uint64_t unk_field_61;
    uint64_t unk_field_62;
    uint64_t unk_field_63;
    uint64_t unk_field_64;
    uint32_t unk_field_65;
};

TargetObject* FUN_142046d40(TargetObject* self) {
    self->unk_field_0 = 0x80000000;
    FUN_141b10d00((uint8_t*)self + 0x208);
    return self;
}
}   // namespace f4m_142046d40

// @f4 0x142046eb0
namespace f4m_142046eb0 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists142046EB0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists142046EB0();
};

// Starts unlocked with empty lists.
LockedLists142046EB0::LockedLists142046EB0() : flag(false)
{
}
}   // namespace f4m_142046eb0

// @f4 0x142046f20
namespace f4m_142046f20 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists142046F20 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists142046F20();
};

// Starts unlocked with empty lists.
LockedLists142046F20::LockedLists142046F20() : flag(false)
{
}
}   // namespace f4m_142046f20

// @f4 0x142046f90
namespace f4m_142046f90 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists142046F90 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists142046F90();
};

// Starts unlocked with empty lists.
LockedLists142046F90::LockedLists142046F90() : flag(false)
{
}
}   // namespace f4m_142046f90
