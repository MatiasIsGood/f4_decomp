// src/f4staging/f4blk_140fb0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "TESForm.h"
#include <stddef.h>
#include "BSSpinLock.h"

// @f4 0x140fbb120
namespace f4m_140fbb120 {
// The thread-local allocation tag at .tls offset 0x9c0.  src: reasoned name
extern "C" __declspec(thread) int32_t DAT_146a8c9c0;

// Releases the sound handle held by one element.  src: traced callee
extern "C" void FUN_140fbd960(uint32_t* pHandle);

// One 4-byte array element.  src: reasoned name
struct Element {
    uint32_t m_uHandle;   // +0x00
};

// The array: data at +0x08, capacity at +0x10, size at +0x18.
// src: reasoned name
struct ElementArray {
    uint8_t m_pad00[0x08];
    BSTArrayHeapAllocator m_kAllocator;   // +0x08
    BSTArrayBase m_kBase;                 // +0x18
};

// Saves the thread's allocation tag for the duration of the call.
// src: reasoned name
struct TagScope {
    int32_t savedTag;
};

// Erases the element at the given index, compacting the tail.
// src: reasoned name
void FUN_140fbb120(ElementArray* self, uint32_t index)
{
    TagScope scope;
    scope.savedTag = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x5b;

    FUN_140fbd960(&((Element*)self->m_kAllocator.data)[index].m_uHandle);

    uint32_t size = self->m_kBase.size;
    uint32_t count = 1;
    uint32_t remaining = size - index - 1;
    if (remaining < count)
        count = remaining;

    self->m_kBase.MoveItems(self->m_kAllocator.data, index, size - count, count,
                            sizeof(Element));
    --self->m_kBase.size;

    DAT_146a8c9c0 = scope.savedTag;
}
}   // namespace f4m_140fbb120

// @f4 0x140fbb1d0
namespace f4m_140fbb1d0 {
// A hazard keeps a live handle target in the low bits of its reference count.
// src: PDB 1.10.155
struct Hazard {
    char pad[0x28];
    unsigned int m_uiRefCount;
};

// Null bit pattern shared by untyped pointer handles.
extern unsigned DAT_1438cce04;

// Builds a pointer handle for a live object.
// src: PDB 1.10.155 (BSPointerHandleManagerInterface<Hazard,HandleManager>::CreateHandle)
void FUN_140c5ee30(unsigned int* outHandle, Hazard* hazard);

// Compares a stored handle against a hazard object.
// src: PDB 1.10.155 (operator==)
bool FUN_140fbb1d0(unsigned int* aHandle, Hazard* apHazard)
{
    unsigned int iBits;

    if (apHazard != nullptr) {
        if ((apHazard->m_uiRefCount & 0x3FF) == 0)
            iBits = DAT_1438cce04;
        else
            FUN_140c5ee30(&iBits, apHazard);
        if (iBits == *aHandle)
            goto equal;
    } else if (*aHandle == DAT_1438cce04) {
        goto equal;
    }
    return false;

equal:
    return true;
}
}   // namespace f4m_140fbb1d0

// @f4 0x140fbb230
namespace f4m_140fbb230 {
// src: RTTI (??_7Hazard@@6B... secondary vftables at 0x142d56e50..0x142d56fb8) —
// default constructor of the Hazard reference object.

extern "C" void FUN_1403eb590(void* self);

extern "C" char DAT_142d56818[];  // ??_7Hazard@@6B@
extern "C" char DAT_142d56e50[];  // ??_7Hazard@@6BBSHandleRefObject@@@
extern "C" char DAT_142d56e68[];  // ??_7Hazard@@6B?$BSTEventSink@UBSActiveGraphIfInactiveEvent@@@@@
extern "C" char DAT_142d56e80[];  // ??_7Hazard@@6B?$BSTEventSink@UBSAnimationGraphEvent@@@@@
extern "C" char DAT_142d56e98[];  // ??_7Hazard@@6B?$BSTEventSink@UEvent@BGSInventoryListEvent@@@@@
extern "C" char DAT_142d56eb8[];  // ??_7Hazard@@6BIAnimationGraphManagerHolder@@@
extern "C" char DAT_142d56f90[];  // ??_7Hazard@@6BIKeywordFormBase@@@
extern "C" char DAT_142d56fb8[];  // ??_7Hazard@@6BActorValueOwner@@@

struct Hazard
{
    void* m_pVtable;              // 0x00 primary vftable
    uint8_t m_auPad08[0x12];      // 0x08
    uint8_t m_uFormSubtype;       // 0x1a
    uint8_t m_auPad1b[0x05];      // 0x1b
    void* m_pVtableHandleRef;     // 0x20 BSHandleRefObject
    uint8_t m_auPad28[0x08];      // 0x28
    void* m_pVtableSinkActive;    // 0x30 BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* m_pVtableSinkAnim;      // 0x38 BSTEventSink<BSAnimationGraphEvent>
    void* m_pVtableSinkInventory; // 0x40 BSTEventSink<BGSInventoryListEvent::Event>
    void* m_pVtableAnimHolder;    // 0x48 IAnimationGraphManagerHolder
    void* m_pVtableKeywordForm;   // 0x50 IKeywordFormBase
    void* m_pVtableActorValue;    // 0x58 ActorValueOwner
    uint8_t m_auPad60[0x110 - 0x60];
    void* m_p110;                 // 0x110
    void* m_p118;                 // 0x118
    void* m_p120;                 // 0x120
    void* m_p128;                 // 0x128
    void* m_p130;                 // 0x130
    void* m_p138;                 // 0x138
    int32_t m_i140;               // 0x140
    uint8_t m_u144;               // 0x144
    uint8_t m_u145;               // 0x145
    uint8_t m_auPad146[2];        // 0x146
    int32_t m_i148;               // 0x148
    uint8_t m_auTail[4];          // 0x14c

    Hazard();
};

Hazard::Hazard()
{
    FUN_1403eb590(this);

    m_pVtable = DAT_142d56818;
    m_pVtableHandleRef = DAT_142d56e50;
    m_pVtableSinkActive = DAT_142d56e68;
    m_pVtableSinkAnim = DAT_142d56e80;
    m_pVtableSinkInventory = DAT_142d56e98;
    m_pVtableAnimHolder = DAT_142d56eb8;
    m_pVtableKeywordForm = DAT_142d56f90;
    m_pVtableActorValue = DAT_142d56fb8;

    m_p110 = 0;
    m_p118 = 0;
    m_p120 = 0;
    m_p128 = 0;
    m_p130 = 0;
    m_p138 = 0;
    m_u144 = 0;
    m_u145 = 0;
    {
        int32_t& none = m_i140;
        none = -1;
    }
    m_i148 = 0;
    m_uFormSubtype = 0x49;
}
}   // namespace f4m_140fbb230

// @f4 0x140fbb430
namespace f4m_140fbb430 {
// addr: 0x140fbb430
// src: PC_PDB_2019 0x140fbb430
// src: public symbol name, PC_PDB_2019 0x140fbb430 (Hazard destructor)

extern void* DAT_142d56818[];   // Hazard vftable for TESForm
extern void* DAT_142d56e50[];   // Hazard vftable for BSHandleRefObject
extern void* DAT_142d56e68[];   // Hazard vftable for BSTEventSink of BSActiveGraphIfInactiveEvent
extern void* DAT_142d56e80[];   // Hazard vftable for BSTEventSink of BSAnimationGraphEvent
extern void* DAT_142d56e98[];   // Hazard vftable for BSTEventSink of BGSInventoryListEvent
extern void* DAT_142d56eb8[];   // Hazard vftable for IAnimationGraphManagerHolder
extern void* DAT_142d56f90[];   // Hazard vftable for IKeywordFormBase
extern void* DAT_142d56fb8[];   // Hazard vftable for ActorValueOwner

// BSResource::EntryBase
struct EntryBase_140fbb430;

// BSResource::EntryDBBaseUtil::ReleaseEntryAction
bool FUN_141b6e100(EntryBase_140fbb430* apEntry) throw();

// BSResource::EntryQueue
struct EntryQueue_140fbb430
{
    EntryBase_140fbb430* pHead;
    EntryBase_140fbb430* pTail;
    uint32_t uiCount;
    uint32_t uiPad;

    // Push
    void FUN_14000e6f0(EntryBase_140fbb430* apEntry) throw();
};

// BSResource::EntryDB for models
struct EntryDB_140fbb430
{
    uint8_t pad00000[0x88700];
    EntryQueue_140fbb430 queues[512];
    uint32_t uiQueueIndex;
};

extern EntryDB_140fbb430* DAT_1458cd0a0;

// BSResource::RHandleType
struct RHandle_140fbb430
{
    EntryBase_140fbb430* pEntry;

    ~RHandle_140fbb430()
    {
        EntryBase_140fbb430* pOld = pEntry;
        if (pOld)
        {
            EntryDB_140fbb430* pDB = DAT_1458cd0a0;
            if (FUN_141b6e100(pOld))
            {
                uint32_t uiPrev = pDB->uiQueueIndex + 511;
                uint64_t uiSlot = uiPrev ^ (uiPrev & ~511u);
                ((EntryQueue_140fbb430*)&((void**)pDB->queues)[uiSlot + uiSlot * 2])->FUN_14000e6f0(pOld);
            }
        }
    }
};

// NiRefObject
struct NiRefObject_140fbb430
{
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;
};

// NiPointer
struct NiPointer_140fbb430
{
    NiRefObject_140fbb430* m_pObject;

    ~NiPointer_140fbb430()
    {
        NiRefObject_140fbb430* pObject = m_pObject;
        if (pObject != 0)
        {
            long lNewCount = _InterlockedDecrement(&pObject->m_uiRefCount);
            if (lNewCount == 0)
                pObject->DeleteThis();
        }
    }
};

// TESObjectREFR
struct TESObjectREFR_140fbb430
{
    void* vftable;          // 0x00
    char pad08[0x18];
    void* vftable20;        // 0x20
    char pad28[0x8];
    void* vftable30;        // 0x30
    void* vftable38;        // 0x38
    void* vftable40;        // 0x40
    void* vftable48;        // 0x48
    void* vftable50;        // 0x50
    void* vftable58;        // 0x58
    char pad60[0x110 - 0x60];

    // destructor
    void FUN_1403eb410() throw();
};

// Hazard
struct Hazard_140fbb430 : TESObjectREFR_140fbb430
{
    RHandle_140fbb430 spArt;            // 0x110
    uint32_t hOwner;                    // 0x118
    float fAge;                         // 0x11c
    float fLifetime;                    // 0x120
    float fTargetTimer;                 // 0x124
    float fRadius;                      // 0x128
    float fMagnitude;                   // 0x12c
    void* pHazard;                      // 0x130
    NiPointer_140fbb430 spLight;        // 0x138

    void FUN_140fbb430();
};

void Hazard_140fbb430::FUN_140fbb430()
{
    vftable = DAT_142d56818;
    vftable20 = DAT_142d56e50;
    vftable30 = DAT_142d56e68;
    vftable38 = DAT_142d56e80;
    vftable40 = DAT_142d56e98;
    vftable48 = DAT_142d56eb8;
    vftable50 = DAT_142d56f90;
    vftable58 = DAT_142d56fb8;
    spLight.~NiPointer_140fbb430();
    spArt.~RHandle_140fbb430();
    FUN_1403eb410();
}
}   // namespace f4m_140fbb430

// @f4 0x140fbb810
namespace f4m_140fbb810 {
uint64_t FUN_140d5c990(uint64_t, uint64_t);

extern uint64_t DAT_145ac64f0;

void FUN_140fbb810(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x148);
    if ((static_cast<uint8_t>((value1 >> 3)) & 1) != 0) {
        return;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x148) = (value1 | 8);
    const uint64_t value3 = DAT_145ac64f0;
    FUN_140d5c990(value3, arg1);
    return;
}
}   // namespace f4m_140fbb810

// @f4 0x140fbb8d0
namespace f4m_140fbb8d0 {
class ProcessLists;
class HazardCell;

// src: reasoned layout from this function: the hazard's 3D node (slot 4 gives its controller)
class HazardNode {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void* v04();
};

// src: RTTI (.?AVHazard@@, a TESObjectREFR); fields from this function; slot 140 gives its 3D node
class HazardView {
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual HazardNode* v140();

    uint8_t unk008[0xb0];
    void* unkB8;          // B8 (its cell data)
    uint8_t unk0C0[0x80];
    uint8_t sound[8];     // 140 (a BSSoundHandle)
};

extern ProcessLists* DAT_145ac64f0;                          // the process lists (modding-community name)
void FUN_140404710(HazardView* hazard);                      // the base reference's step
bool FUN_1403f6880(void* controller);                        // whether the controller is active
void FUN_1403f6440(void* controller);                        // stops the controller
void FUN_140d5cd70(ProcessLists* lists, HazardView* hazard); // removes the hazard from the lists
void FUN_141ac8110(void* sound);                             // releases the sound handle (declared as in this unit)
HazardCell* FUN_1403c2980(void* data);                       // the hazard's cell
void FUN_141cbcb60(HazardCell* cell, HazardNode* node);      // detaches the node from the cell

// src: RTTI (slot 135 of Hazard's vtable); the function's name is not known. Runs the base step; with a 3D node,
// stops its active controller, removes the hazard from the process lists, releases its sound and detaches the node
// from its cell.
void FUN_140fbb8d0(HazardView* hazard)
{
    FUN_140404710(hazard);
    HazardNode* node = hazard->v140();
    if (node) {
        void* controller = node->v04();
        if (controller && FUN_1403f6880(controller)) {
            FUN_1403f6440(controller);
        }
        FUN_140d5cd70(DAT_145ac64f0, hazard);
        FUN_141ac8110(hazard->sound);
        if (hazard->unkB8) {
            HazardCell* cell = FUN_1403c2980(hazard->unkB8);
            if (cell) {
                FUN_141cbcb60(cell, node);
            }
        }
    }
}
}   // namespace f4m_140fbb8d0

// @f4 0x140fbb980
namespace f4m_140fbb980 {
extern "C" bool FUN_140fbc700(void* self);
extern "C" void FUN_140d5cc60(void* queue, void* hazard, float delta);
extern "C" void FUN_140fbb810(void* self);
extern "C" void FUN_140fbc540(void* self);
extern "C" void* DAT_145ac64f0;

union HazardFlags {
    uint32_t raw;
    struct {
        uint32_t bit0 : 1;
        uint32_t bit1 : 1;
        uint32_t rest : 30;
    } bits;
};

struct Hazard {
    char pad0[0x10];
    uint32_t flags10;
    char pad1[0xa4];
    void* pParentCell;
    char pad2[0x5c];
    float fAge;
    float fLifetime;
    float fTargetTimer;
    char pad3[8];
    void* pHazard;
    char pad4[0x10];
    HazardFlags flags;

    inline bool IsBit1() const { return (flags.raw >> 1) & 1; }
    inline bool IsFlag20() const { return (flags10 >> 5) & 1; }
};

struct VTable {
    char gap[0x140];
    void (*Virtual)(void* self, bool arg);
};

// src: PC_PDB_2019 0x140fbb980
void FUN_140fbb980(Hazard* self, float afDelta)
{
    if (!FUN_140fbc700(self))
        return;

    if (self->IsBit1()) {
        if (self->IsFlag20())
            return;
        VTable* vt = *(VTable**)self;
        vt->Virtual(self, true);
        return;
    }

    FUN_140d5cc60(DAT_145ac64f0, self, afDelta);

    if ((bool)(self->flags.raw & 1)) {
        self->fAge += afDelta;
        if (self->fAge > self->fLifetime)
            self->flags.bits.bit1 = 1;
        return;
    }

    if (self->fLifetime > 0.0f && !(self->fLifetime >= self->fAge))
        FUN_140fbb810(self);

    float delta = afDelta;
    self->fAge = delta + self->fAge;
    self->fTargetTimer = delta + self->fTargetTimer;

    if (!(self->fTargetTimer >= *(float*)((char*)self->pHazard + 0xd0)))
        return;

    void* cell = self->pParentCell;
    if (!cell)
        return;
    if (*(uint8_t*)((char*)cell + 0x44) != 8)
        return;
    self->fTargetTimer = 0.0f;
    FUN_140fbc540(self);
}
}   // namespace f4m_140fbb980

// @f4 0x140fbbab0
namespace f4m_140fbbab0 {
class Hazard;

bool FUN_140fbbab0(const Hazard*)
{
    return false;
}
}   // namespace f4m_140fbbab0

// @f4 0x140fbbac0
namespace f4m_140fbbac0 {
uint64_t FUN_1403ed0f0();
uint64_t FUN_142936c62(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);
uint64_t FUN_140fbab40(uint64_t, uint64_t);

extern unsigned char DAT_1436e1af8[];
extern unsigned char DAT_1436cecb8[];
extern uint64_t DAT_145a6bd90;

uint64_t FUN_140fbbac0(uint64_t arg1)
{
    FUN_1403ed0f0();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
    const uint64_t callResult2 = FUN_142936c62(value2, 0, reinterpret_cast<uintptr_t>(DAT_1436cecb8), reinterpret_cast<uintptr_t>(DAT_1436e1af8), 0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x120) = 0xbf800000u;
    *reinterpret_cast<uint64_t*>(arg1 + 0x130) = callResult2;
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(callResult2 + 0xc4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x128) = value6;
    const uint64_t value8 = DAT_145a6bd90;
    return FUN_140fbab40(value8, arg1);
}
}   // namespace f4m_140fbbac0

// @f4 0x140fbbb30
namespace f4m_140fbbb30 {
extern "C" unsigned char DAT_f4d_fold[];

class TESForm;
struct Actor;
struct BGSSaveGameBuffer;
struct BGSSaveFormBuffer;
struct BGSSaveLoadFormHeader;
struct TESObjectREFR;
struct Hazard;

extern "C" void FUN_1403ef430(void* self, void* buffer);              // TESObjectREFR::SaveGame
extern "C" void FUN_140d0a110(void* buffer, unsigned int size);       // ExpandBuffer
extern "C" void FUN_140d09aa0(void* buffer, const TESForm* form, unsigned int flags);
extern "C" __declspec(noalias) bool FUN_140023740(void* handle, void* pointer);           // GetSmartPointer

struct BSIntrusiveRefCounted {
    virtual void Destroy();
    virtual void ReleaseRef();
    volatile long refCount;
    void DecRefCount() {
        const uint32_t previous = static_cast<uint32_t>(_InterlockedExchangeAdd(&refCount, -1)) - 1;
        if ((previous & 0x3ffu) == 0) {
            ReleaseRef();
        }
    }
};

class TESForm {
public:
    uint8_t padding[0x20];
    BSIntrusiveRefCounted refObj;
};

struct Actor : TESForm {};

struct BSPointerHandleValue {
    uint32_t value;
};

struct NiPointerActor {
    Actor* ptr;
    NiPointerActor() : ptr(0) {}
};

struct BGSSaveGameBuffer {
    void* vftable;
    void* Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;

    void SaveFormID(const TESForm* form, unsigned int flags);

    void WriteFloat(float value) {
        const unsigned int end = iBufferPosition + 4;
        if (end > iBufferSize) {
            FUN_140d0a110(this, end);
        }
        *(float*)((char*)Buffer + iBufferPosition) = value;
        iBufferPosition = end;
    }

    void WriteUInt(unsigned int value) {
        const unsigned int end = iBufferPosition + 4;
        if (end > iBufferSize) {
            FUN_140d0a110(this, end);
        }
        *(unsigned int*)((char*)Buffer + iBufferPosition) = value;
        iBufferPosition = end;
    }
};

struct BGSSaveFormBuffer : BGSSaveGameBuffer {
    BGSSaveLoadFormHeader* Header;
    TESForm* pForm;
};

struct BGSSaveLoadFormHeader {
    uint8_t data[16];
};

struct TESObjectREFR {
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
    uint8_t padding[0x108];
};

struct Hazard : TESObjectREFR {
    uint64_t hHazardDBHandle;
    BSPointerHandleValue hOwnerActor;
    float fAge;
    float fLifetime;
    float fTargetTimer;
    float fRadius;
    float fMagnitude;
    TESForm* pHazard;
    uint8_t padding2[0x10];
    unsigned int uiFlags;
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer); // src: PC_PDB_2019 0x140fbbb30
};

void Hazard::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) // src: PC_PDB_2019 0x140fbbb30
{
    BGSSaveGameBuffer* buffer = 0;
    if (&DAT_f4d_fold) { buffer = (BGSSaveGameBuffer*)apSaveGameBuffer; }
    FUN_1403ef430(this, apSaveGameBuffer);
    buffer->WriteFloat(fAge);
    buffer->WriteFloat(fLifetime);
    buffer->WriteFloat(fTargetTimer);
    buffer->WriteFloat(fRadius);
    buffer->WriteFloat(fMagnitude);
    buffer->WriteUInt(uiFlags);
    buffer->SaveFormID(pHazard, 0);

    BSPointerHandleValue handle = hOwnerActor;
    NiPointerActor pointer;
    FUN_140023740(&handle, &pointer);
    Actor* owner = pointer.ptr;
    buffer->SaveFormID(owner, 0);
    if (owner) {
        owner->refObj.DecRefCount();
    }
}
}   // namespace f4m_140fbbb30

// @f4 0x140fbbcc0
namespace f4m_140fbbcc0 {
class BGSHazard : public TESForm
{
};

struct LoadSource;

void FUN_140d06e20(LoadSource* a_source, void* a_buffer, unsigned int a_size, unsigned int a_elementSize);
bool FUN_140d06bc0(LoadSource* a_source, unsigned int* a_formID);
TESForm* FUN_140152c90(unsigned int a_formID);
void FUN_14001de60(LoadSource* a_source, void* a_data);

// Reads a form ID and looks the form up as the wanted type.
template <class T>
inline void LoadFormPointer(LoadSource* a_source, T** a_form)
{
	unsigned int formID = 0;
	FUN_140d06bc0(a_source, &formID);
	*a_form = dynamic_cast<T*>(FUN_140152c90(formID));
}

struct HazardRecord;

void FUN_1403ef5b0(HazardRecord* a_record, LoadSource* a_source);

// The base part (loaded by FUN_1403ef5b0) to +0x118, then a part loaded last, six values and the hazard form.
struct HazardRecord
{
	uint64_t   unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;  // 000-03F
	uint64_t   unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;  // 040-07F
	uint64_t   unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;  // 080-0BF
	uint64_t   unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;  // 0C0-0FF
	uint64_t   unk100, unk108, unk110;                                          // 100-117
	uint32_t   m_data118;   // 118
	uint32_t   m_value11C;  // 11C
	uint32_t   m_value120;  // 120
	uint32_t   m_value124;  // 124
	uint32_t   m_value128;  // 128
	uint32_t   m_value12C;  // 12C
	BGSHazard* m_hazard;    // 130
	uint64_t   unk138;      // 138
	uint64_t   unk140;      // 140
	uint32_t   m_value148;  // 148

	void FUN_140fbbcc0(LoadSource* a_source);
};

void HazardRecord::FUN_140fbbcc0(LoadSource* a_source)
{
	FUN_1403ef5b0(this, a_source);
	FUN_140d06e20(a_source, &m_value11C, 4, 4);
	FUN_140d06e20(a_source, &m_value120, 4, 4);
	FUN_140d06e20(a_source, &m_value124, 4, 4);
	FUN_140d06e20(a_source, &m_value128, 4, 4);
	FUN_140d06e20(a_source, &m_value12C, 4, 4);
	FUN_140d06e20(a_source, &m_value148, 4, 4);
	LoadFormPointer(a_source, &m_hazard);
	FUN_14001de60(a_source, &m_data118);
}
}   // namespace f4m_140fbbcc0

// @f4 0x140fbbdd0
namespace f4m_140fbbdd0 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	char pad08[0x8];
	unsigned int u10;
};

extern unsigned __int64 DAT_145a6bd90;
extern unsigned __int64 DAT_145ac64f0;
void FUN_140fbab40(unsigned __int64, Object*);
void FUN_140d5cb70(unsigned __int64, Object*);
void FUN_140fbc440(Object*);

void FUN_140fbbdd0(Object* apThis)
{
	FUN_140fbab40(DAT_145a6bd90, apThis);
	unsigned int v0 = apThis->u10;
	if (!((unsigned char)(v0 >> 0xb) & 1))
	{
	if (!((unsigned char)(v0 >> 5) & 1))
	{
	FUN_140d5cb70(DAT_145ac64f0, apThis);
	FUN_140fbc440(apThis);
	return;
	}
	}
	apThis->V135();
}
}   // namespace f4m_140fbbdd0

// @f4 0x140fbbe30
namespace f4m_140fbbe30 {
extern int DAT_1438cce04;  // a global value each hazard starts from (read once per reset)

// src: modding community (Gamebryo NiRefObject: reference count at +8, DeleteThis is vtable slot 1)
class HazardRefObject {
public:
    virtual ~HazardRefObject();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: modding community (Gamebryo NiPointer: assignment releases the old object)
struct HazardRefPointer {
    HazardRefObject* object;

    HazardRefPointer& operator=(HazardRefObject* other)
    {
        if (object != other) {
            if (other) {
                _InterlockedIncrement(&other->refCount);
            }
            HazardRefObject* old = object;
            object = other;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }
};

// src: RTTI (.?AVHazard@@, a TESObjectREFR); fields from this function
struct HazardView {
    uint8_t unk000[0x118];
    int unk118;                  // 118
    uint32_t unk11C[4];          // 11C
    uint32_t unk12C;             // 12C
    uint8_t unk130[8];
    HazardRefPointer unk138;     // 138 (a reference-counted pointer)
    uint8_t unk140[8];           // 140
    uint32_t unk148;             // 148
};

void FUN_1403eff60(HazardView* hazard);  // the same slot of the base reference class
void FUN_141ac8110(void* field);         // resets the member at +0x140

// src: RTTI (slot 21 of Hazard's vtable); the function's name is not known. It runs the base reference's version,
// then clears the hazard's own state: the value at +0x118 from a global, the block at +0x11C, the counter at +0x148,
// the reference-counted pointer at +0x138, and the member at +0x140.
void FUN_140fbbe30(HazardView* hazard)
{
    FUN_1403eff60(hazard);
    hazard->unk118 = DAT_1438cce04;
    hazard->unk11C[0] = 0;
    hazard->unk11C[1] = 0;
    hazard->unk11C[2] = 0;
    hazard->unk11C[3] = 0;
    hazard->unk12C = 0;
    hazard->unk148 = 0;
    hazard->unk138 = 0;
    FUN_141ac8110(hazard->unk140);
}
}   // namespace f4m_140fbbe30

// @f4 0x140fbbea0
namespace f4m_140fbbea0 {
extern void* DAT_1458d5150; // the watched object

struct FUN_140fbbea0_Event
{
    uint64_t unk00;
    void*    source; // 0x08
};

// Reasoned: an event sink: flags this object when the event comes from the watched object; continues.
struct FUN_140fbbea0_Sink
{
    int32_t FUN_140fbbea0(const FUN_140fbbea0_Event* event);

    uint8_t  unk000[0x110];
    uint32_t flags; // 0x110
};

int32_t FUN_140fbbea0_Sink::FUN_140fbbea0(const FUN_140fbbea0_Event* event)
{
    if (event->source == DAT_1458d5150)
        flags |= 2;
    return 0;
}
}   // namespace f4m_140fbbea0

// @f4 0x140fbbec0
namespace f4m_140fbbec0 {
// Sets the hazard's actor cause: its owner becomes the cause's actor (the null handle without a cause), then the cause is set as on any reference.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// Handles after CommonLibF4 BSPointerHandle.h.
class Actor;

class BSUntypedPointerHandle
{
public:
    uint32_t _handle;
};

template <class T>
class BSPointerHandle
{
public:
    BSPointerHandle& operator=(BSPointerHandle other)
    {
        _handle = other._handle;
        return *this;
    }

    BSUntypedPointerHandle _handle;
};

typedef BSPointerHandle<Actor> ActorHandle;

extern ActorHandle DAT_1438cce04;   // the null handle

// src: RTTI (ActorCause); the actor field is named in our own words
class ActorCause
{
public:
    ActorHandle actor;   // 000
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    void FUN_14047f710(ActorCause* cause);   // TESObjectREFR's SetActorCause (src: CommonLibF4 TESObjectREFRs.h, slot 65)
};

// src: RTTI (Hazard); ownerActor after CommonLibF4 TESObjectREFRs.h
class Hazard : public TESObjectREFR
{
public:
    void FUN_140fbbec0(ActorCause* cause);

    unsigned char unknown008[0x110];
    ActorHandle ownerActor;   // 118
};

void Hazard::FUN_140fbbec0(ActorCause* cause)
{
    if (cause)
        ownerActor = cause->actor;
    else
        ownerActor = DAT_1438cce04;
    TESObjectREFR::FUN_14047f710(cause);
}
}   // namespace f4m_140fbbec0

// @f4 0x140fbbef0
namespace f4m_140fbbef0 {
// src: PC_PDB_2019 0x140fbbef0

class NiAVObject {
public:
    virtual void Unk0();
    virtual void Unk1();
    volatile long refCount;
    uint8_t pad[8];
};
extern "C" NiAVObject* FUN_140320a60(void* self, void* refr, void* parent, bool a, bool b, bool c, void* light, float f, bool d);

class Hazard {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual NiAVObject* GetLight();
    uint8_t pad[0x128];
    void* field130;
    NiAVObject* field138;
    void AttachLight();
};

void Hazard::AttachLight()
{
    NiAVObject* obj = GetLight();
    if (obj == nullptr) return;
    void* lightdata = *(void**)((uint8_t*)field130 + 0xe0);
    if (lightdata == nullptr) return;
    NiAVObject* result = FUN_140320a60(lightdata, this, obj, true, true, false, nullptr, 0.0f, false);
    NiAVObject* old = field138;
    if (old != result) {
        if (result) _InterlockedIncrement(&result->refCount);
        field138 = result;
        if (old) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                void* ovt = *(void**)old;
                ((void (*)(NiAVObject*))((void**)ovt)[1])(old);
            }
        }
    }
}
}   // namespace f4m_140fbbef0

// @f4 0x140fbbf90
namespace f4m_140fbbf90 {
struct ControllerOwner;
struct TimedTarget;
struct TimedController;

void FUN_1403216b0(void* handler, TimedTarget** target, TimedController* controller, float delta);
void FUN_140d5cd70(void* manager, TimedController* controller);

extern void* DAT_145ac64f0;

// Owner object: only the handler pointer at +0xE0 is used here.
struct ControllerOwner {
    void* Handler() const { return *(void* const*)((const char*)this + 0xE0); }
};

// Target object: only the countdown at +0x144 is used here.
struct TimedTarget {
    float& Remaining() { return *(float*)((char*)this + 0x144); }
};

// Controller: owner at +0x130, target at +0x138, flags at +0x148.
struct TimedController {
    ControllerOwner* Owner() const { return *(ControllerOwner* const*)((const char*)this + 0x130); }
    TimedTarget** TargetSlot() { return (TimedTarget**)((char*)this + 0x138); }
    uint8_t Flags() const { return *((const uint8_t*)this + 0x148); }

    void FUN_140fbbf90(float delta);
};

// Counts the target's timer down while bit 0 is set and notifies the manager when it runs out; otherwise hands
// the target to the owner's handler.
void TimedController::FUN_140fbbf90(float delta)
{
    TimedTarget** slot = TargetSlot();
    TimedTarget* target = *slot;
    if (target) {
        if (Flags() & 1) {
            float remaining = target->Remaining() - delta;
            if (!(remaining > 0.0f))
                FUN_140d5cd70(DAT_145ac64f0, this);
            else
                target->Remaining() = remaining;
            return;
        }
        void* handler = Owner()->Handler();
        if (handler)
            FUN_1403216b0(handler, slot, this, delta);
    }
}
}   // namespace f4m_140fbbf90
