// src/f4staging/f4blk_140310000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140313020
namespace f4m_140313020 {
class MemoryManager;
class TESEffectShader;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESEffectShader* FUN_1403110f0(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESEffectShader, static_cast<ENUM_FORM_ID>(88)> {
public:
    virtual TESEffectShader* FUN_140313020();
};

// src: RTTI identifies the form factory specialization.
TESEffectShader* ConcreteFormFactory<TESEffectShader, static_cast<ENUM_FORM_ID>(88)>::FUN_140313020()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x130;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return FUN_1403110f0(storage);
    }
    return nullptr;
}
}   // namespace f4m_140313020

// @f4 0x140313200
namespace f4m_140313200 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESEffectShader factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESEffectShaderFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x58);
}
}   // namespace f4m_140313200

// @f4 0x140313210
namespace f4m_140313210 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_140313210(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140313210

// @f4 0x140313220
namespace f4m_140313220 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESEffectShader factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESEffectShaderFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x6);
}
}   // namespace f4m_140313220

// @f4 0x140313230
namespace f4m_140313230 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_140313230(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140313230

// @f4 0x140313240
namespace f4m_140313240 {
int FUN_140313240()
{
    return 31;
}
}   // namespace f4m_140313240

// @f4 0x140313250
namespace f4m_140313250 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    unsigned int unka8;
};

unsigned int FUN_140313250(C* self)
{
    return self->unka8;
}
}   // namespace f4m_140313250

// @f4 0x140313260
namespace f4m_140313260 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_140313260 {
    uint8_t unknown0[80];
    int value;
};

// Reads the value through argument 1.
int FUN_140313260(Owner_140313260* p) { return p->value; }
}   // namespace f4m_140313260

// @f4 0x140313270
namespace f4m_140313270 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_140313270 {
    uint8_t unknown0[88];
    int value;
};

// Reads the value through argument 1.
int FUN_140313270(Owner_140313270* p) { return p->value; }
}   // namespace f4m_140313270

// @f4 0x140313280
namespace f4m_140313280 {
// TESEffectShader::IsFlagSet  // src: PDB 1.10.155
struct TESEffectShader
{
    char pad_0x00[0xE8];
    unsigned int uiFlags;
};

bool __fastcall FUN_140313280(TESEffectShader *a_this, unsigned int aeFlag)
{
    return (aeFlag & a_this->uiFlags) != 0;
}
}   // namespace f4m_140313280

// @f4 0x140313290
namespace f4m_140313290 {
// The larger of two floats (the second when they are equal or unordered).
float NiMax(float a_first, float a_second)
{
	return a_first > a_second ? a_first : a_second;
}
}   // namespace f4m_140313290

// @f4 0x1403132b0
namespace f4m_1403132b0 {
struct Obj {
    char m_pad_0x0[0xc0];
    void* m_value;
};

void* FUN_1403132b0(Obj* self) { return self->m_value; }
}   // namespace f4m_1403132b0

// @f4 0x1403132c0
namespace f4m_1403132c0 {
// Stand-in for the object this getter reads.
struct ValueHolderC0
{
    uint64_t unk00; // 00
    uint64_t unk08; // 08
    uint64_t unk10; // 10
    uint64_t unk18; // 18
    uint64_t unk20; // 20
    uint64_t unk28; // 28
    uint64_t unk30; // 30
    uint64_t unk38; // 38
    uint64_t unk40; // 40
    uint64_t unk48; // 48
    float unk50;    // 50
};

float FUN_1403132c0(ValueHolderC0* holder)
{
    return holder->unk50;
}
}   // namespace f4m_1403132c0

// @f4 0x1403132d0
namespace f4m_1403132d0 {
// Stand-in for the object this getter reads.
struct ValueHolder
{
    uint64_t unk00; // 00
    uint64_t unk08; // 08
    uint64_t unk10; // 10
    uint64_t unk18; // 18
    uint64_t unk20; // 20
    uint64_t unk28; // 28
    uint64_t unk30; // 30
    uint64_t unk38; // 38
    uint64_t unk40; // 40
    uint64_t unk48; // 48
    float unk50;    // 50
    float unk54;    // 54
};

float FUN_1403132d0(ValueHolder* holder)
{
    return holder->unk54;
}
}   // namespace f4m_1403132d0

// @f4 0x1403132e0
namespace f4m_1403132e0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1403132e0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1403132e0

// @f4 0x1403132f0
namespace f4m_1403132f0 {
// Stand-in for the object this getter reads.
struct ValueHolderF0
{
    uint64_t unk00; // 00
    uint64_t unk08; // 08
    uint64_t unk10; // 10
    uint64_t unk18; // 18
    uint64_t unk20; // 20
    uint64_t unk28; // 28
    uint64_t unk30; // 30
    uint64_t unk38; // 38
    uint64_t unk40; // 40
    uint64_t unk48; // 48
    float unk50;    // 50
    float unk54;    // 54
    float unk58;    // 58
};

float FUN_1403132f0(ValueHolderF0* holder)
{
    return holder->unk58;
}
}   // namespace f4m_1403132f0

// @f4 0x140313300
namespace f4m_140313300 {
// Stand-in for the object this getter reads.
struct ValueHolder00
{
    uint64_t unk00; // 00
    uint64_t unk08; // 08
    uint64_t unk10; // 10
    uint64_t unk18; // 18
    uint64_t unk20; // 20
    uint64_t unk28; // 28
    uint64_t unk30; // 30
    uint64_t unk38; // 38
    uint64_t unk40; // 40
    uint64_t unk48; // 48
    uint64_t unk50; // 50
    float unk58;    // 58
    float unk5c;    // 5C
};

float FUN_140313300(ValueHolder00* holder)
{
    return holder->unk5c;
}
}   // namespace f4m_140313300

// @f4 0x140313310
namespace f4m_140313310 {
struct Obj {
    char m_pad[0x83];
    unsigned char m_value;
};

void FUN_140313310(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_140313310

// @f4 0x140313320
namespace f4m_140313320 {
// Stand-in for the owner class until include/ defines it.
struct Owner_140313320 {
    uint8_t unknown0[116];
    int value;
};

// Stores the incoming value into the object's field.
void FUN_140313320(Owner_140313320* p, int value) { p->value = value; }
}   // namespace f4m_140313320

// @f4 0x140313330
namespace f4m_140313330 {
// Stand-in for the owner class until include/ defines it.
struct Owner_140313330 {
    uint8_t unknown0[112];
    int value;
};

// Stores the incoming value into the object's field.
void FUN_140313330(Owner_140313330* p, int value) { p->value = value; }
}   // namespace f4m_140313330

// @f4 0x140313340
namespace f4m_140313340 {
// Stand-in for the owner class until include/ defines it.
struct Owner_140313340 {
    uint8_t unknown0[124];
    bool value;
};

// Stores the incoming value into the object's field.
void FUN_140313340(Owner_140313340* p, bool value) { p->value = value; }
}   // namespace f4m_140313340

// @f4 0x140313350
namespace f4m_140313350 {
// FUN_140313350: float setter at offset 0x50.
// src: reasoned â€” movss setter shape.
struct Self140313350 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    float value;
};
void FUN_140313350(Self140313350* self, float v) { self->value = v; }
}   // namespace f4m_140313350

// @f4 0x140313360
namespace f4m_140313360 {
// FUN_140313360: float setter at offset 0x4c.
// src: reasoned â€” movss setter shape.
struct Self140313360 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    int pad48;
    float value;
};
void FUN_140313360(Self140313360* self, float v) { self->value = v; }
}   // namespace f4m_140313360

// @f4 0x140313370
namespace f4m_140313370 {
// FUN_140313370: float setter at offset 0x54.
// src: reasoned â€” movss setter shape.
struct Self140313370 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    int pad50;
    float value;
};
void FUN_140313370(Self140313370* self, float v) { self->value = v; }
}   // namespace f4m_140313370

// @f4 0x140313380
namespace f4m_140313380 {
struct Obj {
    char m_pad[0x80];
    unsigned char m_value;
};

void FUN_140313380(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_140313380

// @f4 0x140313390
namespace f4m_140313390 {
struct RefObject
{
    void* vtable;
    long refCount;
    uint32_t unk0c;
    void* unk10;
    void* unk18;
    RefObject* unk20;
};

extern "C" void FUN_140313390_Destructor(void* self);

extern "C" void FUN_140313390(RefObject* rcx, RefObject* rdx)
{
    RefObject* self = rcx;
    RefObject* other = rdx;

    RefObject* current_ptr = self->unk20;

    if (current_ptr == other)
    {
        return;
    }

    if (other != nullptr)
    {
        _InterlockedIncrement(&other->refCount);
    }

    self->unk20 = other;

    if (current_ptr != nullptr)
    {
        if (_InterlockedDecrement(&current_ptr->refCount) == 0)
        {
            void** vtable_ptr = (void**)current_ptr->vtable;
            void (*destructor)(void*) = (void (*)(void*))vtable_ptr[1];
            destructor(current_ptr);
        }
    }
}
}   // namespace f4m_140313390

// @f4 0x1403133c0
namespace f4m_1403133c0 {
// FUN_1403133c0: float setter at offset 0x6c.
// src: reasoned â€” movss setter shape.
struct Self1403133c0 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    void* f50;
    void* f58;
    void* f60;
    int pad68;
    float value;
};
void FUN_1403133c0(Self1403133c0* self, float v) { self->value = v; }
}   // namespace f4m_1403133c0

// @f4 0x1403133d0
namespace f4m_1403133d0 {
// FUN_1403133d0: float setter at offset 0x68.
// src: reasoned â€” movss setter shape.
struct Self1403133d0 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    void* f50;
    void* f58;
    void* f60;
    float value;
};
void FUN_1403133d0(Self1403133d0* self, float v) { self->value = v; }
}   // namespace f4m_1403133d0

// @f4 0x1403133e0
namespace f4m_1403133e0 {
// FUN_1403133e0: float setter at offset 0x38.
// src: reasoned â€” movss setter shape.
struct Self1403133e0 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    float value;
};
void FUN_1403133e0(Self1403133e0* self, float v) { self->value = v; }
}   // namespace f4m_1403133e0

// @f4 0x1403133f0
namespace f4m_1403133f0 {
// Stand-in for the owner class until include/ defines it.
struct Owner_1403133f0 {
    uint8_t unknown0[126];
    bool value;
};

// Stores the incoming value into the object's field.
void FUN_1403133f0(Owner_1403133f0* p, bool value) { p->value = value; }
}   // namespace f4m_1403133f0

// @f4 0x140313400
namespace f4m_140313400 {
// Stand-in for the owner class until include/ defines it.
struct Owner_140313400 {
    uint8_t unknown0[125];
    bool value;
};

// Stores the incoming value into the object's field.
void FUN_140313400(Owner_140313400* p, bool value) { p->value = value; }
}   // namespace f4m_140313400

// @f4 0x140313410
namespace f4m_140313410 {
struct Obj {
    char m_pad[0x81];
    unsigned char m_value;
};

void FUN_140313410(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_140313410

// @f4 0x140313420
namespace f4m_140313420 {
// Stand-in for the owner class until include/ defines it.
struct Owner_140313420 {
    uint8_t unknown0[127];
    bool value;
};

// Stores the incoming value into the object's field.
void FUN_140313420(Owner_140313420* p, bool value) { p->value = value; }
}   // namespace f4m_140313420

// @f4 0x140313430
namespace f4m_140313430 {
struct Obj {
    char m_pad[0x82];
    unsigned char m_value;
};

void FUN_140313430(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_140313430

// @f4 0x140313440
namespace f4m_140313440 {
// A reference-counted object that frees itself.  src: reasoned name
struct RefObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x18.  src: reasoned name
struct Holder {
    char unknown000[0x18];
    RefObject* object;

    void FUN_140313440(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
void Holder::FUN_140313440(RefObject* other)
{
    RefObject* old = object;
    if (old != other) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace f4m_140313440

// @f4 0x140313470
namespace f4m_140313470 {
// FUN_140313470: float setter at offset 0x48.
// src: reasoned â€” movss setter shape.
struct Self140313470 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    float value;
};
void FUN_140313470(Self140313470* self, float v) { self->value = v; }
}   // namespace f4m_140313470

// @f4 0x140313480
namespace f4m_140313480 {
// src: REASONED copies the observed fields in order.
void CopyDword0To3CAnd4To40And8To44AndCTo48(uint32_t* dest, const uint32_t* src) {
    dest[15] = src[0];
    dest[16] = src[1];
    dest[17] = src[2];
    dest[18] = src[3];
}
}   // namespace f4m_140313480

// @f4 0x1403134a0
namespace f4m_1403134a0 {
// FUN_1403134a0: float setter at offset 0x58.
// src: reasoned â€” movss setter shape.
struct Self1403134a0 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    void* f50;
    float value;
};
void FUN_1403134a0(Self1403134a0* self, float v) { self->value = v; }
}   // namespace f4m_1403134a0

// @f4 0x1403134b0
namespace f4m_1403134b0 {
// FUN_1403134b0: float setter at offset 0x60.
// src: reasoned â€” movss setter shape.
struct Self1403134b0 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    void* f50;
    void* f58;
    float value;
};
void FUN_1403134b0(Self1403134b0* self, float v) { self->value = v; }
}   // namespace f4m_1403134b0

// @f4 0x1403134c0
namespace f4m_1403134c0 {
// FUN_1403134c0: float setter at offset 0x5c.
// src: reasoned â€” movss setter shape.
struct Self1403134c0 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    void* f50;
    int pad58;
    float value;
};
void FUN_1403134c0(Self1403134c0* self, float v) { self->value = v; }
}   // namespace f4m_1403134c0

// @f4 0x1403134d0
namespace f4m_1403134d0 {
struct ObjectWithFloat64 {
  void *unk00;
  void *unk08;
  void *unk10;
  void *unk18;
  void *unk20;
  void *unk28;
  void *unk30;
  void *unk38;
  void *unk40;
  void *unk48;
  void *unk50;
  void *unk58;
  uint32_t unk60;
  float value64;
};

void FUN_1403134d0(ObjectWithFloat64 *object, float value) {
  object->value64 = value;
}
}   // namespace f4m_1403134d0

// @f4 0x1403134e0
namespace f4m_1403134e0 {
// Stand-in for the owner class until include/ defines it.
struct Owner_1403134e0 {
    uint8_t unknown0[120];
    int value;
};

// Stores the incoming value into the object's field.
void FUN_1403134e0(Owner_1403134e0* p, int value) { p->value = value; }
}   // namespace f4m_1403134e0

// @f4 0x1403134f0
namespace f4m_1403134f0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1403134f0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1403134f0

// @f4 0x140313510
namespace f4m_140313510 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140313510(void **item);
};

bool HolderStub::FUN_140313510(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140313510

// @f4 0x140313550
namespace f4m_140313550 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_140313550(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140313550

// @f4 0x140313560
namespace f4m_140313560 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140313560(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140313560

// @f4 0x1403135b0
namespace f4m_1403135b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1403135b0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1403135b0

// @f4 0x140313600
namespace f4m_140313600 {
uint64_t FUN_140327b50();
uint64_t FUN_140161f80(uint64_t);
uint64_t FUN_140153d70(uint64_t, uint8_t);
uint64_t FUN_140327e10(uint64_t);

extern unsigned char DAT_142c75ec8[];
extern unsigned char DAT_142c76208[];
extern unsigned char DAT_142c76258[];
extern unsigned char DAT_142c762b8[];
extern unsigned char DAT_142c762f8[];
extern unsigned char DAT_142c76328[];
extern unsigned char DAT_142c76370[];
extern unsigned char DAT_142c76398[];
extern unsigned char DAT_142c763d8[];
extern unsigned char DAT_142c76418[];
extern unsigned char DAT_142c76458[];

uint64_t FUN_140313600(uint64_t arg1)
{
    FUN_140327b50();
    FUN_140161f80(arg1 + 0x148);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c75ec8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x68) = reinterpret_cast<uintptr_t>(DAT_142c76208);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1a) = 0x29;
    *reinterpret_cast<uint64_t*>(arg1 + 0x78) = reinterpret_cast<uintptr_t>(DAT_142c76258);
    *reinterpret_cast<uint64_t*>(arg1 + 0xb8) = reinterpret_cast<uintptr_t>(DAT_142c762b8);
    *reinterpret_cast<uint64_t*>(arg1 + 0xc8) = reinterpret_cast<uintptr_t>(DAT_142c762f8);
    *reinterpret_cast<uint64_t*>(arg1 + 0xd0) = reinterpret_cast<uintptr_t>(DAT_142c76328);
    *reinterpret_cast<uint64_t*>(arg1 + 0xd8) = reinterpret_cast<uintptr_t>(DAT_142c76370);
    *reinterpret_cast<uint64_t*>(arg1 + 0xf0) = reinterpret_cast<uintptr_t>(DAT_142c76398);
    *reinterpret_cast<uint64_t*>(arg1 + 0x100) = reinterpret_cast<uintptr_t>(DAT_142c763d8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x110) = reinterpret_cast<uintptr_t>(DAT_142c76418);
    *reinterpret_cast<uint64_t*>(arg1 + 0x148) = reinterpret_cast<uintptr_t>(DAT_142c76458);
    FUN_140153d70(arg1, 1);
    FUN_140327e10(arg1);
    return arg1;
}
}   // namespace f4m_140313600

// @f4 0x1403136e0
namespace f4m_1403136e0 {
// Reference: FNV teskey.cpp lifecycle ordering; own target RTTI, vtables and disassembly determine this layout.
// TESFlora is an explicit ABI storage view, not a complete polymorphic header. Vtable addresses are named external data bindings.
extern const unsigned char DAT_142c75ec8[];
extern const unsigned char DAT_142c76208[];
extern const unsigned char DAT_142c76258[];
extern const unsigned char DAT_142c762b8[];
extern const unsigned char DAT_142c762f8[];
extern const unsigned char DAT_142c76328[];
extern const unsigned char DAT_142c76370[];
extern const unsigned char DAT_142c76398[];
extern const unsigned char DAT_142c763d8[];
extern const unsigned char DAT_142c76418[];
extern const unsigned char DAT_142c76458[];
extern const unsigned char DAT_142c4bf38[];
struct TESFlora;void FUN_140327cd0(TESFlora*);
struct TESFlora {
const void* vtable0;
unsigned __int64 field8;
unsigned __int64 field10;
unsigned __int64 field18;
unsigned __int64 field20;
unsigned __int64 field28;
unsigned __int64 field30;
unsigned __int64 field38;
unsigned __int64 field40;
unsigned __int64 field48;
unsigned __int64 field50;
unsigned __int64 field58;
unsigned __int64 field60;
const void* vtable68;
unsigned __int64 field70;
const void* vtable78;
unsigned __int64 field80;
unsigned __int64 field88;
unsigned __int64 field90;
unsigned __int64 field98;
unsigned __int64 fielda0;
unsigned __int64 fielda8;
unsigned __int64 fieldb0;
const void* vtableb8;
unsigned __int64 fieldc0;
const void* vtablec8;
const void* vtabled0;
const void* vtabled8;
unsigned __int64 fielde0;
unsigned __int64 fielde8;
const void* vtablef0;
unsigned __int64 fieldf8;
const void* vtable100;
unsigned __int64 field108;
const void* vtable110;
unsigned __int64 field118;
unsigned __int64 field120;
unsigned __int64 field128;
unsigned __int64 field130;
unsigned __int64 field138;
unsigned __int64 field140;
const void* vtable148;
void FUN_140327e40();~TESFlora();};
TESFlora::~TESFlora(){
vtable0=DAT_142c75ec8;
vtable68=DAT_142c76208;
vtable78=DAT_142c76258;
vtableb8=DAT_142c762b8;
vtablec8=DAT_142c762f8;
vtabled0=DAT_142c76328;
vtabled8=DAT_142c76370;
vtablef0=DAT_142c76398;
vtable100=DAT_142c763d8;
vtable110=DAT_142c76418;
vtable148=DAT_142c76458;
FUN_140327e40();vtable148=DAT_142c4bf38;FUN_140327cd0(this);}
}   // namespace f4m_1403136e0

// @f4 0x1403137a0
namespace f4m_1403137a0 {
struct PluginFile;

struct TESFlora
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknowna0;
    uint64_t unknowna8;
    uint64_t unknownb0;
    uint64_t unknownb8;
    uint64_t unknownc0;
    uint64_t unknownc8;
    uint64_t unknownd0;
    uint64_t unknownd8;
    uint64_t unknowne0;
    uint64_t unknowne8;
    uint64_t unknownf0;
    uint64_t unknownf8;
    uint64_t unknown100;
    uint64_t unknown108;
    uint64_t unknown110;
    uint64_t unknown118;
    uint64_t unknown120;
    uint64_t unknown128;
    uint64_t unknown130;
    uint64_t unknown138;
    uint64_t unknown140;
    uint64_t unknown148;
    uintptr_t harvestSound;
    uintptr_t ingredient;
    uint32_t harvestChances;

    bool FUN_1403137a0(PluginFile* file);
};

void FUN_140154520(TESFlora* flora, PluginFile* file);
void FUN_140153d70(TESFlora* flora, bool enabled);
uint32_t FUN_1401316e0(PluginFile* file);
bool FUN_140131730(PluginFile* file);
void FUN_1401317f0(PluginFile* file, void* data, uint32_t size);
void FUN_140328160(TESFlora* flora, PluginFile* file);

enum FloraChunk
{
    HarvestChances = 0x43504650,
    Ingredient = 0x47494650,
    HarvestSound = 0x4d414e53
};

inline uintptr_t ReadFormId(PluginFile* file)
{
    uint32_t formId = 0;
    FUN_1401317f0(file, &formId, sizeof(formId));
    return formId;
}

bool TESFlora::FUN_1403137a0(PluginFile* file)
{
    FUN_140154520(this, file);
    FUN_140153d70(this, false);
    uint32_t chunk = FUN_1401316e0(file);
    while (chunk)
    {
        switch (chunk)
        {
        default:
            FUN_140328160(this, file);
            break;
        case HarvestSound:
            harvestSound = ReadFormId(file);
            break;
        case Ingredient:
            ingredient = ReadFormId(file);
            break;
        case HarvestChances:
            uint32_t chances;
            FUN_1401317f0(file, &chances, sizeof(chances));
            harvestChances = chances;
            break;
        }
        if (!FUN_140131730(file))
        {
            break;
        }
        chunk = FUN_1401316e0(file);
    }
    return true;
}
}   // namespace f4m_1403137a0

// @f4 0x1403138a0
namespace f4m_1403138a0 {
extern void FUN_140328880(void *flora);
extern void FUN_140153d70(void *form, bool initialized);
inline bool IsFloraInitialized(const void *flora) {
  return (*reinterpret_cast<const uint32_t *>(
              static_cast<const uint8_t *>(flora) + 0x10) >>
          3) &
         1;
}
// src: RTTI for TESFlora, reasoned one-time initialization hook.
void InitializeFloraOnce(void *flora) {
  if (!IsFloraInitialized(flora)) {
    FUN_140328880(flora);
    FUN_140153d70(flora, true);
  }
}
}   // namespace f4m_1403138a0

// @f4 0x1403138e0
namespace f4m_1403138e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x148];
    unsigned char m8; // +0x8
};

void FUN_1401620f0(void*);

void FUN_1403138e0(Object* apArg1)
{
    FUN_1401620f0(&apArg1->m8);
}
}   // namespace f4m_1403138e0

// @f4 0x140313900
namespace f4m_140313900 {
// Engine string with a 16-bit length.
class BSString
{
public:
    char* data;
    uint16_t length;    // 0x08
    uint16_t capacity;  // 0x0a
};

struct Ingredient;

int FormatBSString(BSString* text, const char* format, ...);

// Reference to a placed object; only the form flags are read here.
struct ObjectReference
{
    uint8_t headerData[0x10];
    uint32_t formFlags;  // 0x10

    bool IsHarvested() const { return (formFlags >> 13) & 1; }
};

// Harvestable flora.  src: RTTI (owner class TESFlora)
struct TESFlora
{
    uint8_t headerData[0x158];
    Ingredient* produce;  // 0x158

    bool FUN_140313900(ObjectReference* reference, BSString& text);
};

extern const char* DAT_14372fb78;
extern const char* DAT_14372f590;
extern const char DAT_142c72c24[];

bool FUN_140410140(ObjectReference* reference);
const char* FUN_14040b760(ObjectReference* reference);
bool FUN_140328f60(TESFlora* flora, ObjectReference* reference, BSString& text);

// Builds the activation prompt for flora that still has something to harvest.
bool TESFlora::FUN_140313900(ObjectReference* reference, BSString& text)
{
    if (produce && !reference->IsHarvested())
    {
        if (FUN_140410140(reference))
        {
            FormatBSString(&text, DAT_142c72c24, FUN_14040b760(reference), DAT_14372f590);
            return true;
        }
        if (FUN_140328f60(this, reference, text) && text.length != 0)
            return true;
        const char* verb = FUN_140410140(reference) ? DAT_14372f590 : DAT_14372fb78;
        FormatBSString(&text, DAT_142c72c24, FUN_14040b760(reference), verb);
        return true;
    }
    return false;
}
}   // namespace f4m_140313900

// @f4 0x1403139d0
namespace f4m_1403139d0 {
struct Source
{
    uint8_t unknown000[0x300];
    void* unknown300;
};

extern float DAT_142c49180;
extern void* DAT_145aa4388;

void FUN_140e3a4d0(void* object, void* source, uint32_t count, uint32_t flags, void* data, void* context, uint8_t first, uint8_t second, uint8_t third, uint8_t fourth);

uint32_t FUN_1403139d0(void* object, Source* source, uint8_t enabled, uint32_t mode, float value)
{
    if (enabled != 0)
    {
        if (value > DAT_142c49180)
        {
            FUN_140e3a4d0(source->unknown300, source, 4, 0x16, DAT_145aa4388, nullptr, 0, 0, 1, 0);
            return 3;
        }
    }
    return 0;
}
}   // namespace f4m_1403139d0

// @f4 0x140313a60
namespace f4m_140313a60 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140313a60(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140313a60

// @f4 0x140313a90
namespace f4m_140313a90 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140313a90(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140313a90

// @f4 0x140313ab0
namespace f4m_140313ab0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_140313ab0;

struct Object_140313ab0
{
    uint8_t pad0[0x148];
    unsigned char m148; // +0x148
};

void* FUN_1403299b0(Object_140313ab0*, int);

void* FUN_140313ab0(Object_140313ab0* apArg1, int apArg2)
{
    if (apArg2 == 0x44525043)
    {
        if (apArg1 != 0)
        {
            return &apArg1->m148;
        }
        return 0;
    }
    return FUN_1403299b0(apArg1, apArg2);
}
}   // namespace f4m_140313ab0

// @f4 0x140313af0
namespace f4m_140313af0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140313af0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140313af0

// @f4 0x140313b70
namespace f4m_140313b70 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140313b70(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140313b70

// @f4 0x140313c00
namespace f4m_140313c00 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140313c00(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140313c00

// @f4 0x140313c20
namespace f4m_140313c20 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140313c20(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140313c20

// @f4 0x140313c70
namespace f4m_140313c70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140313c70(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140313c70

// @f4 0x140313cc0
namespace f4m_140313cc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140313cc0(ManagedObject* const& object)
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
}   // namespace f4m_140313cc0

// @f4 0x140313d60
namespace f4m_140313d60 {
class TESForm;
class FormEntryArray;

struct FormEntry140313d60 {
    TESForm* form;
};

struct FormTypeCollector140313d60 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry140313d60* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_140313d60(FormTypeCollector140313d60* collector, const FormEntry140313d60& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_140313d60

// @f4 0x140313da0
namespace f4m_140313da0 {
void FUN_1400115b0(void* apArg1);

int FUN_140313da0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140313da0

// @f4 0x140313de0
namespace f4m_140313de0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void FUN_1400115b0(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140313de0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140313de0

// @f4 0x140313e10
namespace f4m_140313e10 {
class TESForm;
class TESFlora;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESFlora, 41>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(41, this);
}
}   // namespace f4m_140313e10

// @f4 0x140313e80
namespace f4m_140313e80 {
class TESForm;
class TESFlora;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESFlora, 41>::~ConcreteFormFactory()
{
    FUN_140151c30(41);
    FUN_140151af0(this);
}
}   // namespace f4m_140313e80

// @f4 0x140313f50
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140313f50 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESFlora;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<TESFlora, 41>* FUN_140313f50(ConcreteFormFactory<TESFlora, 41>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESFlora, 41>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140313f50
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140313fc0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140313fc0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESFlora;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<TESFlora, 41>* FUN_140313fc0(ConcreteFormFactory<TESFlora, 41>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESFlora, 41>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140313fc0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")
