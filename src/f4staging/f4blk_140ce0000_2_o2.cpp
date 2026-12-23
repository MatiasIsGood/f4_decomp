// src/f4staging/f4blk_140ce0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <atomic>
#include <new>
#include <intrin.h>
#include <windows.h>

// @f4 0x140ce21d0
namespace f4m_140ce21d0 {
// FUN_140ce21d0: sets up an empty scrap array of pointer-sized entries and reserves room for
// a_capacity of them. Returns the array.

void FUN_141b10d00(BSTArrayBase* a_base);
void FUN_141b10d50(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor* a_functor, uint32_t a_capacity,
                   uint32_t a_valueSize);

struct ScrapPointerArray
{
    ScrapPointerArray* FUN_140ce21d0(uint32_t a_capacity);

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

ScrapPointerArray* ScrapPointerArray::FUN_140ce21d0(uint32_t a_capacity)
{
    allocator.heap = 0;
    allocator.data = 0;
    allocator.capacity = 0;
    FUN_141b10d00(&base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, &functor, a_capacity, sizeof(void*));
    return this;
}
}   // namespace f4m_140ce21d0

// @f4 0x140ce2240
namespace f4m_140ce2240 {
// A scratch-memory allocator: a block pointer, a second pointer and a capacity.
class BSScrapArrayAllocator {
public:
    void* field_00;
    void* field_08;
    uint32_t field_10;
};

struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t itemSize);

// Constructs an empty scratch array and reserves room for the requested number of eight byte items.
ScrapArray* FUN_140ce2240(ScrapArray* array, uint32_t capacity)
{
    array->allocator.field_00 = 0;
    array->allocator.field_08 = 0;
    array->allocator.field_10 = 0;
    FUN_141b10d00(&array->base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    FUN_141b10d50(&array->base, functor, capacity, 8);
    return array;
}
}   // namespace f4m_140ce2240

// @f4 0x140ce22f0
namespace f4m_140ce22f0 {
class TESForm {
public:
    static TESForm* GetFormByNumericID(unsigned int aiFormID);

    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void* AsReference();
    char pad08[0x1a - 0x08];
    unsigned char formType;                 // 0x1a
};

struct BGSFormChanges {
    unsigned int iChangeFlags;
    unsigned int pad04;
    void* UnloadedFormBuffer;               // 0x08
};

namespace {
struct SaveForm {
    SaveForm(unsigned int aiFormID, const BGSFormChanges& arChanges);

    unsigned int uiType;                    // 0x00
    unsigned int uiFormID;                  // 0x04
};

// src: PC_PDB_2019 0x140ce22f0
SaveForm::SaveForm(unsigned int aiFormID, const BGSFormChanges& arChanges)
{
    uiFormID = aiFormID;
    if (!arChanges.UnloadedFormBuffer) {
        TESForm* pForm = TESForm::GetFormByNumericID(aiFormID);
        if (pForm) {
            unsigned int type = pForm->formType;
            uiType = type + (pForm->AsReference() ? 0x9f : 0);
            return;
        }
    }
    uiType = 0xFFFFFFFF;
}
}
}   // namespace f4m_140ce22f0

// @f4 0x140ce2350
namespace f4m_140ce2350 {
extern "C" void* FUN_142936d38(void* dest, const void* src, size_t count);

struct FUN_140ce2350_Struct {
    uint8_t unk00[0x64];
};

extern "C" void* FUN_140ce2350(FUN_140ce2350_Struct* self)
{
    memset(self, 0, 0x64);
    return self;
}
}   // namespace f4m_140ce2350

// @f4 0x140ce2370
namespace f4m_140ce2370 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140ce2370();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140ce2370()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140ce2370

// @f4 0x140ce23a0
namespace f4m_140ce23a0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140ce23a0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140ce23a0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140ce23a0

// @f4 0x140ce23d0
namespace f4m_140ce23d0 {
struct BGSLoadFormData;  // BGSLoadFormData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSLoadFormData*, BSTArrayHeapAllocator>
struct BGSLoadFormDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140ce23d0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSLoadFormDataPtrArray::FUN_140ce23d0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140ce23d0

// @f4 0x140ce2410
namespace f4m_140ce2410 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140ce2410();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140ce2410()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140ce2410

// @f4 0x140ce2440
namespace f4m_140ce2440 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140ce2440();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140ce2440()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140ce2440

// @f4 0x140ce2490
namespace f4m_140ce2490 {
struct Node_140ce2490 {
    uint8_t unk00[0x40];
    union {
        void* children[5];
        Node_140ce2490* next;
    };
    uint32_t count;
};

struct Tree_140ce2490;
extern "C" void FUN_140ce0ac0(Tree_140ce2490* self, void** child, void* scratch, bool flag);
extern "C" void FUN_141b138c0(Tree_140ce2490* self, void* node);
extern "C" void FUN_141b13890(Tree_140ce2490* self);

struct Tree_140ce2490 {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node_140ce2490* root;
    Node_140ce2490* freeList;

    void FUN_140ce2490();
};

void Tree_140ce2490::FUN_140ce2490() {
    Node_140ce2490* r = root;
    if (r != nullptr) {
        uint32_t n = r->count;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                FUN_140ce0ac0(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            FUN_140ce0ac0(this, p, &scratch, true);
        }
        FUN_141b138c0(this, r);
        cap -= 4;
    }
    root = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node_140ce2490* cur = freeList; cur != nullptr; ) {
        Node_140ce2490* p = cur;
        cur = cur->next;
        FUN_141b138c0(this, p);
    }
    size = 0;
    FUN_141b13890(this);
}
}   // namespace f4m_140ce2490

// @f4 0x140ce25a0
namespace f4m_140ce25a0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_140ce3870(void* key, void* val);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void FUN_140ce25a0(uint8_t* self) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 8) != nullptr) {
                FUN_140ce3870(table, table + 4);
                *reinterpret_cast<void**>(table + 8) = nullptr;
            }
            table += 0x10;
        }
        HeapFree(*reinterpret_cast<void**>(self + 0x20));
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
        return;
    }
    *reinterpret_cast<uint64_t*>(self + 4) = 0;
    *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
}
}   // namespace f4m_140ce25a0

// @f4 0x140ce2690
namespace f4m_140ce2690 {
void FUN_141b0f450(char*, uint32_t*);
char* FUN_141b0e470(char*);
void FUN_141b14580(char*, char*);
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140ce2690(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x1000));
    if (value1 != arg0) {
        uint32_t value2 = DAT_1438cce00;
        if (value2 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        char* result4 = FUN_141b0e470(DAT_1438cc980);
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x1000));
        FUN_141b14580(result4, value5);
    }
}
}   // namespace f4m_140ce2690

// @f4 0x140ce2720
namespace f4m_140ce2720 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140ce2720();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140ce2720()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140ce2720

// @f4 0x140ce2750
namespace f4m_140ce2750 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140ce2750();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140ce2750()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140ce2750

// @f4 0x140ce28b0
namespace f4m_140ce28b0 {
// addr: 0x140ce28b0
// src: public PC_PDB_2019 0x140ce28b0

namespace BSContainer
{
    enum ForEachResult : int
    {
        kStop = 0,
        kContinue = 1
    };
}

class BGSUnloadedFormBuffer_140ce28b0
{
public:
    void* unk00;  // 0x00
};

class BGSFormChanges_140ce28b0
{
public:
    uint32_t iChangeFlags;                                // 0x00
    uint32_t unk04;                                       // 0x04
    BGSUnloadedFormBuffer_140ce28b0 UnloadedFormBuffer;   // 0x08
};

template <class T1, class T2>
struct BSTTuple_140ce28b0
{
    BSTTuple_140ce28b0(T1 aFirst, T2 aSecond) : first(aFirst), second(aSecond) {}

    T1 first;   // 0x00
    T2 second;  // 0x04
};

class BSScrapArrayAllocator;

typedef BSTTuple_140ce28b0<unsigned int, unsigned int> FormTuple_140ce28b0;

unsigned int FUN_140d0b0b0(const BGSUnloadedFormBuffer_140ce28b0* apBuffer);

template <class T>
class BSScrapArray_140ce28b0
{
public:
    BSScrapArrayAllocator* allocator;  // 0x00
    void* data;                        // 0x08
    uint32_t capacity;                 // 0x10
    uint32_t unk14;                    // 0x14
    BSTArrayBase base;                 // 0x18
};

struct GatherChangedFormsFunctor_140ce28b0
{
    BSScrapArray_140ce28b0<FormTuple_140ce28b0> FormArray;  // 0x00

    BSContainer::ForEachResult FUN_140ce28b0(unsigned int auiFormID, const BGSFormChanges_140ce28b0& arChanges);
};

BSContainer::ForEachResult GatherChangedFormsFunctor_140ce28b0::FUN_140ce28b0(unsigned int auiFormID, const BGSFormChanges_140ce28b0& arChanges)
{
    unsigned int uiFlags = FUN_140d0b0b0(&arChanges.UnloadedFormBuffer);
    BSScrapArray_140ce28b0<FormTuple_140ce28b0>* arr = &FormArray;
    uint32_t cap = arr->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(reinterpret_cast<BSScrapArrayAllocator*>(arr));
    uint32_t index = arr->base.AddUninitialized(functor, cap, 8);
    if (index != 0xffffffff) {
        FormTuple_140ce28b0* slot = &static_cast<FormTuple_140ce28b0*>(arr->data)[index];
        if (slot != NULL) {
            slot->first = auiFormID; slot->second = uiFlags;
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140ce28b0

// @f4 0x140ce2940
namespace f4m_140ce2940 {
void FUN_140ce0820(char*, char*, void*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140ce2940(char* arg0, char* arg1, char* arg2)
{
    struct Local20 {
        uint32_t f0;
        uint32_t unused4;
        char* f8;
    };
    Local20 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arg2);
    out1.f0 = value1;
    char* value2 = *reinterpret_cast<char**>((arg2 + 0x8));
    out1.f8 = value2;
    FUN_140ce0820(arg0, arg1, &out1);
    return 1;
}
}   // namespace f4m_140ce2940

// @f4 0x140ce2970
namespace f4m_140ce2970 {
extern "C" void FUN_140023740(void* self, void** out);
extern "C" void FUN_140cd81c0(void* self, uint32_t* out, uint32_t a);
extern "C" int FUN_140ceaa80(void* self, uint32_t a);
extern "C" void FUN_140d88a40(void* self, bool flag);
extern "C" void* DAT_145a73360;

struct Cls_140ce2970 {
    uint8_t unk00[0x14];
    uint32_t unk14;
    uint8_t unk18[0x2e8];
    void* unk300;
};

struct RefCounted_140ce2970 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" int FUN_140ce2970(void* self, void* unused, void* handle)
{
    void* result = nullptr;
    FUN_140023740(handle, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        Cls_140ce2970* obj = reinterpret_cast<Cls_140ce2970*>(ptr);
        if (obj->unk300 != nullptr) {
            void* global = DAT_145a73360;
            uint32_t val;
            FUN_140cd81c0(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(global) + 0x350), &val, obj->unk14);
            if (FUN_140ceaa80(obj, val) == 0) {
                FUN_140d88a40(obj, true);
            }
        }
        RefCounted_140ce2970* rc = reinterpret_cast<RefCounted_140ce2970*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long v = old - 1;
        if ((v & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return 1;
}
}   // namespace f4m_140ce2970

// @f4 0x140ce2a00
namespace f4m_140ce2a00 {
struct Target_140ce2a00
{
    virtual void v0();
};

struct Handler_140ce2a00
{
    void* a;
    void* b;
};

void FUN_1403df920(void* a, void* b, int c);
void FUN_140cdc6f0(void* a, void* b, void* c);
extern void* DAT_145a73360;

struct Obj_140ce2a00
{
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual void d11();
    virtual void d12();
    virtual void d13();
    virtual void d14();
    virtual void d15();
    virtual void d16();
    virtual void d17();
    virtual void d18();
    virtual void d19();
    virtual void d20();
    virtual void d21();
    virtual void d22();
    virtual void d23();
    virtual void d24();
    virtual void d25();
    virtual void d26();
    virtual void d27();
    virtual void d28();
    virtual void d29();
    virtual void d30();
    virtual void d31();
    virtual void d32();
    virtual void d33();
    virtual void d34();
    virtual void d35();
    virtual void d36();
    virtual void d37();
    virtual void d38();
    virtual void d39();
    virtual void d40();
    virtual void d41();
    virtual void d42();
    virtual void d43();
    virtual void d44();
    virtual void d45();
    virtual void d46();
    virtual void d47();
    virtual void d48();
    virtual void d49();
    virtual void d50();
    virtual void* GetThing();
};

struct Arg_140ce2a00
{
    Obj_140ce2a00* obj;
};

int FUN_140ce2a00(Handler_140ce2a00* self, Arg_140ce2a00* arg)
{
    if (self->a)
    {
        if (arg->obj->GetThing())
            FUN_1403df920(self->a, arg->obj, 0);
    }
    FUN_140cdc6f0(DAT_145a73360, arg->obj, self->b);
    return 1;
}
}   // namespace f4m_140ce2a00

// @f4 0x140ce2a80
namespace f4m_140ce2a80 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140ce2a80(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140ce2a80

// @f4 0x140ce2ad0
namespace f4m_140ce2ad0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140cd7fb0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140ce2ad0(void* apArg1, int apArg2)
{
    FUN_140cd7fb0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140ce2ad0

// @f4 0x140ce2b30
namespace f4m_140ce2b30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140cdbb20(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140ce2b30(void* apArg1, int apArg2)
{
    FUN_140cdbb20(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140ce2b30

// @f4 0x140ce2b90
namespace f4m_140ce2b90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140ce2b90(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140ce2b90

// @f4 0x140ce2be0
namespace f4m_140ce2be0 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t FUN_140ce2be0(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_140ce2be0

// @f4 0x140ce2c40
namespace f4m_140ce2c40 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140ce2c40(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140ce2c40

// @f4 0x140ce2de0
namespace f4m_140ce2de0 {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t FUN_140ce2de0(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace f4m_140ce2de0

// @f4 0x140ce2e20
namespace f4m_140ce2e20 {
struct Anonymous_namespace_SaveForm;  // `anonymous_namespace'::SaveForm
class ScrapHeap;

// BSTArray<`anonymous_namespace'::SaveForm, BSScrapArrayAllocator>
struct Anonymous_namespace_SaveFormArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_SaveFormArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(`anonymous_namespace'::SaveForm) */);
}
}   // namespace f4m_140ce2e20

// @f4 0x140ce2e60
namespace f4m_140ce2e60 {
struct Output
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

struct SourceRecord
{
    uint8_t unknown000[0x10];
};

struct SourceTable
{
    SourceRecord unknown000[4];
    uint64_t unknown040[4];
};

void FUN_140ce2e60(Output* output, SourceTable* source, uint32_t index)
{
    memcpy_s(output, 16, &source->unknown000[index], 16);
    output->unknown010 = source->unknown040[index + 1];
}
}   // namespace f4m_140ce2e60

// @f4 0x140ce2eb0
namespace f4m_140ce2eb0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140ce2eb0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140ce2eb0

// @f4 0x140ce2fd0
namespace f4m_140ce2fd0 {
struct BGSLoadFormData;  // BGSLoadFormData

// BSTArray<BGSLoadFormData*, BSTArrayHeapAllocator>
struct BGSLoadFormDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSLoadFormDataPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140ce2fd0
