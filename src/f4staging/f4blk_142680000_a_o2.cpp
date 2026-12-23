// src/f4staging/f4blk_142680000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <vector>
#include <new>
#include <type_traits>
#include <memory>
#include <stdint.h>
#include <cstdint>

// @f4 0x14268a020
namespace f4m_14268a020 {
// FUN_14268a020: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void FUN_14268a020()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_14268a020

// @f4 0x14268a040
namespace f4m_14268a040 {
// FUN_14268a040: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void FUN_14268a040()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_14268a040

// @f4 0x14268a170
namespace f4m_14268a170 {
void FUN_142689490();
void FUN_14268a1c0(void* a1);

void FUN_14268a170(void* a1)
{
    void* ptr1 = *(void**)((char*)a1 + 8);
    void* ptr2 = a1;
    if (*(void**)a1 == ptr1)
    {
        FUN_142689490();
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
    else
    {
        FUN_14268a1c0(ptr2);
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
}
}   // namespace f4m_14268a170

// @f4 0x14268a1c0
namespace f4m_14268a1c0 {
struct Element64
{
    void* text;
    unsigned __int64 length;
    unsigned __int64 capacity;
    char pad[0x28];
};

struct Element64Vector
{
    Element64* first;
    Element64* last;
    Element64* end;

    void FUN_14268a1c0();  // std::vector<FixedString>::clear  // src: PDB 1.10.155
};

extern void (*DAT_1465a34c0)(void* text);

void Element64Vector::FUN_14268a1c0()
{
    Element64* const lastElement = last;
    if (first != lastElement)
    {
        Element64* element = first;
        do
        {
            if (element != nullptr && element->text != nullptr)
            {
                DAT_1465a34c0(element->text);
                element->text = nullptr;
                element->length = 0;
                element->capacity = 0;
            }
            ++element;
        } while (element != lastElement);
        last = first;
    }
    else
    {
        last = first;
    }
}
}   // namespace f4m_14268a1c0

// @f4 0x14268a250
namespace f4m_14268a250 {
// src: PC_PDB_2019 0x14268a250 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void FUN_1426885f0(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { FUN_1426885f0(this, &other); }
};

void FUN_14268a250(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (static_cast<void *>(where)) Element(value);
}
}   // namespace f4m_14268a250

// @f4 0x14268a300
namespace f4m_14268a300 {
extern void* DAT_1465a34c0;

void FUN_14268a300(void* apArg1, void* apArg2)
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
}   // namespace f4m_14268a300

// @f4 0x14268a380
namespace f4m_14268a380 {
struct Entry {
    void* object;
    void (*release)(void*);
};

struct IteratorTag {};

struct Iterator : IteratorTag {
    Entry* position;
    Iterator() : position(0) {}
    Iterator(Entry* start) : position(start) {}
};

struct EntryArray {
    Entry* first;
    Entry* last;
    Iterator FUN_14268a380(Iterator from, Iterator to);
};

Entry* FUN_142687770(Entry* from, Entry* to, Entry* dest, IteratorTag tag);
void FUN_142689ce0(EntryArray* array, Entry* from, Entry* to);
void FUN_14268a1c0(EntryArray* array);

// Removes the entries in [from, to) and returns an iterator to the entry now at 'from'.
Iterator EntryArray::FUN_14268a380(Iterator from, Iterator to)
{
    if (from.position == first && to.position == last) {
        FUN_14268a1c0(this);
        return from;
    }
    if (from.position != to.position) {
        Entry* newLast = FUN_142687770(to.position, last, from.position, from);
        FUN_142689ce0(this, newLast, last);
        last = newLast;
        return from;
    }
    return from;
}
}   // namespace f4m_14268a380

// @f4 0x14268a4b0
namespace f4m_14268a4b0 {
extern void FUN_1426895b0(void* self, uint64_t newCap);
extern void FUN_14268a530(void* self, const uint64_t* val);

void FUN_14268a4b0(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0x4) {
            FUN_1426895b0(self, nextCount);
            FUN_14268a530(self, val);
        } else {
            uint64_t* slot = reinterpret_cast<uint64_t*>(base + 0x18 + nextCount * 8);
            if (slot != nullptr) {
                *slot = *val;
            }
            ++(*reinterpret_cast<uint64_t*>(base + 0x18));
            return;
        }
    } else {
        FUN_14268a530(self, val);
    }
    *reinterpret_cast<int64_t*>(base + 0x18) =
        *reinterpret_cast<uint64_t**>(base + 8) - *reinterpret_cast<uint64_t**>(base);
}
}   // namespace f4m_14268a4b0

// @f4 0x14268a530
namespace f4m_14268a530 {
struct PointerVector {
    void** first;
    void** last;
    void** end;
};

void FUN_142689ec0(PointerVector* vector, size_t count);

// Appends a copy of an element, handling a source that lies inside the vector.
void FUN_14268a530(PointerVector* vector, void** value)
{
    if (value < vector->last && vector->first <= value) {
        size_t index = value - vector->first;
        if (vector->last == vector->end)
            FUN_142689ec0(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = vector->first[index];
    } else {
        if (vector->last == vector->end)
            FUN_142689ec0(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = *value;
    }
    ++vector->last;
}
}   // namespace f4m_14268a530

// @f4 0x14268a5c0
namespace f4m_14268a5c0 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Vector_14268a5c0 {
    void** first;
    void** last;
    void** end;
};
void FUN_142689e30(Vector_14268a5c0* vector, size_t count);

// Reserves room for count pointers.
void FUN_14268a5c0(Vector_14268a5c0* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x1FFFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_142689e30(vector, count);
    }
}
}   // namespace f4m_14268a5c0

// @f4 0x14268a600
namespace f4m_14268a600 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14268a600(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14268a600

// @f4 0x14268a640
namespace f4m_14268a640 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14268a640(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14268a640

// @f4 0x14268a6c0
namespace f4m_14268a6c0 {
extern unsigned char DAT_1430501f8[];
extern unsigned char DAT_143068960[];
extern unsigned char DAT_143068a38[];
extern unsigned char DAT_143068aa8[];
void FUN_142606a30(__int64, __int64, __int64);
void FUN_14260aed0(__int64, int, __int64, __int64, int, __int64, unsigned char);
void FUN_142675f20(__int64);
void FUN_142676060(__int64);
void FUN_14267e800(__int64);
void FUN_14267e8d0(__int64, __int64);
void FUN_14267e8f0(__int64);
void FUN_14267eda0(__int64, __int64, int);
void FUN_14267ee10(__int64);

struct M0_14268a6c0_FUN_14260bd40 { __int64 d[1]; M0_14268a6c0_FUN_14260bd40(int p0, __int64 p1, __int64 p2, int p3, __int64 p4, unsigned char p5) { FUN_14260aed0((__int64)this, p0, p1, p2, p3, p4, p5); } ~M0_14268a6c0_FUN_14260bd40(); };
struct C_14268a6c0 {
    M0_14268a6c0_FUN_14260bd40 m0;
    C_14268a6c0(__int64 value, __int64 arg2, __int64 arg3, __int64 value2, __int64 arg5);
};
C_14268a6c0::C_14268a6c0(__int64 value, __int64 arg2, __int64 arg3, __int64 value2, __int64 arg5)
    : m0(10, arg2, (__int64)DAT_143068960, 1, arg5, 0)
{
    __int64 self = (__int64)this;
    *(__int64*)self = (__int64)DAT_143068a38;
    FUN_14267e800(self);
    FUN_14267e8f0(self);
    FUN_14267eda0(self, value, 0);
    FUN_14267ee10(self);
    FUN_14267e8d0(self, (__int64)DAT_1430501f8);
    FUN_142675f20(self + 136664);
    FUN_142606a30(self + 136664, (__int64)DAT_143068aa8, value2);
    FUN_142676060(self + 136664);
}
}   // namespace f4m_14268a6c0

// @f4 0x14268a790
namespace f4m_14268a790 {
// FUN_14268a790: constructor of UpdateFirstPartyEntitlementRequest (src: PDB RTTI)

extern "C" {
    void FUN_14268a9c0(void*, void*, void*, unsigned int, void*, void*) throw(...);
    extern char DAT_143068a38[];
}

// Base ctor binds to the raw FUN_14260aed0 symbol via the namespace placeholder trick.
namespace FUN_14260aed0 {
struct Base {
    void* pad;
    Base(unsigned int, void*, char const*, unsigned int, void*, unsigned char) throw(...);
};
}

struct Destructible { ~Destructible(); };

struct UpdateFirstPartyEntitlementRequest : FUN_14260aed0::Base
{
    void* vftable;
    Destructible m;

    UpdateFirstPartyEntitlementRequest(void*, void*, unsigned int, void*, void*, void*);
};

UpdateFirstPartyEntitlementRequest::UpdateFirstPartyEntitlementRequest(
    void* p1, void* p2, unsigned int p3, void* p4, void* p5, void* p6)
    : Base(10, p2, "/fulfillment/update_first_party_entitlements", 1, p6, 0)
{
    *(void**)this = DAT_143068a38;
    FUN_14268a9c0(this, p2, p1, p3, p4, p5);
}
}   // namespace f4m_14268a790

// @f4 0x14268a840
namespace f4m_14268a840 {
extern "C" {
    extern void* DAT_143050228;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_14268a840 {
    ~Member_14268a840() {
        FUN_14260c2a0(this);
    }
};

struct Base_14268a840 {
    void* vftable;
    ~Base_14268a840() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14268a840 : public Base_14268a840 {
    char unk08[0x215d0];
    Member_14268a840 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14268a840();
};

// src: PDB 1.10.155
HttpRequest_14268a840::~HttpRequest_14268a840() {
    vftable = &DAT_143050228;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14268a840

// @f4 0x14268a8a0
namespace f4m_14268a8a0 {
extern "C" {
    extern void* DAT_143050228;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_14268a8a0 {
    ~Member_14268a8a0() {
        FUN_14260c2a0(this);
    }
};

struct Base_14268a8a0 {
    void* vftable;
    ~Base_14268a8a0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14268a8a0 : public Base_14268a8a0 {
    char unk08[0x215d0];
    Member_14268a8a0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14268a8a0() {
        vftable = &DAT_143050228;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14268a8a0(HttpRequest_14268a8a0* p, unsigned int flags) {
    p->~HttpRequest_14268a8a0();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_14268a8a0

// @f4 0x14268a920
namespace f4m_14268a920 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x4];
    int m4; // +0x4
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, void*);
    uint8_t pad8[0x22640];
    unsigned char m22648; // +0x22648
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void* FUN_1425fbba0(void*, Object3*);
void* FUN_14260f250(void*, void*, void*, void*, int);
void* FUN_142679d60(int, int);
int FUN_142682670(void*);
unsigned char FUN_142682e30(void*);

void* FUN_14268a920(Object2* apArg1, void* apArg2, Object* apArg3, void* apArg4)
{
    FUN_14260f250(apArg1, apArg3, apArg3, apArg4, 0);
    int value2 = apArg3->m4;
    int result2 = FUN_142682670(apArg3);
    void* result3 = FUN_142679d60(value2, result2);
    unsigned char result4 = FUN_142682e30(apArg3);
    if (result4 != 0)
    {
        apArg1->vf4(apArg2, result3);
    }
    else
    {
        Object3* sub = (Object3*)&apArg1->m22648;
        sub->m0->m18 = 0;
        FUN_1425fbba0(apArg2, sub);
    }
    return apArg2;
}
}   // namespace f4m_14268a920

// @f4 0x14268a9c0
namespace f4m_14268a9c0 {
// src: symbol AddVCCSPlatform and the request writer's member offset.
class BaseHttpRequest
{
public:
    void AddVCCSPlatform();

private:
    std::aligned_storage<0x215d8, 8>::type requestState;
};

// src: symbol BeginObject.
class JsonWriter
{
public:
    void BeginObject();
};

struct AuthToken;

// src: JSON writer owned by the request.
struct EntitlementRequest : BaseHttpRequest
{
    void FUN_14268a9c0(const void*, const char* endpoint, const void*,
                       const AuthToken* auth, const char* apiKey);
    JsonWriter json;
};

// src: the token uses allocated text when its range is nonempty.
struct AuthToken
{
    std::aligned_storage<0x10, 8>::type tokenState;
    const char* textBegin;
    const char* textCapacityEnd;
    const char* textEnd;
    const char* inlineCapacityEnd;
    char inlineText;

    const char* Text() const
    {
        const ptrdiff_t reservedLength = textEnd - textBegin;
        return reservedLength ? textBegin : &inlineText;
    }
};

extern "C" const char DAT_1430501f8[]; // src: string "application/json".
extern "C" const char DAT_143068aa8[]; // src: string "api_key".
extern "C" const char DAT_143059e48[]; // src: string "token".
extern "C" void FUN_14267e800(BaseHttpRequest* request);
extern "C" void FUN_14267e8f0(BaseHttpRequest* request);
extern "C" void FUN_14267eda0(BaseHttpRequest* request, const char* endpoint, int flags);
extern "C" void FUN_14267e8d0(BaseHttpRequest* request, const char* contentType);
extern "C" void FUN_142606a30(JsonWriter* writer, const char* key, const char* value);
extern "C" void FUN_142676060(JsonWriter* writer);

// src: address placeholder for request setup that writes the token and API key.
void EntitlementRequest::FUN_14268a9c0(const void*, const char* endpoint,
                   const void*, const AuthToken* auth, const char* apiKey)
{
    FUN_14267e800(this);
    FUN_14267e8f0(this);
    FUN_14267eda0(this, endpoint, 0);
    AddVCCSPlatform();
    FUN_14267e8d0(this, DAT_1430501f8);

    while (!auth)
    {
        json.BeginObject();
        FUN_142606a30(&json, DAT_143068aa8, apiKey);
        return FUN_142676060(&json);
    }

    const char* token = auth->Text();
    json.BeginObject();
    FUN_142606a30(&json, DAT_143059e48, token);
    FUN_142606a30(&json, DAT_143068aa8, apiKey);
    return FUN_142676060(&json);
}
}   // namespace f4m_14268a9c0

// @f4 0x14268aab0
namespace f4m_14268aab0 {
struct Object;

struct Member215d8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x215d8];
	Member215d8_Object k215d8;
};

extern char DAT_143059e48[];
extern char DAT_143068aa8[];
void FUN_142675f20(void*);
void FUN_142606a30(void*, void*, unsigned __int64);
void FUN_142676060(void*);

void FUN_14268aab0(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	FUN_142675f20(&apThis->k215d8);
	FUN_142606a30(&apThis->k215d8, DAT_143059e48, auiArg1);
	FUN_142606a30(&apThis->k215d8, DAT_143068aa8, auiArg2);
	FUN_142676060(&apThis->k215d8);
}
}   // namespace f4m_14268aab0

// @f4 0x14268ab10
namespace f4m_14268ab10 {
struct Object;

struct Member215d8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x215d8];
	Member215d8_Object k215d8;
};

extern char DAT_143068aa8[];
void FUN_142675f20(void*);
void FUN_142606a30(void*, void*, unsigned __int64);
void FUN_142676060(void*);

void FUN_14268ab10(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_142675f20(&apThis->k215d8);
	FUN_142606a30(&apThis->k215d8, DAT_143068aa8, auiArg1);
	FUN_142676060(&apThis->k215d8);
}
}   // namespace f4m_14268ab10

// @f4 0x14268ab80
namespace f4m_14268ab80 {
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

// bnet::Optional<IncludeFulfillmentsT, 1>: a value and whether it is present.
struct OptionalBool
{
    bool value;
    bool present;
    OptionalBool(const OptionalBool&);
    ~OptionalBool()
    {
        if (present)
            present = false;
    }
};

namespace bnet
{
namespace VCCS
{
namespace Catalog
{
// The original function is local to its source file; this namespace stands in for that file.
namespace CatalogItemFile
{
template <class Id>
Url BuildUrl(const char* itemExternalId, Id catalogId, OptionalBool includeFulfillments);

// src: PDB 1.10.155 0x14268ab80
template <>
Url BuildUrl<const char*&>(const char* itemExternalId, const char*& catalogId, OptionalBool includeFulfillments)
{
    Url url("/catalog/v4/catalog-item");
    if (includeFulfillments.present)
        FUN_1426848d0(&url, "include_fulfillments", includeFulfillments.value ? "true" : "false");
    FUN_1426848d0(&url, "catalog_item_external_id", itemExternalId);
    FUN_1426848d0(&url, "catalog_external_id", catalogId);
    return url;
}
}
}
}
}
}   // namespace f4m_14268ab80

// @f4 0x14268ac40
namespace f4m_14268ac40 {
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

// bnet::Optional<IncludeFulfillmentsT, 1>: a value and whether it is present.
struct OptionalBool
{
    bool value;
    bool present;
    OptionalBool(const OptionalBool&);
    ~OptionalBool()
    {
        if (present)
            present = false;
    }
};

namespace bnet
{
namespace VCCS
{
namespace Catalog
{
enum CatalogId : int;
}
}
}

void FUN_14268c4e0(Url* url, bnet::VCCS::Catalog::CatalogId catalogId);

namespace bnet
{
namespace VCCS
{
namespace Catalog
{
// The original function is local to its source file; this namespace stands in for that file.
namespace CatalogItemFile
{
template <class Id>
Url BuildUrl(const char* itemExternalId, Id catalogId, OptionalBool includeFulfillments);

// src: PDB 1.10.155 0x14268ac40
template <>
Url BuildUrl<CatalogId&>(const char* itemExternalId, CatalogId& catalogId, OptionalBool includeFulfillments)
{
    Url url("/catalog/v4/catalog-item");
    if (includeFulfillments.present)
        FUN_1426848d0(&url, "include_fulfillments", includeFulfillments.value ? "true" : "false");
    FUN_1426848d0(&url, "catalog_item_external_id", itemExternalId);
    FUN_14268c4e0(&url, catalogId);
    return url;
}
}
}
}
}
}   // namespace f4m_14268ac40

// @f4 0x14268acf0
namespace f4m_14268acf0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_14268ad60(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_14268acf0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_14268ad60);
}
}   // namespace f4m_14268acf0

// @f4 0x14268ad30
namespace f4m_14268ad30 {
extern void* DAT_1465a34c0;

void FUN_14268c030(void* apArg1);

void FUN_14268ad30(void* apArg1)
{
    if (apArg1 != 0)
    {
        FUN_14268c030(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_14268ad30

// @f4 0x14268ad60
namespace f4m_14268ad60 {
extern void* DAT_1465a34c0;

void FUN_14268c030(void* apArg1);

void FUN_14268ad60(void* apArg1)
{
    if (apArg1 != 0)
    {
        FUN_14268c030(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_14268ad60

// @f4 0x14268ad90
namespace f4m_14268ad90 {
extern void* (*DAT_1465a34b8)(int);

void FUN_14268bbf0(void*);

void FUN_14268ad90()
{
    void* result = DAT_1465a34b8(0x4bd8);
    if (result != 0) {
        FUN_14268bbf0(result);
    }
}
}   // namespace f4m_14268ad90

// @f4 0x14268adc0
namespace f4m_14268adc0 {
extern void (*DAT_1465a34c0)(void*);

struct Vec_14268adc0 {
    void* first;
    void* last;
    void* end;
    void Tidy()
    {
        if (first) {
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            end = 0;
        }
    }
};

struct Obj_14268adc0 {
    Vec_14268adc0 a;
    char pad[0x30];
    Vec_14268adc0 b;
};

void FUN_14268adc0(Obj_14268adc0* self)
{
    if (self) {
        self->b.Tidy();
        self->a.Tidy();
    }
}
}   // namespace f4m_14268adc0

// @f4 0x14268ae20
namespace f4m_14268ae20 {
extern void (*DAT_1465a34c0)(void*);

struct SubObj {
    uint64_t unk00;
    void FUN_142612120();
    ~SubObj() { FUN_142612120(); }
};

struct BaseObj {
    uint64_t unk00;
    void* data;
    void* unk10;
    void* unk18;
    ~BaseObj() {
        if (data) {
            DAT_1465a34c0(data);
            data = 0;
            unk10 = 0;
            unk18 = 0;
        }
    }
};

struct OwnedObj : BaseObj {
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    SubObj sub38;
    uint8_t unk40[0x250];
    uint8_t flag290;
    ~OwnedObj() {
        if (flag290) flag290 = 0;
    }
};

void FUN_14268ae20(OwnedObj* obj)
{
    if (obj) obj->~OwnedObj();
}
}   // namespace f4m_14268ae20

// @f4 0x14268aeb0
namespace f4m_14268aeb0 {
struct MovePair_14268aeb0 {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair_14268aeb0& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target_14268aeb0 {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair_14268aeb0 pair;

    void FUN_14268aeb0(MovePair_14268aeb0* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target_14268aeb0::FUN_14268aeb0(MovePair_14268aeb0* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace f4m_14268aeb0

// @f4 0x14268af00
namespace f4m_14268af00 {
namespace bnet {

class BaseTarget_14268af00 {};
class DerivedSource_14268af00 : public BaseTarget_14268af00 {};

template <class T>
class UniquePtr {
public:
    typedef void (*DeleterFn)(T*);
    UniquePtr(T* apPtr, DeleterFn apDeleter) : m_ptr(apPtr), m_deleter(apDeleter) {}
    UniquePtr(UniquePtr&& arOther) : m_ptr(arOther.m_ptr), m_deleter(arOther.m_deleter) { arOther.m_ptr = 0; }
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }
    T* Release() {
        T* p = m_ptr;
        m_ptr = 0;
        m_deleter = 0;
        return p;
    }

protected:
    template <class TargetT, class SourceT>
    static UniquePtr<TargetT> StaticCast(UniquePtr<SourceT>&& ptr, void (*newDeleter)(TargetT*));

public:
    T* m_ptr;
    DeleterFn m_deleter;
};

} // namespace bnet

// Moves ownership from a derived bnet::UniquePtr to a base bnet::UniquePtr with a new deleter.
bnet::UniquePtr<bnet::BaseTarget_14268af00> FUN_14268af00(
    bnet::UniquePtr<bnet::DerivedSource_14268af00>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14268af00*))
{
    bnet::UniquePtr<bnet::DerivedSource_14268af00> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14268af00>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14268af00>(static_cast<bnet::BaseTarget_14268af00*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14268af00

// @f4 0x14268af30
namespace f4m_14268af30 {
extern const char DAT_1425fbb30[];
void FUN_14268af00(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_14268af30(void* self, void* input, const void*, uintptr_t key)
{
    FUN_14268af00(self, input, DAT_1425fbb30, key, 0);
    return self;
}
}   // namespace f4m_14268af30

// @f4 0x14268af70
namespace f4m_14268af70 {
struct _Vec_14268af70 {
    void* first;
    void* last;
    void* end;
};

struct _Elem_14268af70 {
    _Vec_14268af70 a;
    uint8_t pad18[0x30];
    _Vec_14268af70 b;
    uint8_t pad_tail[0x138];
};

extern "C" {
extern void (* const DAT_1465a34c0)(void*);
}

static __forceinline void ClearVec_14268af70(_Vec_14268af70* v) {
    if (v->first) {
        DAT_1465a34c0(v->first);
        v->first = 0;
        v->last = 0;
        v->end = 0;
    }
}

static __forceinline void DestroyElem_14268af70(_Elem_14268af70* e) {
    if (e) {
        ClearVec_14268af70(&e->b);
        ClearVec_14268af70(&e->a);
    }
}

// Destroys vector pairs across [0x48] stride 0x198.
// src: reasoned name
void DestroyRange_14268af70(_Elem_14268af70* first, _Elem_14268af70* last) {
    for (; first != last; ++first) {
        DestroyElem_14268af70(first);
    }
}
}   // namespace f4m_14268af70
