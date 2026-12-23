// src/f4staging/f4blk_140a50000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140a50020
namespace f4m_140a50020 {
extern int DAT_145a62268;
extern unsigned char DAT_145a62260[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc9810();

void* FUN_140a50020()
{
    if ((DAT_145a62268 & 1) == 0)
    {
        DAT_145a62268 = DAT_145a62268 | 1;
        FUN_141b41d40(DAT_145a62260, "FurnitureEnterExit");
        FUN_142936bcc(FUN_142bc9810);
    }
    return DAT_145a62260;
}
}   // namespace f4m_140a50020

// @f4 0x140a50080
namespace f4m_140a50080 {
extern int DAT_145a62278;
extern unsigned char DAT_145a62270[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc9820();

void* FUN_140a50080()
{
    if ((DAT_145a62278 & 1) == 0)
    {
        DAT_145a62278 = DAT_145a62278 | 1;
        FUN_141b41d40(DAT_145a62270, "Holotape");
        FUN_142936bcc(FUN_142bc9820);
    }
    return DAT_145a62270;
}
}   // namespace f4m_140a50080

// @f4 0x140a500e0
namespace f4m_140a500e0 {
extern int DAT_145a62298;
extern unsigned char DAT_145a62290[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc9830();

void* FUN_140a500e0()
{
    if ((DAT_145a62298 & 1) == 0)
    {
        DAT_145a62298 = DAT_145a62298 | 1;
        FUN_141b41d40(DAT_145a62290, "InsideMemory");
        FUN_142936bcc(FUN_142bc9830);
    }
    return DAT_145a62290;
}
}   // namespace f4m_140a500e0

// @f4 0x140a50140
namespace f4m_140a50140 {
extern int DAT_145a62288;
extern unsigned char DAT_145a62280[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc9840();

void* FUN_140a50140()
{
    if ((DAT_145a62288 & 1) == 0)
    {
        DAT_145a62288 = DAT_145a62288 | 1;
        FUN_141b41d40(DAT_145a62280, "InspectMode");
        FUN_142936bcc(FUN_142bc9840);
    }
    return DAT_145a62280;
}
}   // namespace f4m_140a50140

// @f4 0x140a501a0
namespace f4m_140a501a0 {
extern int DAT_145a622a8;
extern unsigned char DAT_145a622a0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc9860();

void* FUN_140a501a0()
{
    if ((DAT_145a622a8 & 1) == 0)
    {
        DAT_145a622a8 = DAT_145a622a8 | 1;
        FUN_141b41d40(DAT_145a622a0, "IronSights");
        FUN_142936bcc(FUN_142bc9860);
    }
    return DAT_145a622a0;
}
}   // namespace f4m_140a501a0

// @f4 0x140a50200
namespace f4m_140a50200 {
extern int DAT_145a622b8;
extern unsigned char DAT_145a622b0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc9870();

void* FUN_140a50200()
{
    if ((DAT_145a622b8 & 1) == 0)
    {
        DAT_145a622b8 = DAT_145a622b8 | 1;
        FUN_141b41d40(DAT_145a622b0, "Loading");
        FUN_142936bcc(FUN_142bc9870);
    }
    return DAT_145a622b0;
}
}   // namespace f4m_140a50200

// @f4 0x140a50260
namespace f4m_140a50260 {
extern int DAT_145a622c8;
extern unsigned char DAT_145a622c0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc9880();

void* FUN_140a50260()
{
    if ((DAT_145a622c8 & 1) == 0)
    {
        DAT_145a622c8 = DAT_145a622c8 | 1;
        FUN_141b41d40(DAT_145a622c0, "LockpickingMode");
        FUN_142936bcc(FUN_142bc9880);
    }
    return DAT_145a622c0;
}
}   // namespace f4m_140a50260

// @f4 0x140a502c0
namespace f4m_140a502c0 {
extern int DAT_145a622d8;
extern unsigned char DAT_145a622d0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc9890();

void* FUN_140a502c0()
{
    if ((DAT_145a622d8 & 1) == 0)
    {
        DAT_145a622d8 = DAT_145a622d8 | 1;
        FUN_141b41d40(DAT_145a622d0, "LooksMenu");
        FUN_142936bcc(FUN_142bc9890);
    }
    return DAT_145a622d0;
}
}   // namespace f4m_140a502c0

// @f4 0x140a50320
namespace f4m_140a50320 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern uint32_t DAT_145a622e8;
extern FixedString DAT_145a622e0;

void FUN_141b41d40(FixedString* string, const char* text);
int FUN_142936bcc(void (*function)());
void DAT_142bc98a0();

// The "MessageMode" name, built on first use and released at exit.
const FixedString* FUN_140a50320()
{
    if (!(DAT_145a622e8 & 1))
    {
        DAT_145a622e8 |= 1;
        FUN_141b41d40(&DAT_145a622e0, "MessageMode");
        FUN_142936bcc(DAT_142bc98a0);
    }
    return &DAT_145a622e0;
}
}   // namespace f4m_140a50320

// @f4 0x140a50380
namespace f4m_140a50380 {
extern int DAT_145a622f8;
extern unsigned char DAT_145a622f0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc98b0();

void* FUN_140a50380()
{
    if ((DAT_145a622f8 & 1) == 0)
    {
        DAT_145a622f8 = DAT_145a622f8 | 1;
        FUN_141b41d40(DAT_145a622f0, "MovementDisabled");
        FUN_142936bcc(FUN_142bc98b0);
    }
    return DAT_145a622f0;
}
}   // namespace f4m_140a50380

// @f4 0x140a503e0
namespace f4m_140a503e0 {
extern int DAT_145a62308;
extern unsigned char DAT_145a62300[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc98c0();

void* FUN_140a503e0()
{
    if ((DAT_145a62308 & 1) == 0)
    {
        DAT_145a62308 = DAT_145a62308 | 1;
        FUN_141b41d40(DAT_145a62300, "None");
        FUN_142936bcc(FUN_142bc98c0);
    }
    return DAT_145a62300;
}
}   // namespace f4m_140a503e0

// @f4 0x140a50440
namespace f4m_140a50440 {
extern int DAT_145a62318;
extern unsigned char DAT_145a62310[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc98d0();

void* FUN_140a50440()
{
    if ((DAT_145a62318 & 1) == 0)
    {
        DAT_145a62318 = DAT_145a62318 | 1;
        FUN_141b41d40(DAT_145a62310, "PauseMode");
        FUN_142936bcc(FUN_142bc98d0);
    }
    return DAT_145a62310;
}
}   // namespace f4m_140a50440

// @f4 0x140a504a0
namespace f4m_140a504a0 {
extern int DAT_145a62328;
extern unsigned char DAT_145a62320[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc98e0();

void* FUN_140a504a0()
{
    if ((DAT_145a62328 & 1) == 0)
    {
        DAT_145a62328 = DAT_145a62328 | 1;
        FUN_141b41d40(DAT_145a62320, "Pipboy");
        FUN_142936bcc(FUN_142bc98e0);
    }
    return DAT_145a62320;
}
}   // namespace f4m_140a504a0

// @f4 0x140a50500
namespace f4m_140a50500 {
extern int DAT_145a62338;
extern unsigned char DAT_145a62330[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc98f0();

void* FUN_140a50500()
{
    if ((DAT_145a62338 & 1) == 0)
    {
        DAT_145a62338 = DAT_145a62338 | 1;
        FUN_141b41d40(DAT_145a62330, "PowerArmor");
        FUN_142936bcc(FUN_142bc98f0);
    }
    return DAT_145a62330;
}
}   // namespace f4m_140a50500

// @f4 0x140a50560
namespace f4m_140a50560 {
extern int DAT_145a62348;
extern unsigned char DAT_145a62340[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc9970();

void* FUN_140a50560()
{
    if ((DAT_145a62348 & 1) == 0)
    {
        DAT_145a62348 = DAT_145a62348 | 1;
        FUN_141b41d40(DAT_145a62340, "ScopeMenu");
        FUN_142936bcc(FUN_142bc9970);
    }
    return DAT_145a62340;
}
}   // namespace f4m_140a50560

// @f4 0x140a505c0
namespace f4m_140a505c0 {
extern int DAT_145a62358;
extern unsigned char DAT_145a62350[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc9980();

void* FUN_140a505c0()
{
    if ((DAT_145a62358 & 1) == 0)
    {
        DAT_145a62358 = DAT_145a62358 | 1;
        FUN_141b41d40(DAT_145a62350, "SitWaitMode");
        FUN_142936bcc(FUN_142bc9980);
    }
    return DAT_145a62350;
}
}   // namespace f4m_140a505c0

// @f4 0x140a50620
namespace f4m_140a50620 {
extern int DAT_145a62368;
extern unsigned char DAT_145a62360[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc9990();

void* FUN_140a50620()
{
    if ((DAT_145a62368 & 1) == 0)
    {
        DAT_145a62368 = DAT_145a62368 | 1;
        FUN_141b41d40(DAT_145a62360, "SleepWaitMode");
        FUN_142936bcc(FUN_142bc9990);
    }
    return DAT_145a62360;
}
}   // namespace f4m_140a50620

// @f4 0x140a50680
namespace f4m_140a50680 {
extern int DAT_145a62378;
extern unsigned char DAT_145a62370[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc99a0();

void* FUN_140a50680()
{
    if ((DAT_145a62378 & 1) == 0)
    {
        DAT_145a62378 = DAT_145a62378 | 1;
        FUN_141b41d40(DAT_145a62370, "SpecialMode");
        FUN_142936bcc(FUN_142bc99a0);
    }
    return DAT_145a62370;
}
}   // namespace f4m_140a50680

// @f4 0x140a506e0
namespace f4m_140a506e0 {
extern int DAT_145a62388;
extern unsigned char DAT_145a62380[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc99b0();

void* FUN_140a506e0()
{
    if ((DAT_145a62388 & 1) == 0)
    {
        DAT_145a62388 = DAT_145a62388 | 1;
        FUN_141b41d40(DAT_145a62380, "TerminalMode");
        FUN_142936bcc(FUN_142bc99b0);
    }
    return DAT_145a62380;
}
}   // namespace f4m_140a506e0

// @f4 0x140a50740
namespace f4m_140a50740 {
extern int DAT_145a62398;
extern unsigned char DAT_145a62390[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc99c0();

void* FUN_140a50740()
{
    if ((DAT_145a62398 & 1) == 0)
    {
        DAT_145a62398 = DAT_145a62398 | 1;
        FUN_141b41d40(DAT_145a62390, "VATS");
        FUN_142936bcc(FUN_142bc99c0);
    }
    return DAT_145a62390;
}
}   // namespace f4m_140a50740

// @f4 0x140a507a0
namespace f4m_140a507a0 {
extern int DAT_145a623a8;
extern unsigned char DAT_145a623a0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc99d0();

void* FUN_140a507a0()
{
    if ((DAT_145a623a8 & 1) == 0)
    {
        DAT_145a623a8 = DAT_145a623a8 | 1;
        FUN_141b41d40(DAT_145a623a0, "VATSPlayback");
        FUN_142936bcc(FUN_142bc99d0);
    }
    return DAT_145a623a0;
}
}   // namespace f4m_140a507a0

// @f4 0x140a50800
namespace f4m_140a50800 {
extern int DAT_145a623b8;
extern unsigned char DAT_145a623b0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc99e0();

void* FUN_140a50800()
{
    if ((DAT_145a623b8 & 1) == 0)
    {
        DAT_145a623b8 = DAT_145a623b8 | 1;
        FUN_141b41d40(DAT_145a623b0, "VertibirdMode");
        FUN_142936bcc(FUN_142bc99e0);
    }
    return DAT_145a623b0;
}
}   // namespace f4m_140a50800

// @f4 0x140a50860
namespace f4m_140a50860 {
extern int DAT_145a623c8;
extern unsigned char DAT_145a623c0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc9a00();

void* FUN_140a50860()
{
    if ((DAT_145a623c8 & 1) == 0)
    {
        DAT_145a623c8 = DAT_145a623c8 | 1;
        FUN_141b41d40(DAT_145a623c0, "WorkshopMode");
        FUN_142936bcc(FUN_142bc9a00);
    }
    return DAT_145a623c0;
}
}   // namespace f4m_140a50860

// @f4 0x140a508c0
namespace f4m_140a508c0 {
extern int DAT_145a623d8;
extern unsigned char DAT_145a623d0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc99f0();

void* FUN_140a508c0()
{
    if ((DAT_145a623d8 & 1) == 0)
    {
        DAT_145a623d8 = DAT_145a623d8 | 1;
        FUN_141b41d40(DAT_145a623d0, "WorkshopCaravanMode");
        FUN_142936bcc(FUN_142bc99f0);
    }
    return DAT_145a623d0;
}
}   // namespace f4m_140a508c0

// @f4 0x140a50920
namespace f4m_140a50920 {
extern int DAT_145a623e8;
extern unsigned char DAT_145a623e0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc97f0();

void* FUN_140a50920()
{
    if ((DAT_145a623e8 & 1) == 0)
    {
        DAT_145a623e8 = DAT_145a623e8 | 1;
        FUN_141b41d40(DAT_145a623e0, "EndingVideo");
        FUN_142936bcc(FUN_142bc97f0);
    }
    return DAT_145a623e0;
}
}   // namespace f4m_140a50920

// @f4 0x140a50980
namespace f4m_140a50980 {
extern int DAT_145a623f8;
extern unsigned char DAT_145a623f0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc9850();

void* FUN_140a50980()
{
    if ((DAT_145a623f8 & 1) == 0)
    {
        DAT_145a623f8 = DAT_145a623f8 | 1;
        FUN_141b41d40(DAT_145a623f0, "Invalid");
        FUN_142936bcc(FUN_142bc9850);
    }
    return DAT_145a623f0;
}
}   // namespace f4m_140a50980

// @f4 0x140a509f0
namespace f4m_140a509f0 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* count);
bool FUN_141b10d50(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* FUN_140a509f0(PointerEntryArray* array, uint32_t capacity)
{
    FUN_141b10fd0(array);
    FUN_141b10d00(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    FUN_141b10d50(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace f4m_140a509f0

// @f4 0x140a50a50
namespace f4m_140a50a50 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a50a50(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a50a50

// @f4 0x140a50a80
namespace f4m_140a50a80 {
void FUN_141b41d70(void* apThis);

void* FUN_140a50a80(void* apThis)
{
	FUN_141b41d70(apThis);
	return apThis;
}
}   // namespace f4m_140a50a80

// @f4 0x140a50aa0
namespace f4m_140a50aa0 {
void FUN_141b41d40(void*);

void* FUN_140a50aa0(void* apArg1)
{
    FUN_141b41d40(apArg1);
    return apArg1;
}
}   // namespace f4m_140a50aa0

// @f4 0x140a50b40
namespace f4m_140a50b40 {
struct HUDModeType;  // HUDModeType

// BSTArray<HUDModeType, BSTArrayHeapAllocator>
struct HUDModeTypeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t HUDModeTypeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(HUDModeType) */);
}
}   // namespace f4m_140a50b40

// @f4 0x140a50b90
namespace f4m_140a50b90 {
// A BSTArray on the engine heap, seen as its allocator and base parts.
struct HeapArrayParts {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void FUN_141b10d50(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSTArray<T>::reserve, one instance of the template). Makes room for count items of 0x8 bytes
// through a temporary heap-allocator functor.
void FUN_140a50b90(HeapArrayParts* array, uint32_t count)
{
    FUN_141b10d50(&array->base, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array->allocator), count, 0x8);
}
}   // namespace f4m_140a50b90

// @f4 0x140a50be0
namespace f4m_140a50be0 {
// A BSTArray on the engine heap (allocator first, then the count).
struct HeapArrayForResize : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void FUN_141b10f40(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity,
                   uint32_t count, uint32_t itemSize);  // sets the capacity for count items

// src: reasoned name (one instance of a BSTArray template). Passes the current capacity and the wanted count of
// 0x8-byte items to 0x141b10f40 with a heap-allocator functor.
void FUN_140a50be0(HeapArrayForResize* array, uint32_t count)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    FUN_141b10f40(&static_cast<BSTArrayBase&>(*array), allocator, capacity, count, 0x8);
}
}   // namespace f4m_140a50be0

// @f4 0x140a50c90
namespace f4m_140a50c90 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140a50c90(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a50c90

// @f4 0x140a50ce0
namespace f4m_140a50ce0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a50ce0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140a50ce0

// @f4 0x140a50f20
namespace f4m_140a50f20 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct GameUIModel;
struct Object2_140a50f20;
struct Object3_140a50f20;
struct Object4_140a50f20;
struct Object5_140a50f20;
struct Object6_140a50f20;
struct Object7_140a50f20;
struct Object8_140a50f20;

struct GameUIModel
{
    ~GameUIModel();
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    uint8_t pad28[0x8];
    unsigned char m30; // +0x30
    uint8_t pad31[0x27];
    void* m58; // +0x58
    uint8_t pad60[0x10];
    unsigned char m70; // +0x70
    uint8_t pad71[0x13];
    unsigned char m84; // +0x84
};

struct Object2_140a50f20
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object3_140a50f20
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object4_140a50f20
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object5_140a50f20
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object6_140a50f20
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object7_140a50f20
{
    virtual void vf0();
    virtual void* vf1(int);
};

struct Object8_140a50f20
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern Object2_140a50f20* DAT_145a64310;
extern Object3_140a50f20* DAT_145a64308;
extern Object4_140a50f20* DAT_145a64300;
extern Object5_140a50f20* DAT_145a642f8;
extern Object6_140a50f20* DAT_145a642f0;
extern Object7_140a50f20* DAT_145a60a30;
extern Object8_140a50f20* DAT_145a64368;
extern unsigned char DAT_142d171e8[];
extern unsigned char DAT_142d17200[];
extern unsigned char DAT_142d17218[];
extern unsigned char DAT_142d17230[];
extern unsigned char DAT_142d17248[];
extern unsigned char DAT_142d17290[];
extern unsigned char DAT_142d172a8[];
extern unsigned char DAT_142d172c0[];
extern unsigned char DAT_142d172d8[];
extern unsigned char DAT_142d172f0[];
extern unsigned char DAT_142d17308[];
extern unsigned char DAT_142d17320[];
extern void* DAT_145a62f40;
void* FUN_140a59760(void*);
void* FUN_140a62990(void*, void*);
void* FUN_140a62b30(void*, void*);
void* FUN_140a62cd0(void*, void*);
void* FUN_140a62e70(void*, void*);
void* FUN_140a63690(void*, void*);
void* FUN_140a63b70(void*, void*);

// src: PC_PDB_2019 0x140a50f20
GameUIModel::~GameUIModel()
{
    this->m0 = DAT_142d172c0;
    this->m8 = DAT_142d172d8;
    this->m10 = DAT_142d172f0;
    this->m18 = DAT_142d17308;
    this->m20 = DAT_142d17320;
    if (DAT_145a64310 != 0)
    {
        FUN_140a62cd0(&DAT_145a64310->m10, &this->m20);
    }
    if (DAT_145a64308 != 0)
    {
        FUN_140a62990(&DAT_145a64308->m10, this);
    }
    if (DAT_145a64300 != 0)
    {
        FUN_140a62e70(&DAT_145a64300->m10, &this->m8);
    }
    if (DAT_145a642f8 != 0)
    {
        FUN_140a62b30(&DAT_145a642f8->m10, &this->m10);
    }
    if (DAT_145a642f0 != 0)
    {
        FUN_140a63b70(&DAT_145a642f0->m10, &this->m18);
    }
    if (DAT_145a60a30 != 0)
    {
        DAT_145a60a30->vf1(0);
        DAT_145a60a30 = 0;
    }
    if (this->m84 != 0)
    {
        this->m84 = 0;
    }
    this->m58 = DAT_142d172a8;
    if (DAT_145a64368 != 0)
    {
        FUN_140a63690(&DAT_145a64368->m10, &this->m58);
    }
    if (this->m70 != 0)
    {
        this->m70 = 0;
    }
    this->m58 = DAT_142d17290;
    FUN_140a59760(&this->m30);
    this->m20 = DAT_142d17248;
    this->m18 = DAT_142d17230;
    this->m10 = DAT_142d17218;
    this->m8 = DAT_142d17200;
    this->m0 = DAT_142d171e8;
    DAT_145a62f40 = 0;

}
}   // namespace f4m_140a50f20
