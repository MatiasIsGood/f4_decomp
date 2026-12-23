// src/f4staging/f4blk_142690000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdexcept>
#include <new>
#include <stdint.h>
#include <vector>

// @f4 0x14269d230
namespace f4m_14269d230 {
extern void (*DAT_1465a34c0)(void* buffer);

struct BufferedCollection
{
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacityEnd;
    size_t pendingCount;

    void FUN_14269d230();
};

void BufferedCollection::FUN_14269d230()
{
    if (begin != end)
        end = begin;
    pendingCount = 0;

    if (begin)
    {
        DAT_1465a34c0(begin);
        begin = 0;
        end = 0;
        capacityEnd = 0;
    }
}
}   // namespace f4m_14269d230

// @f4 0x14269d280
namespace f4m_14269d280 {
extern "C" {
    extern void* DAT_14306bab8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_14269d280 {
    ~Member_14269d280() {
        FUN_14260c2a0(this);
    }
};

struct Base_14269d280 {
    void* vftable;
    ~Base_14269d280() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14269d280 : public Base_14269d280 {
    char unk08[0x215d0];
    Member_14269d280 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14269d280();
};

// src: PDB 1.10.155
HttpRequest_14269d280::~HttpRequest_14269d280() {
    vftable = &DAT_14306bab8;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14269d280

// @f4 0x14269d2e0
namespace f4m_14269d2e0 {
extern "C" {
    extern void* DAT_14306bab8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_14269d2e0 {
    ~Member_14269d2e0() {
        FUN_14260c2a0(this);
    }
};

struct Base_14269d2e0 {
    void* vftable;
    ~Base_14269d2e0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14269d2e0 : public Base_14269d2e0 {
    char unk08[0x215d0];
    Member_14269d2e0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14269d2e0();
};

// src: PDB 1.10.155
HttpRequest_14269d2e0::~HttpRequest_14269d2e0() {
    vftable = &DAT_14306bab8;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14269d2e0

// @f4 0x14269d340
namespace f4m_14269d340 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// FUN_14269d340 is the compiler's destructor for the small-value pair that FUN_1425f1980 builds on
// its stack (FUN_1425f1a20 constructs it, this frees it).  src: reasoned name (caller/copy constructors)
//
// Each member is a small vector: begin/end/capacityEnd pointers for a heap block, a 64-bit element
// count, and an inline buffer that is used while begin == end.  The destructor drops the heap block
// through the engine's global block free.  src: reasoned name (the copy routines' inline/heap test)
extern void (*DAT_1465a34c0)(void*);

struct Vec8 {
    void* begin;
    void* end;
    void* cap;
    uint64_t count;
    uint64_t items[4];

    ~Vec8() {
        if (begin != end)
            end = begin;
        count = 0;
        if (begin) {
            DAT_1465a34c0(begin);
            begin = 0;
            end = 0;
            cap = 0;
        }
    }
};

struct Vec4 {
    void* begin;
    void* end;
    void* cap;
    uint64_t count;
    uint32_t items[8];

    ~Vec4() {
        if (begin != end)
            end = begin;
        count = 0;
        if (begin) {
            DAT_1465a34c0(begin);
            begin = 0;
            end = 0;
            cap = 0;
        }
    }
};

struct SmallVecPair_14269d340 {
    Vec8 a;
    Vec4 b;
    ~SmallVecPair_14269d340();
};

SmallVecPair_14269d340::~SmallVecPair_14269d340()
{
}
}   // namespace f4m_14269d340

// @f4 0x14269d3f0
namespace f4m_14269d3f0 {
extern "C" {
    extern void* DAT_14306bab8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_14269d3f0 {
    ~Member_14269d3f0() {
        FUN_14260c2a0(this);
    }
};

struct Base_14269d3f0 {
    void* vftable;
    ~Base_14269d3f0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14269d3f0 : public Base_14269d3f0 {
    char unk08[0x215d0];
    Member_14269d3f0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14269d3f0() {
        vftable = &DAT_14306bab8;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14269d3f0(HttpRequest_14269d3f0* p, unsigned int flags) {
    p->~HttpRequest_14269d3f0();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_14269d3f0

// @f4 0x14269d470
namespace f4m_14269d470 {
extern "C" {
    extern void* DAT_14306bab8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_14269d470 {
    ~Member_14269d470() {
        FUN_14260c2a0(this);
    }
};

struct Base_14269d470 {
    void* vftable;
    ~Base_14269d470() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14269d470 : public Base_14269d470 {
    char unk08[0x215d0];
    Member_14269d470 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14269d470() {
        vftable = &DAT_14306bab8;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14269d470(HttpRequest_14269d470* p, unsigned int flags) {
    p->~HttpRequest_14269d470();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_14269d470

// @f4 0x14269d4f0
namespace f4m_14269d4f0 {
void FUN_14269d340(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14269d4f0(void* apArg1, int apArg2)
{
    FUN_14269d340(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14269d4f0

// @f4 0x14269db00
namespace f4m_14269db00 {
// A byte vector laid out as the standard library's (first, last, end).
struct ByteVector {
    uint8_t* first;
    uint8_t* last;
    uint8_t* end;

    void FUN_14261e710(size_t count);
    void FUN_14261e7a0(size_t count);

    bool Inside(const uint8_t* item) const { return item < last && first <= item; }

    void reserve(size_t count)
    {
        if (static_cast<size_t>(end - first) < count) {
            if (static_cast<size_t>(-1) / sizeof(uint8_t) < count)
                std::_Xlength_error("vector<T> too long");
            FUN_14261e710(count);
        }
    }

    void push_back(const uint8_t& value)
    {
        if (Inside(&value)) {
            size_t index = &value - first;
            if (last == end)
                FUN_14261e7a0(1);
            ::new (static_cast<void*>(last)) uint8_t(first[index]);
            ++last;
        } else {
            if (last == end)
                FUN_14261e7a0(1);
            ::new (static_cast<void*>(last)) uint8_t(value);
            ++last;
        }
    }
};

// Bytes kept in a 32-byte inline buffer until they outgrow it, then in the vector.
struct PendingBytes {
    ByteVector bytes;
    size_t count;
    uint8_t buffer[32];

    void FUN_14269db00(size_t capacity);
};

// Reserves room for the requested capacity and copies the pending bytes into the vector.
void PendingBytes::FUN_14269db00(size_t capacity)
{
    bytes.reserve(capacity);
    for (size_t i = 0; i < count; ++i)
        bytes.push_back(buffer[i]);
}
}   // namespace f4m_14269db00

// @f4 0x14269dbe0
namespace f4m_14269dbe0 {
struct _14269dbe0_Holder {
    uint32_t* myfirst;
    uint32_t* mylast;
    uint32_t* myend;
    size_t count;
    uint32_t items[1];

    // src: reasoned name
    void ReserveAndCopy(size_t cap);
};


extern "C" void __fastcall FUN_1425c2090(_14269dbe0_Holder* self, size_t n);
extern "C" void __fastcall FUN_1425c2130(_14269dbe0_Holder* self, size_t n);

// Reserves vector capacity and appends each stored item into the buffer.
void _14269dbe0_Holder::ReserveAndCopy(size_t cap) {
    if ((size_t)(myend - myfirst) < cap) {
        if (cap > 0x3fffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1425c2090(this, cap);
    }
    for (size_t i = 0; i < count; ++i) {
        const uint32_t* ptr = &items[i];
        uint32_t* last = mylast;
        if (ptr < last && myfirst <= ptr) {
            size_t off = ptr - myfirst;
            if (last == myend) {
                FUN_1425c2130(this, 1);
            }
            if (mylast) {
                *mylast = myfirst[off];
            }
        } else {
            if (last == myend) {
                FUN_1425c2130(this, 1);
            }
            if (mylast) {
                *mylast = *ptr;
            }
        }
        ++mylast;
    }
}
}   // namespace f4m_14269dbe0

// @f4 0x14269dcd0
namespace f4m_14269dcd0 {
extern void* FUN_14267f480(void* a1);

class DataContainer {
public:
    void* FUN_14269dcd0();
};

void* DataContainer::FUN_14269dcd0()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return FUN_14267f480(this);
}
}   // namespace f4m_14269dcd0

// @f4 0x14269dcf0
namespace f4m_14269dcf0 {
struct Owner {
    char pad00[0x215d8];
    void* value;
    char padE0[8];
    void* other;
    char padF0[8];
    void* result;
};

void* FUN_14269dcf0(Owner* self)
{
    void* p = self->value;
    if (self->other == p)
        return &self->result;
    return p;
}
}   // namespace f4m_14269dcf0

// @f4 0x14269dd10
namespace f4m_14269dd10 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* FUN_14269dd10(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_14269dd10

// @f4 0x14269dd20
namespace f4m_14269dd20 {
namespace bnet
{
    // bnet's free hook (set at startup).
    extern void (*DAT_1465a34c0)(void* apMemory);
}

// The length of a text.
size_t FUN_14259b740(const char* text);

// The pointers of a string's storage (a vector in the original).
struct TextStorage
{
    TextStorage() : first(0), last(0), limit(0) {}
    ~TextStorage()
    {
        if (first)
        {
            bnet::DAT_1465a34c0(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }
    void clear() { last = first; }

    char* first;
    char* last;
    char* limit;
};

// bnet::_impl::FixedString<32, 1, 1, StdAllocator<char>>, read only here.
class FixedString32
{
public:
    const char* c_str() const { return storage.limit - storage.first != 0 ? storage.first : local; }
    size_t length() const { return count; }

private:
    TextStorage storage;
    size_t count;
    char local[32];
};

// bnet::_impl::FixedString<256, 1, 1, StdAllocator<char>>, named after its destructor.
class FUN_142590830
{
public:
    FUN_142590830(const char* text) : count(0)
    {
        local[0] = 0;
        storage.clear();
        FUN_142594590(text, FUN_14259b740(text));
    }
    ~FUN_142590830();

    FUN_142590830& operator+=(const char* text)
    {
        FUN_142594590(text, FUN_14259b740(text));
        return *this;
    }
    FUN_142590830& operator+=(const FixedString32& other)
    {
        FUN_142594590(other.c_str(), other.length());
        return *this;
    }

private:
    // Appends a number of characters.
    void FUN_142594590(const char* text, size_t count);

    TextStorage storage;
    size_t count;
    char local[256];
};
typedef FUN_142590830 FixedString256;

namespace bnet
{
class CdpKeyRequest
{
private:
    static FixedString256 GetEndpoint(const FixedString32& project, const FixedString32& branch);
};
}

// src: PDB 1.10.155 0x14269dd20
FixedString256 bnet::CdpKeyRequest::GetEndpoint(const FixedString32& project, const FixedString32& branch)
{
    FixedString256 path("/cdp-user/projects/");
    path += project;
    path += "/branches/";
    path += branch;
    path += "/depots/.json";
    return path;
}
}   // namespace f4m_14269dd20

// @f4 0x14269de10
namespace f4m_14269de10 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* FUN_14269de10(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_14269de10

// @f4 0x14269de20
namespace f4m_14269de20 {
// Returns its argument unchanged.
void* FUN_14269de20(void* object)
{
    return object;
}
}   // namespace f4m_14269de20

// @f4 0x14269de30
namespace f4m_14269de30 {
// Returns its argument unchanged.
void* FUN_14269de30(void* object)
{
    return object;
}
}   // namespace f4m_14269de30

// @f4 0x14269de40
namespace f4m_14269de40 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_14269de40(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14269de40

// @f4 0x14269de50
namespace f4m_14269de50 {
// Always true (a trivial override).
bool FUN_14269de50()
{
    return true;
}
}   // namespace f4m_14269de50

// @f4 0x14269de60
namespace f4m_14269de60 {
// Always true (a trivial override).
bool FUN_14269de60()
{
    return true;
}
}   // namespace f4m_14269de60

// @f4 0x14269de70
namespace f4m_14269de70 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_14269de70(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_14269de70

// @f4 0x14269de80
namespace f4m_14269de80 {
class TESForm {
public:
    bool FUN_14269de80();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_14269de80()
{
    return vtable != unk08;
}
}   // namespace f4m_14269de80

// @f4 0x14269de90
namespace f4m_14269de90 {
void FUN_14260caf0(void* apArg1);

void FUN_14269de90(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    FUN_14260caf0(apArg1);
}
}   // namespace f4m_14269de90

// @f4 0x14269dec0
namespace f4m_14269dec0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void FUN_14269dec0(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace f4m_14269dec0

// @f4 0x14269ded0
namespace f4m_14269ded0 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void FUN_14269ce80(void* target, Nested** field, void* value, void* context, int flags);

void* FUN_14269ded0(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    FUN_14269ce80(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace f4m_14269ded0

// @f4 0x14269df10
namespace f4m_14269df10 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_14269df10(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_14269df10
