// src/f4staging/f4blk_140e50000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include "Actor.h"

// @f4 0x140e5fa00
namespace f4m_140e5fa00 {
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {};

class BSNavmeshInfo;
class BSPathingCell {
public:
    virtual ~BSPathingCell();
    long refCount;
};
template <class T, class Policy> class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    BSTSmartPointer(T* p) : ptr(p) {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }
    ~BSTSmartPointer() {
        T* p = ptr;
        if (p && !_InterlockedDecrement(&p->refCount))
            delete p;
    }
    T* ptr;
};
struct BSTSmartPointerIntrusiveRefCount;
typedef BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> BSPathingCellPtr;

class BSPathingLocation {
public:
    BSPathingLocation& operator=(const BSPathingLocation& arLoc);
    ~BSPathingLocation();

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCellPtr spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

struct BSPathingStart {
    BSPathingLocation Location;
    float Tangent;
    void SetLocation(const BSPathingLocation& arDestination) {
        unsigned char data = Location.uiClientData;
        Location = arDestination;
        Location.uiClientData = data;
    }
};
struct BSPathingGoal {
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};
struct BSPathingActorAttributes {
    float fRadius;
    float fHeight;
    float fFloatHeight;
    void* spLockData;
    unsigned uiData;
    unsigned char ucTraversalFlags;
};
class __declspec(novtable) BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    long refCount;
    BSPathingStart Start;
    BSPathingGoal Goal;
    unsigned __int64 Restrictions[3];
    unsigned __int64 SearchParameters[2];
    BSPathingActorAttributes ActorAttributes;
    unsigned __int64 ActorAvoidanceParameters[4];
    void* spDefaultParameters;
    unsigned __int64 MeanderSettings[3];
    BSTArray<BSPathingStart, BSTArrayHeapAllocator> OptionalStartArray;
    bool bShouldMotionCorrectStartIdle;
    bool bRequiresPathStartIdle;
    bool bDisablePathEndIdle;
};
class __declspec(novtable) PathingRequest : public BSPathingRequest {
public:
    ~PathingRequest();
};
class IValidateGoalFunctor {
public:
    virtual ~IValidateGoalFunctor();
    long refCount;
};
class __declspec(novtable) PathingRequestClosePoint : public PathingRequest {
public:
    PathingRequestClosePoint();
    BSTSmartPointer<IValidateGoalFunctor, BSTSmartPointerIntrusiveRefCount> spValidGoalFunc;
    BSPathingLocation MinDistLoc;
    float fMinDistance;
    float fMaxDistance;
    bool bPreferredTrisOnly;
    bool NonPreferredTrisOnly;
    bool bStochastic;
    bool bSucceeded;
};
template <class T> class BSPathfindingTemporary : public T {
public:
    BSPathfindingTemporary() { _InterlockedIncrement(&this->refCount); }
    virtual ~BSPathfindingTemporary() { _InterlockedDecrement(&this->refCount); }
};
typedef BSTSmartPointer<PathingRequestClosePoint, BSTSmartPointerIntrusiveRefCount> PathingRequestClosePointPtr;

class TESWorldSpace;
class TESObjectCELL;
class BSPathingAvoidNodeArray;
class ActorState;
struct MovementStateMethods {
    void* precedingMethods[36];
    unsigned (*DoGetSitSleepState)(const ActorState*);
};
class ActorState {
public:
    MovementStateMethods* methods;
};
class TESObjectREFR : public TESForm {
public:
    char referenceState[0x98];
    TESObjectCELL* pParentCell;
    TESWorldSpace* GetWorldspace();
};
class Actor : public TESObjectREFR {
public:
    char actorState[0x68];
    ActorState movement;
    bool SetPathfindingGoal(const NiPoint3&, TESObjectCELL*, TESWorldSpace*, float, BSPathingAvoidNodeArray*);
};
class TESPackage : public TESForm {
public:
    char packageData[0xa0];
    int ePROCEDURE_TYPE;
    const NiPoint3 GetLocationCoord(Actor*);
    unsigned GetLocationRadius(Actor*);
};
class TESDataHandler {
public:
    TESObjectCELL* GetCellFromWorldCoord(float, float, TESWorldSpace*, bool);
};
extern TESDataHandler* DAT_1458cf080;
class Pathing {
public:
    BSPathingLocation MakePathingLocation(const NiPoint3&, TESObjectCELL*);
    void FindClosePoint(const PathingRequestClosePointPtr&, NiPoint3*);
};
extern Pathing* DAT_1458cd038;
class AIProcess {
public:
    void AddToProcedureIndexRunning(Actor*, int);
    void ProcessGetUpOneHour(Actor*);
private:
    bool ProcessWanderOneHour_High(Actor*);
};
extern TESPackage* FUN_140e2a710(AIProcess*);

// src: PC_PDB_2019 0x140e5fa00
bool AIProcess::ProcessWanderOneHour_High(Actor* apActor)
{
    if (!apActor->pParentCell)
        return false;
    TESPackage* package = FUN_140e2a710(this);
    if (!package)
        return false;
    if (package->ePROCEDURE_TYPE != 1)
        AddToProcedureIndexRunning(apActor, -1);
    NiPoint3 pointP = package->GetLocationCoord(apActor);
    TESObjectCELL* cell = apActor->pParentCell;
    if (!cell) {
        TESDataHandler* handler = DAT_1458cf080;
        TESWorldSpace* world = apActor->GetWorldspace();
        cell = handler->GetCellFromWorldCoord(pointP.x, pointP.y, world, false);
    }
    BSPathfindingTemporary<PathingRequestClosePoint> closePointRequest;
    closePointRequest.Start.SetLocation(DAT_1458cd038->MakePathingLocation(pointP, cell));
    closePointRequest.fMinDistance = 32.0f;
    closePointRequest.fMaxDistance = static_cast<float>(package->GetLocationRadius(apActor));
    DAT_1458cd038->FindClosePoint(&closePointRequest, &pointP);
    if (apActor->movement.methods->DoGetSitSleepState(&apActor->movement))
        ProcessGetUpOneHour(apActor);
    TESObjectCELL* goalCell = apActor->pParentCell;
    TESWorldSpace* goalWorld = apActor->GetWorldspace();
    apActor->SetPathfindingGoal(pointP, goalCell, goalWorld, 100.0f, 0);
    return false;
}
}   // namespace f4m_140e5fa00

// @f4 0x140e5fc50
namespace f4m_140e5fc50 {
class TESForm;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}
    ~NiPointer()
    {
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (pObject != apObject) {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = pObject;
            pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

class HandleManager;

// One slot of the engine's handle table.
struct HandleEntry
{
    unsigned int iBits;
    BSHandleRefObject* pPointer;
};

extern HandleEntry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apObject);
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arOut)
    {
        unsigned int uiBits = arHandle.iBits;
        if (uiBits) {
            unsigned int uiIndex = uiBits & 0x1fffff;
            unsigned int uiAge = uiBits & 0x3e00000;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            arOut = rEntry.pPointer ? static_cast<T*>(rEntry.pPointer) : 0;
            if (!(rEntry.iBits & 0x4000000) || (rEntry.iBits & 0x3e00000) != uiAge || (arOut->m_uiRefCount >> 11) != uiIndex) {
                arHandle.iBits = 0;
                arOut = 0;
            }
        } else {
            arOut = 0;
        }
        return arOut != 0;
    }
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arOut)
    {
        unsigned int uiBits = arHandle.iBits;
        if (uiBits) {
            unsigned int uiIndex = uiBits & 0x1fffff;
            unsigned int uiAge = uiBits & 0x3e00000;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            arOut = rEntry.pPointer ? static_cast<T*>(rEntry.pPointer) : 0;
            if (!(rEntry.iBits & 0x4000000) || (rEntry.iBits & 0x3e00000) != uiAge || (arOut->m_uiRefCount >> 11) != uiIndex)
                arOut = 0;
        } else {
            arOut = 0;
        }
        return arOut != 0;
    }
};

extern ObjectRefHandle DAT_1438cce04;

// The handle of a reference, or the null handle when nothing holds one.
static inline ObjectRefHandle GetRefHandle(TESObjectREFR* apRef)
{
    if (apRef && !(apRef->m_uiRefCount & 0x3ff))
        return DAT_1438cce04;
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apRef);
}

enum SIT_SLEEP_STATE
{
    SIT_SLEEP_STATE_NORMAL = 0,
    SIT_SLEEP_STATE_IS_SLEEPING = 7,
    SIT_SLEEP_STATE_WANT_TO_WAKE = 9
};

// The actor state's slots, read through its vtable.  src: PC_PDB_2019 (ActorState)
class ActorStateReader
{
public:
    virtual void unresolved_vfunc_0();   // slot 0 (+0x0)
    virtual void unresolved_vfunc_1();   // slot 1 (+0x8)
    virtual void unresolved_vfunc_2();   // slot 2 (+0x10)
    virtual void unresolved_vfunc_3();   // slot 3 (+0x18)
    virtual void unresolved_vfunc_4();   // slot 4 (+0x20)
    virtual void unresolved_vfunc_5();   // slot 5 (+0x28)
    virtual void unresolved_vfunc_6();   // slot 6 (+0x30)
    virtual void unresolved_vfunc_7();   // slot 7 (+0x38)
    virtual void unresolved_vfunc_8();   // slot 8 (+0x40)
    virtual void unresolved_vfunc_9();   // slot 9 (+0x48)
    virtual void unresolved_vfunc_10();   // slot 10 (+0x50)
    virtual void unresolved_vfunc_11();   // slot 11 (+0x58)
    virtual void unresolved_vfunc_12();   // slot 12 (+0x60)
    virtual void unresolved_vfunc_13();   // slot 13 (+0x68)
    virtual void unresolved_vfunc_14();   // slot 14 (+0x70)
    virtual void unresolved_vfunc_15();   // slot 15 (+0x78)
    virtual void unresolved_vfunc_16();   // slot 16 (+0x80)
    virtual void unresolved_vfunc_17();   // slot 17 (+0x88)
    virtual void unresolved_vfunc_18();   // slot 18 (+0x90)
    virtual void unresolved_vfunc_19();   // slot 19 (+0x98)
    virtual void unresolved_vfunc_20();   // slot 20 (+0xa0)
    virtual void unresolved_vfunc_21();   // slot 21 (+0xa8)
    virtual void unresolved_vfunc_22();   // slot 22 (+0xb0)
    virtual void unresolved_vfunc_23();   // slot 23 (+0xb8)
    virtual void unresolved_vfunc_24();   // slot 24 (+0xc0)
    virtual void unresolved_vfunc_25();   // slot 25 (+0xc8)
    virtual void unresolved_vfunc_26();   // slot 26 (+0xd0)
    virtual void unresolved_vfunc_27();   // slot 27 (+0xd8)
    virtual void unresolved_vfunc_28();   // slot 28 (+0xe0)
    virtual void unresolved_vfunc_29();   // slot 29 (+0xe8)
    virtual void unresolved_vfunc_30();   // slot 30 (+0xf0)
    virtual void unresolved_vfunc_31();   // slot 31 (+0xf8)
    virtual void unresolved_vfunc_32();   // slot 32 (+0x100)
    virtual void unresolved_vfunc_33();   // slot 33 (+0x108)
    virtual void unresolved_vfunc_34();   // slot 34 (+0x110)
    virtual void unresolved_vfunc_35();   // slot 35 (+0x118)
    virtual SIT_SLEEP_STATE GetSitSleepState() const;   // slot 36 (+0x120)
};

// The actor's virtual slots past TESForm's.  src: PC_PDB_2019 (Actor vtable)
class ActorVirtuals : public Actor
{
public:
    virtual void unresolved_vfunc_74();   // slot 74 (+0x250)
    virtual void unresolved_vfunc_75();   // slot 75 (+0x258)
    virtual void unresolved_vfunc_76();   // slot 76 (+0x260)
    virtual void unresolved_vfunc_77();   // slot 77 (+0x268)
    virtual void unresolved_vfunc_78();   // slot 78 (+0x270)
    virtual void unresolved_vfunc_79();   // slot 79 (+0x278)
    virtual void unresolved_vfunc_80();   // slot 80 (+0x280)
    virtual void unresolved_vfunc_81();   // slot 81 (+0x288)
    virtual void unresolved_vfunc_82();   // slot 82 (+0x290)
    virtual void unresolved_vfunc_83();   // slot 83 (+0x298)
    virtual void unresolved_vfunc_84();   // slot 84 (+0x2a0)
    virtual void unresolved_vfunc_85();   // slot 85 (+0x2a8)
    virtual void unresolved_vfunc_86();   // slot 86 (+0x2b0)
    virtual void unresolved_vfunc_87();   // slot 87 (+0x2b8)
    virtual void unresolved_vfunc_88();   // slot 88 (+0x2c0)
    virtual void unresolved_vfunc_89();   // slot 89 (+0x2c8)
    virtual void unresolved_vfunc_90();   // slot 90 (+0x2d0)
    virtual void unresolved_vfunc_91();   // slot 91 (+0x2d8)
    virtual void unresolved_vfunc_92();   // slot 92 (+0x2e0)
    virtual void unresolved_vfunc_93();   // slot 93 (+0x2e8)
    virtual void unresolved_vfunc_94();   // slot 94 (+0x2f0)
    virtual void unresolved_vfunc_95();   // slot 95 (+0x2f8)
    virtual void unresolved_vfunc_96();   // slot 96 (+0x300)
    virtual void unresolved_vfunc_97();   // slot 97 (+0x308)
    virtual void unresolved_vfunc_98();   // slot 98 (+0x310)
    virtual void unresolved_vfunc_99();   // slot 99 (+0x318)
    virtual void unresolved_vfunc_100();   // slot 100 (+0x320)
    virtual void unresolved_vfunc_101();   // slot 101 (+0x328)
    virtual void unresolved_vfunc_102();   // slot 102 (+0x330)
    virtual void unresolved_vfunc_103();   // slot 103 (+0x338)
    virtual void unresolved_vfunc_104();   // slot 104 (+0x340)
    virtual void unresolved_vfunc_105();   // slot 105 (+0x348)
    virtual void unresolved_vfunc_106();   // slot 106 (+0x350)
    virtual void unresolved_vfunc_107();   // slot 107 (+0x358)
    virtual void unresolved_vfunc_108();   // slot 108 (+0x360)
    virtual void unresolved_vfunc_109();   // slot 109 (+0x368)
    virtual void unresolved_vfunc_110();   // slot 110 (+0x370)
    virtual void unresolved_vfunc_111();   // slot 111 (+0x378)
    virtual void unresolved_vfunc_112();   // slot 112 (+0x380)
    virtual void unresolved_vfunc_113();   // slot 113 (+0x388)
    virtual void unresolved_vfunc_114();   // slot 114 (+0x390)
    virtual void unresolved_vfunc_115();   // slot 115 (+0x398)
    virtual void unresolved_vfunc_116();   // slot 116 (+0x3a0)
    virtual void unresolved_vfunc_117();   // slot 117 (+0x3a8)
    virtual void unresolved_vfunc_118();   // slot 118 (+0x3b0)
    virtual void unresolved_vfunc_119();   // slot 119 (+0x3b8)
    virtual void unresolved_vfunc_120();   // slot 120 (+0x3c0)
    virtual void unresolved_vfunc_121();   // slot 121 (+0x3c8)
    virtual void unresolved_vfunc_122();   // slot 122 (+0x3d0)
    virtual void unresolved_vfunc_123();   // slot 123 (+0x3d8)
    virtual void unresolved_vfunc_124();   // slot 124 (+0x3e0)
    virtual void unresolved_vfunc_125();   // slot 125 (+0x3e8)
    virtual void unresolved_vfunc_126();   // slot 126 (+0x3f0)
    virtual void unresolved_vfunc_127();   // slot 127 (+0x3f8)
    virtual void unresolved_vfunc_128();   // slot 128 (+0x400)
    virtual void unresolved_vfunc_129();   // slot 129 (+0x408)
    virtual void unresolved_vfunc_130();   // slot 130 (+0x410)
    virtual void unresolved_vfunc_131();   // slot 131 (+0x418)
    virtual void unresolved_vfunc_132();   // slot 132 (+0x420)
    virtual void unresolved_vfunc_133();   // slot 133 (+0x428)
    virtual void unresolved_vfunc_134();   // slot 134 (+0x430)
    virtual void unresolved_vfunc_135();   // slot 135 (+0x438)
    virtual void unresolved_vfunc_136();   // slot 136 (+0x440)
    virtual void unresolved_vfunc_137();   // slot 137 (+0x448)
    virtual void unresolved_vfunc_138();   // slot 138 (+0x450)
    virtual void unresolved_vfunc_139();   // slot 139 (+0x458)
    virtual void unresolved_vfunc_140();   // slot 140 (+0x460)
    virtual void unresolved_vfunc_141();   // slot 141 (+0x468)
    virtual void unresolved_vfunc_142();   // slot 142 (+0x470)
    virtual void unresolved_vfunc_143();   // slot 143 (+0x478)
    virtual void unresolved_vfunc_144();   // slot 144 (+0x480)
    virtual void unresolved_vfunc_145();   // slot 145 (+0x488)
    virtual void unresolved_vfunc_146();   // slot 146 (+0x490)
    virtual void unresolved_vfunc_147();   // slot 147 (+0x498)
    virtual void unresolved_vfunc_148();   // slot 148 (+0x4a0)
    virtual void unresolved_vfunc_149();   // slot 149 (+0x4a8)
    virtual void unresolved_vfunc_150();   // slot 150 (+0x4b0)
    virtual void unresolved_vfunc_151();   // slot 151 (+0x4b8)
    virtual void unresolved_vfunc_152();   // slot 152 (+0x4c0)
    virtual void unresolved_vfunc_153();   // slot 153 (+0x4c8)
    virtual void unresolved_vfunc_154();   // slot 154 (+0x4d0)
    virtual void unresolved_vfunc_155();   // slot 155 (+0x4d8)
    virtual void unresolved_vfunc_156();   // slot 156 (+0x4e0)
    virtual void unresolved_vfunc_157();   // slot 157 (+0x4e8)
    virtual void unresolved_vfunc_158();   // slot 158 (+0x4f0)
    virtual void unresolved_vfunc_159();   // slot 159 (+0x4f8)
    virtual void unresolved_vfunc_160();   // slot 160 (+0x500)
    virtual void unresolved_vfunc_161();   // slot 161 (+0x508)
    virtual void unresolved_vfunc_162();   // slot 162 (+0x510)
    virtual void unresolved_vfunc_163();   // slot 163 (+0x518)
    virtual void unresolved_vfunc_164();   // slot 164 (+0x520)
    virtual void unresolved_vfunc_165();   // slot 165 (+0x528)
    virtual void unresolved_vfunc_166();   // slot 166 (+0x530)
    virtual void unresolved_vfunc_167();   // slot 167 (+0x538)
    virtual void unresolved_vfunc_168();   // slot 168 (+0x540)
    virtual void unresolved_vfunc_169();   // slot 169 (+0x548)
    virtual void unresolved_vfunc_170();   // slot 170 (+0x550)
    virtual void unresolved_vfunc_171();   // slot 171 (+0x558)
    virtual void unresolved_vfunc_172();   // slot 172 (+0x560)
    virtual void unresolved_vfunc_173();   // slot 173 (+0x568)
    virtual void unresolved_vfunc_174();   // slot 174 (+0x570)
    virtual void unresolved_vfunc_175();   // slot 175 (+0x578)
    virtual void unresolved_vfunc_176();   // slot 176 (+0x580)
    virtual void unresolved_vfunc_177();   // slot 177 (+0x588)
    virtual void unresolved_vfunc_178();   // slot 178 (+0x590)
    virtual void unresolved_vfunc_179();   // slot 179 (+0x598)
    virtual void unresolved_vfunc_180();   // slot 180 (+0x5a0)
    virtual void unresolved_vfunc_181();   // slot 181 (+0x5a8)
    virtual void unresolved_vfunc_182();   // slot 182 (+0x5b0)
    virtual void unresolved_vfunc_183();   // slot 183 (+0x5b8)
    virtual void unresolved_vfunc_184();   // slot 184 (+0x5c0)
    virtual void unresolved_vfunc_185();   // slot 185 (+0x5c8)
    virtual void unresolved_vfunc_186();   // slot 186 (+0x5d0)
    virtual void unresolved_vfunc_187();   // slot 187 (+0x5d8)
    virtual void unresolved_vfunc_188();   // slot 188 (+0x5e0)
    virtual void unresolved_vfunc_189();   // slot 189 (+0x5e8)
    virtual void unresolved_vfunc_190();   // slot 190 (+0x5f0)
    virtual void unresolved_vfunc_191();   // slot 191 (+0x5f8)
    virtual void unresolved_vfunc_192();   // slot 192 (+0x600)
    virtual void unresolved_vfunc_193();   // slot 193 (+0x608)
    virtual void unresolved_vfunc_194();   // slot 194 (+0x610)
    virtual void unresolved_vfunc_195();   // slot 195 (+0x618)
    virtual void unresolved_vfunc_196();   // slot 196 (+0x620)
    virtual void unresolved_vfunc_197();   // slot 197 (+0x628)
    virtual void unresolved_vfunc_198();   // slot 198 (+0x630)
    virtual void unresolved_vfunc_199();   // slot 199 (+0x638)
    virtual void unresolved_vfunc_200();   // slot 200 (+0x640)
    virtual void unresolved_vfunc_201();   // slot 201 (+0x648)
    virtual void unresolved_vfunc_202();   // slot 202 (+0x650)
    virtual void unresolved_vfunc_203();   // slot 203 (+0x658)
    virtual void unresolved_vfunc_204();   // slot 204 (+0x660)
    virtual void unresolved_vfunc_205();   // slot 205 (+0x668)
    virtual void unresolved_vfunc_206();   // slot 206 (+0x670)
    virtual void unresolved_vfunc_207();   // slot 207 (+0x678)
    virtual void unresolved_vfunc_208();   // slot 208 (+0x680)
    virtual void unresolved_vfunc_209();   // slot 209 (+0x688)
    virtual void unresolved_vfunc_210();   // slot 210 (+0x690)
    virtual void unresolved_vfunc_211();   // slot 211 (+0x698)
    virtual void unresolved_vfunc_212();   // slot 212 (+0x6a0)
    virtual void unresolved_vfunc_213();   // slot 213 (+0x6a8)
    virtual void unresolved_vfunc_214();   // slot 214 (+0x6b0)
    virtual void unresolved_vfunc_215();   // slot 215 (+0x6b8)
    virtual void unresolved_vfunc_216();   // slot 216 (+0x6c0)
    virtual void unresolved_vfunc_217();   // slot 217 (+0x6c8)
    virtual void unresolved_vfunc_218();   // slot 218 (+0x6d0)
    virtual void unresolved_vfunc_219();   // slot 219 (+0x6d8)
    virtual void unresolved_vfunc_220();   // slot 220 (+0x6e0)
    virtual void unresolved_vfunc_221();   // slot 221 (+0x6e8)
    virtual void unresolved_vfunc_222();   // slot 222 (+0x6f0)
    virtual void unresolved_vfunc_223();   // slot 223 (+0x6f8)
    virtual void unresolved_vfunc_224();   // slot 224 (+0x700)
    virtual void unresolved_vfunc_225();   // slot 225 (+0x708)
    virtual void unresolved_vfunc_226();   // slot 226 (+0x710)
    virtual void unresolved_vfunc_227();   // slot 227 (+0x718)
    virtual void unresolved_vfunc_228();   // slot 228 (+0x720)
    virtual void unresolved_vfunc_229();   // slot 229 (+0x728)
    virtual void unresolved_vfunc_230();   // slot 230 (+0x730)
    virtual void unresolved_vfunc_231();   // slot 231 (+0x738)
    virtual void unresolved_vfunc_232();   // slot 232 (+0x740)
    virtual void unresolved_vfunc_233();   // slot 233 (+0x748)
    virtual void unresolved_vfunc_234();   // slot 234 (+0x750)
    virtual void unresolved_vfunc_235();   // slot 235 (+0x758)
    virtual void unresolved_vfunc_236();   // slot 236 (+0x760)
    virtual void unresolved_vfunc_237();   // slot 237 (+0x768)
    virtual void unresolved_vfunc_238();   // slot 238 (+0x770)
    virtual void unresolved_vfunc_239();   // slot 239 (+0x778)
    virtual void unresolved_vfunc_240();   // slot 240 (+0x780)
    virtual void unresolved_vfunc_241();   // slot 241 (+0x788)
    virtual void unresolved_vfunc_242();   // slot 242 (+0x790)
    virtual void unresolved_vfunc_243();   // slot 243 (+0x798)
    virtual void unresolved_vfunc_244();   // slot 244 (+0x7a0)
    virtual void unresolved_vfunc_245();   // slot 245 (+0x7a8)
    virtual void unresolved_vfunc_246();   // slot 246 (+0x7b0)
    virtual void unresolved_vfunc_247();   // slot 247 (+0x7b8)
    virtual void unresolved_vfunc_248();   // slot 248 (+0x7c0)
    virtual void unresolved_vfunc_249();   // slot 249 (+0x7c8)

    SIT_SLEEP_STATE GetSitSleepState() const
    {
        return reinterpret_cast<const ActorStateReader*>(reinterpret_cast<const char*>(this) + 0x128)->GetSitSleepState();
    }
};

bool FUN_140d79b00(Actor* apActor, bool abIncludeSitting);
void FUN_140e0eaa0(Actor* apActor, bool abA, bool abB, bool abC);
bool FUN_140daf860(Actor* apActor);
bool FUN_14047c3f0(TESObjectREFR* apRef, bool abA);
TESForm* FUN_14047ed20(const TESObjectREFR* apRef);
void FUN_1400b4b70(BSSimpleList<TESObjectREFR*>* apList, void (*apFunc)(BSSimpleList<TESObjectREFR*>*, void*), void* apArg);

namespace BSRandom
{
unsigned int UnsignedInt(unsigned int auiMax);
}

// src: PC_PDB_2019 (MiddleHighProcessData)
struct MiddleHighProcessData
{
    unsigned char pad_000[0xa8];
    BSSimpleList<TESObjectREFR*> RefListChairBed;   // 0xa8
    unsigned char pad_0b8[0x2ec];
    ObjectRefHandle hCurrentFurniture;   // 0x3a4
};

// src: PC_PDB_2019 (HighProcessData)
struct HighProcessData
{
    unsigned char pad_000[0x3a4];
    float fEvaluateAcquireTimer;   // 0x3a4
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    void SetCurrentActionComplete(bool abComplete);
    void AddToProcedureIndexRunning(Actor* apActor, int aiAmount);
    void ClearFurniture(Actor& arActor, SIT_SLEEP_STATE aeState);
    void SetSitSleepState(Actor* apActor, SIT_SLEEP_STATE aeState);

private:
    void FindBedChairs(Actor* apActor, bool abSit, TESObjectREFR* apIgnore);
    bool ProcessActivate_High(Actor* apActor, bool abForce);
    void ProcessSleep_High(Actor* apActor);

public:
    void* pMiddleLow;                    // 0x0
    MiddleHighProcessData* pMiddleHigh;  // 0x8
    HighProcessData* pHigh;              // 0x10
    unsigned char pad_018[0xa4];
    ObjectRefHandle hTarget;             // 0xbc
};

void FUN_140e78c30(AIProcess* apProcess, Actor* apActor);

// A handle passed by value through a copy, as the engine's handle type is.
struct RefHandleArg
{
    unsigned int iBits;
    RefHandleArg(const ObjectRefHandle& arHandle) : iBits(arHandle.iBits) {}
    RefHandleArg(const RefHandleArg& arOther) : iBits(arOther.iBits) {}
};

void FUN_140e2a2a0(AIProcess* apProcess, Actor* apActor, RefHandleArg ahRef);

// src: PC_PDB_2019 0x140e5fc50
void AIProcess::ProcessSleep_High(Actor* apActor)
{
    ActorVirtuals* pActor = static_cast<ActorVirtuals*>(apActor);
    NiPointer<TESObjectREFR> spcurrentFurniture;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pMiddleHigh->hCurrentFurniture, spcurrentFurniture);
    if (!spcurrentFurniture && pActor->GetSitSleepState() != SIT_SLEEP_STATE_NORMAL)
        FUN_140e0eaa0(apActor, true, true, true);
    if (pActor->GetSitSleepState() == SIT_SLEEP_STATE_NORMAL && !spcurrentFurniture &&
        !pMiddleHigh->RefListChairBed.m_pkNext && !pMiddleHigh->RefListChairBed.m_item)
        FindBedChairs(apActor, false, 0);

    if (pActor->GetSitSleepState() != SIT_SLEEP_STATE_IS_SLEEPING) {
        if (FUN_140d79b00(apActor, true)) {
            pActor->unresolved_vfunc_249();
            return;
        }
        if (!spcurrentFurniture) {
            unsigned int uiCount = 0;
            for (BSSimpleList<TESObjectREFR*>* pNode = &pMiddleHigh->RefListChairBed; pNode; pNode = pNode->m_pkNext) {
                if (pNode->m_item)
                    ++uiCount;
            }
            if (uiCount) {
                pMiddleHigh->hCurrentFurniture = GetRefHandle(pMiddleHigh->RefListChairBed.m_item);
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pMiddleHigh->hCurrentFurniture, spcurrentFurniture);
                while (spcurrentFurniture) {
                    if (FUN_14047c3f0(spcurrentFurniture, false)) {
                        if (spcurrentFurniture && !FUN_14047ed20(spcurrentFurniture)) {
                            int iCount = 0;
                            for (BSSimpleList<TESObjectREFR*>* pNode = &pMiddleHigh->RefListChairBed; pNode; pNode = pNode->m_pkNext) {
                                if (pNode->m_item)
                                    ++iCount;
                            }
                            int iIndex = BSRandom::UnsignedInt(0xffffffff) % iCount;
                            if (iIndex >= iCount)
                                iIndex = iCount;
                            BSSimpleList<TESObjectREFR*>* pNode = &pMiddleHigh->RefListChairBed;
                            for (int i = 0; i < iIndex; ++i)
                                pNode = pNode->m_pkNext;
                            pMiddleHigh->hCurrentFurniture = GetRefHandle(pNode->m_item);
                            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pMiddleHigh->hCurrentFurniture, spcurrentFurniture);
                        }
                        break;
                    }
                    BSSimpleList<TESObjectREFR*>* pList = &pMiddleHigh->RefListChairBed;
                    if (spcurrentFurniture && (pList->m_pkNext || pList->m_item)) {
                        BSSimpleList<TESObjectREFR*>* pNode = pList;
                        BSSimpleList<TESObjectREFR*>* pPrev = pList;
                        do {
                            if (pNode->m_item == spcurrentFurniture)
                                break;
                            pPrev = pNode;
                            pNode = pNode->m_pkNext;
                        } while (pNode);
                        if (pNode) {
                            if (pNode == pList) {
                                BSSimpleList<TESObjectREFR*>* pNext = pList->m_pkNext;
                                if (pNext) {
                                    pList->m_pkNext = pNext->m_pkNext;
                                    pList->m_item = pNext->m_item;
                                    pNext->m_pkNext = 0;
                                    pNext->m_item = 0;
                                    MemoryManager::Instance().Deallocate(pNext, false);
                                } else {
                                    pList->m_item = 0;
                                }
                            } else {
                                pPrev->m_pkNext = pNode->m_pkNext;
                                pNode->m_pkNext = 0;
                                pNode->m_item = 0;
                                MemoryManager::Instance().Deallocate(pNode, false);
                            }
                        }
                    }
                    pMiddleHigh->hCurrentFurniture = GetRefHandle(pMiddleHigh->RefListChairBed.m_item);
                    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pMiddleHigh->hCurrentFurniture, spcurrentFurniture);
                }
            }
        }
        if (pMiddleHigh->hCurrentFurniture.iBits) {
            if (!hTarget.iBits)
                FUN_140e2a2a0(this, apActor, pMiddleHigh->hCurrentFurniture);
            ProcessActivate_High(apActor, false);
        }
    }

    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pMiddleHigh->hCurrentFurniture, spcurrentFurniture);
    if (pActor->GetSitSleepState() == SIT_SLEEP_STATE_IS_SLEEPING) {
        SetCurrentActionComplete(true);
        MiddleHighProcessData* pData = pMiddleHigh;
        BSSimpleList<TESObjectREFR*>& rList = pData->RefListChairBed;
        while (rList.m_pkNext) {
            BSSimpleList<TESObjectREFR*>* pNext = rList.m_pkNext->m_pkNext;
            rList.m_pkNext->m_pkNext = 0;
            BSSimpleList<TESObjectREFR*>* pNode = rList.m_pkNext;
            if (pNode) {
                FUN_1400b4b70(pNode, 0, 0);
                MemoryManager::Instance().Deallocate(pNode, false);
            }
            rList.m_pkNext = pNext;
        }
        rList.m_item = 0;
    } else if (!spcurrentFurniture && !pMiddleHigh->RefListChairBed.m_pkNext && !pMiddleHigh->RefListChairBed.m_item) {
        pHigh->fEvaluateAcquireTimer = 20.0f;
        AddToProcedureIndexRunning(apActor, 1);
        return;
    } else if (FUN_140daf860(apActor)) {
        ClearFurniture(*apActor, SIT_SLEEP_STATE_WANT_TO_WAKE);
        SetSitSleepState(apActor, SIT_SLEEP_STATE_NORMAL);
        AddToProcedureIndexRunning(apActor, 1);
        return;
    }
    if (pActor->GetSitSleepState() == SIT_SLEEP_STATE_IS_SLEEPING)
        FUN_140e78c30(this, apActor);
}
}   // namespace f4m_140e5fc50
