// src/f4staging/f4blk_142640000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <atomic>
#include <memory>
#include <new>
#include <stdint.h>

// @f4 0x14264f020
namespace f4m_14264f020 {
typedef void (*Callback)(uint8_t*, uint64_t, uint8_t*, uint64_t, uint8_t*);

struct Object
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint8_t unknown010;
    uint8_t unknown011;
    uint8_t unknown012[6];
    uint64_t unknown018;
    uint8_t unknown020;
    uint8_t unknown021[0x427];
    uint8_t* base448;
    Callback callback450;
    int32_t index458;
};

void FUN_14264f020(Object* object)
{
    object->callback450(
        object->base448 + object->index458,
        object->unknown008,
        &object->unknown011,
        object->unknown018,
        &object->unknown020);
}
}   // namespace f4m_14264f020

// @f4 0x14264f060
namespace f4m_14264f060 {
namespace {

struct UniquePtr {
    void* ptr;
    void (*deleter)(void*);

    UniquePtr() : ptr(nullptr), deleter(nullptr) {}

    __forceinline void Take(UniquePtr& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.ptr;
        other.ptr = 0;
        ptr = takenPtr;
    }

    ~UniquePtr() {
        if (deleter) {
            deleter(ptr);
        }
    }

    void Reset() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = nullptr;
    }
};

struct HttpResponseInfo {
    uint8_t data[0x428];
};

struct FlowBaseA {
    uint64_t a;
};

struct FlowBaseB {
    uint64_t b;
};

struct ListLegalDocumentsFlow : FlowBaseA, FlowBaseB {
};

struct CallbackBind {
    void* vftable;
    uint64_t arg1;
    bool hasResult;
    uint8_t pad11[7];
    UniquePtr result;
    uint64_t arg3;
    HttpResponseInfo response;
    ListLegalDocumentsFlow* target;
    void (ListLegalDocumentsFlow::*method)(uint64_t, UniquePtr&, uint64_t, const HttpResponseInfo&);
};

} // namespace

void FUN_14264f060(CallbackBind* self) {
    uint64_t arg3 = self->arg3;
    if (!self->hasResult) {
        UniquePtr tmp;
        tmp.Take(self->result);
        tmp.Reset();
    }
    UniquePtr& res = self->result;
    (self->target->*self->method)(self->arg1, res, arg3, self->response);
}
}   // namespace f4m_14264f060

// @f4 0x14264f0f0
namespace f4m_14264f0f0 {
// A block with a pointer area followed by a byte flag at offset 0x41.
struct OwnedBlockG {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    uint8_t unk40;
    uint8_t flag41;
};

// Marks the block's flag at 0x41.
void FUN_14264f0f0(OwnedBlockG* self)
{
    self->flag41 = 1;
}
}   // namespace f4m_14264f0f0

// @f4 0x14264f100
namespace f4m_14264f100 {
class CallbackBind_14264f100;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590ef0
{
public:
    ~FUN_142590ef0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14264f100Ptr
{
public:
    ~CallbackBind_14264f100Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14264f100* m_ptr;
    void (*m_deleter)(CallbackBind_14264f100*);
};

CallbackBind_14264f100Ptr FUN_14264d050(const CallbackBind_14264f100& source);
FUN_142590ef0 FUN_14264da10(CallbackBind_14264f100Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14264f100.
class CallbackBind_14264f100
{
public:
    virtual FUN_142590ef0 Clone() const;
};

// src: PDB 1.10.155 0x14264f100
FUN_142590ef0 CallbackBind_14264f100::Clone() const
{
    return FUN_14264da10(FUN_14264d050(*this));
}
}   // namespace f4m_14264f100

// @f4 0x14264f160
namespace f4m_14264f160 {
class CallbackBind_14264f160;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425bdce0
{
public:
    ~FUN_1425bdce0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14264f160Ptr
{
public:
    ~CallbackBind_14264f160Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14264f160* m_ptr;
    void (*m_deleter)(CallbackBind_14264f160*);
};

CallbackBind_14264f160Ptr FUN_14264d170(const CallbackBind_14264f160& source);
FUN_1425bdce0 FUN_14264da70(CallbackBind_14264f160Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14264f160.
class CallbackBind_14264f160
{
public:
    virtual FUN_1425bdce0 Clone() const;
};

// src: PDB 1.10.155 0x14264f160
FUN_1425bdce0 CallbackBind_14264f160::Clone() const
{
    return FUN_14264da70(FUN_14264d170(*this));
}
}   // namespace f4m_14264f160

// @f4 0x14264f1c0
namespace f4m_14264f1c0 {
extern "C" bool FUN_1425ecc30(void* obj);

namespace bnet
{
    class ListLegalDocumentsFlow
    {
    public:
        bool DoIsCompleted();

        uint8_t unk000[0x170];
        std::atomic<long long> pending;
    };
}

// src: PDB 1.10.155  bnet::ListLegalDocumentsFlow::DoIsCompleted
bool bnet::ListLegalDocumentsFlow::DoIsCompleted()
{
    if (FUN_1425ecc30(this))
    {
        long long value = pending.load();
        if (value == 0)
            return true;
    }
    return false;
}
}   // namespace f4m_14264f1c0

// @f4 0x14264f210
namespace f4m_14264f210 {
extern "C" {
    void FUN_1426427e0(void* self);
    void FUN_1425fc720(void* self);
}

struct TargetObject {
    uint8_t unk000[0x161];
    uint8_t flag_161;
};

void FUN_14264f210(TargetObject* self) {
    if (self->flag_161 != 0) {
        FUN_1426427e0(self);
    }
    FUN_1425fc720(self);
}
}   // namespace f4m_14264f210

// @f4 0x14264f250
namespace f4m_14264f250 {
extern "C" float DAT_142c48d60;
extern "C" float DAT_142cc01d4;

struct VTable_14264f250 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    bool (*unk28)(void*);
};

struct Obj_14264f250 {
    uint8_t unk00[0x44];
    float unk44;
};

extern "C" float FUN_14264f250(Obj_14264f250* self)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self) - 0x120;
    VTable_14264f250* vtbl = *reinterpret_cast<VTable_14264f250**>(base);
    if (vtbl->unk28(base)) {
        return DAT_142c48d60;
    }
    float value = self->unk44;
    float limit = DAT_142cc01d4;
    if (value > limit) {
        value = limit;
    }
    return value;
}
}   // namespace f4m_14264f250

// @f4 0x14264f2b0
namespace f4m_14264f2b0 {
class CallbackBind_14264f2b0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590ef0
{
public:
    ~FUN_142590ef0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14264f2b0Ptr
{
public:
    ~CallbackBind_14264f2b0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14264f2b0* m_ptr;
    void (*m_deleter)(CallbackBind_14264f2b0*);
};

CallbackBind_14264f2b0Ptr FUN_14264d110(CallbackBind_14264f2b0& source);
FUN_142590ef0 FUN_14264da10(CallbackBind_14264f2b0Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14264f2b0.
class CallbackBind_14264f2b0
{
public:
    virtual FUN_142590ef0 MakePtr();
};

// src: PDB 1.10.155 0x14264f2b0
FUN_142590ef0 CallbackBind_14264f2b0::MakePtr()
{
    return FUN_14264da10(FUN_14264d110(*this));
}
}   // namespace f4m_14264f2b0

// @f4 0x14264f310
namespace f4m_14264f310 {
class CallbackBind_14264f310;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425bdce0
{
public:
    ~FUN_1425bdce0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14264f310Ptr
{
public:
    ~CallbackBind_14264f310Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14264f310* m_ptr;
    void (*m_deleter)(CallbackBind_14264f310*);
};

CallbackBind_14264f310Ptr FUN_14264d1a0(CallbackBind_14264f310& source);
FUN_1425bdce0 FUN_14264da70(CallbackBind_14264f310Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14264f310.
class CallbackBind_14264f310
{
public:
    virtual FUN_1425bdce0 MakePtr();
};

// src: PDB 1.10.155 0x14264f310
FUN_1425bdce0 CallbackBind_14264f310::MakePtr()
{
    return FUN_14264da70(FUN_14264d1a0(*this));
}
}   // namespace f4m_14264f310

// @f4 0x14264f370
namespace f4m_14264f370 {
extern "C" {
    extern void* DAT_1465a22c8;
    extern int32_t DAT_1438b09d4;
    extern int32_t DAT_1438b09d8;
    extern const char DAT_143059aa0[];
    void FUN_1425ee650(int32_t level, const char* msg);
}

struct TargetObj {
    virtual void v0();
    virtual void v1();
};

struct Guard {
    TargetObj* obj;
    void (*cleanup)(TargetObj*);

    ~Guard() {
        if (cleanup) {
            cleanup(obj);
        }
    }
};

Guard FUN_14264dad0(void** ptr);

struct HandlerInterface {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(const Guard* guard);
};

struct StreamProcessor {
    uint8_t pad00[0x148];
    HandlerInterface* handler;
    void* target;
    uint8_t pad158[0x09];
    uint8_t flag161;

    void Invoke(const Guard& guard) {
        if (handler) {
            handler->v3(&guard);
        } else {
            guard.obj->v1();
        }
    }

    void DispatchOrClose();
};

// src: reasoned name 0x14264f370
void StreamProcessor::DispatchOrClose() {
    if (!target) {
        if (DAT_1465a22c8 && DAT_1438b09d4 <= 5 && DAT_1438b09d8 >= 0) {
            FUN_1425ee650(5, DAT_143059aa0);
        }
        return;
    }

    if (flag161) {
        *reinterpret_cast<uint64_t*>(static_cast<char*>(target) + 0x28) = 0x3000000000008ULL;
    }

    Invoke(FUN_14264dad0(&target));
}
}   // namespace f4m_14264f370

// @f4 0x14264f420
namespace f4m_14264f420 {
// src: PDB 1.10.155  bnet::ListLegalDocumentsFlow::OnLegalDocumentsDownloaded

extern "C" {
    void FUN_1426427e0(void* self);
    void FUN_14264f7f0(void* self, void* arg);
    extern float DAT_142c4b1ec;
    extern float DAT_142c4b1a0;
    extern float DAT_142c48d60;
}

struct StreamProcessor {
    void DispatchOrClose();
};

struct DownloadState {
    char pad00[0x18];
    unsigned __int64 count;
};

struct FlowContext {
    char pad00[0x10];
    DownloadState* state;
    char pad20[0x08];
    void* field28;
    virtual void* slot0();
    virtual void* slot1();
    virtual void* slot2();
    virtual void* slot3();
};

struct ListLegalDocumentsFlow {
    char pad00[0x150];
    FlowContext* context;
    char pad158[0x0c];
    float progress;
    char pad168[0x08];
    std::atomic<unsigned __int64> refs;
};

static inline void release_refs(ListLegalDocumentsFlow* self)
{
    _InterlockedOr64((__int64*)&self->refs, 0);
    unsigned __int64 v = self->refs.load();
    if (v == 1)
        ((StreamProcessor*)self)->DispatchOrClose();
    _InterlockedExchangeAdd64((__int64*)&self->refs, -1);
}

extern "C" void OnLegalDocumentsDownloaded(ListLegalDocumentsFlow* self,
                                           unsigned __int64 arg2,
                                           void* arg3,
                                           void* response,
                                           void* stackArg)
{
    if (!response) {
        DownloadState* state = self->context->state;
        unsigned __int64 total = state->count;
        unsigned __int64 refs = self->refs.load();
        if (--refs != 0)
            self->progress = DAT_142c48d60 - float(refs) / float(total) * DAT_142c4b1a0;
        else
            self->progress = 1.0f;
    } else {
        FlowContext* ctx = self->context;
        if (ctx) {
            if (!ctx->slot3()) {
                self->context->field28 = response;
                FUN_14264f7f0(self->context, stackArg);
            }
        }
        FUN_1426427e0(self);
    }
    release_refs(self);
}
}   // namespace f4m_14264f420

// @f4 0x14264f7f0
namespace f4m_14264f7f0 {
// A string in a fixed buffer: its length, then the characters.  src: reasoned name
struct FixedString;

// Replaces the string's contents with the given characters.  src: reasoned name
void FUN_1425fc510(FixedString* string, const char* text, size_t length);

// src: reasoned name
struct FixedString {
    void InitFrom(const FixedString& other)
    {
        length = 0;
        text[0] = 0;
        FUN_1425fc510(this, other.text, other.length);
    }

    char unknown000[8];
    size_t length;
    char text[0x200];
};


// A pair of ids with two strings.  src: reasoned name
struct EntryInfo {
    uint32_t first;
    uint32_t second;
    FixedString name;
    FixedString value;
};

// An object holding a copy of an entry.  src: reasoned name
struct EntryHolder {
    char unknown000[0x30];
    EntryInfo info;

    void FUN_14264f7f0(const EntryInfo* source);
};

// Copies the entry in.
void EntryHolder::FUN_14264f7f0(const EntryInfo* source)
{
    info.first = source->first;
    info.second = source->second;
    info.name.InitFrom(source->name);
    info.value.InitFrom(source->value);
}
}   // namespace f4m_14264f7f0

// @f4 0x14264f970
namespace f4m_14264f970 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14264f970(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14264f970

// @f4 0x14264f9b0
namespace f4m_14264f9b0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14264f9b0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14264f9b0

// @f4 0x14264f9f0
namespace f4m_14264f9f0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14264f9f0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14264f9f0

// @f4 0x14264fa50
namespace f4m_14264fa50 {
struct TextSpan {
    char* data;
    size_t size;
};

char FUN_14260e980(char value);
void FUN_1425bfa10(void* output, const char* bytes, unsigned int count);
size_t FUN_14264fda0(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void FUN_14264fa50(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + FUN_14264fda0(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = FUN_14260e980(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        FUN_1425bfa10(output, &value, 1);
    }
}
}   // namespace f4m_14264fa50

// @f4 0x14264fb00
namespace f4m_14264fb00 {
struct TextSpan {
    char* data;
    size_t size;
};

char FUN_14260e980(char value);
void FUN_142650980(void* output, const char* bytes, unsigned int count);
size_t FUN_14264ff20(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void FUN_14264fb00(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + FUN_14264ff20(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = FUN_14260e980(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        FUN_142650980(output, &value, 1);
    }
}
}   // namespace f4m_14264fb00

// @f4 0x14264fbb0
namespace f4m_14264fbb0 {
struct BNetOwnedObject
{
    virtual void* Destroy(unsigned int flags) = 0;
};

void DAT_14264fc60(BNetOwnedObject* object);

typedef std::unique_ptr<BNetOwnedObject, void (*)(BNetOwnedObject*)> BNetOwnedObjectPtr;

// src: reasoned name (bnet object pointer wrapped with its delete function)
BNetOwnedObjectPtr MakeBNetUniquePtr_14264fbb0(BNetOwnedObject* object)
{
    return BNetOwnedObjectPtr(object, DAT_14264fc60);
}
}   // namespace f4m_14264fbb0

// @f4 0x14264fbf0
namespace f4m_14264fbf0 {
// The heap release routine the game reaches through this global slot.
extern unsigned __int64 DAT_1465a34c0;

// A heap block owned by the object: the allocation plus its bookkeeping.
struct OwnedBlock
{
    void* data;
    unsigned __int64 count;
    unsigned __int64 capacity;
};

struct OwnerObject
{
    OwnedBlock primary;                // 0x000
    char pad_18[0x460];                // 0x018
    OwnedBlock secondary;              // 0x478
};

// Frees both owned blocks and then the object itself; a null object is ignored.
void FUN_14264fbf0(OwnerObject* self)
{
    if (self != nullptr)
    {
        if (self->secondary.data != nullptr)
        {
            ((void (*)(void*))DAT_1465a34c0)(self->secondary.data);
            self->secondary.data = nullptr;
            self->secondary.count = 0;
            self->secondary.capacity = 0;
        }
        if (self->primary.data != nullptr)
        {
            ((void (*)(void*))DAT_1465a34c0)(self->primary.data);
            self->primary.data = nullptr;
            self->primary.count = 0;
            self->primary.capacity = 0;
        }
        ((void (*)(void*))DAT_1465a34c0)(self);
    }
}
}   // namespace f4m_14264fbf0

// @f4 0x14264fc60
namespace f4m_14264fc60 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14264fbf0();

void FUN_14264fc60(void)
{
    FUN_14264fbf0();
    return;
}
}   // namespace f4m_14264fc60

// @f4 0x14264fc70
namespace f4m_14264fc70 {
extern "C" void* (*DAT_1465a34b8)(unsigned long long);

// The moved-from base string subobject (global C++ struct -> exact decorated name
// ??0FixedString_1426501b0@@QEAA@$$QEAU0@@Z, bound to 0x1426501b0).
struct FixedString_1426501b0 {
    FixedString_1426501b0(FixedString_1426501b0&&);
    unsigned char m_pad[0x470];
};

namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
namespace _detail {
// 4 non-type/type params then Alloc. Declared as a CLASS (V in the mangled
// self-type V0123@@) to match ??0?$FixedString@D$0EAA@$00$00V?$StdAllocator...
template <class C, int N, int A, int B, class Alloc>
class FixedString {
public:
    FixedString(FixedString&&);
    unsigned char m_pad[0x420];
};
}}}

typedef bnet::_impl::_detail::FixedString<char,1024,1,1,bnet::_impl::StdAllocator<char> > FS1024;

// The object allocated by this function: a FixedString base (0x470), a dword,
// a 4-byte pad, and an FS1024 at 0x478. Its constructor is inline so the member
// ctors are called directly, matching the original.
struct Msg {
    FixedString_1426501b0 m_base;   // +0x000 .. +0x46f
    unsigned int         m_field;   // +0x470
    unsigned char        m_pad[4];  // +0x474
    FS1024               m_str;     // +0x478
    Msg(FixedString_1426501b0&& a, FS1024&& b)
      : m_base(static_cast<FixedString_1426501b0&&>(a)),
        m_field(*(unsigned int*)((char*)&a + 0x470)),
        m_str(static_cast<FS1024&&>(b)) {}
};

// FUN_14264fc70: allocate 0x898 bytes, construct a Msg from two moved strings.
// src: reasoned
Msg* FUN_14264fc70(FixedString_1426501b0&& a, FS1024&& b)
{
    return new (DAT_1465a34b8(0x898)) Msg(static_cast<FixedString_1426501b0&&>(a), static_cast<FS1024&&>(b));
}
}   // namespace f4m_14264fc70

// @f4 0x14264fcf0
namespace f4m_14264fcf0 {
struct MovePair_14264fcf0 {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair_14264fcf0& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target_14264fcf0 {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair_14264fcf0 pair;

    void FUN_14264fcf0(MovePair_14264fcf0* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target_14264fcf0::FUN_14264fcf0(MovePair_14264fcf0* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace f4m_14264fcf0

// @f4 0x14264fd40
namespace f4m_14264fd40 {
namespace bnet {

class BaseTarget_14264fd40 {};
class DerivedSource_14264fd40 : public BaseTarget_14264fd40 {};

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
bnet::UniquePtr<bnet::BaseTarget_14264fd40> FUN_14264fd40(
    bnet::UniquePtr<bnet::DerivedSource_14264fd40>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14264fd40*))
{
    bnet::UniquePtr<bnet::DerivedSource_14264fd40> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14264fd40>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14264fd40>(static_cast<bnet::BaseTarget_14264fd40*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14264fd40

// @f4 0x14264fd70
namespace f4m_14264fd70 {
extern const char DAT_1425fbb30[];
void FUN_14264fd40(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_14264fd70(void* self, void* input, const void*, uintptr_t key)
{
    FUN_14264fd40(self, input, DAT_1425fbb30, key, 0);
    return self;
}
}   // namespace f4m_14264fd70

// @f4 0x14264fda0
namespace f4m_14264fda0 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<1024,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x142634f90

struct FixedStringBig;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short FUN_14259b7f0(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void FUN_1425bfa10(FixedStringBig* str, const char* pSrc, size_t count);

extern "C" size_t FUN_14264fda0(const char* const pSrc, size_t length, FixedStringBig* out)
{
    const char* const pEnd = pSrc + length;

    for (const char* p = pSrc; p != pEnd; ++p) {
        if (p[0] == '\\' && (size_t)(pEnd - p) >= 6 && p[1] == 'u') {
            const char* const pHex = p + 2;
            const unsigned short usCode = FUN_14259b7f0(pHex);

            if (usCode < 0x0080) {
                char buffer[2];
                buffer[0] = (char)usCode;
                buffer[1] = 0;
                FUN_1425bfa10(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                FUN_1425bfa10(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                FUN_1425bfa10(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            FUN_1425bfa10(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace f4m_14264fda0

// @f4 0x14264ff20
namespace f4m_14264ff20 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x14264ff20

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short FUN_14259b7f0(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void FUN_142650980(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t FUN_14264ff20(const char* const pSrc, size_t length, FixedString128* out)
{
    const char* const pEnd = pSrc + length;

    for (const char* p = pSrc; p != pEnd; ++p) {
        if (p[0] == '\\' && (size_t)(pEnd - p) >= 6 && p[1] == 'u') {
            const char* const pHex = p + 2;
            const unsigned short usCode = FUN_14259b7f0(pHex);

            if (usCode < 0x0080) {
                char buffer[2];
                buffer[0] = (char)usCode;
                buffer[1] = 0;
                FUN_142650980(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                FUN_142650980(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                FUN_142650980(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            FUN_142650980(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace f4m_14264ff20
