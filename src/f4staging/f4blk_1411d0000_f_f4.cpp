// src/f4staging/f4blk_1411d0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>

// @f4 0x1411df190
namespace f4m_1411df190 {
// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    __declspec(noalias) void LockForWrite() throw();
    void UnlockWrite();

    unsigned int uiWriterThread;
    long iLock;
};

// Holds a write lock for its scope.  src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

class CombatPath;

// src: PC_PDB_2019 (BSTScatterTableDefaultHashPolicy: a key hashes to its CRC)
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(Key aKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(aKey), 0);
        return uiHash;
    }
};

// src: PC_PDB_2019 (BSTScatterTable kernel of CombatPathManager's queued paths: entries at 0x20 from the kernel)
struct QueuedPathTable
{
    struct AlwaysMatchFunctor
    {
    };

    bool FUN_1411dff20(void* apEntries, unsigned int auiHash, const CombatPath* const& arKey, AlwaysMatchFunctor& arFunctor);   // BSTScatterTableKernel<...>::ConditionalRemoveAt<AlwaysMatchFunctor>

    // Removes the key's entry.
    bool Remove(const CombatPath* const& arKey)
    {
        AlwaysMatchFunctor kMatch;
        return FUN_1411dff20(pEntries, BSTScatterTableDefaultHashPolicy<const CombatPath*>()(arKey), arKey, kMatch);
    }

    char cData00[0x20];
    void* pEntries;   // 0x20
};

// src: PC_PDB_2019 (CombatPathManager: the queued paths at 0x10, its lock at 0x38)
class CombatPathManager
{
public:
    void RemovePath(const CombatPath* apPath);

    char cData00[0x10];
    QueuedPathTable kQueuedPaths;   // 0x10
    BSReadWriteLock kLock;          // 0x38
};

// Removes the path from the queue.
// src: PC_PDB_2019 0x1411df190
void CombatPathManager::RemovePath(const CombatPath* apPath)
{
    BSAutoWriteLock kAutoLock(&kLock);
    kQueuedPaths.Remove(apPath);
}
}   // namespace f4m_1411df190

// @f4 0x1411df560
namespace f4m_1411df560 {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (Actor: its TESObjectREFR base is at 0; its own members are not used here)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: the looked-up object at 00, a plain pointer to it at 08)
template <class T>
class CombatHandlePtrProxy
{
public:
    // src: reasoned name (looks the object up by a copy of its handle; the pointer comes back holding one reference)
    // Q14: only the looked-up pointer is filled in; also setting pObject compiles to one store more (the plain
    // pointer is written to the stack and never read).
    explicit CombatHandlePtrProxy(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
    }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 (BSPathingLocation, 0x30 bytes)
class BSPathingLocation
{
public:
    // src: PC_PDB_2019 0x142488da0
    BSPathingLocation();
    // src: PC_PDB_2019 0x142489110
    BSPathingLocation(const NiPoint3& akLocation, const BSPathingLocation& akOther);
    // src: PC_PDB_2019 0x1424891c0
    ~BSPathingLocation();
    // src: PC_PDB_2019 0x1424891f0
    BSPathingLocation& operator=(const BSPathingLocation& akOther);

    NiPoint3 Location;              // 00
    const void* pNavMesh;           // 10
    const void* pNavMeshes;         // 18
    void* spCell;                   // 20
    unsigned short usTriangle;      // 28
    unsigned char uiFlags;          // 2a
    unsigned char uiClientData;     // 2b
};

// src: PC_PDB_2019 (Pathing)
class Pathing
{
public:
    // src: PC_PDB_2019 0x140768570
    BSPathingLocation MakePathingLocation(const Actor* apActor);
};

// src: PC_PDB_2019 (Pathing::pinstanceS)
extern Pathing* DAT_1458cd038;

// src: PC_PDB_2019 (CombatObject; the object base of the combat AI, 0x10 bytes)
class CombatObject
{
public:
    virtual ~CombatObject();

    uint32_t uiRefCount;        // 08
};

// src: PC_PDB_2019 (CombatPath; 0x40 bytes)
// src: reasoned layout (the state words after the handle; the members from 20 on are not used here)
class CombatPath : public CombatObject
{
public:
    BSPointerHandle<Actor> hActor;  // 10
    uint32_t eState;                // 14
    uint32_t eLastState;            // 18
    uint32_t eSpeed;                // 1c
    uint64_t unk20;                 // 20
    uint64_t unk28;                 // 28
    uint64_t unk30;                 // 30
    uint64_t unk38;                 // 38
};

// src: PC_PDB_2019 (CombatAnimatedPath, 0x50 bytes)
class CombatAnimatedPath : public CombatPath
{
public:
    virtual bool GetPathDestination(BSPathingLocation& arDestination) const;

    NiPoint3 Destination;           // 40
};

// src: PC_PDB_2019 0x1411df560
bool CombatAnimatedPath::GetPathDestination(BSPathingLocation& arDestination) const
{
    // Look up the actor that follows the path.
    CombatHandlePtrProxy<Actor> actor(hActor);
    // Q14: the looked-up reference is handed to a separate owning holder; with one 8-byte holder alone the pointer
    // is kept in a parameter home slot instead of the frame (the stack layout differs).
    BSScopedHandleRef<Actor> spactor(actor.spObject);
    // Q14: the actor is read into a plain pointer once; testing and passing spactor itself compiles with the
    // pointer and the temporaries' bookkeeping in swapped saved registers (five bytes longer).
    Actor* pActor = spactor;
    // The destination is the path's end point resolved against the actor's pathing location; without an actor
    // it is an empty location.
    arDestination = pActor ? BSPathingLocation(Destination, DAT_1458cd038->MakePathingLocation(pActor))
                           : BSPathingLocation();
    // The destination is valid only when the actor was found.
    return pActor != 0;
}
}   // namespace f4m_1411df560

// @f4 0x1411dfdf0
namespace f4m_1411dfdf0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1411dfdf0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class BSNavmeshInfo;
class BSPathingCell;

// A position on the navmesh.  src: PC_PDB_2019 (BSPathingLocation, 48 bytes), f4decomp_symbols.json (constructors)
class BSPathingLocation {
public:
    BSPathingLocation(const BSPathingLocation& aRhs);
    ~BSPathingLocation();

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
};

// A location to path to, with a radius.  src: PC_PDB_2019 (CombatPathingLocationGoal, 56 bytes)
class CombatPathingLocationGoal {
public:
    CombatPathingLocationGoal(const BSPathingLocation& aLocation, float afRadius) : Location(aLocation), fRadius(afRadius) {}

    BSPathingLocation Location;
    float fRadius;
};

// A goal with a cost.  src: PC_PDB_2019 (CombatPathingLocationWeightedGoal, 64 bytes)
class CombatPathingLocationWeightedGoal : public CombatPathingLocationGoal {
public:
    CombatPathingLocationWeightedGoal(const BSPathingLocation& aLocation, float afRadius, float afCost)
        : CombatPathingLocationGoal(aLocation, afRadius), fCost(afCost)
    {
    }

    float fCost;
};

// A BSTArray<CombatPathingLocationWeightedGoal>.  src: PC_PDB_2019 0x1411dfdf0
class Unknown1411dfdf0Array {
public:
    // Constructs a goal at the end; returns its index, -1 when the array cannot grow.
    // src: PC_PDB_2019 0x1411dfdf0 (Add)
    uint32_t FUN_1411dfdf0(BSPathingLocation aP0, float aP1, float aP2);

    static void Construct(CombatPathingLocationWeightedGoal* apItem, BSPathingLocation aP0, float aP1, float aP2)
    {
        new (apItem) CombatPathingLocationWeightedGoal(aP0, aP1, aP2);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t Unknown1411dfdf0Array::FUN_1411dfdf0(BSPathingLocation aP0, float aP1, float aP2)
{
    Unknown1411dfdf0Functor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(CombatPathingLocationWeightedGoal));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        Construct(static_cast<CombatPathingLocationWeightedGoal*>(allocator.data) + index, aP0, aP1, aP2);
    }
    return index;
}
}   // namespace f4m_1411dfdf0
