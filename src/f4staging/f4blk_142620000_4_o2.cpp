// src/f4staging/f4blk_142620000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>
#include <new>

// @f4 0x142624020
namespace f4m_142624020 {
extern void (*DAT_1465a34c0)(void* apMemory);
void FUN_142623d60(void* apThis, void* apFirst, void* apLast);

void FUN_142624020(void** apThis)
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
}   // namespace f4m_142624020

// @f4 0x142624060
namespace f4m_142624060 {
extern void (*DAT_1465a34c0)(void* block); // frees vector storage

// The vector's (empty) allocator and the pointer-category tag.
struct Allocator_142624060
{
};

struct Tag_142624060
{
};

void FUN_142621120(void* first, void* last, Allocator_142624060& allocator, Tag_142624060 tag); // destroy range

// A std::vector-shaped buffer.
struct Vector_142624060
{
    void FUN_142624060(); // tidy

    void* first; // 0x00
    void* last;  // 0x08
    void* end;   // 0x10
};

void Vector_142624060::FUN_142624060()
{
    if (first)
    {
        Allocator_142624060 allocator;
        Tag_142624060 tag;
        FUN_142621120(first, last, allocator, tag);
        DAT_1465a34c0(first);
        first = NULL;
        last = NULL;
        end = NULL;
    }
}
}   // namespace f4m_142624060

// @f4 0x1426240b0
namespace f4m_1426240b0 {
extern "C" void* DAT_1465a34c0;

struct Cls_1426240b0 {
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacity;
};

extern "C" void FUN_1426240b0(Cls_1426240b0* self)
{
    uint8_t* rbx = self->begin;
    if (rbx != nullptr) {
        uint8_t* rsi = self->end;
        if (rbx != rsi) {
            do {
                if (rbx != nullptr) {
                    void* rcx = *reinterpret_cast<void**>(rbx);
                    if (rcx != nullptr) {
                        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(rcx);
                        *reinterpret_cast<void**>(rbx) = nullptr;
                        *reinterpret_cast<void**>(rbx + 8) = nullptr;
                        *reinterpret_cast<void**>(rbx + 0x10) = nullptr;
                    }
                }
                rbx += 0x178;
            } while (rbx != rsi);
        }
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self->begin);
        self->begin = nullptr;
        self->end = nullptr;
        self->capacity = nullptr;
    }
}
}   // namespace f4m_1426240b0

// @f4 0x142624140
namespace f4m_142624140 {
extern void (*DAT_1465a34c0)(void* apMemory);
void FUN_142623e80(void* apThis, void* apFirst, void* apLast);

void FUN_142624140(void** apThis)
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
}   // namespace f4m_142624140

// @f4 0x142624180
namespace f4m_142624180 {
// Memory release hook used by this allocator.
extern void (*DAT_1465a34c0)(void* memory);

struct Element142624180;

// Stateless allocator that frees through the release hook.
struct Allocator142624180 {
    void deallocate(void* memory) { DAT_1465a34c0(memory); }
};

// Iterator category tag passed to the range destroy.
struct NonscalarTag142624180 {
};


// Destroys every element of [first, last).
void FUN_142621370(Element142624180* first, Element142624180* last, Allocator142624180& allocator, NonscalarTag142624180 tag);

// Vector of elements: first, last and end of storage.
struct Vector142624180 {
    Element142624180* first;
    Element142624180* last;
    Element142624180* end;

    void FUN_142624180();
};

// Destroys the elements, frees the block and empties the vector.
void Vector142624180::FUN_142624180()
{
    if (first) {
        Allocator142624180 allocator;
        NonscalarTag142624180 tag;
        FUN_142621370(first, last, allocator, tag);
        allocator.deallocate(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace f4m_142624180

// @f4 0x1426241d0
namespace f4m_1426241d0 {
extern void (*DAT_1465a34c0)(void*);

struct Elem_1426241d0 {
    uint64_t raw[0xbfe0 / 8];
};

struct Vec_1426241d0 {
    Elem_1426241d0* first;
    Elem_1426241d0* last;
    Elem_1426241d0* end;

    void FUN_1426241d0();
};

void FUN_142622920(Elem_1426241d0* p);

// src: reasoned name (destroy and free element range)
void Vec_1426241d0::FUN_1426241d0() {
    Elem_1426241d0* p = first;
    if (p) {
        for (Elem_1426241d0* q = last; p != q; ++p) {
            if (p) {
                FUN_142622920(p);
            }
        }
        DAT_1465a34c0(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace f4m_1426241d0

// @f4 0x142624240
namespace f4m_142624240 {
extern void (*DAT_1465a34c0)(void*);

struct Elem_142624240 {
    uint64_t raw[0x330 / 8];
};

struct Vec_142624240 {
    Elem_142624240* first;
    Elem_142624240* last;
    Elem_142624240* end;

    void FUN_142624240();
};

void FUN_142622cb0(Elem_142624240* p);

// src: reasoned name (destroy and free element range)
void Vec_142624240::FUN_142624240() {
    Elem_142624240* p = first;
    if (p) {
        for (Elem_142624240* q = last; p != q; ++p) {
            if (p) {
                FUN_142622cb0(p);
            }
        }
        DAT_1465a34c0(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace f4m_142624240

// @f4 0x1426242b0
namespace f4m_1426242b0 {
struct Vector_14268cf40 {
    void* first;
    void* last;
    void* end;
    void* extra;
};
void FUN_1426234b0(Vector_14268cf40* vector, void* first, void* last);
void FUN_142623d60(Vector_14268cf40* vector, void* first, void* last);

// Clears the container: FUN_1426234b0 when empty, else FUN_142623d60 and a reset end; +0x18 is cleared.
void FUN_1426242b0(Vector_14268cf40* vector)
{
    void* first = vector->first;
    void* last = vector->last;
    if (first == last) {
        FUN_1426234b0(vector, first, last);
        vector->extra = 0;
        return;
    }
    FUN_142623d60(vector, first, last);
    vector->extra = 0;
    vector->last = vector->first;
}
}   // namespace f4m_1426242b0

// @f4 0x142624300
namespace f4m_142624300 {
struct Elem_142624300;
struct Q_142624300
{
    Elem_142624300* first;
    Elem_142624300* last;
    void* unk10;
    unsigned long long size;
};

struct Alloc_142624300 { char unk; };

void FUN_142623550(Q_142624300* q);
void FUN_142621120(Elem_142624300* first, Elem_142624300* last, Alloc_142624300* al, Alloc_142624300 tag);

void FUN_142624300(Q_142624300* q)
{
    if (q->first == q->last)
    {
        FUN_142623550(q);
        q->size = 0;
        return;
    }
    Alloc_142624300 al;
    FUN_142621120(q->first, q->last, &al, al);
    q->size = 0;
    q->last = q->first;
}
}   // namespace f4m_142624300

// @f4 0x142624350
namespace f4m_142624350 {
void FUN_142623690();
void FUN_142624590(void* a1);

void FUN_142624350(void* a1)
{
    void* ptr1 = *(void**)((char*)a1 + 8);
    void* ptr2 = a1;
    if (*(void**)a1 == ptr1)
    {
        FUN_142623690();
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
    else
    {
        FUN_142624590(ptr2);
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
}
}   // namespace f4m_142624350

// @f4 0x142624390
namespace f4m_142624390 {
struct Vector_14268cf40 {
    void* first;
    void* last;
    void* end;
    void* extra;
};
void FUN_142623700(Vector_14268cf40* vector, void* first, void* last);
void FUN_142623e80(Vector_14268cf40* vector, void* first, void* last);

// Clears the container: FUN_142623700 when empty, else FUN_142623e80 and a reset end; +0x18 is cleared.
void FUN_142624390(Vector_14268cf40* vector)
{
    void* first = vector->first;
    void* last = vector->last;
    if (first == last) {
        FUN_142623700(vector, first, last);
        vector->extra = 0;
        return;
    }
    FUN_142623e80(vector, first, last);
    vector->extra = 0;
    vector->last = vector->first;
}
}   // namespace f4m_142624390

// @f4 0x1426243e0
namespace f4m_1426243e0 {
// Stand-in for the object whose active range is being discarded.
struct WorkRange {
    void*    m_first;      // +0x00
    void*    m_last;       // +0x08
    uint64_t m_reserved;   // +0x10
    uint64_t m_count;      // +0x18
};

// One byte of call state handed to the range walker.
struct RangeFlag {
    unsigned char value;
    RangeFlag() {}
};

void FUN_142621370(void* first, void* last, unsigned char* flagOut, unsigned char flag);
void FUN_142623790(void* range);

// FUN_1426243e0: 80 bytes.
void FUN_1426243e0(WorkRange* self)
{
    RangeFlag flag;
    if (self->m_first == self->m_last) {
        FUN_142623790(self);
        self->m_count = 0;
    } else {
        FUN_142621370(self->m_first, self->m_last, &flag.value, flag.value);
        self->m_count = 0;
        self->m_last = self->m_first;
    }
}
}   // namespace f4m_1426243e0

// @f4 0x142624430
namespace f4m_142624430 {
struct Item_142624430
{
    char data[0xbfe0];
};

void FUN_142622920(Item_142624430* item);

class Pool_142624430
{
public:
    void FUN_142624430();
    void FUN_142624670();

    void* head;                 // 0x00
    void* tail;                 // 0x08
    char pad10[8];
    uint64_t count;             // 0x18
    Item_142624430 items[1];    // 0x20
};

void Pool_142624430::FUN_142624430()
{
    if (head == tail)
    {
        for (uint64_t i = 0; i < count; ++i)
            FUN_142622920(&items[i]);
    }
    else
        FUN_142624670();
    count = 0;
}
}   // namespace f4m_142624430

// @f4 0x1426244b0
namespace f4m_1426244b0 {
// One stored item; its contents are opaque here.
struct Slot {
    uint64_t storage[0x66];
};

void FUN_142622cb0(Slot* slot) throw();

struct Pool;
void FUN_1426246e0(Pool* pool) throw();

struct Pool {
    void FUN_1426244b0() throw();

    void* first;
    void* second;
    uint64_t unk10;
    uint64_t count;
    Slot slots[1];
};

// Destroys the stored items when the pool still uses its own storage, otherwise lets the helper release it; then empties the pool.
void Pool::FUN_1426244b0() throw()
{
    if (first == second) {
        for (uint64_t i = 0; i < count; ++i) {
            FUN_142622cb0(&slots[i]);
        }
    } else {
        FUN_1426246e0(this);
    }
    count = 0;
}
}   // namespace f4m_1426244b0

// @f4 0x142624530
namespace f4m_142624530 {
extern "C" {
    void FUN_142623d60(void* param1, void* param2, void* param3);
}

struct TargetObject {
    void* unk_field_0;
    void* unk_field_1;
};

void FUN_142624530(TargetObject* self, void* unk_arg1) {
    void* arg_r8 = self->unk_field_1;
    void* arg_rdx = self->unk_field_0;
    
    FUN_142623d60(self, arg_rdx, arg_r8);
    
    self->unk_field_0 = self->unk_field_0; 
    
    
    
    
    self->unk_field_1 = self->unk_field_0;
}
}   // namespace f4m_142624530

// @f4 0x142624560
namespace f4m_142624560 {
struct ListItem;

// The allocator tag of a std::vector (empty).
struct ItemAllocator {
};

void FUN_142621120(ListItem* first, ListItem* last, ItemAllocator& allocator, ItemAllocator tag);

// The begin/end pair of a std::vector.
struct ItemVector {
    void FUN_142624560();

    ListItem* first;
    ListItem* last;
};

// Destroys every item and empties the vector.
void ItemVector::FUN_142624560() {
    ItemAllocator allocator;
    FUN_142621120(first, last, allocator, allocator);
    last = first;
}
}   // namespace f4m_142624560

// @f4 0x142624590
namespace f4m_142624590 {
extern void (*DAT_1465a34c0)(void* memory);

struct Record_FUN_142624590 {
    void* data00;
    void* field08;
    void* field10;
    void* field018;
    void* field020;
    void* field028;
    void* field030;
    void* field038;
    void* field040;
    void* field048;
    void* field050;
    void* field058;
    void* field060;
    void* field068;
    void* field070;
    void* field078;
    void* field080;
    void* field088;
    void* field090;
    void* field098;
    void* field0a0;
    void* field0a8;
    void* field0b0;
    void* field0b8;
    void* field0c0;
    void* field0c8;
    void* field0d0;
    void* field0d8;
    void* field0e0;
    void* field0e8;
    void* field0f0;
    void* field0f8;
    void* field100;
    void* field108;
    void* field110;
    void* field118;
    void* field120;
    void* field128;
    void* field130;
    void* field138;
    void* field140;
    void* field148;
    void* field150;
    void* field158;
    void* field160;
    void* field168;
    void* field170;
};

struct Records_FUN_142624590 {
    Record_FUN_142624590* first;
    Record_FUN_142624590* last;
    void FUN_142624590();
};

void Records_FUN_142624590::FUN_142624590()
{
    Record_FUN_142624590* end = last;
    Record_FUN_142624590* it = first;
    if (it != end) {
        do {
            if (it && it->data00) {
                DAT_1465a34c0(it->data00);
                it->data00 = 0;
                it->field08 = 0;
                it->field10 = 0;
            }
            ++it;
        } while (it != end);
        last = first;
    } else {
        last = it;
    }
}
}   // namespace f4m_142624590

// @f4 0x142624610
namespace f4m_142624610 {
extern "C" {
    void FUN_142623e80(void* param1, void* param2, void* param3);
}

struct TargetObject {
    void* unk_field_0;
    void* unk_field_1;
};

void FUN_142624610(TargetObject* self, void* unk_arg1) {
    void* arg_r8 = self->unk_field_1;
    void* arg_rdx = self->unk_field_0;
    
    FUN_142623e80(self, arg_rdx, arg_r8);
    
    self->unk_field_0 = self->unk_field_0; 
    
    
    
    
    self->unk_field_1 = self->unk_field_0;
}
}   // namespace f4m_142624610

// @f4 0x142624640
namespace f4m_142624640 {
// The object whose two words are compared.  src: reasoned name
struct LinkOwner {
    void* field0;  // 0x00
    void* field8;  // 0x08
};

// Walks the link chain and reports whether the target was reached.
// src: traced callee
extern "C" void FUN_142621370(void* from, void* to, bool* reached, bool flag);

#pragma warning(push)
#pragma warning(disable: 4700)

// Re-points the second word at the first after the walk.
// src: reasoned name
void LinkOwner_Relink(LinkOwner* self)
{
    bool reached;
    FUN_142621370(self->field0, self->field8, &reached, reached);
    self->field8 = self->field0;
}

#pragma warning(pop)
}   // namespace f4m_142624640

// @f4 0x142624670
namespace f4m_142624670 {
extern "C" void FUN_142622920(void* self);

struct Container_142624670 {
    uint8_t* begin;
    uint8_t* end;
};

extern "C" void FUN_142624670(Container_142624670* self)
{
    uint8_t* end = self->end;
    uint8_t* begin = self->begin;
    if (begin != end) {
        do {
            if (begin != nullptr) {
                FUN_142622920(begin);
            }
            begin += 0xbfe0;
        } while (begin != end);
        self->end = self->begin;
    } else {
        self->end = begin;
    }
}
}   // namespace f4m_142624670

// @f4 0x1426246e0
namespace f4m_1426246e0 {
extern "C" void FUN_142622cb0(void* self);

struct Cls_1426246e0 {
    uint8_t* begin;
    uint8_t* end;
};

extern "C" void FUN_1426246e0(Cls_1426246e0* self)
{
    uint8_t* end = self->end;
    uint8_t* it = self->begin;
    if (it != end) {
        do {
            if (it != nullptr) {
                FUN_142622cb0(it);
            }
            it += 0x330;
        } while (it != end);
        self->end = self->begin;
    } else {
        self->end = it;
    }
}
}   // namespace f4m_1426246e0

// @f4 0x142624830
namespace f4m_142624830 {
extern "C" void* DAT_1465a34c0;

struct Cls_142621780 {
    uint8_t unk00[8];
    void* ptr08;
    void* ptr10;
    void* ptr18;
    uint8_t unk20[0xd0];
    void* ptrf0;
    void* ptrf8;
    void* ptr100;
};

extern "C" void FUN_142624830(Cls_142621780* self, Cls_142621780* obj)
{
    if (obj == nullptr) {
        return;
    }
    void* p = obj->ptrf0;
    if (p != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(p);
        obj->ptrf0 = nullptr;
        obj->ptrf8 = nullptr;
        obj->ptr100 = nullptr;
    }
    void* q = obj->ptr08;
    if (q != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(q);
        obj->ptr08 = nullptr;
        obj->ptr10 = nullptr;
        obj->ptr18 = nullptr;
    }
}
}   // namespace f4m_142624830

// @f4 0x1426248b0
namespace f4m_1426248b0 {
extern void* DAT_1465a34c0;

void FUN_1426248b0(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        void* value = *((void**)((uintptr_t)apArg2));
        if (value != 0)
        {
            typedef void (*FuncType)(void*);
            FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
            func(value);
            *((void**)((uintptr_t)apArg2)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 8)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 0x10)) = nullptr;
        }
    }
}
}   // namespace f4m_1426248b0

// @f4 0x1426248e0
namespace f4m_1426248e0 {
// A buffer of three pointers: start, end and capacity.
struct Buffer {
    void* begin;
    void* end;
    void* limit;
};

// Something that owns two buffers.
struct Owner {
    Buffer first;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    Buffer second;
};

// Releases memory obtained from the engine's allocator.
extern void (*DAT_1465a34c0)(void* memory);

// Frees both buffers of the owner (the second one first) and clears their pointers.
void FUN_1426248e0(void* unused, Owner* owner)
{
    if (owner) {
        if (owner->second.begin) {
            DAT_1465a34c0(owner->second.begin);
            owner->second.begin = 0;
            owner->second.end = 0;
            owner->second.limit = 0;
        }
        if (owner->first.begin) {
            DAT_1465a34c0(owner->first.begin);
            owner->first.begin = 0;
            owner->first.end = 0;
            owner->first.limit = 0;
        }
    }
}
}   // namespace f4m_1426248e0

// @f4 0x1426249a0
namespace f4m_1426249a0 {
extern unsigned char DAT_1430501f8[];
extern unsigned char DAT_143052d48[];
extern unsigned char DAT_143052db8[];
void FUN_142606a30(__int64, __int64, __int64);
void FUN_14260aed0(__int64, int, __int64, __int64, int, __int64, unsigned char);
void FUN_142675f20(__int64);
void FUN_142676060(__int64);
void FUN_14267e800(__int64);
void FUN_14267e8d0(__int64, __int64);
void FUN_14267e8f0(__int64);
void FUN_14267eb60(__int64, __int64);

struct M0_1426249a0_FUN_14260bd40 { __int64 d[1]; M0_1426249a0_FUN_14260bd40(int p0, __int64 p1, __int64 p2, int p3, __int64 p4, unsigned char p5) { FUN_14260aed0((__int64)this, p0, p1, p2, p3, p4, p5); } ~M0_1426249a0_FUN_14260bd40(); };
struct C_1426249a0 {
    M0_1426249a0_FUN_14260bd40 m0;
    C_1426249a0(__int64 value, __int64 arg2, __int64 value2, __int64 arg4, int arg5, __int64 arg6);
};
C_1426249a0::C_1426249a0(__int64 value, __int64 arg2, __int64 value2, __int64 arg4, int arg5, __int64 arg6)
    : m0(6, arg2, arg4, arg5, arg6, 0)
{
    __int64 self = (__int64)this;
    *(__int64*)self = (__int64)DAT_143052d48;
    FUN_14267e800(self);
    FUN_14267e8f0(self);
    FUN_14267eb60(self, value);
    FUN_14267e8d0(self, (__int64)DAT_1430501f8);
    FUN_142675f20(self + 136664);
    FUN_142606a30(self + 136664, (__int64)DAT_143052db8, value2);
    FUN_142676060(self + 136664);
}
}   // namespace f4m_1426249a0

// @f4 0x142624a70
namespace f4m_142624a70 {
extern "C" {
    extern void* DAT_143050228;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_142624a70 {
    ~Member_142624a70() {
        FUN_14260c2a0(this);
    }
};

struct Base_142624a70 {
    void* vftable;
    ~Base_142624a70() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142624a70 : public Base_142624a70 {
    char unk08[0x215d0];
    Member_142624a70 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142624a70();
};

// src: PDB 1.10.155
HttpRequest_142624a70::~HttpRequest_142624a70() {
    vftable = &DAT_143050228;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142624a70

// @f4 0x142624ad0
namespace f4m_142624ad0 {
extern "C" {
    extern void* DAT_143050228;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_142624ad0 {
    ~Member_142624ad0() {
        FUN_14260c2a0(this);
    }
};

struct Base_142624ad0 {
    void* vftable;
    ~Base_142624ad0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142624ad0 : public Base_142624ad0 {
    char unk08[0x215d0];
    Member_142624ad0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142624ad0() {
        vftable = &DAT_143050228;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142624ad0(HttpRequest_142624ad0* p, unsigned int flags) {
    p->~HttpRequest_142624ad0();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_142624ad0

// @f4 0x142624b50
namespace f4m_142624b50 {
struct Input
{
    uint32_t field_0;
    uint32_t field_4;
};

struct Target
{
    uint8_t field_0[0x18];
    void* field_18;
};

struct Owner
{
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4(void* output, void* value);
    uint8_t field_8[0x22640];
    Target* target;
};

void FUN_14260f250(Owner* owner, Input* input, Input* again, void* extra, int flags);
uint32_t FUN_142682670(Input* input);
void* FUN_142679c70(uint32_t first, uint32_t second);
char FUN_142682e30(Input* input);
void FUN_1425fbba0(void* output, Target** target);

// Reads an input record, derives a value from it, then hands it to a virtual call or stores it in the target.
void* FUN_142624b50(Owner* owner, void* output, Input* input, void* extra)
{
    FUN_14260f250(owner, input, input, extra, 0);
    uint32_t first = input->field_4;
    uint32_t second = FUN_142682670(input);
    void* value = FUN_142679c70(first, second);
    if (FUN_142682e30(input))
    {
        owner->slot_4(output, value);
    }
    else
    {
        owner->target->field_18 = value;
        FUN_1425fbba0(output, &owner->target);
    }
    return output;
}
}   // namespace f4m_142624b50

// @f4 0x142624c00
namespace f4m_142624c00 {
struct CharRange
{
    const char* data;
    size_t      length;
};

struct OutputBuffer;

size_t FUN_142625100(const char* text, uint32_t length, OutputBuffer* output); // decodes "\uXXXX", returns chars used
char   FUN_14260e980(unsigned char escaped);                                      // maps an escape letter to its char
void   FUN_142594c00(OutputBuffer* output, const char* text, size_t length);

inline void AppendChar(OutputBuffer* output, char character)
{
    FUN_142594c00(output, &character, 1);
}

// Copies the text to the output, resolving backslash escapes.
void FUN_142624c00(const CharRange* text, OutputBuffer* output)
{
    bool escaped = false;
    const char* current = text->data;
    const char* end = current + text->length;
    for (; current != end; ++current)
    {
        char character;
        if (escaped)
        {
            if (*current == 'u')
            {
                current += FUN_142625100(current - 1, 6, output) - 2;
                escaped = false;
                continue;
            }
            escaped = false;
            character = FUN_14260e980(*current);
        }
        else
        {
            character = *current;
            if (character == '\\')
            {
                escaped = true;
                continue;
            }
        }
        AppendChar(output, character);
    }
}
}   // namespace f4m_142624c00

// @f4 0x142624cb0
namespace f4m_142624cb0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142624d40(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_142624cb0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142624d40);
}
}   // namespace f4m_142624cb0

// @f4 0x142624cf0
namespace f4m_142624cf0 {
// bnet fixed-vector cleanup list node.
struct CleanupNode
{
    void*    first;   // +0x00
    void*    last;    // +0x08
    uint64_t unk10;   // +0x10
    void*    cleanup; // +0x18
};

// The heap release routine reached through this global slot.
extern unsigned __int64 DAT_1465a34c0;

extern "C" void FUN_142626420(CleanupNode* node);
extern "C" void FUN_142627130(CleanupNode* node);
extern "C" void FUN_142626e50(CleanupNode* node);

void FUN_142624cf0(CleanupNode* node)
{
    if (!node)
        return;

    try
    {
        if (node->first == node->last)
            FUN_142626420(node);
        else
            FUN_142627130(node);

        node->cleanup = 0;
    }
    catch (...)
    {
        FUN_142626e50(node);
        throw;
    }

    FUN_142626e50(node);
    ((void (*)(CleanupNode*))DAT_1465a34c0)(node);
}
}   // namespace f4m_142624cf0

// @f4 0x142624d40
namespace f4m_142624d40 {
// Deletes a std::vector-based bnet container: empties the vector, clears the count, destroys it, then frees the block.
extern void (*DAT_1465a34c0)(void* p); // bnet free function

void FUN_142626e50(void* v); // std::vector::~vector

struct Vector_142624d40
{
    void* first;
    void* last;
    void* end;
    bool empty() const { return first == last; }
    void FUN_142627130(); // std::vector::clear
    ~Vector_142624d40() { FUN_142626e50(this); }
};

struct Obj_142624d40
{
    Vector_142624d40 items;
    unsigned __int64 count;
    ~Obj_142624d40();
};

void FUN_142626420(Obj_142624d40* self);

inline Obj_142624d40::~Obj_142624d40()
{
    if (items.empty())
        FUN_142626420(this);
    else
        items.FUN_142627130();
    count = 0;
}

void FUN_142624d40(Obj_142624d40* p)
{
    if (p)
    {
        p->~Obj_142624d40();
        DAT_1465a34c0(p);
    }
}
}   // namespace f4m_142624d40

// @f4 0x142624d90
namespace f4m_142624d90 {
extern void FUN_142626b60(void* self, size_t newCap);
extern void FUN_142626cf0(void* self, size_t count);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);

    template <class T, class Alloc>
    class vector {
    public:
        T* _Myfirst;
        T* _Mylast;
        T* _Myend;

        void clear() {
            if (_Myfirst != _Mylast) {
                _Mylast = _Myfirst;
            }
        }
        bool empty() const { return _Myfirst == _Mylast; }
        size_t size() const { return static_cast<size_t>(_Mylast - _Myfirst); }
        size_t capacity() const { return static_cast<size_t>(_Myend - _Myfirst); }

        void reserve(size_t count) {
            if (capacity() < count) {
                if (count > static_cast<size_t>(0x1fffffffffffffffULL)) {
                    _Xlength_error("vector<T> too long");
                }
                FUN_142626b60(this, count);
            }
        }

        void push_back(const T& val) {
            if (&val < _Mylast && _Myfirst <= &val) {
                size_t idx = static_cast<size_t>(&val - _Myfirst);
                if (_Mylast == _Myend) {
                    FUN_142626cf0(this, 1);
                }
                new (_Mylast) T(_Myfirst[idx]);
                ++_Mylast;
            } else {
                if (_Mylast == _Myend) {
                    FUN_142626cf0(this, 1);
                }
                new (_Mylast) T(val);
                ++_Mylast;
            }
        }
    };
}

namespace bnet {
    class ElementNode;
    template <class T> class CustomArrayAllocator { void* unk00; };
}

extern int FUN_14269fb20(const bnet::ElementNode* self, const char* path, const bnet::ElementNode** outNode, int expectedType);
struct _142626480_Holder {
    void ReserveAndCopy(size_t newCap);
};

namespace bnet {
    namespace _impl {
        template <class T> class StdAllocator {};

        template <class T, class Alloc>
        class Array {
        public:
            Alloc m_alloc;
            size_t m_size;
            T* m_data;

            size_t Size() const { return m_size; }
            const T* Begin() const { return m_data; }
            const T* End() const { return m_data + m_size; }
        };

        template <class T, size_t N, bool B, class Alloc>
        class FixedVector {
        public:
            std::vector<T, Alloc> m_vec;
            size_t m_size;
            T m_inlineBuf[N];

            void Clear() {
                m_vec.clear();
                m_size = 0;
            }

            size_t Capacity() const {
                return !m_vec.empty() ? m_vec.capacity() : N;
            }

            void Reserve(size_t count) {
                if (count > Capacity()) {
                    m_vec.reserve(count);
                }
            }

            void PushBack(const T& val);
        };

        template <>
        inline void FixedVector<const ElementNode*, 64, true, StdAllocator<const ElementNode*> >::PushBack(const ElementNode* const& val) {
            if (!m_vec.empty()) {
                m_vec.push_back(val);
                m_size = m_vec.size();
            } else {
                size_t newSize = m_size + 1;
                if (newSize > 64) {
                    reinterpret_cast<_142626480_Holder*>(this)->ReserveAndCopy(newSize);
                    m_vec.push_back(val);
                    m_size = m_vec.size();
                } else {
                    new (&m_inlineBuf[newSize - 1]) (const ElementNode*)(val);
                    ++m_size;
                }
            }
        }
    }

    class ElementNode {
    public:
        enum ErrorCode {
            kOk = 0
        };

        uint8_t unk00[0x28];
        _impl::Array<ElementNode, CustomArrayAllocator<ElementNode> > m_children;
        uint8_t unk40[0x08];

        const _impl::Array<ElementNode, CustomArrayAllocator<ElementNode> >& GetChildren() const {
            return m_children;
        }

        template <class VecT>
        ErrorCode GetElementNodeArray(const char* path, VecT& out) const;
    };

    // src: PDB 1.10.155
    template <>
    ElementNode::ErrorCode ElementNode::GetElementNodeArray<_impl::FixedVector<const ElementNode*, 64, true, _impl::StdAllocator<const ElementNode*> > >(
        const char* path,
        _impl::FixedVector<const ElementNode*, 64, true, _impl::StdAllocator<const ElementNode*> >& out) const {
        out.Clear();
        const ElementNode* arrNode;
        ErrorCode err = static_cast<ErrorCode>(FUN_14269fb20(this, path, &arrNode, 2));
        if (err == kOk) {
            const ElementNode* it = arrNode->GetChildren().Begin();
            out.Reserve(arrNode->GetChildren().Size());
            for (; it != arrNode->GetChildren().End(); ++it) {
                out.PushBack(it);
            }
        }
        return err;
    }
}
}   // namespace f4m_142624d90

// @f4 0x142624f60
namespace f4m_142624f60 {
extern void* (*DAT_1465a34b8)(size_t size);
struct Block_142692c40 {
    void* a;
    void* b;
    void* c;
    void* d;
    char rest[0x1568];
};

// Clears the block's first four pointers.
inline Block_142692c40* InitBlock_142692c40(Block_142692c40* block)
{
    block->a = 0;
    block->b = 0;
    block->c = 0;
    block->d = 0;
    return block;
}

// Allocates a 0x1060-byte block through the function at 0x1465a34b8, clearing its first four pointers.
Block_142692c40* FUN_142624f60()
{
    void* memory = DAT_1465a34b8(0x1060);
    return memory ? InitBlock_142692c40(static_cast<Block_142692c40*>(memory)) : 0;
}
}   // namespace f4m_142624f60

// @f4 0x142624fb0
namespace f4m_142624fb0 {
struct OwnedBlock_142624fb0
{
    void* data;       
    void* unk08;      
    void* unk10;      
};

extern void (*DAT_1465a34c0)(void*);

void FUN_142624fb0(OwnedBlock_142624fb0* block)
{
    if (block != nullptr)
    {
        if (block->data != nullptr)
        {
            DAT_1465a34c0(block->data);
            block->data = nullptr;
            block->unk08 = nullptr;
            block->unk10 = nullptr;
        }
    }
}
}   // namespace f4m_142624fb0
