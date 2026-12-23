// src/f4staging/f4blk_141230000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14123d000
namespace f4m_14123d000 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14123d000(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14123d000

// @f4 0x14123d080
namespace f4m_14123d080 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14123d080(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14123d080

// @f4 0x14123d110
namespace f4m_14123d110 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14123d110(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14123d110

// @f4 0x14123d130
namespace f4m_14123d130 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_14123d130(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14123d130

// @f4 0x14123d180
namespace f4m_14123d180 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry14123d180 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager14123d180 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager14123d180* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry14123d180* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_14123d180(void* context, Entry14123d180** item)
{
    EntryManager14123d180* manager = DAT_1438ccfd0;
    Entry14123d180* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_14123d180

// @f4 0x14123d1d0
namespace f4m_14123d1d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14123d1d0(ManagedObject* const& object)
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
}   // namespace f4m_14123d1d0

// @f4 0x14123d2a0
namespace f4m_14123d2a0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14123d2a0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14123d2a0

// @f4 0x14123d2f0
namespace f4m_14123d2f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14123d2f0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14123d2f0

// @f4 0x14123d340
namespace f4m_14123d340 {
// Returns the current time factor.  src: traced callee
extern "C" float FUN_14123b7b0();

// Blends the two factors.  src: symbol (?LerpByFactor@@YAMMMM@Z)
float LerpByFactor(float fFrom, float fTo, float fFactor);

// Applies the blended factor.  src: traced callee
extern "C" float FUN_141b12e50(float fTarget, float fValue);

// The end factor.  src: data in the executable (3.0f)
extern "C" const float DAT_1437219e0;
// The start factor.  src: data in the executable (12.0f)
extern "C" const float DAT_1437219f8;

// Blends the time factor and applies it.  src: reasoned name
float FUN_14123d340()
{
    float fTime = FUN_14123b7b0();
    float fBlended = LerpByFactor(fTime, DAT_1437219f8, DAT_1437219e0);

    return FUN_141b12e50(DAT_1437219e0, fBlended);
}
}   // namespace f4m_14123d340

// @f4 0x14123d380
namespace f4m_14123d380 {
char* FUN_140dfcb30(void* object);
float FUN_14123ba30(float value, float low, float high);
extern float DAT_143721a10;
extern float DAT_143721a28;

// src: reasoned name (passes the float at offset 0xC4 of the object FUN_140dfcb30 returns, with the two global limits
// DAT_143721a10 and DAT_143721a28, on to FUN_14123ba30).
float FUN_14123d380(void* object)
{
    return FUN_14123ba30(*reinterpret_cast<float*>(FUN_140dfcb30(object) + 0xC4), DAT_143721a10, DAT_143721a28);
}
}   // namespace f4m_14123d380

// @f4 0x14123d3b0
namespace f4m_14123d3b0 {
char* FUN_140dfcb30(void* object);
float FUN_14123ba30(float value, float low, float high);
extern float DAT_143721a70;
extern float DAT_143721a88;

// src: reasoned name (passes the float at offset 0xC0 of the object FUN_140dfcb30 returns, with the two global limits
// DAT_143721a70 and DAT_143721a88, on to FUN_14123ba30).
float FUN_14123d3b0(void* object)
{
    return FUN_14123ba30(*reinterpret_cast<float*>(FUN_140dfcb30(object) + 0xC0), DAT_143721a70, DAT_143721a88);
}
}   // namespace f4m_14123d3b0

// @f4 0x14123d3e0
namespace f4m_14123d3e0 {
extern "C" void* FUN_140dfcb30();
extern "C" float FUN_14123ba30(float a, float b, float t);
extern "C" float FUN_141b12e50(float a, float b);
extern "C" float DAT_143721a58;
extern "C" float DAT_143721a40;

extern "C" float FUN_14123d3e0()
{
    void* obj = FUN_140dfcb30();
    float t = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(obj) + 0xCC);
    float v = FUN_14123ba30(t, DAT_143721a40, DAT_143721a58);
    return FUN_141b12e50(DAT_143721a40, v);
}
}   // namespace f4m_14123d3e0

// @f4 0x14123d420
namespace f4m_14123d420 {
extern "C" void* FUN_140dfcb30();
extern "C" float FUN_14123ba30(float a, float b, float t);
extern "C" float FUN_141b12e50(float a, float b);
extern "C" float DAT_143721b30;
extern "C" float DAT_143721b18;

extern "C" float FUN_14123d420()
{
    void* obj = FUN_140dfcb30();
    float t = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(obj) + 0xCC);
    float v = FUN_14123ba30(t, DAT_143721b18, DAT_143721b30);
    return FUN_141b12e50(DAT_143721b18, v);
}
}   // namespace f4m_14123d420

// @f4 0x14123d460
namespace f4m_14123d460 {
char* FUN_140dfcb30(void* object);
float FUN_14123ba30(float value, float low, float high);
extern float DAT_143721b78;
extern float DAT_143721b90;

// src: reasoned name (passes the float at offset 0xC8 of the object FUN_140dfcb30 returns, with the two global limits
// DAT_143721b78 and DAT_143721b90, on to FUN_14123ba30).
float FUN_14123d460(void* object)
{
    return FUN_14123ba30(*reinterpret_cast<float*>(FUN_140dfcb30(object) + 0xC8), DAT_143721b78, DAT_143721b90);
}
}   // namespace f4m_14123d460

// @f4 0x14123d490
namespace f4m_14123d490 {
extern "C" void* FUN_140dfcb30();
extern "C" float FUN_14123ba30(float a, float b, float c);
extern "C" float FUN_141b12e50(float a, float b);
extern "C" float DAT_143721bc0;
extern "C" float DAT_143721ba8;

extern "C" float FUN_14123d490()
{
    void* obj = FUN_140dfcb30();
    float xmm0 = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(obj) + 0xd0);
    float result = FUN_14123ba30(xmm0, DAT_143721ba8, DAT_143721bc0);
    return FUN_141b12e50(DAT_143721ba8, result);
}
}   // namespace f4m_14123d490

// @f4 0x14123d4d0
namespace f4m_14123d4d0 {
char* FUN_140dfcb30(void* object);
float FUN_14123ba30(float value, float low, float high);
extern float DAT_143721bd8;
extern float DAT_143721bf0;

// src: reasoned name (passes the float at offset 0xD4 of the object FUN_140dfcb30 returns, with the two global limits
// DAT_143721bd8 and DAT_143721bf0, on to FUN_14123ba30).
float FUN_14123d4d0(void* object)
{
    return FUN_14123ba30(*reinterpret_cast<float*>(FUN_140dfcb30(object) + 0xD4), DAT_143721bd8, DAT_143721bf0);
}
}   // namespace f4m_14123d4d0

// @f4 0x14123d500
namespace f4m_14123d500 {
float LerpByFactor(float value, float from, float factor);

extern const float DAT_143721c08;
extern const float DAT_143721c20;

struct Settings_14123d500
{
    uint8_t unk00[0xd8];
    float   unkD8; // 0xd8
};

Settings_14123d500* FUN_140dfcb30();
float FUN_141b12e50(float a, float b);

float FUN_14123d500()
{
    Settings_14123d500* settings = FUN_140dfcb30();
    return FUN_141b12e50(DAT_143721c08, LerpByFactor(settings->unkD8, DAT_143721c08, DAT_143721c20));
}
}   // namespace f4m_14123d500

// @f4 0x14123d540
namespace f4m_14123d540 {
char* FUN_140dfcb30(void* object);
float FUN_14123ba30(float value, float low, float high);
extern float DAT_143721c98;
extern float DAT_143721cb0;

// src: reasoned name (passes the float at offset 0xDC of the object FUN_140dfcb30 returns, with the two global limits
// DAT_143721c98 and DAT_143721cb0, on to FUN_14123ba30).
float FUN_14123d540(void* object)
{
    return FUN_14123ba30(*reinterpret_cast<float*>(FUN_140dfcb30(object) + 0xDC), DAT_143721c98, DAT_143721cb0);
}
}   // namespace f4m_14123d540

// @f4 0x14123d580
namespace f4m_14123d580 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14123d580(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14123d580

// @f4 0x14123d600
namespace f4m_14123d600 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14123d600(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14123d600

// @f4 0x14123d690
namespace f4m_14123d690 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14123d690(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14123d690

// @f4 0x14123d6b0
namespace f4m_14123d6b0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_14123d6b0(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14123d6b0

// @f4 0x14123d700
namespace f4m_14123d700 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry14123d700 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager14123d700 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager14123d700* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry14123d700* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_14123d700(void* context, Entry14123d700** item)
{
    EntryManager14123d700* manager = DAT_1438ccfd0;
    Entry14123d700* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_14123d700

// @f4 0x14123d750
namespace f4m_14123d750 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14123d750(ManagedObject* const& object)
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
}   // namespace f4m_14123d750

// @f4 0x14123d820
namespace f4m_14123d820 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14123d820(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14123d820

// @f4 0x14123d870
namespace f4m_14123d870 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14123d870(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14123d870

// @f4 0x14123d8c0
namespace f4m_14123d8c0 {
extern float DAT_143721e18;
extern float DAT_143721e30;

float LerpByFactor(float, float, float);
float FUN_14123b7b0();

float FUN_14123d8c0()
{
    return LerpByFactor(FUN_14123b7b0(), DAT_143721e18, DAT_143721e30);
}
}   // namespace f4m_14123d8c0

// @f4 0x14123d9a0
namespace f4m_14123d9a0 {
extern float DAT_143721ea8;
extern float DAT_143721ec0;

float LerpByFactor(float, float, float);
float FUN_14123b7b0();

float FUN_14123d9a0()
{
    return LerpByFactor(FUN_14123b7b0(), DAT_143721ea8, DAT_143721ec0);
}
}   // namespace f4m_14123d9a0

// @f4 0x14123d9d0
namespace f4m_14123d9d0 {
struct Actor;
struct MagicItem;

extern float DAT_143721ed8;
extern float DAT_143721ef0;

float FUN_14123b7b0(Actor* apActor, MagicItem const* apMagic);
float FUN_141b12e50(float lo, float hi);
float LerpByFactor(float a, float b, float t);

// src: PC_PDB_2019 0x14123d9d0
struct CombatAIFormulas {
    static float CalcCastOffensiveConcentrationMagicCastTime(Actor* apActor, MagicItem const* apMagic);
};

float CombatAIFormulas::CalcCastOffensiveConcentrationMagicCastTime(Actor* apActor, MagicItem const* apMagic)
{
    float base = FUN_14123b7b0(apActor, apMagic);
    float lerped = LerpByFactor(base, DAT_143721ed8, DAT_143721ef0);
    float rnd = FUN_141b12e50(DAT_143721ed8, lerped);
    void const* const* vtable = *reinterpret_cast<void const* const* const*>(apMagic);
    float extra = reinterpret_cast<float (*)(void const*)>(vtable[120])(apMagic);
    return rnd + extra;
}
}   // namespace f4m_14123d9d0

// @f4 0x14123da30
namespace f4m_14123da30 {
extern float DAT_143721f08;
extern float DAT_143721f20;

float FUN_14123b7b0();
float LerpByFactor(float a, float b, float factor);
float FUN_141b12e50(float a, float b);

struct AnimData_14123da30 {
    void* vtable;
};

struct VTable_14123da30 {
    void* unk00[0x3c0 / 8];
    float (*getFloat)(AnimData_14123da30* obj);
};

float FUN_14123da30(float unused, AnimData_14123da30* anim)
{
    float start = FUN_14123b7b0();
    float blended = LerpByFactor(start, DAT_143721f20, DAT_143721f08);
    float target = FUN_141b12e50(DAT_143721f08, blended);
    VTable_14123da30* vtable = (VTable_14123da30*)anim->vtable;
    float current = vtable->getFloat(anim);
    float diff = target - current;
    if (diff > DAT_143721f08)
        return diff;
    return DAT_143721f08;
}
}   // namespace f4m_14123da30

// @f4 0x14123daa0
namespace f4m_14123daa0 {
// src: PC_PDB_2019 0x14123daa0
// CombatAIFormulas::CalcRestorePercentage

struct Actor;
struct ActorValueInfo;

// Minimal view of the actor-value singleton: only the field this function reads.
struct ActorValueSingleton {
    char reserved[0xd8];
    const ActorValueInfo* currentValue;
};

extern "C" {
    float FUN_14123b710(Actor* apActor, const ActorValueInfo* apActorValue);
    ActorValueSingleton* FUN_14006b1f0(void);
    float FUN_14123ba30(float a, float b, float c);
    extern float DAT_143722028;
    extern float DAT_143722040;
}

float FUN_14123daa0(Actor* apActor, const ActorValueInfo* apActorValue)
{
    float defensiveMult = FUN_14123b710(apActor, apActorValue);
    ActorValueSingleton* values = FUN_14006b1f0();
    if (values->currentValue == apActorValue) {
        return FUN_14123ba30(defensiveMult, DAT_143722028, DAT_143722040);
    }
    return 0.0f;
}
}   // namespace f4m_14123daa0

// @f4 0x14123db00
namespace f4m_14123db00 {
char* FUN_14006b1f0();
extern float DAT_143722058;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
float FUN_14123db00(char* arg0)
{
    char* result1 = FUN_14006b1f0();
    char* value2 = *reinterpret_cast<char**>((result1 + 0xD8));
    if (value2 == arg0) {
        float value3 = DAT_143722058;
        return value3;
    }
    return 0.0f;
}
}   // namespace f4m_14123db00

// @f4 0x14123db50
namespace f4m_14123db50 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14123db50(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14123db50

// @f4 0x14123dbd0
namespace f4m_14123dbd0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14123dbd0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14123dbd0

// @f4 0x14123dc50
namespace f4m_14123dc50 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14123dc50(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14123dc50

// @f4 0x14123dce0
namespace f4m_14123dce0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14123dce0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14123dce0

// @f4 0x14123dd00
namespace f4m_14123dd00 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_14123dd00(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14123dd00

// @f4 0x14123dd50
namespace f4m_14123dd50 {
// State word of an animation database entry. // src: PDB 1.10.155
struct AnimDBEntry
{
    char Reserved[0xC];
    volatile uint32_t Ctrl;
};

extern unsigned __int64 DAT_1438ccfd0;

extern "C" void FUN_1400041b0(void* aDatabase, AnimDBEntry* aEntry);

// Force-loads the animation entry when its control word is in the pending state.
// src: PDB 1.10.155 (lambda_6e4da15c6c8bdc9c5aba3c7e03f4c376::operator())
char FUN_14123dd50(void* aHandle, AnimDBEntry** aEntryPtr)
{
    (void)aHandle;
    AnimDBEntry* entry = *aEntryPtr;
    unsigned __int64 databasePtr = DAT_1438ccfd0;
    uint32_t state = entry->Ctrl & 0x70000000u;
    state += 0xF0000000u;
    if ((state & 0xEFFFFFFFu) == 0)
    {
        FUN_1400041b0((void*)(databasePtr + 0x100), entry);
        (void)entry->Ctrl;
    }
    return 1;
}
}   // namespace f4m_14123dd50

// @f4 0x14123dda0
namespace f4m_14123dda0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14123dda0(ManagedObject* const& object)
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
}   // namespace f4m_14123dda0

// @f4 0x14123de00
namespace f4m_14123de00 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry14123de00 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager14123de00 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager14123de00* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry14123de00* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_14123de00(void* context, Entry14123de00** item)
{
    EntryManager14123de00* manager = DAT_1458cd0a0;
    Entry14123de00* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_14123de00

// @f4 0x14123de50
namespace f4m_14123de50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14123de50(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14123de50

// @f4 0x14123df20
namespace f4m_14123df20 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14123df20(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14123df20

// @f4 0x14123df70
namespace f4m_14123df70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14123df70(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14123df70
