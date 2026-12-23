// src/f4staging/f4blk_141420000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESObjectREFR.h"

// @f4 0x14142c650
namespace f4m_14142c650 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_14142c650(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_14142c650

// @f4 0x14142c6f0
namespace f4m_14142c6f0 {
// Stand-in for a std::function-style implementation object: the vtable pointer at 0 and the stored
// callable with its allocator at 0x8.
struct FuncImplStandIn {
    void* vtable;
    char storage_0008;
};

extern char DAT_142db0ea8;
extern char DAT_142db0d98;
void FUN_141b41e60(void* storage);

// Destroys the stored callable, then leaves the object with the base vtable.
void FUN_14142c6f0(FuncImplStandIn* object) {
    object->vtable = &DAT_142db0ea8;
    FUN_141b41e60(&object->storage_0008);
    object->vtable = &DAT_142db0d98;
}
}   // namespace f4m_14142c6f0

// @f4 0x14142c720
namespace f4m_14142c720 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void FUN_14142c720();
};

void ObjectStub::FUN_14142c720()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_14142c720

// @f4 0x14142c770
namespace f4m_14142c770 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// An object holding a counted pointer at +0x20.  src: reasoned name
struct Holder {
    char unknown000[0x20];
    RefObject* object;

    void FUN_14142c770();
};

void FUN_1412d45e0(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::FUN_14142c770()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    FUN_1412d45e0(this);
}
}   // namespace f4m_14142c770

// @f4 0x14142c7a0
namespace f4m_14142c7a0 {
extern "C" {
    void FUN_1412d2cd0();
    void FUN_1412ce4c0(void* param_rcx, void* param_rdx, uint8_t param_r8b);
    extern uint64_t DAT_145adc8f8;
}

void FUN_14142c7a0(void* param_rcx)
{
    void* param_rdx = (void*)FUN_1412d2cd0;
    void* param_rcx_adj = (void*)((uint8_t*)param_rcx + 0x18);
    uint8_t param_r8b = 1;

    FUN_1412ce4c0(param_rcx_adj, param_rdx, param_r8b);
    DAT_145adc8f8 = 0;
}
}   // namespace f4m_14142c7a0

// @f4 0x14142c7d0
namespace f4m_14142c7d0 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// An object holding a counted pointer at +0x28.  src: reasoned name
struct Holder {
    char unknown000[0x28];
    RefObject* object;

    void FUN_14142c7d0();
};

void FUN_1412d45e0(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::FUN_14142c7d0()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    FUN_1412d45e0(this);
}
}   // namespace f4m_14142c7d0

// @f4 0x14142c800
namespace f4m_14142c800 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// An object holding a counted pointer at +0x18.  src: reasoned name
struct Holder {
    char unknown000[0x18];
    RefObject* object;

    void FUN_14142c800();
};

void FUN_1412d45e0(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::FUN_14142c800()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    FUN_1412d45e0(this);
}
}   // namespace f4m_14142c800

// @f4 0x14142c830
namespace f4m_14142c830 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// An object holding a counted pointer at +0x18.  src: reasoned name
struct Holder {
    char unknown000[0x18];
    RefObject* object;

    void FUN_14142c830();
};

void FUN_1412d45e0(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::FUN_14142c830()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    FUN_1412d45e0(this);
}
}   // namespace f4m_14142c830

// @f4 0x14142c860
namespace f4m_14142c860 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// An object holding a counted pointer at +0x18.  src: reasoned name
struct Holder {
    char unknown000[0x18];
    RefObject* object;

    void FUN_14142c860();
};

void FUN_1412d45e0(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::FUN_14142c860()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    FUN_1412d45e0(this);
}
}   // namespace f4m_14142c860

// @f4 0x14142c890
namespace f4m_14142c890 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// An object holding a counted pointer at +0x20.  src: reasoned name
struct Holder {
    char unknown000[0x20];
    RefObject* object;

    void FUN_14142c890();
};

void FUN_1412d45e0(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::FUN_14142c890()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    FUN_1412d45e0(this);
}
}   // namespace f4m_14142c890

// @f4 0x14142c8c0
namespace f4m_14142c8c0 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// An object holding a counted pointer at +0x20.  src: reasoned name
struct Holder {
    char unknown000[0x20];
    RefObject* object;

    void FUN_14142c8c0();
};

void FUN_1412d45e0(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::FUN_14142c8c0()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    FUN_1412d45e0(this);
}
}   // namespace f4m_14142c8c0

// @f4 0x14142c8f0
namespace f4m_14142c8f0 {
extern "C" long _InterlockedDecrement(long* value);

struct RefCounted
{
    virtual void unknown000(int value);
    long refCount;
};

struct Owner
{
    uint8_t unknown000[0x10];
    RefCounted* refCounted;
};

void FUN_1412d45e0(Owner* object);

void FUN_14142c8f0(Owner* object)
{
    RefCounted* refCounted = object->refCounted;
    if (refCounted != NULL && _InterlockedDecrement(&refCounted->refCount) == 0)
        refCounted->unknown000(1);
    FUN_1412d45e0(object);
}
}   // namespace f4m_14142c8f0

// @f4 0x14142c920
namespace f4m_14142c920 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// An object holding a counted pointer at +0x10.  src: reasoned name
struct Holder {
    char unknown000[0x10];
    RefObject* object;

    void FUN_14142c920();
};

void FUN_1412d45e0(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::FUN_14142c920()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    FUN_1412d45e0(this);
}
}   // namespace f4m_14142c920

// @f4 0x14142c950
namespace f4m_14142c950 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// An object holding a counted pointer at +0x18.  src: reasoned name
struct Holder {
    char unknown000[0x18];
    RefObject* object;

    void FUN_14142c950();
};

void FUN_1412d45e0(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::FUN_14142c950()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    FUN_1412d45e0(this);
}
}   // namespace f4m_14142c950

// @f4 0x14142c980
namespace f4m_14142c980 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// An object holding a counted pointer at +0x10.  src: reasoned name
struct Holder {
    char unknown000[0x10];
    RefObject* object;

    void FUN_14142c980();
};

void FUN_1412d45e0(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::FUN_14142c980()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    FUN_1412d45e0(this);
}
}   // namespace f4m_14142c980

// @f4 0x14142c9b0
namespace f4m_14142c9b0 {
extern "C" void FUN_1412d45e0(void* self);

struct RefCounted_14142c9b0 {
    virtual void Release(uint32_t flags);
    volatile long refCount;
};

struct Cls_14142c9b0 {
    uint8_t unk00[0x10];
    RefCounted_14142c9b0* ptr10;
    uint8_t unk18[0x8];
    RefCounted_14142c9b0* ptr20;
};

extern "C" void FUN_14142c9b0(Cls_14142c9b0* self)
{
    RefCounted_14142c9b0* p = self->ptr20;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            p->Release(1);
        }
    }
    RefCounted_14142c9b0* q = self->ptr10;
    if (q != nullptr) {
        if (_InterlockedDecrement(&q->refCount) == 0) {
            q->Release(1);
        }
    }
    FUN_1412d45e0(self);
}
}   // namespace f4m_14142c9b0

// @f4 0x14142ca10
namespace f4m_14142ca10 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// An object holding a counted pointer at +0x10.  src: reasoned name
struct Holder {
    char unknown000[0x10];
    RefObject* object;

    void FUN_14142ca10();
};

void FUN_1412d45e0(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::FUN_14142ca10()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    FUN_1412d45e0(this);
}
}   // namespace f4m_14142ca10

// @f4 0x14142ca40
namespace f4m_14142ca40 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// An object holding a counted pointer at +0x10.  src: reasoned name
struct Holder {
    char unknown000[0x10];
    RefObject* object;

    void FUN_14142ca40();
};

void FUN_1412d45e0(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::FUN_14142ca40()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    FUN_1412d45e0(this);
}
}   // namespace f4m_14142ca40

// @f4 0x14142ca70
namespace f4m_14142ca70 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// An object holding a counted pointer at +0x18.  src: reasoned name
struct Holder {
    char unknown000[0x18];
    RefObject* object;

    void FUN_14142ca70();
};

void FUN_1412d45e0(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::FUN_14142ca70()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    FUN_1412d45e0(this);
}
}   // namespace f4m_14142ca70

// @f4 0x14142caa0
namespace f4m_14142caa0 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// An object holding a counted pointer at +0x10.  src: reasoned name
struct Holder {
    char unknown000[0x10];
    RefObject* object;

    void FUN_14142caa0();
};

void FUN_1412d45e0(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::FUN_14142caa0()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    FUN_1412d45e0(this);
}
}   // namespace f4m_14142caa0

// @f4 0x14142cad0
namespace f4m_14142cad0 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// An object holding a counted pointer at +0x10.  src: reasoned name
struct Holder {
    char unknown000[0x10];
    RefObject* object;

    void FUN_14142cad0();
};

void FUN_1412d45e0(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::FUN_14142cad0()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    FUN_1412d45e0(this);
}
}   // namespace f4m_14142cad0

// @f4 0x14142cb00
namespace f4m_14142cb00 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// An object holding a counted pointer at +0x18.  src: reasoned name
struct Holder {
    char unknown000[0x18];
    RefObject* object;

    void FUN_14142cb00();
};

void FUN_1412d45e0(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::FUN_14142cb00()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    FUN_1412d45e0(this);
}
}   // namespace f4m_14142cb00

// @f4 0x14142cb30
namespace f4m_14142cb30 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// An object holding a counted pointer at +0x10.  src: reasoned name
struct Holder {
    char unknown000[0x10];
    RefObject* object;

    void FUN_14142cb30();
};

void FUN_1412d45e0(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::FUN_14142cb30()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    FUN_1412d45e0(this);
}
}   // namespace f4m_14142cb30

// @f4 0x14142cb60
namespace f4m_14142cb60 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// An object holding a counted pointer at +0x18.  src: reasoned name
struct Holder {
    char unknown000[0x18];
    RefObject* object;

    void FUN_14142cb60();
};

void FUN_1412d45e0(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::FUN_14142cb60()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    FUN_1412d45e0(this);
}
}   // namespace f4m_14142cb60

// @f4 0x14142cb90
namespace f4m_14142cb90 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// An object holding a counted pointer at +0x10.  src: reasoned name
struct Holder {
    char unknown000[0x10];
    RefObject* object;

    void FUN_14142cb90();
};

void FUN_1412d45e0(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::FUN_14142cb90()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    FUN_1412d45e0(this);
}
}   // namespace f4m_14142cb90

// @f4 0x14142cbc0
namespace f4m_14142cbc0 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// An object holding a counted pointer at +0x18.  src: reasoned name
struct Holder {
    char unknown000[0x18];
    RefObject* object;

    void FUN_14142cbc0();
};

void FUN_1412d45e0(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::FUN_14142cbc0()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    FUN_1412d45e0(this);
}
}   // namespace f4m_14142cbc0

// @f4 0x14142cbf0
namespace f4m_14142cbf0 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// An object holding a counted pointer at +0x18.  src: reasoned name
struct Holder {
    char unknown000[0x18];
    RefObject* object;

    void FUN_14142cbf0();
};

void FUN_1412d45e0(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::FUN_14142cbf0()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    FUN_1412d45e0(this);
}
}   // namespace f4m_14142cbf0

// @f4 0x14142cc20
namespace f4m_14142cc20 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// An object holding a counted pointer at +0x18.  src: reasoned name
struct Holder {
    char unknown000[0x18];
    RefObject* object;

    void FUN_14142cc20();
};

void FUN_1412d45e0(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::FUN_14142cc20()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    FUN_1412d45e0(this);
}
}   // namespace f4m_14142cc20

// @f4 0x14142cc50
namespace f4m_14142cc50 {
struct Cls_14142cc50 {
    uint8_t unk00[0x10];
    uint8_t unk10[0x18];
    void* ptr28;
};

extern "C" void FUN_14142cc50(Cls_14142cc50* self)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self) + 0x10;
    void* p = self->ptr28;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p);
        bool flag = (p != base);
        typedef void (*Fn)(void*, bool);
        reinterpret_cast<Fn>(vtbl[4])(p, flag);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }
    void* q = *reinterpret_cast<void**>(base + 0x18);
    if (q != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(q);
        bool flag = (q != base);
        typedef void (*Fn)(void*, bool);
        reinterpret_cast<Fn>(vtbl[4])(q, flag);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }
}
}   // namespace f4m_14142cc50

// @f4 0x14142cd30
namespace f4m_14142cd30 {
class BGSKeyword;

class TESForm
{
public:
    virtual ~TESForm();

    bool IsDeleted() const { return (formFlags >> 5) & 1; }
    bool IsDisabled() const { return (formFlags >> 11) & 1; }

    void* sourceFiles;   // 08
    uint32_t formFlags;  // 10
};

class TESObjectREFR : public TESForm
{
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* keyword);
};

struct RefFilterFunctor
{
    virtual ~RefFilterFunctor();

    void* target;         // 08
    void* owner;          // 10
    BGSKeyword* keyword;  // 18
};

uint32_t FUN_1414062c0(void* target, TESObjectREFR* ref);

uint32_t FUN_14142cd30(RefFilterFunctor* self, void* owner, TESObjectREFR* ref)
{
    if (owner == self->owner && ref && !ref->IsDisabled() && !ref->IsDeleted()) {
        if (!self->keyword || !ref->GetLinkedRef(self->keyword)) {
            return FUN_1414062c0(self->target, ref);
        }
    }
    return 1;
}
}   // namespace f4m_14142cd30

// @f4 0x14142cda0
namespace f4m_14142cda0 {
class BGSKeyword;

class TESObjectREFR {
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* keyword);

    void** vtable;
    void* field08;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFlags;
    uint8_t formType;
};

struct LinkCounter {
    int32_t* count;
};

struct LinkParentFunctor {
    void* field00;
    LinkCounter* counter;
    void* parent;
    BGSKeyword* keyword;
};

// FUN_14142cda0: counts a reference linked to the expected parent that has no linked reference of its own.
int32_t FUN_14142cda0(LinkParentFunctor* self, void* parent, TESObjectREFR* ref)
{
    if (parent == self->parent && ref) {
        uint32_t flags = ref->formFlags;
        uint8_t deleted = (uint8_t)(flags >> 11) & 1;
        uint8_t disabled = (uint8_t)(flags >> 5) & 1;
        if (!deleted && !disabled) {
            if (!self->keyword || !ref->GetLinkedRef(self->keyword)) {
                LinkCounter* counter = self->counter;
                TESObjectREFR* actor = ref->formType == 0x41 ? ref : 0;
                if (actor) {
                    uint8_t blocked = ((uint8_t (*)(TESObjectREFR*, int))actor->vtable[0x600 / 8])(actor, 0);
                    if (!blocked)
                        ++*counter->count;
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_14142cda0

// @f4 0x14142ce20
namespace f4m_14142ce20 {
// src: PC_PDB_2019 0x14142ce20
// Lambda functor used by the GameScript link-parent binding.

class BGSKeyword;

class TESObjectREFR {
public:
    char pad_0000[0x10];
    unsigned int uFormFlags;
    char pad_0014[0x14];
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword);
};

struct LinkParentRefCounted {
    int refCount;
};

struct LinkParentHolder {
    LinkParentRefCounted* pObj;
};

struct LinkParentFunctor {
    virtual void Reserved0();
    virtual int operator()(BGSKeyword* apKeyword, TESObjectREFR* apLinkParent) const;
    LinkParentHolder* pHolder;
    BGSKeyword* pKeyword;
    BGSKeyword* pLinkedKeyword;
};

int LinkParentFunctor::operator()(BGSKeyword* apKeyword, TESObjectREFR* apLinkParent) const
{
    if (apKeyword == pKeyword && apLinkParent) {
        bool skip = ((apLinkParent->uFormFlags >> 11) & 1) != 0;
        bool skip2 = ((apLinkParent->uFormFlags >> 5) & 1) != 0;
        if (!skip && !skip2) {
            if (!pLinkedKeyword || !apLinkParent->GetLinkedRef(pLinkedKeyword)) {
                pHolder->pObj->refCount++;
            }
        }
    }
    return 1;
}
}   // namespace f4m_14142ce20

// @f4 0x14142ce80
namespace f4m_14142ce80 {
// FUN_14142ce80: visitor body. For references reported against the wanted cell that are neither
// flagged deleted (bit 5) nor disabled (bit 11), and that lack the excluded keyword when one is
// set, adds the reference to the result list. Returns 1 to keep visiting otherwise.

class BGSKeyword;

void* FUN_140481000(TESObjectREFR* a_ref, BGSKeyword* a_keyword);

struct RefList;

int FUN_141406490(RefList* a_list, TESObjectREFR* a_ref);

struct CollectRefsVisitor
{
    int FUN_14142ce80(void* a_cell, TESObjectREFR* a_ref);

    void* unk00;
    RefList* results;
    void* cell;
    BGSKeyword* excludedKeyword;
};

int CollectRefsVisitor::FUN_14142ce80(void* a_cell, TESObjectREFR* a_ref)
{
    if (a_cell == cell && a_ref && !(static_cast<unsigned char>(a_ref->iFormFlags >> 11) & 1) &&
        !(static_cast<unsigned char>(a_ref->iFormFlags >> 5) & 1)) {
        if (!excludedKeyword || !FUN_140481000(a_ref, excludedKeyword)) {
            return FUN_141406490(results, a_ref);
        }
    }
    return 1;
}
}   // namespace f4m_14142ce80

// @f4 0x14142cef0
namespace f4m_14142cef0 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void FUN_14142cef0(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2();
}
}   // namespace f4m_14142cef0

// @f4 0x14142cf10
namespace f4m_14142cf10 {
extern "C" void FUN_14000ab60(void* self, void** out);
extern "C" bool FUN_14047f770(void* self, void* a, uint32_t b, bool c);
extern "C" void FUN_14021eaa0(void* self, void** value);

struct Cls_14142cf10 {
    void* unk00;
    void* unk08;
};

struct RefCounted_14142cf10 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Inc_14142cf10 {
    uint8_t unk00[0x28];
    volatile long count;
};

extern "C" int FUN_14142cf10(Cls_14142cf10* self, void* arg)
{
    void* result = nullptr;
    FUN_14000ab60(arg, &result);
    void* rbx = result;
    if (rbx != nullptr) {
        if (FUN_14047f770(rbx, self->unk08, 0, true)) {
            Inc_14142cf10* inc = reinterpret_cast<Inc_14142cf10*>(rbx);
            _InterlockedIncrement(&inc->count);
            rbx = result;
            void** rcx = reinterpret_cast<void**>(self->unk00);
            void* temp = rbx;
            FUN_14021eaa0(rcx, &temp);
        }
        RefCounted_14142cf10* rc = reinterpret_cast<RefCounted_14142cf10*>(reinterpret_cast<uint8_t*>(rbx) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return 1;
}
}   // namespace f4m_14142cf10
