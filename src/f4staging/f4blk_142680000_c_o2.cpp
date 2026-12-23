// src/f4staging/f4blk_142680000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <vector>
#include <cstdint>

// @f4 0x14268c030
namespace f4m_14268c030 {
typedef void (*FreeFn)(void*);
extern FreeFn DAT_1465a34c0;

extern "C" void FUN_1426220c0(void*);
extern "C" void FUN_142622290(void*);
extern "C" void FUN_14268bde0(void*);

struct Target {
    ~Target();
};

// A three-word array: a live allocation followed by its end and capacity words.
struct Trio {
    void* p;
    void* q;
    void* r;
    ~Trio()
    {
        if (p) {
            DAT_1465a34c0(p);
            p = 0;
            q = 0;
            r = 0;
        }
    }
};

struct Array268 {
    ~Array268() { FUN_142622290(this); }
};
struct Array3BF0 {
    ~Array3BF0() { FUN_14268bde0(this); }
};
struct Array3EA8 {
    ~Array3EA8() { FUN_1426220c0(this); }
};
struct Member43C0 {
    ~Member43C0() { reinterpret_cast<Target*>(this)->~Target(); }
};

// The member order fixes the reverse destruction order.
struct FUN_14268c030 {
    char pad0[8];
    Trio a8;
    char pad1[0x58];
    Trio a78;
    char pad2[0x40];
    Trio ad0;
    char pad3[0x138];
    Trio a220;
    char pad4[0x30];
    Array268 a268;
    char pad5[0x389f];
    Trio a3b08;
    char pad6[0xd0];
    Array3BF0 a3bf0;
    char pad7[0x2b7];
    Array3EA8 a3ea8;
    char pad8[0x517];
    Member43C0 a43c0;

    ~FUN_14268c030();
};

FUN_14268c030::~FUN_14268c030() {}
}   // namespace f4m_14268c030

// @f4 0x14268c140
namespace f4m_14268c140 {
extern "C" void FUN_142612120(void*) throw(...);
extern "C" void (*DAT_1465a34c0)(void*);

struct Buf14268c140 {
    void* begin;
    void* end;
    void* cap;

    ~Buf14268c140() {
        if (begin) {
            DAT_1465a34c0(begin);
            begin = 0;
            end = 0;
            cap = 0;
        }
    }
};

struct Sub14268c140 {
    ~Sub14268c140() {
        FUN_142612120(this);
    }
};

struct S14268c140 {
    uint64_t pad0;
    Buf14268c140 buf;
    uint8_t pad20[0x18];
    Sub14268c140 sub;
    uint8_t pad39[0x257];
    uint8_t flag;

    ~S14268c140();
};

S14268c140::~S14268c140() {
    if (flag) {
        flag = 0;
    }
}
}   // namespace f4m_14268c140

// @f4 0x14268c1e0
namespace f4m_14268c1e0 {
extern "C" {
    extern void* DAT_143068ff8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_14268c1e0 {
    ~Member_14268c1e0() {
        FUN_14260c2a0(this);
    }
};

struct Base_14268c1e0 {
    void* vftable;
    ~Base_14268c1e0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14268c1e0 : public Base_14268c1e0 {
    char unk08[0x215d0];
    Member_14268c1e0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14268c1e0() {
        vftable = &DAT_143068ff8;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14268c1e0(HttpRequest_14268c1e0* p, unsigned int flags) {
    p->~HttpRequest_14268c1e0();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_14268c1e0

// @f4 0x14268c260
namespace f4m_14268c260 {
void FreeDefaultAlignedAllocation(void* block);

extern void (*DAT_1465a34c0)(void* block); // frees vector storage

// A vector's three pointers.
struct Vector_14268c260
{
    void Free()
    {
        if (first)
        {
            DAT_1465a34c0(first);
            first = NULL;
            last = NULL;
            end = NULL;
        }
    }

    void* first; // 0x00
    void* last;  // 0x08
    void* end;   // 0x10
};

struct Object_14268c260
{
    Object_14268c260* FUN_14268c260(uint32_t flags);

    Vector_14268c260 first;  // 0x00
    uint8_t          unk18[0x30];
    Vector_14268c260 second; // 0x48
};

// Deleting destructor: frees both vectors, then the object when bit 0 is set.
Object_14268c260* Object_14268c260::FUN_14268c260(uint32_t flags)
{
    second.Free();
    first.Free();
    if (flags & 1)
    {
        FreeDefaultAlignedAllocation(this);
    }
    return this;
}
}   // namespace f4m_14268c260

// @f4 0x14268c2d0
namespace f4m_14268c2d0 {
extern "C" {
    extern void* DAT_143068ff8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_14268c2d0 {
    ~Member_14268c2d0() {
        FUN_14260c2a0(this);
    }
};

struct Base_14268c2d0 {
    void* vftable;
    ~Base_14268c2d0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14268c2d0 : public Base_14268c2d0 {
    char unk08[0x215d0];
    Member_14268c2d0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14268c2d0() {
        vftable = &DAT_143068ff8;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14268c2d0(HttpRequest_14268c2d0* p, unsigned int flags) {
    p->~HttpRequest_14268c2d0();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_14268c2d0

// @f4 0x14268c350
namespace f4m_14268c350 {
void FUN_14268c030(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14268c350(void* apArg1, int apArg2)
{
    FUN_14268c030(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14268c350

// @f4 0x14268c820
namespace f4m_14268c820 {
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
enum ItemId : int;
}
}
}

void FUN_14268c590(Url* url, bnet::VCCS::Catalog::ItemId itemId);

namespace bnet
{
namespace VCCS
{
namespace Catalog
{
// The original function is local to its source file; this namespace stands in for that file.
namespace CatalogItemFile
{
// src: PDB 1.10.155 0x14268c820
Url BuildUrl(ItemId itemId, OptionalBool includeFulfillments)
{
    Url url("/catalog/v4/catalog-item");
    if (includeFulfillments.present)
        FUN_1426848d0(&url, "include_fulfillments", includeFulfillments.value ? "true" : "false");
    FUN_14268c590(&url, itemId);
    return url;
}
}
}
}
}
}   // namespace f4m_14268c820

// @f4 0x14268c8c0
namespace f4m_14268c8c0 {
extern "C" void* DAT_1465a34c0;

struct Cls_14268c8c0 {
    uint8_t unk00[0x18];
    uint64_t count;
    uint8_t unk20[0x48];
    void* ptr68;
    void* ptr70;
    void* ptr78;
};

extern "C" void FUN_14268c8c0(Cls_14268c8c0* self)
{
    uint64_t i = 0;
    if (self->count > 0) {
        uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 0x68;
        do {
            void* p = *reinterpret_cast<void**>(rbx);
            if (p != nullptr) {
                reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(p);
                *reinterpret_cast<void**>(rbx) = nullptr;
                *reinterpret_cast<void**>(rbx + 8) = nullptr;
                *reinterpret_cast<void**>(rbx + 0x10) = nullptr;
            }
            void* q = *reinterpret_cast<void**>(rbx - 0x48);
            if (q != nullptr) {
                reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(q);
                *reinterpret_cast<void**>(rbx - 0x48) = nullptr;
                *reinterpret_cast<void**>(rbx - 0x40) = nullptr;
                *reinterpret_cast<void**>(rbx - 0x38) = nullptr;
            }
            ++i;
            rbx += 0x198;
        } while (i < self->count);
    }
}
}   // namespace f4m_14268c8c0

// @f4 0x14268c940
namespace f4m_14268c940 {
void FUN_142612120(void* obj);

extern "C" {
    extern void (*DAT_1465a34c0)(void*);
}

struct Element {
    uint64_t unk00;
    void* m_ptr08;
    void* m_ptr10;
    void* m_ptr18;
    uint64_t unk20, unk28, unk30;
    uint64_t m_arg38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8, unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8, unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278, unk280, unk288;
    uint8_t m_flag290;
    uint8_t unk291;
    uint16_t unk292;
    uint32_t unk294;
};

struct Owner {
    uint64_t unk00, unk08, unk10;
    size_t m_count;
    Element m_elems[1];
};

struct ElementGuard {
    Element* e;
    ~ElementGuard() { e = 0; }
};

void FUN_14268c940(Owner* owner)
{
    for (size_t i = 0; i < owner->m_count; ++i) {
        Element* e = &owner->m_elems[i];
        {
            ElementGuard guard;
            guard.e = e;
            if (e->m_flag290) e->m_flag290 = 0;
            FUN_142612120(&guard.e->m_arg38);
        }
        void* p = e->m_ptr08;
        if (p) {
            DAT_1465a34c0(p);
            e->m_ptr08 = 0;
            e->m_ptr10 = 0;
            e->m_ptr18 = 0;
        }
    }
}
}   // namespace f4m_14268c940

// @f4 0x14268ca10
namespace f4m_14268ca10 {
extern void* FUN_14267f480(void* a1);

class DataContainer {
public:
    void* FUN_14268ca10();
};

void* DataContainer::FUN_14268ca10()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return FUN_14267f480(this);
}
}   // namespace f4m_14268ca10

// @f4 0x14268ca30
namespace f4m_14268ca30 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* FUN_14268ca30(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_14268ca30

// @f4 0x14268ca50
namespace f4m_14268ca50 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* FUN_14268ca50(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_14268ca50

// @f4 0x14268ca60
namespace f4m_14268ca60 {
// Returns its argument unchanged.
void* FUN_14268ca60(void* object)
{
    return object;
}
}   // namespace f4m_14268ca60

// @f4 0x14268ca70
namespace f4m_14268ca70 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* FUN_14268ca70(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_14268ca70

// @f4 0x14268ca80
namespace f4m_14268ca80 {
// Returns its argument unchanged.
void* FUN_14268ca80(void* object)
{
    return object;
}
}   // namespace f4m_14268ca80

// @f4 0x14268ca90
namespace f4m_14268ca90 {
// Returns its argument unchanged.
void* FUN_14268ca90(void* object)
{
    return object;
}
}   // namespace f4m_14268ca90

// @f4 0x14268caa0
namespace f4m_14268caa0 {
// Returns its argument unchanged.
void* FUN_14268caa0(void* object)
{
    return object;
}
}   // namespace f4m_14268caa0

// @f4 0x14268cab0
namespace f4m_14268cab0 {
// Returns its argument unchanged.
void* FUN_14268cab0(void* object)
{
    return object;
}
}   // namespace f4m_14268cab0

// @f4 0x14268cac0
namespace f4m_14268cac0 {
// Returns its argument unchanged.
void* FUN_14268cac0(void* object)
{
    return object;
}
}   // namespace f4m_14268cac0

// @f4 0x14268cad0
namespace f4m_14268cad0 {
// Returns its argument unchanged.
void* FUN_14268cad0(void* object)
{
    return object;
}
}   // namespace f4m_14268cad0

// @f4 0x14268cae0
namespace f4m_14268cae0 {
// Returns its argument unchanged.
void* FUN_14268cae0(void* object)
{
    return object;
}
}   // namespace f4m_14268cae0

// @f4 0x14268caf0
namespace f4m_14268caf0 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_14268caf0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14268caf0

// @f4 0x14268cb00
namespace f4m_14268cb00 {
struct UnkObject {
    uint8_t unk00;
    uint8_t unk01;
};

unsigned int FUN_14268cb00(UnkObject* self) {
    return self->unk01;
}
}   // namespace f4m_14268cb00

// @f4 0x14268cb10
namespace f4m_14268cb10 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

unsigned int FUN_14268cb10(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14268cb10

// @f4 0x14268cb20
namespace f4m_14268cb20 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_14268cb20(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_14268cb20

// @f4 0x14268cb30
namespace f4m_14268cb30 {
class TESForm {
public:
    bool FUN_14268cb30();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_14268cb30()
{
    return vtable != unk08;
}
}   // namespace f4m_14268cb30

// @f4 0x14268cb40
namespace f4m_14268cb40 {
// A byte buffer with a read position: rewind and empty it.  src: read from the code (std::vector at +0; a sibling
// copy calls std::_Container_base0::_Orphan_all, which vector::clear calls)
struct ByteStream {
    std::vector<char> buffer;
    uint64_t pos;
    bool failed;
};

void FUN_14268cb40(ByteStream* s)
{
    s->pos = 0;
    s->failed = false;
    s->buffer.clear();
}
}   // namespace f4m_14268cb40

// @f4 0x14268cb60
namespace f4m_14268cb60 {
void FUN_14260caf0(void* apArg1);

void FUN_14268cb60(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    FUN_14260caf0(apArg1);
}
}   // namespace f4m_14268cb60

// @f4 0x14268cb90
namespace f4m_14268cb90 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void FUN_14268cb90(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace f4m_14268cb90

// @f4 0x14268cba0
namespace f4m_14268cba0 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void FUN_14268af30(void* target, Nested** field, void* value, void* context, int flags);

void* FUN_14268cba0(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    FUN_14268af30(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace f4m_14268cba0

// @f4 0x14268cbe0
namespace f4m_14268cbe0 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_14268cbe0(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_14268cbe0

// @f4 0x14268cd40
namespace f4m_14268cd40 {
void FUN_14268cd40(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_14268cd40

// @f4 0x14268cd50
namespace f4m_14268cd50 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_1425fc200(void*);

void FUN_14268cd50(Object* apArg1)
{
    FUN_1425fc200(&apArg1->m30);
}
}   // namespace f4m_14268cd50

// @f4 0x14268cd60
namespace f4m_14268cd60 {
struct Obj {
    char m_pad[1];
};
void* FUN_14268cd60(Obj* self, __int64 i) { return (char*)self + 0x20 + i * 0x198; }
}   // namespace f4m_14268cd60

// @f4 0x14268cd70
namespace f4m_14268cd70 {
struct Obj {
    char m_pad[1];
};
void* FUN_14268cd70(Obj* self, __int64 i) { return (char*)self + 0x20 + i * 0x298; }
}   // namespace f4m_14268cd70

// @f4 0x14268cd80
namespace f4m_14268cd80 {
struct _Vec_14268cd80 {
    void* first;
    void* last;
    void* end;
};

struct _Elem_14268cd80 {
    _Vec_14268cd80 a;
    uint8_t pad18[0x30];
    _Vec_14268cd80 b;
    uint8_t pad_tail[0x138];
};

extern "C" {
extern void (* const DAT_1465a34c0)(void*);
}

static __forceinline void ClearVec_14268cd80(_Vec_14268cd80* v) {
    if (v->first) {
        DAT_1465a34c0(v->first);
        v->first = 0;
        v->last = 0;
        v->end = 0;
    }
}

static __forceinline void DestroyElem_14268cd80(_Elem_14268cd80* e) {
    if (e) {
        ClearVec_14268cd80(&e->b);
        ClearVec_14268cd80(&e->a);
    }
}

// Destroys vector pairs across [0x48] stride 0x198.
// src: reasoned name
void DestroyRange_14268cd80(void* unused, _Elem_14268cd80* first, _Elem_14268cd80* last) {
    for (; first != last; ++first) {
        DestroyElem_14268cd80(first);
    }
}
}   // namespace f4m_14268cd80

// @f4 0x14268ce10
namespace f4m_14268ce10 {
extern void (*DAT_1465a34c0)(void* a_handle);
void FUN_142612120(void* a_object);

struct Handle_14268ce10
{
	void* m_handle;
	unsigned long long unk08;
	unsigned long long unk10;

	~Handle_14268ce10()
	{
		if (m_handle) {
			DAT_1465a34c0(m_handle);
			m_handle = 0;
			unk08 = 0;
			unk10 = 0;
		}
	}
};

struct Inner_14268ce10
{
	~Inner_14268ce10() { FUN_142612120(this); }

	unsigned long long unk00;
	unsigned long long unk08;
	unsigned long long unk10;
	unsigned long long unk18;
	unsigned long long unk20;
	unsigned long long unk28;
	unsigned long long unk30;
	unsigned long long unk38;
	unsigned long long unk40;
	unsigned long long unk48;
	unsigned long long unk50;
	unsigned long long unk58;
	unsigned long long unk60;
	unsigned long long unk68;
	unsigned long long unk70;
	unsigned long long unk78;
	unsigned long long unk80;
	unsigned long long unk88;
	unsigned long long unk90;
	unsigned long long unk98;
	unsigned long long unkA0;
	unsigned long long unkA8;
	unsigned long long unkB0;
	unsigned long long unkB8;
	unsigned long long unkC0;
	unsigned long long unkC8;
	unsigned long long unkD0;
	unsigned long long unkD8;
	unsigned long long unkE0;
	unsigned long long unkE8;
	unsigned long long unkF0;
	unsigned long long unkF8;
	unsigned long long unk100;
	unsigned long long unk108;
	unsigned long long unk110;
	unsigned long long unk118;
	unsigned long long unk120;
	unsigned long long unk128;
	unsigned long long unk130;
	unsigned long long unk138;
	unsigned long long unk140;
	unsigned long long unk148;
	unsigned long long unk150;
	unsigned long long unk158;
	unsigned long long unk160;
	unsigned long long unk168;
	unsigned long long unk170;
	unsigned long long unk178;
	unsigned long long unk180;
	unsigned long long unk188;
	unsigned long long unk190;
	unsigned long long unk198;
	unsigned long long unk1A0;
	unsigned long long unk1A8;
	unsigned long long unk1B0;
	unsigned long long unk1B8;
	unsigned long long unk1C0;
	unsigned long long unk1C8;
	unsigned long long unk1D0;
	unsigned long long unk1D8;
	unsigned long long unk1E0;
	unsigned long long unk1E8;
	unsigned long long unk1F0;
	unsigned long long unk1F8;
	unsigned long long unk200;
	unsigned long long unk208;
	unsigned long long unk210;
	unsigned long long unk218;
	unsigned long long unk220;
	unsigned long long unk228;
	unsigned long long unk230;
	unsigned long long unk238;
	unsigned long long unk240;
	unsigned long long unk248;
};

struct Item_14268ce10
{
	unsigned long long unk00;
	Handle_14268ce10 unk08;
	unsigned long long unk20;
	unsigned long long unk28;
	unsigned long long unk30;
	Inner_14268ce10 unk38;
	unsigned long long unk288;
	unsigned char unk290;
	unsigned char unk291;
	unsigned char unk292;
	unsigned char unk293;
	unsigned char unk294;
	unsigned char unk295;
	unsigned char unk296;
	unsigned char unk297;

	~Item_14268ce10()
	{
		if (unk290)
			unk290 = 0;
	}
};

struct Allocator_14268ce10
{
};

void FUN_14268ce10(Allocator_14268ce10* a_alloc, Item_14268ce10* first, Item_14268ce10* last)
{
	for (Item_14268ce10* current = first; current != last; ++current) {
		if (current)
			current->~Item_14268ce10();
	}
}
}   // namespace f4m_14268ce10

// @f4 0x14268cec0
namespace f4m_14268cec0 {
extern void (*DAT_1465a34c0)(void* apMemory);
void FUN_14268cd80(void* apThis, void* apFirst, void* apLast);

void FUN_14268cec0(void** apThis)
{
	if (apThis[0])
	{
		FUN_14268cd80(apThis, apThis[0], apThis[1]);
		DAT_1465a34c0(apThis[0]);
		apThis[0] = 0;
		apThis[1] = 0;
		apThis[2] = 0;
	}
}
}   // namespace f4m_14268cec0

// @f4 0x14268cf00
namespace f4m_14268cf00 {
extern void (*DAT_1465a34c0)(void* apMemory);
void FUN_14268ce10(void* apThis, void* apFirst, void* apLast);

void FUN_14268cf00(void** apThis)
{
	if (apThis[0])
	{
		FUN_14268ce10(apThis, apThis[0], apThis[1]);
		DAT_1465a34c0(apThis[0]);
		apThis[0] = 0;
		apThis[1] = 0;
		apThis[2] = 0;
	}
}
}   // namespace f4m_14268cf00

// @f4 0x14268cf40
namespace f4m_14268cf40 {
struct Vector_14268cf40 {
    void* first;
    void* last;
    void* end;
    void* extra;
};
void FUN_14268c8c0(Vector_14268cf40* vector, void* first, void* last);
void FUN_14268cd80(Vector_14268cf40* vector, void* first, void* last);

// Clears the container: FUN_14268c8c0 when empty, else FUN_14268cd80 and a reset end; +0x18 is cleared.
void FUN_14268cf40(Vector_14268cf40* vector)
{
    void* first = vector->first;
    void* last = vector->last;
    if (first == last) {
        FUN_14268c8c0(vector, first, last);
        vector->extra = 0;
        return;
    }
    FUN_14268cd80(vector, first, last);
    vector->extra = 0;
    vector->last = vector->first;
}
}   // namespace f4m_14268cf40

// @f4 0x14268cf90
namespace f4m_14268cf90 {
struct Vector_14268cf90 {
    void* first;
    void* last;
    void* end;
    void* extra;
};
void FUN_14268c940(Vector_14268cf90* vector, void* first, void* last);
void FUN_14268ce10(Vector_14268cf90* vector, void* first, void* last);

// Clears the container: FUN_14268c940 when empty, else FUN_14268ce10 and a reset end; +0x18 is cleared.
void FUN_14268cf90(Vector_14268cf90* vector)
{
    void* first = vector->first;
    void* last = vector->last;
    if (first == last) {
        FUN_14268c940(vector, first, last);
        vector->extra = 0;
        return;
    }
    FUN_14268ce10(vector, first, last);
    vector->extra = 0;
    vector->last = vector->first;
}
}   // namespace f4m_14268cf90

// @f4 0x14268cfe0
namespace f4m_14268cfe0 {
extern "C" {
    void FUN_14268cd80(void* param1, void* param2, void* param3);
}

struct TargetObject {
    void* unk_field_0;
    void* unk_field_1;
};

void FUN_14268cfe0(TargetObject* self, void* unk_arg1) {
    void* arg_r8 = self->unk_field_1;
    void* arg_rdx = self->unk_field_0;
    
    FUN_14268cd80(self, arg_rdx, arg_r8);
    
    self->unk_field_0 = self->unk_field_0; 
    
    
    
    
    self->unk_field_1 = self->unk_field_0;
}
}   // namespace f4m_14268cfe0
