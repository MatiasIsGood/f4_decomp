// src/f4staging/f4blk_140fc0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <atomic>

// @f4 0x140fc7180
namespace f4m_140fc7180 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class Counted_140fc7180
{
public:
    virtual void slot0();
    virtual void DeleteThis();
    volatile long count;        // 0x08
    uint32_t pad0c;
    virtual void slot2();
    virtual void slot3();
    virtual void* GetTarget();  // slot 4
};

class CountedBase_140fc7180
{
public:
    virtual void slot0();
    virtual void DeleteThis();
    volatile long count;        // 0x08
};

class Info_140fc7180
{
public:
    virtual void slot0();
    virtual void DeleteThis();
    volatile long count;        // 0x08
    unsigned char pad0c[0x28 - 0x0c];
    void* extra;                // 0x28
    virtual void slot2();
    virtual void slot3();
    virtual void* GetTarget();
};

extern void* DAT_1458d0aa8;
extern void* DAT_145ac64f0;
extern void* DAT_146721b70;
void FUN_1427af590(void* owner, Info_140fc7180* info);
void FUN_140d58ae0(void* owner, Info_140fc7180* info);
void FUN_1403f6440(void* target);
void FUN_14280fd90(void* owner, CountedBase_140fc7180* object);

class Holder_140fc7180
{
public:
    void FUN_140fc7180();

    unsigned char pad00;
    unsigned char flag;                 // 0x01
    unsigned char pad02[0x10 - 2];
    Info_140fc7180* first;              // 0x10
    CountedBase_140fc7180* second;      // 0x18
    CountedBase_140fc7180* third;       // 0x20
};

void Holder_140fc7180::FUN_140fc7180()
{
    if (first) {
        FUN_1427af590(DAT_1458d0aa8, first);
        if (first->extra)
            FUN_140d58ae0(DAT_145ac64f0, first);
        if (flag)
            FUN_1403f6440(first->GetTarget());
    }
    Info_140fc7180* a = first;
    if (a) {
        first = 0;
        if (AtomicDecrement(&a->count) == 0)
            a->DeleteThis();
    }
    if (third) {
        FUN_14280fd90(DAT_146721b70, third);
        CountedBase_140fc7180* c = third;
        if (c) {
            third = 0;
            if (AtomicDecrement(&c->count) == 0)
                c->DeleteThis();
        }
    }
    CountedBase_140fc7180* p3 = third;
    if (p3 && AtomicDecrement(&p3->count) == 0)
        p3->DeleteThis();
    CountedBase_140fc7180* p2 = second;
    if (p2 && AtomicDecrement(&p2->count) == 0)
        p2->DeleteThis();
    Info_140fc7180* p1 = first;
    if (p1 && AtomicDecrement(&p1->count) == 0)
        p1->DeleteThis();
}
}   // namespace f4m_140fc7180

// @f4 0x140fc7270
namespace f4m_140fc7270 {
struct Object;
struct Localm28;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

struct Localm28
{
	float f0;
	char pad04[0x4];
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
	char pad1c[0x4];
};

extern float DAT_1458d08b4;
void FUN_141d8d020(unsigned __int64);
void FUN_140fc7460(Object*, unsigned __int64, unsigned int);
void FUN_140fc7950(Object*);
void FUN_141ba6b50(unsigned __int64);
void FUN_141ba3be0(unsigned __int64, void*);

void FUN_140fc7270(Object* apThis, unsigned __int64 auiArg1)
{
	Localm28 kLocalm28;
	unsigned __int64 v0 = apThis->u10;
	if (v0)
	{
	FUN_141d8d020(v0);
	FUN_140fc7460(apThis, auiArg1, 0);
	FUN_140fc7950(apThis);
	FUN_141ba6b50(apThis->u10);
	unsigned __int64 v1 = apThis->u10;
	float v2 = DAT_1458d08b4 - 0.033f;
	kLocalm28.u8 = 0;
	kLocalm28.u10 = 1;
	kLocalm28.f0 = v2;
	kLocalm28.u18 = 0;
	FUN_141ba3be0(v1, &kLocalm28);
	unsigned __int64 v3 = apThis->u10;
	float v4 = DAT_1458d08b4;
	kLocalm28.f0 = v4;
	FUN_141ba3be0(v3, &kLocalm28);
	}
}
}   // namespace f4m_140fc7270

// @f4 0x140fc7320
namespace f4m_140fc7320 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
    uint8_t pad3[0x1];
    float m4;
    float m8;
    uint8_t padc[0x4];
    Object2* m10;
    uint8_t pad18[0x10];
    Object4* m28;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void* vf45(bool);
};

struct Object3
{
    uint8_t pad0[0x40];
    int m40;
};

struct Object4
{
    uint8_t pad0[0xf8];
    int mf8;
};

extern void* DAT_1458e2a30;
extern float DAT_1438457d0;
extern void* DAT_1458ceb28;
extern void* DAT_1459d6fd0;
void FUN_1403f62f0(void*, int);
void FUN_1403f6440(void*);
void FUN_140fc7460(Object*, void*, unsigned char);
void FUN_140fc7a30(Object*, int);
unsigned char FUN_14124e7f0(void*, int);

void FUN_140fc7320(Object* apArg1, float apArg2, void* apArg3)
{
    if (apArg1->m10 == 0)
    {
        return;
    }
    FUN_140fc7460(apArg1, apArg3, 1);
    apArg1->m10->vf45((apArg1->m0 == 0));
    unsigned char value4;
    if (apArg3 != 0 && apArg3 == DAT_1459d6fd0 && FUN_14124e7f0(DAT_1458ceb28, 0) != 0)
    {
        value4 = 1;
    }
    else
    {
        value4 = 0;
    }
    if (apArg1->m0 != 0)
    {
        if (apArg1->m1 == 0)
        {
            void* result4 = apArg1->m10->vf4();
            FUN_1403f62f0(result4, value4);
            apArg1->m1 = 1;
        }
    }
    if (apArg1->m0 == 0 && apArg1->m1 != 0)
    {
        void* result6 = apArg1->m10->vf4();
        FUN_1403f6440(result6);
        apArg1->m1 = 0;
    }
    if (apArg1->m2 != 0)
    {
        FUN_140fc7a30(apArg1, value4);
    }
    float value11 = apArg2;
    Object3* settings = (Object3*)DAT_1458e2a30;
    if (settings->m40 == 1 && DAT_1438457d0 > 0.0f)
    {
        value11 = apArg2 / DAT_1438457d0;
    }
    apArg1->m4 = apArg1->m4 - value11;
    if (apArg1->m0 != 0)
    {
        float value13 = apArg1->m8 - value11;
        apArg1->m8 = value13;
        if (value13 > 0.0f)
        {
            return;
        }
        Object4* value12 = apArg1->m28;
        int value14 = value12->mf8;
        (*(int*)&apArg1->m4) = 0x3dcccccd;
        apArg1->m0 = 0;
        (*(int*)&apArg1->m8) = value14;
        apArg1->m2 = 1;
    }
}
}   // namespace f4m_140fc7320

// @f4 0x140fc7920
namespace f4m_140fc7920 {
__m128 FUN_140fc7920(uint64_t arg1)
{
    const float value1 = *reinterpret_cast<const float*>(arg1 + 0x4);
    if (!(!(_mm_cvtss_f32(_mm_setzero_ps()) >= value1))) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
        *reinterpret_cast<uint8_t*>(arg1) = 1;
        *reinterpret_cast<uint8_t*>(arg1 + 0x2) = 1;
        const uint32_t value5 = *reinterpret_cast<const uint32_t*>(value2 + 0xf8);
        *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value5;
        return _mm_setzero_ps();
    }
    return _mm_setzero_ps();
}
}   // namespace f4m_140fc7920

// @f4 0x140fc7950
namespace f4m_140fc7950 {
struct SpawnContext;
struct SpawnParent;
struct SpawnTemplate;

struct SpawnedObject {
    virtual void Destroy();
    virtual void DeleteThis();

    long referenceCount;
    unsigned char referenceState[0x172];
    bool pendingActivation;
};

struct SpawnedObjectPtr {
    SpawnedObject* object;

    void Release()
    {
        SpawnedObject* value = object;
        if (value && _InterlockedDecrement(&value->referenceCount) == 0)
            value->DeleteThis();
    }

    void Set(SpawnedObject* value)
    {
        SpawnedObject* old = object;
        if (old != value)
        {
            if (value)
                _InterlockedIncrement(&value->referenceCount);
            object = value;
            if (old && _InterlockedDecrement(&old->referenceCount) == 0)
                old->DeleteThis();
        }
    }
};

struct SpawnSource {
    unsigned char sourceState[0xd8];
    SpawnContext* context;
};

struct SpawnRequest {
    unsigned char requestState[0x10];
    SpawnTemplate* objectTemplate;
    SpawnParent* owner;
    SpawnedObjectPtr spawned;
    SpawnSource* source;

    void FUN_140fc7950(SpawnParent*);
};

extern float DAT_145b5b6d0;
extern float DAT_1437928f8;

SpawnedObject* FUN_140320a60(SpawnContext* context, SpawnParent* owner, SpawnTemplate* objectTemplate,
    bool createEnabled, bool persistent, bool deferred, SpawnedObjectPtr* secondary,
    float placementOffset, bool canDuplicate);

void SpawnRequest::FUN_140fc7950(SpawnParent*)
{
    if (DAT_145b5b6d0 >= DAT_1437928f8)
        return;

    SpawnTemplate* form = objectTemplate;
    if (!form)
        return;

    SpawnContext* context = source->context;
    if (!context)
        return;

    SpawnedObjectPtr secondary = { 0 };
    spawned.Set(FUN_140320a60(context, 0, form, true, false, false, &secondary, 0.0f, false));

    SpawnedObject* created = secondary.object;
    if (created)
        created->pendingActivation = true;
    secondary.Release();
}
}   // namespace f4m_140fc7950

// @f4 0x140fc7a30
namespace f4m_140fc7a30 {
struct Vec3
{
    float x;
    float y;
    float z;

    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct Object2;

struct Object
{
    bool bEnabled;
    uint8_t pad1[0x1f];
    Object2* spLight;
};

struct Object2
{
    uint8_t pad0[0xa0];
    Vec3 pos;
    uint8_t padac[0x98];
    float m144;
};

extern float DAT_145c08e30;
extern float DAT_145c08e34;
extern float DAT_145c08e38;
extern void* DAT_146721b70;
extern float DAT_142c48d60;

void* FUN_142811700(void*, void*);
Object2* FUN_14280f280(void*, void*, unsigned char);

void FUN_140fc7a30(Object* apThis, bool abPlayerAdjust)
{
    if (apThis->spLight == nullptr)
    {
        return;
    }

    if (abPlayerAdjust)
    {
        apThis->spLight->pos = Vec3(DAT_145c08e30 + apThis->spLight->pos.x,
                                    DAT_145c08e34 + apThis->spLight->pos.y,
                                    DAT_145c08e38 + apThis->spLight->pos.z);
    }

    if (apThis->bEnabled)
    {
        if (FUN_142811700(DAT_146721b70, apThis->spLight) == nullptr)
        {
            FUN_14280f280(DAT_146721b70, apThis->spLight, (unsigned char)1);
        }
    }

    apThis->spLight->m144 = apThis->bEnabled ? DAT_142c48d60 : 0.0f;
}
}   // namespace f4m_140fc7a30

// @f4 0x140fc7b00
namespace f4m_140fc7b00 {
uint64_t FUN_14280fd90(uint64_t, uint64_t);
class DispatchInterface140fc7b00_3d {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern uint64_t DAT_146721b70;

void FUN_140fc7b00(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    if (value1 == 0) {
        return;
    }
    const uint64_t value2 = DAT_146721b70;
    FUN_14280fd90(value2, value1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    if (value4 == 0) {
        return;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = 0;
    const uint32_t atomicValue6 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value4 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue6 != 0) {
        return;
    }
    reinterpret_cast<DispatchInterface140fc7b00_3d*>(value4)->Invoke();
    return;
}
}   // namespace f4m_140fc7b00

// @f4 0x140fc7c00
namespace f4m_140fc7c00 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140fc7c00(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140fc7c00

// @f4 0x140fc7c30
namespace f4m_140fc7c30 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140fc7c30(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140fc7c30

// @f4 0x140fc7c60
namespace f4m_140fc7c60 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140fc7c60(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fc7c60

// @f4 0x140fc7ce0
namespace f4m_140fc7ce0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140fc7ce0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fc7ce0

// @f4 0x140fc7d70
namespace f4m_140fc7d70 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140fc7d70 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140fc7d70 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140fc7d70* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140fc7d70* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140fc7d70(void* context, Entry140fc7d70** item)
{
    EntryManager140fc7d70* manager = DAT_1438ccfd0;
    Entry140fc7d70* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140fc7d70

// @f4 0x140fc7dc0
namespace f4m_140fc7dc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140fc7dc0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140fc7dc0

// @f4 0x140fc7e40
namespace f4m_140fc7e40 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140fc7e40(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140fc7e40

// @f4 0x140fc7e60
namespace f4m_140fc7e60 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_140fc7e60(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140fc7e60

// @f4 0x140fc7f10
namespace f4m_140fc7f10 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140fc7f10(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140fc7f10

// @f4 0x140fc7f50
namespace f4m_140fc7f50 {
void FUN_1400115b0(void* apArg1);

int FUN_140fc7f50(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140fc7f50

// @f4 0x140fc7f90
namespace f4m_140fc7f90 {
struct Form_140fc7f90
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140fc7f90
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140fc7f90** form);

struct Functor_140fc7f90
{
    const uint8_t* formType;
    Collector_140fc7f90** collector;

    uint32_t operator()(Form_140fc7f90** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140fc7f90(Functor_140fc7f90* self, Form_140fc7f90** form)
{
    return (*self)(form);
}
}   // namespace f4m_140fc7f90
