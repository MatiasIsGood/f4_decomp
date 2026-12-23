// src/f4staging/f4blk_142600000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14260b080
namespace f4m_14260b080 {
void FUN_14260ac20(void* apThis);

void* FUN_14260b080(void* apThis)
{
	FUN_14260ac20(apThis);
	return apThis;
}
}   // namespace f4m_14260b080

// @f4 0x14260b570
namespace f4m_14260b570 {
extern const char DAT_142c4bb83;
extern const char DAT_143050348;

struct CollectLogRequest_14260b570
{
    const void* vtable;
    uint8_t unk08[0x22668 - 0x08];
    uint64_t unk22668;
    uint64_t unk22670;
    uint64_t unk22678;
    uint64_t unk22680;
    uint16_t unk22688;
};

void FUN_14260aed0(CollectLogRequest_14260b570* self, int id, void* context, const char* text, int count, void* extra, bool flag);

CollectLogRequest_14260b570* FUN_14260b570(CollectLogRequest_14260b570* self, void* context, void* extra)
{
    FUN_14260aed0(self, 14, context, &DAT_142c4bb83, 1, extra, false);

    self->vtable = &DAT_143050348;
    memset(&self->unk22668, 0, 0x22);
    self->unk22670 = self->unk22668;

    return self;
}
}   // namespace f4m_14260b570

// @f4 0x14260b820
namespace f4m_14260b820 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    int m0;
    int m4;
    unsigned char m8;
    uint8_t pad9[0x7];
    void* m10;
    uint8_t pad18[0x208];
    void* m220;
    unsigned char m228;
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8;
    unsigned char m10;
};

struct Object3
{
    uint8_t pad0[0x10];
    unsigned char m10;
};

extern "C" void FUN_1425fc510(void*, void*, void*);

Object* FUN_14260b820(Object* apArg1, int apArg2, int apArg3, Object2* apArg4)
{
    apArg1->m0 = apArg2;
    apArg1->m4 = apArg3;
    apArg1->m10 = 0;
    Object3* sub = (Object3*)&apArg1->m8;
    sub->m10 = 0;
    FUN_1425fc510(sub, &apArg4->m10, apArg4->m8);
    apArg4->m8 = 0;
    apArg4->m10 = 0;
    (&apArg1->m220)[0] = 0;
    Object* result = apArg1;
    apArg1->m228 = 0;
    return result;
}
}   // namespace f4m_14260b820

// @f4 0x14260b890
namespace f4m_14260b890 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void FUN_14260b890(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_14260b890

// @f4 0x14260b8a0
namespace f4m_14260b8a0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void FUN_14260b8a0(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_14260b8a0

// @f4 0x14260b8b0
namespace f4m_14260b8b0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void FUN_14260b8b0(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_14260b8b0

// @f4 0x14260b8c0
namespace f4m_14260b8c0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_14260b8c0(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14260b8c0

// @f4 0x14260b8f0
namespace f4m_14260b8f0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_14260b8f0(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14260b8f0

// @f4 0x14260b920
namespace f4m_14260b920 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_14260b920(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14260b920

// @f4 0x14260b950
namespace f4m_14260b950 {
struct RawVectorStorage
{
    void* begin;
    void* end;
    void* capacityEnd;
};

extern void (*DAT_1465a34c0)(void* memory);

// src: reasoned name; frees a vector allocation and resets its storage pointers.
void ReleaseRawVectorAllocation(RawVectorStorage* vector)
{
    if (vector->begin) {
        DAT_1465a34c0(vector->begin);
        vector->begin = 0;
        vector->end = 0;
        vector->capacityEnd = 0;
    }
}
}   // namespace f4m_14260b950

// @f4 0x14260b980
namespace f4m_14260b980 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_14260b980(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14260b980

// @f4 0x14260b9b0
namespace f4m_14260b9b0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_14260b9b0(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14260b9b0

// @f4 0x14260b9e0
namespace f4m_14260b9e0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_14260b9e0(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14260b9e0

// @f4 0x14260ba10
namespace f4m_14260ba10 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_14260ba10(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14260ba10

// @f4 0x14260ba40
namespace f4m_14260ba40 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_14260ba40(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14260ba40

// @f4 0x14260ba70
namespace f4m_14260ba70 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_14260ba70(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14260ba70

// @f4 0x14260baa0
namespace f4m_14260baa0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_14260baa0(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14260baa0

// @f4 0x14260bad0
namespace f4m_14260bad0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_14260bad0(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14260bad0

// @f4 0x14260bb00
namespace f4m_14260bb00 {
struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

void FUN_14260bb00(ArrayBuffer* buffer)
{
    void* data = buffer->data;
    if (data != buffer->end)
        buffer->end = data;
    buffer->size = 0;
    if (data != NULL)
    {
        DAT_1465a34c0(data);
        buffer->data = NULL;
        buffer->end = NULL;
        buffer->capacity = NULL;
    }
}
}   // namespace f4m_14260bb00

// @f4 0x14260bb50
namespace f4m_14260bb50 {
struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

void FUN_14260bb50(ArrayBuffer* buffer)
{
    void* data = buffer->data;
    if (data != buffer->end)
        buffer->end = data;
    buffer->size = 0;
    if (data != NULL)
    {
        DAT_1465a34c0(data);
        buffer->data = NULL;
        buffer->end = NULL;
        buffer->capacity = NULL;
    }
}
}   // namespace f4m_14260bb50

// @f4 0x14260bba0
namespace f4m_14260bba0 {

extern void (*DAT_1465a34c0)(void*);

struct HeapVector;
// FUN_14260bba0: destroy the live element range, then release the backing block.
// The catch keeps a cleared state if element destruction throws.
// src: the RTTI-named DestroyRange_14260f460 callee and the field layout of its element stride.
struct Elem_14260f460;
void FUN_14260d790(HeapVector* self);
void FUN_14260f460(HeapVector* self, Elem_14260f460* first, Elem_14260f460* last);

// The heap part of the vector: it destroys what it holds and frees its block when it goes away.
struct HeapVector
{
    ~HeapVector()
    {
        if (first)
        {
            FUN_14260f460(this, first, last);
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }

    Elem_14260f460* first;
    Elem_14260f460* last;
    Elem_14260f460* limit;
};

struct VectorState_14260bba0
{
    __forceinline ~VectorState_14260bba0()
    {
        Elem_14260f460* first = heap.first;
        Elem_14260f460* last = heap.last;
        if (first == last)
            FUN_14260d790(&heap);
        else
        {
            FUN_14260f460(&heap, first, last);
            heap.last = heap.first;
        }
        count = 0;
    }

    HeapVector heap;
    uint64_t count;
};

void FUN_14260bba0(VectorState_14260bba0* self)
{
    self->~VectorState_14260bba0();
}

}   // namespace f4m_14260bba0

// @f4 0x14260bc20
namespace f4m_14260bc20 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_14260bc20(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14260bc20

// @f4 0x14260bc50
namespace f4m_14260bc50 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_14260bc50(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14260bc50

// @f4 0x14260bc80
namespace f4m_14260bc80 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_14260bc80(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14260bc80

// @f4 0x14260bcb0
namespace f4m_14260bcb0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_14260bcb0(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14260bcb0

// @f4 0x14260bce0
namespace f4m_14260bce0 {
extern uint64_t (*DAT_1465a34c0)(uint64_t);

void FUN_14260bce0(uint64_t arg1)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x80);
    if (!(value131 == 0)) {
        DAT_1465a34c0(value131);
        *reinterpret_cast<uint64_t*>(arg1 + 0x80) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x88) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x90) = static_cast<uint64_t>(0);
    }
    const uint64_t value541 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value541 == 0)) {
        DAT_1465a34c0(value541);
        *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    }
}
}   // namespace f4m_14260bce0

// @f4 0x14260bd40
namespace f4m_14260bd40 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct Member_142624a70 {
    ~Member_142624a70();   // 0x14260c2a0
};

struct Base_142624a70 {
    virtual ~Base_142624a70();   // 0x14260c030
};

struct HttpRequest_14260bd40 : public Base_142624a70 {
    char unk08[0x215d0];
    Member_142624a70 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14260bd40();
};

// src: PDB 1.10.155
HttpRequest_14260bd40::~HttpRequest_14260bd40() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14260bd40

// @f4 0x14260bda0
namespace f4m_14260bda0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_14260bda0(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14260bda0

// @f4 0x14260bdd0
namespace f4m_14260bdd0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_14260bdd0(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14260bdd0

// @f4 0x14260be00
namespace f4m_14260be00 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_14260be00(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14260be00

// @f4 0x14260be30
namespace f4m_14260be30 {
typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

struct Buffer
{
    void* data;
    uint64_t unknown008;
    uint64_t unknown010;
    uint8_t unknown018[0x88];
    uint8_t active;
};

void FUN_14260be30(Buffer* buffer)
{
    if (buffer->active != 0)
    {
        if (buffer->data != NULL)
        {
            DAT_1465a34c0(buffer->data);
            buffer->data = NULL;
            buffer->unknown008 = 0;
            buffer->unknown010 = 0;
        }
        buffer->active = 0;
    }
}
}   // namespace f4m_14260be30

// @f4 0x14260be70
namespace f4m_14260be70 {
typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

struct Buffer
{
    void* data;
    uint64_t unknown008;
    uint64_t unknown010;
    uint8_t unknown018[0x88];
    uint8_t active;
};

void FUN_14260be70(Buffer* buffer)
{
    if (buffer->active != 0)
    {
        if (buffer->data != NULL)
        {
            DAT_1465a34c0(buffer->data);
            buffer->data = NULL;
            buffer->unknown008 = 0;
            buffer->unknown010 = 0;
        }
        buffer->active = 0;
    }
}
}   // namespace f4m_14260be70

// @f4 0x14260beb0
namespace f4m_14260beb0 {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void FUN_14260beb0(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace f4m_14260beb0

// @f4 0x14260bec0
namespace f4m_14260bec0 {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void FUN_14260bec0(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace f4m_14260bec0

// @f4 0x14260bed0
namespace f4m_14260bed0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14260bed0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14260bed0

// @f4 0x14260bf10
namespace f4m_14260bf10 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14260bf10(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14260bf10

// @f4 0x14260bf50
namespace f4m_14260bf50 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14260bf50(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14260bf50

// @f4 0x14260bf90
namespace f4m_14260bf90 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_14260bf90(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14260bf90

// @f4 0x14260bfc0
namespace f4m_14260bfc0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_14260bfc0(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14260bfc0

// @f4 0x14260bff0
namespace f4m_14260bff0 {
typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

struct Buffer
{
    void* data;
    uint64_t unknown008;
    uint64_t unknown010;
};

extern void FUN_14260f460(Buffer* object, void* data, uint64_t count);

void FUN_14260bff0(Buffer* object)
{
    if (object->data != NULL)
    {
        FUN_14260f460(object, object->data, object->unknown008);
        DAT_1465a34c0(object->data);
        object->data = NULL;
        object->unknown008 = 0;
        object->unknown010 = 0;
    }
}
}   // namespace f4m_14260bff0
