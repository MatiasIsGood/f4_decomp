// src/f4staging/f4blk_140320000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>

// @f4 0x140323010
namespace f4m_140323010 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c790c8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140323010(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c790c8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140323010

// @f4 0x140323060
namespace f4m_140323060 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

struct TESObjectLIGH;  // src: PDB 1.10.155

void FUN_14031fca0(TESObjectLIGH* self);                      // TESObjectLIGH::~TESObjectLIGH  // src: PDB 1.10.155
void FUN_141b0f2e0(void* cbuffer, void* ptr, bool shouldFree); // MemoryManager::Deallocate  // src: PDB 1.10.155
void FUN_141b0f450(void* cbuffer, unsigned* fence);           // MemoryManager::UpdateInitState  // src: PDB 1.10.155

// TESObjectLIGH::`scalar deleting destructor' (virtual slot 0)  // src: PDB 1.10.155
TESObjectLIGH* FUN_140323060(TESObjectLIGH* self, int flags)
{
    FUN_14031fca0(self);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140323060

// @f4 0x1403230c0
namespace f4m_1403230c0 {
class MemoryManager;
class TESObjectLIGH;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESObjectLIGH* FUN_14031fa70(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESObjectLIGH, static_cast<ENUM_FORM_ID>(34)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESObjectLIGH* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESObjectLIGH* ConcreteFormFactory<TESObjectLIGH, static_cast<ENUM_FORM_ID>(34)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x1c0;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return FUN_14031fa70(storage);
    }
    return nullptr;
}
}   // namespace f4m_1403230c0

// @f4 0x1403231e0
namespace f4m_1403231e0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESObjectLIGH factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESObjectLIGHFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x22);
}
}   // namespace f4m_1403231e0

// @f4 0x1403231f0
namespace f4m_1403231f0 {
class TESObjectLIGHFactory
{
public:
    virtual ~TESObjectLIGHFactory();
    virtual const char* FUN_1403231f0() const;

private:
    const char* formName;
};

const char* TESObjectLIGHFactory::FUN_1403231f0() const
{
    return formName;
}
}   // namespace f4m_1403231f0

// @f4 0x140323200
namespace f4m_140323200 {
struct Obj {
    char m_pad_0x0[0x154];
    unsigned m_value;
};

unsigned FUN_140323200(Obj* self) { return (self->m_value >> 11) & 1; }
}   // namespace f4m_140323200

// @f4 0x140323210
namespace f4m_140323210 {
struct Obj {
    char m_pad_0x0[0x154];
    unsigned m_value;
};

unsigned FUN_140323210(Obj* self) { return (self->m_value >> 19) & 1; }
}   // namespace f4m_140323210

// @f4 0x140323220
namespace f4m_140323220 {
struct Obj {
    char m_pad_0x0[0x154];
    unsigned m_value;
};

unsigned FUN_140323220(Obj* self) { return (self->m_value >> 18) & 1; }
}   // namespace f4m_140323220

// @f4 0x140323230
namespace f4m_140323230 {
struct Obj {
    char m_pad_0x0[0x1b0];
    void* m_value;
};

void* FUN_140323230(Obj* self) { return self->m_value; }
}   // namespace f4m_140323230

// @f4 0x140323240
namespace f4m_140323240 {
struct Obj {
    char m_pad_0x0[0x160];
    float m_value;
};

float FUN_140323240(Obj* self) { return self->m_value; }
}   // namespace f4m_140323240

// @f4 0x140323250
namespace f4m_140323250 {
struct Record_140323250
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char FUN_140323250(const Record_140323250* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 17);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_140323250

// @f4 0x140323260
namespace f4m_140323260 {
struct Record_140323260
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char FUN_140323260(const Record_140323260* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 8);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_140323260

// @f4 0x140323270
namespace f4m_140323270 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESObjectLIGH factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESObjectLIGHFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x3);
}
}   // namespace f4m_140323270

// @f4 0x140323280
namespace f4m_140323280 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_140323280(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140323280

// @f4 0x140323290
namespace f4m_140323290 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, TESObjectLIGH factory object-type argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE FUN_140323290(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(6);
}
}   // namespace f4m_140323290

// @f4 0x1403232a0
namespace f4m_1403232a0 {
struct Obj {
    char m_pad_0x0[0x154];
    unsigned m_value;
};

unsigned FUN_1403232a0(Obj* self) { return (self->m_value >> 12) & 1; }
}   // namespace f4m_1403232a0

// @f4 0x1403232b0
namespace f4m_1403232b0 {
struct Obj {
    char m_pad_0x0[0x154];
    unsigned m_value;
};

unsigned FUN_1403232b0(Obj* self) { return (self->m_value >> 13) & 1; }
}   // namespace f4m_1403232b0

// @f4 0x1403232c0
namespace f4m_1403232c0 {
struct Obj {
    char m_pad_0x0[0x154];
    unsigned m_value;
};

unsigned FUN_1403232c0(Obj* self) { return (self->m_value >> 7) & 1; }
}   // namespace f4m_1403232c0

// @f4 0x1403232d0
namespace f4m_1403232d0 {
struct Obj {
    char m_pad_0x0[0x154];
    unsigned m_value;
};

unsigned FUN_1403232d0(Obj* self) { return (self->m_value >> 8) & 1; }
}   // namespace f4m_1403232d0

// @f4 0x1403232e0
namespace f4m_1403232e0 {
struct Object;

struct Object
{
	char pad00[0x154];
	unsigned int u154;
};



unsigned int FUN_1403232e0(Object* apThis)
{

	return ~(apThis->u154 >> 0xf) & 1;
}
}   // namespace f4m_1403232e0

// @f4 0x1403232f0
namespace f4m_1403232f0 {
struct Obj {
    char m_pad_0x0[0x154];
    unsigned m_value;
};

unsigned FUN_1403232f0(Obj* self) { return (self->m_value >> 14) & 1; }
}   // namespace f4m_1403232f0

// @f4 0x140323300
namespace f4m_140323300 {
struct Obj {
    char m_pad_0x0[0x154];
    unsigned m_value;
};

unsigned FUN_140323300(Obj* self) { return (self->m_value >> 10) & 1; }
}   // namespace f4m_140323300

// @f4 0x140323310
namespace f4m_140323310 {
struct ImageLayout
{
    uint8_t unknown000[0x5c09030];
    uint32_t unknown5c09030[0x200];
    uint32_t unknown5c09830[0x200];
};

extern float DAT_142c4b1dc;
extern float DAT_1436e3a78;
extern ImageLayout DAT_140000000;

void FUN_140323310(float value, uint32_t* firstResult, uint32_t* secondResult)
{
    int32_t index = (int32_t)(DAT_142c4b1dc / DAT_1436e3a78 * value) & 0x1ff;
    *firstResult = DAT_140000000.unknown5c09030[index];
    *secondResult = DAT_140000000.unknown5c09830[index];
}
}   // namespace f4m_140323310

// @f4 0x140323350
namespace f4m_140323350 {
extern float DAT_142c4b1dc;
extern float DAT_1436e3a78;
extern float DAT_145c09030[];

float NiSinQ(float value)
{
    return DAT_145c09030[(int)(DAT_142c4b1dc / DAT_1436e3a78 * value) & 0x1ff];
}
}   // namespace f4m_140323350

// @f4 0x140323380
namespace f4m_140323380 {
// src: reasoned name

extern unsigned char DAT_1458d4f38[];

void* FUN_140323380()
{
    return DAT_1458d4f38;
}
}   // namespace f4m_140323380

// @f4 0x140323390
namespace f4m_140323390 {
struct Obj {
    char m_pad_0x0[0x17c];
    float m_value;
};

float FUN_140323390(Obj* self) { return self->m_value; }
}   // namespace f4m_140323390

// @f4 0x1403233a0
namespace f4m_1403233a0 {
struct Obj {
    char m_pad_0x0[0x1b8];
    void* m_value;
};

void* FUN_1403233a0(Obj* self) { return self->m_value; }
}   // namespace f4m_1403233a0

// @f4 0x1403233b0
namespace f4m_1403233b0 {
// FUN_1403233b0: float getter at offset 0x44.
// src: reasoned â€” movss getter shape.
struct Self1403233b0 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    int pad40;
    float value;
};
float FUN_1403233b0(Self1403233b0* self) { return self->value; }
}   // namespace f4m_1403233b0

// @f4 0x1403233c0
namespace f4m_1403233c0 {
// src: reasoned name

extern unsigned char DAT_1458d4f98[];

void* FUN_1403233c0()
{
    return DAT_1458d4f98;
}
}   // namespace f4m_1403233c0

// @f4 0x1403233d0
namespace f4m_1403233d0 {
// FUN_1403233d0: copies the given three floats (a point) into +0x120.
// src: reasoned (name unknown)
struct Point3_1403233d0 {
    float x;  // 00
    float y;  // 04
    float z;  // 08
};

struct Object_1403233d0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    Point3_1403233d0 point;  // 120

    void FUN_1403233d0(const Point3_1403233d0& a_point);
};

void Object_1403233d0::FUN_1403233d0(const Point3_1403233d0& a_point)
{
    point = a_point;
}
}   // namespace f4m_1403233d0

// @f4 0x1403233f0
namespace f4m_1403233f0 {
struct Object;

struct Object
{
	char pad00[0x17c];
	float f17c;
	float f180;
	float f184;
};



void FUN_1403233f0(Object* apThis, float afArg1, float afArg2, float afArg3)
{
	apThis->f17c = afArg1;
	apThis->f180 = afArg2;
	apThis->f184 = afArg3;
}
}   // namespace f4m_1403233f0

// @f4 0x140323410
namespace f4m_140323410 {
struct Object_140323410
{
    char pad00[0x170];
    float value;                // 0x170

    void FUN_140323410(float v);
};

void Object_140323410::FUN_140323410(float v)
{
    value = v;
}
}   // namespace f4m_140323410

// @f4 0x140323420
namespace f4m_140323420 {
// FUN_140323420: copies the given three floats (a point) into +0x12C.
// src: reasoned (name unknown)
struct Point3_140323420 {
    float x;  // 00
    float y;  // 04
    float z;  // 08
};

struct Object_140323420 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint32_t unk128;  // 128
    Point3_140323420 point;  // 12C

    void FUN_140323420(const Point3_140323420& a_point);
};

void Object_140323420::FUN_140323420(const Point3_140323420& a_point)
{
    point = a_point;
}
}   // namespace f4m_140323420

// @f4 0x140323440
namespace f4m_140323440 {
// FUN_140323440: sets the float at +0x144.
// src: reasoned (name unknown)
struct Object_140323440 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint32_t unk140;  // 140
    float    value;  // 144

    void FUN_140323440(float a_value);
};

void Object_140323440::FUN_140323440(float a_value)
{
    value = a_value;
}
}   // namespace f4m_140323440

// @f4 0x140323450
namespace f4m_140323450 {
// FUN_140323450: sets or clears flag 0x1 of the flags at +0x154.
// src: reasoned (name unknown)
struct Object_140323450 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint32_t unk150;  // 150
    uint32_t flags;  // 154

    void FUN_140323450(bool a_set);
};

void Object_140323450::FUN_140323450(bool a_set)
{
    if (a_set) {
        flags |= 0x1;
    } else {
        flags &= ~0x1u;
    }
}
}   // namespace f4m_140323450

// @f4 0x140323470
namespace f4m_140323470 {
struct FlagHolder_140323470
{
    char pad00[0x18];
    uint32_t flags;     // 0x18

    void FUN_140323470(uint32_t mask, bool set);
};

// Sets or clears the given flag bits.
void FlagHolder_140323470::FUN_140323470(uint32_t mask, bool set)
{
    if (set)
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_140323470

// @f4 0x140323480
namespace f4m_140323480 {
// FUN_140323480: sets the float at +0x174.
// src: reasoned (name unknown)
struct Object_140323480 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint32_t unk170;  // 170
    float    value;  // 174

    void FUN_140323480(float a_value);
};

void Object_140323480::FUN_140323480(float a_value)
{
    value = a_value;
}
}   // namespace f4m_140323480

// @f4 0x140323490
namespace f4m_140323490 {
struct Obj {
    char m_pad_0x0[0x188];
    void* m_value;
};

void FUN_140323490(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_140323490

// @f4 0x1403234a0
namespace f4m_1403234a0 {
// FUN_1403234a0: copies the given three floats (a point) into +0x138.
// src: reasoned (name unknown)
struct Point3_1403234a0 {
    float x;  // 00
    float y;  // 04
    float z;  // 08
};

struct Object_1403234a0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    Point3_1403234a0 point;  // 138

    void FUN_1403234a0(const Point3_1403234a0& a_point);
};

void Object_1403234a0::FUN_1403234a0(const Point3_1403234a0& a_point)
{
    point = a_point;
}
}   // namespace f4m_1403234a0

// @f4 0x1403234c0
namespace f4m_1403234c0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1403234c0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_1403234c0(Owner_1403234c0* p) { return p->value; }
}   // namespace f4m_1403234c0

// @f4 0x1403234d0
namespace f4m_1403234d0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1403234d0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1403234d0

// @f4 0x1403234f0
namespace f4m_1403234f0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1403234f0(void **item);
};

bool HolderStub::FUN_1403234f0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1403234f0

// @f4 0x140323530
namespace f4m_140323530 {
enum OBJECT_TYPE
{
    OBJECT_TYPE_NONE = 0
};

struct ObjectTypeInfo
{
    virtual void VFunc00() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc18() = 0;
    virtual const char* GetLabel() const = 0;
};

void* ObjectType_FindByType(int aeType);

namespace TESObjectUtil
{
// src: PC_PDB_2019 0x140323530
const char* GetObjectLabelByType(OBJECT_TYPE aeType)
{
    const char* label = "UNKNOWN";
    const ObjectTypeInfo* info = static_cast<const ObjectTypeInfo*>(ObjectType_FindByType(static_cast<int>(aeType)));
    if (info)
    {
        label = info->GetLabel();
    }
    return label;
}
}
}   // namespace f4m_140323530

// @f4 0x140323560
namespace f4m_140323560 {
extern char DAT_142c79bc8;

struct VtableObject {
    void* vtable;
};

void FUN_140151e30(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_140323560(VtableObject* object)
{
    FUN_140151e30(object);
    object->vtable = &DAT_142c79bc8;
    return object;
}
}   // namespace f4m_140323560

// @f4 0x140323590
namespace f4m_140323590 {
struct Obj {
    void* m_value;
};

extern "C" char DAT_142c79bc8;
extern "C" void FUN_140152030(Obj*);
void FUN_140323590(Obj* self) { self->m_value = &DAT_142c79bc8; FUN_140152030(self); }
}   // namespace f4m_140323590

// @f4 0x1403235b0
namespace f4m_1403235b0 {
// Reports that this object has no value to give: zero.
int FUN_1403235b0()
{
    return 0;
}
}   // namespace f4m_1403235b0

// @f4 0x1403235c0
namespace f4m_1403235c0 {
// Does nothing (an empty override or callback).
void FUN_1403235c0()
{
}
}   // namespace f4m_1403235c0

// @f4 0x140323630
namespace f4m_140323630 {
struct Owner {
    uint8_t pad0[0xf0];
    void* child;
};

void FUN_1401c85b0(void* child);

void FUN_140323630(void* unused, Owner* owner)
{
    if (owner != nullptr)
    {
        void* child = owner->child;
        if (child != nullptr)
        {
            FUN_1401c85b0(child);
        }
    }
}
}   // namespace f4m_140323630

// @f4 0x140323650
namespace f4m_140323650 {
class TESForm
{
public:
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
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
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
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual bool Unk23();

    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
    uint8_t unk1B;
    uint32_t unk1C;
};

class TESObject : public TESForm
{
public:
    virtual bool IsMarker();
};

class TESModel
{
public:
    // src: PC_PDB_2019 0x1401605e0
    static const char* GetModel(TESForm* form);
    // src: PC_PDB_2019 0x140160560
    static uint32_t GetModelLength(TESForm* form);
};

// src: PC_PDB_2019 0x140323650
bool TESObject::IsMarker()
{
    bool result = (flags >> 23) & 1;
    if (!result)
    {
        switch (formType)
        {
        case 36:
            if (Unk23())
                return true;
            break;
        case 27:
            if (_stricmp(TESModel::GetModel(this), "EditorMarker.NIF") == 0)
                result = true;
            break;
        case 34:
            if (TESModel::GetModelLength(this) == 0)
                result = true;
            break;
        case 9:
        case 18:
        case 19:
        case 49:
            result = true;
            break;
        }
    }
    return result;
}
}   // namespace f4m_140323650

// @f4 0x140323720
namespace f4m_140323720 {
// Tells whether the object is one of the three occlusion marker statics.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class TESObject;
extern TESObject* DAT_1459d6f00;         // the occlusion marker statics
extern TESObject* DAT_1459d6ef8;
extern TESObject* DAT_1459d6f08;

// src: RTTI (TESObject)
class TESObject
{
public:
    bool FUN_140323720() const;

    unsigned char unknown000[0x1A];
    uint8_t formType;                    // src: CommonLibF4 TESForms.h
};

bool TESObject::FUN_140323720() const
{
    return formType == 0x24 && (DAT_1459d6f00 == this || DAT_1459d6ef8 == this || DAT_1459d6f08 == this);
}
}   // namespace f4m_140323720

// @f4 0x140323750
namespace f4m_140323750 {
// Runs a forwardable request with the memory context set to 100 for the duration.

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

struct Request {
    Request() : unk08(0), unk10(0), unk18(0), value(0.0f) {}
    float value;
    void* unk08;
    void* unk10;
    int32_t unk18;
};

void ProcessForwardableRequest(void* target, void* request);

class Forwarder {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V0a();
    virtual void V0b();
    virtual void V0c();
    virtual void V0d();
    virtual void V0e();
    virtual void V0f();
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
    virtual void V1a();
    virtual void V1b();
    virtual void V1c();
    virtual void V1d();
    virtual void V1e();
    virtual void V1f();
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
    virtual void V2a();
    virtual void V2b();
    virtual void V2c();
    virtual void V2d();
    virtual void V2e();
    virtual void V2f();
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
    virtual void V3a();
    virtual void V3b();
    virtual void V3c();
    virtual void V3d();
    virtual void V3e();
    virtual void V3f();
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
    virtual void V4a();
    virtual void V4b();
    virtual void V4c();
    virtual void V4d();
    virtual void V4e();
    virtual void V4f();
    virtual void V50();
    virtual void V51();
    virtual void V52();
    virtual void V53();
    virtual void V54();
    virtual void* GetTarget(int flags);
    bool Run();
};

bool FUN_140323750(Forwarder* self)
{
    ContextSave save(100);
    void* target = self->GetTarget(0);
    Request req;
    ProcessForwardableRequest(target, &req);
    save.Restore();
    return true;
}
}   // namespace f4m_140323750

// @f4 0x1403237d0
namespace f4m_1403237d0 {
class Node_1403237d0;
const char* FUN_141b41fe0(void* fixedString) throw();

class Object_1403237d0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual Node_1403237d0* GetAsNode();      // 0x20
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void* GetNameOwner();             // 0x40

    char pad08[8];
    char name[8];                             // 0x10 (BSFixedString)

};

class Node_1403237d0 : public Object_1403237d0
{
public:
    char pad[0x128 - 0x18];
    Object_1403237d0** children;              // 0x128
    char pad2[2];
    uint16_t childCount;                      // 0x132
    Object_1403237d0* GetAt(uint32_t i) { return children[i]; }
};

Object_1403237d0* FUN_1403237d0(Object_1403237d0* obj, const char* findName);
Object_1403237d0* FUN_1403237d0(Object_1403237d0* obj, const char* findName)
{
    if (obj)
    {
        Node_1403237d0* node = obj->GetAsNode();
        if (node)
        {
            uint32_t i = node->childCount;
            while (i)
            {
                --i;
                Object_1403237d0* found = FUN_1403237d0(node->GetAt(i), findName);
                if (found)
                    return found;
            }
        }
        else if (obj->GetNameOwner())
        {
            const char* s = FUN_141b41fe0(obj->name);
            if (s && !_stricmp(findName, s))
                return obj;
        }
    }
    return 0;
}
}   // namespace f4m_1403237d0

// @f4 0x140323890
namespace f4m_140323890 {
struct Arg1;

struct Arg1
{
	char pad00[0x1a];
	unsigned char u1a;
	char pad1b[0x425];
	unsigned int u440;
};

unsigned __int64 FUN_140da4320(Arg1*);
unsigned __int64 FUN_1405b2ee0(unsigned __int64, unsigned char);
unsigned __int64 FUN_140408360(Arg1*);
unsigned __int64 FUN_14014da10(unsigned __int64, Arg1*);
void FUN_1401605e0(unsigned __int64);

void FUN_140323890(unsigned __int64 auiArg0, Arg1* apArg1)
{
	if (apArg1)
	{
	if ((apArg1->u1a == 0x41 ? apArg1 : 0))
	{
	if (((unsigned char)(apArg1->u440 >> 5) & 1))
	{
	unsigned __int64 r0 = FUN_140da4320(apArg1);
	unsigned __int64 r1 = FUN_1405b2ee0(r0, 1);
	if (r1)
	{
	return;
	}
	}
	}
	unsigned __int64 r2 = FUN_140408360(apArg1);
	if (r2)
	{
	return;
	}
	}
	unsigned __int64 r3 = FUN_14014da10(auiArg0, apArg1);
	if (r3)
	{
	return;
	}
	FUN_1401605e0(auiArg0);
}
}   // namespace f4m_140323890

// @f4 0x140323910
namespace f4m_140323910 {
// The object the formatter names; only the two helpers below touch it.
// src: reasoned name
struct NamedSource;

// The reader's current record id.  src: traced callee
extern "C" const char* FUN_140323890(void* self, void* arg);
// The numeric value that goes with the name.  src: traced callee
extern "C" float FUN_1403f8540(void* arg);

// The engine's printf-like formatter (variadic, own name).  src: traced callee
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// Builds the "<name>.<value>" base string for the source and its argument.
// src: reasoned name (the "%s.%.2f" literal; the string is later completed with a path and extension)
int FUN_140323910(void* self, void* arg, char* buffer)
{
    const char* name = FUN_140323890(self, arg);
    float value = FUN_1403f8540(arg);
    return FormatTextBuffer(buffer, 0x104, "%s.%.2f", name, value);
}
}   // namespace f4m_140323910

// @f4 0x140323970
namespace f4m_140323970 {
class TESObjectREFR;

class TESObject
{
public:
    const char* GetModelFileName(TESObjectREFR* apRef);
    void GetLODFlatFileName(TESObjectREFR* apRef, char* pnewFileName);
};

// src: PC_PDB_2019 0x140323970
void TESObject::GetLODFlatFileName(TESObjectREFR* apRef, char* pnewFileName)
{
    const char* model = GetModelFileName(apRef);
    strcpy_s(pnewFileName, 0x104, "Data\\Meshes\\");
    strcat_s(pnewFileName, 0x104, model);
    size_t len = strlen(pnewFileName);
    strcpy_s(pnewFileName + len - 4, 0x104 - strlen(pnewFileName), "_lod_flat.NIF");
}
}   // namespace f4m_140323970

// @f4 0x140323a00
namespace f4m_140323a00 {
extern "C" __declspec(dllimport) int __stdcall strcpy_s(char*, size_t, const char*);
extern "C" __declspec(dllimport) int __stdcall strcat_s(char*, size_t, const char*);
extern "C" size_t strlen(const char*);

const char* FUN_140323890(void*, void*);

void FUN_140323a00(void* a, void* b, char* buf, bool flag)
{
    const char* name = FUN_140323890(a, b);
    strcpy_s(buf, 0x104, "Data\\Meshes\\");
    strcat_s(buf, 0x104, name);
    if (!flag)
        strcpy_s(&buf[strlen(buf)], 0x104 - strlen(buf), ".Dm");
    else
        strcpy_s(&buf[strlen(buf)], 0x104 - strlen(buf), ".Ds");
}
}   // namespace f4m_140323a00

// @f4 0x140323ac0
namespace f4m_140323ac0 {
class TESObjectREFR {
public:
    float GetScale() const;
};

class TESObject {
public:
    const char* GetModelFileName(TESObjectREFR* apRef);
    void GetScaledDirectionalMaterialFilename(TESObjectREFR* apRef, char* apScaledDirMaterialFilename, bool abSinglePass);
};

int FormatTextBuffer(char* apBuffer, size_t aSize, const char* apFormat, ...);

extern const char DAT_142c7a5d8[];
extern const char DAT_142c7a5dc[];

// src: PC_PDB_2019 0x140323ac0
void TESObject::GetScaledDirectionalMaterialFilename(TESObjectREFR* apRef, char* apScaledDirMaterialFilename, bool abSinglePass)
{
    char pscaledFilename[260];
    const char* pFilename = GetModelFileName(apRef);
    float fScale = apRef->GetScale();
    FormatTextBuffer(pscaledFilename, sizeof(pscaledFilename), "%s.%.2f", pFilename, fScale);
    strcpy_s(apScaledDirMaterialFilename, 260, "Data\\Meshes\\");
    strcat_s(apScaledDirMaterialFilename, 260, pscaledFilename);
    if (!abSinglePass) {
        strcpy_s(apScaledDirMaterialFilename + strlen(apScaledDirMaterialFilename),
                 260 - strlen(apScaledDirMaterialFilename),
                 DAT_142c7a5d8);
    } else {
        strcpy_s(apScaledDirMaterialFilename + strlen(apScaledDirMaterialFilename),
                 260 - strlen(apScaledDirMaterialFilename),
                 DAT_142c7a5dc);
    }
}
}   // namespace f4m_140323ac0
