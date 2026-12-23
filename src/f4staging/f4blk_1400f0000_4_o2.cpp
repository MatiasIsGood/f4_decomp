// src/f4staging/f4blk_1400f0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x1400f40b0
namespace f4m_1400f40b0 {
namespace Scaleform {
class SysAllocBase
{
public:
    virtual ~SysAllocBase();
    virtual bool initHeapEngine(const void* heapDesc);
    virtual bool shutdownHeapEngine();
};

// src: PC_PDB_2019 0x1400f40b0
bool SysAllocBase::initHeapEngine(const void* heapDesc)
{
    return false;
}
}
}   // namespace f4m_1400f40b0

// @f4 0x1400f40c0
namespace f4m_1400f40c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0efd0(void*, void*, int, unsigned char);
void FUN_141b0f450(void*, void*);

void FUN_1400f40c0(int apArg1, void* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0efd0(DAT_1438cc980, apArg2, apArg1, 1);
}
}   // namespace f4m_1400f40c0

// @f4 0x1400f4110
namespace f4m_1400f4110 {
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b0f2e0(void* allocator, void* object, bool aligned);

void FUN_1400f4110(void* object)
{
    if (object == nullptr)
        return;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, object, true);
}
}   // namespace f4m_1400f4110

// @f4 0x1400f4160
namespace f4m_1400f4160 {
struct FunctionTable_1400f4160
{
    void (*callback)(void* holder, uint64_t arg);
};

struct CallbackTarget_1400f4160
{
    uint64_t unk00;
    uint64_t unk08;
    uint8_t flag;
};

struct CallbackHolder_1400f4160
{
    FunctionTable_1400f4160* table;
    CallbackTarget_1400f4160* target;
};

bool FUN_14203a9f0();

bool FUN_1400f4160(CallbackHolder_1400f4160* holder)
{
    bool result = FUN_14203a9f0();
    CallbackTarget_1400f4160* target = holder->target;
    if (target != nullptr)
    {
        target->flag = 0;
        FunctionTable_1400f4160* table = holder->table;
        table->callback(holder, 0);
        holder->target = nullptr;
    }
    return result;
}
}   // namespace f4m_1400f4160

// @f4 0x1400f41b0
namespace f4m_1400f41b0 {
namespace Scaleform {
class SysAllocBase
{
public:
    virtual ~SysAllocBase();
    virtual bool initHeapEngine(const void* heapDesc);
    virtual bool shutdownHeapEngine();
};

// src: PC_PDB_2019 0x1400f41b0
bool SysAllocBase::shutdownHeapEngine()
{
    return true;
}
}
}   // namespace f4m_1400f41b0

// @f4 0x1400f41c0
namespace f4m_1400f41c0 {
extern void (*DAT_142c17920)(void);

void FUN_1400f41c0(void)
{
    DAT_142c17920();
    return;
}
}   // namespace f4m_1400f41c0

// @f4 0x1400f41d0
namespace f4m_1400f41d0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1400f41d0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1400f41d0

// @f4 0x1400f41f0
namespace f4m_1400f41f0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1400f41f0(void **item);
};

bool HolderStub::FUN_1400f41f0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1400f41f0

// @f4 0x1400f4230
namespace f4m_1400f4230 {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 FUN_1400f4230(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace f4m_1400f4230

// @f4 0x1400f4250
namespace f4m_1400f4250 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1400f4250(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1400f4250

// @f4 0x1400f4260
namespace f4m_1400f4260 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1400f4260(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400f4260

// @f4 0x1400f42b0
namespace f4m_1400f42b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1400f42b0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1400f42b0

// @f4 0x1400f4320
namespace f4m_1400f4320 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_1400f4320(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_1400f4320

// @f4 0x1400f4380
namespace f4m_1400f4380 {
// FUN_1400f4380: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_1400f4380;

class Checker_1400f4380 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_1400f4380* a_item);  // 20
};

struct Callback_1400f4380 {
    bool*              result;   // 00
    Checker_1400f4380* checker;  // 08

    uint32_t FUN_1400f4380(void* a_key, Item_1400f4380* a_item);
};

uint32_t Callback_1400f4380::FUN_1400f4380(void* a_key, Item_1400f4380* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_1400f4380

// @f4 0x1400f43c0
namespace f4m_1400f43c0 {
extern "C" void FUN_141ca7bd0(void* self, uint32_t a, uint32_t b, bool c);
extern "C" void FUN_1403b1080(void* a, void* b, void* c);
extern "C" void* DAT_142c55708;

struct AddCellGrassTask_1400f43c0 {
    void* vtable;
    uint8_t unk08[0x58];
    void* ptr60;
    uint32_t unk68;
    uint32_t unk6c;
    uint8_t unk70;
};

extern "C" AddCellGrassTask_1400f43c0* FUN_1400f43c0(AddCellGrassTask_1400f43c0* self, void* arg)
{
    FUN_141ca7bd0(self, 4, 0, true);
    self->vtable = &DAT_142c55708;
    self->ptr60 = arg;
    self->unk70 = 0;
    FUN_1403b1080(arg, &self->unk68, &self->unk6c);
    return self;
}
}   // namespace f4m_1400f43c0

// @f4 0x1400f45a0
namespace f4m_1400f45a0 {
struct Object;

struct Member70_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x60];
	unsigned __int64 u60;
	char pad68[0x8];
	Member70_Object k70;
};

extern unsigned __int64 DAT_1458d0a98;
void FUN_14018ff20(unsigned __int64, unsigned __int64, void*);

void FUN_1400f45a0(Object* apThis)
{
	FUN_14018ff20(DAT_1458d0a98, apThis->u60, &apThis->k70);
}
}   // namespace f4m_1400f45a0

// @f4 0x1400f46d0
namespace f4m_1400f46d0 {
struct Object;
struct Owner;
Owner* FUN_140100e90(Object* object);
void FUN_14010db70(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1400f46d0(Object* object)
{
    FUN_14010db70(FUN_140100e90(object), object);
}
}   // namespace f4m_1400f46d0
