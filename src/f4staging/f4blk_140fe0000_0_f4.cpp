// src/f4staging/f4blk_140fe0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSPointerHandle.h"
#include "MemoryManager.h"

// @f4 0x140fe03a0
namespace f4m_140fe03a0 {
// src: symbol map
struct BSTSmartPointerIntrusiveRefCount;

// src: symbol map
template <class T, class M = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* object = pPtr;
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0) {
            delete object;
        }
    }

    T* pPtr;
};

// src: RTTI
class BSPathingLocation;

// src: PC_PDB_2019 0x1424b34d0
class BSNavmesh {
public:
    virtual ~BSNavmesh();  // src: PC_PDB_2019 0x1424aca20

    bool ComputeNavMeshZForLocation(const NiPoint3& arLocation, float afAbove, float afBelow, float& arZ) const;  // src: PC_PDB_2019 0x1424b34d0

    long uiRefCount;
};

// src: PC_PDB_2019 0x14250edb0
class BSNavmeshInfo {
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh>& arNavmesh) const;  // src: PC_PDB_2019 0x14250edb0
};

class BSPathingLocation {
public:
    BSPathingLocation();  // src: PC_PDB_2019 0x142488da0
    ~BSPathingLocation();  // src: PC_PDB_2019 0x1424891c0

    const BSNavmeshInfo* GetBestNavMeshInfo() const;  // src: PC_PDB_2019 0x142489760

    NiPoint3 Location;
    char unk0C[0x24];
};

// src: RTTI
class TESObjectREFR {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69();
    virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74();
    virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84();
    virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89();
    virtual bool v90() const;

    char unk08[0x12];
    unsigned char cFormType;
    char unk1B[0xB5];
    NiPoint3 Location;
    char unkDC[0x34];
};

class Base110_140fe03a0 {
public:
    virtual void v0();

    char unk08[0x10];
};

class PathingSource_140fe03a0 {
public:
    virtual void v0();
    virtual void v1();
    virtual void GetPathingLocation(BSPathingLocation& arLocation) const;
};

// src: RTTI
class Actor : public TESObjectREFR, public Base110_140fe03a0, public PathingSource_140fe03a0 {
};

extern float DAT_143726cd8;
extern float DAT_143726cf0;

// src: RTTI
class VATS {
public:
    static bool IsValidGoalLocation(const TESObjectREFR* apTarget, float& arNavmeshZ);
};

// src: PC_PDB_2019 0x140fe03a0
bool VATS::IsValidGoalLocation(const TESObjectREFR* apTarget, float& arNavmeshZ)
{
    bool result = false;
    if (apTarget) {
        const Actor* actor = apTarget->cFormType == 0x41 ? static_cast<const Actor*>(apTarget) : 0;
        if (actor && actor->v90()) {
            BSTSmartPointer<BSNavmesh> spnavmesh;
            BSPathingLocation targetLoc;
            actor->GetPathingLocation(targetLoc);
            const BSNavmeshInfo* info = targetLoc.GetBestNavMeshInfo();
            result = info && info->GetNavMesh(spnavmesh) &&
                spnavmesh.pPtr->ComputeNavMeshZForLocation(targetLoc.Location, DAT_143726cd8, DAT_143726cf0, arNavmeshZ);
        } else {
            result = true;
            arNavmeshZ = apTarget->Location.z;
        }
    }
    return result;
}
}   // namespace f4m_140fe03a0

// @f4 0x140fe0e30
namespace f4m_140fe0e30 {

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class BSTObjectArenaScrapAllocBase
{
public:
    BSTObjectArenaScrapAllocBase();
    void* pScrapHeap;
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase
{
    void* Allocate(unsigned int auiSize) const;
};

template <class T, class Allocator, int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T kItems[N];
        Page* pNext;
    };

    struct Iterator
    {
        Iterator(const Iterator& aRhs) : pCurrPos(aRhs.pCurrPos), pCurrPage(aRhs.pCurrPage) {}

        bool operator!=(const Iterator& aRhs) const { return pCurrPos != aRhs.pCurrPos; }
        T& operator*() const { return *pCurrPos; }
        Iterator& operator++()
        {
            ++pCurrPos;
            if (pCurrPos >= pCurrPage->kItems + N)
            {
                pCurrPage = pCurrPage->pNext;
                if (pCurrPage)
                    pCurrPos = pCurrPage->kItems;
            }
            return *this;
        }

    private:
        friend class BSTObjectArena;
        Iterator(T* apCurrPos, Page* apCurrPage) : pCurrPos(apCurrPos), pCurrPage(apCurrPage) {}

        T* pCurrPos;
        Page* pCurrPage;
    };

    BSTObjectArena()
        : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0)
    {
    }
    ~BSTObjectArena();

    Iterator begin() const
    {
        return (pCurrHeadPos == pCurrAddPos)
                   ? end()
                   : Iterator(pHead ? reinterpret_cast<T*>(pCurrHeadPos) : 0, pHead);
    }

    Iterator end() const
    {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= reinterpret_cast<char*>(pCurr->kItems + N) && pCurr->pNext)
            pPos = reinterpret_cast<char*>(pCurr->pNext->kItems);
        return Iterator(reinterpret_cast<T*>(pPos), 0);
    }

    int Find(const T& arVal) const
    {
        int iIndex = 0;
        for (Iterator it = begin(), itEnd = end(); it != itEnd; ++iIndex, ++it)
        {
            if ((*it).iBits == arVal.iBits)
                return iIndex;
        }
        return -1;
    }

    void push_back(const T& arVal)
    {
        T* pEntry = AllocateEntry();
        if (pEntry)
            *pEntry = arVal;
    }
    void AddUnique(const T& arVal)
    {
        if (Find(arVal) == -1)
            push_back(arVal);
    }

    T* AllocateEntry()
    {
        if (!pCurr || pCurrAddPos == reinterpret_cast<char*>(pCurr->kItems + N))
        {
            Page* pPage;
            if (pAvail)
            {
                pPage = pAvail;
                pAvail = pPage->pNext;
            }
            else
            {
                pPage = static_cast<Page*>(this->Allocate(sizeof(Page)));
            }
            if (pPage)
            {
                pPage->pNext = 0;
                *ppTail = pPage;
                ppTail = &pPage->pNext;
                pCurr = pPage;
            }
            else
            {
                pCurr = 0;
            }
            if (!pCurrHeadPos)
                pCurrHeadPos = reinterpret_cast<char*>(pCurr);
            pCurrAddPos = reinterpret_cast<char*>(pCurr);
        }
        ++Size;
        T* pEntry = reinterpret_cast<T*>(pCurrAddPos);
        pCurrAddPos += sizeof(T);
        return pEntry;
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

class VATSCommand;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }
    long m_uiRefCount;
};

class HitData
{
public:
    ~HitData();
    void ClearVATSCommand();

    unsigned char pad00[0x78];
    VATSCommand* spVATSCommand;
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* m_pObject;
};

class VATSCommand
{
public:
    static void operator delete(void* p)
    {
        MemoryManager::Instance().Deallocate(p, false);
    }

    void DecRefCount()
    {
        if (uiRefCount == 2 && kHitData.spVATSCommand == this)
            kHitData.ClearVATSCommand();
        if (_InterlockedDecrement(&uiRefCount) == 0)
            delete this;
    }

    long uiRefCount;
    unsigned int uiPad04;
    ObjectRefHandle hTarget;
    unsigned int uiPad0c;
    NiPointer<NiRefObject> spRefObj;
    unsigned char pad18[0x8];
    HitData kHitData;
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arRhs)
    {
        T* pPtr = arRhs.pObject;
        pObject = pPtr;
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        if (pObject)
        {
            if (pObject->uiRefCount == 2 && pObject->kHitData.spVATSCommand == pObject)
                pObject->kHitData.ClearVATSCommand();
            long lCount = _InterlockedDecrement(&pObject->uiRefCount);
            if (lCount == 0)
                delete pObject;
        }
    }
    T* operator->() const { return pObject; }

    T* pObject;
};

struct CmdArray : BSTArrayHeapAllocator, BSTArrayBase
{
    typedef BSTSmartPointer<VATSCommand> T;
    struct const_iterator
    {
        const T* p;
        const_iterator(const T* ap) : p(ap) {}
        const_iterator(const const_iterator& o) : p(o.p) {}
        bool operator!=(const const_iterator& o) const { return p != o.p; }
        const T& operator*() const { return *p; }
        const_iterator& operator++() { ++p; return *this; }
    };
    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

class VATS
{
public:
    unsigned int GetQueuedTargetCountUnique() const;

    unsigned char pad00[0x28];
    CmdArray CommandsA;
};

// src: PC_PDB_2019 0x140fe0e30
unsigned int VATS::GetQueuedTargetCountUnique() const
{
    BSTObjectArena<ObjectRefHandle, BSTObjectArenaScrapAlloc, 32> uniqueTargetsA;
    typedef BSTSmartPointer<VATSCommand> CmdPtr;
    for (CmdArray::const_iterator it = CommandsA.begin(), itEnd = CommandsA.end(); it != itEnd; ++it)
    {
        CmdPtr spCmd(*it);
        uniqueTargetsA.AddUnique(spCmd->hTarget);
    }
    return uniqueTargetsA.Size;
}

}   // namespace f4m_140fe0e30
