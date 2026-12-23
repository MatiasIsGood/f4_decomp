// src/f4staging/f4blk_1406f0000_4_f5_mbsscraparray-bstarrayheap-bstarray-nipoint3copy-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include <math.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSHandleRefObject.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "AITimeStamp.h"

// @f4 0x1406f46d0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_1406f46d0 {
// src: PC_PDB_2019 0x1406f46d0 (function name, parameter and local names, class layouts)
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// Private stand-ins until include/ has the types.

class Actor;
class AIProcess;
class TESObjectCELL;
class TESWorldSpace;
class TESRace;
class BSPathingAvoidNodeArray;
class PackageTarget;
class HandleManager;
class IProcedureTreeExecState;

template <class THandleObject, class THandleType = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public THandleType
{
public:
    BSPointerHandle(const BSPointerHandle& aRhs) { this->iBits = aRhs.iBits; }
};

enum SEX { SEX_MALE = 0, SEX_FEMALE = 1 };

namespace BGSSandbox
{
    enum STATE { STATE_START = 0, STATE_CHOOSE = 1, STATE_APPROACH = 2, STATE_ACTIVE = 3, STATE_FIND_FURNITURE = 4 };
    enum PROCEDURE { PROCEDURE_SIT = 0, PROCEDURE_SLEEP = 1, PROCEDURE_EAT = 2, PROCEDURE_IDLE = 3, PROCEDURE_WANDER = 4, PROCEDURE_IDLE_MARKER = 5, PROCEDURE_DIALOGUE = 6 };
}

extern float DAT_14371bc90;
extern const float DAT_14302e5b4;
extern float DAT_14371bcd8;
extern float DAT_145ac7a08;
extern __declspec(thread) unsigned int DAT_146a8c9c0;   // the thread's memory context

void* AllocateDefaultAlignedBytes(size_t auiSize);

template<class T> struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apObject) { if (apObject) _InterlockedIncrement(reinterpret_cast<long*>(&apObject->uiRefCount)); return apObject; }   // Q14: the engine's intrusive count, written through its field
    static void Release(T* apObject)   // Q14: as above
    {
        if (apObject && _InterlockedDecrement(reinterpret_cast<long*>(&apObject->uiRefCount)) == 0)
            delete apObject;
    }
};

template<class T, template<class> class Traits> class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arRhs) : pPtr(arRhs.pPtr) { Traits<T>::Acquire(arRhs.pPtr); }
    ~BSTSmartPointer() { Traits<T>::Release(pPtr); }
    BSTSmartPointer& operator=(const BSTSmartPointer& arRhs)
    {
        if (arRhs.pPtr != pPtr)
        {
            T* pOld = pPtr;
            pPtr = Traits<T>::Acquire(arRhs.pPtr);
            Traits<T>::Release(pOld);
        }
        return *this;
    }
    const BSTSmartPointer& operator=(T* apObject);
    void reset()
    {
        T* pOld = pPtr;
        if (pOld)
        {
            pPtr = 0;
            Traits<T>::Release(pOld);
        }
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

class BSPathingCell
{
public:
    virtual ~BSPathingCell();
    unsigned int uiRefCount;
};

class BSPathingLocation
{
public:
    const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& GetCell() const;

    NiPoint3 Location;
    const void* pNavMesh;
    const void* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    void SetSandboxClientData()
    {
        uiClientData &= ~1;
        uiClientData |= 2;
    }
    unsigned char uiClientData;
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        T* pBuffer = static_cast<T*>(Allocator::QBuffer());
        if (pBuffer)
        {
            const unsigned int uiCount = size;   // Q14: the item count is read once
            for (unsigned int i = 0; i < uiCount; ++i)
                pBuffer[i].~T();
            Allocator::Deallocate();
            size = 0;
        }
    }
    unsigned int QSize() const { return size; }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(Allocator::QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(Allocator::QBuffer())[auiIndex]; }
};

class BSPathingGoal
{
public:
    BSPathingLocation Location;
    float fHeading;
};

class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetClassType() const;

    unsigned int uiRefCount;
    uint32_t unknown00c;
    BSPathingGoal kGoal;
    uint64_t unknown048;
    uint64_t unknown050;
    BSPathingLocation kStart;
    uint64_t unknown088;
    uint64_t unknown090;
    uint64_t unknown098;
    uint64_t unknown0a0;
    uint64_t unknown0a8;
    uint64_t unknown0b0;
    uint64_t unknown0b8;
    uint64_t unknown0c0;
    uint64_t unknown0c8;
    uint64_t unknown0d0;
    uint64_t unknown0d8;
    uint64_t unknown0e0;
    uint64_t unknown0e8;
    uint64_t unknown0f0;
    uint64_t unknown0f8;
    uint64_t unknown100;
    uint64_t unknown108;
    uint64_t unknown110;
    uint64_t unknown118;
    BSTArray<BSPathingGoal, BSTArrayHeapAllocator> AlternateGoalsA;
    uint64_t unknown138;
};

class PathingRequest : public BSPathingRequest
{
public:
    PathingRequest();
    static void* operator new(size_t auiSize) { return AllocateDefaultAlignedBytes(auiSize); }
};

namespace PathingRequestClosePoint
{
    unsigned int FUN_14078e840();
}
namespace PathingRequestStopMoving
{
    unsigned int FUN_140798c50();
}

class BSPathingNode
{
public:
    BSPathingLocation Location;
    uint64_t unknown030;
    NiPoint3 Tangent;
    uint32_t unknown044;
};

class BSPathingSolution
{
public:
    ~BSPathingSolution();
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
    float ComputeDetailedPathLength() const;
    // Q14: the first and the last node of the path, or none
    BSPathingNode* GetFirstNode() { return CurrentPathingNodes.QSize() == 0 ? 0 : &CurrentPathingNodes[0]; }
    BSPathingNode* GetLastNode() { return CurrentPathingNodes.QSize() == 0 ? 0 : &CurrentPathingNodes[CurrentPathingNodes.QSize() - 1]; }

    unsigned int uiRefCount;
    uint32_t unknown004;
    uint64_t unknown008[17];
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
};

// The curve between two path nodes, from their positions and tangents.
class BSPathingSpline
{
public:
    BSPathingSpline();
    void SetKeys(const NiPoint3& arPoint0, const NiPoint3& arTangent0, const NiPoint3& arPoint1, const NiPoint3& arTangent1, bool abUnknown);
    // @f4-second-body 0x1406c7e70
    void Interpolate(float afTime, NiPoint3& arPoint)
    {
        const NiPoint3 kFirst = A * afTime;
        const NiPoint3 kSecond = (kFirst + B) * afTime;
        arPoint = (kSecond + C) * afTime;
        if (fPlaneScale != 3.402823466e+38f)
            arPoint.z = (arPoint.x * PlaneNormal.x + arPoint.y * PlaneNormal.y) * PlaneNormal.z * fPlaneScale;
        arPoint += D;
    }

    NiPoint3 A;
    NiPoint3 B;
    NiPoint3 C;
    NiPoint3 D;
    NiPoint3 PlaneNormal;
    float fPlaneScale;
};

class BSActorPathingMessage
{
public:
    BSActorPathingMessage();

    int eResult;
    uint32_t unknown004;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spSolution;
};

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();
};

class BSActorPathingMessageArray : public BSTSmallArrayHeapAllocatorCore, public BSTArrayBase   // BSTSmallArray<BSActorPathingMessage, 1>
{
public:
    ~BSActorPathingMessageArray()
    {
        if (QBuffer())
        {
            DestructItems(0, size);
            Deallocate();
            size = 0;
        }
    }
    void DestructItems(unsigned int auiStart, unsigned int auiCount);
    void* QBuffer() { return (uiLocalCapacity & 0x80000000) ? static_cast<void*>(LocalBuffer) : pHeapBuffer; }

    unsigned int uiLocalCapacity;
    union
    {
        void* pHeapBuffer;
        unsigned char LocalBuffer[24];
    };
};

class BSActorPathingMessageQueue
{
public:
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
    bool TryPop(BSActorPathingMessage& arMessage);

    unsigned int uiRefCount;
    BSActorPathingMessageArray kMessages;
};

class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Q14: the engine's scoped write lock (locks at construction, unlocks a held lock at scope exit)
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { if (pLock) pLock->UnlockWrite(); }

    BSReadWriteLock* pLock;
};

class ExtraDataList
{
public:
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    BSReadWriteLock kLock;
};

class TESFormStandIn
{
public:
    virtual ~TESFormStandIn();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual TESRace* GetVisualsRace() const;
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4a0();
    virtual void unknown4a8();
    virtual void unknown4b0();
    virtual void unknown4b8();
    virtual void unknown4c0();
    virtual void unknown4c8();
    virtual void unknown4d0();
    virtual void unknown4d8();
    virtual void unknown4e0();
    virtual void unknown4e8();
    virtual void unknown4f0();
    virtual void unknown4f8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5a0();
    virtual void unknown5a8();
    virtual void unknown5b0();
    virtual void unknown5b8();
    virtual void unknown5c0();
    virtual void unknown5c8();
    virtual void unknown5d0();
    virtual void unknown5d8();
    virtual void unknown5e0();
    virtual void unknown5e8();
    virtual void unknown5f0();
    virtual void unknown5f8();
    virtual void unknown600();
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();
    virtual void unknown630();
    virtual void unknown638();
    virtual void unknown640();
    virtual void unknown648();
    virtual void unknown650();
    virtual void unknown658();
    virtual void unknown660();
    virtual void unknown668();
    virtual void unknown670();
    virtual void unknown678();
    virtual void unknown680();
    virtual void unknown688();
    virtual void unknown690();
    virtual void unknown698();
    virtual void unknown6a0();
    virtual void unknown6a8();
    virtual void unknown6b0();
    virtual void unknown6b8();
    virtual void unknown6c0();
    virtual void unknown6c8();
    virtual void unknown6d0();
    virtual void unknown6d8();
    virtual void unknown6e0();
    virtual void unknown6e8();
    virtual void unknown6f0();
    virtual void unknown6f8();
    virtual void unknown700();
    virtual void unknown708();
    virtual void unknown710();
    virtual void unknown718();
    virtual void unknown720();
    virtual void unknown728();
    virtual void unknown730();
    virtual void unknown738();
    virtual void unknown740();
    virtual void unknown748();
    virtual void unknown750();
    virtual void unknown758();
    virtual void unknown760();
    virtual void unknown768();
    virtual void unknown770();
    virtual void unknown778();
    virtual void unknown780();
    virtual void unknown788();
    virtual void unknown790();
    virtual void unknown798();
    virtual void unknown7a0();
    virtual void unknown7a8();
    virtual void unknown7b0();
    virtual void unknown7b8();
    virtual void unknown7c0();
    virtual void unknown7c8();
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
};

class TESObjectREFR : public TESFormStandIn, public BSHandleRefObject
{
public:
    uint64_t unknown030;
    uint64_t unknown038;
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
    uint64_t unknown060;
    uint64_t unknown068;
    uint64_t unknown070;
    uint64_t unknown078;
    uint64_t unknown080;
    uint64_t unknown088;
    uint64_t unknown090;
    uint64_t unknown098;
    uint64_t unknown0a0;
    uint64_t unknown0a8;
    uint64_t unknown0b0;
    TESObjectCELL* pParentCell;
    uint64_t unknown0c0;
    uint64_t unknown0c8;
    uint64_t unknown0d0;
    uint64_t unknown0d8;
    uint64_t unknown0e0;
    uint64_t unknown0e8;
    uint64_t unknown0f0;
    uint64_t unknown0f8;
    ExtraDataList* pExtraList;
    uint64_t unknown108;
};

class MagicTargetStandIn
{
public:
    virtual ~MagicTargetStandIn();
    uint64_t unknown008;
    uint64_t unknown010;
};

class ActorStateStandIn
{
public:
    virtual ~ActorStateStandIn();
    virtual void unknownState008();
    virtual void unknownState010();
    virtual void unknownState018();
    virtual void unknownState020();
    virtual void unknownState028();
    virtual void unknownState030();
    virtual void unknownState038();
    virtual void unknownState040();
    virtual void unknownState048();
    virtual void unknownState050();
    virtual void unknownState058();
    virtual void unknownState060();
    virtual void unknownState068();
    virtual void unknownState070();
    virtual void unknownState078();
    virtual void unknownState080();
    virtual void unknownState088();
    virtual void unknownState090();
    virtual void unknownState098();
    virtual void unknownState0a0();
    virtual void unknownState0a8();
    virtual void unknownState0b0();
    virtual void unknownState0b8();
    virtual void unknownState0c0();
    virtual void unknownState0c8();
    virtual void unknownState0d0();
    virtual void unknownState0d8();
    virtual void unknownState0e0();
    virtual void unknownState0e8();
    virtual void unknownState0f0();
    virtual void unknownState0f8();
    virtual void unknownState100();
    virtual void unknownState108();
    virtual void unknownState110();
    virtual void unknownState118();
    virtual unsigned int GetSitSleepState() const;
    uint64_t unknown008;
};

class MovementControllerNPC;
class IMovementSetGoal
{
public:
    virtual ~IMovementSetGoal();
    virtual void unknown008();
    virtual void unknown010();
    virtual void SetPathingSolution(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& arspSolution, const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);

    static const BSFixedString TypeString;
};

class MovementControllerNPC
{
public:
    virtual ~MovementControllerNPC();
    virtual void unknown008();
    virtual void unknown010();
    virtual IMovementSetGoal* QueryInterface(const BSFixedString& arType);
};

class Actor : public TESObjectREFR, public MagicTargetStandIn, public ActorStateStandIn
{
public:
    void FUN_140dae8e0(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest) const;
    bool FUN_140daf7e0() const;
    bool FUN_140daf800() const;
    bool FUN_140daf860() const;
    bool FUN_140daf7c0() const;
    void BuildRequest(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest, const NiPoint3& arLocation, TESObjectCELL* apCell, TESWorldSpace* apWorldSpace, float afSpeed, BSPathingAvoidNodeArray* apAvoidNodes, bool abUnknown);
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;
    bool IsInSittingSleepingState(bool abUnknown);
    void InitiateMovementBlockedPackage();
    SEX GetAnimationSex() const;

    uint64_t unknown138;
    uint64_t unknown140;
    uint64_t unknown148;
    uint64_t unknown150;
    uint64_t unknown158;
    uint64_t unknown160;
    uint64_t unknown168;
    uint64_t unknown170;
    uint64_t unknown178;
    uint64_t unknown180;
    uint64_t unknown188;
    uint64_t unknown190;
    uint64_t unknown198;
    uint64_t unknown1a0;
    uint64_t unknown1a8;
    uint64_t unknown1b0;
    uint64_t unknown1b8;
    uint64_t unknown1c0;
    uint64_t unknown1c8;
    uint64_t unknown1d0;
    uint64_t unknown1d8;
    uint64_t unknown1e0;
    uint64_t unknown1e8;
    uint64_t unknown1f0;
    uint64_t unknown1f8;
    uint64_t unknown200;
    uint64_t unknown208;
    uint64_t unknown210;
    uint64_t unknown218;
    uint64_t unknown220;
    uint64_t unknown228;
    uint64_t unknown230;
    uint64_t unknown238;
    uint64_t unknown240;
    uint64_t unknown248;
    uint64_t unknown250;
    uint64_t unknown258;
    uint64_t unknown260;
    uint64_t unknown268;
    uint64_t unknown270;
    uint64_t unknown278;
    uint64_t unknown280;
    uint64_t unknown288;
    uint64_t unknown290;
    uint64_t unknown298;
    uint64_t unknown2a0;
    uint64_t unknown2a8;
    uint64_t unknown2b0;
    uint64_t unknown2b8;
    uint64_t unknown2c0;
    uint64_t unknown2c8;
    uint64_t unknown2d0;
    uint64_t unknown2d8;
    uint64_t unknown2e0;
    uint64_t unknown2e8;
    uint64_t unknown2f0;
    uint64_t unknown2f8;
    AIProcess* pCurrentProcess;
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void unknown008() const;
    virtual void unknown010() const;
    virtual void unknown018() const;
    virtual void unknown020() const;
    virtual void unknown028() const;
    virtual void unknown030() const;
    virtual const NiPoint3* GetPosition() const;
    virtual TESObjectCELL* GetCell() const;
    virtual TESWorldSpace* GetWorldSpace() const;
    virtual float GetRadius() const;
    virtual float GetMinSpeed() const;
};

class AIProcess
{
public:
    const IAIWorldLocation* GetSandboxLocation() const;
    void SetSandboxLocation(const IAIWorldLocation* apLocation);
    bool StopCurrentIdle(Actor& arActor, bool abUnknown1, bool abUnknown2);
    void DelayPackAndProcEval(float afDelay);
    void SetActorsAnimation(Actor* apActor, int aiAnimation, bool abUnknown);
    ObjectRefHandle FUN_140e753a0() const;
};

class TESObjectCELL
{
public:
    bool IsInterior() const { return (cCellFlags & 1) != 0; }   // Q14: the cell's interior flag bit
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t unknown038;
    unsigned char cCellFlags;
};

class Pathing;
TESObjectCELL* FUN_14076c840(Pathing* apPathing, const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& arspCell);
TESWorldSpace* FUN_14076c860(Pathing* apPathing, const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& arspCell);
extern Pathing* DAT_1458cd038;

class Calendar
{
public:
    float FUN_140d1dae0() const;
};
extern Calendar* DAT_1458d0ac0;

class BGSAIOperationsMeter
{
public:
    bool CheckPermissionForPathing();
    void LogPathing();
    bool CheckAndLogPermissionForPathing();
};
extern BGSAIOperationsMeter* DAT_145a01710;

class HandleManager
{
};

template<class Handle> class BSPointerHandleManager;
template<>
class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

template<class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // The look-up through a const handle.
    // @f4-second-body 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        if (arHandle.iBits)
        {
            const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[uiEntryIndex];
            arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                arspSmartPointerOut = 0;
            }
        }
        else
        {
            arspSmartPointerOut = 0;
        }
        return arspSmartPointerOut != 0;
    }

    // The look-up through a handle it may clear; a stale handle is cleared.
    // @f4-second-body 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        if (arHandle.iBits)
        {
            const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[uiEntryIndex];
            arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                arHandle.iBits = 0;
                arspSmartPointerOut = 0;
            }
        }
        else
        {
            arspSmartPointerOut = 0;
        }
        return arspSmartPointerOut != 0;
    }
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandleManager;

template<class TManager> class BSPointerHandleSmartPointer;
// Q14: our own stand-in for the engine's handle smart pointer (the look-up fills the pointer when it is built)
template<class T, class TManager> class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, TManager> > : public NiPointer<T>
{
public:
    explicit BSPointerHandleSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        BSPointerHandleManagerInterface<T, TManager>::GetSmartPointer(arHandle, *this);
    }
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        BSPointerHandleManagerInterface<T, TManager>::GetSmartPointer(arHandle, *this);
    }
};
typedef BSPointerHandleSmartPointer<RefHandleManager> RefSmartPointer;

template<class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

class SubgraphIdentifier
{
public:
    SubgraphIdentifier* FUN_1414a5bd0();   // Q14: the default constructor, called through its address name (the map has no constructor name)
    uint64_t uiIdentifier;
};

namespace InteractionUtils
{
    struct EntryPoint
    {
        NiPoint3 kLocation;
        const void* pFurnitureMarker;
        SubgraphIdentifier kSubgraph;
        float fHeading;
        float fOffsetY;
        float fOffsetZ;
    };

    struct MarkerData
    {
        unsigned int uiMarkerIndex;
        BSScrapArray<EntryPoint> EntryPointsA;
    };

    bool GetAllAvailableEntryPoints(TESObjectREFR& arRef, const TESRace& arRace, SEX aeSex, bool abUnknown1, bool abUnknown2, TESObjectREFR& arFurniture, BSScrapArray<MarkerData>& arMarkersA);
}

struct SandBoxTarget
{
    ObjectRefHandle hTarget;
    BGSSandbox::PROCEDURE eProcedure;
    unsigned int uiFailed;
    unsigned int uiFurnitureIndex;
    int iScore;
};

struct SandboxFurnitureInfo
{
    int iAttemptIndex;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spPathRequest;
    InteractionUtils::EntryPoint kEntry;
    unsigned int uiMarkerIndex;
    unsigned int uiTargetIndex;
    uint64_t unknown048;
};

class BGSProcessParams
{
public:
    Actor* pActor;
};

class BGSProcessContext
{
public:
    BGSProcessContext(BGSProcessParams& arParams, IProcedureTreeExecState& arExecState, bool abSuccessCompletesPackage)
        : rParams(arParams), rExecState(arExecState), bNodeDone(false), bNodeSucceeded(false), bSuccessCompletesPackage(abSuccessCompletesPackage)
    {
    }
    bool QFailed() const { return bNodeDone && !bNodeSucceeded; }
    void SetNodeFailed();

    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
};

class BGSProcedureSitSleepExecState : public IProcedureTreeExecState
{
public:
    void Process(BGSProcessContext& arContext);
    void SetPathRequest(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);
};

class BGSProcedureEatExecState : public IProcedureTreeExecState
{
public:
    void Process(BGSProcessContext& arContext);
};

class BGSProcedureWanderExecState : public IProcedureTreeExecState
{
public:
    void Process(BGSProcessContext& arContext, bool abUnknown);
    void SetTimeRemaining(float afTime);
};

class BGSProcedureUseIdleMarkerExecState : public IProcedureTreeExecState
{
public:
    void Process(BGSProcessContext& arContext);
};

extern float DAT_14371c578;
extern float DAT_143795140;
extern float DAT_143795158;

float GetAngleDelta(float afAngle1, float afAngle2);

namespace
{
    // Q14: takes the heading of a goal that has one of its own, when the path starts at that goal
    inline void CheckGoalHeading(const BSPathingLocation& arLocation, float afGoalHeading, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& arspSolution, float& arfHeading, bool& arbHasClientGoal)
    {
        if ((arLocation.uiClientData & 3) == 1)
        {
            const BSPathingNode* pFirstNode = arspSolution->GetFirstNode();
            if (fabsf(arLocation.Location.x - pFirstNode->Location.Location.x) < 1.0f && fabsf(arLocation.Location.y - pFirstNode->Location.Location.y) < 1.0f)
                arfHeading = afGoalHeading;
            arbHasClientGoal = true;
        }
    }

    // True when the path neither turns too sharply at its ends nor is too long.
    // @f4-second-body 0x1406fb0b0
    bool PathIsSmooth(Actor* apActor, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> aspRequest, BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> aspSolution, float afHeading)
    {
        bool bSmooth = true;
        if (apActor && aspSolution && aspSolution->CurrentPathingNodes.QSize() > 1)
        {
            BSPathingSpline kSpline;
            const unsigned int uiNode = aspSolution->CurrentPathingNodes.QSize() - 2;
            const BSPathingNode& rNode = aspSolution->CurrentPathingNodes[uiNode];
            const BSPathingNode& rNextNode = aspSolution->CurrentPathingNodes[uiNode + 1];
            kSpline.SetKeys(rNode.Location.Location, rNode.Tangent, rNextNode.Location.Location, rNextNode.Tangent, false);
            NiPoint3 kPoint;
            kSpline.Interpolate(0.95f, kPoint);
            NiPoint3 kDirection;
            kDirection = aspSolution->GetLastNode()->Location.Location - kPoint;
            if (kDirection.x != 0.0f || kDirection.y != 0.0f)
            {
                if (fabsf(GetAngleDelta(afHeading, kDirection.GetZAngleFromVector())) >= DAT_14371c578)
                    bSmooth = false;
                bool bHasClientGoal = false;
                if (bSmooth)
                {
                    if (apActor->pCurrentProcess && apActor->pCurrentProcess->FUN_140e753a0().iBits != 0)
                    {
                        float fHeading = 3.402823466e+38f;
                        CheckGoalHeading(aspRequest->kGoal.Location, aspRequest->kGoal.fHeading, aspSolution, fHeading, bHasClientGoal);
                        for (unsigned int uiGoal = 0; uiGoal < aspRequest->AlternateGoalsA.QSize() && fHeading == 3.402823466e+38f; ++uiGoal)
                            CheckGoalHeading(aspRequest->AlternateGoalsA[uiGoal].Location, aspRequest->AlternateGoalsA[uiGoal].fHeading, aspSolution, fHeading, bHasClientGoal);
                        if (fHeading == 3.402823466e+38f)
                        {
                            if (bHasClientGoal)
                                bSmooth = false;
                        }
                        else
                        {
                            const BSPathingNode& rFirstNode = aspSolution->CurrentPathingNodes[0];
                            const BSPathingNode& rSecondNode = aspSolution->CurrentPathingNodes[1];
                            kSpline.SetKeys(rFirstNode.Location.Location, rFirstNode.Tangent, rSecondNode.Location.Location, rSecondNode.Tangent, false);
                            kSpline.Interpolate(0.1f, kDirection);
                            kDirection = kDirection - aspSolution->GetFirstNode()->Location.Location;
                            if ((kDirection.x != 0.0f || kDirection.y != 0.0f) && fabsf(GetAngleDelta(fHeading, kDirection.GetZAngleFromVector())) >= 0.7f)
                                bSmooth = false;
                        }
                    }
                    if (bSmooth)
                    {
                        float fMaxLength = DAT_143795140;
                        if (!bHasClientGoal)
                            fMaxLength += DAT_143795158;
                        if (fMaxLength > aspSolution->ComputeDetailedPathLength())
                            bSmooth = false;
                    }
                }
            }
        }
        return bSmooth;
    }
}

// Q14: the thread's memory context, set for a scope
struct ScopedMemoryContext
{
    ScopedMemoryContext(unsigned int auiContext) : uiOldContext(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiOldContext; }

    unsigned int uiOldContext;
};

inline bool UsesFurniture(BGSSandbox::PROCEDURE aeProcedure)   // Q14: the furniture procedures (eat, wander, idle marker)
{
    switch (aeProcedure)
    {
    case BGSSandbox::PROCEDURE_EAT:
    case BGSSandbox::PROCEDURE_WANDER:
    case BGSSandbox::PROCEDURE_IDLE_MARKER:
        return true;
    default:
        return false;
    }
}

inline bool WorksWithoutTarget(BGSSandbox::PROCEDURE aeProcedure)   // Q14: the procedures that run without a target reference (eat, wander)
{
    switch (aeProcedure)
    {
    case BGSSandbox::PROCEDURE_EAT:
    case BGSSandbox::PROCEDURE_WANDER:
        return true;
    default:
        return false;
    }
}

inline float SqrLength(const NiPoint3& arPoint)
{
    return arPoint.x * arPoint.x + arPoint.y * arPoint.y + arPoint.z * arPoint.z;
}

inline float MaxFloat(float afA, float afB)   // Q14: the larger of two values, passed by value
{
    return afA > afB ? afA : afB;
}

inline AITimeStamp MakeTimeStamp(float afTime)   // Q14: a time stamp built from a time
{
    AITimeStamp kStamp;
    kStamp.fTimeStamp = afTime;
    return kStamp;
}

class BGSPackageDataRef
{
public:
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
};

class BGSProcedureSandboxExecState : public IProcedureTreeExecState
{
protected:
    bool UpdateIsActorAtLocation(Actor& arActor);
    unsigned int PickProcedure(BGSProcessContext& arContext, Actor& arActor, bool abUnknown1, unsigned int auiTarget, bool abUnknown2);
    bool ShouldPickNewProcedure(Actor* apActor);
    bool MoveToNextLocation(Actor& arActor);
    bool ForgetTargetAndPickProcedure(BGSProcessContext& arContext, Actor& arActor);
    void SetProcedureAndTarget(BGSProcessContext& arContext, BGSSandbox::PROCEDURE aeProcedure, ObjectRefHandle ahTarget);
    void ProcessHigh(BGSProcessContext& arContext);
private:
    bool GenerateAndSubmitPathRequestToRandomFurniture(Actor* apActor);

public:
    BGSSandbox::STATE eState;
    BSTArray<SandBoxTarget, BSTArrayHeapAllocator> PotentialTargets;
    BSTArray<SandboxFurnitureInfo, BSTArrayHeapAllocator> PotentialFurnitures;
    const IAIWorldLocation* pLocation;
    const PackageTarget* pAllowedTargets;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spPathRequest;
    BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> spPathToFurnitureQueue;
    int iNumPendingPathRequests;
    unsigned int uiBitFlag;
    BGSSandbox::PROCEDURE eProcedure;
    IProcedureTreeExecState* pProcedureExecState;
    BGSPackageDataRef TargetWrapper;
    float fProcedureDuration;
    float fLastTimeChanged;
    AITimeStamp NextTimeToChangeLocations;
    AITimeStamp NextTimeToScanWorld;
    AITimeStamp AtLocationLongEnough;
    int iIdleMarkers;
    float HeightUp;
    float HeightDown;
    ObjectRefHandle hCurrentTargetObject;
    unsigned char cCurrentTargetMarker;
    ObjectRefHandle hPrevTargetObject;
    unsigned int iActivityStartDay;
    float fActivityStartHour;
    float fActivityDuration;
    float fEnergy;
    float fMinWanderDist;
    int eActivity;
    unsigned char ucProcedureWeight[7];
    bool bStarted;
    bool bShouldPickNewProcedure;
    bool bChair;
    bool bBed;
    bool bWanderPreferred;
    bool bMightHaveNextLocation;
    bool bReservationWasStolen;
    bool bUseOwnedOnly;
    bool bSceneFiller;
};

inline float RemainingTime(float afTimeStamp)   // Q14: the time left until a stamp, against the current AI time
{
    return afTimeStamp - DAT_145ac7a08;
}

// src: PC_PDB_2019 0x1406f46d0
void BGSProcedureSandboxExecState::ProcessHigh(BGSProcessContext& arContext)
{
    Actor* pActor = arContext.rParams.pActor;
    AIProcess* pProcess = pActor->pCurrentProcess;

    if (spPathRequest)
    {
        BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spcurrentRequest;
        pActor->FUN_140dae8e0(spcurrentRequest);
        if (spPathRequest.pPtr != spcurrentRequest.pPtr && !pActor->FUN_140daf7e0())
        {
            if (spcurrentRequest && pActor->FUN_140daf800())
            {
                unsigned int uiClassType = spcurrentRequest->GetClassType();
                if (uiClassType != PathingRequestClosePoint::FUN_14078e840() && uiClassType != PathingRequestStopMoving::FUN_140798c50())
                    spPathRequest.reset();
            }
            else
            {
                spPathRequest.reset();
            }
        }
    }

    if (pProcess)
    {
        float fRadius = pLocation->GetRadius();
        if (!pActor->pCurrentProcess->GetSandboxLocation())
            pActor->pCurrentProcess->SetSandboxLocation(pLocation);
        bool bAtLocation = UpdateIsActorAtLocation(*pActor);
        RefSmartPointer sptarget((ObjectRefHandle(hCurrentTargetObject)));
        bool bMoveToLocation = false;
        bool bForget = false;
        if (!spPathRequest)
        {
            bMoveToLocation = !bAtLocation;
        }
        else
        {
            const BSPathingLocation& rLocation = spPathRequest->kStart;
            BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> splocCell = rLocation.GetCell();
            TESObjectCELL* pCell = FUN_14076c840(DAT_1458cd038, splocCell);
            TESWorldSpace* pWorldSpace = FUN_14076c860(DAT_1458cd038, splocCell);
            if (pCell && !pCell->IsInterior())
                pCell = 0;
            TESWorldSpace* pSandboxWorldSpace = pLocation->GetWorldSpace();
            TESObjectCELL* pSandboxCell = pLocation->GetCell();
            if (pSandboxCell && !pSandboxCell->IsInterior())
                pSandboxCell = 0;
            bool bSameSpace = false;
            if (!pSandboxCell)
            {
                if (!pCell && pSandboxWorldSpace == pWorldSpace)
                    bSameSpace = true;
            }
            else if (pSandboxCell == pCell)
            {
                bSameSpace = true;
            }
            float fMaxDistance = DAT_14371bc90 + fRadius;
            if (bSameSpace && fRadius >= 0.0f)
            {
                NiPoint3 kOffset = rLocation.Location;
                kOffset -= *pLocation->GetPosition();
                bMoveToLocation = SqrLength(kOffset) > fMaxDistance * fMaxDistance;
            }
        }

        if (bMoveToLocation)
        {
            if (!pActor->FUN_140daf7e0() && DAT_145a01710->CheckAndLogPermissionForPathing())
            {
                ScopedMemoryContext kMemoryContext(0x4a);
                float fSpeed = MaxFloat(pLocation->GetMinSpeed(), DAT_14302e5b4);
                spPathRequest = new PathingRequest;
                const IAIWorldLocation* pTargetLocation = pLocation;
                pActor->BuildRequest(spPathRequest, *pTargetLocation->GetPosition(), pTargetLocation->GetCell(), pTargetLocation->GetWorldSpace(), fSpeed, 0, false);
                spPathRequest->kStart.SetSandboxClientData();
                pActor->SetPathfindingGoal(spPathRequest);
                eState = BGSSandbox::STATE_START;
            }
            return;
        }
        else
        {
            unsigned int eSitState = pActor->GetSitSleepState();
            switch (eState)
            {
            case BGSSandbox::STATE_START:
                if (!pActor->FUN_140daf800() || !(RemainingTime(AtLocationLongEnough.fTimeStamp) > 0.0f))
                    eState = BGSSandbox::STATE_CHOOSE;
                break;

            case BGSSandbox::STATE_CHOOSE:
                fLastTimeChanged = DAT_1458d0ac0->FUN_140d1dae0();
                if ((eProcedure == BGSSandbox::PROCEDURE_EAT || eProcedure == BGSSandbox::PROCEDURE_IDLE) && eSitState == 3 && hCurrentTargetObject == pActor->pCurrentProcess->FUN_140e753a0())
                {
                    eState = BGSSandbox::STATE_ACTIVE;
                }
                else
                {
                    if (pActor->IsInSittingSleepingState(false))
                        pProcess->StopCurrentIdle(*pActor, false, true);
                    eState = BGSSandbox::STATE_APPROACH;
                }
                // fall through: the approach checks run at once
            case BGSSandbox::STATE_APPROACH:
                switch (eProcedure)
                {
                case BGSSandbox::PROCEDURE_SIT:
                case BGSSandbox::PROCEDURE_IDLE:
                case BGSSandbox::PROCEDURE_DIALOGUE:
                    fLastTimeChanged = DAT_1458d0ac0->FUN_140d1dae0();
                    if (eSitState == 3 && hCurrentTargetObject == pActor->pCurrentProcess->FUN_140e753a0())
                    {
                        float fDelay = fProcedureDuration < DAT_14371bcd8 ? fProcedureDuration : DAT_14371bcd8;   // Q14: the delay is taken before the state changes
                        eState = BGSSandbox::STATE_ACTIVE;
                        pProcess->DelayPackAndProcEval(fDelay);
                    }
                    break;
                case BGSSandbox::PROCEDURE_SLEEP:
                    fLastTimeChanged = DAT_1458d0ac0->FUN_140d1dae0();
                    if (eSitState == 7 && hCurrentTargetObject == pActor->pCurrentProcess->FUN_140e753a0())
                    {
                        float fDelay = fProcedureDuration < DAT_14371bcd8 ? fProcedureDuration : DAT_14371bcd8;   // Q14: the delay is taken before the state changes
                        eState = BGSSandbox::STATE_ACTIVE;
                        pProcess->DelayPackAndProcEval(fDelay);
                    }
                    break;
                case BGSSandbox::PROCEDURE_EAT:
                    if (eSitState - 1 <= 2 && hCurrentTargetObject == pActor->pCurrentProcess->FUN_140e753a0())
                    {
                        float fDelay = fProcedureDuration < DAT_14371bcd8 ? fProcedureDuration : DAT_14371bcd8;   // Q14: the delay is taken before the state changes
                        eState = BGSSandbox::STATE_ACTIVE;
                        pProcess->DelayPackAndProcEval(fDelay);
                    }
                    break;
                case BGSSandbox::PROCEDURE_WANDER:
                    eState = BGSSandbox::STATE_ACTIVE;
                    break;
                case BGSSandbox::PROCEDURE_IDLE_MARKER:
                    fLastTimeChanged = DAT_1458d0ac0->FUN_140d1dae0();
                    break;
                }
                // fall through: the active state runs at once
            case BGSSandbox::STATE_ACTIVE:
                if (eProcedure == BGSSandbox::PROCEDURE_IDLE && eSitState == 3 && hCurrentTargetObject == pActor->pCurrentProcess->FUN_140e753a0())
                {
                    SetProcedureAndTarget(arContext, BGSSandbox::PROCEDURE_EAT, hCurrentTargetObject);
                }
                else if (DAT_145a01710->CheckPermissionForPathing() && ShouldPickNewProcedure(pActor))
                {
                    if (MoveToNextLocation(*pActor))
                    {
                        ScopedMemoryContext kMemoryContext(0x4a);
                        float fSpeed = MaxFloat(pLocation->GetMinSpeed(), DAT_14302e5b4);
                        // Q14: both arms are equal on purpose. The original keeps bAtLocation alive here, but the condition it tested is not known.
                        if (bAtLocation)
                            DAT_145a01710->LogPathing();
                        else
                            DAT_145a01710->LogPathing();
                        spPathRequest = new PathingRequest;
                        const IAIWorldLocation* pTargetLocation = pLocation;
                        pActor->BuildRequest(spPathRequest, *pTargetLocation->GetPosition(), pTargetLocation->GetCell(), pTargetLocation->GetWorldSpace(), fSpeed, 0, false);
                        spPathRequest->kStart.SetSandboxClientData();
                        pActor->SetPathfindingGoal(spPathRequest);
                        pProcess->StopCurrentIdle(*pActor, false, true);
                        eState = BGSSandbox::STATE_CHOOSE;
                        NextTimeToScanWorld = MakeTimeStamp(-3.402823466e+38f);
                        break;
                    }
                    PickProcedure(arContext, *pActor, false, 0xffffffff, false);
                }
                {
                    RefSmartPointer spsandboxTarget((ObjectRefHandle(hCurrentTargetObject)));
                    bool bContinue;
                    if (spsandboxTarget || WorksWithoutTarget(eProcedure))
                    {
                        bContinue = true;
                        switch (eProcedure)
                        {
                        case BGSSandbox::PROCEDURE_SIT:
                        case BGSSandbox::PROCEDURE_IDLE:
                        case BGSSandbox::PROCEDURE_DIALOGUE:
                        {
                            BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spactorRequest;
                            pActor->FUN_140dae8e0(spactorRequest);
                            if (spactorRequest.pPtr != spPathRequest.pPtr || !pActor->FUN_140daf860())
                            {
                                BGSProcedureSitSleepExecState* pSitSleep = static_cast<BGSProcedureSitSleepExecState*>(pProcedureExecState);
                                BGSProcessContext sitContext(arContext.rParams, *pSitSleep, false);
                                pSitSleep->Process(sitContext);
                                pActor->FUN_140dae8e0(spPathRequest);
                            }
                            break;
                        }
                        case BGSSandbox::PROCEDURE_SLEEP:
                        {
                            BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spactorRequest;
                            pActor->FUN_140dae8e0(spactorRequest);
                            if (spactorRequest.pPtr != spPathRequest.pPtr || !pActor->FUN_140daf860())
                            {
                                BGSProcedureSitSleepExecState* pSitSleep = static_cast<BGSProcedureSitSleepExecState*>(pProcedureExecState);
                                BGSProcessContext sleepContext(arContext.rParams, *pSitSleep, false);
                                pSitSleep->Process(sleepContext);
                                pActor->FUN_140dae8e0(spPathRequest);
                            }
                            break;
                        }
                        case BGSSandbox::PROCEDURE_EAT:
                            if ((pActor->GetSitSleepState() == 3 && hCurrentTargetObject == pActor->pCurrentProcess->FUN_140e753a0()) || !pActor->FUN_140daf800())
                            {
                                BGSProcedureEatExecState* pEat = static_cast<BGSProcedureEatExecState*>(pProcedureExecState);
                                BGSProcessContext eatContext(arContext.rParams, *pEat, false);
                                pEat->Process(eatContext);
                                pActor->FUN_140dae8e0(spPathRequest);
                                bContinue = !eatContext.bNodeDone;
                            }
                            break;
                        case BGSSandbox::PROCEDURE_WANDER:
                        {
                            BGSProcedureWanderExecState* pWander = static_cast<BGSProcedureWanderExecState*>(pProcedureExecState);
                            bContinue = false;
                            if (bAtLocation)
                            {
                                BGSProcessContext wanderContext(arContext.rParams, *pWander, false);
                                pWander->Process(wanderContext, false);
                                BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spactorRequest;
                                pActor->FUN_140dae8e0(spactorRequest);
                                if (spactorRequest && spactorRequest->GetClassType() != PathingRequestClosePoint::FUN_14078e840() && spactorRequest.pPtr != spPathRequest.pPtr)
                                    spPathRequest = spactorRequest;
                                bContinue = !wanderContext.bNodeDone;
                            }
                            else if (pActor->FUN_140daf860())
                            {
                                spPathRequest = BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>();
                                pWander->SetTimeRemaining(0.0f);
                                eState = BGSSandbox::STATE_CHOOSE;
                                pActor->InitiateMovementBlockedPackage();
                            }
                            break;
                        }
                        case BGSSandbox::PROCEDURE_IDLE_MARKER:
                        {
                            BGSProcedureUseIdleMarkerExecState* pUseIdleMarker = static_cast<BGSProcedureUseIdleMarkerExecState*>(pProcedureExecState);
                            BGSProcessContext useIdleMarkerContext(arContext.rParams, *pUseIdleMarker, false);
                            pUseIdleMarker->Process(useIdleMarkerContext);
                            pActor->FUN_140dae8e0(spPathRequest);
                            if (eState == BGSSandbox::STATE_APPROACH && pActor->FUN_140daf7c0())
                            {
                                float fDelay = fProcedureDuration < DAT_14371bcd8 ? fProcedureDuration : DAT_14371bcd8;
                                eState = BGSSandbox::STATE_ACTIVE;
                                pProcess->DelayPackAndProcEval(fDelay);
                            }
                            bContinue = !useIdleMarkerContext.QFailed();
                            break;
                        }
                        default:
                            bContinue = false;
                            break;
                        }
                    }
                    else
                    {
                        bContinue = false;
                    }
                    if (eState != BGSSandbox::STATE_FIND_FURNITURE && (!bContinue || (spPathRequest && pActor->FUN_140daf860())))
                        bForget = !ForgetTargetAndPickProcedure(arContext, *pActor);
                }
                break;

            case BGSSandbox::STATE_FIND_FURNITURE:
            {
                bool bPickNow = false;
                if ((unsigned int)iNumPendingPathRequests <= 2)
                {
                    unsigned int uiNewRequests = 5 - iNumPendingPathRequests;
                    for (unsigned int uiRequest = 0; uiRequest < uiNewRequests; ++uiRequest)
                        GenerateAndSubmitPathRequestToRandomFurniture(pActor);
                    if (iNumPendingPathRequests == 0)
                        bPickNow = true;
                }
                if (iNumPendingPathRequests > 0)
                {
                    BSActorPathingMessage pathMessage;
                    while (spPathToFurnitureQueue && spPathToFurnitureQueue->TryPop(pathMessage))
                    {
                        --iNumPendingPathRequests;
                        for (unsigned int uiIndex = 0; uiIndex < PotentialFurnitures.QSize(); ++uiIndex)
                        {
                            if (PotentialFurnitures[uiIndex].spPathRequest.pPtr == pathMessage.spRequest.pPtr)
                            {
                                RefSmartPointer spref(PotentialTargets[PotentialFurnitures[uiIndex].uiTargetIndex].hTarget);
                                bool bUsePath = false;
                                if (spref && pathMessage.eResult == 0)
                                {
                                    InteractionUtils::EntryPoint targetEntry;
                                    targetEntry.kSubgraph.FUN_1414a5bd0();
                                    targetEntry = PotentialFurnitures[uiIndex].kEntry;
                                    bUsePath = PathIsSmooth(pActor, pathMessage.spRequest, pathMessage.spSolution, targetEntry.fHeading);
                                }
                                if (bUsePath)
                                {
                                    eState = BGSSandbox::STATE_APPROACH;
                                    PickProcedure(arContext, *pActor, false, PotentialFurnitures[uiIndex].uiTargetIndex, true);
                                    spPathToFurnitureQueue.reset();
                                    iNumPendingPathRequests = 0;
                                    if (UsesFurniture(eProcedure))
                                    {
                                        bForget = true;
                                    }
                                    else
                                    {
                                        spPathRequest = pathMessage.spRequest;
                                        IMovementSetGoal* pSetGoal = pActor->QMovementControllerNPC()->QueryInterface(IMovementSetGoal::TypeString);
                                        if (pSetGoal)
                                            pSetGoal->SetPathingSolution(pathMessage.spSolution, pathMessage.spRequest);
                                        static_cast<BGSProcedureSitSleepExecState*>(pProcedureExecState)->SetPathRequest(spPathRequest);
                                    }
                                }
                                else
                                {
                                    PotentialFurnitures[uiIndex].spPathRequest.reset();
                                }
                                uiIndex = PotentialFurnitures.QSize();
                            }
                        }
                    }
                }
                else
                {
                    bPickNow = true;
                }
                if (!bPickNow)
                    break;
                eState = BGSSandbox::STATE_APPROACH;
                unsigned int uiTarget = PickProcedure(arContext, *pActor, false, 0xffffffff, false);
                if (uiTarget == 0xffffffff)
                    break;
                if (pProcess->FUN_140e753a0() == ObjectRefHandle(PotentialTargets[uiTarget].hTarget) || UsesFurniture(PotentialTargets[uiTarget].eProcedure))
                {
                    if (!UsesFurniture(PotentialTargets[uiTarget].eProcedure))
                        eState = BGSSandbox::STATE_ACTIVE;
                    PickProcedure(arContext, *pActor, false, uiTarget, false);
                    break;
                }
                {
                    BSScrapArray<InteractionUtils::MarkerData> markersA;
                    bool bFound = false;
                    RefSmartPointer sptargetFurn((ObjectRefHandle(PotentialTargets[uiTarget].hTarget)));
                    eState = BGSSandbox::STATE_APPROACH;
                    if (sptargetFurn)
                    {
                        BSAutoWriteLock kLock(&sptargetFurn->pExtraList->kLock);
                        TESRace* pRace = pActor->GetVisualsRace();
                        if (pRace)
                            InteractionUtils::GetAllAvailableEntryPoints(*pActor, *pRace, pActor->GetAnimationSex(), false, true, *sptargetFurn, markersA);
                    }
                    if (markersA.QSize() == 0)
                    {
                        PotentialTargets[uiTarget].uiFailed = 1;
                    }
                    else
                    {
                        for (unsigned int uiMarker = 0; uiMarker < markersA.QSize() && !bFound; ++uiMarker)
                        {
                            for (unsigned int uiEntry = 0; uiEntry < markersA[uiMarker].EntryPointsA.QSize() && !bFound; ++uiEntry)
                            {
                                InteractionUtils::MarkerData& rMarker = markersA[uiMarker];
                                if (rMarker.EntryPointsA[uiEntry].fOffsetY == 3.402823466e+38f && rMarker.EntryPointsA[uiEntry].fOffsetZ == 3.402823466e+38f)
                                {
                                    bFound = true;
                                    SandboxFurnitureInfo& rFurniture = PotentialFurnitures[PotentialTargets[uiTarget].uiFurnitureIndex];
                                    rFurniture.kEntry = rMarker.EntryPointsA[uiEntry];
                                    rFurniture.uiMarkerIndex = rMarker.uiMarkerIndex;
                                }
                            }
                        }
                    }
                    if (bFound)
                        PickProcedure(arContext, *pActor, false, uiTarget, true);
                    else
                        bForget = true;
                }
                break;
            }
            }

            if (bForget)
            {
                spPathRequest = BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>();
                if (pActor->IsInSittingSleepingState(false))
                {
                    pProcess->StopCurrentIdle(*pActor, false, true);
                    pActor->unknown7c8();
                }
                else
                {
                    pActor->InitiateMovementBlockedPackage();
                }
            }
            else if (pActor->FUN_140daf800())
            {
                pProcess->SetActorsAnimation(pActor, 0x41, true);
            }
        }
    }
    else
    {
        arContext.SetNodeFailed();
    }
}
}   // namespace f4m_1406f46d0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
