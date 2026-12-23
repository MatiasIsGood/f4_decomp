// src/f4staging/f4blk_140dc0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "Setting.h"

// @f4 0x140dc5130
namespace f4m_140dc5130 {
namespace BSCRC32 {
void GenerateCRC(unsigned int &aiCRC, unsigned int auiData, unsigned int aInitialValue) throw();
}

class Actor;

class BSPathingLocation {
public:
    char data[0x2b];
    bool bFlag;
    char pad2c[4];
    BSPathingLocation &operator=(const BSPathingLocation &arLoc) throw();
    ~BSPathingLocation() throw();
};

class BSIntrusiveRefCounted {
public:
    volatile long uiRefCount;
};

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetType() const;
    virtual void CopyTo(BSPathingRequest *apRequest) const;
    BSIntrusiveRefCounted refCount;
    char pad0c[4];
    BSPathingLocation StartLocation;
    void SetStartLocation(const BSPathingLocation &arLoc) throw() {
        bool flag = StartLocation.bFlag;
        StartLocation = arLoc;
        StartLocation.bFlag = flag;
    }
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T *_ptr;
    BSTSmartPointer() throw() : _ptr(0) {}
    explicit BSTSmartPointer(T *p) throw() : _ptr(p) {
        if (_ptr)
            _InterlockedIncrement(&_ptr->refCount.uiRefCount);
    }
    ~BSTSmartPointer() throw() {
        T *p = _ptr;
        if (p && _InterlockedDecrement(&p->refCount.uiRefCount) == 0)
            delete p;
    }
    T *get() const throw() { return _ptr; }
    T *operator->() const throw() { return _ptr; }
    operator bool() const throw() { return _ptr != 0; }
};

class IMovementPathInterface {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int GetPathingStatus(const BSTSmartPointer<BSPathingRequest> &aspRequest);
};
class MovementControllerNPC {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual IMovementPathInterface *QueryInterface(const void *apID);
};
extern char DAT_146594838[];

template <class T> struct IBSTCreator {
    virtual void v0();
    virtual T *Create();
};
struct CreatorEntry {
    unsigned int key;
    IBSTCreator<BSPathingRequest> *value;
    CreatorEntry *next;
};
template <class K, class C, int N, class S> class BSTFactoryManager {
public:
    char pad0[0xc];
    unsigned int capacity;
    char pad10[8];
    CreatorEntry *sentinel;
    char local[0x620 - 0x20];
    CreatorEntry *entries;

    __forceinline CreatorEntry *Find(unsigned int auiType) throw() {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, auiType, 0);
        CreatorEntry *found = 0;
        if (entries) {
            CreatorEntry *e = entries + (hash & (capacity - 1));
            if (e && e->next) {
                do {
                    if (e->key == auiType) {
                        found = e;
                        break;
                    }
                    e = e->next;
                    if (!e)
                        break;
                } while (e != sentinel);
            }
        }
        return found;
    }
};
class BSTSingletonImplicit;
typedef BSTFactoryManager<unsigned int, IBSTCreator<BSPathingRequest>, 64, BSTSingletonImplicit> PathingRequestFactory;
extern PathingRequestFactory &FUN_14028a410() throw();

class Pathing {
public:
    BSPathingLocation MakePathingLocation(const Actor *apActor) throw();
};
extern Pathing *DAT_1458cd038;

class ActorMover {
public:
    bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest> &aspRetPathingRequest) const throw();
    bool SetGoal(const BSTSmartPointer<BSPathingRequest> &aspRequest) throw();
};

class Actor {
public:
    char pad0[0x308];
    ActorMover *pActorMover;
    void *pSpeakingAnimArchType;
    MovementControllerNPC *spMovementController;
    ActorMover *GetCurrentActorMover() const throw();
protected:
    void Repath(bool aSkipIfComplete);
};

// src: PC_PDB_2019 0x140dc5130
void Actor::Repath(bool aSkipIfComplete) {
    BSTSmartPointer<BSPathingRequest> sprequest;
    GetCurrentActorMover()->GetCurrentRequest(sprequest);
    if (sprequest) {
        if (aSkipIfComplete == true && spMovementController) {
            bool bcomplete = aSkipIfComplete;
            IMovementPathInterface *path = spMovementController->QueryInterface(DAT_146594838);
            if (path)
                bcomplete = path->GetPathingStatus(sprequest) == 0;
            if (bcomplete != aSkipIfComplete)
                return;
        }
        unsigned int type = sprequest->GetType();
        BSPathingRequest *created = 0;
        CreatorEntry *it = FUN_14028a410().Find(type);
        if (it && it->value)
            created = it->value->Create();
        BSTSmartPointer<BSPathingRequest> spnewRequest(created);
        sprequest->CopyTo(spnewRequest.get());
        spnewRequest->SetStartLocation(DAT_1458cd038->MakePathingLocation(this));
        pActorMover->SetGoal(spnewRequest);
    }
}
}   // namespace f4m_140dc5130

// @f4 0x140dc5620
namespace f4m_140dc5620 {
// src: PC_PDB_2019 0x140dc5620

// Switches the thread's memory context for the lifetime of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevious; }

private:
    uint32_t uiPrevious;
};

class Actor;

struct MovementSubInterface {
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void Update();
};

// src: PC_PDB_2019 (class and member names)
class MovementControllerNPC {
public:
    MovementControllerNPC(Actor* apActor);
    virtual ~MovementControllerNPC();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void InitializeController();

    void OnMoveToHigh();
    void OnMoveToNotHigh();

    bool IsHigh() const
    {
        switch (iState) {
        case 10:
        case 11:
            return false;
        default:
            return true;
        }
    }

    static void* operator new(size_t auiSize)
    {
        return MemoryManager::Instance().Allocate(auiSize, 0, false);
    }
    static void operator delete(void*) {}

    void IncRef() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRef()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0) {
            delete this;
        }
    }

    volatile long m_uiRefCount;
    uint8_t unk0c[0x128 - 0x0c];
    MovementSubInterface kSubInterface;
    uint8_t unk130[0x198 - 0x130];
    int iState;
    uint8_t unk19c[0x1a8 - 0x19c];
};

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(T* apOther)
    {
        T* pOld = m_pObject;
        if (apOther != pOld) {
            if (apOther) {
                apOther->IncRef();
            }
            m_pObject = apOther;
            if (pOld) {
                pOld->DecRef();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (class and member names)
class Actor {
public:
    void SetFlying(bool abFlying);

    bool IsFlying() const
    {
        uint32_t eFlyState = (uiActorState >> 14) & 7;
        return eFlyState != 0 && eFlyState != 5;
    }

protected:
    void ForceMovementControllerActive(bool abActive);

private:
    uint8_t unk00[0x130];
    uint32_t uiActorState;
    uint8_t unk134[0x318 - 0x134];
    BSTSmartPointer<MovementControllerNPC> spMovementController;
};

// Ensures the actor's movement controller exists, aligns its high/not-high state, and refreshes flight/movement state.
void Actor::ForceMovementControllerActive(bool abActive)
{
    ScopedMemoryContext context(0x4c);
    bool bCreated = (spMovementController.m_pObject == nullptr);
    if (bCreated) {
        spMovementController = new MovementControllerNPC(this);
        spMovementController->InitializeController();
    }

    bool bIsHigh = spMovementController->IsHigh();
    if (bCreated || bIsHigh != abActive) {
        if (abActive) {
            spMovementController->OnMoveToHigh();
        } else {
            spMovementController->OnMoveToNotHigh();
        }
    }

    SetFlying(IsFlying());
    spMovementController->kSubInterface.Update();
}
}   // namespace f4m_140dc5620
