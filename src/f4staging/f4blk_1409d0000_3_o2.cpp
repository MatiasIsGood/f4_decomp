// src/f4staging/f4blk_1409d0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1409d3070
namespace f4m_1409d3070 {
struct Subject;
struct Entry;
struct VisitContext
{
    Subject** subject;
};

struct EntryArray
{
    void* allocator;
    Entry** entries;
    uint64_t capacity;
    uint32_t count;

    Entry** Iterator(uint32_t index) const
    {
        Entry** position = 0;
        if (count)
            position = entries + index;
        return position;
    }
};

uint32_t FUN_1409d3100(VisitContext* context, Entry* entry);

void FUN_1409d3070(Subject* subject, const EntryArray* array)
{
    if (!subject)
        return;

    VisitContext context = { &subject };
    Entry** begin = array->Iterator(0);
    Entry** end = array->Iterator(array->count);
    for (Entry** entry = begin; entry != end; ++entry)
    {
        if (FUN_1409d3100(&context, *entry) != 1)
            break;
    }
}
}   // namespace f4m_1409d3070

// @f4 0x1409d3260
namespace f4m_1409d3260 {
// src: PC_PDB_2019 0x1409d3260 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_146542bd8[];
uint32_t FUN_1409d7410(uint8_t*, uint8_t*);
uint8_t* FUN_14003ca20(uint32_t);
uint8_t* FUN_141b97a10(uint8_t*, uint8_t*);

uint32_t FUN_1409d3260(uint64_t a0, uint64_t a1)
{
    uint8_t* a1_in = (uint8_t*)a1;
    uint64_t v0;
    uint64_t v1;
    uint8_t* v2;
    uint8_t* v3;
    uint8_t* v4;
    uint8_t* v5;
    uint8_t* v6;
    uint8_t* v7;
    uint8_t* v8;
    uint64_t t0;
    uint64_t r1;
    uint8_t* r2;
    uint32_t t3;
    uint8_t* r4;
    uint64_t t5;
    uint32_t r6;
    uint64_t t7;
    uint64_t t8;
    uint32_t r9;
    a1 = (uint64_t)a1_in;
    if (((uint64_t)a1_in != (uint64_t)0)) {
        t0 = *(uint64_t*)(a1_in);
        r1 = ((uint64_t (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t0 + 0x40))(a1_in);
        if ((r1 != (uint64_t)0)) {
            r2 = FUN_141b97a10(a1_in, DAT_146542bd8);
            if (((uint64_t)r2 != (uint64_t)0)) {
                t3 = *(uint32_t*)(r2 + 0x28);
                if ((t3 != 0)) {
                    r4 = FUN_14003ca20(t3);
                    if (((uint64_t)r4 == *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0)))) {
                        t5 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x8);
                        r6 = FUN_1409d7410((uint8_t*)t5, (uint8_t*)&a1);
                        if ((*(uint8_t*)(r2 + 0x2d) != (uint8_t)0x0)) {
                            t7 = *(uint64_t*)(r2 + 0x20);
                            a1 = t7;
                            if ((t7 != (uint64_t)0)) {
                                t8 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x8);
                                r9 = FUN_1409d7410((uint8_t*)t8, (uint8_t*)&a1);
                                v0 = (uint64_t)r9;
                            } else {
                                v0 = (uint64_t)0;
                            }
                            v1 = v0;
                        } else {
                            v1 = (uint64_t)r6;
                        }
                        v2 = (uint8_t*)v1;
                    } else {
                        v2 = r4;
                    }
                    v3 = v2;
                } else {
                    v3 = r2;
                }
                v4 = r2;
                v5 = v3;
            } else {
                v4 = 0;
                v5 = 0;
            }
            v6 = v4;
            v7 = v5;
        } else {
            v6 = a1_in;
            v7 = 0;
        }
        v8 = v6;
    } else {
        v8 = 0;
    }
    return 1;
}
}   // namespace f4m_1409d3260

// @f4 0x1409d3310
namespace f4m_1409d3310 {
typedef uint64_t (*MemberCallback1409d3310_18)(uint64_t, uint8_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
uint64_t FUN_1402f3990(uint64_t, uint64_t);
uint64_t FUN_140d58ae0(uint64_t, uint64_t);
class DispatchInterface1409d3310_59 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern uint64_t DAT_145ac64f0;

uint32_t FUN_1409d3310(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg2);
    (*reinterpret_cast<const MemberCallback1409d3310_18*>(value101 + 0x168))(arg2, 1);
    outputValue1 = arg2;
    _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(arg2)->value);
    const uint64_t value391 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value471 = *reinterpret_cast<const uint64_t*>(value391);
    FUN_1402f3990(reinterpret_cast<uintptr_t>(&outputValue1), value471);
    const uint64_t value551 = DAT_145ac64f0;
    FUN_140d58ae0(value551, arg2);
    const uint64_t value701 = outputValue1;
    if (!(value701 == 0)) {
        const uint32_t atomicValue801 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value701)->value));
        if (!(atomicValue801 != 0)) {
            const uint64_t value861 = *reinterpret_cast<const uint64_t*>(value701);
            reinterpret_cast<DispatchInterface1409d3310_59*>(value701)->Invoke();
        }
    }
    return 1;
}
}   // namespace f4m_1409d3310

// @f4 0x1409d3390
namespace f4m_1409d3390 {
// src: reasoned name. What the request is given: the subject and where to put the answer.
struct SubjectAnswerContext {
    void* subject;  // 00
    void** answer;  // 08
};

extern void* DAT_1458cf080;  // the handler

void FUN_1409da0d0(void* handler, uint32_t request, SubjectAnswerContext* context);  // runs the request

// src: reasoned name. Runs request 0x8f for the subject and returns its answer (null when none).
void* FUN_1409d3390(void* subject)
{
    void* answer = 0;
    SubjectAnswerContext context = {subject, &answer};
    FUN_1409da0d0(DAT_1458cf080, 0x8f, &context);
    return answer;
}
}   // namespace f4m_1409d3390

// @f4 0x1409d34a0
namespace f4m_1409d34a0 {
extern "C" void* FUN_1401e2a10();
extern "C" void FUN_1402f7b50(void* out, void* self, uint32_t flags);
extern "C" void FUN_140e1bcd0(void* a, void* b, void* c, uint32_t d, uint32_t e, void* f, uint8_t g, uint8_t h, uint8_t i, uint8_t j, uint8_t k);
extern "C" void* DAT_1459d75c8;

struct Out_1409d34a0 {
    uint8_t unk00[8];
    void* ptr;
};

struct RefCounted_1409d34a0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" int FUN_1409d34a0(void** self, void** param)
{
    void* rsi = *param;
    if (rsi != nullptr && *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(rsi) + 0x1a) == 0x1d) {
        void* rdi = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rsi) + 0x210);
        void* rax = FUN_1401e2a10();
        bool ok = reinterpret_cast<bool(*)(void*, void*, uint32_t)>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdi) + 8))(
            reinterpret_cast<uint8_t*>(rsi) + 0x210, rax, 0);
        if (ok) {
            Out_1409d34a0 out;
            FUN_1402f7b50(&out, rsi, 0);
            void* rdx = *self;
            void* rcx = DAT_1459d75c8;
            FUN_140e1bcd0(rcx, rdx, &out, 0, 1, nullptr, 0, 0, 1, 0, 0);
            RefCounted_1409d34a0* rc = static_cast<RefCounted_1409d34a0*>(out.ptr);
            if (rc != nullptr) {
                if (_InterlockedDecrement(&rc->refCount) == 0) {
                    void** vtbl = *reinterpret_cast<void***>(rc);
                    reinterpret_cast<void(*)(void*, uint32_t)>(vtbl[0])(rc, 1);
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_1409d34a0

// @f4 0x1409d3590
namespace f4m_1409d3590 {
typedef uint64_t (*Callback0R)(void);
extern uint8_t DAT_145a5f5d0[];
extern uint64_t FUN_140332ea0(uint64_t, uint64_t, uint64_t);
extern uint64_t FUN_14055f600(uint64_t, uint64_t);
extern uint64_t FUN_14055f620(uint64_t, uint64_t);
extern uint64_t FUN_140602970(uint64_t);

int64_t FUN_1409d3590(int64_t *argument1,uint64_t argument2)
{
  char value1;
  uint64_t value2;
  uint64_t value3;
  int64_t value4;
  int64_t *value5;
  int64_t value6;
  uint32_t value7;

  value6 = 0;
  value2 = ((Callback0R)(*(uint64_t *)(*argument1 + 0x488)))();
  value2 = FUN_140602970((uint64_t)(value2));
  value3 = FUN_140602970((uint64_t)(argument1[0x83]));
  value7 = 0;
  value5 = (int64_t *)DAT_145a5f5d0;
  do {
    if (value6 != 0) {
      return value6;
    }
    value4 = FUN_14055f620((uint64_t)(value2), (uint64_t)(*value5));
    value4 = FUN_14055f600((uint64_t)(value3), (uint64_t)(*(uint8_t *)(value4 + 0x115)));
    if ((value4 != 0) &&
       (value1 = (char)(FUN_140332ea0((uint64_t)(argument2), (uint64_t)(*(uint64_t *)(value4 + 0x100)), (uint64_t)(0))), value1 != '\0')) {
      value6 = *value5;
    }
    value7 = value7 + 1;
    value5 = value5 + 1;
  } while (value7 < 6);
  return value6;
}
}   // namespace f4m_1409d3590

// @f4 0x1409d3650
namespace f4m_1409d3650 {
struct BSReadWriteLock {
    void UnlockWrite();
    uint32_t threadId;
    volatile uint32_t lockCount;
};

extern "C" void FUN_141b109b0(BSReadWriteLock* lock);

struct AutoWriteLock {
    explicit AutoWriteLock(BSReadWriteLock* l) : target(l) {
        FUN_141b109b0(target);
    }
    ~AutoWriteLock() {
        if (target) {
            target->UnlockWrite();
        }
    }
    BSReadWriteLock* target;
};

struct LockTarget_1409d3650 {
    uint8_t unk00[8];
    uint8_t data08[0x18];
    BSReadWriteLock lock20;
};

struct Obj_1409d3650 {
    uint8_t unk00[0x100];
    LockTarget_1409d3650* ptr100;
};

extern "C" void FUN_1400804c0(void* p, uint8_t flag);

void FUN_1409d3650(Obj_1409d3650* self) {
    {
        LockTarget_1409d3650* t = self->ptr100;
        AutoWriteLock guard(&t->lock20);
        FUN_1400804c0(t->data08, 0xcd);
    }
    {
        LockTarget_1409d3650* t = self->ptr100;
        AutoWriteLock guard(&t->lock20);
        FUN_1400804c0(t->data08, 0xce);
    }
}
}   // namespace f4m_1409d3650

// @f4 0x1409d3c20
namespace f4m_1409d3c20 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object
{
    Object3* __restrict m0; // +0x0
    Object5* m8; // +0x8
    Object6* m10; // +0x10
    Object7* m18; // +0x18
    void* m20; // +0x20
    Object8* m28; // +0x28
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x14];
    int m14; // +0x14
    uint8_t pad18[0x2];
    unsigned char m1a; // +0x1a
};

struct Object5
{
    void* m0; // +0x0
};

struct Object6
{
    uint8_t pad0[0x14];
    int m14; // +0x14
};

struct Object7
{
    int m0; // +0x0
};

struct Object8
{
    int m0; // +0x0
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

unsigned char FUN_140138a90(void*, void*);
void* FUN_140138af0(void*, Object2*, void*);
__declspec(noalias) void* FUN_1409db580(Object2*, void*);

int FUN_1409d3c20(Object* apArg1, Object2* apArg2)
{
    StackObj20 tmp;
    void* value = apArg1->m0;
    apArg1->m0->m0 = (Object4*)apArg2->m0;
    if (apArg1->m0->m0 != 0 && apArg1->m0->m0->m1a == 0x1d)
    {
        void* result = FUN_140138af0(apArg1->m0->m0, apArg2, value);
        if (result != 0)
        {
            unsigned char result2 = FUN_140138a90(result, apArg1->m8->m0);
            if (result2 != 0)
            {
                if (apArg1->m0->m0->m14 == apArg1->m10->m14)
                {
                    Object7* value4 = apArg1->m18;
                    tmp.m10 = apArg2;
                    value4->m0 = 0;
                    tmp.m0 = (*(decltype(apArg1->m20)*)((char*)apArg1 + 0x20));
                    tmp.m8 = apArg1->m28;
                    tmp.m18 = apArg1->m18;
                    FUN_1409db580(apArg2, &tmp);
                    return apArg1->m28->m0;
                }
                apArg1->m18->m0 = 0;
                apArg1->m28->m0 = 0;
            }
        }
    }
    return apArg1->m28->m0;
}
}   // namespace f4m_1409d3c20

// @f4 0x1409d3d10
namespace f4m_1409d3d10 {
// src: PC_PDB_2019 0x1409d3d10 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142c49db8[];
uint32_t FUN_141b10d80(uint8_t*, uint8_t*, uint32_t, uint32_t);

uint32_t FUN_1409d3d10(uint8_t* a0, uint8_t* a1)
{
    uint64_t l18[2];
    uint64_t t0;
    uint32_t t1;
    uint32_t r2;
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a0)) + 0x60) != (uint64_t)0)) {
        if ((*(uint32_t*)(a1 + 0x14) == *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a0)) + 0x60) + 0x14))) {
            t0 = *(uint64_t*)(a0 + 0x8);
            t1 = *(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x10);
            *(uint64_t*)((uint8_t*)l18) = (uint64_t)DAT_142c49db8;
            *(uint64_t*)((uint8_t*)l18 + 0x8) = t0;
            r2 = FUN_141b10d80((uint8_t*)(t0 + (uint64_t)0x18), ((uint8_t*)l18), t1, 8);
            if (((*(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8) + ((uint64_t)r2 * (uint64_t)8)) != (uint64_t)0)) {
                *(uint64_t*)((uint8_t*)(uint8_t*)(*(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8) + ((uint64_t)r2 * (uint64_t)8))) = (uint64_t)a1;
            }
            return 0;
        } else {
            return 1;
        }
    } else {
        return 1;
    }
}
}   // namespace f4m_1409d3d10

// @f4 0x1409d3dc0
namespace f4m_1409d3dc0 {
class BGSKeyword;

// src: PDB 1.10.155
BGSKeyword* FUN_140569070(int aeKeywordType, unsigned short ausIndex);

// src: PDB 1.10.155
struct BGSTypedKeywordValue
{
	unsigned short KeywordIndex;  // 0
};

namespace BGSMod
{
	namespace Attachment
	{
		// src: PDB 1.10.155
		struct Mod
		{
			unsigned char pad00[0xC0];     // 0
			BGSTypedKeywordValue AttachPoint;  // C0
		};
	}
}

// Closure of the attach-point match test run over a mod's attach keywords.
// src: PDB 1.10.155
struct AttachPointMatchFunctor
{
	BGSMod::Attachment::Mod** ppMod;  // 0
	bool* pbAttachesToArmor;          // 8
};

// <lambda_c7ee205f72f55a45f6252b95a8f0b404>::operator(), src: PDB 1.10.155
bool FUN_1409d3dc0(AttachPointMatchFunctor* apFunctor, BGSKeyword* apKeyword)
{
	if (apKeyword == FUN_140569070(2, (*apFunctor->ppMod)->AttachPoint.KeywordIndex))
		*apFunctor->pbAttachesToArmor = true;
	return !*apFunctor->pbAttachesToArmor;
}
}   // namespace f4m_1409d3dc0

// @f4 0x1409d3e50
namespace f4m_1409d3e50 {
class TESBoundObject;
class TESObjectREFR;

namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

// A form; only the form ID is used here.  src: RTTI (class key)
class TESForm {
public:
    uint8_t pad[0x14];
    uint32_t formID;  // 0x14
};

// src: mangled name of PowerArmor::GetItemRequiredToConstructMod
namespace BGSMod {
    namespace Attachment {
        class Mod : public TESForm {
        public:
            uint8_t pad18[0xc0 - 0x18];
            uint16_t attachPointIndex;  // 0xc0
        };
    }
}

// src: modding community
class BGSKeyword {
public:
    enum KeywordType {
        kAttachPoint = 2
    };
    static BGSKeyword* GetTypedKeywordByIndex(KeywordType aType, uint16_t aIndex);
};

namespace PowerArmor {
    bool IsPowerArmorBattery(const TESBoundObject* apObject);
    TESBoundObject* GetItemRequiredToConstructMod(const BGSMod::Attachment::Mod& arMod);
}

// `anonymous namespace'::MoveItemToPlayerInventory (PowerArmor.cpp)
void FUN_1409d2f10(TESObjectREFR* apContainer, TESBoundObject* apItem, bool abSilent);

// A BSTArray<const BGSMod::Attachment::Mod*, BSScrapArrayAllocator>.
class BSScrapModArray {
public:
    __forceinline void PushBack(const BGSMod::Attachment::Mod* apMod)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(const BGSMod::Attachment::Mod*));
        new (&((const BGSMod::Attachment::Mod**)allocator.data)[index]) const BGSMod::Attachment::Mod*(apMod);
    }

    BSScrapArrayAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x18
};

// The references captured by the lambda.
struct ModAttachPointLambdaCaptures {
    const BGSMod::Attachment::Mod** ppNewMod;  // 0x00
    bool* pbAttachPointFound;                   // 0x08
    const TESBoundObject* pArmor;               // 0x10
    bool* pbBatteryRequired;                    // 0x18
    TESObjectREFR* pContainer;                  // 0x20
    bool* pbAddNewMod;                          // 0x28
    BSScrapModArray* pRemovedMods;              // 0x30
};

// src: PC_PDB_2019 0x1409d3e50
// <lambda_16dcd3313f3ac4855e74c8d5c7ccc6b5>::operator() (PowerArmor.cpp): for an installed mod on the same attach point as the
// new one, refunds the item that built it (or notes that a battery is needed), and queues it for removal unless it is the new mod.
BSContainer::ForEachResult FUN_1409d3e50(const ModAttachPointLambdaCaptures* apCaptures, const BGSMod::Attachment::Mod& arMod, uint8_t)
{
    BGSKeyword* pAttachPoint = BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::kAttachPoint, arMod.attachPointIndex);
    if (pAttachPoint == BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::kAttachPoint, (*apCaptures->ppNewMod)->attachPointIndex)) {
        *apCaptures->pbAttachPointFound = true;
        TESBoundObject* pItem = PowerArmor::GetItemRequiredToConstructMod(arMod);
        if (pItem) {
            if (PowerArmor::IsPowerArmorBattery(apCaptures->pArmor))
                *apCaptures->pbBatteryRequired = true;
            else
                FUN_1409d2f10(apCaptures->pContainer, pItem, false);
        }
        if ((*apCaptures->ppNewMod)->formID == arMod.formID)
            *apCaptures->pbAddNewMod = false;
        else
            apCaptures->pRemovedMods->PushBack(&arMod);
    }
    return *apCaptures->pbAttachPointFound ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace f4m_1409d3e50

// @f4 0x1409d3f70
namespace f4m_1409d3f70 {
class ExtraDataList
{
public:
    bool CompareListForContainer(const ExtraDataList& arOther) const;
};

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        char pad0[0x18];
        ExtraDataList* pExtra;
        uint32_t uiCount;
    };

    const Stack* GetStackAt(uint32_t auiIndex) const;
};

struct StackCountFunctor
{
    ExtraDataList** ppExtra;
    uint32_t* pResult;
    const BGSInventoryItem* pItem;
    uint32_t* pCount;

    uint32_t operator()(const BGSInventoryItem::Stack& arStack) const;
};

// src: PC_PDB_2019 0x1409d3f70
uint32_t StackCountFunctor::operator()(const BGSInventoryItem::Stack& arStack) const
{
    if (*ppExtra && (*ppExtra)->CompareListForContainer(*arStack.pExtra))
        *pResult = 0;
    else if (pItem->GetStackAt(0)->uiCount > 1)
    {
        *pCount = 0;
        *pResult = 0;
    }
    if (*pResult == 1)
        ++*pCount;
    return *pResult;
}
}   // namespace f4m_1409d3f70

// @f4 0x1409d3ff0
namespace f4m_1409d3ff0 {
// src: PDB 1.10.155 - types and names from PowerArmor.obj
struct Actor;
struct TBO_InstanceData;

struct TBO_InstanceData
{
    virtual void dtr_TBO_InstanceData(__int64 flags) = 0; // +0: first virtual slot (deleting destructor)
    long refCount; // +8: intrusive reference count
};

struct InstanceDataPointer
{
    TBO_InstanceData* pPtr; // +0
};

struct BGSObjectInstance
{
    void* pObject;                  // +0
    InstanceDataPointer spInstanceData; // +8
};

struct ComponentHolder
{
    void* pad0;    // +0
    Actor* pActor; // +8
};

struct BoundObjectStub
{
    ComponentHolder* pComponent; // +0
};

extern "C" unsigned __int64 DAT_1459d75c8;

extern "C" void __fastcall FUN_1402f7b50(BGSObjectInstance* pInstance, void* pObject, void* pInstanceData);

extern "C" void __fastcall FUN_140e1c0b0(
    void* pManager,
    Actor* pActor,
    BGSObjectInstance* pObject,
    unsigned int a4,
    void* a5,
    unsigned int a6,
    bool a7,
    bool a8,
    bool a9,
    bool a10,
    void* a11);

// src: PDB 1.10.155 - <lambda>::operator() from PowerArmor.obj
__int64 __fastcall FUN_1409d3ff0(void* apObject, void* a2)
{
    BGSObjectInstance arObject;
    FUN_1402f7b50(&arObject, a2, nullptr);

    Actor* pActor = ((BoundObjectStub*)apObject)->pComponent->pActor;
    FUN_140e1c0b0(
        (void*)DAT_1459d75c8,
        pActor,
        &arObject,
        1u,
        nullptr,
        0xFFFFFFFF,
        false,
        true,
        false,
        false,
        nullptr);

    TBO_InstanceData* pPtr = arObject.spInstanceData.pPtr;
    if (pPtr != nullptr && _InterlockedDecrement(&pPtr->refCount) == 0)
    {
        pPtr->dtr_TBO_InstanceData(1);
    }
    return 1;
}
}   // namespace f4m_1409d3ff0
