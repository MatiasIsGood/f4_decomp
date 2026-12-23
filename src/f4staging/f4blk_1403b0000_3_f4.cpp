// src/f4staging/f4blk_1403b0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1403b39a0
namespace f4m_1403b39a0 {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess
    long uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

class BSPathingCell
{
public:
    virtual ~BSPathingCell();
    // slots 0x08..0x50 are not used here
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual bool IsInSameSpace(const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspOtherCell) const;
    long uiRefCount;
};

class BSNavmeshInfo;
class BSPathingLocation
{
public:
    BSPathingLocation();
    ~BSPathingLocation();
    const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& GetCell() const;

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

class TESObjectCELL;

class Pathing
{
public:
    bool GetPathingCell(TESObjectCELL* apCell, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspCell);
};

extern Pathing* DAT_1458cd038;   // Pathing::pinstanceS

class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

// Actor::GetCurrentPathfindingGoal
bool FUN_140db0410(Actor* apActor, BSPathingLocation& arGoal);

class TESFullName
{
public:
    virtual ~TESFullName();
    const char* cFullName;
};

class EXTERIOR_DATA;
class INTERIOR_DATA;
class TESObjectLAND;
class NavMeshArray;

class TESObjectCELL : public TESForm, public TESFullName
{
public:
    bool GetActorInLockList(Actor& arActor) const;
    bool IsLastLockListActorLeaving(Actor& arActor);

    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    void* pCellData;
    TESObjectLAND* pCellLand;
    float fWaterHeight;
    NavMeshArray* pNavMeshes;
    BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> ReferencesA;
};

// src: PC_PDB_2019 0x1403b39a0
bool TESObjectCELL::IsLastLockListActorLeaving(Actor& arActor)
{
    bool bResult = GetActorInLockList(arActor);
    if (bResult) {
        BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spthisPathingCell;
        if (DAT_1458cd038->GetPathingCell(this, spthisPathingCell) && spthisPathingCell.pPtr) {
            for (int i = (int)ReferencesA.size - 1; i >= 0; --i) {
                TESObjectREFR* pRef = ReferencesA[i];
                if (pRef) {
                    NiPointer<TESObjectREFR> spRef(pRef);
                    Actor* pActor = pRef->cFormType == 0x41 ? static_cast<Actor*>(pRef) : 0;
                    if (pActor && pActor != &arActor && GetActorInLockList(*pActor)) {
                        BSPathingLocation goal;
                        if (!FUN_140db0410(pActor, goal) || spthisPathingCell->IsInSameSpace(goal.GetCell())) {
                            bResult = false;
                            i = -1;
                        }
                    }
                }
            }
        }
    }
    return bResult;
}
}   // namespace f4m_1403b39a0
