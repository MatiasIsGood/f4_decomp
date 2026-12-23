// src/f4staging/f4blk_140e10000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <cstdint>

// @f4 0x140e17040
namespace f4m_140e17040 {
// Stand-in declarations for engine types referenced by this lambda.
class TBO_InstanceData;

class ExtraDataList {
public:
    TBO_InstanceData* GetInstanceData() const;
};

class TESEnchantableForm;

struct ExtraDataHolder {
    unsigned char padding[0x18];
    ExtraDataList* extraData;
    ExtraDataList* GetExtraData() const { return extraData; }
};

struct EnchantTarget {
    TESEnchantableForm* form;
    ExtraDataHolder* holder;
    ExtraDataList* GetExtraData() const { return holder->extraData; }
};

struct EnchantingVisitor {
};

void FUN_140e18390(TESEnchantableForm* form, ExtraDataList* extra,
                   TBO_InstanceData* instance, EnchantingVisitor* visitor);

bool HasIndexedStackActivity(const void* object, unsigned int index);

struct OuterLambda;

int FUN_140e17040(OuterLambda* self, EnchantTarget* target) {
    if (HasIndexedStackActivity(target, 0)) {
        TBO_InstanceData* instance = target->GetExtraData()->GetInstanceData();
        EnchantingVisitor visitor;
        FUN_140e18390(target->form, target->GetExtraData(), instance, &visitor);
    }
    return 1;
}
}   // namespace f4m_140e17040

// @f4 0x140e170a0
namespace f4m_140e170a0 {
// The ownership test.  src: traced callee
extern "C" bool FUN_1401a6c20(void* obj, uint32_t idx);

// The bound-object getter.  src: traced callee
extern "C" void* FUN_14008a430(void* p);

// The enchantment application.  src: traced callee
extern "C" void FUN_140e18530(void* a1, void* a2, void* a3, void* a4);

// The object held by the owner.  src: reasoned name
struct Node {
    uint8_t m_pad000[0x18];
    void* m_pField18;   // +0x18
};

// The owner.  src: reasoned name
struct Obj {
    void* m_pField0;    // +0x00
    Node* m_pField8;    // +0x08
};

// Applies the enchantment when the owner holds the object.  src: reasoned name
int FUN_140e170a0(void* self, Obj* obj)
{
    if (FUN_1401a6c20(obj, 0))
    {
        void* arg = obj->m_pField8->m_pField18;
        void* r = FUN_14008a430(arg);
        void* out;
        FUN_140e18530(obj->m_pField0, obj->m_pField8->m_pField18, r, &out);
    }

    return 1;
}
}   // namespace f4m_140e170a0

// @f4 0x140e17100
namespace f4m_140e17100 {
struct Object;
struct Arg1;
struct Type2_0;
class Type3_0;

struct Object
{
	Type2_0* p0;
};

struct Arg1
{
	char pad00[0x18];
	unsigned int u18;
};

struct Type2_0
{
	Type3_0* p0;
};

class Type3_0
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
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual void V140();
	virtual void V141();
	virtual void V142();
	virtual void V143();
	virtual void V144();
	virtual void V145();
	virtual void V146();
	virtual void V147();
	virtual void V148();
	virtual void V149();
	virtual void V150();
	virtual void V151();
	virtual void V152();
	virtual void V153();
	virtual void V154();
	virtual void V155();
	virtual void V156();
	virtual void V157();
	virtual void V158();
	virtual void V159();
	virtual void V160();
	virtual void V161();
	virtual void V162();
	virtual void V163();
	virtual void V164();
	virtual void V165();
	virtual void V166();
	virtual void V167();
	virtual void V168();
	virtual void V169();
	virtual void V170();
	virtual void V171();
	virtual void V172();
	virtual void V173();
	virtual void V174();
	virtual void V175();
	virtual void V176();
	virtual void V177();
	virtual void V178();
	virtual void V179();
	virtual void V180();
	virtual void V181();
	virtual void V182();
	virtual void V183();
	virtual void V184();
	virtual void V185();
	virtual void V186();
	virtual void V187();
	virtual void V188();
	virtual void V189();
	virtual void V190();
	virtual void V191();
	virtual void V192();
	virtual void V193();
	virtual void V194();
	virtual void V195();
	virtual void V196();
	virtual void V197();
	virtual void V198();
	virtual void V199();
	virtual void V200();
	virtual void V201();
	virtual void V202();
	virtual void V203();
	virtual void V204();
	virtual void V205();
	virtual void V206();
	virtual void V207();
	virtual void V208();
	virtual void V209();
	virtual void V210();
	virtual void V211();
	virtual void V212();
	virtual void V213();
	virtual void V214();
	virtual void V215();
	virtual void V216();
	virtual void V217();
	virtual void V218();
	virtual void V219();
	virtual void V220();
	virtual void V221();
	virtual void V222();
	virtual void V223();
	virtual void V224();
	virtual void V225();
	virtual void V226();
	virtual void V227();
	virtual void V228();
	virtual void V229();
	virtual void V230();
	virtual void V231();
	virtual void V232();
	virtual void V233();
	virtual void V234();
	virtual void V235();
	virtual void V236();
	virtual void V237();
	virtual void V238();
	virtual void V239(Arg1*, unsigned int);
};



unsigned int FUN_140e17100(Object* apThis, Arg1* apArg1)
{
	apThis->p0->p0->V239(apArg1, apArg1->u18);
	return 1;
}
}   // namespace f4m_140e17100

// @f4 0x140e17150
namespace f4m_140e17150 {
struct EntryFilter140e17150 { const uint8_t* acceptedType; void*** receiver; };
void FUN_1400115b0(void* receiver, const void* const* entry);

int FUN_140e17150(const EntryFilter140e17150* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        FUN_1400115b0(**self->receiver, entry);
    }
    return 1;
}
}   // namespace f4m_140e17150

// @f4 0x140e171f0
namespace f4m_140e171f0 {
struct Object;
struct Arg1;
struct Type2_0;
struct Type3_0;
struct Type4_8;
struct Type5_0;
class Type6_0;

struct Object
{
	Type2_0* p0;
	Type4_8* p8;
};

struct Arg1
{
	Type3_0* p0;
	char pad08[0x10];
	unsigned int u18;
};

struct Type2_0
{
	unsigned char u0;
};

struct Type3_0
{
	char pad00[0x1a];
	unsigned char u1a;
};

struct Type4_8
{
	Type5_0* p0;
};

struct Type5_0
{
	Type6_0* p0;
};

class Type6_0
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
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual void V140();
	virtual void V141();
	virtual void V142();
	virtual void V143();
	virtual void V144();
	virtual void V145();
	virtual void V146();
	virtual void V147();
	virtual void V148();
	virtual void V149();
	virtual void V150();
	virtual void V151();
	virtual void V152();
	virtual void V153();
	virtual void V154();
	virtual void V155();
	virtual void V156();
	virtual void V157();
	virtual void V158();
	virtual void V159();
	virtual void V160();
	virtual void V161();
	virtual void V162();
	virtual void V163();
	virtual void V164();
	virtual void V165();
	virtual void V166();
	virtual void V167();
	virtual void V168();
	virtual void V169();
	virtual void V170();
	virtual void V171();
	virtual void V172();
	virtual void V173();
	virtual void V174();
	virtual void V175();
	virtual void V176();
	virtual void V177();
	virtual void V178();
	virtual void V179();
	virtual void V180();
	virtual void V181();
	virtual void V182();
	virtual void V183();
	virtual void V184();
	virtual void V185();
	virtual void V186();
	virtual void V187();
	virtual void V188();
	virtual void V189();
	virtual void V190();
	virtual void V191();
	virtual void V192();
	virtual void V193();
	virtual void V194();
	virtual void V195();
	virtual void V196();
	virtual void V197();
	virtual void V198();
	virtual void V199();
	virtual void V200();
	virtual void V201();
	virtual void V202();
	virtual void V203();
	virtual void V204();
	virtual void V205();
	virtual void V206();
	virtual void V207();
	virtual void V208();
	virtual void V209();
	virtual void V210();
	virtual void V211();
	virtual void V212();
	virtual void V213();
	virtual void V214();
	virtual void V215();
	virtual void V216();
	virtual void V217();
	virtual void V218();
	virtual void V219();
	virtual void V220();
	virtual void V221();
	virtual void V222();
	virtual void V223();
	virtual void V224();
	virtual void V225();
	virtual void V226();
	virtual void V227();
	virtual void V228();
	virtual void V229();
	virtual void V230();
	virtual void V231();
	virtual void V232();
	virtual void V233();
	virtual void V234();
	virtual void V235();
	virtual void V236();
	virtual void V237();
	virtual void V238();
	virtual void V239(Arg1*, unsigned int, Type3_0*);
};



unsigned int FUN_140e171f0(Object* apThis, Arg1* apArg1)
{
	Type3_0* v0 = apArg1->p0;
	if (apArg1->p0->u1a == (unsigned char)apThis->p0->u0)
	{
	apThis->p8->p0->p0->V239(apArg1, apArg1->u18, v0);
	}
	return 1;
}
}   // namespace f4m_140e171f0

// @f4 0x140e172e0
namespace f4m_140e172e0 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int FUN_140e172e0(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace f4m_140e172e0

// @f4 0x140e17330
namespace f4m_140e17330 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140e17330(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140e17330

// @f4 0x140e17380
namespace f4m_140e17380 {
// An engine array of 8-byte elements (pointers): the heap block, then the element count.  src: modding community (layout)
class BSTPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    int32_t GetItemIndex(void* const& item, uint32_t startIndex) const;
};

// Index of the first element equal to item at or after startIndex, or -1.  src: reasoned name
int32_t BSTPointerArray::GetItemIndex(void* const& item, uint32_t startIndex) const
{
    int32_t index = -1;
    for (uint32_t i = startIndex; i < size && index == -1; ++i) {
        if (static_cast<void**>(data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140e17380

// @f4 0x140e173d0
namespace f4m_140e173d0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140e173d0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140e173d0

// @f4 0x140e17420
namespace f4m_140e17420 {
uint32_t FUN_140e17420(uint8_t* arr, const uint64_t* key, uint32_t start)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 16);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = start; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx;
}
}   // namespace f4m_140e17420

// @f4 0x140e17480
namespace f4m_140e17480 {
typedef uint64_t _Elem_140e17480;
struct _SmallArr_140e17480 {
    uint32_t capFlags;
    uint32_t pad04;
    union {
        _Elem_140e17480 inlineBuf[1];
        _Elem_140e17480* heapPtr;
    };
    uint32_t size;

    int32_t Find(const uint64_t* key) {
        int32_t idx = -1;
        for (uint32_t i = 0; i < size && idx == -1; ++i) {
            _Elem_140e17480* data = (capFlags & 0x80000000) ? inlineBuf : heapPtr;
            if (data[i] == *key) {
                idx = i;
            }
        }
        return idx;
    }
};

// Scans inline-or-heap array storage linearly for *key and returns its index or -1.
// src: reasoned name
int32_t FindKey_140e17480(_SmallArr_140e17480* arr, const uint64_t* key) {
    return arr->Find(key);
}
}   // namespace f4m_140e17480

// @f4 0x140e174e0
namespace f4m_140e174e0 {
struct EffectItem;

// One active effect held by a smart pointer.  // src: PDB 1.10.155
struct ActiveEffect
{
    ActiveEffect* vtbl;
    char pad08[0x48];
    EffectItem* pEffect;   // +0x50
    char pad58[0x2C];
    union
    {
        volatile unsigned int uiFlags;  // +0x84
        struct
        {
            unsigned int padFlagsLow : 8;
            unsigned int bBoundItemEffect : 1;  // bit 8 of uiFlags
            unsigned int padFlagsHigh : 23;
        };
    };
};

// BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>  // src: PDB 1.10.155
struct ActiveEffectSmartPtr
{
    ActiveEffect* pPtr;
};

// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct ActiveEffectArray
{
    ActiveEffectSmartPtr* pBuffer;  // +0x00
    unsigned __int64 reserved;      // +0x08
    unsigned int iSize;             // +0x10
};

// Visitor that decides whether a worn enchantment can still be cast.  // src: PDB 1.10.155
struct CanCastWornEnchantmentVisitor
{
    EffectItem* pToEquip;  // +0x00
    bool bCanCast;         // +0x08
};

// BSContainer::ForEachResult (BSVisit::BSVisitControl)  // src: PDB 1.10.155
enum ForEachResult
{
    kStop = 0,
    kContinue = 1,
};

extern "C"
{
    // MagicSystem::CheckBoundItemEffects  // src: PDB 1.10.155
    bool FUN_14007ba40(EffectItem* apEffectToEquip, EffectItem* apEffect);
}

// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<CanCastWornEnchantmentVisitor>
// src: PC_PDB_2019 0x140e174e0
ForEachResult FUN_140e174e0(ActiveEffectArray* this_, CanCastWornEnchantmentVisitor& functor)
{
    ActiveEffectSmartPtr* pBuffer;
    if (this_->iSize == 0)
        pBuffer = nullptr;
    else
        pBuffer = this_->pBuffer;

    ActiveEffectSmartPtr* end;
    if (this_->iSize == 0)
        end = nullptr;
    else
        end = this_->pBuffer + this_->iSize;

    if (pBuffer != end)
    {
        ForEachResult result;
        do
        {
            ActiveEffect* pEffect = pBuffer->pPtr;
            functor.bCanCast = pEffect == nullptr
                || (static_cast<unsigned char>(pEffect->uiFlags >> 8) & 1) == 0
                || !FUN_14007ba40(functor.pToEquip, pEffect->pEffect);
            result = functor.bCanCast ? kContinue : kStop;
            if (result != kContinue)
                break;
            ++pBuffer;
        } while (pBuffer != end);
        return result;
    }
    return kContinue;
}
}   // namespace f4m_140e174e0

// @f4 0x140e17590
namespace f4m_140e17590 {
class TESObjectREFR;

void FUN_140e174e0(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140e17590();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140e17590()
{
    unk18++;
    FUN_140e174e0(this);
    unk18--;
}
}   // namespace f4m_140e17590

// @f4 0x140e175b0
namespace f4m_140e175b0 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_140e199e0(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_140e175b0(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_140e199e0(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140e175b0

// @f4 0x140e17620
namespace f4m_140e17620 {
class TESObjectREFR;

void FUN_140e175b0(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140e17620();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140e17620()
{
    unk18++;
    FUN_140e175b0(this);
    unk18--;
}
}   // namespace f4m_140e17620

// @f4 0x140e17640
namespace f4m_140e17640 {
class MagicItem;
class TESBoundObject;
class EnchantmentItem;

class Actor
{
public:
    bool CanCastWornEnchantment(EnchantmentItem* apEnchantment);
};

class MagicCaster
{
public:
    void CastWornEnchantment(MagicItem* apItem, TESBoundObject* apTarget, bool abFlag);
};

namespace BSContainer
{
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct CastWornFunctor
{
    Actor* actor;
    MagicCaster** caster;
    TESBoundObject** target;

    BSContainer::ForEachResult operator()(EnchantmentItem* apEnchantment) const
    {
        if (apEnchantment && actor->CanCastWornEnchantment(apEnchantment))
            (*caster)->CastWornEnchantment((MagicItem*)apEnchantment, *target, true);
        return BSContainer::kContinue;
    }
};

struct EnchantmentArray
{
    EnchantmentItem** data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;

    EnchantmentItem** begin() { return size == 0 ? 0 : data; }
    EnchantmentItem** end() { return size == 0 ? 0 : data + size; }

    BSContainer::ForEachResult FUN_140e17640(const CastWornFunctor& functor);
};

// src: PC_PDB_2019 0x140e17640
BSContainer::ForEachResult EnchantmentArray::FUN_140e17640(const CastWornFunctor& functor)
    {
        EnchantmentItem** it = begin();
        EnchantmentItem** last = end();
        for (; it != last; ++it)
        {
            if (functor(*it) == BSContainer::kStop)
                break;
        }
        return BSContainer::kContinue;
    }
}   // namespace f4m_140e17640

// @f4 0x140e176d0
namespace f4m_140e176d0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class EnchantmentItem
{
public:
    void** vtable;
};

typedef int (*EnchantmentPredicate)(EnchantmentItem*);
extern void FUN_140078140(EnchantmentItem* item);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* ptr) : current(ptr) {}
        T& operator*() const { return *current; }
        iterator& operator++()
        {
            ++current;
            return *this;
        }
        bool operator!=(const iterator& other) const { return current != other.current; }

        T* current;
    };

    iterator begin() { return iterator(size == 0 ? 0 : (T*)data); }
    iterator end() { return iterator(size == 0 ? 0 : (T*)data + size); }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& functor);
};

struct PreloadEnchantmentsFunctor_140e176d0
{
    BSContainer::ForEachResult operator()(EnchantmentItem* item) const
    {
        if (item)
        {
            if (!(*reinterpret_cast<EnchantmentPredicate**>(item))[0x348 / 8](item))
            {
                if (!(*reinterpret_cast<EnchantmentPredicate**>(item))[0x358 / 8](item))
                    FUN_140078140(item);
            }
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140e176d0
template <>
template <>
BSContainer::ForEachResult BSTArray<EnchantmentItem*, BSTArrayHeapAllocator>::ForEach<PreloadEnchantmentsFunctor_140e176d0>(const PreloadEnchantmentsFunctor_140e176d0& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace f4m_140e176d0

// @f4 0x140e17750
namespace f4m_140e17750 {
struct Ref_140e17750
{
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual void Unk0e();
    virtual void Unk0f();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1a();
    virtual void Unk1b();
    virtual void Unk1c();
    virtual void Unk1d();
    virtual void Unk1e();
    virtual void Unk1f();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2a();
    virtual void Unk2b();
    virtual void Unk2c();
    virtual void Unk2d();
    virtual void Unk2e();
    virtual void Unk2f();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3a();
    virtual void Unk3b();
    virtual void Unk3c();
    virtual void Unk3d();
    virtual void Unk3e();
    virtual void Unk3f();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4a();
    virtual void Unk4b();
    virtual void Unk4c();
    virtual void Unk4d();
    virtual void Unk4e();
    virtual void Unk4f();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5a();
    virtual void Unk5b();
    virtual void Unk5c();
    virtual void Unk5d();
    virtual void Unk5e();
    virtual void Unk5f();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual int Check348();
    virtual void Unk6a();
    virtual int Check358();
};

struct Visitor_140e17750
{
    bool* found;
};

struct List_140e17750
{
    Ref_140e17750** data;       // 0x00
    uint32_t pad08[2];
    uint32_t size;              // 0x10

    Ref_140e17750** begin() { return size == 0 ? 0 : data; }
    Ref_140e17750** end() { return size == 0 ? 0 : data + size; }
};

int FUN_140e17750(List_140e17750* list, Visitor_140e17750* visitor)
{
    Ref_140e17750** it = list->begin();
    Ref_140e17750** last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        Ref_140e17750* ref = *it;
        if (ref && !ref->Check348() && !ref->Check358())
            *visitor->found = true;
        result = *visitor->found == false;
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140e17750

// @f4 0x140e17800
namespace f4m_140e17800 {
struct Intermediate_140e17800
{
    uint8_t unk00[0x18];
    void* unk18;
};

struct ElementPair_140e17800
{
    void* first;
    Intermediate_140e17800* second;
};

struct PairArray_140e17800
{
    ElementPair_140e17800* data;
    uint8_t unk08[8];
    uint32_t count;
};

bool FUN_1401a6c20(void* item, int arg);
void* FUN_14008a430(void* target);
void FUN_140e18390(void* first, void* target, void* result, void* local);

int FUN_140e17800(PairArray_140e17800* array)
{
    ElementPair_140e17800* end = 0;
    ElementPair_140e17800* begin = end;
    if (array->count != 0)
    {
        begin = array->data;
        end = begin + array->count;
    }
    for (ElementPair_140e17800* pair = begin; pair != end; ++pair)
    {
        if (FUN_1401a6c20(pair, 0))
        {
            Intermediate_140e17800* pSecond = pair->second;
            void* pTarget = pSecond->unk18;
            void* result = FUN_14008a430(pTarget);
            uint32_t local;
            FUN_140e18390(pair->first, pair->second->unk18, result, &local);
        }
    }
    return 1;
}
}   // namespace f4m_140e17800

// @f4 0x140e17880
namespace f4m_140e17880 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140e17880 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140e17880* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140e17880* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140e17880 {
    explicit ReadLockGuard140e17880(ReadWriteLock140e17880* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140e17880() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140e17880* lock;
};

struct Collection140e17880 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140e17880 lock;  // 78

    void FUN_140e17880(void* argument);
};
// Work on the items with `argument`.
void FUN_140e17800(void* items, void* argument) throw();

// Run FUN_140e17800 on the items under the read lock.
void Collection140e17880::FUN_140e17880(void* argument)
{
    ReadLockGuard140e17880 guard(&lock);
    FUN_140e17800(items, argument);
}
}   // namespace f4m_140e17880

// @f4 0x140e178d0
namespace f4m_140e178d0 {
// addr: 0x140e178d0
// src: reasoned from PC_PDB_2019 0x140e178d0, BSTArray of EquippedItem ForEach with an equip lambda

struct TESForm_140e178d0 {
    char pad00[0x1a];
    unsigned char formType;
};

struct EquippedItem_140e178d0 {
    TESForm_140e178d0* item;
    char pad08[0x10];
    unsigned int equipIndex;
    char pad1c[0xc];
};

struct Equipper_140e178d0 {
    virtual void Fn00();
};

struct EquipFunctor_140e178d0 {
    unsigned char* formType;
    Equipper_140e178d0*** target;
};

struct EquippedItemArray_140e178d0 {
    EquippedItem_140e178d0* data;
    unsigned int capacity;
    unsigned int pad0c;
    unsigned int size;
};

typedef void (*EquipCall_140e178d0)(Equipper_140e178d0*, EquippedItem_140e178d0*, unsigned int);

int FUN_140e178d0(EquippedItemArray_140e178d0* self, EquipFunctor_140e178d0& functor)
{
    EquippedItem_140e178d0* it = 0;
    if (self->size) it = self->data;
    EquippedItem_140e178d0* end = 0;
    if (self->size) end = self->data + self->size;
    for (; it != end; ++it) {
        if (it->item->formType == *functor.formType) {
            Equipper_140e178d0* obj = **functor.target;
            EquipCall_140e178d0 fn = (EquipCall_140e178d0)(*(void***)obj)[0x778 / 8];
            fn(obj, it, it->equipIndex);
        }
    }
    return 1;
}
}   // namespace f4m_140e178d0

// @f4 0x140e17960
namespace f4m_140e17960 {
// Each element is tested against two values carried by the caller's context.
int FUN_140e18120(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int FUN_140e17960(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = FUN_140e18120(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140e17960

// @f4 0x140e179e0
namespace f4m_140e179e0 {
struct FUN_140e179e0_Target
{
    void*    key;   // 0x00
    uint8_t  unk08[0x10];
    void*    unk18; // 0x18
};

struct FUN_140e179e0_Entry
{
    bool FUN_1401a6c20(int32_t mode);
    void FUN_140e18ea0(FUN_140e179e0_Target* target);

    void*    key;   // 0x00
    uint64_t unk08;
};

enum FUN_140e179e0_Result
{
    kStop = 0,
    kContinue = 1
};

// The visitor: merges matching active entries into the target, and stops once the target is filled.
struct FUN_140e179e0_Visitor
{
    FUN_140e179e0_Target* target;

    FUN_140e179e0_Result operator()(FUN_140e179e0_Entry* entry) const
    {
        if (entry->FUN_1401a6c20(0))
        {
            FUN_140e179e0_Target* t = target;
            if (entry->key == t->key)
                entry->FUN_140e18ea0(t);
            return t->unk18 == NULL ? kContinue : kStop;
        }
        return kContinue;
    }
};

// Reasoned: an array of entries visited in order.
struct FUN_140e179e0_Array
{
    FUN_140e179e0_Entry* data;  // 0x00
    uint64_t             unk08;
    uint32_t             size;  // 0x10

    FUN_140e179e0_Result FUN_140e179e0(FUN_140e179e0_Visitor& visitor);
};

FUN_140e179e0_Result FUN_140e179e0_Array::FUN_140e179e0(FUN_140e179e0_Visitor& visitor)
{
    FUN_140e179e0_Entry* it = size == 0 ? NULL : data;
    FUN_140e179e0_Entry* end = size == 0 ? NULL : data + size;
    FUN_140e179e0_Result result = kContinue;
    for (; it != end; ++it)
    {
        result = visitor(it);
        if (result != kContinue)
            break;
    }
    return result;
}
}   // namespace f4m_140e179e0

// @f4 0x140e17a90
namespace f4m_140e17a90 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140e17a90 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140e17a90* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140e17a90* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140e17a90 {
    explicit ReadLockGuard140e17a90(ReadWriteLock140e17a90* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140e17a90() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140e17a90* lock;
};

struct Collection140e17a90 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140e17a90 lock;  // 78

    void FUN_140e17a90(void* argument);
};
// Work on the items with `argument`.
void FUN_140e179e0(void* items, void* argument) throw();

// Run FUN_140e179e0 on the items under the read lock.
void Collection140e17a90::FUN_140e17a90(void* argument)
{
    ReadLockGuard140e17a90 guard(&lock);
    FUN_140e179e0(items, argument);
}
}   // namespace f4m_140e17a90

// @f4 0x140e17ae0
namespace f4m_140e17ae0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class MagicItem
{
public:
    void Unload(bool abUnload);
    void** vtable;
};

typedef int (*MagicItemPredicate)(MagicItem*);
extern void FUN_140078340(MagicItem* item, bool abUnload);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* ptr) : current(ptr) {}
        T& operator*() const { return *current; }
        iterator& operator++()
        {
            ++current;
            return *this;
        }
        bool operator!=(const iterator& other) const { return current != other.current; }

        T* current;
    };

    iterator begin() { return iterator(size == 0 ? 0 : (T*)data); }
    iterator end() { return iterator(size == 0 ? 0 : (T*)data + size); }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& functor);
};

struct UnloadMagicItemsFunctor_140e17ae0
{
    BSContainer::ForEachResult operator()(MagicItem* item) const
    {
        if (item)
        {
            if (!(*reinterpret_cast<MagicItemPredicate**>(item))[0x348 / 8](item))
            {
                if (!(*reinterpret_cast<MagicItemPredicate**>(item))[0x358 / 8](item))
                    FUN_140078340(item, true);
            }
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140e17ae0
template <>
template <>
BSContainer::ForEachResult BSTArray<MagicItem*, BSTArrayHeapAllocator>::ForEach<UnloadMagicItemsFunctor_140e17ae0>(const UnloadMagicItemsFunctor_140e17ae0& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace f4m_140e17ae0

// @f4 0x140e17b60
namespace f4m_140e17b60 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class EnchantmentItem
{
public:
    void** vtable;
};

class MagicCaster
{
public:
    void** vtable;
};

class TESBoundObject
{
public:
    void* data;
};

typedef MagicCaster* (*MagicCasterVFunc)(MagicCaster*, int);

extern void FUN_140c63450(MagicCaster* caster, EnchantmentItem* item, TESBoundObject* object, bool abUnk);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* ptr) : current(ptr) {}
        T& operator*() const { return *current; }
        iterator& operator++()
        {
            ++current;
            return *this;
        }
        bool operator!=(const iterator& other) const { return current != other.current; }

        T* current;
    };

    iterator begin() { return iterator(size == 0 ? 0 : (T*)data); }
    iterator end() { return iterator(size == 0 ? 0 : (T*)data + size); }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& functor);
};

struct CastWornEnchantmentsFunctor_140e17b60
{
    MagicCaster* caster;
    TESBoundObject** object;

    BSContainer::ForEachResult operator()(EnchantmentItem* item) const
    {
        if (item)
        {
            MagicCasterVFunc* vtable = *reinterpret_cast<MagicCasterVFunc**>(caster);
            MagicCaster* result = vtable[0x3e0 / 8](caster, 3);
            FUN_140c63450(result, item, *object, false);
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140e17b60
template <>
template <>
BSContainer::ForEachResult BSTArray<EnchantmentItem*, BSTArrayHeapAllocator>::ForEach<CastWornEnchantmentsFunctor_140e17b60>(const CastWornEnchantmentsFunctor_140e17b60& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace f4m_140e17b60

// @f4 0x140e17bf0
namespace f4m_140e17bf0 {
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_a16fca6a6410193e689a996a95c7f097> >
// src: PC_PDB_2019 0x140e17bf0
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

class TBO_InstanceData;
class TESBoundObject;
class TESForm;

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
};

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        char pad[0x18];
        ExtraDataList* pExtra; // +0x18
    };
    bool IsEquipped(unsigned int auiStackIndex) const;
    TESForm* pObject;
    Stack* pStackData;
};

class MagicTarget
{
public:
    void Dispel(TESBoundObject* apObject, bool abForce);
};

struct InnerLambda_140e17bf0
{
    InnerLambda_140e17bf0(bool* p) : pbFound(p) {}
    bool* pbFound;
};

void FUN_140e18460(TESForm* apForm, ExtraDataList* apExtra, TBO_InstanceData* apInstance, const InnerLambda_140e17bf0& arFunctor); // TESEnchantableForm::ForEachEnchantingOnForm<...>

struct Captures_140e17bf0
{
    MagicTarget* pTarget;
    bool bForce;
};

struct Lambda_140e17bf0
{
    Captures_140e17bf0* pCaptures;
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        if (arItem.IsEquipped(0))
        {
            Captures_140e17bf0* pc = pCaptures;
            bool bFound = false;
            const ExtraDataList* pExtra = arItem.pStackData->pExtra;
            TBO_InstanceData* pInstance = pExtra->GetInstanceData();
            ExtraDataList* pExtra2 = arItem.pStackData->pExtra;
            InnerLambda_140e17bf0 inner(&bFound);
            FUN_140e18460(arItem.pObject, pExtra2, pInstance, inner);
            if (bFound)
                pc->pTarget->Dispel((TESBoundObject*)arItem.pObject, pc->bForce);
        }
        return BSContainer::kContinue;
    }
};

template <class T> class Array_140e17bf0 : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T* begin() const { return size == 0 ? NULL : (T*)data; }
    T* end() const { return size == 0 ? NULL : (T*)data + size; }
    template <class F> BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (const T* it = begin(), *last = end(); it != last; ++it)
        {
            result = functor(*it);
            if (result != BSContainer::kContinue)
                break;
        }
        return result;
    }
};

template BSContainer::ForEachResult Array_140e17bf0<BGSInventoryItem>::ForEach<Lambda_140e17bf0>(const Lambda_140e17bf0&) const;
}   // namespace f4m_140e17bf0

// @f4 0x140e17ca0
namespace f4m_140e17ca0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140e17ca0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140e17ca0* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140e17ca0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140e17ca0 {
    explicit ReadLockGuard140e17ca0(ReadWriteLock140e17ca0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140e17ca0() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140e17ca0* lock;
};

struct Collection140e17ca0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140e17ca0 lock;  // 78

    void FUN_140e17ca0(void* argument);
};
// Work on the items with `argument`.
void FUN_140e17bf0(void* items, void* argument) throw();

// Run FUN_140e17bf0 on the items under the read lock.
void Collection140e17ca0::FUN_140e17ca0(void* argument)
{
    ReadLockGuard140e17ca0 guard(&lock);
    FUN_140e17bf0(items, argument);
}
}   // namespace f4m_140e17ca0

// @f4 0x140e17cf0
namespace f4m_140e17cf0 {
namespace BSContainer {
enum ForEachResult {
    Stop = 0,
    Continue = 1
};
}

// EnchantmentItem's vtable is large; only these two slots are read here.  // src: PDB 1.10.155
class EnchantmentItem {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf0a(); virtual void vf0b();
    virtual void vf0c(); virtual void vf0d(); virtual void vf0e(); virtual void vf0f();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13();
    virtual void vf14(); virtual void vf15(); virtual void vf16(); virtual void vf17();
    virtual void vf18(); virtual void vf19(); virtual void vf1a(); virtual void vf1b();
    virtual void vf1c(); virtual void vf1d(); virtual void vf1e(); virtual void vf1f();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
    virtual void vf24(); virtual void vf25(); virtual void vf26(); virtual void vf27();
    virtual void vf28(); virtual void vf29(); virtual void vf2a(); virtual void vf2b();
    virtual void vf2c(); virtual void vf2d(); virtual void vf2e(); virtual void vf2f();
    virtual void vf30(); virtual void vf31(); virtual void vf32(); virtual void vf33();
    virtual void vf34(); virtual void vf35(); virtual void vf36(); virtual void vf37();
    virtual void vf38(); virtual void vf39(); virtual void vf3a(); virtual void vf3b();
    virtual void vf3c(); virtual void vf3d(); virtual void vf3e(); virtual void vf3f();
    virtual void vf40(); virtual void vf41(); virtual void vf42(); virtual void vf43();
    virtual void vf44(); virtual void vf45(); virtual void vf46(); virtual void vf47();
    virtual void vf48(); virtual void vf49(); virtual void vf4a(); virtual void vf4b();
    virtual void vf4c(); virtual void vf4d(); virtual void vf4e(); virtual void vf4f();
    virtual void vf50(); virtual void vf51(); virtual void vf52(); virtual void vf53();
    virtual void vf54(); virtual void vf55(); virtual void vf56(); virtual void vf57();
    virtual void vf58(); virtual void vf59(); virtual void vf5a(); virtual void vf5b();
    virtual void vf5c(); virtual void vf5d(); virtual void vf5e(); virtual void vf5f();
    virtual void vf60(); virtual void vf61(); virtual void vf62(); virtual void vf63();
    virtual void vf64(); virtual void vf65(); virtual void vf66(); virtual void vf67();
    virtual void vf68();
    virtual int GetCastingType();
    virtual void vf6a();
    virtual int GetDelivery();
};

struct CastFunctor {
    bool* retval;
    void* actor;
};

struct EnchantmentArray {
    EnchantmentItem** items;
    void* allocator;
    uint32_t count;

    EnchantmentItem** first() const {
        if (count == 0)
            return nullptr;
        return items;
    }
    EnchantmentItem** last() const {
        if (count == 0)
            return nullptr;
        return items + count;
    }
};

bool FUN_140e12560(void* actor, EnchantmentItem* item);  // Actor::CanCastWornEnchantment

BSContainer::ForEachResult FUN_140e17cf0(const EnchantmentArray* array, const CastFunctor* functor)
{
    EnchantmentItem** begin = array->first();
    EnchantmentItem** end = array->last();

    if (begin != end) {
        BSContainer::ForEachResult result;
        do {
            EnchantmentItem* item;
            if (((unsigned long long)begin & 1) == 0)
                item = *begin;
            else
                item = *begin;
            if (item && item->GetCastingType() == 0 && item->GetDelivery() == 0)
                *functor->retval = FUN_140e12560(functor->actor, item);

            result = *functor->retval ? BSContainer::Continue : BSContainer::Stop;
            if (result != BSContainer::Continue)
                break;
            ++begin;
        } while (begin != end);
        return result;
    }

    return BSContainer::Continue;
}
}   // namespace f4m_140e17cf0

// @f4 0x140e17db0
namespace f4m_140e17db0 {
class TESBoundObject;
class TBO_InstanceData;

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T* begin()
    {
        T* first = nullptr;
        if (size) first = static_cast<T*>(data);
        return first;
    }
    T* end()
    {
        T* last = nullptr;
        if (size) last = static_cast<T*>(data) + size;
        return last;
    }
};

template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }
    T* get() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        char pad00[0x18];
        BSTSmartPointer<ExtraDataList> extra;  // 18
    };

    TESBoundObject* object;  // 00
    BSTSmartPointer<Stack> stackData;        // 08
};

bool HasIndexedStackActivity(const void* item, uint32_t stackIndex);
void FUN_140e18530(TESBoundObject* object, ExtraDataList* extra, TBO_InstanceData* instance, uint32_t* result);

int FUN_140e17db0(BSTArray<BGSInventoryItem>& items)
{
    for (BGSInventoryItem& item : items) {
        if (HasIndexedStackActivity(&item, 0)) {
            TBO_InstanceData* instance = item.stackData->extra->GetInstanceData();
            uint32_t result;
            FUN_140e18530(item.object, item.stackData->extra.get(), instance, &result);
        }
    }
    return 1;
}
}   // namespace f4m_140e17db0

// @f4 0x140e17e30
namespace f4m_140e17e30 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140e17e30 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140e17e30* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140e17e30* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140e17e30 {
    explicit ReadLockGuard140e17e30(ReadWriteLock140e17e30* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140e17e30() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140e17e30* lock;
};

struct Collection140e17e30 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140e17e30 lock;  // 78

    void FUN_140e17e30(void* argument);
};
// Work on the items with `argument`.
void FUN_140e17db0(void* items, void* argument) throw();

// Run FUN_140e17db0 on the items under the read lock.
void Collection140e17e30::FUN_140e17e30(void* argument)
{
    ReadLockGuard140e17e30 guard(&lock);
    FUN_140e17db0(items, argument);
}
}   // namespace f4m_140e17e30

// @f4 0x140e17e80
namespace f4m_140e17e80 {
// Runs a check on every object in a small array, stopping at the first one that does not return 1.

struct SmallArray {
    uint32_t capacity;  // +0x00, top bit set when the items are stored inline
    uint32_t pad;
    void* data;         // +0x08, the items themselves when inline
    uint32_t size;      // +0x10

    uint32_t IsInline() const { return capacity >> 31; }
    void** Data() { return IsInline() ? (void**)&data : (void**)data; }
    void** begin() { return size == 0 ? 0 : Data(); }
    void** end() { return size == 0 ? 0 : Data() + size; }
};

int FUN_140c68c20(void* context, void* object);

int FUN_140e17e80(SmallArray* array, void* context)
{
    void** it = array->begin();
    void** last = array->end();
    int result = 1;
    for (; it != last; ++it) {
        result = FUN_140c68c20(context, *it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140e17e80

// @f4 0x140e17f10
namespace f4m_140e17f10 {
// Forward declarations
class CastPermanentMagicFunctor;
class SpellItem;

// SpellItemArray: BSTArray<SpellItem*, BSTArrayHeapAllocator> layout  src: PDB 1.10.155
class SpellItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    SpellItem** begin() const
    {
        SpellItem** p = nullptr;
        if (size != 0) {
            p = static_cast<SpellItem**>(data);
        }
        return p;
    }

    SpellItem** end() const
    {
        SpellItem** p = nullptr;
        if (size != 0) {
            p = static_cast<SpellItem**>(data) + size;
        }
        return p;
    }
};

int __fastcall FUN_140c68c20(CastPermanentMagicFunctor* pFunctor, SpellItem* pItem);

// BSTArray<SpellItem*, BSTArrayHeapAllocator>::ForEach<CastPermanentMagicFunctor>  // src: PDB 1.10.155
int __fastcall FUN_140e17f10(SpellItemArray* pArray,
                             CastPermanentMagicFunctor* pFunctor)
{
    int result = 1;
    for (SpellItem** it = pArray->begin(), **itEnd = pArray->end(); it != itEnd; ++it)
    {
        result = FUN_140c68c20(pFunctor, *it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140e17f10

// @f4 0x140e17f80
namespace f4m_140e17f80 {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<const T> begin() const { return BSTArrayIterator<const T>(size == 0 ? 0 : static_cast<const T*>(this->data)); }
    BSTArrayIterator<const T> end() const { return BSTArrayIterator<const T>(size == 0 ? 0 : static_cast<const T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const;
};

class TESBoundObject;
class ExtraDataList;

// src: PC_PDB_2019 (class and member names).  Reasoned layout of a stack.
class BGSInventoryItem {
public:
    class Stack {
    public:
        enum {
            kFlag_EquippedMask = 7
        };

        bool IsEquippedInSlot(unsigned int auiSlot) const { return (usFlags & (1 << auiSlot)) != 0; }

        uint8_t unk00[0x10];
        Stack* pNextStack;
        ExtraDataList* pExtra;
        unsigned int uiCount;
        uint16_t usFlags;
    };

    unsigned int SumStackCounts() const;

    TESBoundObject* pObject;
    Stack* pStackData;
};

class TBO_InstanceData;
class TESForm;

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    TBO_InstanceData* GetInstanceData() const;
};

// src: PC_PDB_2019 (class and field names)
struct BGSObjectInstance {
    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

// src: PC_PDB_2019 (class and field names)
struct BGSInventoryEquipSlotIndex {
    unsigned int uiIndex;
};

// src: PC_PDB_2019 (class and field names)
class FindEquippedExtraFunctor {
public:
    BSContainer::ForEachResult VisitStack(const BGSInventoryItem::Stack& arStack)
    {
        const TBO_InstanceData* pWanted = Object.pInstanceData;
        if (arStack.pExtra->GetInstanceData() == pWanted && arStack.IsEquippedInSlot(SlotIndex.uiIndex)) {
            pExtra = arStack.pExtra;
        }
        return pExtra ? BSContainer::Stop : BSContainer::Continue;
    }

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
    {
        BSContainer::ForEachResult result = BSContainer::Continue;
        if (arItem.pObject == reinterpret_cast<TESBoundObject*>(Object.pObject)) {
            BSContainer::ForEachResult eStackResult = BSContainer::Continue;
            BGSInventoryItem::Stack* pStack = arItem.pStackData;
            while (eStackResult == BSContainer::Continue) {
                if (!pStack) {
                    break;
                }
                eStackResult = VisitStack(*pStack);
                pStack = pStack->pNextStack;
            }
            result = BSContainer::Stop;
        }
        return result;
    }

    BGSObjectInstance Object;
    BGSInventoryEquipSlotIndex SlotIndex;
    const ExtraDataList* pExtra;
};

// src: PC_PDB_2019 0x140e17f80
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    auto current = begin();
    const auto last = end();
    while (current != last) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
        ++current;
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach(FindEquippedExtraFunctor&) const;
}   // namespace f4m_140e17f80
