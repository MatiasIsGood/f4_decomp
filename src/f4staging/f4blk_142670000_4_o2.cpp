// src/f4staging/f4blk_142670000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <vector>
#include <stdint.h>
#include <string.h>

// @f4 0x142674190
namespace f4m_142674190 {
struct TargetStruct
{
    uint8_t unk00[0x22648];
    void* unk22648;
};

extern "C" void* FUN_14267f480(void* self);

extern "C" void* FUN_142674190(TargetStruct* self)
{
    void* ptr = self->unk22648;

    if (ptr != nullptr)
    {
        return (void*)((uintptr_t)ptr + 0xA08);
    }

    return FUN_14267f480(self);
}
}   // namespace f4m_142674190

// @f4 0x1426741b0
namespace f4m_1426741b0 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* FUN_1426741b0(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_1426741b0

// @f4 0x1426741d0
namespace f4m_1426741d0 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* FUN_1426741d0(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_1426741d0

// @f4 0x1426741e0
namespace f4m_1426741e0 {
// Answers the block's secondary link.
void* FUN_1426741e0(void** block)
{
    return block[1];
}
}   // namespace f4m_1426741e0

// @f4 0x1426741f0
namespace f4m_1426741f0 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* FUN_1426741f0(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_1426741f0

// @f4 0x142674200
namespace f4m_142674200 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_142674200(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_142674200

// @f4 0x142674210
namespace f4m_142674210 {
struct Obj { char m_pad[1]; };
Obj* FUN_142674210(Obj* self) { return (Obj*)((char*)self + 0x7e0); }
}   // namespace f4m_142674210

// @f4 0x142674220
namespace f4m_142674220 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_142674220(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_142674220

// @f4 0x142674230
namespace f4m_142674230 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool FUN_142674230() const;
};

// True once the cursor has moved from where it started.
bool Cursor::FUN_142674230() const
{
    return current - start != 0;
}
}   // namespace f4m_142674230

// @f4 0x142674240
namespace f4m_142674240 {
// A byte buffer with a read position: rewind and empty it.  src: read from the code (std::vector at +0; a sibling
// copy calls std::_Container_base0::_Orphan_all, which vector::clear calls)
struct ByteStream {
    std::vector<char> buffer;
    uint64_t pos;
    bool failed;
};

void FUN_142674240(ByteStream* s)
{
    s->pos = 0;
    s->failed = false;
    s->buffer.clear();
}
}   // namespace f4m_142674240

// @f4 0x142674260
namespace f4m_142674260 {
// name: vtable bnet::Entitlements::ConsumeRequest slot 6

void FUN_14260caf0(void* sub);

// src: reasoned name (clears a sub-object of the manager stored at this+0x22648, then tail-calls its reset)
void ConsumeRequest_ResetResponse(void* self)
{
    char* manager = *(char**)((char*)self + 0x22648);
    if (*(void**)(manager + 0xa00) != 0)
        return;
    char* sub = manager + 0x9f8;
    *(void**)(sub + 8) = 0;
    *(uint8_t*)(sub + 0x10) = 0;
    FUN_14260caf0(sub);
}
}   // namespace f4m_142674260

// @f4 0x142674290
namespace f4m_142674290 {
struct Obj {
    char m_pad_0x0[0x7d8];
    void* m_value;
};

void FUN_142674290(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_142674290

// @f4 0x1426742a0
namespace f4m_1426742a0 {
uint64_t FUN_1426725a0(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t FUN_1426742a0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x22648);
    *reinterpret_cast<uint64_t*>(value1 + 0x7d8) = arg3;
    FUN_1426725a0(arg2, arg1 + 0x22648, arg3, arg4, 0);
    return arg2;
}
}   // namespace f4m_1426742a0

// @f4 0x1426742f0
namespace f4m_1426742f0 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_1426742f0(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_1426742f0

// @f4 0x142674450
namespace f4m_142674450 {
void FUN_142674450(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_142674450

// @f4 0x142674460
namespace f4m_142674460 {
struct Object;

struct Object
{
    uint8_t pad0[0x7e0];
    unsigned char m7e0; // +0x7e0
};

void FUN_1425fc200(void*);

void FUN_142674460(Object* apArg1)
{
    FUN_1425fc200(&apArg1->m7e0);
}
}   // namespace f4m_142674460

// @f4 0x142674470
namespace f4m_142674470 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* FUN_142674470(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace f4m_142674470

// @f4 0x142674480
namespace f4m_142674480 {
// src: REASONED returns the last byte index, or the observed default for an empty range.
size_t LastByteIndexOr31(const unsigned char* const* fields) {
    const size_t size = fields[2] - fields[0];
    if (size) {
        return size - 1;
    }
    return 0x31;
}
}   // namespace f4m_142674480

// @f4 0x1426744a0
namespace f4m_1426744a0 {
struct Object_1426744a0
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_1426744a0(const Object_1426744a0* object)
{
    return object->value;
}
}   // namespace f4m_1426744a0

// @f4 0x1426744b0
namespace f4m_1426744b0 {
// FUN_1426744b0: 8-byte field getter at offset 0x18.
// src: reasoned â€” plain qword getter shape.
struct Self1426744b0 {
    long long f00, f08, f10;
    long long value;
};

long long FUN_1426744b0(Self1426744b0* self) {
    return self->value;
}
}   // namespace f4m_1426744b0

// @f4 0x1426744c0
namespace f4m_1426744c0 {
// A resource handle paired with the function that releases it.
struct ReleasableHandle1426744c0 {
    void* handle;
    void (*release)(void* handle);
};

// Releases the handle through its callback, if any, and clears it.
void FUN_1426744c0(ReleasableHandle1426744c0* resource)
{
    if (resource->release)
        resource->release(resource->handle);
    resource->handle = 0;
}
}   // namespace f4m_1426744c0

// @f4 0x142674610
namespace f4m_142674610 {
struct Member_142674610 {
    ~Member_142674610();   // 0x14260c2a0
};

struct Base_142674610 {
    virtual ~Base_142674610();   // 0x14260c030
};

struct HttpRequest_142674610 : public Base_142674610 {
    char unk08[0x215d0];
    Member_142674610 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142674610();
};

// src: PDB 1.10.155
HttpRequest_142674610::~HttpRequest_142674610() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142674610

// @f4 0x142674670
namespace f4m_142674670 {
extern "C" {
    void FUN_140003110(void* p);
}

struct Member_142674670 {
    ~Member_142674670();   // 0x14260c2a0
};

struct Base_142674670 {
    virtual ~Base_142674670();   // 0x14260c030
};

struct HttpRequest_142674670 : public Base_142674670 {
    char unk08[0x215d0];
    Member_142674670 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142674670() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142674670(HttpRequest_142674670* p, unsigned int flags) {
    p->HttpRequest_142674670::~HttpRequest_142674670();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_142674670

// @f4 0x142674990
namespace f4m_142674990 {
struct Tag
{
};
void FUN_1426749d0(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void FUN_142674990(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	FUN_1426749d0(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_142674990

// @f4 0x1426749d0
namespace f4m_1426749d0 {
// addr: 0x1425e85f0
// src: Fallout copy helper

void* FUN_1426749d0(const uint64_t* begin, const uint64_t* end, uint64_t* output)
{
    try {
        if (begin != end) {
            do {
                if (output != nullptr) {
                    *output = *begin;
                }
                output++;
                begin++;
            } while (begin != end);
        }
    } catch (...) {
        throw;
    }
    return output;
}
}   // namespace f4m_1426749d0

// @f4 0x142674a10
namespace f4m_142674a10 {
struct Entry;
struct EntryAllocator;
struct ElementwiseCopy {};

Entry** FUN_1426749d0(Entry* const* first, Entry* const* last, Entry** destination,
                      EntryAllocator& allocator, Entry** iteratorTag, ElementwiseCopy category);

Entry** FUN_142674a10(Entry* const* first, Entry* const* last, Entry** destination,
                      EntryAllocator& allocator)
{
    ElementwiseCopy category;
    return FUN_1426749d0(first, last, destination, allocator, 0, category);
}
}   // namespace f4m_142674a10

// @f4 0x142674a90
namespace f4m_142674a90 {
// src: PC_PDB_2019 0x142674a90
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_142674a90 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_142674a90();
};

void FUN_142607250(void* apThis);

FixedVectorImpl2_142674a90::FixedVectorImpl2_142674a90()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	FUN_142607250(this);
}
}   // namespace f4m_142674a90

// @f4 0x142674b10
namespace f4m_142674b10 {
// src: PC_PDB_2019 0x142674b10
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_142674b10 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_142674b10();
};

void FUN_142607250(void* apThis);

FixedVectorImpl2_142674b10::FixedVectorImpl2_142674b10()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	FUN_142607250(this);
}
}   // namespace f4m_142674b10

// @f4 0x142674c10
namespace f4m_142674c10 {
struct FixedString {
    std::vector<char> heapBuf;
    void* extra;
    char buffer[0x1000];

    FixedString(const char* str)
        : heapBuf(), extra(0) {
        buffer[0] = 0;
        heapBuf.clear();
        FUN_142607250(str);
    }

    void FUN_142607250(const char* str);
};

struct FUN_142674c10 {
    FixedString text;
    void* stateBegin;
    void* stateEnd;
    void* stateCapacity;
    void* stateAllocator;

    FUN_142674c10(const char* str);
};

FUN_142674c10::FUN_142674c10(const char* str)
    : text(str)
    , stateBegin(0)
    , stateEnd(0)
    , stateCapacity(0)
    , stateAllocator(0) {
}
}   // namespace f4m_142674c10

// @f4 0x142674c80
namespace f4m_142674c80 {
uint64_t * FUN_142674c80(uint64_t *argument1)
{
  uint64_t *tail = argument1;
  *argument1 = 0;
  argument1[1] = 0;
  argument1[2] = 0;
  argument1[3] = 0;
  ((uint8_t *)argument1)[0x20] = 0;
  argument1[1] = *argument1;
  tail[0x204] = 0;
  tail[0x205] = 0;
  tail[0x206] = 0;
  tail[0x207] = 0;
  return argument1;
}
}   // namespace f4m_142674c80

// @f4 0x142674cc0
namespace f4m_142674cc0 {
// A 32-bit value at +0x0 with a flag at +0x4.
struct IntAndFlag_142674cc0
{
	int m_value;  // 00
	bool m_flag;  // 04

	IntAndFlag_142674cc0* FUN_142674cc0(int a_value);
};

// Stores the value, clears the flag and returns the object.
IntAndFlag_142674cc0* IntAndFlag_142674cc0::FUN_142674cc0(int a_value)
{
	m_value = a_value;
	m_flag = false;
	return this;
}
}   // namespace f4m_142674cc0

// @f4 0x142674cd0
namespace f4m_142674cd0 {
size_t FUN_14259b740(const char* apText);
void FUN_1426074b0(void* apSelf, const char* apText, size_t auiLength);

struct BufferBase
{
    std::vector<char> m_data;
    size_t m_len;
    bool m_flag;

    BufferBase() : m_len(0), m_flag(false)
    {
        m_data.clear();
    }
};

struct FUN_142674cd0 : BufferBase
{
    FUN_142674cd0();
};

FUN_142674cd0::FUN_142674cd0()
{
    m_len = 0;
    m_flag = false;
    m_data.clear();
    FUN_1426074b0(this, "null", FUN_14259b740("null"));
}
}   // namespace f4m_142674cd0

// @f4 0x142674d40
namespace f4m_142674d40 {

// The text and its write position; it frees itself when the rest of the constructor fails.
struct Storage
{
    __forceinline Storage() { memset(this, 0, offsetof(Storage, owned) + sizeof(owned)); current = begin; }
    ~Storage();

    char* begin;    // +0x0
    char* current;  // +0x8
    char* limit;    // +0x10
    char* end;      // +0x18
    bool owned;     // +0x20
};

struct Obj
{
    __forceinline Obj(uint32_t arg) { FUN_142676720(DAT_142c4c18c, arg); }
    void FUN_142676720(const char* a, uint32_t b);

    static const char DAT_142c4c18c[];
    Storage storage;
};

void* FUN_142674d40(Obj* self, uint32_t arg)
{
    self->Obj::Obj(arg);
    return self;
}

}   // namespace f4m_142674d40

// @f4 0x142674d90
namespace f4m_142674d90 {
extern const char DAT_142c4bde0[];
void FUN_142676720(void* self, const char* text, int count);

// Owns the text; its constructor leaves an empty string behind.
struct Buffer_142674d90
{
    struct Range
    {
        void* first;
        void* last;
        void* end;
        Range() : first(0), last(0), end(0) {}
        void clear() { last = first; }
    };
    Range range;
    void* extra;
    char flags;

    Buffer_142674d90() : extra(0), flags(0) { range.clear(); }
    ~Buffer_142674d90();
};

struct Obj_142674d90 : Buffer_142674d90
{
    Obj_142674d90(int count);
};

Obj_142674d90::Obj_142674d90(int count)
{
    FUN_142676720(this, DAT_142c4bde0, count);
}
}   // namespace f4m_142674d90

// @f4 0x142674de0
namespace f4m_142674de0 {
extern const char DAT_1430604b0[];
void FUN_142676720(void* self, const char* text, int count);

// Owns the text; its constructor leaves an empty string behind.
struct Buffer_142674de0
{
    struct Range
    {
        void* first;
        void* last;
        void* end;
        Range() : first(0), last(0), end(0) {}
        void clear() { last = first; }
    };
    Range range;
    void* extra;
    char flags;

    Buffer_142674de0() : extra(0), flags(0) { range.clear(); }
    ~Buffer_142674de0();
};

struct Obj_142674de0 : Buffer_142674de0
{
    Obj_142674de0(int count);
};

Obj_142674de0::Obj_142674de0(int count)
{
    FUN_142676720(this, DAT_1430604b0, count);
}
}   // namespace f4m_142674de0

// @f4 0x142674e30
namespace f4m_142674e30 {
extern const char DAT_1430604b4[];
extern void (*DAT_1465a34c0)(void*);

struct Range_142674e30
{
    char* start;        // 0x00
    char* cursor;       // 0x08
    Range_142674e30() throw() : start(0), cursor(0) {}
    void Rewind() { cursor = start; }
};

struct Storage_142674e30
{
    Range_142674e30 range;  // 0x00
    char* end;          // 0x10
    char* limit;        // 0x18
    bool flag;          // 0x20
    Storage_142674e30() throw() : end(0), limit(0), flag(false) { range.Rewind(); }
    ~Storage_142674e30()
    {
        if (range.start)
            DAT_1465a34c0(range.start);
    }
};

class Buffer_FUN_142674e30
{
public:
    Buffer_FUN_142674e30(int n);
    void FUN_142676720(const char* text, int n);

    Storage_142674e30 storage;
};

Buffer_FUN_142674e30::Buffer_FUN_142674e30(int n)
{
    FUN_142676720(DAT_1430604b4, n);
}
}   // namespace f4m_142674e30

// @f4 0x142674e80
namespace f4m_142674e80 {
extern const char DAT_142c4c190[];
void FUN_142676720(void* object, const char* format, ...);

struct ZeroPointer_142674e80 {
    ZeroPointer_142674e80() : value(0) {}
    uint64_t value;
};

struct StringBase_142674e80 {
    ZeroPointer_142674e80 buffer;
    ZeroPointer_142674e80 end;
    uint64_t capacity;
    uint64_t allocator;
    uint8_t flags;

    StringBase_142674e80() : capacity(0), allocator(0), flags(0) {
        end.value = buffer.value;
    }
    ~StringBase_142674e80();
};

class FloatString_142674e80 : public StringBase_142674e80 {
public:
    FloatString_142674e80(float value);
};

// src: reasoned name, string constructor formatting a float via variadic FUN_142676720
FloatString_142674e80::FloatString_142674e80(float value) {
    FUN_142676720(this, DAT_142c4c190, value);
}
}   // namespace f4m_142674e80

// @f4 0x142674ee0
namespace f4m_142674ee0 {
void FUN_142676720(void* self, const char* format, ...); // formats into the string

// Owns the text; its constructor leaves an empty string behind.
struct Buffer_142674ee0
{
    struct Range
    {
        void* first;
        void* last;
        void* end;
        Range() : first(0), last(0), end(0) {}
        void clear() { last = first; }
    };
    Range range;
    void* extra;
    char flags;

    Buffer_142674ee0() : extra(0), flags(0) { range.clear(); }
    ~Buffer_142674ee0();
};

struct Obj_142674ee0 : Buffer_142674ee0
{
    Obj_142674ee0(double value);
};

Obj_142674ee0::Obj_142674ee0(double value)
{
    FUN_142676720(this, "%f", value);
}
}   // namespace f4m_142674ee0
