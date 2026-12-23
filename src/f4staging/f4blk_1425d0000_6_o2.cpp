// src/f4staging/f4blk_1425d0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <utility>
#include <atomic>
#include <new>

// @f4 0x1425d6010
namespace f4m_1425d6010 {
namespace BSPlatform {
class BSCreationClubManager;
}

namespace bnet {

class UgcContent;
class HttpResponseInfo;

template <class T>
class UniquePtr {
public:
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* m_ptr;
    void (*m_deleter)(T*);
};

template <class A, class B>
class Callback {
public:
    virtual UniquePtr<Callback<A, B> > Clone() const = 0;
};

namespace _impl {
class UniquePtrFactory {
public:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& src);
};
}

class CallbackFactory {
public:
    template <class T, class Arg>
    static UniquePtr<T> Create(Arg arg);
};

template <class Cb, class Listener>
class CallbackBind : public Cb {
public:
    virtual UniquePtr<Cb> Clone() const;
};

// src: PC_PDB_2019 0x1425d6010
template <class Cb, class Listener>
UniquePtr<Cb> CallbackBind<Cb, Listener>::Clone() const {
    return _impl::UniquePtrFactory::StaticCast<Cb, CallbackBind<Cb, Listener> >(
        CallbackFactory::Create<CallbackBind<Cb, Listener>, const CallbackBind<Cb, Listener>&>(*this));
}

template UniquePtr<Callback<UniquePtr<UgcContent>, HttpResponseInfo> >
CallbackBind<Callback<UniquePtr<UgcContent>, HttpResponseInfo>, BSPlatform::BSCreationClubManager>::Clone() const;

}
}   // namespace f4m_1425d6010

// @f4 0x1425d6070
namespace f4m_1425d6070 {
namespace BSPlatform {
class BSCreationClubManager;
}

namespace bnet {

class UgcCreationResult;
class HttpResponseInfo;

template <class T>
class UniquePtr {
public:
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* m_ptr;
    void (*m_deleter)(T*);
};

template <class A, class B>
class Callback {
public:
    virtual UniquePtr<Callback<A, B> > Clone() const = 0;
};

namespace _impl {
class UniquePtrFactory {
public:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& src);
};
}

class CallbackFactory {
public:
    template <class T, class Arg>
    static UniquePtr<T> Create(Arg arg);
};

template <class Cb, class Listener>
class CallbackBind : public Cb {
public:
    virtual UniquePtr<Cb> Clone() const;
};

// src: PC_PDB_2019 0x1425d6070
template <class Cb, class Listener>
UniquePtr<Cb> CallbackBind<Cb, Listener>::Clone() const {
    return _impl::UniquePtrFactory::StaticCast<Cb, CallbackBind<Cb, Listener> >(
        CallbackFactory::Create<CallbackBind<Cb, Listener>, const CallbackBind<Cb, Listener>&>(*this));
}

template UniquePtr<Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo> >
CallbackBind<Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo>, BSPlatform::BSCreationClubManager>::Clone() const;

}
}   // namespace f4m_1425d6070

// @f4 0x1425d60d0
namespace f4m_1425d60d0 {
class CallbackBind_1425d60d0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425910b0
{
public:
    ~FUN_1425910b0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1425d60d0Ptr
{
public:
    ~CallbackBind_1425d60d0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1425d60d0* m_ptr;
    void (*m_deleter)(CallbackBind_1425d60d0*);
};

CallbackBind_1425d60d0Ptr FUN_1425ccc30(const CallbackBind_1425d60d0& source);
FUN_1425910b0 FUN_1425ce2a0(CallbackBind_1425d60d0Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1425d60d0.
class CallbackBind_1425d60d0
{
public:
    virtual FUN_1425910b0 Clone() const;
};

// src: PC_PDB_2019 0x1425d60d0
FUN_1425910b0 CallbackBind_1425d60d0::Clone() const
{
    return FUN_1425ce2a0(FUN_1425ccc30(*this));
}
}   // namespace f4m_1425d60d0

// @f4 0x1425d6130
namespace f4m_1425d6130 {
class CallbackBind_1425d6130;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425910f0
{
public:
    ~FUN_1425910f0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1425d6130Ptr
{
public:
    ~CallbackBind_1425d6130Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1425d6130* m_ptr;
    void (*m_deleter)(CallbackBind_1425d6130*);
};

CallbackBind_1425d6130Ptr FUN_1425ccd60(const CallbackBind_1425d6130& source);
FUN_1425910f0 FUN_1425ce300(CallbackBind_1425d6130Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1425d6130.
class CallbackBind_1425d6130
{
public:
    virtual FUN_1425910f0 Clone() const;
};

// src: PC_PDB_2019 0x1425d6130
FUN_1425910f0 CallbackBind_1425d6130::Clone() const
{
    return FUN_1425ce300(FUN_1425ccd60(*this));
}
}   // namespace f4m_1425d6130

// @f4 0x1425d61c0
namespace f4m_1425d61c0 {
// The block whose pointer field at offset 0x28 this accessor reads.
struct OwnedBlockN {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

// Returns the pointer stored at offset 0x28 of the block.
void* FUN_1425d61c0(OwnedBlockN* self)
{
    return self->unk28;
}
}   // namespace f4m_1425d61c0

// @f4 0x1425d61d0
namespace f4m_1425d61d0 {
// The block whose pointer field at offset 0x28 this accessor reads.
struct OwnedBlockO {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

// Returns the pointer stored at offset 0x28 of the block.
void* FUN_1425d61d0(OwnedBlockO* self)
{
    return self->unk28;
}
}   // namespace f4m_1425d61d0

// @f4 0x1425d61e0
namespace f4m_1425d61e0 {
struct CallbackView1425d61e0
{
    void *field00;
    void *field08;
    void *field10;
    void *field18;
    void *field20;
    void *value;
};

void *FUN_1425d61e0(const CallbackView1425d61e0 *callback)
{
    return callback->value;
}
}   // namespace f4m_1425d61e0

// @f4 0x1425d61f0
namespace f4m_1425d61f0 {
struct Holder {
    void *unk000;   // +0x00
};

void *FUN_1425d61f0(Holder *self)
{
    return self->unk000;
}
}   // namespace f4m_1425d61f0

// @f4 0x1425d6200
namespace f4m_1425d6200 {
// A two-pointer cursor handed back to the caller.
struct Cursor
{
    void* first;
    void* second;
};

// A large owner object: a current entry pointer at 0x3BF0, a limit at 0x3BF8,
// a value pointer at 0x3C08 and an inline sentinel at 0x3C10.
class CursorOwner;

// Builds a cursor: the first field is the current entry, or the inline
// sentinel when the current entry is the end marker.
Cursor* FUN_1425d6200(CursorOwner* self, Cursor* out)
{
    unsigned char* base = (unsigned char*)self;
    void* current = *(void**)(base + 0x3BF0);
    void* value = *(void**)(base + 0x3C08);
    if (current == *(void**)(base + 0x3BF8))
        current = base + 0x3C10;
    out->first = current;
    out->second = value;
    return out;
}
}   // namespace f4m_1425d6200

// @f4 0x1425d6230
namespace f4m_1425d6230 {
// Answers the block's secondary link.
void* FUN_1425d6230(void** block)
{
    return block[1];
}
}   // namespace f4m_1425d6230

// @f4 0x1425d6240
namespace f4m_1425d6240 {
// Answers the block's secondary link.
void* FUN_1425d6240(void** block)
{
    return block[1];
}
}   // namespace f4m_1425d6240

// @f4 0x1425d6250
namespace f4m_1425d6250 {
// Answers the block's secondary link.
void* FUN_1425d6250(void** block)
{
    return block[1];
}
}   // namespace f4m_1425d6250

// @f4 0x1425d6260
namespace f4m_1425d6260 {
struct Holder;

Holder *FUN_1425d6260(Holder *self)
{
    return self;
}
}   // namespace f4m_1425d6260

// @f4 0x1425d6270
namespace f4m_1425d6270 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* FUN_1425d6270(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_1425d6270

// @f4 0x1425d6280
namespace f4m_1425d6280 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* FUN_1425d6280(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_1425d6280

// @f4 0x1425d6290
namespace f4m_1425d6290 {
// Returns the address of the member block at +0x30 of an object whose type is not known yet.
void* FUN_1425d6290(void* object)
{
    return static_cast<uint8_t*>(object) + 0x30;
}
}   // namespace f4m_1425d6290

// @f4 0x1425d62a0
namespace f4m_1425d62a0 {
struct Obj {
    char m_pad_0x0[0x238];
    int m_value;
};

int FUN_1425d62a0(Obj* self) { return self->m_value; }
}   // namespace f4m_1425d62a0

// @f4 0x1425d62b0
namespace f4m_1425d62b0 {
struct Obj {
    char m_pad_0x0[0x270];
    int m_value;
};

int FUN_1425d62b0(Obj* self) { return self->m_value; }
}   // namespace f4m_1425d62b0

// @f4 0x1425d62c0
namespace f4m_1425d62c0 {
// bool BSTArray<bnet::VCCS::Fulfillment::EntitlementId, BSTArrayHeapAllocator>::InitialReserve(unsigned int aiReserveSize)
// src: PC_PDB_2019 0x1425d62c0
bool FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t reserveSize, uint32_t itemSize); // BSTArrayBase::InitialReserve

// The functor as a scoped object. The game keeps an unwind state for it (probably its unmodelled virtual destructor,
// see BSTArray.h); a destructor whose only store is dead reproduces that without emitting any code.
struct Functor_1425d62c0
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor;
    Functor_1425d62c0(BSTArrayHeapAllocator* allocator) : functor(allocator) {}
    ~Functor_1425d62c0() { functor.allocator = 0; }
};

struct Array_1425d62c0
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    bool FUN_1425d62c0(uint32_t reserveSize);
};

bool Array_1425d62c0::FUN_1425d62c0(uint32_t reserveSize)
{
    Functor_1425d62c0 f(&allocator);
    return FUN_141b10d50(&base, f.functor, reserveSize, 8);
}
}   // namespace f4m_1425d62c0

// @f4 0x1425d6320
namespace f4m_1425d6320 {
// FUN_1425d6320: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_1425d6320 {
    Result_1425d6320();
    Result_1425d6320(const Result_1425d6320& a_other);

    uint64_t unk00;  // 00
};

class Object_1425d6320 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_1425d6320 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_1425d6320 FUN_1425d6320(void* a_arg1, void* a_arg2);
};

Result_1425d6320 Object_1425d6320::FUN_1425d6320(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_1425d6320

// @f4 0x1425d6340
namespace f4m_1425d6340 {
// FUN_1425d6340: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_1425d6340 {
    Result_1425d6340();
    Result_1425d6340(const Result_1425d6340& a_other);

    uint64_t unk00;  // 00
};

class Object_1425d6340 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_1425d6340 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_1425d6340 FUN_1425d6340(void* a_arg1, void* a_arg2);
};

Result_1425d6340 Object_1425d6340::FUN_1425d6340(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_1425d6340

// @f4 0x1425d6360
namespace f4m_1425d6360 {
// FUN_1425d6360: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_1425d6360 {
    Result_1425d6360();
    Result_1425d6360(const Result_1425d6360& a_other);

    uint64_t unk00;  // 00
};

class Object_1425d6360 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_1425d6360 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_1425d6360 FUN_1425d6360(void* a_arg1, void* a_arg2);
};

Result_1425d6360 Object_1425d6360::FUN_1425d6360(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_1425d6360

// @f4 0x1425d6380
namespace f4m_1425d6380 {
namespace BSPlatform { class BSCreationClubManager; }
namespace bnet_std { struct void_t {}; }
namespace bnet {
class HttpResponseInfo;
namespace _impl {
template <class T> class StdAllocator {};
template <class T, int N, int G, class A> class FixedVector {};
}
template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);
    ~UniquePtr() {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = 0;
    }
    T* m_ptr;
    Deleter m_deleter;
};
namespace _impl {
struct UniquePtrFactory {
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& p);
};
}
class CallbackFactory {
public:
    template <class T, class A>
    static UniquePtr<T> Create(A&& arg);
};
class BaseCallback {
public:
    virtual ~BaseCallback();
};
template <class T, class S>
class Callback : public BaseCallback {
public:
    uint64_t unk08;
    uint64_t unk10;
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
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
};
template <class CB, class L>
class CallbackBind : public CB {
public:
    virtual UniquePtr<CB> MakePtr();
    L* m_listener;   // 458
    void* m_fct;     // 460
};
}

typedef bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> LegalCallback;
typedef bnet::CallbackBind<LegalCallback, BSPlatform::BSCreationClubManager> LegalCallbackBind;

// src: PC_PDB_2019 0x1425d6380
template <>
bnet::UniquePtr<LegalCallback> LegalCallbackBind::MakePtr() {
    return bnet::_impl::UniquePtrFactory::StaticCast<LegalCallback>(bnet::CallbackFactory::Create<LegalCallbackBind, LegalCallbackBind>(std::move(*this)));
}
}   // namespace f4m_1425d6380

// @f4 0x1425d63e0
namespace f4m_1425d63e0 {
namespace BSPlatform { class BSCreationClubManager; }
namespace bnet_std { struct void_t {}; }
namespace bnet {
class HttpResponseInfo;
namespace _impl {
template <class T> class StdAllocator {};
template <class T, int N, int G, class A> class FixedVector {};
}
template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);
    ~UniquePtr() {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = 0;
    }
    T* m_ptr;
    Deleter m_deleter;
};
namespace _impl {
struct UniquePtrFactory {
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& p);
};
}
class CallbackFactory {
public:
    template <class T, class A>
    static UniquePtr<T> Create(A&& arg);
};
class BaseCallback {
public:
    virtual ~BaseCallback();
};
template <class T, class S>
class Callback : public BaseCallback {
public:
    uint64_t unk08;
    uint64_t unk10;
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
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
};
template <class CB, class L>
class CallbackBind : public CB {
public:
    virtual UniquePtr<CB> MakePtr();
    L* m_listener;   // 458
    void* m_fct;     // 460
};
}

namespace bnet { class UgcContent; }
typedef bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcContent, 25, 1, bnet::_impl::StdAllocator<bnet::UgcContent> > >, bnet::HttpResponseInfo> LegalCallback;
typedef bnet::CallbackBind<LegalCallback, BSPlatform::BSCreationClubManager> LegalCallbackBind;

// src: PC_PDB_2019 0x1425d63e0
template <>
bnet::UniquePtr<LegalCallback> LegalCallbackBind::MakePtr() {
    return bnet::_impl::UniquePtrFactory::StaticCast<LegalCallback>(bnet::CallbackFactory::Create<LegalCallbackBind, LegalCallbackBind>(std::move(*this)));
}
}   // namespace f4m_1425d63e0

// @f4 0x1425d6440
namespace f4m_1425d6440 {
class CallbackBind_1425d6440;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425d3ab0
{
public:
    ~FUN_1425d3ab0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1425d6440Ptr
{
public:
    ~CallbackBind_1425d6440Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1425d6440* m_ptr;
    void (*m_deleter)(CallbackBind_1425d6440*);
};

CallbackBind_1425d6440Ptr FUN_1425cc6e0(CallbackBind_1425d6440& source);
FUN_1425d3ab0 FUN_1425ce0c0(CallbackBind_1425d6440Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1425d6440.
class CallbackBind_1425d6440
{
public:
    virtual FUN_1425d3ab0 MakePtr();
};

// src: PC_PDB_2019 0x1425d6440
FUN_1425d3ab0 CallbackBind_1425d6440::MakePtr()
{
    return FUN_1425ce0c0(FUN_1425cc6e0(*this));
}
}   // namespace f4m_1425d6440

// @f4 0x1425d64a0
namespace f4m_1425d64a0 {
class CallbackBind_1425d64a0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425d3af0
{
public:
    ~FUN_1425d3af0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1425d64a0Ptr
{
public:
    ~CallbackBind_1425d64a0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1425d64a0* m_ptr;
    void (*m_deleter)(CallbackBind_1425d64a0*);
};

CallbackBind_1425d64a0Ptr FUN_1425cc810(CallbackBind_1425d64a0& source);
FUN_1425d3af0 FUN_1425ce120(CallbackBind_1425d64a0Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1425d64a0.
class CallbackBind_1425d64a0
{
public:
    virtual FUN_1425d3af0 MakePtr();
};

// src: PC_PDB_2019 0x1425d64a0
FUN_1425d3af0 CallbackBind_1425d64a0::MakePtr()
{
    return FUN_1425ce120(FUN_1425cc810(*this));
}
}   // namespace f4m_1425d64a0

// @f4 0x1425d6500
namespace f4m_1425d6500 {
class CallbackBind_1425d6500;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425d3b30
{
public:
    ~FUN_1425d3b30();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1425d6500Ptr
{
public:
    ~CallbackBind_1425d6500Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1425d6500* m_ptr;
    void (*m_deleter)(CallbackBind_1425d6500*);
};

CallbackBind_1425d6500Ptr FUN_1425cc940(CallbackBind_1425d6500& source);
FUN_1425d3b30 FUN_1425ce180(CallbackBind_1425d6500Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1425d6500.
class CallbackBind_1425d6500
{
public:
    virtual FUN_1425d3b30 MakePtr();
};

// src: PC_PDB_2019 0x1425d6500
FUN_1425d3b30 CallbackBind_1425d6500::MakePtr()
{
    return FUN_1425ce180(FUN_1425cc940(*this));
}
}   // namespace f4m_1425d6500

// @f4 0x1425d6560
namespace f4m_1425d6560 {
namespace BSPlatform {
class BSCreationClubManager;
}

namespace bnet {

class UgcContent;
class HttpResponseInfo;

template <class T>
class UniquePtr {
public:
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* m_ptr;
    void (*m_deleter)(T*);
};

template <class A, class B>
class Callback {
public:
    virtual UniquePtr<Callback<A, B> > MakePtr() = 0;
};

namespace _impl {
class UniquePtrFactory {
public:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& src);
};
}

class CallbackFactory {
public:
    template <class T, class Arg>
    static UniquePtr<T> Create(Arg&& arg);
};

template <class Cb, class Listener>
class CallbackBind : public Cb {
public:
    virtual UniquePtr<Cb> MakePtr();
};

// src: PC_PDB_2019 0x1425d6560
template <class Cb, class Listener>
UniquePtr<Cb> CallbackBind<Cb, Listener>::MakePtr() {
    return _impl::UniquePtrFactory::StaticCast<Cb, CallbackBind<Cb, Listener> >(
        CallbackFactory::Create<CallbackBind<Cb, Listener>, CallbackBind<Cb, Listener> >(
            static_cast<CallbackBind<Cb, Listener>&&>(*this)));
}

template UniquePtr<Callback<UniquePtr<UgcContent>, HttpResponseInfo> >
CallbackBind<Callback<UniquePtr<UgcContent>, HttpResponseInfo>, BSPlatform::BSCreationClubManager>::MakePtr();

}
}   // namespace f4m_1425d6560

// @f4 0x1425d65c0
namespace f4m_1425d65c0 {
namespace BSPlatform {
class BSCreationClubManager;
}

namespace bnet {

class UgcCreationResult;
class HttpResponseInfo;

template <class T>
class UniquePtr {
public:
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* m_ptr;
    void (*m_deleter)(T*);
};

template <class A, class B>
class Callback {
public:
    virtual UniquePtr<Callback<A, B> > MakePtr() = 0;
};

namespace _impl {
class UniquePtrFactory {
public:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& src);
};
}

class CallbackFactory {
public:
    template <class T, class Arg>
    static UniquePtr<T> Create(Arg&& arg);
};

template <class Cb, class Listener>
class CallbackBind : public Cb {
public:
    virtual UniquePtr<Cb> MakePtr();
};

// src: PC_PDB_2019 0x1425d65c0
template <class Cb, class Listener>
UniquePtr<Cb> CallbackBind<Cb, Listener>::MakePtr() {
    return _impl::UniquePtrFactory::StaticCast<Cb, CallbackBind<Cb, Listener> >(
        CallbackFactory::Create<CallbackBind<Cb, Listener>, CallbackBind<Cb, Listener> >(
            static_cast<CallbackBind<Cb, Listener>&&>(*this)));
}

template UniquePtr<Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo> >
CallbackBind<Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo>, BSPlatform::BSCreationClubManager>::MakePtr();

}
}   // namespace f4m_1425d65c0

// @f4 0x1425d6620
namespace f4m_1425d6620 {
class CallbackBind_1425d6620;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425910b0
{
public:
    ~FUN_1425910b0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1425d6620Ptr
{
public:
    ~CallbackBind_1425d6620Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1425d6620* m_ptr;
    void (*m_deleter)(CallbackBind_1425d6620*);
};

CallbackBind_1425d6620Ptr FUN_1425cccd0(CallbackBind_1425d6620& source);
FUN_1425910b0 FUN_1425ce2a0(CallbackBind_1425d6620Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1425d6620.
class CallbackBind_1425d6620
{
public:
    virtual FUN_1425910b0 MakePtr();
};

// src: PC_PDB_2019 0x1425d6620
FUN_1425910b0 CallbackBind_1425d6620::MakePtr()
{
    return FUN_1425ce2a0(FUN_1425cccd0(*this));
}
}   // namespace f4m_1425d6620

// @f4 0x1425d6680
namespace f4m_1425d6680 {
class CallbackBind_1425d6680;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425910f0
{
public:
    ~FUN_1425910f0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1425d6680Ptr
{
public:
    ~CallbackBind_1425d6680Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1425d6680* m_ptr;
    void (*m_deleter)(CallbackBind_1425d6680*);
};

CallbackBind_1425d6680Ptr FUN_1425cce00(CallbackBind_1425d6680& source);
FUN_1425910f0 FUN_1425ce300(CallbackBind_1425d6680Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1425d6680.
class CallbackBind_1425d6680
{
public:
    virtual FUN_1425910f0 MakePtr();
};

// src: PC_PDB_2019 0x1425d6680
FUN_1425910f0 CallbackBind_1425d6680::MakePtr()
{
    return FUN_1425ce300(FUN_1425cce00(*this));
}
}   // namespace f4m_1425d6680

// @f4 0x1425d66e0
namespace f4m_1425d66e0 {
namespace bnet
{
namespace VCCS { namespace Wallet { struct Balance; } }

template <class U>
inline U&& Move(U& u) { return static_cast<U&&>(u); }

template <class T>
class UniquePtr
{
public:
    typedef void (*Deleter)(T*);

    T* Release() { T* p = m_ptr; m_ptr = 0; return p; }
    Deleter ReleaseDeleter() { Deleter d = m_deleter; m_deleter = 0; return d; }
    UniquePtr() : m_ptr(0), m_deleter(0) {}
    __forceinline void Take(UniquePtr& other)
    {
        auto takenDeleter = other.m_deleter;
        other.m_deleter = 0;
        m_deleter = takenDeleter;
        auto takenPtr = other.m_ptr;
        other.m_ptr = 0;
        m_ptr = takenPtr;
    }
    ~UniquePtr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }
    void Reset()
    {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = 0;
    }

    T* m_ptr;
    Deleter m_deleter;
};

struct HttpResponseInfo { char pad[0x420]; };

class BaseCallback
{
public:
    virtual ~BaseCallback();
};

template <class T, class S>
class Callback : public BaseCallback
{
public:
    T&& MoveData();

    uint64_t m_operationId;     // 0x08
    bool m_dataSet;             // 0x10
    T m_data;                   // 0x18
};

// src: PC_PDB_2019 0x1425d66e0
template <>
UniquePtr<VCCS::Wallet::Balance>&& Callback<UniquePtr<VCCS::Wallet::Balance>, HttpResponseInfo>::MoveData()
{
    if (!m_dataSet)
    {
        UniquePtr<VCCS::Wallet::Balance> old;
        old.Take(m_data);
        old.Reset();
    }
    return Move(m_data);
}
}
}   // namespace f4m_1425d66e0

// @f4 0x1425d6740
namespace f4m_1425d6740 {
// src: PC_PDB_2019 0x1425d6740
// A Bethesda.net callback object's data accessor: when no data has been set it first clears the owning pointer
// (pointer and custom deleter moved into a local, released through the deleter, destructor runs it once more on
// null), then returns a reference to the owned pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x10];
	bool dataSet;
	char pad2[7];
	DeleterPtrStub owned;
};

DeleterPtrStub *FUN_1425d6740(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace f4m_1425d6740

// @f4 0x1425d67a0
namespace f4m_1425d67a0 {
// src: PC_PDB_2019 0x1425d67a0
// A Bethesda.net callback object's data accessor: when no data has been set it first clears the owning pointer
// (pointer and custom deleter moved into a local, released through the deleter, destructor runs it once more on
// null), then returns a reference to the owned pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x10];
	bool dataSet;
	char pad2[7];
	DeleterPtrStub owned;
};

DeleterPtrStub *FUN_1425d67a0(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace f4m_1425d67a0

// @f4 0x1425d6840
namespace f4m_1425d6840 {
extern "C" void* DAT_142c176f8;
extern "C" void FUN_1425bfc00(void* self, void* ptr);

struct Cls_1425d6840 {
    void* data;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

extern "C" void FUN_1425d6840(uint8_t* self, void* ptr)
{
    Cls_1425d6840* sub = reinterpret_cast<Cls_1425d6840*>(self + 0x1ba0);
    void* p = ptr;
    sub->unk18 = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    sub->unk20 = 0;
    reinterpret_cast<void(__fastcall*)(void*)>(DAT_142c176f8)(sub);
    void* d = sub->data;
    sub->unk08 = d;
    FUN_1425bfc00(sub, p);
}
}   // namespace f4m_1425d6840

// @f4 0x1425d6890
namespace f4m_1425d6890 {
// FUN_1425d6890: 47 bytes.
// Lazy byte slot setter: the object carries a two-byte slot (value
// plus an initialized flag) at offset 0x1b9a. Once the slot has been
// initialized, the byte is written through the pointer the resolver
// FUN_142596590 returns for the slot; on first use the value and
// the flag are stored directly. Only the slot is modelled; the
// shared headers do not define the enclosing class yet.

struct LazyByteSlotObject
{
    char reserved[0x1b9a];
    unsigned char slotValue;
    unsigned char slotInitialized;
};

unsigned char* FUN_142596590(unsigned char* slot);

void FUN_1425d6890(LazyByteSlotObject* object, unsigned char value)
{
    unsigned char* slot = &object->slotValue;
    if (slot[1])
    {
        *FUN_142596590(slot) = value;
    }
    else
    {
        slot[0] = value;
        slot[1] = 1;
    }
}
}   // namespace f4m_1425d6890

// @f4 0x1425d68c0
namespace f4m_1425d68c0 {
// FUN_1425d68c0: 47 bytes.
// Lazy byte slot setter: the object carries a two-byte slot (value
// plus an initialized flag) at offset 0x1250. Once the slot has been
// initialized, the byte is written through the pointer the resolver
// FUN_142596590 returns for the slot; on first use the value and
// the flag are stored directly. Only the slot is modelled; the
// shared headers do not define the enclosing class yet.

struct LazyByteSlotObject
{
    char reserved[0x1250];
    unsigned char slotValue;
    unsigned char slotInitialized;
};

unsigned char* FUN_142596590(unsigned char* slot);

void FUN_1425d68c0(LazyByteSlotObject* object, unsigned char value)
{
    unsigned char* slot = &object->slotValue;
    if (slot[1])
    {
        *FUN_142596590(slot) = value;
    }
    else
    {
        slot[0] = value;
        slot[1] = 1;
    }
}
}   // namespace f4m_1425d68c0

// @f4 0x1425d68f0
namespace f4m_1425d68f0 {
// FUN_1425d68f0: 47 bytes.
// Lazy byte slot setter: the object carries a two-byte slot (value
// plus an initialized flag) at offset 0x1b9c. Once the slot has been
// initialized, the byte is written through the pointer the resolver
// FUN_142596590 returns for the slot; on first use the value and
// the flag are stored directly. Only the slot is modelled; the
// shared headers do not define the enclosing class yet.

struct LazyByteSlotObject
{
    char reserved[0x1b9c];
    unsigned char slotValue;
    unsigned char slotInitialized;
};

unsigned char* FUN_142596590(unsigned char* slot);

void FUN_1425d68f0(LazyByteSlotObject* object, unsigned char value)
{
    unsigned char* slot = &object->slotValue;
    if (slot[1])
    {
        *FUN_142596590(slot) = value;
    }
    else
    {
        slot[0] = value;
        slot[1] = 1;
    }
}
}   // namespace f4m_1425d68f0

// @f4 0x1425d6920
namespace f4m_1425d6920 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_143048938;
extern void FUN_141b0f450(char* scratch, int* flag);
extern void* FUN_141b0efd0(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* FUN_1425d6920(FuncImpl* dest);
};

FuncImpl* FuncImpl::FUN_1425d6920(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_143048938;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1425d6920

// @f4 0x1425d69a0
namespace f4m_1425d69a0 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_143048af8;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* FUN_1425d69a0(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_143048af8;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_1425d69a0

// @f4 0x1425d6a10
namespace f4m_1425d6a10 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_1430489f8;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* FUN_1425d6a10(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_1430489f8;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_1425d6a10

// @f4 0x1425d6a80
namespace f4m_1425d6a80 {
// src: PC_PDB_2019 0x1425d6a80

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager {
public:
    void* Allocate(unsigned __int64 size, unsigned int alignment, bool aligned);   // 0x141b0efd0
    static MemoryManager* GetInstance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return (MemoryManager*)DAT_1438cc980;
    }

protected:
    static void UpdateInitState(char* manager, unsigned int* state);                 // 0x141b0f450
};

namespace std {
__declspec(dllimport, noreturn) void _Xbad_alloc();
}

// std::function storage as VC2012 lays it out: the local space, then the pointer to the implementation.
struct FuncBase_1425d6a80 {
    virtual FuncBase_1425d6a80* Copy(void* where) = 0;
    virtual void Delete(bool deallocate) = 0;
};

struct FunctionBase_1425d6a80 {
    FunctionBase_1425d6a80() {}
    ~FunctionBase_1425d6a80()
    {
        if (impl != 0) {
            impl->Delete(!Local());
            impl = 0;
        }
    }

    void Set(FuncBase_1425d6a80* value)
    {
        impl = value;
    }
    bool Local() const
    {
        return (void*)impl == (void*)&space;
    }
    void Reset(const FunctionBase_1425d6a80& right)
    {
        if (right.impl == 0)
            Set(0);
        else if (right.Local())
            Set(right.impl->Copy((void*)&space));
        else
            Set(right.impl->Copy(0));
    }

    void* space[3];
    FuncBase_1425d6a80* impl;
};

struct Function_1425d6a80 : FunctionBase_1425d6a80 {
    Function_1425d6a80(const Function_1425d6a80& right)
    {
        Reset(right);
    }
};

struct Lambda_1425d6a80 {
    Function_1425d6a80 next;
    unsigned __int64 value;
};


struct Callable_1425d6a80 {
    Lambda_1425d6a80 callee;
};

struct Allocator_1425d6a80 {
    void* allocate(unsigned __int64 count)
    {
        void* ptr = MemoryManager::GetInstance()->Allocate(count * 0x38, 0, false);
        if (ptr == 0)
            std::_Xbad_alloc();
        return ptr;
    }
};

struct ImplBase_1425d6a80 {
    ImplBase_1425d6a80() {}
    virtual ~ImplBase_1425d6a80();
};

struct FuncImpl_1425d6a80 : ImplBase_1425d6a80 {
    FuncImpl_1425d6a80(Callable_1425d6a80&& value, const Allocator_1425d6a80& al = Allocator_1425d6a80()) : callee(static_cast<Callable_1425d6a80&&>(value)), alloc(al) {}

    virtual ~FuncImpl_1425d6a80();

    Callable_1425d6a80 callee;
    Allocator_1425d6a80 alloc;
};

void* FUN_1425d6a80(FuncImpl_1425d6a80* self, void* where)
{
    if (where == 0)
        where = self->alloc.allocate(1);
    ::new (where) FuncImpl_1425d6a80(static_cast<Callable_1425d6a80&&>(self->callee));
    return where;
}
}   // namespace f4m_1425d6a80

// @f4 0x1425d6b40
namespace f4m_1425d6b40 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_143048bb8;
extern void FUN_141b0f450(char* scratch, int* flag);
extern void* FUN_141b0efd0(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* FUN_1425d6b40(FuncImpl* dest);
};

FuncImpl* FuncImpl::FUN_1425d6b40(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_143048bb8;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1425d6b40

// @f4 0x1425d6bc0
namespace f4m_1425d6bc0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_143048c38;
extern void FUN_141b0f450(char* scratch, int* flag);
extern void* FUN_141b0efd0(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* FUN_1425d6bc0(FuncImpl* dest);
};

FuncImpl* FuncImpl::FUN_1425d6bc0(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_143048c38;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1425d6bc0

// @f4 0x1425d6c40
namespace f4m_1425d6c40 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_143048b78;
extern void FUN_141b0f450(char* scratch, int* flag);
extern void* FUN_141b0efd0(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* FUN_1425d6c40(FuncImpl* dest);
};

FuncImpl* FuncImpl::FUN_1425d6c40(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_143048b78;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1425d6c40

// @f4 0x1425d6cc0
namespace f4m_1425d6cc0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_143048d38;
extern void FUN_141b0f450(char* scratch, int* flag);
extern void* FUN_141b0efd0(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* FUN_1425d6cc0(FuncImpl* dest);
};

FuncImpl* FuncImpl::FUN_1425d6cc0(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_143048d38;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1425d6cc0

// @f4 0x1425d6d40
namespace f4m_1425d6d40 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_143048a38;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* FUN_1425d6d40(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_143048a38;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_1425d6d40

// @f4 0x1425d6db0
namespace f4m_1425d6db0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_143048b38;
extern void FUN_141b0f450(char* scratch, int* flag);
extern void* FUN_141b0efd0(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* FUN_1425d6db0(FuncImpl* dest);
};

FuncImpl* FuncImpl::FUN_1425d6db0(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_143048b38;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1425d6db0

// @f4 0x1425d6e30
namespace f4m_1425d6e30 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_143048ab8;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* FUN_1425d6e30(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_143048ab8;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_1425d6e30

// @f4 0x1425d6ea0
namespace f4m_1425d6ea0 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_143048a78;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* FUN_1425d6ea0(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_143048a78;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_1425d6ea0

// @f4 0x1425d6f10
namespace f4m_1425d6f10 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_143048978;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* FUN_1425d6f10(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_143048978;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_1425d6f10

// @f4 0x1425d6f80
namespace f4m_1425d6f80 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_143048d78;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* FUN_1425d6f80(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_143048d78;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_1425d6f80

// @f4 0x1425d6ff0
namespace f4m_1425d6ff0 {
// Stand-in for the block this routine fills in: a vtable pointer and one payload word.
struct CopyableBlock {
    void* vtable;
    void* payload;
};

extern char DAT_143048db8;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b0f450(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* FUN_1425d6ff0(CopyableBlock* source, CopyableBlock* where) {
    if (where == nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        where = static_cast<CopyableBlock*>(FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false));
        if (where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    where->vtable = &DAT_143048db8;
    where->payload = source->payload;
    return where;
}
}   // namespace f4m_1425d6ff0
