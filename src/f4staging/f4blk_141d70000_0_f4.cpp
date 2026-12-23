// src/f4staging/f4blk_141d70000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141d70b30
namespace f4m_141d70b30 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" __declspec(thread) bool DAT_146a8d539;

class NiObjectNET;
class NiAVObject;
class bhkWorld;
class bhkNPCollisionObject;

class BSXFlags
{
public:
    static BSXFlags* Find(NiObjectNET* apObject);

    char pad[0x18];
    int iFlags;
};

class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockRead();
    void UnlockWrite();

private:
    unsigned int uiOwner;
    unsigned int uiCount;
};

class hknpBSWorld
{
public:
    char pad[0x6d8];
    BSReadWriteLock WorldLock;
};

class bhkWorld
{
public:
    bool AddObjectsAndMoveController(NiAVObject* apObject, NiAVObject* apRoot);

    char pad[0x60];
    hknpBSWorld* spWorldNP;
};

struct NPCollisionObjectVTable
{
    void* pInheritedMethods[46];
    void (*AddToWorld)(bhkNPCollisionObject*, bhkWorld&);
};

class bhkNPCollisionObject
{
public:
    void AddToWorld(bhkWorld& arWorld)
    {
        pVTable->AddToWorld(this, arWorld);
    }

private:
    const NPCollisionObjectVTable* pVTable;
};

class BSMemoryContextScope
{
public:
    explicit BSMemoryContextScope(uint32_t auiContext) : uiOldContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = auiContext;
    }

    ~BSMemoryContextScope() { DAT_146a8c9c0 = uiOldContext; }

private:
    uint32_t uiOldContext;
};

class bhkWorldWriteLocker
{
public:
    explicit bhkWorldWriteLocker(hknpBSWorld* apWorld) : pWorld(apWorld), eMode(Write)
    {
        if (!DAT_146a8d539)
        {
            if (pWorld)
                pWorld->WorldLock.LockForWrite();
        }
        else
        {
            pWorld = 0;
            eMode = None;
        }
    }

    ~bhkWorldWriteLocker()
    {
        if (pWorld)
        {
            if (eMode == Read)
                pWorld->WorldLock.UnlockRead();
            else
                pWorld->WorldLock.UnlockWrite();
        }
    }

private:
    enum Mode { Read, Write, None };
    hknpBSWorld* pWorld;
    Mode eMode;
};

class BSTObjectArenaScrapAllocBase
{
public:
    BSTObjectArenaScrapAllocBase();

private:
    void* pAllocator;
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase
{
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena : public Alloc
{
    struct Page
    {
        T aItems[N];
        Page* pNext;
    };

public:
    struct iterator
    {
        iterator(T* apCurrent, Page* apPage) : pCurrent(apCurrent), pPage(apPage) {}
        bool operator!=(const iterator& arOther) const { return pCurrent != arOther.pCurrent; }

        iterator& operator++()
        {
            T* pPageEnd = pPage->aItems + N;
            ++pCurrent;
            if (pCurrent >= pPageEnd)
            {
                pPage = pPage->pNext;
                if (pPage)
                    pCurrent = pPage->aItems;
            }
            return *this;
        }

        T& operator*() const { return *pCurrent; }
        T* pCurrent;
        Page* pPage;
    };

    BSTObjectArena() : pHead(0), ppTail(&pHead), pTail(0), pFree(0), pEnd(0), pBegin(0), uiSize(0) {}
    ~BSTObjectArena();

    __forceinline iterator end() const
    {
        T* p = pEnd;
        if (pTail && p >= pTail->aItems + N && pTail->pNext)
            p = pTail->pNext->aItems;
        return iterator(p, 0);
    }

    __forceinline iterator begin() const
    {
        return pBegin == pEnd ? end() : iterator(pHead ? pBegin : 0, pHead);
    }

private:
    Page* pHead;
    Page** ppTail;
    Page* pTail;
    Page* pFree;
    T* pEnd;
    T* pBegin;
    unsigned int uiSize;
};

typedef BSTObjectArena<bhkNPCollisionObject*, BSTObjectArenaScrapAlloc, 32> CollisionObjectArena;

struct MoveControllerVisitor
{
    CollisionObjectArena& colObjA;
    bhkWorld* pWorld;
    unsigned int& objectGroup;
    bool& firstColObject;
    NiAVObject*& pRoot;
};

extern "C" int FUN_141d75f20(NiAVObject* apRoot, const MoveControllerVisitor& arVisitor);

// src: PC_PDB_2019 0x141d70b30
bool bhkWorld::AddObjectsAndMoveController(NiAVObject* apObject, NiAVObject* apRoot)
{
    BSMemoryContextScope context(0x36);
    if (apObject && apRoot)
    {
        BSXFlags* pFlags = BSXFlags::Find(reinterpret_cast<NiObjectNET*>(apRoot));
        const int iAdd = pFlags ? pFlags->iFlags & 2 : 0;
        if (iAdd)
        {
            bhkWorldWriteLocker worldLock(spWorldNP);
            bool firstColObject = true;
            unsigned int objectGroup = 0;
            CollisionObjectArena colObjA;
            MoveControllerVisitor visitor = { colObjA, this, objectGroup, firstColObject, apRoot };
            FUN_141d75f20(apRoot, visitor);

            for (bhkNPCollisionObject* pCollision : colObjA)
                pCollision->AddToWorld(*this);
        }
    }
    return false;
}
}   // namespace f4m_141d70b30
