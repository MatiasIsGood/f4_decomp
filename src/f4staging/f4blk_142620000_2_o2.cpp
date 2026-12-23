// src/f4staging/f4blk_142620000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>
#include <stdint.h>

// @f4 0x142622000
namespace f4m_142622000 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_142622000(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142622000

// @f4 0x142622030
namespace f4m_142622030 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_142622030(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142622030

// @f4 0x142622060
namespace f4m_142622060 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_142622060(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142622060

// @f4 0x142622090
namespace f4m_142622090 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_142622090(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142622090

// @f4 0x1426220c0
namespace f4m_1426220c0 {
extern "C" {
    extern void* const DAT_1465a34c0;
}

typedef struct {
    void* p0;
    void* p8;
    void* p10;
    void* p18;
} Ctx;

extern "C" void FUN_1426234b0(Ctx* self, void* a, void* b);
extern "C" void FUN_142623d60(Ctx* self, void* a, void* b);

void FUN_1426220c0(Ctx* self)
{
    try {
        void* p0 = self->p0;
        void* p8 = self->p8;
        if (p0 == p8) {
            FUN_1426234b0(self, p0, p8);
        } else {
            FUN_142623d60(self, p0, p8);
            self->p8 = self->p0;
        }
        void* z = 0;
        self->p18 = z;
        if (self->p0) {
            FUN_142623d60(self, self->p0, self->p8);
            ((void (*)(void*))DAT_1465a34c0)(self->p0);
            self->p0 = z;
            self->p8 = z;
            self->p10 = z;
        }
    } catch (...) {
        self->p0 = 0;
    }
}
}   // namespace f4m_1426220c0

// @f4 0x142622140
namespace f4m_142622140 {
struct FUN_142622140_State
{
    void* first;
    void* last;
    void* unk10;
    void* unk18;
};

struct FUN_142622140_Slot
{
    void* value;

    ~FUN_142622140_Slot() { value = nullptr; }
};

struct Alloc_142622140
{
};

void FUN_142623550(FUN_142622140_State* state);
void FUN_142621120(void* first, void* last, void* out, Alloc_142622140 alloc);
extern void (*DAT_1465a34c0)(void* value);

void FUN_142622140(FUN_142622140_State* self)
{
    FUN_142622140_State* state = self;

    if (state->first == state->last)
    {
        FUN_142623550(state);
    }
    else
    {
        FUN_142622140_Slot out;
        Alloc_142622140 alloc;
        FUN_142621120(state->first, state->last, &out, alloc);
        state->last = state->first;
    }

    state->unk18 = nullptr;

    if (state->first != nullptr)
    {
        Alloc_142622140 alloc2;
        FUN_142621120(state->first, state->last, &self, alloc2);
        DAT_1465a34c0(state->first);
        state->first = nullptr;
        state->last = nullptr;
        state->unk10 = nullptr;
    }
}
}   // namespace f4m_142622140

// @f4 0x1426221d0
namespace f4m_1426221d0 {
struct ElementHeapStorage;
void FUN_1426240b0(ElementHeapStorage*);
struct ElementHeapStorage {
    void* begin;
    void* end;
    void* capacityEnd;
    ~ElementHeapStorage() { FUN_1426240b0(this); }
};

struct ElementContainer {
    ElementHeapStorage heap;
    size_t inlineSize;
    ~ElementContainer();
};
void ClearElementResources(ElementContainer*);
void FUN_142624590(ElementContainer*);

// src: reasoned from inline and heap element destruction followed by storage release
ElementContainer::~ElementContainer() {
    if (heap.begin == heap.end)
        ClearElementResources(this);
    else
        FUN_142624590(this);
    inlineSize = 0;
}
}   // namespace f4m_1426221d0

// @f4 0x142622210
namespace f4m_142622210 {
struct _Elem_142623e80;

struct FixedVectorMediaLink
{
    _Elem_142623e80* first;
    _Elem_142623e80* last;
    _Elem_142623e80* capacityEnd;
    uint64_t inlineCount;
};

void FUN_142623700(FixedVectorMediaLink* self);
void DestroyRange_142623e80(void* self, _Elem_142623e80* first, _Elem_142623e80* last);

extern void (*DAT_1465a34c0)(void*);

void FUN_142622210(FixedVectorMediaLink* self)
{
    try
    {
        _Elem_142623e80* first = self->first;
        _Elem_142623e80* last = self->last;
        if (first == last)
            FUN_142623700(self);
        else
        {
            DestroyRange_142623e80(self, first, last);
            self->last = self->first;
        }
        self->inlineCount = 0;
        if (self->first != nullptr)
        {
            DestroyRange_142623e80(self, self->first, self->last);
            DAT_1465a34c0(self->first);
            self->first = nullptr;
            self->last = nullptr;
            self->capacityEnd = nullptr;
        }
    }
    catch (...)
    {
        self->inlineCount = 0;
    }
}
}   // namespace f4m_142622210

// @f4 0x142622290
namespace f4m_142622290 {
struct FUN_142622140_State
{
    void* first;
    void* last;
    void* unk10;
    void* unk18;
};

struct FUN_142622140_Slot
{
    void* value;

    ~FUN_142622140_Slot() { value = nullptr; }
};

struct Alloc_142622140
{
};

void FUN_142623790(FUN_142622140_State* state);
void FUN_142621370(void* first, void* last, void* out, Alloc_142622140 alloc);
extern void (*DAT_1465a34c0)(void* value);

void FUN_142622140(FUN_142622140_State* self)
{
    FUN_142622140_State* state = self;

    if (state->first == state->last)
    {
        FUN_142623790(state);
    }
    else
    {
        FUN_142622140_Slot out;
        Alloc_142622140 alloc;
        FUN_142621370(state->first, state->last, &out, alloc);
        state->last = state->first;
    }

    state->unk18 = nullptr;

    if (state->first != nullptr)
    {
        Alloc_142622140 alloc2;
        FUN_142621370(state->first, state->last, &self, alloc2);
        DAT_1465a34c0(state->first);
        state->first = nullptr;
        state->last = nullptr;
        state->unk10 = nullptr;
    }
}
}   // namespace f4m_142622290

// @f4 0x142622320
namespace f4m_142622320 {
extern "C" void FUN_142624430(void* self);
extern "C" void FUN_142622920(void* element);
extern "C" void (*DAT_1465a34c0)(void* block);

struct RecordHolder {
    char* first;
    char* last;
    char* limit;
};

void FUN_142622320(RecordHolder* self)
{
    try {
        try { FUN_142624430(self); } catch (...) { throw; }
        if (self->first) {
            char* item = self->first;
            char* const last = self->last;
            while (item != last) {
                if (item)
                    FUN_142622920(item);
                item += 0xbfe0;
            }
            DAT_1465a34c0(self->first);
            self->first = nullptr;
            self->last = nullptr;
            self->limit = nullptr;
        }
    } catch (...) {
        self->limit = nullptr;
    }
}
}   // namespace f4m_142622320

// @f4 0x1426223a0
namespace f4m_1426223a0 {
extern "C" void FUN_1426244b0(void* self);
extern "C" void FUN_142622cb0(void* self);
extern "C" void (*DAT_1465a34c0)(void*);

struct Container_1426223a0 {
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacity;
};

extern "C" void FUN_1426223a0(Container_1426223a0* self)
{
    FUN_1426244b0(self);
    uint8_t* begin = self->begin;
    if (begin != nullptr) {
        uint8_t* end = self->end;
        while (begin != end) {
            if (begin != nullptr) {
                FUN_142622cb0(begin);
            }
            begin += 0x330;
        }
        DAT_1465a34c0(self->begin);
        self->begin = nullptr;
        self->end = nullptr;
        self->capacity = nullptr;
    }
}
}   // namespace f4m_1426223a0

// @f4 0x142622410
namespace f4m_142622410 {
extern "C" {
    extern void* DAT_143052af8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_142622410 {
    ~Member_142622410() {
        FUN_14260c2a0(this);
    }
};

struct Base_142622410 {
    void* vftable;
    ~Base_142622410() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142622410 : public Base_142622410 {
    char unk08[0x215d0];
    Member_142622410 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142622410();
};

// src: PDB 1.10.155
HttpRequest_142622410::~HttpRequest_142622410() {
    vftable = &DAT_143052af8;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142622410

// @f4 0x142622470
namespace f4m_142622470 {
extern "C" {
    void FUN_1426121d0(void* self);
}

struct TargetObject {
    uint8_t unk000[0xd8];
    uint8_t flag_d8;
};

void FUN_142622470(TargetObject* self) {
    if (self->flag_d8 != 0) {
        FUN_1426121d0(self);
        self->flag_d8 = 0;
    }
}
}   // namespace f4m_142622470

// @f4 0x1426224a0
namespace f4m_1426224a0 {
extern "C" {
    void FUN_1426121d0(void* self);
}

struct TargetObject {
    uint8_t unk000[0xd8];
    uint8_t flag_d8;
};

void FUN_1426224a0(TargetObject* self) {
    if (self->flag_d8 != 0) {
        FUN_1426121d0(self);
        self->flag_d8 = 0;
    }
}
}   // namespace f4m_1426224a0

// @f4 0x1426224d0
namespace f4m_1426224d0 {
extern void (*DAT_1465a34c0)(void* apMemory);
void FUN_142623d60(void* apThis, void* apFirst, void* apLast);

void FUN_1426224d0(void** apThis)
{
	if (apThis[0])
	{
		FUN_142623d60(apThis, apThis[0], apThis[1]);
		DAT_1465a34c0(apThis[0]);
		apThis[0] = 0;
		apThis[1] = 0;
		apThis[2] = 0;
	}
}
}   // namespace f4m_1426224d0

// @f4 0x142622510
namespace f4m_142622510 {
// Storage whose first pointer is released here.  The three pointers are
// cleared once the block has been handed back.
struct Block
{
    void* data;
    void* end;
    void* capacity;
};

// One-byte value handed to the release helper by address and by value.
struct FlagByte
{
    uint8_t value;
    FlagByte() {}
};

extern void FUN_142621120(void* data, void* end, uint8_t* flag, uint8_t value);
extern void (*DAT_1465a34c0)(void* data);

void FUN_142622510(Block* block)
{
    if (block->data)
    {
        FlagByte flag;
        FUN_142621120(block->data, block->end, &flag.value, flag.value);
        DAT_1465a34c0(block->data);
        block->data = 0;
        block->end = 0;
        block->capacity = 0;
    }
}
}   // namespace f4m_142622510

// @f4 0x142622560
namespace f4m_142622560 {
void FUN_1426240b0();

void FUN_142622560(void)
{
    FUN_1426240b0();
    return;
}
}   // namespace f4m_142622560

// @f4 0x142622570
namespace f4m_142622570 {
extern void (*DAT_1465a34c0)(void* apMemory);
void FUN_142623e80(void* apThis, void* apFirst, void* apLast);

void FUN_142622570(void** apThis)
{
	if (apThis[0])
	{
		FUN_142623e80(apThis, apThis[0], apThis[1]);
		DAT_1465a34c0(apThis[0]);
		apThis[0] = 0;
		apThis[1] = 0;
		apThis[2] = 0;
	}
}
}   // namespace f4m_142622570

// @f4 0x1426225b0
namespace f4m_1426225b0 {
extern void (*DAT_1465a34c0)(void* block); // frees vector storage

// The vector's (empty) allocator and the pointer-category tag.
struct Allocator_1426225b0
{
};

struct Tag_1426225b0
{
};

void FUN_142621370(void* first, void* last, Allocator_1426225b0& allocator, Tag_1426225b0 tag); // destroy range

// A std::vector-shaped buffer.
struct Vector_1426225b0
{
    void FUN_1426225b0(); // tidy

    void* first; // 0x00
    void* last;  // 0x08
    void* end;   // 0x10
};

void Vector_1426225b0::FUN_1426225b0()
{
    if (first)
    {
        Allocator_1426225b0 allocator;
        Tag_1426225b0 tag;
        FUN_142621370(first, last, allocator, tag);
        DAT_1465a34c0(first);
        first = NULL;
        last = NULL;
        end = NULL;
    }
}
}   // namespace f4m_1426225b0

// @f4 0x142622600
namespace f4m_142622600 {
// src: reasoned name -- destroys the elements of a large-object array holder,
// releases its storage through the registered allocator callback, then clears it.
void FUN_142622920(void* object);

typedef void (*CleanupFn)(void*);
extern CleanupFn DAT_1465a34c0;

struct Element {
    char bytes[0xbfe0];
};

class ObjectArrayHolder {
public:
    void* object;
    void* field08;
    void* field10;

    void release();
};

void ObjectArrayHolder::release()
{
    if (this->object) {
        Element* p = static_cast<Element*>(this->object);
        Element* end = static_cast<Element*>(this->field08);
        for (; p != end; ++p) {
            if (p) FUN_142622920(p);
        }
        DAT_1465a34c0(this->object);
        this->object = nullptr;
        this->field08 = nullptr;
        this->field10 = nullptr;
    }
}
}   // namespace f4m_142622600

// @f4 0x142622670
namespace f4m_142622670 {
struct Record;

struct RecordStorage
{
    unsigned char* begin;
    unsigned char* end;
    unsigned char* capacityEnd;
};

void FUN_142622cb0(Record* record);
extern void (*DAT_1465a34c0)(void* buffer);

void FUN_142622670(RecordStorage* storage)
{
    if (storage->begin)
    {
        const size_t recordSize = 0x330;
        unsigned char* end = storage->end;
        for (unsigned char* current = storage->begin; current != end; current += recordSize)
        {
            if (current)
                FUN_142622cb0(reinterpret_cast<Record*>(current));
        }

        DAT_1465a34c0(storage->begin);
        storage->begin = 0;
        storage->end = 0;
        storage->capacityEnd = 0;
    }
}
}   // namespace f4m_142622670

// @f4 0x1426226e0
namespace f4m_1426226e0 {
extern "C" void* DAT_1465a34c0;

struct Cls_1426226e0 {
    uint8_t unk00[8];
    void* ptr08;
    void* ptr10;
    void* ptr18;
    uint8_t unk20[0xd0];
    void* ptrF0;
    void* ptrF8;
    void* ptr100;
};

extern "C" void FUN_1426226e0(Cls_1426226e0* self)
{
    void* p = self->ptrF0;
    if (p != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(p);
        self->ptrF0 = nullptr;
        self->ptrF8 = nullptr;
        self->ptr100 = nullptr;
    }
    void* q = self->ptr08;
    if (q != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(q);
        self->ptr08 = nullptr;
        self->ptr10 = nullptr;
        self->ptr18 = nullptr;
    }
}
}   // namespace f4m_1426226e0

// @f4 0x142622740
namespace f4m_142622740 {
// The element range owned by the holder, plus its bookkeeping field.  src: layout from the executable
struct ElementContainer {
    void* first;      // +0x00
    void* last;       // +0x08
    void* unk10;      // +0x10
    void* unk18;      // +0x18
};

void ClearElementResources(ElementContainer* range);
extern "C" void FUN_142624590(ElementContainer* range);
extern "C" void FUN_1426240b0(ElementContainer* range);
extern "C" void (*DAT_1465a34c0)(void* block);

// The holder keeps three pointers at its head and the element container at +0x68.
struct Holder {
    void* first;        // +0x00
    void* last;         // +0x08
    void* limit;        // +0x10
    uint64_t unk18;     // +0x18
    uint64_t unk20;     // +0x20
    uint64_t unk28;     // +0x28
    uint64_t unk30;     // +0x30
    uint64_t unk38;     // +0x38
    uint64_t unk40;     // +0x40
    uint64_t unk48;     // +0x48
    uint64_t unk50;     // +0x50
    uint64_t unk58;     // +0x58
    uint64_t unk60;     // +0x60
    ElementContainer elements;  // +0x68
};

void FUN_142622740(Holder* self)
{
    ElementContainer* range = &self->elements;
    try {
        if (range->first == range->last)
            ClearElementResources(range);
        else
            FUN_142624590(range);
        range->unk18 = nullptr;
        FUN_1426240b0(range);
    } catch (...) {
        ClearElementResources(range);
        self->first = nullptr;
        throw;
    }
    if (self->first) {
        DAT_1465a34c0(self->first);
        self->first = nullptr;
        self->last = nullptr;
        self->limit = nullptr;
    }
}
}   // namespace f4m_142622740

// @f4 0x1426227c0
namespace f4m_1426227c0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_1426227c0(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1426227c0

// @f4 0x1426227f0
namespace f4m_1426227f0 {
extern void (*DAT_1465a34c0)(void* buffer);

struct Buffer
{
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacityEnd;

    void Release()
    {
        if (begin)
        {
            DAT_1465a34c0(begin);
            begin = 0;
            end = 0;
            capacityEnd = 0;
        }
    }
};

struct BufferedRecord
{
    Buffer input;
    uint8_t recordState[0x58];
    Buffer output;
};

void FUN_1426227f0(BufferedRecord* record)
{
    record->output.Release();
    record->input.Release();
}
}   // namespace f4m_1426227f0

// @f4 0x142622850
namespace f4m_142622850 {
// Destructor of a bnet object: resets an optional member (0x630, engaged flag at 0x708), destroys the member at
// 0x118 (FUN_1426220c0) and frees the buffer at 0x20 with the bnet free.
extern void (*DAT_1465a34c0)(void* p); // bnet free

struct Buffer_142622850
{
    void* first;
    void* last;
    void* end;
    ~Buffer_142622850()
    {
        if (first)
        {
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            end = 0;
        }
    }
};

struct Member118_142622850
{
    ~Member118_142622850() { FUN_1426220c0(this); }
    static void FUN_1426220c0(Member118_142622850* self); // destructor body
    char data[0x518];
};

struct Value630_142622850
{
    static void FUN_1426121d0(Value630_142622850* self); // destructor body
    char data[0xd8];
};

struct Optional630_142622850
{
    ~Optional630_142622850()
    {
        if (engaged)
        {
            Value630_142622850::FUN_1426121d0(&value);
            engaged = false;
        }
    }
    Value630_142622850 value;
    bool engaged; // 0x708
};

struct Object_142622850
{
    __forceinline ~Object_142622850() {}
    char pad[0x20];
    Buffer_142622850 buffer;          // 0x20
    char pad38[0xe0];
    Member118_142622850 member;       // 0x118
    Optional630_142622850 optional;   // 0x630
};

void FUN_142622850(Object_142622850* p)
{
    p->~Object_142622850();
}
}   // namespace f4m_142622850

// @f4 0x1426228c0
namespace f4m_1426228c0 {
extern "C" {
    extern void* DAT_143052af8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_1426228c0 {
    ~Member_1426228c0() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426228c0 {
    void* vftable;
    ~Base_1426228c0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426228c0 : public Base_1426228c0 {
    char unk08[0x215d0];
    Member_1426228c0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426228c0();
};

// src: PDB 1.10.155
HttpRequest_1426228c0::~HttpRequest_1426228c0() {
    vftable = &DAT_143052af8;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426228c0

// @f4 0x142622920
namespace f4m_142622920 {
extern void (*DAT_1465a34c0)(void*);
void FUN_142595c20(void*);
void FUN_142595d00(void*);
void FUN_142595d70(void*);
void FUN_1425991b0(void*);
void FUN_142599230(void*);
void FUN_142599270(void*);
void FUN_142599a70(void*);
void FUN_142599b90(void*);
void FUN_142599c20(void*);
void FUN_142622140(void*);
void FUN_142622210(void*);
void FUN_142622290(void*);
void FUN_1426223a0(void*);

struct Vec3
{
    void* first;
    void* last;
    void* end;
    ~Vec3()
    {
        if (first != 0)
        {
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            end = 0;
        }
    }
};

struct Vec4
{
    void* first;
    void* last;
    void* end;
    void* extra;
    ~Vec4()
    {
        void* p = first;
        if (p != last)
            last = p;
        extra = 0;
        if (p != 0)
        {
            DAT_1465a34c0(p);
            first = 0;
            last = 0;
            end = 0;
        }
    }
};

struct VecBase128
{
    void* first;
    void* last;
    void* end;
    void* extra;
    ~VecBase128() { FUN_142599270(this); }
};

struct FixedVec128 : VecBase128
{
    ~FixedVec128()
    {
        if (first == last)
            FUN_142595d70(this);
        else
            FUN_142599c20(this);
        extra = 0;
    }
};

struct VecBase10
{
    void* first;
    void* last;
    void* end;
    void* extra;
    ~VecBase10() { FUN_1425991b0(this); }
};

struct FixedVec10 : VecBase10
{
    ~FixedVec10()
    {
        if (first == last)
            FUN_142595c20(this);
        else
            FUN_142599a70(this);
        extra = 0;
    }
};

struct VecBase64
{
    void* first;
    void* last;
    void* end;
    void* extra;
    ~VecBase64() { FUN_142599230(this); }
};

struct FixedVec64 : VecBase64
{
    ~FixedVec64()
    {
        if (first == last)
            FUN_142595d00(this);
        else
            FUN_142599b90(this);
        extra = 0;
    }
};

struct Sub2380
{
    uint8_t d;
    ~Sub2380() { FUN_142622140(this); }
};

struct Sub5500
{
    uint8_t d;
    ~Sub5500() { FUN_142622210(this); }
};

struct Sub66a0
{
    uint8_t d;
    ~Sub66a0() { FUN_1426223a0(this); }
};

struct Sub8738
{
    uint8_t d;
    ~Sub8738() { FUN_142622290(this); }
};

struct UgcContent
{
    Vec3 m0;
    uint8_t pad18[0x18];
    Vec3 m30;
    uint8_t pad48[0x88];
    Vec3 md0;
    uint8_t pade8[0x208];
    Vec3 m2f0;
    uint8_t pad308[0x88];
    Vec3 m390;
    uint8_t pad3a8[0x30];
    Vec3 m3d8;
    uint8_t pad3f0[0x30];
    FixedVec64 m420;
    uint8_t pad440[0xf00];
    FixedVec10 m1340;
    uint8_t pad1360[0x300];
    FixedVec128 m1660;
    uint8_t pad1680[0xa00];
    Vec3 m2080;
    uint8_t pad2098[0x40];
    Vec4 m20d8;
    uint8_t pad20f8[0x30];
    Vec3 m2128;
    uint8_t pad2140[0x30];
    Vec3 m2170;
    uint8_t pad2188[0x60];
    Vec3 m21e8;
    uint8_t pad2200[0x128];
    Vec3 m2328;
    uint8_t pad2340[0x40];
    Sub2380 m2380;
    uint8_t pad2381[0x317f];
    Sub5500 m5500;
    uint8_t pad5501[0x119f];
    Sub66a0 m66a0;
    uint8_t pad66a1[0x1fff];
    Vec4 m86a0;
    uint8_t pad86c0[0x28];
    Vec4 m86e8;
    uint8_t pad8708[0x30];
    Sub8738 m8738;

    ~UgcContent();
};

UgcContent::~UgcContent()
{
}
}   // namespace f4m_142622920

// @f4 0x142622c70
namespace f4m_142622c70 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142622c70(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142622c70

// @f4 0x142622cb0
namespace f4m_142622cb0 {
struct Block_142622cb0 {
    void* data;
    void* end;
    void* capacity;
};

struct Holder_142622cb0 {
    Block_142622cb0 blockA;           // 0x00
    uint8_t unk18[0x20];
    Block_142622cb0 blockB;           // 0x38
    uint8_t unk50[0x28];
    Block_142622cb0 blockC;           // 0x78
    uint8_t unk90[0x210];
    Block_142622cb0 blockD;           // 0x2a0
    uint8_t unk2B8[0x30];
    Block_142622cb0 blockE;           // 0x2e8
};

extern void (*DAT_1465a34c0)(void*);

static inline void Release_142622cb0(Block_142622cb0* block)
{
    if (block->data != 0) {
        DAT_1465a34c0(block->data);
        block->data = 0;
        block->end = 0;
        block->capacity = 0;
    }
}

void FUN_142622cb0(Holder_142622cb0* holder)
{
    Release_142622cb0(&holder->blockE);
    Release_142622cb0(&holder->blockD);
    Release_142622cb0(&holder->blockC);
    Release_142622cb0(&holder->blockB);
    Release_142622cb0(&holder->blockA);
}
}   // namespace f4m_142622cb0

// @f4 0x142622d90
namespace f4m_142622d90 {
void FUN_142622320(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142622d90(void* apArg1, int apArg2)
{
    FUN_142622320(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142622d90

// @f4 0x142622dc0
namespace f4m_142622dc0 {
extern "C" {
    extern void* DAT_143052af8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_142622dc0 {
    ~Member_142622dc0() {
        FUN_14260c2a0(this);
    }
};

struct Base_142622dc0 {
    void* vftable;
    ~Base_142622dc0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142622dc0 : public Base_142622dc0 {
    char unk08[0x215d0];
    Member_142622dc0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142622dc0() {
        vftable = &DAT_143052af8;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142622dc0(HttpRequest_142622dc0* p, unsigned int flags) {
    p->~HttpRequest_142622dc0();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_142622dc0

// @f4 0x142622e40
namespace f4m_142622e40 {
extern void (*DAT_1465a34c0)(void* buffer);
void FUN_140003110(void* object);

struct Buffer
{
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacityEnd;

    void Release()
    {
        if (begin)
        {
            DAT_1465a34c0(begin);
            begin = 0;
            end = 0;
            capacityEnd = 0;
        }
    }
};

struct BufferedRecord
{
    const void* dispatch;
    Buffer source;
    std::aligned_storage<0xd0, 8>::type recordState;
    Buffer output;
};

BufferedRecord* FUN_142622e40(BufferedRecord* record, unsigned flags)
{
    record->output.Release();
    record->source.Release();
    if (flags & 1)
        FUN_140003110(record);
    return record;
}
}   // namespace f4m_142622e40

// @f4 0x142622ec0
namespace f4m_142622ec0 {
void FUN_142622740(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142622ec0(void* apArg1, int apArg2)
{
    FUN_142622740(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142622ec0

// @f4 0x142622ef0
namespace f4m_142622ef0 {
extern "C" void FUN_140003110(void* ptr);
extern "C" void* DAT_1465a34c0;

struct FUN_142622ef0_Struct
{
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" FUN_142622ef0_Struct* FUN_142622ef0(FUN_142622ef0_Struct* self, uint32_t flags)
{
    void* ptr = self->unk00;
    if (ptr != nullptr)
    {
        typedef void (*FreeFunc)(void*);
        FreeFunc freeFunc = reinterpret_cast<FreeFunc>(DAT_1465a34c0);
        freeFunc(ptr);
        self->unk00 = nullptr;
        self->unk08 = nullptr;
        self->unk10 = nullptr;
    }
    if ((flags & 1) != 0)
    {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_142622ef0

// @f4 0x142622f40
namespace f4m_142622f40 {
uint64_t FUN_140003110(uint64_t);
extern uint64_t (*DAT_1465a34c0)(uint64_t);

uint64_t FUN_142622f40(uint64_t arg1, uint32_t arg2)
{
    const uint64_t value181 = *reinterpret_cast<const uint64_t*>(arg1 + 0x70);
    if (!(value181 == 0)) {
        DAT_1465a34c0(value181);
        *reinterpret_cast<uint64_t*>(arg1 + 0x70) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x78) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x80) = static_cast<uint64_t>(0);
    }
    const uint64_t value521 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value521 == 0)) {
        DAT_1465a34c0(value521);
        *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    }
    if (!((static_cast<uint8_t>(arg2) & 1) == 0)) {
        FUN_140003110(arg1);
    }
    return arg1;
}
}   // namespace f4m_142622f40

// @f4 0x142622fb0
namespace f4m_142622fb0 {
void FUN_142622850(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142622fb0(void* apArg1, int apArg2)
{
    FUN_142622850(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142622fb0

// @f4 0x142622fe0
namespace f4m_142622fe0 {
extern "C" {
    extern void* DAT_143052af8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_142622fe0 {
    ~Member_142622fe0() {
        FUN_14260c2a0(this);
    }
};

struct Base_142622fe0 {
    void* vftable;
    ~Base_142622fe0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142622fe0 : public Base_142622fe0 {
    char unk08[0x215d0];
    Member_142622fe0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142622fe0() {
        vftable = &DAT_143052af8;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142622fe0(HttpRequest_142622fe0* p, unsigned int flags) {
    p->~HttpRequest_142622fe0();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_142622fe0
