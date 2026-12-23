// src/f4staging/f4blk_142630000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <string.h>

// @f4 0x14263f240
namespace f4m_14263f240 {
struct Inner_1426916c0 {
    char pad00[0x578];
    char member[1];  // 578
};
struct Object_1426916c0 {
    char pad00[0x22648];
    Inner_1426916c0* inner;  // 22648
};
void* FUN_14267f480(Object_1426916c0* object);

// The member at +0x578 of the inner object, or FUN_14267f480's answer when there is none.
void* FUN_14263f240(Object_1426916c0* object)
{
    Inner_1426916c0* inner = object->inner;
    if (inner) {
        return inner->member;
    }
    return FUN_14267f480(object);
}
}   // namespace f4m_14263f240

// @f4 0x14263f260
namespace f4m_14263f260 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* FUN_14263f260(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_14263f260

// @f4 0x14263f280
namespace f4m_14263f280 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* FUN_14263f280(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_14263f280

// @f4 0x14263f290
namespace f4m_14263f290 {
// Answers the block's secondary link.
void* FUN_14263f290(void** block)
{
    return block[1];
}
}   // namespace f4m_14263f290

// @f4 0x14263f2a0
namespace f4m_14263f2a0 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* FUN_14263f2a0(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_14263f2a0

// @f4 0x14263f2b0
namespace f4m_14263f2b0 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_14263f2b0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14263f2b0

// @f4 0x14263f2c0
namespace f4m_14263f2c0 {
struct Obj { char m_pad[1]; };
Obj* FUN_14263f2c0(Obj* self) { return (Obj*)((char*)self + 0x350); }
}   // namespace f4m_14263f2c0

// @f4 0x14263f2d0
namespace f4m_14263f2d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_14263f2d0(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_14263f2d0

// @f4 0x14263f2e0
namespace f4m_14263f2e0 {
void FUN_14260caf0(void* request);

// Resets the request slot embedded in the inner object and forwards it when no request is active.
void FUN_14263f2e0(void* self)
{
    char* inner = *(char**)((char*)self + 0x22648);
    if (*(void**)(inner + 0x570) == nullptr) {
        char* slot = inner + 0x568;
        *(void**)(slot + 8) = nullptr;
        *(bool*)(slot + 0x10) = false;
        return FUN_14260caf0(slot);
    }
}
}   // namespace f4m_14263f2e0

// @f4 0x14263f310
namespace f4m_14263f310 {
struct Obj {
    char m_pad_0x0[0x348];
    void* m_value;
};

void FUN_14263f310(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_14263f310

// @f4 0x14263f320
namespace f4m_14263f320 {
uint64_t FUN_14263e330(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t FUN_14263f320(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x22648);
    *reinterpret_cast<uint64_t*>(value1 + 0x348) = arg3;
    FUN_14263e330(arg2, arg1 + 0x22648, arg3, arg4, 0);
    return arg2;
}
}   // namespace f4m_14263f320

// @f4 0x14263f370
namespace f4m_14263f370 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_14263f370(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_14263f370

// @f4 0x14263f4d0
namespace f4m_14263f4d0 {
void FUN_14263f4d0(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_14263f4d0

// @f4 0x14263f4e0
namespace f4m_14263f4e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x350];
    unsigned char m350; // +0x350
};

void FUN_1425fc200(void*);

void FUN_14263f4e0(Object* apArg1)
{
    FUN_1425fc200(&apArg1->m350);
}
}   // namespace f4m_14263f4e0

// @f4 0x14263f4f0
namespace f4m_14263f4f0 {
// src: REASONED returns the last byte index, or the observed default for an empty range.
size_t LastByteIndexOr20(const unsigned char* const* fields) {
    const size_t size = fields[2] - fields[0];
    if (size) {
        return size - 1;
    }
    return 0x20;
}
}   // namespace f4m_14263f4f0

// @f4 0x14263f510
namespace f4m_14263f510 {
__int64 FUN_14263f510(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14263f510

// @f4 0x14263f520
namespace f4m_14263f520 {
// A block whose third pointer slot sits at offset 0x18.
struct OwnedBlockF {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

// Returns the block's pointer field at 0x18.
void* FUN_14263f520(OwnedBlockF* self)
{
    return self->unk18;
}
}   // namespace f4m_14263f520

// @f4 0x14263f530
namespace f4m_14263f530 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14263f530(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14263f530

// @f4 0x14263f580
namespace f4m_14263f580 {
struct OptionalCharPtr {
    const char* value;
    bool has;
    OptionalCharPtr();
    OptionalCharPtr(const OptionalCharPtr&);
    ~OptionalCharPtr() { if (has) has = false; }
};

// src: PC_PDB_2019 0x14260aed0
struct _FUN_14260aed0
{
    _FUN_14260aed0(unsigned, const void*, const void*, unsigned, const void*, bool);
    virtual ~_FUN_14260aed0();
};

// The first declared-only destructor gives the construction an unwind state.
struct UnwindBase_14263f580 { ~UnwindBase_14263f580(); };

namespace bnet {
// src: PC_PDB_2019 0x14263f580
struct UgcUpdateReleaseNoteRequest : UnwindBase_14263f580, _FUN_14260aed0
{
    unsigned char pad[0x215d0];
    struct Params {} params;
    UgcUpdateReleaseNoteRequest(const void* user, const void* global, const char* contentId,
                                const char* noteId, const char* note, OptionalCharPtr version,
                                const void* callback);
};
}

extern "C" void FUN_14267e800(void*);
extern "C" void FUN_14267e8f0(void*);
extern "C" void FUN_14267e8d0(void*, const char*);
extern "C" void FUN_14267eca0(void*, const void*, bool);
extern "C" void FUN_142675f20(void*);
extern "C" void FUN_142606a30(void*, const char*, const void*);
extern "C" unsigned FUN_14267feb0(const void*);
extern "C" void FUN_14262df80(void*, const char*, unsigned);
extern "C" void FUN_142676060(void*);
extern unsigned char DAT_143057368[];

bnet::UgcUpdateReleaseNoteRequest::UgcUpdateReleaseNoteRequest(
    const void* user, const void* global, const char* contentId,
    const char* noteId, const char* note, OptionalCharPtr version, const void* callback)
    : UnwindBase_14263f580(),
      _FUN_14260aed0(6, global, "/ugc-content/update-release-note", 2, callback, false)
{
    __nop();
    *(void**)this = DAT_143057368;
    FUN_14267e800(this);
    FUN_14267e8f0(this);
    FUN_14267e8d0(this, "application/json");
    FUN_14267eca0(this, user, true);
    void* params = &this->params;
    FUN_142675f20(params);
    FUN_142606a30(params, "content_id", contentId);
    FUN_14262df80(params, "note_id", FUN_14267feb0(noteId));
    FUN_142606a30(params, "note", note);
    if (version.has)
        FUN_142606a30(params, "version_name", version.value);
    FUN_142676060(params);
    __nop();
}
}   // namespace f4m_14263f580

// @f4 0x14263f6b0
namespace f4m_14263f6b0 {
extern "C" {
    extern void* DAT_143050228;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_14263f6b0 {
    ~Member_14263f6b0() {
        FUN_14260c2a0(this);
    }
};

struct Base_14263f6b0 {
    void* vftable;
    ~Base_14263f6b0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14263f6b0 : public Base_14263f6b0 {
    char unk08[0x215d0];
    Member_14263f6b0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14263f6b0();
};

// src: PDB 1.10.155
HttpRequest_14263f6b0::~HttpRequest_14263f6b0() {
    vftable = &DAT_143050228;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14263f6b0

// @f4 0x14263f710
namespace f4m_14263f710 {
extern "C" {
    extern void* DAT_143050228;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_14263f710 {
    ~Member_14263f710() {
        FUN_14260c2a0(this);
    }
};

struct Base_14263f710 {
    void* vftable;
    ~Base_14263f710() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14263f710 : public Base_14263f710 {
    char unk08[0x215d0];
    Member_14263f710 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14263f710() {
        vftable = &DAT_143050228;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14263f710(HttpRequest_14263f710* p, unsigned int flags) {
    p->~HttpRequest_14263f710();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_14263f710

// @f4 0x14263f790
namespace f4m_14263f790 {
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
void* FUN_14263f790(Owner* owner, void* output, Input* input, void* extra)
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
}   // namespace f4m_14263f790

// @f4 0x14263f840
namespace f4m_14263f840 {
extern unsigned char DAT_1430501f8[];
extern unsigned char DAT_143052db8[];
extern unsigned char DAT_1430573d8[];
extern unsigned char DAT_1430573f0[];
extern unsigned char DAT_143057498[];
void FUN_142606a30(__int64, __int64, __int64);
void FUN_14260aed0(__int64, int, __int64, __int64, int, __int64, unsigned char);
void FUN_14262df80(__int64, __int64, int);
void FUN_142675f20(__int64);
void FUN_142676060(__int64);
void FUN_14267e800(__int64);
void FUN_14267e8d0(__int64, __int64);
void FUN_14267e8f0(__int64);
void FUN_14267eca0(__int64, __int64, unsigned char);
int FUN_14267feb0(__int64);

struct M0_14263f840_FUN_14260bd40 { __int64 d[1]; M0_14263f840_FUN_14260bd40(int p0, __int64 p1, __int64 p2, int p3, __int64 p4, unsigned char p5) { FUN_14260aed0((__int64)this, p0, p1, p2, p3, p4, p5); } ~M0_14263f840_FUN_14260bd40(); };
struct C_14263f840 {
    M0_14263f840_FUN_14260bd40 m0;
    C_14263f840(__int64 value, __int64 arg2, __int64 value2, __int64 value3, __int64 arg5);
};
C_14263f840::C_14263f840(__int64 value, __int64 arg2, __int64 value2, __int64 value3, __int64 arg5)
    : m0(6, arg2, (__int64)DAT_1430573f0, 3, arg5, 0)
{
    __int64 self = (__int64)this;
    *(__int64*)self = (__int64)DAT_143057498;
    FUN_14267e800(self);
    FUN_14267e8f0(self);
    FUN_14267e8d0(self, (__int64)DAT_1430501f8);
    FUN_14267eca0(self, value, 1);
    FUN_142675f20(self + 136664);
    FUN_142606a30(self + 136664, (__int64)DAT_143052db8, value2);
    FUN_14262df80(self + 136664, (__int64)DAT_1430573d8, (unsigned int)FUN_14267feb0(value3));
    FUN_142676060(self + 136664);
}
}   // namespace f4m_14263f840

// @f4 0x14263f930
namespace f4m_14263f930 {
extern "C" {
    extern void* DAT_143050228;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_14263f930 {
    ~Member_14263f930() {
        FUN_14260c2a0(this);
    }
};

struct Base_14263f930 {
    void* vftable;
    ~Base_14263f930() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14263f930 : public Base_14263f930 {
    char unk08[0x215d0];
    Member_14263f930 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14263f930();
};

// src: PDB 1.10.155
HttpRequest_14263f930::~HttpRequest_14263f930() {
    vftable = &DAT_143050228;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14263f930

// @f4 0x14263f990
namespace f4m_14263f990 {
void FreeDefaultAlignedAllocation(void* a_ptr);

namespace bnet_std { struct void_t {}; }

namespace bnet
{
	class HttpResponseInfo;

	struct RequestBuffers
	{
		~RequestBuffers() { FUN_14260c2a0(); }
		void FUN_14260c2a0();
		uint8_t unk00[0x1070];
	};

	class __declspec(novtable) HttpRequestBase
	{
	public:
		virtual ~HttpRequestBase() { FUN_14260c030(); }
		void FUN_14260c030();
		uint8_t unk08[0x215D0];
	};

	template <class R, class A> class Callback
	{
	public:
		~Callback()
		{
			if (release)
				release(context);
			context = 0;
		}
		void* context;
		void (*release)(void*);
	};

	template <class C> class HttpRequest : public HttpRequestBase
	{
	public:
		virtual ~HttpRequest() {}
		static void operator delete(void* a_ptr) { FreeDefaultAlignedAllocation(a_ptr); }

		RequestBuffers buffers;  // 215D8
		C callback;              // 22648
	};

	template class HttpRequest<Callback<bnet_std::void_t, HttpResponseInfo> >;
}
}   // namespace f4m_14263f990

// @f4 0x14263fa10
namespace f4m_14263fa10 {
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
void* FUN_14263fa10(Owner* owner, void* output, Input* input, void* extra)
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
}   // namespace f4m_14263fa10

// @f4 0x14263fc50
namespace f4m_14263fc50 {
extern "C" {
    extern void* DAT_143050228;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_14263fc50 {
    ~Member_14263fc50() {
        FUN_14260c2a0(this);
    }
};

struct Base_14263fc50 {
    void* vftable;
    ~Base_14263fc50() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14263fc50 : public Base_14263fc50 {
    char unk08[0x215d0];
    Member_14263fc50 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14263fc50();
};

// src: PDB 1.10.155
HttpRequest_14263fc50::~HttpRequest_14263fc50() {
    vftable = &DAT_143050228;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14263fc50

// @f4 0x14263fcb0
namespace f4m_14263fcb0 {
extern "C" {
    extern void* DAT_143050228;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_14263fcb0 {
    ~Member_14263fcb0() {
        FUN_14260c2a0(this);
    }
};

struct Base_14263fcb0 {
    void* vftable;
    ~Base_14263fcb0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14263fcb0 : public Base_14263fcb0 {
    char unk08[0x215d0];
    Member_14263fcb0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14263fcb0() {
        vftable = &DAT_143050228;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14263fcb0(HttpRequest_14263fcb0* p, unsigned int flags) {
    p->~HttpRequest_14263fcb0();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_14263fcb0

// @f4 0x14263fd30
namespace f4m_14263fd30 {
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
void* FUN_14263fd30(Owner* owner, void* output, Input* input, void* extra)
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
}   // namespace f4m_14263fd30

// @f4 0x14263fdf0
namespace f4m_14263fdf0 {
struct sha256_state {
    unsigned long long length;
    unsigned int state[8];
    unsigned int curlen;
};

extern void FUN_1426b57b0(const char*, const char*, int);

void __fastcall fn_14263fdf0(sha256_state* md) {
    if (!md) {
        FUN_1426b57b0("md != NULL", "src\\hashes\\sha2\\sha256.c", 0xd0);
    }
    md->curlen = 0;
    md->length = 0;
    md->state[0] = 0x6a09e667u;
    md->state[1] = 0xbb67ae85u;
    md->state[2] = 0x3c6ef372u;
    md->state[3] = 0xa54ff53au;
    md->state[4] = 0x510e527fu;
    md->state[5] = 0x9b05688cu;
    md->state[6] = 0x1f83d9abu;
    md->state[7] = 0x5be0cd19u;
}
}   // namespace f4m_14263fdf0

// @f4 0x14263fe60
namespace f4m_14263fe60 {
// src: reasoned  (libtomcrypt sha256_process)
struct sha256_state {
    unsigned __int64 length;
    unsigned int state[8];
    unsigned int curlen;
    unsigned char buf[64];
};
union hash_state {
    sha256_state sha256;
    unsigned char pad[0x110];
};
void FUN_1426b57b0(const char* expr, const char* file, int line);
int FUN_1426402c0(hash_state* md, const unsigned char* buf);

int FUN_14263fe60(hash_state* md, const unsigned char* in, unsigned long inlen)
{
    int err;
    if (md == 0)
        FUN_1426b57b0("md != NULL", "src" "\x5c" "hashes" "\x5c" "sha2" "\x5c" "sha256.c", 0xe6);
    if (in == 0)
        FUN_1426b57b0("in != NULL", "src" "\x5c" "hashes" "\x5c" "sha2" "\x5c" "sha256.c", 0xe6);
    if (md->sha256.curlen > sizeof(md->sha256.buf))
        return 16;
    if ((md->sha256.length + inlen) < md->sha256.length)
        return 25;
    while (inlen > 0) {
        if (md->sha256.curlen == 0 && inlen >= 64) {
            if ((err = FUN_1426402c0(md, in)) != 0)
                return err;
            md->sha256.length += 64 * 8;
            in += 64;
            inlen -= 64;
        } else {
            unsigned long n = 64 - md->sha256.curlen;
            if (inlen < n)
                n = inlen;
            memcpy(md->sha256.buf + md->sha256.curlen, in, n);
            md->sha256.curlen += n;
            in += n;
            inlen -= n;
            if (md->sha256.curlen == 64) {
                if ((err = FUN_1426402c0(md, md->sha256.buf)) != 0)
                    return err;
                md->sha256.length += 64 * 8;
                md->sha256.curlen = 0;
            }
        }
    }
    return 0;
}
}   // namespace f4m_14263fe60

// @f4 0x14263ff90
#pragma push_macro("LTC_ARGCHK")
#pragma push_macro("STORE32H")
#pragma push_macro("STORE64H")
namespace f4m_14263ff90 {
// LibTomCrypt SHA-256 finalisation.
// src: strings in the executable ("src\hashes\sha2\sha256.c", "md != NULL", "out != NULL").

struct sha256_state
{
    unsigned __int64 length;     // 00 total message length in bits
    unsigned int state[8];       // 08
    unsigned int curlen;         // 28 bytes currently in buf
    unsigned char buf[64];       // 2C
};

union hash_state
{
    sha256_state sha256;
};

void FUN_1426b57b0(const char* expression, const char* file, int line);  // crypt_argchk
int FUN_1426402c0(hash_state* md, unsigned char* block);                // sha256_compress

enum
{
    CRYPT_OK = 0,
    CRYPT_INVALID_ARG = 16
};

// The original passes __LINE__ of sha256.c; the line numbers are written out here.
#define LTC_ARGCHK(x, line) if (!(x)) { FUN_1426b57b0(#x, "src\\hashes\\sha2\\sha256.c", line); }

#define STORE32H(x, y) { (y)[0] = (unsigned char)(((x) >> 24) & 255); (y)[1] = (unsigned char)(((x) >> 16) & 255); (y)[2] = (unsigned char)(((x) >> 8) & 255); (y)[3] = (unsigned char)((x) & 255); }

#define STORE64H(x, y) { (y)[0] = (unsigned char)(((x) >> 56) & 255); (y)[1] = (unsigned char)(((x) >> 48) & 255); (y)[2] = (unsigned char)(((x) >> 40) & 255); (y)[3] = (unsigned char)(((x) >> 32) & 255); (y)[4] = (unsigned char)(((x) >> 24) & 255); (y)[5] = (unsigned char)(((x) >> 16) & 255); (y)[6] = (unsigned char)(((x) >> 8) & 255); (y)[7] = (unsigned char)((x) & 255); }

// Pads the message, compresses the last block and writes the 32-byte digest to out.
int sha256_done(hash_state* md, unsigned char* out)
{
    int i;

    LTC_ARGCHK(md != NULL, 242);
    LTC_ARGCHK(out != NULL, 243);

    if (md->sha256.curlen >= sizeof(md->sha256.buf)) {
        return CRYPT_INVALID_ARG;
    }

    // increase the length of the message
    md->sha256.length += md->sha256.curlen * 8;

    // append the '1' bit
    md->sha256.buf[md->sha256.curlen++] = (unsigned char)0x80;

    // if the length is above 56 bytes, pad with zeros and compress first
    if (md->sha256.curlen > 56) {
        while (md->sha256.curlen < 64) {
            md->sha256.buf[md->sha256.curlen++] = (unsigned char)0;
        }
        FUN_1426402c0(md, md->sha256.buf);
        md->sha256.curlen = 0;
    }

    // pad up to 56 bytes of zeros
    while (md->sha256.curlen < 56) {
        md->sha256.buf[md->sha256.curlen++] = (unsigned char)0;
    }

    // store length
    STORE64H(md->sha256.length, md->sha256.buf + 56);
    FUN_1426402c0(md, md->sha256.buf);

    // copy output
    for (i = 0; i < 8; i++) {
        STORE32H(md->sha256.state[i], out + (4 * i));
    }
    return CRYPT_OK;
}
}   // namespace f4m_14263ff90
#pragma pop_macro("LTC_ARGCHK")
#pragma pop_macro("STORE32H")
#pragma pop_macro("STORE64H")
