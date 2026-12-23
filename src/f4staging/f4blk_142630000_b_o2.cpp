// src/f4staging/f4blk_142630000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <vector>
#include <algorithm>

// @f4 0x14263b000
namespace f4m_14263b000 {
// src: placeholder name FUN_14263b000 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void FUN_14262bc20(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { FUN_14262bc20(this, &other); }
};

void FUN_14263b000(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_14263b000

// @f4 0x14263b280
namespace f4m_14263b280 {
// src: PDB 1.10.155

extern "C" const char DAT_143067ba0[];

struct SmallVec_14263b280;
void FUN_14260e0f0(SmallVec_14263b280* self, size_t cap);
void FUN_142610640(SmallVec_14263b280* self, const char* const* val);

struct SmallVec_14263b280 {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            FUN_142610640(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                FUN_14260e0f0(this, next);
                FUN_142610640(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot_14263b280 {
    uint8_t unk00[0x18];
    ~CbSlot_14263b280();
};

struct CbBase_14263b280 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_14263b280 Clone() const;
};

struct Member215d8_14263b280;
void FUN_142674c80(Member215d8_14263b280* self);
struct Member215d8_14263b280 {
    uint8_t unk00[0x1070];
    Member215d8_14263b280() { FUN_142674c80(this); }
    ~Member215d8_14263b280();
};

struct HttpRequestBase_14263b280;
void FUN_14267e320(HttpRequestBase_14263b280* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_14263b280 {
    virtual ~HttpRequestBase_14263b280();
    uint8_t unk08[0x1158];
    SmallVec_14263b280 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_14263b280(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        FUN_14267e320(this, globalInfo, method, a4, a5, a7);
    }
};

void FUN_14263b850(void* self, const void* globalInfo);

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};

template <class Cb>
class HttpRequest : public HttpRequestBase_14263b280 {
public:
    Member215d8_14263b280 m_215d8;
    CbSlot_14263b280 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_14263b280& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<const bnet::_impl::FixedVector<bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char> >, 16, 1, bnet::_impl::StdAllocator<bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char> >> > >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_14263b280& cb, bool a7)
    : HttpRequestBase_14263b280(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    FUN_14263b850(this, globalInfo);
    headers.PushBack(DAT_143067ba0);
}
}   // namespace f4m_14263b280

// @f4 0x14263b470
namespace f4m_14263b470 {
extern "C" {
    extern void* DAT_1430566f8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_14263b470 {
    ~Member_14263b470() {
        FUN_14260c2a0(this);
    }
};

struct Base_14263b470 {
    void* vftable;
    ~Base_14263b470() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14263b470 : public Base_14263b470 {
    char unk08[0x215d0];
    Member_14263b470 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14263b470();
};

// src: PDB 1.10.155
HttpRequest_14263b470::~HttpRequest_14263b470() {
    vftable = &DAT_1430566f8;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14263b470

// @f4 0x14263b4d0
namespace f4m_14263b4d0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14263b4d0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14263b4d0

// @f4 0x14263b510
namespace f4m_14263b510 {
extern "C" {
    extern void* DAT_1430566f8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_14263b510 {
    ~Member_14263b510() {
        FUN_14260c2a0(this);
    }
};

struct Base_14263b510 {
    void* vftable;
    ~Base_14263b510() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14263b510 : public Base_14263b510 {
    char unk08[0x215d0];
    Member_14263b510 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14263b510();
};

// src: PDB 1.10.155
HttpRequest_14263b510::~HttpRequest_14263b510() {
    vftable = &DAT_1430566f8;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14263b510

// @f4 0x14263b570
namespace f4m_14263b570 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void FUN_1425926e0(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void FUN_142594330(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* FUN_14263b570(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        FUN_1425926e0(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        FUN_142594330(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace f4m_14263b570

// @f4 0x14263b5e0
namespace f4m_14263b5e0 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void FUN_1425926e0(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void FUN_142594330(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* FUN_14263b5e0(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        FUN_1425926e0(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        FUN_142594330(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace f4m_14263b5e0

// @f4 0x14263b690
namespace f4m_14263b690 {
int FUN_14259b790(const char* a, const char* b, size_t n);

// bnet fixed-capacity string: heap vector when grown, inline buffer otherwise (see work/0x14261ad70)
struct FixedString_14263b690
{
    const char* c_str() const { return m_data.capacity() ? &m_data[0] : m_buffer; }
    size_t length() const { return m_length; }

    std::vector<char> m_data;   // 0x00
    size_t m_length;            // 0x18
    char m_buffer[1];           // 0x20
};

// operator<: compares the strings including the terminator.
bool FUN_14263b690(const FixedString_14263b690& a, const FixedString_14263b690& b)
{
    return FUN_14259b790(a.c_str(), b.c_str(), std::min(a.length() + 1, b.length() + 1)) < 0;
}
}   // namespace f4m_14263b690

// @f4 0x14263b6f0
namespace f4m_14263b6f0 {
extern void FUN_142595c20(void*);
extern void FUN_142599a70(void*);
extern void FUN_1425991b0(void*);

struct SBase {
    ~SBase() {
        FUN_1425991b0(this);
    }
};

struct S : SBase {
    void* f0;
    void* f8;
    void* f10;
    void* f18;

    ~S() {
        if (f0 == f8) {
            FUN_142595c20(this);
        } else {
            FUN_142599a70(this);
        }
        f18 = nullptr;
    }
};

void* FUN_14263b6f0(S* self, uint32_t flags) {
    self->~S();
    if (flags & 1) {
        ::operator delete(self);
    }
    return self;
}
}   // namespace f4m_14263b6f0

// @f4 0x14263b750
namespace f4m_14263b750 {
extern "C" {
    extern void* DAT_1430566f8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_14263b750 {
    ~Member_14263b750() {
        FUN_14260c2a0(this);
    }
};

struct Base_14263b750 {
    void* vftable;
    ~Base_14263b750() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14263b750 : public Base_14263b750 {
    char unk08[0x215d0];
    Member_14263b750 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14263b750() {
        vftable = &DAT_1430566f8;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14263b750(HttpRequest_14263b750* p, unsigned int flags) {
    p->~HttpRequest_14263b750();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_14263b750

// @f4 0x14263b7d0
namespace f4m_14263b7d0 {
extern "C" {
    extern void* DAT_1430566f8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_14263b7d0 {
    ~Member_14263b7d0() {
        FUN_14260c2a0(this);
    }
};

struct Base_14263b7d0 {
    void* vftable;
    ~Base_14263b7d0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14263b7d0 : public Base_14263b7d0 {
    char unk08[0x215d0];
    Member_14263b7d0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14263b7d0() {
        vftable = &DAT_1430566f8;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14263b7d0(HttpRequest_14263b7d0* p, unsigned int flags) {
    p->~HttpRequest_14263b7d0();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_14263b7d0

// @f4 0x14263bc40
namespace f4m_14263bc40 {
// bnet::Url, named after its destructor.
class FUN_14260c320;
typedef FUN_14260c320 Url;

void FUN_142684270(Url* url, const char* text);
void FUN_1426848d0(Url* url, const char* key, const char* value);

class FUN_14260c320
{
public:
    FUN_14260c320(const char* text) { FUN_142684270(this, text); }
    ~FUN_14260c320();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

namespace bnet
{
enum Platform : int;
const char* PlatformEnumToString(Platform platform);
}

namespace bnet
{
class GlobalInfo;
}

const char* FUN_14264bc40(const bnet::GlobalInfo& info);

namespace bnet
{
// The original function is local to its source file; this namespace stands in for that file.
namespace WorkshopBlacklistFile
{
// src: PDB 1.10.155 0x14263bc40
Url BuildUrl(const GlobalInfo& info, Platform platform)
{
    Url url("/ugc-workshop/blacklist");
    FUN_1426848d0(&url, "platform", PlatformEnumToString(platform));
    FUN_1426848d0(&url, "product", FUN_14264bc40(info));
    return url;
}
}
}
}   // namespace f4m_14263bc40

// @f4 0x14263bd30
namespace f4m_14263bd30 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);

}

extern void (*DAT_1465a34c0)(void* ptr);


struct Elem_14263bd30 {
    void* ptr;
    void* last;
    void* end;
    uint8_t post[0x18];
};

struct DynArray_14263bd30;
extern void FUN_14263c130(DynArray_14263bd30* self, size_t count);
extern void FUN_14263c590(DynArray_14263bd30* self, const Elem_14263bd30& val);

struct DynArray_14263bd30 {
    Elem_14263bd30* m_first;
    Elem_14263bd30* m_last;
    Elem_14263bd30* m_end;
    size_t m_inlineSize;
    Elem_14263bd30 m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray_14263bd30::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0x555555555555555ULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_14263c130(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        FUN_14263c590(this, m_inlineBuf[i]);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        if (m_inlineBuf[i].ptr) {
            DAT_1465a34c0(m_inlineBuf[i].ptr);
            m_inlineBuf[i].ptr = 0;
            m_inlineBuf[i].last = 0;
            m_inlineBuf[i].end = 0;
        }
    }
}
}   // namespace f4m_14263bd30

// @f4 0x14263be10
namespace f4m_14263be10 {
extern void* FUN_14267f480(void* a1);

class DataContainer {
public:
    void* FUN_14263be10();
};

void* DataContainer::FUN_14263be10()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return FUN_14267f480(this);
}
}   // namespace f4m_14263be10

// @f4 0x14263be30
namespace f4m_14263be30 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* FUN_14263be30(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_14263be30

// @f4 0x14263be50
namespace f4m_14263be50 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* FUN_14263be50(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_14263be50

// @f4 0x14263be60
namespace f4m_14263be60 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* FUN_14263be60(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_14263be60

// @f4 0x14263be70
namespace f4m_14263be70 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_14263be70(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14263be70

// @f4 0x14263be80
namespace f4m_14263be80 {
// Always true (a trivial override).
bool FUN_14263be80()
{
    return true;
}
}   // namespace f4m_14263be80

// @f4 0x14263be90
namespace f4m_14263be90 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_14263be90(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_14263be90

// @f4 0x14263bea0
namespace f4m_14263bea0 {
void FUN_14260caf0(void* apArg1);

void FUN_14263bea0(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    FUN_14260caf0(apArg1);
}
}   // namespace f4m_14263bea0

// @f4 0x14263bed0
namespace f4m_14263bed0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void FUN_14263bed0(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace f4m_14263bed0

// @f4 0x14263bee0
namespace f4m_14263bee0 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void FUN_142639a00(void* target, Nested** field, void* value, void* context, int flags);

void* FUN_14263bee0(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    FUN_142639a00(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace f4m_14263bee0

// @f4 0x14263bf20
namespace f4m_14263bf20 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_14263bf20(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_14263bf20
