// src/f4staging/f4blk_140e30000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include "Actor.h"

// @f4 0x140e38000
namespace f4m_140e38000 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_140e38000 {
    uint8_t unk00[0x10];
    uint8_t* unk10;
};

extern "C" void FUN_140e38000(Cls_140e38000* self)
{
    uint8_t* rax = self->unk10;
    if (rax == nullptr) {
        return;
    }
    void* rbx = *reinterpret_cast<void**>(rax + 0x4b8);
    if (rbx == nullptr) {
        return;
    }
    *reinterpret_cast<void**>(rax + 0x4b8) = nullptr;
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, rbx, false);
}
}   // namespace f4m_140e38000

// @f4 0x140e38070
namespace f4m_140e38070 {
extern float DAT_145ac7a08;
extern float DAT_1437259b8;

struct FadeNode_140e38070
{
    char pad00[0x10];
    float fadeValue;   
};

struct ActorOwner_140e38070
{
    char pad00[0x10];
    void* unk10;
};

// src: RTTI
struct Actor
{
    char pad00[0x4b8];
    FadeNode_140e38070* fadeNode;
};

void FUN_140e38000(ActorOwner_140e38070* owner);

void FUN_140e38070(ActorOwner_140e38070* owner)
{
    Actor* actor = (Actor*)owner->unk10;
    if (actor == NULL)
        return;
    FadeNode_140e38070* fadeNode = actor->fadeNode;
    if (fadeNode == NULL)
        return;
    float diff = DAT_145ac7a08 - fadeNode->fadeValue;
    if (diff > DAT_1437259b8)
        FUN_140e38000(owner);
}
}   // namespace f4m_140e38070

// @f4 0x140e380b0
namespace f4m_140e380b0 {
// The part's setting at +0x398.  src: reasoned name
struct Part {
    char unknown000[0x398];
    uint32_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void FUN_140e380b0();
};

// Sets the part's setting to 0, if there is a part.
void Owner::FUN_140e380b0()
{
    if (part)
        part->setting = 0;
}
}   // namespace f4m_140e380b0

// @f4 0x140e380d0
namespace f4m_140e380d0 {
extern "C" {
    extern float DAT_143719390;
}

struct FUN_140e380d0_Object {
    uint8_t unk00[0x10];
    void* ptr;
};

extern "C" void FUN_140e380d0(FUN_140e380d0_Object* self) {
    void* target = self->ptr;

    if (target != nullptr) {
        float val = DAT_143719390;
        *reinterpret_cast<float*>(static_cast<uint8_t*>(target) + 0x364) = val;
    }
}
}   // namespace f4m_140e380d0

// @f4 0x140e38100
namespace f4m_140e38100 {
class Actor;
struct SubgraphHandle;

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t capacity;
};

template <class T, unsigned int InlineCount>
class BSTSmallArray;

template <>
class BSTSmallArray<SubgraphHandle, 2> {
public:
    const void* Data() const
    {
        return (allocator.capacity & 0x80000000u) ? storage.inlineData : storage.heapData;
    }

    void Clear()
    {
        if (Data()) {
            allocator.Deallocate();
            size = 0;
        }
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union Storage {
        void* heapData;
        uint64_t inlineData[2];
    } storage;
    uint32_t size;
};

namespace BGSAnimationSystemUtils {
void ReleaseSubGraph(const Actor& actor, BSTSmallArray<SubgraphHandle, 2>& subgraphs, bool releaseAssets);
}

struct SubgraphArray : BSTArrayHeapAllocator, BSTArrayBase {
    BSTSmallArray<SubgraphHandle, 2>& operator[](uint32_t index)
    {
        return static_cast<BSTSmallArray<SubgraphHandle, 2>*>(data)[index];
    }
};

struct MiddleHighProcessData {
    char reserved[0x2b8];
    SubgraphArray subgraphs;
    BSTSmallArray<SubgraphHandle, 2> activeSubgraphs;
    BSTSmallArray<SubgraphHandle, 2> previousSubgraphs;
    BSTSmallArray<SubgraphHandle, 2> queuedSubgraphs;
    BSTSmallArray<SubgraphHandle, 2> pendingSubgraphs;
};

class AIProcess {
public:
    void ClearSubGraphs(const Actor& actor, bool releaseAssets);

    void* high;
    MiddleHighProcessData* middleHigh;
};

// src: PC_PDB_2019 0x140e38100
void AIProcess::ClearSubGraphs(const Actor& actor, bool releaseAssets)
{
    if (middleHigh) {
        for (uint32_t index = 0; index < middleHigh->subgraphs.size; ++index) {
            if (middleHigh->subgraphs[index].size != 0) {
                BGSAnimationSystemUtils::ReleaseSubGraph(actor, middleHigh->subgraphs[index], releaseAssets);
            }
        }
        middleHigh->activeSubgraphs.Clear();
        middleHigh->previousSubgraphs.Clear();
        middleHigh->queuedSubgraphs.Clear();
        middleHigh->pendingSubgraphs.Clear();
    }
}
}   // namespace f4m_140e38100

// @f4 0x140e38270
namespace f4m_140e38270 {
void FUN_140f91ee0(uint64_t, uint64_t, uint8_t);
void FUN_140e665d0(uint64_t, uint64_t);
void FUN_140e66750(uint64_t, uint64_t);
void FUN_140f95010(uint64_t, uint64_t);

void FUN_140e38270(int64_t argument1,uint64_t argument2,int64_t argument3)

{
  uint64_t value1;
  int64_t value2;
  int64_t value3;
  
  value1 = *(uint64_t *)(argument3 + 0x30);
  if (*(int64_t *)(argument1 + 8) != 0) {
    value2 = *(int64_t *)(*(int64_t *)(argument1 + 8) + 0x2b8);
    if (*(int *)(value2 + 0x18) != 0) {
      FUN_140f91ee0((uint64_t)(argument2),(uint64_t)(value2),(uint8_t)(1));
    }
    FUN_140e665d0((uint64_t)(value1),(uint64_t)(*(uint64_t *)(*(int64_t *)(argument1 + 8) + 0x2b8)));
    FUN_140e66750((uint64_t)(argument3 + 0xf0),(uint64_t)(*(int64_t *)(argument1 + 8) + 0x2d0));
  }
  value2 = *(int64_t *)(argument3 + 0x30);
  if (*(int64_t *)(argument1 + 8) != 0) {
    value3 = *(int64_t *)(*(int64_t *)(argument1 + 8) + 0x2b8);
    if (*(int *)(value3 + 0x58) != 0) {
      FUN_140f91ee0((uint64_t)(argument2),(uint64_t)(value3 + 0x40),(uint8_t)(1));
    }
    FUN_140e665d0((uint64_t)(value2 + 0x40),(uint64_t)(*(int64_t *)(*(int64_t *)(argument1 + 8) + 0x2b8) + 0x40));
    FUN_140e66750((uint64_t)(argument3 + 0x110),(uint64_t)(*(int64_t *)(argument1 + 8) + 0x310));
  }
  FUN_140f95010((uint64_t)(argument3 + 0x48),(uint64_t)(argument1));
  FUN_140f95010((uint64_t)(argument3 + 0x80),(uint64_t)(argument1));
  *(uint8_t *)(argument3 + 0x154) = 1;
  return;
}
}   // namespace f4m_140e38270

// @f4 0x140e384c0
namespace f4m_140e384c0 {
struct Object;
struct Arg1;
struct Local8;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
};

struct Arg1
{
	char pad00[0xb8];
	unsigned __int64 ub8;
};

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

extern unsigned __int64 DAT_145aa4288;
unsigned int FUN_1400f8b00(unsigned __int64, unsigned __int64, unsigned int);
unsigned char FUN_140e63820(Arg1*, unsigned __int64, void*, unsigned __int64);

unsigned char FUN_140e384c0(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	Local8 kLocal8;
	if (apThis->u8)
	{
	unsigned int r0 = FUN_1400f8b00(DAT_145aa4288, apArg1->ub8, 0);
	unsigned __int64 v0 = apThis->u8;
	kLocal8.u0 = (unsigned int)r0;
	unsigned char r1 = FUN_140e63820(apArg1, auiArg2, &kLocal8, v0);
	return (unsigned char)r1;
	}
	return 0;
}
}   // namespace f4m_140e384c0

// @f4 0x140e386a0
namespace f4m_140e386a0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x2b8];
    Object3* m2b8; // +0x2b8
};

struct Object3
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
    uint8_t pad41[0x5f];
    unsigned char ma0; // +0xa0
};

unsigned char FUN_140f91e50(void*, void*, void*);

bool FUN_140e386a0(Object* apArg1, void* apArg2, int apArg3)
{
    if (apArg1->m8 != 0)
    {
        Object3* hoist0 = apArg1->m8->m2b8;
        if ((FUN_140f91e50(apArg2, hoist0, &apArg3)) != 0)
        {
            if ((FUN_140f91e50(apArg2, &apArg1->m8->m2b8->m40, &apArg3)) != 0)
            {
                if ((FUN_140f91e50(apArg2, &apArg1->m8->m2b8->ma0, &apArg3)) != 0)
                {
                    return true;
                }
            }
        }
        return false;
    }
    return true;
}
}   // namespace f4m_140e386a0

// @f4 0x140e38740
namespace f4m_140e38740 {
// addr: 0x140e38740
// src: reasoned from PC_PDB_2019 0x140e38740 (AIProcess::LoadInstantInteractionAnimations)

class NiPoint3_140e38740;
class TESObjectCELL_140e38740;
class SubgraphHandleArray_140e38740;

enum IO_TASK_PRIORITY_140e38740 { kPriorityDefault_140e38740 = 0 };
enum Role_140e38740 { kRoleFurniture_140e38740 = 2 };

class NiRefObject_140e38740 {
public:
    virtual ~NiRefObject_140e38740();
    virtual void DeleteThis() throw();

    long m_uiRefCount;
};

class BSHandleRefObject_140e38740 : public NiRefObject_140e38740 {
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class IKeywordFormBase_140e38740 {
public:
    void* vtbl;
};

class TESObjectREFR_140e38740 {
public:
    char pad00[0x20];
    BSHandleRefObject_140e38740 handleRef;    // 0x20
    char pad30[0x20];
    IKeywordFormBase_140e38740 keywordForm;   // 0x50
    char pad58[0x60];
    TESObjectCELL_140e38740* pParentCell;     // 0xb8
    char padC0[0x74];
    unsigned int uiFormFlags;                 // 0x134
};

class Actor_140e38740 : public TESObjectREFR_140e38740 {
public:
};

template <class T>
class NiPointer_140e38740 {
public:
    NiPointer_140e38740() : m_pObject(0) {}
    ~NiPointer_140e38740()
    {
        if (m_pObject)
            m_pObject->handleRef.DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

struct BSPointerHandle_140e38740 {
    unsigned int uiHandle;
};

// GetSmartPointer
bool FUN_14000ab60(const BSPointerHandle_140e38740& arHandle, TESObjectREFR_140e38740*& arOut) throw();

class TES_140e38740 {
public:
    IO_TASK_PRIORITY_140e38740 FUN_1400f8b00(const TESObjectCELL_140e38740* apCell, NiPoint3_140e38740* apPos) throw(); // GetCellPriority
};

extern TES_140e38740* DAT_145aa4288;

// RequestAnimationSubGraph
bool FUN_140f916b0(const Actor_140e38740& arActor, const Role_140e38740& arRole,
                   const IKeywordFormBase_140e38740& arKeyword, const IO_TASK_PRIORITY_140e38740& arPriority,
                   SubgraphHandleArray_140e38740& arHandles) throw();
// InitializeActorInstant
bool FUN_140f925f0(Actor_140e38740& arActor, bool abInstant) throw();

struct HighProcessData_140e38740 {
    char pad000[0xa0];
    char subGraphs[0x20]; // 0xa0
};

struct MiddleHighProcessData_140e38740 {
    char pad000[0x2b8];
    HighProcessData_140e38740* pHighData;     // 0x2b8
    char pad2c0[0x3a4 - 0x2c0];
    BSPointerHandle_140e38740 hFurniture;     // 0x3a4
    char pad3a8[0x4b8 - 0x3a8];
    bool bInstantInteractionLoaded;           // 0x4b8
};

class AIProcess_140e38740 {
public:
    bool FUN_140e38740(Actor_140e38740& arActor);
    void* pMiddleLow;
    MiddleHighProcessData_140e38740* pMiddleHigh; // 0x08
};

bool AIProcess_140e38740::FUN_140e38740(Actor_140e38740& arActor)
{
    bool bloaded = false;
    if (pMiddleHigh) {
        TESObjectREFR_140e38740* pfurniture = 0;
        FUN_14000ab60(pMiddleHigh->hFurniture, pfurniture);
        IO_TASK_PRIORITY_140e38740 epriority = DAT_145aa4288->FUN_1400f8b00(arActor.pParentCell, 0);
        NiPointer_140e38740<TESObjectREFR_140e38740> spfurniture;
        spfurniture.m_pObject = pfurniture;
        if (spfurniture) {
            if (FUN_140f916b0(arActor, kRoleFurniture_140e38740, spfurniture->keywordForm, epriority,
                              *(SubgraphHandleArray_140e38740*)pMiddleHigh->pHighData->subGraphs)) {
                pMiddleHigh->bInstantInteractionLoaded = true;
                bloaded = true;
            }
        }
    }
    if (!bloaded) {
        if (FUN_140f925f0(arActor, true))
            bloaded = (arActor.uiFormFlags & 0xc0000) == 0x80000;
    }
    return bloaded;
}
}   // namespace f4m_140e38740

// @f4 0x140e38a80
namespace f4m_140e38a80 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt8Offset4B8(const uint8_t* const* fields) {
    const uint8_t* values = fields[1];
    if (values && values[1208]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e38a80

// @f4 0x140e38aa0
namespace f4m_140e38aa0 {
class TESObjectCELL;
class NiPoint3;
enum IO_TASK_PRIORITY : int;
class TES {
public:
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL*, NiPoint3*);
};
extern TES* DAT_145aa4288;

template <class T>
inline const T& FieldAt(const void* object, size_t offset)
{
    return *reinterpret_cast<const T*>(static_cast<const char*>(object) + offset);
}

class TESObjectREFR {
public:
    TESObjectCELL* GetParentCell() const { return FieldAt<TESObjectCELL*>(this, 0xb8); }
};
class Actor : public TESObjectREFR {};
struct SubgraphHandle { uint64_t value; };
template <class T, unsigned N>
struct SmallArrayStorage {
    uint32_t capacityAndFlags;
    union { T* heap; T local[N]; } storage;
};
template <class T, unsigned N>
class BSTSmallArray : public SmallArrayStorage<T, N>, public BSTArrayBase {};
typedef BSTSmallArray<SubgraphHandle, 2> SubgraphHandles;
namespace BGSAnimationSystemUtils {
    bool IsAnimationSubGraphLoaded(const Actor&, const SubgraphHandles&, const IO_TASK_PRIORITY&);
}

struct ActorSubgraphs {
    const SubgraphHandles& CurrentFurniture() const { return FieldAt<SubgraphHandles>(this, 0xa0); }
};
struct MiddleHighProcessData {
    const ActorSubgraphs* Subgraphs() const { return FieldAt<ActorSubgraphs*>(this, 0x2b8); }
};
class AIProcess {
public:
    bool IsCurrentFurnitureSubgraphFinishedLoading(const Actor&) const;
private:
    class MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

static inline bool IsSubgraphLoaded(const Actor& actor, const SubgraphHandles& handles, IO_TASK_PRIORITY priority)
{
    return handles.size && BGSAnimationSystemUtils::IsAnimationSubGraphLoaded(actor, handles, priority);
}

// src: PC_PDB_2019 0x140e38aa0
bool AIProcess::IsCurrentFurnitureSubgraphFinishedLoading(const Actor& actor) const
{
    if (const MiddleHighProcessData* middleHigh = pMiddleHigh) {
        const SubgraphHandles& furniture = middleHigh->Subgraphs()->CurrentFurniture();
        if (IsSubgraphLoaded(actor, furniture, DAT_145aa4288->GetCellPriority(actor.GetParentCell(), 0)))
            return true;
    }
    return false;
}
}   // namespace f4m_140e38aa0

// @f4 0x140e38b20
namespace f4m_140e38b20 {
class NiPoint3;
enum IO_TASK_PRIORITY : int;
class TES {
public:
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL*, NiPoint3*);
};
extern TES* DAT_145aa4288;

struct SubgraphHandle { uint64_t value; };
template <class T, unsigned N>
struct SmallArrayStorage {
    uint32_t capacityAndFlags;
    union { T* heap; T local[N]; } storage;
};
template <class T, unsigned N>
class BSTSmallArray : public SmallArrayStorage<T, N>, public BSTArrayBase {};
typedef BSTSmallArray<SubgraphHandle, 2> SubgraphHandles;
namespace BGSAnimationSystemUtils {
    bool IsAnimationSubGraphLoaded(const Actor&, const SubgraphHandles&, const IO_TASK_PRIORITY&);
}

static inline bool IsPendingSubgraphLoaded(const Actor& actor, const SubgraphHandles& pending, IO_TASK_PRIORITY priority)
{
    return pending.size && BGSAnimationSystemUtils::IsAnimationSubGraphLoaded(actor, pending, priority);
}
struct ActorSubgraphs {
    SubgraphHandles currentDefault;
    SubgraphHandles pendingDefault;
    SubgraphHandles currentWeapon;
    SubgraphHandles pendingWeapon;
};
struct MiddleHighProcessData {
    char precedingSubgraphs[0x2b8];
    ActorSubgraphs* subgraphs;
};
class AIProcess {
public:
    bool IsDefaultSubgraphFinishedLoading(const Actor&) const;
    class MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// src: PC_PDB_2019 0x140e38b20
bool AIProcess::IsDefaultSubgraphFinishedLoading(const Actor& actor) const
{
    if (const MiddleHighProcessData* middleHigh = pMiddleHigh) {
        const SubgraphHandles& pending = middleHigh->subgraphs->pendingDefault;
        if (IsPendingSubgraphLoaded(actor, pending, DAT_145aa4288->GetCellPriority(actor.pParentCell, 0)))
            return true;
    }
    return false;
}
}   // namespace f4m_140e38b20

// @f4 0x140e38ba0
namespace f4m_140e38ba0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8;
};

struct Object2
{
    uint8_t pad0[0x2b8];
    Object3* __restrict m2b8;
    uint8_t pad2c0[0x10];
    unsigned char m2d0;
    bool pad2d1[0x1f];
    unsigned char m2f0;
};

struct Object3
{
    uint8_t pad0[0x20];
    bool m20;
    uint8_t pad21[0x17];
    uint32_t m38;
};

struct Object4
{
    int m0;
    int8_t pad4[4];
    void* m8;
    uint8_t pad10[0x8];
    int m18;
};

struct Object5
{
    uint8_t pad0[184];
    void* __restrict mb8;
};

extern void* DAT_1459d6fd0;
extern void* DAT_145aa4288;
extern "C" int FUN_1400f8b00(void*, void*, int) throw();
extern "C" bool FUN_140e63780(void*, void*, void*, void*) throw();
extern "C" unsigned char FUN_140e63d10(void*, void*);
extern "C" void FUN_140f91ee0(void*, void*, unsigned char);
extern "C" void FUN_141b11be0(void*) throw();
char FUN_140e38ba0(Object* apArg1, Object5* __restrict apArg2)
{
    bool ret_p2;
    
    if ((&apArg1->m8)[0] != 0)
    {
        
        Object3* value = (&apArg1->m8->m2b8)[0];
        unsigned char result;
        Object4* value2 = (Object4*)&apArg1->m8->m2f0;
        result = FUN_140e63d10(apArg2, &apArg1->m8->m2d0);
        if (0 != result)
        {
            int tmp;
            if (0 != (&value->m38)[0])
            {
                {
                  unsigned char result2 = FUN_140e63d10(apArg2, value2);
                  if (0 == result2)
                  {
                      { ret_p2 = true; goto exit_p2; }
                  }
                  FUN_140f91ee0(apArg2, &value->m20, 1);
                }
                void* value6 = &value2->m8;
                if ((0x80000000 & value2->m0) != 0)
                {
                    value6 = &value2->m8;
                }
                else
                {
                    value6 = (&value2->m8)[0];
                }
                if (value6 != 0)
                {
                    FUN_141b11be0(value2);
                    (&value2->m18)[0] = 0;
                }
            }
            if ((void*)apArg2 == (void*)DAT_1459d6fd0)
            {
                tmp = 0;
            }
            else
            {
                tmp = (FUN_1400f8b00(DAT_145aa4288, (&apArg2->mb8)[0], 0));
            }
            unsigned char result6 = FUN_140e63780(apArg2, &tmp, &value->m20, value2);
            if (result6 != 0)
            {
                { ret_p2 = true; goto exit_p2; }
            }
        }
    }
    ret_p2 = false;
    exit_p2:
    return ret_p2;
}
}   // namespace f4m_140e38ba0

// @f4 0x140e38ca0
namespace f4m_140e38ca0 {
uint64_t FUN_140e66010(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

extern unsigned char DAT_140e63d10[];

void FUN_140e38ca0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (value1 == 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x2b8);
    FUN_140e66010(arg2, reinterpret_cast<uintptr_t>(DAT_140e63d10), (value1 + 0x2d0), value2, value1 + 0x2f0, value2 + 0x20);
    return;
}
}   // namespace f4m_140e38ca0

// @f4 0x140e38cf0
namespace f4m_140e38cf0 {
struct Object;
struct Type1_8;
struct Type2_2b8;

struct Object
{
	char pad00[0x8];
	Type1_8* p8;
};

struct Type1_8
{
	char pad00[0x2b8];
	Type2_2b8* p2b8;
};

struct Type2_2b8
{
	char pad00[0x18];
	unsigned int u18;
	char pad1c[0x1c];
	unsigned int u38;
};



unsigned char FUN_140e38cf0(Object* apThis)
{
	Type1_8* v0 = apThis->p8;
	if (v0)
	{
	Type2_2b8* v1 = v0->p2b8;
	if (v1->u18 || v1->u38)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140e38cf0

// @f4 0x140e38d20
namespace f4m_140e38d20 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalDwordAt8Offset308(const uint32_t* const* fields) {
    const uint32_t* values = fields[1];
    if (values && values[194]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e38d20

// @f4 0x140e38d40
namespace f4m_140e38d40 {
class NiPoint3;
enum IO_TASK_PRIORITY : int;
class TES {
public:
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL*, NiPoint3*);
};
extern TES* DAT_145aa4288;

struct SubgraphHandle { uint64_t value; };
template <class T, unsigned N>
struct SmallArrayStorage {
    uint32_t capacityAndFlags;
    union { T* heap; T local[N]; } storage;
};
template <class T, unsigned N>
class BSTSmallArray : public SmallArrayStorage<T, N>, public BSTArrayBase {};
typedef BSTSmallArray<SubgraphHandle, 2> SubgraphHandles;
namespace BGSAnimationSystemUtils {
    bool IsAnimationSubGraphLoaded(const Actor&, const SubgraphHandles&, const IO_TASK_PRIORITY&);
}

static inline bool IsPendingSubgraphLoaded(const Actor& actor, const SubgraphHandles& pending, IO_TASK_PRIORITY priority)
{
    return pending.size && BGSAnimationSystemUtils::IsAnimationSubGraphLoaded(actor, pending, priority);
}
struct ActorSubgraphs {
    SubgraphHandles currentDefault;
    SubgraphHandles pendingDefault;
    SubgraphHandles currentWeapon;
    SubgraphHandles pendingWeapon;
};
struct MiddleHighProcessData {
    char precedingSubgraphs[0x2b8];
    ActorSubgraphs* subgraphs;
};
class AIProcess {
public:
    bool IsWeaponSubgraphFinishedLoading(const Actor&) const;
    class MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// src: PC_PDB_2019 0x140e38d40
bool AIProcess::IsWeaponSubgraphFinishedLoading(const Actor& actor) const
{
    if (const MiddleHighProcessData* middleHigh = pMiddleHigh) {
        const SubgraphHandles& pending = middleHigh->subgraphs->pendingWeapon;
        if (IsPendingSubgraphLoaded(actor, pending, DAT_145aa4288->GetCellPriority(actor.pParentCell, 0)))
            return true;
    }
    return false;
}
}   // namespace f4m_140e38d40

// @f4 0x140e38dc0
namespace f4m_140e38dc0 {
// src: PC_PDB_2019 0x140e38dc0
// bool AIProcess::RequestLoadAnimationsForWeaponChange(Actor& arActor) (Game/AI/Process/AIProcess.cpp): when the
// equipped weapon needs other animations, releases the weapon subgraphs held so far and requests the new ones at the
// actor's cell priority (the player's at the highest).

class NiPoint3;

// src: PC_PDB_2019 (IO_TASK_PRIORITY)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0
};

// src: PC_PDB_2019 (TES)
class TES
{
public:
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL* apCell, NiPoint3* apPosition);
};

// src: PC_PDB_2019 (SubgraphHandle)
struct SubgraphHandle
{
    unsigned __int64 uiHandle;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    __forceinline void Clear()
    {
        if (this->GetBuffer()) {
            this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

typedef BSTSmallArray<SubgraphHandle, 2> SubgraphHandleArray;

namespace BGSAnimationSystemUtils
{
    void ReleaseSubGraph(const Actor& arActor, SubgraphHandleArray& arSubGraphs, bool abForce);
}

// `anonymous namespace'::IsWeaponAnimationChangeNecessary
bool FUN_140e63e80(Actor& arActor, SubgraphHandleArray& arSubGraphs);
// `anonymous namespace'::RequestWeaponSubGraph
bool FUN_140e63620(Actor& arActor, const IO_TASK_PRIORITY& aePriority, SubgraphHandleArray& arReleased,
                   SubgraphHandleArray& arRequested);

// src: PC_PDB_2019 (the weapon animation state, reduced)
struct WeaponAnimationData
{
    char unk00[0x60];
    SubgraphHandleArray WeaponSubGraphs;   // 60
};

// src: PC_PDB_2019 (MiddleHighProcessData, reduced)
class MiddleHighProcessData
{
public:
    char unk000[0x2B8];
    WeaponAnimationData* pWeaponAnimation;       // 2B8
    char unk2C0[0x310 - 0x2C0];
    SubgraphHandleArray CurrentWeaponSubGraphs;  // 310
    SubgraphHandleArray LoadingWeaponSubGraphs;  // 330
};

class PlayerCharacter;
extern Actor* DAT_1459d6fd0;   // PlayerCharacter::Singleton
extern TES* DAT_145aa4288;     // TES singleton

class AIProcess
{
public:
    bool RequestLoadAnimationsForWeaponChange(Actor& arActor);

    void* pMiddleLow;                      // 00
    MiddleHighProcessData* pMiddleHigh;    // 08
};

bool AIProcess::RequestLoadAnimationsForWeaponChange(Actor& arActor)
{
    MiddleHighProcessData* pData = pMiddleHigh;
    if (pData) {
        WeaponAnimationData* pWeapon = pData->pWeaponAnimation;
        SubgraphHandleArray& rLoading = pData->LoadingWeaponSubGraphs;
        if (FUN_140e63e80(arActor, pData->CurrentWeaponSubGraphs)) {
            if (pWeapon->WeaponSubGraphs.size) {
                if (!FUN_140e63e80(arActor, rLoading))
                    goto Requested;
                BGSAnimationSystemUtils::ReleaseSubGraph(arActor, pWeapon->WeaponSubGraphs, true);
                rLoading.Clear();
            }
            IO_TASK_PRIORITY ePriority;
            if (&arActor == DAT_1459d6fd0)
                ePriority = IO_TASK_PRIORITY_CRITICAL;
            else
                ePriority = DAT_145aa4288->GetCellPriority(arActor.pParentCell, 0);
            if (FUN_140e63620(arActor, ePriority, pWeapon->WeaponSubGraphs, rLoading)) {
            Requested:
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_140e38dc0

// @f4 0x140e38ec0
namespace f4m_140e38ec0 {
uint64_t FUN_140e66010(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

extern unsigned char DAT_140e63e80[];

void FUN_140e38ec0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (value1 == 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x2b8);
    FUN_140e66010(arg2, reinterpret_cast<uintptr_t>(DAT_140e63e80), (value1 + 0x310), (value2 + 0x40), value1 + 0x330, value2 + 0x60);
    return;
}
}   // namespace f4m_140e38ec0

// @f4 0x140e38f20
namespace f4m_140e38f20 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalDwordAt8Offset348(const uint32_t* const* fields) {
    const uint32_t* values = fields[1];
    if (values && values[210]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e38f20

// @f4 0x140e38f40
namespace f4m_140e38f40 {
// addr: 0x140e38f40
// src: public symbols, PC_PDB_2019 0x140e38f40 (AIProcess::GetWeaponSubgraphID)

struct SubgraphIdentifier_140e38f40 {
    unsigned __int64 ulIdentifier;
};

SubgraphIdentifier_140e38f40* FUN_1414a5bd0(SubgraphIdentifier_140e38f40* apOut);

struct MiddleHighProcessData_140e38f40 {
    char pad[0x310];
    unsigned int capacity;
    unsigned int pad2;
    union { SubgraphIdentifier_140e38f40* heap; SubgraphIdentifier_140e38f40 inl; } data;
    unsigned int pad3[2];
    unsigned int size;
};

class AIProcess_140e38f40 {
public:
    void* pMiddleLow;
    MiddleHighProcessData_140e38f40* pMiddleHigh;
    SubgraphIdentifier_140e38f40 FUN_140e38f40();
};

SubgraphIdentifier_140e38f40 AIProcess_140e38f40::FUN_140e38f40()
{
    SubgraphIdentifier_140e38f40 tmp;
    SubgraphIdentifier_140e38f40* p;
    if (pMiddleHigh && pMiddleHigh->size) {
        const SubgraphIdentifier_140e38f40* e = (pMiddleHigh->capacity & 0x80000000) ? &pMiddleHigh->data.inl : pMiddleHigh->data.heap;
        tmp = *e;
        p = &tmp;
    } else {
        p = FUN_1414a5bd0(&tmp);
    }
    return *p;
}
}   // namespace f4m_140e38f40

// @f4 0x140e38fd0
namespace f4m_140e38fd0 {
struct Sub_140e38fd0 {
    uint8_t unk000[0x594];
    uint8_t unk594;
};

struct Obj_140e38fd0 {
    uint64_t unk00;
    uint64_t unk08;
    Sub_140e38fd0* unk10;
};

extern "C" bool FUN_140e38fd0(Obj_140e38fd0* self)
{
    Sub_140e38fd0* sub = self->unk10;
    bool result = sub != nullptr;
    if (result)
    {
        sub->unk594 = 1;
    }
    return result;
}
}   // namespace f4m_140e38fd0

// @f4 0x140e38ff0
namespace f4m_140e38ff0 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset594(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1428]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e38ff0
