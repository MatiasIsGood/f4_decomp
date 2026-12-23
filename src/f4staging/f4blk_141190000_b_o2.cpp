// src/f4staging/f4blk_141190000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x14119b900
namespace f4m_14119b900 {
class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& pt) {
        x = pt.x;
        y = pt.y;
        z = pt.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t auiNewSize);
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {};

class Actor;
class BSPathingLOSGridMap;
class BSPathingLOSMap;

template <class T>
class BSTSmartPointerIntrusiveRefCount;

template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
    T* pObject;
};

class BGSLoadGameBuffer {
public:
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& ahHandle);
    unsigned int LoadVariableSizedValue();
    void LoadDataEndian(void* apData, unsigned int auiSize, unsigned int auiElementSize);
};

// A global point in uninitialized data (set at run time); GoalLocation is reset to it after a load.
extern NiPoint3 DAT_145c08da0;

class CombatPathingGoalPolicy {
public:
    virtual ~CombatPathingGoalPolicy();
};

class CombatPathingGoalPolicySearch : public CombatPathingGoalPolicy {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    BSTSmartPointer<BSPathingLOSGridMap, BSTSmartPointerIntrusiveRefCount> spLOSGridMap;
    BSTArray<NiPoint3, BSTArrayHeapAllocator> IgnoreLocationArray;
    NiPoint3 SearchLocation;
    NiPoint3 GoalLocation;
    BSTSmartPointer<BSPathingLOSMap, BSTSmartPointerIntrusiveRefCount> spLOSMap;
};

// src: PC_PDB_2019 0x14119b900
void CombatPathingGoalPolicySearch::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer) {
    apLoadGameBuffer->LoadFormID(hActor);
    const unsigned int uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    IgnoreLocationArray.SetSize(uiCount);
    for (unsigned int i = 0; i < uiCount; ++i) {
        apLoadGameBuffer->LoadDataEndian(&IgnoreLocationArray[i], sizeof(NiPoint3), sizeof(float));
    }
    apLoadGameBuffer->LoadDataEndian(&SearchLocation, sizeof(NiPoint3), sizeof(float));
    GoalLocation = DAT_145c08da0;
}
}   // namespace f4m_14119b900

// @f4 0x14119b9d0
namespace f4m_14119b9d0 {
extern "C" void FUN_140797050(void* dst, void* src);
extern "C" void FUN_1411a52f0(void* dst, void* src);

struct Cls_14119b9d0 {
    uint8_t unk00[8];
    uint32_t unk08;
    uint8_t unk0c[4];
    void* unk10;
    uint8_t unk18[0x18];
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint8_t unk3c[0xc];
    uint8_t unk48[1];
};

struct RefCounted_14119b9d0 {
    uint8_t unk00[0x80];
    volatile long refCount;
};

extern "C" void FUN_14119b9d0(Cls_14119b9d0* self, Cls_14119b9d0* other)
{
    self->unk08 = other->unk08;
    void* rax = other->unk10;
    void* rcx = self->unk10;
    if (rax != rcx) {
        if (rax != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted_14119b9d0*>(rax)->refCount);
        }
        self->unk10 = rax;
        if (rcx != nullptr) {
            if (_InterlockedDecrement(&reinterpret_cast<RefCounted_14119b9d0*>(rcx)->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx, 1);
            }
        }
    }
    FUN_140797050(&other->unk18[0], &self->unk18[0]);
    self->unk30 = other->unk30;
    self->unk34 = other->unk34;
    self->unk38 = other->unk38;
    FUN_1411a52f0(&self->unk48[0], &other->unk48[0]);
}
}   // namespace f4m_14119b9d0

// @f4 0x14119ba60
namespace f4m_14119ba60 {
// src: PC_PDB_2019 0x14119ba60
// CombatSearchLockData::CanTraverse: a searching combatant only passes doors whose reference resolves to a door form
// without the 0x20 door flag; those are then judged by the plain pathing lock rules.

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct TESForm
{
    char pad00[0x1a];
    unsigned char formType;
};

struct TESObjectDOOR : TESForm
{
    char pad1b[0x130 - 0x1b];
    unsigned char cFlags;
};

class TESObjectREFR
{
public:
    char pad00[0x20];
    BSHandleRefObject handleRefObject;
    char pad30[0xe0 - 0x30];
    TESForm* pObjectReference;
};

struct SmartPtr_14000ac90
{
    TESObjectREFR* pObject;
};

bool ResolveHandle_14000ac90(const unsigned int* apHandle, SmartPtr_14000ac90& arSmartPtr);

template <class T, class U>
class BSPointerHandle
{
public:
    unsigned int uiHandle;
};

template <int A, int B>
class BSUntypedPointerHandle;

inline TESObjectREFR* GetRef(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle)
{
    SmartPtr_14000ac90 sp;
    sp.pObject = 0;
    ResolveHandle_14000ac90(&arHandle.uiHandle, sp);
    return sp.pObject;
}

class PathingDoor
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QDoor() const;
};

class BSPathingDoor : public PathingDoor
{
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class R>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class PathingLockData
{
public:
    virtual bool CanTraverse(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>& arspDoor,
                             float& arfCost) const;
};

class CombatSearchLockData : public PathingLockData
{
public:
    virtual bool CanTraverse(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>& arspDoor,
                             float& arfCost) const;
};

bool CombatSearchLockData::CanTraverse(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>& arspDoor,
                                       float& arfCost) const
{
    bool bResult = false;
    TESObjectREFR* pDoorRef = GetRef(arspDoor->QDoor());
    if (pDoorRef)
    {
        const TESForm* pForm = pDoorRef->pObjectReference;
        if (pForm->formType == 0x20 && !(static_cast<const TESObjectDOOR*>(pForm)->cFlags & 0x20))
            bResult = PathingLockData::CanTraverse(arspDoor, arfCost);
        pDoorRef->handleRefObject.DecRefCount();
    }
    return bResult;
}
}   // namespace f4m_14119ba60

// @f4 0x14119bb10
namespace f4m_14119bb10 {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int FreeListBits, int AgeShift>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : m_handle(other.m_handle) {}

    uint32_t m_handle;
};

class Actor;

// src: symbol map (BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* get() const { return m_pointer; }

    T* m_pointer;
};

// src: PC_PDB_2019 (BSNavmesh)
class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    // src: reasoned name (slot 1, the ID the LOS map is keyed by)
    virtual uint32_t GetNavmeshID() const = 0;
};

// src: PC_PDB_2019 (BSFastNavmeshTriLocation)
class BSFastNavmeshTriLocation
{
public:
    BSNavmesh* pNavmesh;            // 00 (reasoned name)
    uint16_t usTriangle;            // 08 (reasoned name)
    uint8_t pad0a[0x10 - 0x0a];
    NiPoint3 Location;              // 10 (reasoned name)
};

// src: PC_PDB_2019 (CombatNavmeshSearchNode)
class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    float fDistance;                // 20
    uint16_t usUserData;            // 24
    uint8_t ucGoalIndex;            // 26
    uint8_t Flags;                  // 27
};

// src: symbol map (BSPathingLOSMap)
class BSPathingLOSMap
{
public:
    char GetAt(uint32_t auiNavmeshID, uint16_t ausTriangle) const;
};

class BSPathingLOSGridMap;

// src: symbol map (CombatThreatMap)
class CombatThreatMap
{
public:
    bool CheckLocationForThreats(BSPointerHandle<Actor> ahActor, const NiPoint3& arLocation, float afRadius,
                                 float afTime) const;
};

extern CombatThreatMap* DAT_1458d3478;  // CombatThreatMap::pinstanceS

// src: symbol map (CombatPathingRequest)
class CombatPathingRequest
{
public:
    float GetSpeed() const;

    uint8_t pad00[0x10];
    NiPoint3 StartLocation;             // 10 (reasoned name)
    uint8_t pad1c[0xc0 - 0x1c];
    float fActorRadius;                 // c0 (reasoned name)
    uint8_t padc4[0x140 - 0xc4];
    BSPointerHandle<Actor> hActor;      // 140 (reasoned name)
};

// stand-in: the navmesh search a goal policy belongs to
class CombatNavmeshSearch
{
public:
    uint8_t pad000[0x170];
    CombatPathingRequest* pRequest;     // 170 (reasoned name)
    uint8_t pad178[0x1c0 - 0x178];
    void* pGoalNode;                    // 1c0 (reasoned name)
};

// src: PC_PDB_2019 (CombatPathingGoalPolicy)
class CombatPathingGoalPolicy
{
public:
    // src: reasoned names
    enum RESULT
    {
        RESULT_REJECT = 0,
        RESULT_CONTINUE = 1,
        RESULT_GOAL = 2,
    };

    CombatNavmeshSearch* pSearch;       // 00 (reasoned name)
};

extern float DAT_143723c18;             // minimum wander distance

// src: PC_PDB_2019 (CombatPathingGoalPolicySearchWander)
class CombatPathingGoalPolicySearchWander : public CombatPathingGoalPolicy
{
public:
    RESULT IsGoal(const CombatNavmeshSearchNode& arNode);

    BSPointerHandle<Actor> hActor;                          // 08
    BSTSmartPointer<BSPathingLOSGridMap> spLOSGridMap;      // 10
    NiPoint3 WanderLocation;                                // 18
    BSTSmartPointer<BSPathingLOSMap> spLOSMap;              // 28
};

// src: PC_PDB_2019 0x14119bb10
CombatPathingGoalPolicy::RESULT CombatPathingGoalPolicySearchWander::IsGoal(const CombatNavmeshSearchNode& arNode)
{
    const CombatPathingRequest* request = pSearch->pRequest;
    const float dx = arNode.Location.x - request->StartLocation.x;
    const float dy = arNode.Location.y - request->StartLocation.y;
    const float dz = arNode.Location.z - request->StartLocation.z;
    if (dx * dx + dy * dy + dz * dz > DAT_143723c18 * DAT_143723c18) {
        const float distance = arNode.fDistance;
        const CombatThreatMap* threatMap = DAT_1458d3478;
        const float radius = request->fActorRadius;
        if (!threatMap->CheckLocationForThreats(request->hActor, arNode.Location, radius, distance / request->GetSpeed())) {
            if (spLOSMap.get() && spLOSMap.get()->GetAt(arNode.pNavmesh->GetNavmeshID(), arNode.usTriangle) == 0x7f) {
                if (!pSearch->pGoalNode)
                    return RESULT_GOAL;
            } else {
                return RESULT_CONTINUE;
            }
        }
        return RESULT_REJECT;
    }
    return RESULT_REJECT;
}
}   // namespace f4m_14119bb10

// @f4 0x14119bf10
namespace f4m_14119bf10 {
uint64_t FUN_14001de60(uint64_t, uint64_t);
uint64_t FUN_140d06e20(uint64_t, uint64_t, uint32_t, uint32_t);

uint64_t FUN_14119bf10(uint64_t arg1, uint64_t arg2)
{
    FUN_14001de60(arg2, arg1 + 0x8);
    return FUN_140d06e20(arg2, arg1 + 0x18, static_cast<uint32_t>(static_cast<uint64_t>(4) + 0x8), 4);
}
}   // namespace f4m_14119bf10

// @f4 0x14119bf80
namespace f4m_14119bf80 {
struct Object
{
    uint8_t unknown000[0x38];
    float unknown038;
};

struct Array
{
    uint8_t unknown000[0x8];
    uint8_t* unknown008;
    uint32_t unknown010;
    uint32_t unknown014;
};

void FUN_1410122a0(Object* object, Array* array);
void FUN_140d0a110(Array* array, uint32_t size);

void FUN_14119bf80(Object* object, Array* array)
{
    FUN_1410122a0(object, array);
    float value = object->unknown038;
    uint32_t newSize = array->unknown014 + 4;
    if (newSize > array->unknown010)
    {
        FUN_140d0a110(array, newSize);
    }
    uint32_t offset = array->unknown014;
    float* destination = (float*)(array->unknown008 + offset);
    *destination = value;
    array->unknown014 = newSize;
}
}   // namespace f4m_14119bf80

// @f4 0x14119bfe0
namespace f4m_14119bfe0 {
struct Object;

struct Member38_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x38];
	Member38_Object k38;
};

void FUN_1410122c0();
void FUN_140d06e20(unsigned __int64, void*, unsigned int, unsigned int);

void FUN_14119bfe0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_1410122c0();
	FUN_140d06e20(auiArg1, &apThis->k38, 4, 4);
}
}   // namespace f4m_14119bfe0
