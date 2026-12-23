// src/f4staging/f4blk_142040000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x142042340
namespace f4m_142042340 {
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

enum UI_DEPTH_PRIORITY
{
};

// src: PC_PDB_2019 (IMenu: its depth priority at 0x64)
class IMenu : public Scaleform::RefCountVImpl
{
public:
    char cData10[0x54];
    unsigned char ucDepthPriority;   // 0x64
};

extern BSReadWriteLock DAT_1465774b0;   // UI::menuStackLock

// src: PC_PDB_2019 (UI: the open menus at 0x190)
class UI
{
public:
    void GetTopMenu(Scaleform::Ptr<IMenu>& aspMenu, UI_DEPTH_PRIORITY aeIgnorePriority);

    char cData[0x190];
    BSTArray<Scaleform::Ptr<IMenu> > menuStack;
};

// The topmost open menu whose depth priority is below the given one (none when there is no such menu).
// src: PC_PDB_2019 0x142042340
void UI::GetTopMenu(Scaleform::Ptr<IMenu>& aspMenu, UI_DEPTH_PRIORITY aeIgnorePriority)
{
    BSAutoReadLock kLock(&DAT_1465774b0);
    aspMenu = 0;
    for (BSTArrayReverseIterator<Scaleform::Ptr<IMenu> > it = menuStack.rbegin(); !aspMenu.GetPtr() && it != menuStack.rend(); ++it)
    {
        if ((*it)->ucDepthPriority < aeIgnorePriority)
            aspMenu = *it;
    }
}
}   // namespace f4m_142042340
