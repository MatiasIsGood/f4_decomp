// src/f4staging/f4blk_142040000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSFixedString.h"
#include "BSSpinLock.h"

// @f4 0x142045010
namespace f4m_142045010 {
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

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }
    bool empty() const { return size == 0; }
};

class IMenu;

namespace Scaleform
{
    // src: Scaleform (Ptr: a counted pointer)
    template <class T>
    class Ptr
    {
    public:
        bool operator==(const T* apObject) const { return pObject == apObject; }

        T* pObject;
    };
}

extern BSReadWriteLock DAT_1465774b0;   // UI::menuStackLock

// src: PC_PDB_2019 (UI: the open menus at 0x190)
class UI
{
protected:
    bool GetMenuOpen(IMenu* apMenu, BSTArrayIterator<Scaleform::Ptr<IMenu> >& arIter);

public:
    char cData[0x190];
    BSTArray<Scaleform::Ptr<IMenu> > menuStack;
};

// Whether the menu is open; if it is, the iterator is set to it.
// src: PC_PDB_2019 0x142045010
bool UI::GetMenuOpen(IMenu* apMenu, BSTArrayIterator<Scaleform::Ptr<IMenu> >& arIter)
{
    BSAutoReadLock kLock(&DAT_1465774b0);
    bool bFound = false;
    for (BSTArrayIterator<Scaleform::Ptr<IMenu> > it = menuStack.begin(); !bFound && !menuStack.empty() && it != menuStack.end(); ++it)
    {
        if (*it == apMenu)
        {
            arIter = it;
            bFound = true;
        }
    }
    return bFound;
}
}   // namespace f4m_142045010

// @f4 0x1420458d0
namespace f4m_1420458d0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;
class IMenu;

// Scaleform::RefCountVImpl::AddRef.  src: PC_PDB_2019 0x14210ebf0
void FUN_14210ebf0(IMenu* apMenu);

// src: f4decomp_symbols.json (BSTArrayBase::BSTArrayBase, BSTArrayBase::InitialReserve)
void FUN_141b10d00(BSTArrayBase* base) throw();

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(nullptr), pBuffer(nullptr), uiAllocSize(0) {}

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1420458d0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

bool FUN_141b10d50(BSTArrayBase* base, Unknown1420458d0Functor& functor, uint32_t count, uint32_t itemSize);

namespace Scaleform {
// A counted reference to a menu.  src: PC_PDB_2019 (Scaleform::Ptr)
template <class C>
class Ptr {
public:
    Ptr(const Ptr& aSrc)
    {
        if (aSrc.pObject) {
            FUN_14210ebf0(aSrc.pObject);
        }
        pObject = aSrc.pObject;
    }

    C* pObject;
};
}

typedef Scaleform::Ptr<IMenu> Unknown1420458d0MenuPtr;

// A position in a BSTArray of menus.
class Unknown1420458d0Iterator {
public:
    explicit Unknown1420458d0Iterator(const Unknown1420458d0MenuPtr* item) : item(item) {}
    const Unknown1420458d0MenuPtr*& Get() { return item; }
    const Unknown1420458d0MenuPtr& operator*() const { return *item; }
    Unknown1420458d0Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown1420458d0Iterator& other) const { return item != other.item; }

    const Unknown1420458d0MenuPtr* item;
};

// A BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator>.
class Unknown1420458d0HeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown1420458d0Iterator begin() const
    {
        const Unknown1420458d0MenuPtr* first = nullptr;
        if (size) {
            first = static_cast<const Unknown1420458d0MenuPtr*>(data);
        }
        return Unknown1420458d0Iterator(first);
    }
    Unknown1420458d0Iterator end() const
    {
        const Unknown1420458d0MenuPtr* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const Unknown1420458d0MenuPtr*>(data) + size;
        }
        return Unknown1420458d0Iterator(last);
    }
};

// A BSTArray<Scaleform::Ptr<IMenu>, BSScrapArrayAllocator>.  src: PC_PDB_2019 (layout)
class Unknown1420458d0ScrapArray : public BSScrapArrayAllocator {
public:
    void InitialReserve(uint32_t count)
    {
        Unknown1420458d0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        FUN_141b10d50(&base, functor, count, sizeof(Unknown1420458d0MenuPtr));
    }

    void Add(const Unknown1420458d0MenuPtr& arItem)
    {
        Unknown1420458d0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), uiAllocSize, sizeof(Unknown1420458d0MenuPtr));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<Unknown1420458d0MenuPtr*>(pBuffer) + index) Unknown1420458d0MenuPtr(arItem);
        }
    }

    // Builds the array as a copy of a heap array.  src: PC_PDB_2019 0x1420458d0 (converting constructor)
    Unknown1420458d0ScrapArray* FUN_1420458d0(const Unknown1420458d0HeapArray& aCopy);

    BSTArrayBase base;
};

Unknown1420458d0ScrapArray* Unknown1420458d0ScrapArray::FUN_1420458d0(const Unknown1420458d0HeapArray& aCopy)
{
    pScrapHeap = nullptr;
    pBuffer = nullptr;
    uiAllocSize = 0;
    FUN_141b10d00(&base);
    InitialReserve(aCopy.size);
    for (auto& item : aCopy) {
        Add(item);
    }
    return this;
}
}   // namespace f4m_1420458d0

// @f4 0x142045a10
namespace f4m_142045a10 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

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

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Removes elements and fills the gap with the last ones.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMoveCount = uiTail < auiCount ? uiTail : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(F& aFunctor, bool abRemoveFast);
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
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }
        T* operator->() const { return pObject; }

        T* pObject;
    };
}

// src: PC_PDB_2019 (IMenu)
class IMenu : public Scaleform::RefCountVImpl
{
public:
    virtual void unresolved_vfunc_1();    // slot 1 (+0x8)
    virtual void unresolved_vfunc_2();    // slot 2 (+0x10)
    virtual void unresolved_vfunc_3();    // slot 3 (+0x18)
    virtual void unresolved_vfunc_4();    // slot 4 (+0x20)
    virtual void unresolved_vfunc_5();    // slot 5 (+0x28)
    virtual void unresolved_vfunc_6();    // slot 6 (+0x30)
    virtual void unresolved_vfunc_7();    // slot 7 (+0x38)
    virtual void unresolved_vfunc_8();    // slot 8 (+0x40)
    virtual void unresolved_vfunc_9();    // slot 9 (+0x48)
    virtual void unresolved_vfunc_10();   // slot 10 (+0x50)
    virtual void unresolved_vfunc_11();   // slot 11 (+0x58)
    virtual void unresolved_vfunc_12();   // slot 12 (+0x60)
};

// The lambda that calls a virtual of every menu and removes it.
class lambda_9442a515b248f98a0933759081dda7a4
{
public:
    BSContainer::ForEachResult operator()(const Scaleform::Ptr<IMenu>& arspMenu, bool& rbRemove) const
    {
        arspMenu->unresolved_vfunc_12();
        rbRemove = true;
        return BSContainer::Continue;
    }
};

// Removes the elements the functor marks, until the functor stops.
// src: PC_PDB_2019 0x142045a10
template <class T, class Allocator>
template <class F>
void BSTArray<T, Allocator>::ConditionalRemove(F& aFunctor, bool abRemoveFast)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    BSTArrayIterator<T> it = begin();
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}

template void BSTArray<Scaleform::Ptr<IMenu> >::ConditionalRemove<lambda_9442a515b248f98a0933759081dda7a4>(
    lambda_9442a515b248f98a0933759081dda7a4& aFunctor, bool abRemoveFast);
}   // namespace f4m_142045a10

// @f4 0x142045ba0
namespace f4m_142045ba0 {
namespace Scaleform
{
	class RefCountVImpl
	{
	public:
		virtual ~RefCountVImpl();

		// RefCountVImpl::AddRef (src: PC_PDB_2019); not in the shared symbol map yet, so called by its address name.
		void FUN_14210ebf0();

		volatile int RefCount;
	};

	template <class C>
	class Ptr
	{
	public:
		Ptr(const Ptr& arSource)
		{
			if (arSource.pObject)
			{
				arSource.pObject->FUN_14210ebf0();
			}
			pObject = arSource.pObject;
		}

		C* pObject;
	};
}

class IMenu : public Scaleform::RefCountVImpl
{
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
private:
	template <class A0>
	void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0);
};

// src: PC_PDB_2019 0x142045ba0
template <class T, class Allocator>
template <class A0>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0)
{
	T* item = static_cast<T*>(this->data) + aiStartIndex;
	for (unsigned int i = 0; i < aiCount; ++i, ++item)
	{
		new (item) T(aP0);
	}
}

template void BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator>::ConstructItems<const Scaleform::Ptr<IMenu>&>(unsigned int aiStartIndex, unsigned int aiCount, const Scaleform::Ptr<IMenu>& aP0);
}   // namespace f4m_142045ba0

// @f4 0x142045cc0
namespace f4m_142045cc0 {
class BSReadWriteLock
{
public:
    void LockForRead();   // 0x141b10930
    void UnlockRead();    // 0x141b10bf0

    volatile uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { pLock->UnlockRead(); }

    BSReadWriteLock* pLock;
};

// Stand-ins for the unnamed BSFixedString::QEmptyString() static (0x1458d4170, guard 0x1458d4178, atexit stub 0x142b57d10).
extern BSFixedString DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern "C" void DAT_142b57d10();
extern const char DAT_142c4bb83[];
void FUN_141b41d40(BSFixedString* apString, const char* apText);   // BSFixedString::BSFixedString(const char*)

static inline const BSFixedString& QEmptyString()
{
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        atexit(DAT_142b57d10);
    }
    return DAT_1458d4170;
}

namespace Scaleform
{
    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void AddRef();
        void Release();

        volatile int RefCount;
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(const Ptr& aSrc)
        {
            if (aSrc.pObject)
                aSrc.pObject->AddRef();
            pObject = aSrc.pObject;
        }
        ~Ptr() { if (pObject) pObject->Release(); }
        C* operator->() const { return pObject; }

        C* pObject;
    };
}

class IMenu : public Scaleform::RefCountVImpl
{
public:
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void AdvanceMovie();                                                   // 28
    virtual void vf30();
    virtual bool CanProcess(int aeType, const BSFixedString& arName);              // 38
    bool IsMenuDisplayEnabled() const;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator {
    public:
        iterator(T* ap) : p(ap) {}
        T& operator*() const { return *p; }
        T* operator->() const { return p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& o) const { return p != o.p; }
        bool operator==(const iterator& o) const { return p == o.p; }
        T* p;
    };
    uint32_t QSize() const { return size; }
    bool IsEmpty() const { return size == 0; }
    iterator begin() { return iterator(IsEmpty() ? 0 : (T*)this->data); }
    iterator end() { return iterator(IsEmpty() ? 0 : (T*)this->data + QSize()); }
};

class UI
{
public:
    void FUN_142045cc0(const struct RenderFunc& apfRenderFunc);

    char                                   pad000[0x190];
    BSTArray<Scaleform::Ptr<IMenu> >       MenuStack;   // 190
};

extern BSReadWriteLock DAT_1465774b0;   // UI menu stack lock

struct RenderFunc
{
    void operator()(const Scaleform::Ptr<IMenu>& aspMenu) const
    {
        if (aspMenu->CanProcess(1, QEmptyString()) && aspMenu->IsMenuDisplayEnabled())
            aspMenu->AdvanceMovie();
    }
};

// src: PC_PDB_2019 0x142045cc0
// UI::EnumerateMenuStack<<lambda_608bdc143fd963e60def85fc296b0e34> >
void UI::FUN_142045cc0(const RenderFunc& apfRenderFunc)
{
    BSAutoReadLock kLock(&DAT_1465774b0);
    for (Scaleform::Ptr<IMenu> spMenu : MenuStack)
        apfRenderFunc(spMenu);
}
}   // namespace f4m_142045cc0

// @f4 0x142045db0
namespace f4m_142045db0 {
namespace Scaleform
{
// src: PC_PDB_2019 (Scaleform::RefCountImplCore: vtable, then the count)
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

    int RefCount;   // 0x08
};

// src: PC_PDB_2019 (Scaleform::RefCountVImpl; AddRef 0x14210ebf0, Release 0x14210ec90)
class RefCountVImpl : public RefCountImplCore
{
public:
    void AddRef();
    void Release();
};

// src: Scaleform SDK (Ptr<C>: AddRef before the pointer is taken over, Release when it goes)
template <class C>
class Ptr
{
public:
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
    C* operator->() const { return pObject; }

    C* pObject;
};
}

// src: PC_PDB_2019 (IMenu; only the menu name and the stack-change notice are used here)
class IMenu : public Scaleform::RefCountVImpl
{
public:
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    // src: reasoned name (slot 9; GameMenuBase::OnMenuStackChanged 0x14210f550 takes the same arguments)
    virtual void OnMenuStackChanged(const BSFixedString& arTopMenuName, bool abPassesTopMenuTest);

    void* unk10;                         // 0x10
    void* unk18;                         // 0x18
    void* unk20;                         // 0x20
    void* unk28;                         // 0x28
    void* unk30;                         // 0x30
    void* unk38;                         // 0x38
    void* unk40;                         // 0x40
    BSFixedString CustomRendererName;    // 0x48
    BSFixedString MenuName;              // 0x50
};

// A position in an array.
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
};

// BSReadWriteLock.h layout, plus its members LockForRead 0x141b10930 / UnlockRead 0x141b10bf0 (the shared header is flag-only and declares no members yet)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;   // 0x0
    unsigned int uiLock;           // 0x4 (volatile in the PDB; left out as in the shared header)
};

class BSAutoReadLock   // src: reasoned (scoped read lock: LockForRead in the constructor, null-tested UnlockRead at the end)
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;   // 0x0
};

// the menu stack's lock (a static of the UI, no name in the map)
extern BSReadWriteLock DAT_1465774b0;

// The UI's bases (PC_PDB_2019 offsets), not used here.
class BSInputEventReceiver
{
public:
    void* unk00;   // 0x00
    void* unk08;   // 0x08
};

// (8 bytes in the PDB's UI layout: the next base starts at 0x18)
template <class T, class Op>
class BSTSingletonSDM
{
public:
    unsigned char unk00;   // not read here
};

struct BSTSingletonSDMOpStaticBuffer;

template <class T>
class BSTEventSink;

// src: PC_PDB_2019 (BSTEventSource<T>, 0x58)
template <class T>
class BSTEventSource
{
public:
    BSSpinLock mLock;                                     // 0x00
    BSTArray<BSTEventSink<T>*> pSinksA;                   // 0x08
    BSTArray<BSTEventSink<T>*> pPendingRegistersA;        // 0x20
    BSTArray<BSTEventSink<T>*> pPendingUnregistersA;      // 0x38
    unsigned char cNotifying;                             // 0x50
};

struct MenuOpenCloseEvent;
struct MenuModeChangeEvent;
struct MenuModeCounterChangedEvent;
struct TutorialEvent;

// src: PC_PDB_2019 (UI; only the menu stack is used here)
class UI : public BSInputEventReceiver, public BSTSingletonSDM<UI, BSTSingletonSDMOpStaticBuffer>, public BSTEventSource<MenuOpenCloseEvent>,
           public BSTEventSource<MenuModeChangeEvent>, public BSTEventSource<MenuModeCounterChangedEvent>, public BSTEventSource<TutorialEvent>
{
public:
    template <class F>
    void EnumerateMenuStack(const F& apfRenderFunc)
    {
        BSAutoReadLock kLock(&DAT_1465774b0);
        for (BSTArray<Scaleform::Ptr<IMenu> >::iterator it = MenuStack.begin(), itEnd = MenuStack.end(); it != itEnd; ++it)
        {
            Scaleform::Ptr<IMenu> spMenu(*it);
            apfRenderFunc(spMenu);
        }
    }

    BSTArray<BSFixedString> ReleasedMoviesA;      // 0x178
    BSTArray<Scaleform::Ptr<IMenu> > MenuStack;   // 0x190
};

static_assert(offsetof(UI, MenuStack) == 0x190, "MenuStack");

// src: PC_PDB_2019 (<lambda_714bde5306120dbcdb8cf2ecc49cc075>, UI.cpp: tells each menu the stack changed)
struct lambda_714bde5306120dbcdb8cf2ecc49cc075
{
    const BSFixedString& TopMenuName;   // 0x00
    bool& bPassesTopMenuTest;           // 0x08

    void operator()(const Scaleform::Ptr<IMenu>& aspMenu) const
    {
        if (aspMenu->MenuName.pData == TopMenuName.pData)
            bPassesTopMenuTest = true;
        aspMenu->OnMenuStackChanged(TopMenuName, bPassesTopMenuTest);
    }
};

// src: PC_PDB_2019 0x142045db0
template void UI::EnumerateMenuStack<lambda_714bde5306120dbcdb8cf2ecc49cc075>(const lambda_714bde5306120dbcdb8cf2ecc49cc075& apfRenderFunc);
}   // namespace f4m_142045db0
