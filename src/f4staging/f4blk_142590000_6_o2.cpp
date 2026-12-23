// src/f4staging/f4blk_142590000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <vector>
#include <intrin.h>

// @f4 0x142596030
namespace f4m_142596030 {
namespace BSPlatform {
class BSModsManager;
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

// src: PC_PDB_2019 0x142596030
template <class Cb, class Listener>
UniquePtr<Cb> CallbackBind<Cb, Listener>::Clone() const {
    return _impl::UniquePtrFactory::StaticCast<Cb, CallbackBind<Cb, Listener> >(
        CallbackFactory::Create<CallbackBind<Cb, Listener>, const CallbackBind<Cb, Listener>&>(*this));
}

template UniquePtr<Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo> >
CallbackBind<Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo>, BSPlatform::BSModsManager>::Clone() const;

}
}   // namespace f4m_142596030

// @f4 0x142596090
namespace f4m_142596090 {
class CallbackBind_142596090;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425910b0
{
public:
    ~FUN_1425910b0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142596090Ptr
{
public:
    ~CallbackBind_142596090Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142596090* m_ptr;
    void (*m_deleter)(CallbackBind_142596090*);
};

CallbackBind_142596090Ptr FUN_142586bd0(const CallbackBind_142596090& source);
FUN_1425910b0 FUN_142588820(CallbackBind_142596090Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142596090.
class CallbackBind_142596090
{
public:
    virtual FUN_1425910b0 Clone() const;
};

// src: PC_PDB_2019 0x142596090
FUN_1425910b0 CallbackBind_142596090::Clone() const
{
    return FUN_142588820(FUN_142586bd0(*this));
}
}   // namespace f4m_142596090

// @f4 0x1425960f0
namespace f4m_1425960f0 {
class CallbackBind_1425960f0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425910f0
{
public:
    ~FUN_1425910f0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1425960f0Ptr
{
public:
    ~CallbackBind_1425960f0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1425960f0* m_ptr;
    void (*m_deleter)(CallbackBind_1425960f0*);
};

CallbackBind_1425960f0Ptr FUN_142586d00(const CallbackBind_1425960f0& source);
FUN_1425910f0 FUN_142588880(CallbackBind_1425960f0Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1425960f0.
class CallbackBind_1425960f0
{
public:
    virtual FUN_1425910f0 Clone() const;
};

// src: PC_PDB_2019 0x1425960f0
FUN_1425910f0 CallbackBind_1425960f0::Clone() const
{
    return FUN_142588880(FUN_142586d00(*this));
}
}   // namespace f4m_1425960f0

// @f4 0x142596150
namespace f4m_142596150 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
    struct _Container_base0 {
        __declspec(dllimport) void _Orphan_all();
    };
}

extern void (*DAT_1465a34c0)(void* ptr);

struct VecMember_142596150 : std::_Container_base0 {
    void* ptr;
    void* last;
    void* end;
};
struct Elem_142596150 {
    VecMember_142596150 vec;
    uint8_t post[0x48];
};

struct DynArray_142596150;
extern void FUN_142598b60(DynArray_142596150* self, size_t count);
extern void FUN_14259a6f0(DynArray_142596150* self, const Elem_142596150& val);

struct DynArray_142596150 {
    Elem_142596150* m_first;
    Elem_142596150* m_last;
    Elem_142596150* m_end;
    size_t m_inlineSize;
    Elem_142596150 m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray_142596150::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0x2aaaaaaaaaaaaaaULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_142598b60(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        FUN_14259a6f0(this, m_inlineBuf[i]);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        if (m_inlineBuf[i].vec.ptr) {
            m_inlineBuf[i].vec._Orphan_all();
            DAT_1465a34c0(m_inlineBuf[i].vec.ptr);
            m_inlineBuf[i].vec.ptr = 0;
            m_inlineBuf[i].vec.last = 0;
            m_inlineBuf[i].vec.end = 0;
        }
    }
}
}   // namespace f4m_142596150

// @f4 0x142596240
namespace f4m_142596240 {
struct _142596240_Holder {
    uint32_t* myfirst;
    uint32_t* mylast;
    uint32_t* myend;
    size_t count;
    uint32_t items[1];

    // src: reasoned name
    void ReserveAndCopy(size_t cap);
};


extern "C" void __fastcall FUN_142598c40(_142596240_Holder* self, size_t n);
extern "C" void __fastcall FUN_142598e00(_142596240_Holder* self, size_t n);

// Reserves vector capacity and appends each stored item into the buffer.
void _142596240_Holder::ReserveAndCopy(size_t cap) {
    if ((size_t)(myend - myfirst) < cap) {
        if (cap > 0x3fffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_142598c40(this, cap);
    }
    for (size_t i = 0; i < count; ++i) {
        const uint32_t* ptr = &items[i];
        uint32_t* last = mylast;
        if (ptr < last && myfirst <= ptr) {
            size_t off = ptr - myfirst;
            if (last == myend) {
                FUN_142598e00(this, 1);
            }
            if (mylast) {
                *mylast = myfirst[off];
            }
        } else {
            if (last == myend) {
                FUN_142598e00(this, 1);
            }
            if (mylast) {
                *mylast = *ptr;
            }
        }
        ++mylast;
    }
}
}   // namespace f4m_142596240

// @f4 0x142596330
namespace f4m_142596330 {
// The optional value: a flag in its second byte.
struct Optional
{
    unsigned char pad00;
    unsigned char hasData;  // 0x01
};

extern "C" bool FUN_14259b540(const char* expression, const char* message,
                              const char* file, uint32_t line);

static const char* const kExpression = "HasData()";
static const char* const kMessage = "Optional did not have valid data, fix the implementation!";
static const char* const kFile = "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\Optional.h";

// Asserts that the optional still holds data, then clears the flag.
extern "C" void FUN_142596330(Optional* self)
{
    if (self->hasData == 0)
    {
        if (FUN_14259b540(kExpression, kMessage, kFile, 0x156))
            __debugbreak();
    }

    if (self->hasData == 0)
    {
        if (FUN_14259b540(kExpression, kMessage, kFile, 0x142))
            __debugbreak();
    }

    if (self->hasData == 0)
    {
        if (FUN_14259b540(kExpression, kMessage, kFile, 0x147))
            __debugbreak();
    }

    self->hasData = 0;
}
}   // namespace f4m_142596330

// @f4 0x142596440
namespace f4m_142596440 {
// Accessor for the callback object (RTTI: bnet::Callback<bnet_std::void_t,
// bnet::HttpResponseInfo>, virtual slot 3): returns the pointer held at offset 0x18.
class Unk142596440 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* FUN_142596440();
};

void* Unk142596440::FUN_142596440() {
    return unk18;
}
}   // namespace f4m_142596440

// @f4 0x142596450
namespace f4m_142596450 {
// The object whose pointer field this accessor returns.
struct LinkedObject {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

// Return the pointer stored at offset 0x28 of the object.
void* FUN_142596450(LinkedObject* self)
{
    return self->unk28;
}
}   // namespace f4m_142596450

// @f4 0x142596460
namespace f4m_142596460 {
// A linked node whose forward link sits at offset 0x28.
struct LinkedObjectB {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

// Returns the node's link field.
void* FUN_142596460(LinkedObjectB* self)
{
    return self->unk28;
}
}   // namespace f4m_142596460

// @f4 0x142596470
namespace f4m_142596470 {
struct Getter142596470 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* value28;
};

void* FUN_142596470(Getter142596470* self) {
    return self->value28;
}
}   // namespace f4m_142596470

// @f4 0x142596480
namespace f4m_142596480 {
struct Getter142596480 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* value28;
};

void* FUN_142596480(Getter142596480* self) {
    return self->value28;
}
}   // namespace f4m_142596480

// @f4 0x142596490
namespace f4m_142596490 {
struct Getter142596490 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* value28;
};

void* FUN_142596490(Getter142596490* self) {
    return self->value28;
}
}   // namespace f4m_142596490

// @f4 0x1425964a0
namespace f4m_1425964a0 {
struct Getter1425964a0 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* value28;
};

void* FUN_1425964a0(Getter1425964a0* self) {
    return self->value28;
}
}   // namespace f4m_1425964a0

// @f4 0x1425964b0
namespace f4m_1425964b0 {
struct Getter1425964b0 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* value28;
};

void* FUN_1425964b0(Getter1425964b0* self) {
    return self->value28;
}
}   // namespace f4m_1425964b0

// @f4 0x1425964c0
namespace f4m_1425964c0 {
// src: RTTI (bnet::Callback<...> virtual slot); returns the member at offset 0x28.

struct UgcPagedContentListCallback_1425964c0 {
    void* m_vftable;   // 0x00
    void* m_state;     // 0x08
    void* m_request;   // 0x10
    void* m_owner;     // 0x18
    void* m_context;   // 0x20
    void* m_result;    // 0x28
};

void* FUN_1425964c0(UgcPagedContentListCallback_1425964c0* self) {
    return self->m_result;
}
}   // namespace f4m_1425964c0

// @f4 0x1425964d0
namespace f4m_1425964d0 {
// src: reasoned name: accessor returning the pointer stored at offset 0x08.

struct UgcPagedContentListCallback_1425964d0 {
    void* m_vftable;  // 0x00
    void* m_value;    // 0x08
};

void* FUN_1425964d0(UgcPagedContentListCallback_1425964d0* self) {
    return self->m_value;
}
}   // namespace f4m_1425964d0

// @f4 0x1425964e0
namespace f4m_1425964e0 {
// src: reasoned name: accessor returning the pointer stored at offset 0x08.

struct UgcPagedContentListCallback_1425964e0 {
    void* m_vftable;  // 0x00
    void* m_value;    // 0x08
};

void* FUN_1425964e0(UgcPagedContentListCallback_1425964e0* self) {
    return self->m_value;
}
}   // namespace f4m_1425964e0

// @f4 0x1425964f0
namespace f4m_1425964f0 {
// src: reasoned name: accessor returning the pointer stored at offset 0x08.

struct UgcPagedContentListCallback_1425964f0 {
    void* m_vftable;  // 0x00
    void* m_value;    // 0x08
};

void* FUN_1425964f0(UgcPagedContentListCallback_1425964f0* self) {
    return self->m_value;
}
}   // namespace f4m_1425964f0

// @f4 0x142596500
namespace f4m_142596500 {
// src: reasoned name: accessor returning the pointer stored at offset 0x08.

struct UgcPagedContentListCallback_142596500 {
    void* m_vftable;  // 0x00
    void* m_value;    // 0x08
};

void* FUN_142596500(UgcPagedContentListCallback_142596500* self) {
    return self->m_value;
}
}   // namespace f4m_142596500

// @f4 0x142596510
namespace f4m_142596510 {
// src: reasoned name: accessor returning the pointer stored at offset 0x08.

struct UgcPagedContentListCallback_142596510 {
    void* m_vftable;  // 0x00
    void* m_value;    // 0x08
};

void* FUN_142596510(UgcPagedContentListCallback_142596510* self) {
    return self->m_value;
}
}   // namespace f4m_142596510

// @f4 0x142596520
namespace f4m_142596520 {
// src: reasoned name: accessor returning the pointer stored at offset 0x08.

struct UgcPagedContentListCallback_142596520 {
    void* m_vftable;  // 0x00
    void* m_value;    // 0x08
};

void* FUN_142596520(UgcPagedContentListCallback_142596520* self) {
    return self->m_value;
}
}   // namespace f4m_142596520

// @f4 0x142596530
namespace f4m_142596530 {
// src: reasoned name: accessor returning the pointer stored at offset 0x08.

struct UgcPagedContentListCallback_142596530 {
    void* m_vftable;  // 0x00
    void* m_value;    // 0x08
};

void* FUN_142596530(UgcPagedContentListCallback_142596530* self) {
    return self->m_value;
}
}   // namespace f4m_142596530

// @f4 0x142596540
namespace f4m_142596540 {
// src: reasoned name: accessor returning the pointer stored at offset 0x08.

struct UgcPagedContentListCallback_142596540 {
    void* m_vftable;  // 0x00
    void* m_value;    // 0x08
};

void* FUN_142596540(UgcPagedContentListCallback_142596540* self) {
    return self->m_value;
}
}   // namespace f4m_142596540

// @f4 0x142596550
namespace f4m_142596550 {
// Stand-in for the object this getter reads; only the first two pointer
// slots are known so far.
struct Unk142596550 {
    void* unk00;
    void* unk08;
};

// Returns the pointer stored in the object's second slot.
void* FUN_142596550(Unk142596550* obj) {
    return obj->unk08;
}
}   // namespace f4m_142596550

// @f4 0x142596560
namespace f4m_142596560 {
// src: reasoned name: accessor returning the pointer stored at offset 0x18.

struct Callback_142596560 {
    void* m_vftable;  // 0x00
    void* m_field08;  // 0x08
    void* m_field10;  // 0x10
    void* m_owner;  // 0x18
};

void* FUN_142596560(Callback_142596560* self) {
    return self->m_owner;
}
}   // namespace f4m_142596560

// @f4 0x142596570
namespace f4m_142596570 {
// src: reasoned name
struct Item {
    char unknown000[1];
};

// Two item pointers and inline storage.  src: reasoned name
struct Slots {
    char unknown000[0x2f0];
    Item* first;
    char unknown2f8[0x8];
    Item* other;
    char unknown308[0x8];
    Item storage;

    Item* FUN_142596570();
};

// The first item, or the inline storage when both pointers agree.
Item* Slots::FUN_142596570()
{
    return other != first ? first : &storage;
}
}   // namespace f4m_142596570

// @f4 0x142596590
namespace f4m_142596590 {
extern const char DAT_143037160[];
extern const char DAT_1430370d0[];
bool FUN_14259b540(const char* expression, const char* file, const char* function, int32_t line);

struct OptionalValue {
    OptionalValue* FUN_142596590();

    uint8_t unk00;
    bool hasData;
};

// Asserts the value is present (twice, from two inlined accessors).
OptionalValue* OptionalValue::FUN_142596590() {
    if (!hasData && FUN_14259b540("HasData()", DAT_143037160, DAT_1430370d0, 0x142)) {
        __debugbreak();
    }
    if (!hasData && FUN_14259b540("HasData()", DAT_143037160, DAT_1430370d0, 0x147)) {
        __debugbreak();
    }
    return this;
}
}   // namespace f4m_142596590

// @f4 0x142596600
namespace f4m_142596600 {
extern char DAT_1430370d0;
extern char DAT_143037160;
extern char DAT_1431a1a40;

bool FUN_14259b540(const char* expression, const char* file, const char* message, int line);

struct DataHolder_142596600 {
    uint8_t unk00;
    uint8_t hasData;
};

DataHolder_142596600* FUN_142596600(DataHolder_142596600* holder)
{
    if (holder->hasData == 0) {
        if (FUN_14259b540("HasData()", &DAT_143037160, &DAT_1430370d0, 0x147)) {
            __debugbreak();
        }
    }
    return holder;
}
}   // namespace f4m_142596600

// @f4 0x1425967e0
namespace f4m_1425967e0 {
// FUN_1425967e0: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_1425967e0 {
    Result_1425967e0();
    Result_1425967e0(const Result_1425967e0& a_other);

    uint64_t unk00;  // 00
};

class Object_1425967e0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_1425967e0 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_1425967e0 FUN_1425967e0(void* a_arg1, void* a_arg2);
};

Result_1425967e0 Object_1425967e0::FUN_1425967e0(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_1425967e0

// @f4 0x142596800
namespace f4m_142596800 {
// FUN_142596800: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_142596800 {
    Result_142596800();
    Result_142596800(const Result_142596800& a_other);

    uint64_t unk00;  // 00
};

class Object_142596800 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_142596800 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_142596800 FUN_142596800(void* a_arg1, void* a_arg2);
};

Result_142596800 Object_142596800::FUN_142596800(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_142596800

// @f4 0x142596820
namespace f4m_142596820 {
// Virtual interface of the HTTP response callback; slots 0 to 4 are implemented elsewhere.
class HttpResponseCallback {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* first, void* second, void* third, int flags) = 0;
    virtual void* FUN_142596820(void* first, void* second, void* third);
};

void* HttpResponseCallback::FUN_142596820(void* first, void* second, void* third)
{
    Slot4(first, second, third, 0);
    return first;
}
}   // namespace f4m_142596820

// @f4 0x142596840
namespace f4m_142596840 {
// FUN_142596840: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_142596840 {
    Result_142596840();
    Result_142596840(const Result_142596840& a_other);

    uint64_t unk00;  // 00
};

class Object_142596840 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_142596840 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_142596840 FUN_142596840(void* a_arg1, void* a_arg2);
};

Result_142596840 Object_142596840::FUN_142596840(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_142596840

// @f4 0x142596860
namespace f4m_142596860 {
// FUN_142596860: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_142596860 {
    Result_142596860();
    Result_142596860(const Result_142596860& a_other);

    uint64_t unk00;  // 00
};

class Object_142596860 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_142596860 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_142596860 FUN_142596860(void* a_arg1, void* a_arg2);
};

Result_142596860 Object_142596860::FUN_142596860(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_142596860

// @f4 0x142596880
namespace f4m_142596880 {
// FUN_142596880: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_142596880 {
    Result_142596880();
    Result_142596880(const Result_142596880& a_other);

    uint64_t unk00;  // 00
};

class Object_142596880 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_142596880 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_142596880 FUN_142596880(void* a_arg1, void* a_arg2);
};

Result_142596880 Object_142596880::FUN_142596880(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_142596880

// @f4 0x1425968a0
namespace f4m_1425968a0 {
// FUN_1425968a0: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_1425968a0 {
    Result_1425968a0();
    Result_1425968a0(const Result_1425968a0& a_other);

    uint64_t unk00;  // 00
};

class Object_1425968a0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_1425968a0 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_1425968a0 FUN_1425968a0(void* a_arg1, void* a_arg2);
};

Result_1425968a0 Object_1425968a0::FUN_1425968a0(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_1425968a0

// @f4 0x1425968c0
namespace f4m_1425968c0 {
// FUN_1425968c0: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_1425968c0 {
    Result_1425968c0();
    Result_1425968c0(const Result_1425968c0& a_other);

    uint64_t unk00;  // 00
};

class Object_1425968c0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_1425968c0 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_1425968c0 FUN_1425968c0(void* a_arg1, void* a_arg2);
};

Result_1425968c0 Object_1425968c0::FUN_1425968c0(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_1425968c0

// @f4 0x1425968e0
namespace f4m_1425968e0 {
// FUN_1425968e0: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_1425968e0 {
    Result_1425968e0();
    Result_1425968e0(const Result_1425968e0& a_other);

    uint64_t unk00;  // 00
};

class Object_1425968e0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_1425968e0 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_1425968e0 FUN_1425968e0(void* a_arg1, void* a_arg2);
};

Result_1425968e0 Object_1425968e0::FUN_1425968e0(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_1425968e0

// @f4 0x142596900
namespace f4m_142596900 {
class CallbackBind_142596900;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590ef0
{
public:
    ~FUN_142590ef0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142596900Ptr
{
public:
    ~CallbackBind_142596900Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142596900* m_ptr;
    void (*m_deleter)(CallbackBind_142596900*);
};

CallbackBind_142596900Ptr FUN_142586390(CallbackBind_142596900& source);
FUN_142590ef0 FUN_142588580(CallbackBind_142596900Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142596900.
class CallbackBind_142596900
{
public:
    virtual FUN_142590ef0 MakePtr();
};

// src: PC_PDB_2019 0x142596900
FUN_142590ef0 CallbackBind_142596900::MakePtr()
{
    return FUN_142588580(FUN_142586390(*this));
}
}   // namespace f4m_142596900

// @f4 0x142596960
namespace f4m_142596960 {
class CallbackBind_142596960;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590f30
{
public:
    ~FUN_142590f30();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142596960Ptr
{
public:
    ~CallbackBind_142596960Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142596960* m_ptr;
    void (*m_deleter)(CallbackBind_142596960*);
};

CallbackBind_142596960Ptr FUN_142586550(CallbackBind_142596960& source);
FUN_142590f30 FUN_1425885e0(CallbackBind_142596960Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142596960.
class CallbackBind_142596960
{
public:
    virtual FUN_142590f30 MakePtr();
};

// src: PC_PDB_2019 0x142596960
FUN_142590f30 CallbackBind_142596960::MakePtr()
{
    return FUN_1425885e0(FUN_142586550(*this));
}
}   // namespace f4m_142596960

// @f4 0x1425969c0
namespace f4m_1425969c0 {
class CallbackBind_1425969c0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590f70
{
public:
    ~FUN_142590f70();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1425969c0Ptr
{
public:
    ~CallbackBind_1425969c0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1425969c0* m_ptr;
    void (*m_deleter)(CallbackBind_1425969c0*);
};

CallbackBind_1425969c0Ptr FUN_142586680(CallbackBind_1425969c0& source);
FUN_142590f70 FUN_142588640(CallbackBind_1425969c0Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1425969c0.
class CallbackBind_1425969c0
{
public:
    virtual FUN_142590f70 MakePtr();
};

// src: PC_PDB_2019 0x1425969c0
FUN_142590f70 CallbackBind_1425969c0::MakePtr()
{
    return FUN_142588640(FUN_142586680(*this));
}
}   // namespace f4m_1425969c0

// @f4 0x142596a20
namespace f4m_142596a20 {
class CallbackBind_142596a20;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590fb0
{
public:
    ~FUN_142590fb0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142596a20Ptr
{
public:
    ~CallbackBind_142596a20Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142596a20* m_ptr;
    void (*m_deleter)(CallbackBind_142596a20*);
};

CallbackBind_142596a20Ptr FUN_1425867b0(CallbackBind_142596a20& source);
FUN_142590fb0 FUN_1425886a0(CallbackBind_142596a20Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142596a20.
class CallbackBind_142596a20
{
public:
    virtual FUN_142590fb0 MakePtr();
};

// src: PC_PDB_2019 0x142596a20
FUN_142590fb0 CallbackBind_142596a20::MakePtr()
{
    return FUN_1425886a0(FUN_1425867b0(*this));
}
}   // namespace f4m_142596a20

// @f4 0x142596a80
namespace f4m_142596a80 {
class CallbackBind_142596a80;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590ff0
{
public:
    ~FUN_142590ff0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142596a80Ptr
{
public:
    ~CallbackBind_142596a80Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142596a80* m_ptr;
    void (*m_deleter)(CallbackBind_142596a80*);
};

CallbackBind_142596a80Ptr FUN_1425868e0(CallbackBind_142596a80& source);
FUN_142590ff0 FUN_142588700(CallbackBind_142596a80Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142596a80.
class CallbackBind_142596a80
{
public:
    virtual FUN_142590ff0 MakePtr();
};

// src: PC_PDB_2019 0x142596a80
FUN_142590ff0 CallbackBind_142596a80::MakePtr()
{
    return FUN_142588700(FUN_1425868e0(*this));
}
}   // namespace f4m_142596a80

// @f4 0x142596ae0
namespace f4m_142596ae0 {
namespace BSPlatform {
class BSModsManager;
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

// src: PC_PDB_2019 0x142596ae0
template <class Cb, class Listener>
UniquePtr<Cb> CallbackBind<Cb, Listener>::MakePtr() {
    return _impl::UniquePtrFactory::StaticCast<Cb, CallbackBind<Cb, Listener> >(
        CallbackFactory::Create<CallbackBind<Cb, Listener>, CallbackBind<Cb, Listener> >(
            static_cast<CallbackBind<Cb, Listener>&&>(*this)));
}

template UniquePtr<Callback<UniquePtr<UgcContent>, HttpResponseInfo> >
CallbackBind<Callback<UniquePtr<UgcContent>, HttpResponseInfo>, BSPlatform::BSModsManager>::MakePtr();

}
}   // namespace f4m_142596ae0

// @f4 0x142596b40
namespace f4m_142596b40 {
namespace BSPlatform {
class BSModsManager;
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

// src: PC_PDB_2019 0x142596b40
template <class Cb, class Listener>
UniquePtr<Cb> CallbackBind<Cb, Listener>::MakePtr() {
    return _impl::UniquePtrFactory::StaticCast<Cb, CallbackBind<Cb, Listener> >(
        CallbackFactory::Create<CallbackBind<Cb, Listener>, CallbackBind<Cb, Listener> >(
            static_cast<CallbackBind<Cb, Listener>&&>(*this)));
}

template UniquePtr<Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo> >
CallbackBind<Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo>, BSPlatform::BSModsManager>::MakePtr();

}
}   // namespace f4m_142596b40

// @f4 0x142596ba0
namespace f4m_142596ba0 {
class CallbackBind_142596ba0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425910b0
{
public:
    ~FUN_1425910b0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142596ba0Ptr
{
public:
    ~CallbackBind_142596ba0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142596ba0* m_ptr;
    void (*m_deleter)(CallbackBind_142596ba0*);
};

CallbackBind_142596ba0Ptr FUN_142586c70(CallbackBind_142596ba0& source);
FUN_1425910b0 FUN_142588820(CallbackBind_142596ba0Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142596ba0.
class CallbackBind_142596ba0
{
public:
    virtual FUN_1425910b0 MakePtr();
};

// src: PC_PDB_2019 0x142596ba0
FUN_1425910b0 CallbackBind_142596ba0::MakePtr()
{
    return FUN_142588820(FUN_142586c70(*this));
}
}   // namespace f4m_142596ba0

// @f4 0x142596c00
namespace f4m_142596c00 {
class CallbackBind_142596c00;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425910f0
{
public:
    ~FUN_1425910f0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142596c00Ptr
{
public:
    ~CallbackBind_142596c00Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142596c00* m_ptr;
    void (*m_deleter)(CallbackBind_142596c00*);
};

CallbackBind_142596c00Ptr FUN_142586da0(CallbackBind_142596c00& source);
FUN_1425910f0 FUN_142588880(CallbackBind_142596c00Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142596c00.
class CallbackBind_142596c00
{
public:
    virtual FUN_1425910f0 MakePtr();
};

// src: PC_PDB_2019 0x142596c00
FUN_1425910f0 CallbackBind_142596c00::MakePtr()
{
    return FUN_142588880(FUN_142586da0(*this));
}
}   // namespace f4m_142596c00

// @f4 0x142596c70
namespace f4m_142596c70 {
namespace bnet
{
namespace _impl
{
template <class T> struct StdAllocator { };
template <int N, int A, int B, class Alloc> struct FixedString { char data[N]; };
template <class T, int N, int A, class Alloc> struct FixedVector { T items[N]; };
}

template <class U>
inline U&& Move(U& u) { return static_cast<U&&>(u); }

template <class T>
class UniquePtr
{
public:
    typedef void (*Deleter)(T*);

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

template <class T, class S>
class Callback
{
public:
    T&& MoveData();

    void* vtable;
    uint64_t m_operationId;     // 0x08
    bool m_dataSet;             // 0x10
    T m_data;                   // 0x18
};

typedef _impl::FixedString<10, 1, 1, _impl::StdAllocator<char> > Str;
typedef _impl::FixedVector<Str, 16, 1, _impl::StdAllocator<Str> > Vec;

// src: PC_PDB_2019 0x142596c70
template <>
UniquePtr<const Vec>&& Callback<UniquePtr<const Vec>, HttpResponseInfo>::MoveData()
{
    if (!m_dataSet)
    {
        UniquePtr<const Vec> old;
        old.Take(m_data);
        old.Reset();
    }
    return Move(m_data);
}
}
}   // namespace f4m_142596c70

// @f4 0x142596cd0
namespace f4m_142596cd0 {
// src: PC_PDB_2019 0x142596cd0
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

DeleterPtrStub *FUN_142596cd0(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace f4m_142596cd0

// @f4 0x142596d30
namespace f4m_142596d30 {
// src: PC_PDB_2019 0x142596d30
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

DeleterPtrStub *FUN_142596d30(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace f4m_142596d30

// @f4 0x142596d90
namespace f4m_142596d90 {
// src: PC_PDB_2019 0x142596d90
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

DeleterPtrStub *FUN_142596d90(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace f4m_142596d90

// @f4 0x142596df0
namespace f4m_142596df0 {
namespace bnet
{
struct UgcContent;

template <class U>
inline U&& Move(U& u) { return static_cast<U&&>(u); }

template <class T>
class UniquePtr
{
public:
    typedef void (*Deleter)(T*);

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

template <class T, class S>
class Callback
{
public:
    T&& MoveData();

    void* vtable;
    uint64_t m_operationId;     // 0x08
    bool m_dataSet;             // 0x10
    T m_data;                   // 0x18
};

// src: PC_PDB_2019 0x142596df0
template <>
UniquePtr<UgcContent>&& Callback<UniquePtr<UgcContent>, HttpResponseInfo>::MoveData()
{
    if (!m_dataSet)
    {
        UniquePtr<UgcContent> old;
        old.Take(m_data);
        old.Reset();
    }
    return Move(m_data);
}
}
}   // namespace f4m_142596df0

// @f4 0x142596e50
namespace f4m_142596e50 {
// src: PC_PDB_2019 0x142596e50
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

DeleterPtrStub *FUN_142596e50(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace f4m_142596e50

// @f4 0x142596eb0
namespace f4m_142596eb0 {
// src: PC_PDB_2019 0x142596eb0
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

DeleterPtrStub *FUN_142596eb0(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace f4m_142596eb0

// @f4 0x142596f10
namespace f4m_142596f10 {
// src: PC_PDB_2019 0x142596f10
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

DeleterPtrStub *FUN_142596f10(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace f4m_142596f10

// @f4 0x142596f70
namespace f4m_142596f70 {
struct Lock_142596f70
{
    char pad00[0x10];
    char lock10[8];
};

void FUN_1425ddfd0(void* lock) throw();
void FUN_1425ddfe0(void* lock) throw();

struct Obj_142596f70
{
    void FUN_142596f70();
    char pad00[0x10];
    void* field10;
    Lock_142596f70* guard;     // 0x18
};

void Obj_142596f70::FUN_142596f70()
{
    Lock_142596f70* g = guard;
    if (g)
        FUN_1425ddfd0(&g->lock10);
    field10 = 0;
    if (g)
        FUN_1425ddfe0(&g->lock10);
}
}   // namespace f4m_142596f70

// @f4 0x142596fb0
namespace f4m_142596fb0 {
bool FUN_14259b540(const char* expression, const char* message, const char* file, int32_t line);

enum Platform
{
    kAndroid,
    kXboxOne,
    kPlayStation4,
    kWindows,
    kIOS,
    kLinux,
    kBethesdaNet,
    kNintendoNetwork,
    kUnspecified
};

const char* FUN_142596fb0(Platform platform)
{
    switch (platform)
    {
        case kAndroid: return "ANDROID";
        case kXboxOne: return "XB1";
        case kPlayStation4: return "PS4";
        case kWindows: return "WINDOWS";
        case kIOS: return "iOS";
        case kLinux: return "LINUX";
        case kBethesdaNet: return "BNET";
        case kNintendoNetwork: return "NINTENDONETWORK";
        case kUnspecified: break;
        default:
            if (FUN_14259b540("false", "Invalid platform specified",
                              "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\Platform.h", 83))
            {
                __debugbreak();
            }
            break;
    }
    return "";
}
}   // namespace f4m_142596fb0
