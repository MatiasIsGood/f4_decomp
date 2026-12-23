// src/f4staging/f4blk_140d10000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>
#include <math.h>

// @f4 0x140d1d010
namespace f4m_140d1d010 {
struct Object_140d1d010
{
    char pad00[0x20];
    char member[1];             // 0x20
};

struct Subject_140d1d010
{
    char unknown[1];
};

struct Manager_140d1d010
{
    char unknown[1];
};

struct Context_140d1d010
{
    char unknown[1];
};

bool FUN_140d1bd20(Object_140d1d010* object, Subject_140d1d010* subject);
Manager_140d1d010* FUN_141ac9a70();
float FUN_141accf10(Manager_140d1d010* manager, Subject_140d1d010* subject);
void FUN_141aca5d0(Manager_140d1d010* manager, Context_140d1d010* context, void* member, float value, int flags, void* extra);
void FUN_141ac8720(Context_140d1d010* context, void* other);
void FUN_141ac8680(Context_140d1d010* context, Subject_140d1d010* subject);
void FUN_141ac8ae0(Context_140d1d010* context, uint8_t value);
bool FUN_141ac8040(Context_140d1d010* context);

bool FUN_140d1d010(Context_140d1d010* context, Object_140d1d010* object, Subject_140d1d010* subject, void* other, bool restore)
{
    if (object && FUN_140d1bd20(object, subject))
    {
        float value = FUN_141accf10(FUN_141ac9a70(), subject);
        FUN_141aca5d0(FUN_141ac9a70(), context, object->member, value, 0x10, 0);
        if (other)
            FUN_141ac8720(context, other);
        else
            FUN_141ac8680(context, subject);
        if (restore)
            FUN_141ac8ae0(context, 0xff);
        return FUN_141ac8040(context);
    }
    return false;
}
}   // namespace f4m_140d1d010

// @f4 0x140d1d160
namespace f4m_140d1d160 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

struct Node_140d1d160
{
    Node_140d1d160* next;       // 0x00
    Node_140d1d160* prev;       // 0x08

    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, false);
    }
};

struct Iterator_140d1d160
{
    Node_140d1d160* node;
};

struct List_140d1d160
{
    Iterator_140d1d160* FUN_140d1d160(Iterator_140d1d160* result, Iterator_140d1d160* position);
};

Iterator_140d1d160* List_140d1d160::FUN_140d1d160(Iterator_140d1d160* result, Iterator_140d1d160* position)
{
    Node_140d1d160* node = position->node;
    Node_140d1d160* next = node->next;
    node->prev->next = next;
    node->next->prev = node->prev;
    node->prev = 0;
    node->next = 0;
    delete node;
    result->node = next;
    return result;
}
}   // namespace f4m_140d1d160

// @f4 0x140d1d1e0
namespace f4m_140d1d1e0 {
struct BGSImpactManagerDebugDatum;  // BGSImpactManagerDebugDatum
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BGSImpactManagerDebugDatum, BSTArrayHeapAllocator>
struct BGSImpactManagerDebugDatumArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void FUN_140d1cdb0(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool BGSImpactManagerDebugDatumArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b10ff0(this, newSize, 32  /* sizeof(BGSImpactManagerDebugDatum) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 32  /* sizeof(BGSImpactManagerDebugDatum) */);
        }
        if (result) {
            FUN_140d1cdb0(size, newSize - size);
        }
    } else if (newSize >= size) {
        FUN_140d1cdb0(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140d1d1e0

// @f4 0x140d1d3f0
namespace f4m_140d1d3f0 {
void FUN_142484900(char*);
extern char* DAT_146593be8;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140d1d3f0()
{
    char* value1 = DAT_146593be8;
    FUN_142484900(value1);
    char* value3 = DAT_146593be8;
    if (value3 != 0) {
        char* value4 = *reinterpret_cast<char**>(value3);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value3))[0](value3, 1);
    }
    DAT_146593be8 = 0;
}
}   // namespace f4m_140d1d3f0

// @f4 0x140d1d430
namespace f4m_140d1d430 {
extern "C" void FUN_142483c00(void* self);
extern "C" void* FUN_141ac9a70();
extern "C" void FUN_142485500(void* self, uint8_t flag);
extern "C" void* DAT_142d3a488;

struct BGSMoviePlayer_140d1d430 {
    void* vtable;
};

extern "C" BGSMoviePlayer_140d1d430* FUN_140d1d430(BGSMoviePlayer_140d1d430* self)
{
    FUN_142483c00(self);
    self->vtable = &DAT_142d3a488;
    uint8_t* p = static_cast<uint8_t*>(FUN_141ac9a70());
    FUN_142485500(self, p[0x20c] & 1);
    return self;
}
}   // namespace f4m_140d1d430

// @f4 0x140d1d470
namespace f4m_140d1d470 {
extern void* DAT_142d3a488[];
void FUN_142485520(void* apThis);
void FUN_142483c60(void* apThis);

void FUN_140d1d470(void** apThis)
{
	*apThis = DAT_142d3a488;
	FUN_142485520(apThis);
	FUN_142483c60(apThis);
}
}   // namespace f4m_140d1d470

// @f4 0x140d1d4a0
namespace f4m_140d1d4a0 {
extern int DAT_14378a888;
void FUN_140c8ed70(unsigned char, int);

void FUN_140d1d4a0()
{
    FUN_140c8ed70(1, DAT_14378a888);
}
}   // namespace f4m_140d1d4a0

// @f4 0x140d1d4c0
namespace f4m_140d1d4c0 {
extern int DAT_14378a888;
void FUN_140c8ed70(int, int);

void FUN_140d1d4c0()
{
    FUN_140c8ed70(0, DAT_14378a888);
}
}   // namespace f4m_140d1d4c0

// @f4 0x140d1d4e0
namespace f4m_140d1d4e0 {
void FUN_142486d40(void*);
extern char DAT_142c4bb83[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140d1d4e0()
{
    struct Local20 {
        uint64_t f0;
        uint32_t f8;
        uint32_t unusedC;
        char* f10;
    };
    Local20 out1;
    out1.f0 = 0x0;
    out1.f10 = DAT_142c4bb83;
    out1.f8 = 0x3;
    FUN_142486d40(&out1);
}
}   // namespace f4m_140d1d4e0

// @f4 0x140d1d520
namespace f4m_140d1d520 {
void FUN_142486d40(void*);
extern char DAT_142c4bb83[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140d1d520()
{
    struct Local20 {
        uint64_t f0;
        uint32_t f8;
        uint32_t unusedC;
        char* f10;
    };
    Local20 out1;
    out1.f0 = 0x0;
    out1.f10 = DAT_142c4bb83;
    out1.f8 = 0x4;
    FUN_142486d40(&out1);
}
}   // namespace f4m_140d1d520

// @f4 0x140d1d560
namespace f4m_140d1d560 {
extern uint8_t DAT_1461e0900;
void* FUN_141d0b390(void*);

void* FUN_140d1d560(void) {
    return FUN_141d0b390(&DAT_1461e0900);
}
}   // namespace f4m_140d1d560

// @f4 0x140d1d580
namespace f4m_140d1d580 {
extern uint8_t DAT_1461e0900;
void* FUN_141d0b3b0(void*);

void* FUN_140d1d580(void) {
    return FUN_141d0b3b0(&DAT_1461e0900);
}
}   // namespace f4m_140d1d580

// @f4 0x140d1d5a0
namespace f4m_140d1d5a0 {
// mov eax, dword ptr [rip -> DAT_146541f68]. // src: reasoned name

extern "C" { extern int DAT_146541f68; }

int FUN_140d1d5a0(void)
{
    return DAT_146541f68;
}
}   // namespace f4m_140d1d5a0

// @f4 0x140d1d5b0
namespace f4m_140d1d5b0 {
// mov eax, dword ptr [rip -> DAT_146541f6c]. // src: reasoned name

extern "C" { extern int DAT_146541f6c; }

int FUN_140d1d5b0(void)
{
    return DAT_146541f6c;
}
}   // namespace f4m_140d1d5b0

// @f4 0x140d1d5c0
namespace f4m_140d1d5c0 {
extern uint8_t DAT_146541f90;

uint32_t FUN_140d1d5c0()
{
    return DAT_146541f90;
}
}   // namespace f4m_140d1d5c0

// @f4 0x140d1d5d0
namespace f4m_140d1d5d0 {
struct BINKTEXTURESET;

struct MovieResource
{
    BINKTEXTURESET *pTextureSet;
    unsigned int uiQueueFrame;
};

extern unsigned int DAT_14378e3a8;

void __fastcall FUN_140d24450(MovieResource *pResource);

void __fastcall FUN_140d1d5d0(void * /*this*/, BINKTEXTURESET *apTextureSet)
{
    MovieResource del;

    del.pTextureSet = apTextureSet;
    del.uiQueueFrame = DAT_14378e3a8;
    FUN_140d24450(&del);
}
}   // namespace f4m_140d1d5d0

// @f4 0x140d1d600
namespace f4m_140d1d600 {
struct FUN_140d1d600_State
{
    uint8_t  unk00[0x40];
    uint32_t value; // 0x40
};

extern FUN_140d1d600_State* DAT_145aa4278;

// Reasoned: the global state's value, or 0 without a state.
uint32_t FUN_140d1d600()
{
    FUN_140d1d600_State* state = DAT_145aa4278;
    if (state)
        return state->value;
    return 0;
}
}   // namespace f4m_140d1d600

// @f4 0x140d1d620
namespace f4m_140d1d620 {
struct Object_140d1d620
{
    Object_140d1d620* FUN_140d1d620(void* pointer, uint32_t value);

    void* pointer; // 0x00
    uint32_t value; // 0x08
};

// Constructor.
Object_140d1d620* Object_140d1d620::FUN_140d1d620(void* pointer, uint32_t value)
{
    this->pointer = pointer;
    this->value = value;
    return this;
}
}   // namespace f4m_140d1d620

// @f4 0x140d1d630
namespace f4m_140d1d630 {
void FUN_142485520(void* object);
extern const void* const DAT_142d3a488[];
void FUN_142483c60(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BGSMoviePlayer; REASONED destroys the object and conditionally releases its storage.
void* DeleteBGSMoviePlayer(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d3a488;
    FUN_142485520(object);
    FUN_142483c60(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140d1d630

// @f4 0x140d1d6a0
namespace f4m_140d1d6a0 {
class BGSMoviePlayer;

// src: RTTI (slot 6 of BGSMoviePlayer's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140d1d6a0(BGSMoviePlayer* object)
{
}
}   // namespace f4m_140d1d6a0

// @f4 0x140d1d6b0
namespace f4m_140d1d6b0 {
class BGSMoviePlayer;

// src: RTTI (slot 5 of BGSMoviePlayer's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140d1d6b0(BGSMoviePlayer* object)
{
}
}   // namespace f4m_140d1d6b0

// @f4 0x140d1d6c0
namespace f4m_140d1d6c0 {
struct Object;
struct Owner;
Owner* FUN_140d1e620(Object* object);
void FUN_140d1f820(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140d1d6c0(Object* object)
{
    FUN_140d1f820(FUN_140d1e620(object), object);
}
}   // namespace f4m_140d1d6c0

// @f4 0x140d1d6f0
namespace f4m_140d1d6f0 {
struct Object;
struct Owner;
Owner* FUN_140d1e620(Object* object);
void FUN_140d1fc40(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140d1d6f0(Object* object)
{
    FUN_140d1fc40(FUN_140d1e620(object), object);
}
}   // namespace f4m_140d1d6f0

// @f4 0x140d1d720
namespace f4m_140d1d720 {
struct Object;
struct Owner;
Owner* FUN_140d1e6f0(Object* object);
void FUN_140d1f9d0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140d1d720(Object* object)
{
    FUN_140d1f9d0(FUN_140d1e6f0(object), object);
}
}   // namespace f4m_140d1d720

// @f4 0x140d1d750
namespace f4m_140d1d750 {
struct Object;
struct Owner;
Owner* FUN_140d1e6f0(Object* object);
void FUN_140d1fde0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140d1d750(Object* object)
{
    FUN_140d1fde0(FUN_140d1e6f0(object), object);
}
}   // namespace f4m_140d1d750

// @f4 0x140d1d780
namespace f4m_140d1d780 {
class Calendar;
extern Calendar* DAT_1458d0ac0;

class TESForm {
public:
    static TESForm* GetFormByNumericID(uint32_t auiFormID);
};

class TESGlobal : public TESForm {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    float value;
};

class Calendar {
public:
    Calendar();

    uint64_t singletonBase;
    TESGlobal* pGameYear;
    TESGlobal* pGameMonth;
    TESGlobal* pGameDay;
    TESGlobal* pGameHour;
    TESGlobal* pGameDaysPassed;
    TESGlobal* pTimeScale;
    uint32_t iMidnightsPassed;
    float fRawDaysPassed;
};

// src: PC_PDB_2019 0x140d1d780
Calendar::Calendar() {
    DAT_1458d0ac0 = this;
    pGameYear = static_cast<TESGlobal*>(TESForm::GetFormByNumericID(0x35));
    pGameMonth = static_cast<TESGlobal*>(TESForm::GetFormByNumericID(0x36));
    pGameDay = static_cast<TESGlobal*>(TESForm::GetFormByNumericID(0x37));
    pGameHour = static_cast<TESGlobal*>(TESForm::GetFormByNumericID(0x38));
    pGameDaysPassed = static_cast<TESGlobal*>(TESForm::GetFormByNumericID(0x39));
    pTimeScale = static_cast<TESGlobal*>(TESForm::GetFormByNumericID(0x3a));
    pGameDaysPassed->value += pGameHour->value * (1.0f / 24.0f);
    iMidnightsPassed = 0;
    fRawDaysPassed = 0.0f;
}
}   // namespace f4m_140d1d780

// @f4 0x140d1d820
namespace f4m_140d1d820 {
extern char* DAT_1458d0ac0;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140d1d820(char* arg0)
{
    *reinterpret_cast<char**>((arg0 + 0x8)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x10)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x18)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x20)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x28)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x30)) = 0;
    DAT_1458d0ac0 = 0;
}
}   // namespace f4m_140d1d820

// @f4 0x140d1d9f0
namespace f4m_140d1d9f0 {
// Data record holding a float value at offset 0x30.
struct ValueRecord {
    uint8_t pad[0x30];
    float value;
};

// Wrapper holding an optional record pointer at offset 8.
struct ValueRecordHolder {
    void* vtbl;
    ValueRecord* record;
};

// Returns the record's value truncated to an integer, or 77 when there is no record.
int64_t FUN_140d1d9f0(ValueRecordHolder* holder)
{
    ValueRecord* record = holder->record;
    if (record)
        return (int64_t)record->value;
    return 77;
}
}   // namespace f4m_140d1d9f0

// @f4 0x140d1da10
namespace f4m_140d1da10 {
// FUN_140d1da10: 132 bytes, no callees.  Q9: provenance unknown, kept by address.
struct D1DA10Value {
    int64_t unk00;
    int64_t unk08;
    int64_t unk10;
    int64_t unk18;
    int64_t unk20;
    int64_t unk28;
    float field;
};

struct D1DA10Owner {
    int64_t unk00;
    int64_t unk08;
    D1DA10Value* ptr;
};

int FUN_140d1da10(D1DA10Owner* self)
{
    D1DA10Value* p = self->ptr;
    int result = 0;
    int selector;
    if (p)
        selector = static_cast<uint16_t>(static_cast<int64_t>(p->field));
    else
        selector = 8;

    switch (selector) {
    case 1:
    case 2:
    case 12:
        result = 3;
        break;
    case 6:
    case 7:
    case 8:
        result = 1;
        break;
    case 9:
    case 10:
    case 11:
        result = 2;
        break;
    }
    return result;
}
}   // namespace f4m_140d1da10

// @f4 0x140d1daa0
namespace f4m_140d1daa0 {
struct FUN_140d1daa0_Data
{
    uint8_t unk00[0x30];
    float   value; // 0x30
};

// Reasoned: the data's value (0x10) as a 16-bit count, or 8 without data.
struct FUN_140d1daa0_Owner
{
    uint32_t FUN_140d1daa0() const;

    uint8_t             unk00[0x10];
    FUN_140d1daa0_Data* data; // 0x10
};

uint32_t FUN_140d1daa0_Owner::FUN_140d1daa0() const
{
    if (data)
        return (uint16_t)data->value;
    return 8;
}
}   // namespace f4m_140d1daa0

// @f4 0x140d1dac0
namespace f4m_140d1dac0 {
extern "C" {
    extern float DAT_142d3a630;
}

struct FUN_140d1dac0_Struct {
    uint8_t unk00[0x18];
    void* unk18;
};

struct TargetStruct {
    uint8_t unk00[0x30];
    float val;
};

extern "C" int32_t FUN_140d1dac0(FUN_140d1dac0_Struct* self) {
    void* p = self->unk18;

    if (p != nullptr) {
        TargetStruct* target = (TargetStruct*)p;
        return (int32_t)target->val;
    }

    return (int32_t)DAT_142d3a630;
}
}   // namespace f4m_140d1dac0

// @f4 0x140d1dae0
namespace f4m_140d1dae0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x30.  src: reasoned name
struct Part {
    char unknown000[0x30];
    float value;
};

// An object with an optional part at +0x20.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Part* part;

    float FUN_140d1dae0() const;
};

// The part's value, or the default when there is no part.
float Owner::FUN_140d1dae0() const
{
    return part ? part->value : 12.0f;
}
}   // namespace f4m_140d1dae0

// @f4 0x140d1db00
namespace f4m_140d1db00 {
extern float DAT_142c48d60; // the default

struct FUN_140d1db00_Data
{
    uint8_t unk00[0x30];
    float   value; // 0x30
};

// Reasoned: the data's value (0x28) as an integer, or the default.
struct FUN_140d1db00_Owner
{
    int64_t FUN_140d1db00() const;

    uint8_t             unk00[0x28];
    FUN_140d1db00_Data* data; // 0x28
};

int64_t FUN_140d1db00_Owner::FUN_140d1db00() const
{
    if (data)
        return (int64_t)data->value;
    return (int64_t)DAT_142c48d60;
}
}   // namespace f4m_140d1db00

// @f4 0x140d1db20
namespace f4m_140d1db20 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x30.  src: reasoned name
struct Part {
    char unknown000[0x30];
    float value;
};

// An object with an optional part at +0x28.  src: reasoned name
struct Owner {
    char unknown000[0x28];
    Part* part;

    float FUN_140d1db20() const;
};

// The part's value, or the default when there is no part.
float Owner::FUN_140d1db20() const
{
    return part ? part->value : 1.0f;
}
}   // namespace f4m_140d1db20

// @f4 0x140d1dba0
namespace f4m_140d1dba0 {
extern float DAT_142cb8f90;
extern float DAT_142c48d60;

struct Inner
{
    char pad[0x30];
    float value;
};

struct Owner
{
    char pad[0x28];
    Inner* inner;
};

// Returns the optional child's value scaled by the global factor, with a unit fallback.
float FUN_140d1dba0(Owner* self)
{
    if (self->inner) {
        __m128 value = _mm_load_ss(&self->inner->value);
        __m128 scale = _mm_load_ss(&DAT_142cb8f90);
        return _mm_cvtss_f32(_mm_mul_ss(value, scale));
    }
    __m128 fallback = _mm_load_ss(&DAT_142c48d60);
    __m128 scale = _mm_load_ss(&DAT_142cb8f90);
    return _mm_cvtss_f32(_mm_mul_ss(fallback, scale));
}
}   // namespace f4m_140d1dba0

// @f4 0x140d1dbd0
namespace f4m_140d1dbd0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
};
int FUN_140d1dbd0(const UnknownRecord* record)
{
    return record->unk38;
}
}   // namespace f4m_140d1dbd0

// @f4 0x140d1dbe0
namespace f4m_140d1dbe0 {
extern float DAT_142c48d60;

struct Value
{
    uint8_t unknown000[0x30];
    float field030;
};

struct Object
{
    uint8_t unknown000[0x28];
    Value* value;
};

uint32_t FUN_140d1dbe0(const Object* object)
{
    float value;
    Value* data = object->value;
    if (data != NULL)
        value = data->field030;
    else
        value = DAT_142c48d60;
    int64_t index = static_cast<int64_t>(value);
    return static_cast<uint32_t>(index) % 7;
}
}   // namespace f4m_140d1dbe0

// @f4 0x140d1dc30
namespace f4m_140d1dc30 {
struct DayHolder
{
    uint8_t unknown000[0x30];
    float value;
};

struct Object
{
    uint8_t unknown000[0x28];
    DayHolder* holder;
};

struct DayEntry
{
    uint8_t unknown000[8];
    const char* name;
};

extern float DAT_142c48d60;
extern DayEntry* DAT_1436da838[];

const char* FUN_140d1dc30(Object* object)
{
    DayHolder* holder = object->holder;
    float value;
    if (holder != 0)
        value = holder->value;
    else
        value = DAT_142c48d60;

    int64_t raw = (int64_t)value;
    int day = (int)((uint32_t)raw % 7);

    if (day == -1 || day >= 7)
        return "Bad Day";

    return DAT_1436da838[day]->name;
}
}   // namespace f4m_140d1dc30

// @f4 0x140d1dc90
namespace f4m_140d1dc90 {
struct Inner_140d1dc90
{
    uint8_t unk00[0x30];
    float value; // 0x30
};

struct Object_140d1dc90
{
    float FUN_140d1dc90() const;

    uint8_t unk00[0x30];
    Inner_140d1dc90* inner; // 0x30
};

// Returns the inner object's value.
float Object_140d1dc90::FUN_140d1dc90() const
{
    return inner->value;
}
}   // namespace f4m_140d1dc90

// @f4 0x140d1deb0
namespace f4m_140d1deb0 {
struct TuningValue {
    char pad00[0x30];
    float value;            // +0x30
};
struct TuningTable {
    void* f00;
    TuningValue* first;         // +0x08
    TuningValue* second;        // +0x10
    TuningValue* third;         // +0x18
    void* f20;
    TuningValue* offset;        // +0x28
};

extern unsigned char g_142c48d60[]; // float default for TuningTable::offset
extern unsigned char g_142d3a630[]; // float default for TuningTable::third
extern unsigned char g_1458d0ac0[]; // TuningTable*
__int64 FUN_1401ce310(int* out, int a, int b, int c);
void FUN_1401ce3a0(int* obj);
void FUN_1401ce610(__int64 target, __int64 value);
void FUN_1401ce630(__int64 target, int value);

void FUN_140d1deb0(__int64 target, float value)
{
    TuningTable* settings = *(TuningTable**)g_1458d0ac0;
    TuningValue* s = settings->first;
    unsigned int first = s ? (unsigned int)(__int64)s->value : 77;     // Q14: float goes through __int64 as in the original
    s = settings->second;
    unsigned int second = s ? (unsigned short)(__int64)s->value : 8;
    s = settings->third;
    float third = s ? s->value : *(float*)g_142d3a630;
    {   // Q14: address-taken local lives in a block that ends before the final call
        int obj;
        FUN_1401ce610(target, FUN_1401ce310(&obj, (signed char)(int)third, (unsigned short)second, (unsigned short)first));
        FUN_1401ce3a0(&obj);
    }
    s = (*(TuningTable**)g_1458d0ac0)->offset;
    float offset = s ? s->value : *(float*)g_142c48d60;
    FUN_1401ce630(target, (int)(value - offset));
}
}   // namespace f4m_140d1deb0

// @f4 0x140d1df80
namespace f4m_140d1df80 {
float FUN_140d1df80(float value)
{
    return fmodf(value, 1.0f) * 24.0f;
}
}   // namespace f4m_140d1df80

// @f4 0x140d1dfb0
namespace f4m_140d1dfb0 {
extern "C" float DAT_142c48d60;
extern "C" float DAT_142cb8f90;
extern "C" float DAT_142c4b1c0;

float FUN_140d1dfb0(float x)
{
    float a = fmodf(x, DAT_142c48d60);
    float b = a * DAT_142cb8f90;
    float c = fmodf(b, DAT_142c48d60);
    return c * DAT_142c4b1c0;
}
}   // namespace f4m_140d1dfb0
