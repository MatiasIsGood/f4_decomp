// src/f4staging/f4blk_142570000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142578180
namespace f4m_142578180 {
struct Localm18;
struct Result0;
struct Result1;
struct Arg1;

struct Localm18
{
	char pad00[0x10];
};

struct Member20_Result0
{
	char data[0x8];
};

struct Result0
{
	char pad00[0x20];
	Member20_Result0 k20;
};

struct Result1
{
	unsigned __int64 u0;
	unsigned char u8;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned char u8;
};

Result0* FUN_142577ac0(unsigned __int64, unsigned __int64);
Result1* FUN_142577df0(unsigned __int64, void*, unsigned int, void*, Result0*);

Arg1* FUN_142578180(unsigned __int64 auiArg0, Arg1* apArg1, unsigned __int64 auiArg2)
{
	Localm18 kLocalm18;
	Result0* r0 = FUN_142577ac0(auiArg0, auiArg2);
	Result1* r1 = FUN_142577df0(auiArg0, &kLocalm18, 0, &r0->k20, r0);
	unsigned __int64 v0 = r1->u0;
	apArg1->u8 = (unsigned char)r1->u8;
	apArg1->u0 = v0;
	return apArg1;
}
}   // namespace f4m_142578180

// @f4 0x142578310
namespace f4m_142578310 {
namespace bnet {
namespace _impl {

    template <class T>
    class StdAllocator {
    };

    namespace _detail {

        // src: PC_PDB_2019 (class name).  Reasoned layout: a string with its storage inline.
        template <class C, int N, int A, int B, class Alloc>
        class FixedString {
        public:
            FixedString() : m_length(0) { m_data[0] = 0; }
            FixedString(FixedString&& other) : m_length(0)
            {
                m_data[0] = 0;
                Append(other.m_data, other.m_length);
                other.Clear();
            }
            ~FixedString() {}

            void Clear()
            {
                m_length = 0;
                m_data[0] = 0;
            }

        private:
            void Append(const C* apData, unsigned __int64 auiLength);

            Alloc m_allocator;            // 00
            unsigned __int64 m_length;    // 08
            C m_data[N];                  // 10
        };

    }  // namespace _detail
}  // namespace _impl

// src: PC_PDB_2019 (class names).  Reasoned layouts.
class BNetErrorResult {
public:
    BNetErrorResult(BNetErrorResult&& other) : m_code(other.m_code), m_message(static_cast<_impl::_detail::FixedString<char, 256, 0, 0, _impl::StdAllocator<char> >&&>(other.m_message)) {}

    unsigned __int64 m_code;                                                                // 00
    _impl::_detail::FixedString<char, 256, 0, 0, _impl::StdAllocator<char> > m_message;     // 08
};

struct BNetError {
    unsigned __int64 m_value;
};

struct EmptyStatus {
};

// src: PC_PDB_2019 (class name)
class BaseCallback {
public:
    BaseCallback() {}
    virtual ~BaseCallback();
};

template <class Result, class Status>
class Callback : public BaseCallback {
public:
    Callback(Callback&& other);
    virtual ~Callback();

    unsigned __int64 m_operationId;  // 08
    bool m_dataSet;                  // 10
    Result m_data;                   // 18
    BNetError m_error;               // 130
    Status m_status;                 // 138
};

// src: PC_PDB_2019 0x142578310
template <>
Callback<BNetErrorResult, EmptyStatus>::Callback(Callback&& other)
    : m_operationId(other.m_operationId),
      m_dataSet(other.m_dataSet),
      m_data(static_cast<BNetErrorResult&&>(other.m_data)),
      m_error(other.m_error),
      m_status(other.m_status)
{
}

}  // namespace bnet
}   // namespace f4m_142578310

// @f4 0x1425783a0
#pragma push_macro("BNET_ASSERT")
namespace f4m_1425783a0 {
extern const char DAT_143038800[];  // assert location text
extern const char DAT_1430387b0[];  // assert location text

namespace bnet {

// Reports a failed assertion; returns true when the debugger should break.
bool FUN_14259b540(const char* apExpression, const char* apFile, const char* apFunction, int aiLine);

#define BNET_ASSERT(expr, line) do { const bool bAssertOk = (expr); if (!bAssertOk && FUN_14259b540(#expr, DAT_143038800, DAT_1430387b0, line)) __debugbreak(); } while (0)

namespace _impl {

    template <class T>
    class StdAllocator {
    };

    namespace _detail {

        // src: PC_PDB_2019 (class name).  Reasoned layout: a string with its storage inline.
        template <class C, int N, int A, int B, class Alloc>
        class FixedString {
        public:
            FixedString() : m_length(0) { m_data[0] = 0; }
            FixedString(FixedString&& other) : m_length(0)
            {
                m_data[0] = 0;
                Append(other.m_data, other.m_length);
                other.Clear();
            }
            ~FixedString() {}

            void Clear()
            {
                m_length = 0;
                m_data[0] = 0;
            }

        private:
            void Append(const C* apData, unsigned __int64 auiLength);

            Alloc m_allocator;            // 00
            unsigned __int64 m_length;    // 08
            C m_data[N];                  // 10
        };

    }  // namespace _detail
}  // namespace _impl

// src: PC_PDB_2019 (class names).  Reasoned layouts.
class BNetErrorResult {
public:
    BNetErrorResult() : m_code(0) {}
    BNetErrorResult(BNetErrorResult&& other) : m_code(other.m_code), m_message(static_cast<_impl::_detail::FixedString<char, 256, 0, 0, _impl::StdAllocator<char> >&&>(other.m_message)) {}

    unsigned __int64 m_code;                                                                // 00
    _impl::_detail::FixedString<char, 256, 0, 0, _impl::StdAllocator<char> > m_message;     // 08
};

struct BNetError {
    BNetError() : m_value(0) {}
    BNetError(const BNetError& other) : m_value(other.m_value) {}
    unsigned __int64 m_value;
};

struct EmptyStatus {
};

// src: PC_PDB_2019 (class name)
class BaseCallback {
public:
    BaseCallback() {}
    virtual ~BaseCallback();
};

template <class Result, class Status>
class Callback : public BaseCallback {
public:
    Callback(Callback&& other);
    Callback(const Callback& other);
    virtual ~Callback();

    unsigned __int64 m_operationId;  // 08
    bool m_dataSet;                  // 10
    Result m_data;                   // 18
    BNetError m_error;               // 130
    Status m_status;                 // 138
};

// src: PC_PDB_2019 0x1425783a0
template <>
Callback<BNetErrorResult, EmptyStatus>::Callback(const Callback& other)
    : m_operationId(other.m_operationId), m_dataSet(other.m_dataSet)
{
    BNET_ASSERT(!m_dataSet, 0x48);
}

}  // namespace bnet
}   // namespace f4m_1425783a0
#pragma pop_macro("BNET_ASSERT")

// @f4 0x142578490
namespace f4m_142578490 {
struct Object
{
	void** pVtable;
	char pad08[0x138];
	unsigned __int64 u140;
};

struct Source
{
	char pad00[0x140];
	unsigned __int64 u140;
};

void FUN_142578310(Object* apThis, Source* apOther);
extern void* DAT_1430385e8[];

Object* FUN_142578490(Object* apThis, Source* apOther)
{
	FUN_142578310(apThis, apOther);
	apThis->pVtable = DAT_1430385e8;
	apThis->u140 = apOther->u140;
	return apThis;
}
}   // namespace f4m_142578490

// @f4 0x142578510
namespace f4m_142578510 {
struct Object
{
	void** pVtable;
	char pad08[0x138];
	unsigned __int64 u140;
};

struct Source
{
	char pad00[0x140];
	unsigned __int64 u140;
};

void FUN_1425783a0(Object* apThis, Source* apOther);
extern void* DAT_1430385e8[];

Object* FUN_142578510(Object* apThis, Source* apOther)
{
	FUN_1425783a0(apThis, apOther);
	apThis->pVtable = DAT_1430385e8;
	apThis->u140 = apOther->u140;
	return apThis;
}
}   // namespace f4m_142578510

// @f4 0x142578560
namespace f4m_142578560 {
struct FUN_142578560;
void FUN_14257a1c0(FUN_142578560* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct FUN_142578560
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	FUN_142578560();
};

FUN_142578560::FUN_142578560() :
	bFlag(false)
{
	FUN_14257a1c0(this);
}
}   // namespace f4m_142578560

// @f4 0x1425785a0
namespace f4m_1425785a0 {
// Moves the source's subobject into the destination.  src: traced callee
extern "C" void FUN_14257a330(void* out, void* source, uint64_t value);

// The moved-from holder: an offset/token at +0x08 and a subobject at +0x10.
// src: reasoned name
struct Holder {
    uint8_t pad00[8];       // 0x00
    uint64_t field8;        // 0x08
    volatile uint8_t field10; // 0x10
};

// The destination: the same shape.  src: reasoned name
struct Destination {
    uint8_t pad00[8];    // 0x00
    uint64_t field8;     // 0x08
    uint8_t field10;     // 0x10
};

// Transfers the source's subobject into the destination, clearing the source.
// src: reasoned name
Destination* FUN_1425785a0(Destination* out, Holder* source)
{
    out->field8 = 0;
    out->field10 = 0;
    FUN_14257a330(out, (uint8_t*)source + 0x10, source->field8);
    source->field8 = 0;
    source->field10 = 0;
    return out;
}
}   // namespace f4m_1425785a0

// @f4 0x142578610
namespace f4m_142578610 {
struct FUN_142578610;
void FUN_14257a3e0(FUN_142578610* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct FUN_142578610
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	FUN_142578610();
};

FUN_142578610::FUN_142578610() :
	bFlag(false)
{
	FUN_14257a3e0(this);
}
}   // namespace f4m_142578610

// @f4 0x142578660
namespace f4m_142578660 {
struct FUN_142578660;
void FUN_14257a1c0(FUN_142578660* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct FUN_142578660
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	FUN_142578660();
};

FUN_142578660::FUN_142578660() :
	bFlag(false)
{
	FUN_14257a1c0(this);
}
}   // namespace f4m_142578660

// @f4 0x1425786a0
namespace f4m_1425786a0 {
extern "C" void FUN_14257a330(void* dst, const char* src, void* ptr);

struct _Base_1425786a0 {
    uint8_t pad00[0x8];
    void* ptr;
};

struct _MoveObj_1425786a0 : _Base_1425786a0 {
    char buf[8];

    _MoveObj_1425786a0* MoveConstruct_1425786a0(_MoveObj_1425786a0* rhs);
};

// Move-constructs by zeroing destination, transferring payload via FUN_14257a330, and clearing source.
// src: reasoned name
_MoveObj_1425786a0* _MoveObj_1425786a0::MoveConstruct_1425786a0(_MoveObj_1425786a0* rhs) {
    ptr = 0;
    buf[0] = 0;
    FUN_14257a330(this, rhs->buf, rhs->ptr);
    rhs->ptr = 0;
    rhs->buf[0] = 0;
    return this;
}
}   // namespace f4m_1425786a0

// @f4 0x142578710
namespace f4m_142578710 {
struct FUN_142578710;
void FUN_14257a3e0(FUN_142578710* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct FUN_142578710
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	FUN_142578710();
};

FUN_142578710::FUN_142578710() :
	bFlag(false)
{
	FUN_14257a3e0(this);
}
}   // namespace f4m_142578710

// @f4 0x142578790
namespace f4m_142578790 {
extern "C" {
    extern const char DAT_1430384a0[];
    extern const char DAT_143038478[];
    extern const char DAT_143038420[];
    bool FUN_14259b540(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* FUN_142578790(Pair* self, void* a, void* b) {
    self->a = a;
    self->b = b;
    if (a && !b && FUN_14259b540(DAT_1430384a0, DAT_143038478, DAT_143038420, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace f4m_142578790

// @f4 0x1425787e0
namespace f4m_1425787e0 {
extern "C" {
    extern const char DAT_1430384a0[];
    extern const char DAT_143038478[];
    extern const char DAT_143038420[];
    bool FUN_14259b540(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* FUN_1425787e0(Pair* self, void* a, void* b) {
    self->a = a;
    self->b = b;
    if (a && !b && FUN_14259b540(DAT_1430384a0, DAT_143038478, DAT_143038420, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace f4m_1425787e0

// @f4 0x142578830
namespace f4m_142578830 {
void* FUN_14257b3e0(void*);

void* FUN_142578830(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = FUN_14257b3e0(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_142578830

// @f4 0x142578860
namespace f4m_142578860 {
void* FUN_14257b3e0(void*);

void* FUN_142578860(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = FUN_14257b3e0(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_142578860

// @f4 0x142578890
namespace f4m_142578890 {
void* FUN_14257b3e0(void*);

void* FUN_142578890(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = FUN_14257b3e0(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_142578890

// @f4 0x1425788c0
namespace f4m_1425788c0 {
void* FUN_14257b3e0(void*);

void* FUN_1425788c0(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = FUN_14257b3e0(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_1425788c0

// @f4 0x142578970
namespace f4m_142578970 {
// src: PC_PDB_2019 0x142578970 (std::function<void (BSPlatform::BNetResult, unsigned __int64)> copy constructor)
// Copy: if the source holds a callable, copy it; a callable stored in the source's own buffer is copied into
// this object's buffer, otherwise onto the heap.
namespace BSPlatform {
enum BNetResult { BNetResultNone };
struct BSExternalServerStatusInfo;
struct BSEntitlement;
struct BSCreation;
struct BSUserContent;
}
struct DynamicMemoryManagementPol;
class BSTArrayHeapAllocator;
template <class T, class Allocator> class BSTArray;
template <class C, int N, class Policy> class BSStringT;

namespace std {

struct _Func_impl {
    virtual _Func_impl *_Copy(void *where) const = 0;
};

// what a function holds: the target, in place or on the heap
struct _Func_class {
    ~_Func_class();

    char space[0x18];
    _Func_impl *_Impl;
};

template <class Signature>
class function : public _Func_class {
public:
    function(const function &other);
    ~function() {}
};

template <class Signature>
function<Signature>::function(const function &other)
{
    if (other._Impl == 0)
        _Impl = other._Impl;
    else if (other._Impl == reinterpret_cast<const _Func_impl *>(&other))
        _Impl = other._Impl->_Copy(this);
    else
        _Impl = other._Impl->_Copy(0);
}

template class function<void (BSPlatform::BNetResult, unsigned __int64)>;

}
}   // namespace f4m_142578970

// @f4 0x1425789c0
namespace f4m_1425789c0 {
// src: PC_PDB_2019 0x1425789c0 (std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSPlatform::BSExternalServerStatusInfo &)> copy constructor)
// Copy: if the source holds a callable, copy it; a callable stored in the source's own buffer is copied into
// this object's buffer, otherwise onto the heap.
namespace BSPlatform {
enum BNetResult { BNetResultNone };
struct BSExternalServerStatusInfo;
struct BSEntitlement;
struct BSCreation;
struct BSUserContent;
}
struct DynamicMemoryManagementPol;
class BSTArrayHeapAllocator;
template <class T, class Allocator> class BSTArray;
template <class C, int N, class Policy> class BSStringT;

namespace std {

struct _Func_impl {
    virtual _Func_impl *_Copy(void *where) const = 0;
};

// what a function holds: the target, in place or on the heap
struct _Func_class {
    ~_Func_class();

    char space[0x18];
    _Func_impl *_Impl;
};

template <class Signature>
class function : public _Func_class {
public:
    function(const function &other);
    ~function() {}
};

template <class Signature>
function<Signature>::function(const function &other)
{
    if (other._Impl == 0)
        _Impl = other._Impl;
    else if (other._Impl == reinterpret_cast<const _Func_impl *>(&other))
        _Impl = other._Impl->_Copy(this);
    else
        _Impl = other._Impl->_Copy(0);
}

template class function<void (BSPlatform::BNetResult, unsigned __int64, const BSPlatform::BSExternalServerStatusInfo &)>;

}
}   // namespace f4m_1425789c0

// @f4 0x142578a60
namespace f4m_142578a60 {
// src: PC_PDB_2019 0x142578a60 (std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> &)> copy constructor)
// Copy: if the source holds a callable, copy it; a callable stored in the source's own buffer is copied into
// this object's buffer, otherwise onto the heap.
namespace BSPlatform {
enum BNetResult { BNetResultNone };
struct BSExternalServerStatusInfo;
struct BSEntitlement;
struct BSCreation;
struct BSUserContent;
}
struct DynamicMemoryManagementPol;
class BSTArrayHeapAllocator;
template <class T, class Allocator> class BSTArray;
template <class C, int N, class Policy> class BSStringT;

namespace std {

struct _Func_impl {
    virtual _Func_impl *_Copy(void *where) const = 0;
};

// what a function holds: the target, in place or on the heap
struct _Func_class {
    ~_Func_class();

    char space[0x18];
    _Func_impl *_Impl;
};

template <class Signature>
class function : public _Func_class {
public:
    function(const function &other);
    ~function() {}
};

template <class Signature>
function<Signature>::function(const function &other)
{
    if (other._Impl == 0)
        _Impl = other._Impl;
    else if (other._Impl == reinterpret_cast<const _Func_impl *>(&other))
        _Impl = other._Impl->_Copy(this);
    else
        _Impl = other._Impl->_Copy(0);
}

template class function<void (BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> &)>;

}
}   // namespace f4m_142578a60

// @f4 0x142578ab0
namespace f4m_142578ab0 {
struct FuncBase_142578ab0
{
    virtual FuncBase_142578ab0* _Copy(void* _Where) = 0;
};

struct FuncClass_142578ab0
{
    ~FuncClass_142578ab0();

    char _Space[0x18];                // 0x00
    FuncBase_142578ab0* _Impl;        // 0x18
};

struct Function_142578ab0 : FuncClass_142578ab0
{
    Function_142578ab0(Function_142578ab0& _Right);
};

Function_142578ab0::Function_142578ab0(Function_142578ab0& _Right)
{
    FuncBase_142578ab0* pImpl = _Right._Impl;
    if (pImpl == 0)
        _Impl = 0;
    else if (pImpl == (FuncBase_142578ab0*)&_Right)
        _Impl = pImpl->_Copy(&_Space);
    else
        _Impl = pImpl->_Copy(0);
}
}   // namespace f4m_142578ab0

// @f4 0x142578b00
namespace f4m_142578b00 {
// src: PC_PDB_2019 0x142578b00 (std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator> &)> copy constructor)
// Copy: if the source holds a callable, copy it; a callable stored in the source's own buffer is copied into
// this object's buffer, otherwise onto the heap.
namespace BSPlatform {
enum BNetResult { BNetResultNone };
struct BSExternalServerStatusInfo;
struct BSEntitlement;
struct BSCreation;
struct BSUserContent;
}
struct DynamicMemoryManagementPol;
class BSTArrayHeapAllocator;
template <class T, class Allocator> class BSTArray;
template <class C, int N, class Policy> class BSStringT;

namespace std {

struct _Func_impl {
    virtual _Func_impl *_Copy(void *where) const = 0;
};

// what a function holds: the target, in place or on the heap
struct _Func_class {
    ~_Func_class();

    char space[0x18];
    _Func_impl *_Impl;
};

template <class Signature>
class function : public _Func_class {
public:
    function(const function &other);
    ~function() {}
};

template <class Signature>
function<Signature>::function(const function &other)
{
    if (other._Impl == 0)
        _Impl = other._Impl;
    else if (other._Impl == reinterpret_cast<const _Func_impl *>(&other))
        _Impl = other._Impl->_Copy(this);
    else
        _Impl = other._Impl->_Copy(0);
}

template class function<void (BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator> &)>;

}
}   // namespace f4m_142578b00

// @f4 0x142578bf0
namespace f4m_142578bf0 {
// src: PC_PDB_2019 0x142578bf0 (std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSPlatform::BSCreation &)> copy constructor)
// Copy: if the source holds a callable, copy it; a callable stored in the source's own buffer is copied into
// this object's buffer, otherwise onto the heap.
namespace BSPlatform {
enum BNetResult { BNetResultNone };
struct BSExternalServerStatusInfo;
struct BSEntitlement;
struct BSCreation;
struct BSUserContent;
}
struct DynamicMemoryManagementPol;
class BSTArrayHeapAllocator;
template <class T, class Allocator> class BSTArray;
template <class C, int N, class Policy> class BSStringT;

namespace std {

struct _Func_impl {
    virtual _Func_impl *_Copy(void *where) const = 0;
};

// what a function holds: the target, in place or on the heap
struct _Func_class {
    ~_Func_class();

    char space[0x18];
    _Func_impl *_Impl;
};

template <class Signature>
class function : public _Func_class {
public:
    function(const function &other);
    ~function() {}
};

template <class Signature>
function<Signature>::function(const function &other)
{
    if (other._Impl == 0)
        _Impl = other._Impl;
    else if (other._Impl == reinterpret_cast<const _Func_impl *>(&other))
        _Impl = other._Impl->_Copy(this);
    else
        _Impl = other._Impl->_Copy(0);
}

template class function<void (BSPlatform::BNetResult, unsigned __int64, const BSPlatform::BSCreation &)>;

}
}   // namespace f4m_142578bf0

// @f4 0x142578c40
namespace f4m_142578c40 {
// src: PC_PDB_2019 0x142578c40 (std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSPlatform::BSUserContent &)> copy constructor)
// Copy: if the source holds a callable, copy it; a callable stored in the source's own buffer is copied into
// this object's buffer, otherwise onto the heap.
namespace BSPlatform {
enum BNetResult { BNetResultNone };
struct BSExternalServerStatusInfo;
struct BSEntitlement;
struct BSCreation;
struct BSUserContent;
}
struct DynamicMemoryManagementPol;
class BSTArrayHeapAllocator;
template <class T, class Allocator> class BSTArray;
template <class C, int N, class Policy> class BSStringT;

namespace std {

struct _Func_impl {
    virtual _Func_impl *_Copy(void *where) const = 0;
};

// what a function holds: the target, in place or on the heap
struct _Func_class {
    ~_Func_class();

    char space[0x18];
    _Func_impl *_Impl;
};

template <class Signature>
class function : public _Func_class {
public:
    function(const function &other);
    ~function() {}
};

template <class Signature>
function<Signature>::function(const function &other)
{
    if (other._Impl == 0)
        _Impl = other._Impl;
    else if (other._Impl == reinterpret_cast<const _Func_impl *>(&other))
        _Impl = other._Impl->_Copy(this);
    else
        _Impl = other._Impl->_Copy(0);
}

template class function<void (BSPlatform::BNetResult, unsigned __int64, const BSPlatform::BSUserContent &)>;

}
}   // namespace f4m_142578c40

// @f4 0x142578c90
namespace f4m_142578c90 {
// src: PC_PDB_2019 0x142578c90 (std::function<void (BSPlatform::BNetResult, unsigned __int64, int)> copy constructor)
// Copy: if the source holds a callable, copy it; a callable stored in the source's own buffer is copied into
// this object's buffer, otherwise onto the heap.
namespace BSPlatform {
enum BNetResult { BNetResultNone };
struct BSExternalServerStatusInfo;
struct BSEntitlement;
struct BSCreation;
struct BSUserContent;
}
struct DynamicMemoryManagementPol;
class BSTArrayHeapAllocator;
template <class T, class Allocator> class BSTArray;
template <class C, int N, class Policy> class BSStringT;

namespace std {

struct _Func_impl {
    virtual _Func_impl *_Copy(void *where) const = 0;
};

// what a function holds: the target, in place or on the heap
struct _Func_class {
    ~_Func_class();

    char space[0x18];
    _Func_impl *_Impl;
};

template <class Signature>
class function : public _Func_class {
public:
    function(const function &other);
    ~function() {}
};

template <class Signature>
function<Signature>::function(const function &other)
{
    if (other._Impl == 0)
        _Impl = other._Impl;
    else if (other._Impl == reinterpret_cast<const _Func_impl *>(&other))
        _Impl = other._Impl->_Copy(this);
    else
        _Impl = other._Impl->_Copy(0);
}

template class function<void (BSPlatform::BNetResult, unsigned __int64, int)>;

}
}   // namespace f4m_142578c90

// @f4 0x142578ce0
namespace f4m_142578ce0 {
// src: PC_PDB_2019 0x142578ce0 (std::function<void (BSPlatform::BNetResult, unsigned __int64, const char *)> copy constructor)
// Copy: if the source holds a callable, copy it; a callable stored in the source's own buffer is copied into
// this object's buffer, otherwise onto the heap.
namespace BSPlatform {
enum BNetResult { BNetResultNone };
struct BSExternalServerStatusInfo;
struct BSEntitlement;
struct BSCreation;
struct BSUserContent;
}
struct DynamicMemoryManagementPol;
class BSTArrayHeapAllocator;
template <class T, class Allocator> class BSTArray;
template <class C, int N, class Policy> class BSStringT;

namespace std {

struct _Func_impl {
    virtual _Func_impl *_Copy(void *where) const = 0;
};

// what a function holds: the target, in place or on the heap
struct _Func_class {
    ~_Func_class();

    char space[0x18];
    _Func_impl *_Impl;
};

template <class Signature>
class function : public _Func_class {
public:
    function(const function &other);
    ~function() {}
};

template <class Signature>
function<Signature>::function(const function &other)
{
    if (other._Impl == 0)
        _Impl = other._Impl;
    else if (other._Impl == reinterpret_cast<const _Func_impl *>(&other))
        _Impl = other._Impl->_Copy(this);
    else
        _Impl = other._Impl->_Copy(0);
}

template class function<void (BSPlatform::BNetResult, unsigned __int64, const char *)>;

}
}   // namespace f4m_142578ce0

// @f4 0x142578d30
namespace f4m_142578d30 {
void* FUN_14257b3e0(void*);

void* FUN_142578d30(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = FUN_14257b3e0(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_142578d30

// @f4 0x142578d80
namespace f4m_142578d80 {
struct Owner;

// A short buffer with inline storage.  src: reasoned name
struct Buffer {
    void* data;
    uint64_t size;
    char storage[8];
    void MoveFrom(Buffer* other);
};

void FUN_14257a330(Buffer* buffer, const char* text, uint64_t size);

inline void Buffer::MoveFrom(Buffer* other)
{
    size = 0;
    storage[0] = 0;
    FUN_14257a330(this, other->storage, other->size);
    other->size = 0;
    other->storage[0] = 0;
}

// src: reasoned name
struct Object {
    Owner* owner;
    Buffer buffer;
};

// Moves the other object's owner and buffer into this one, leaving the other empty.
Object* FUN_142578d80(Object* object, Object* other)
{
    object->owner = other->owner;
    object->buffer.MoveFrom(&other->buffer);
    return object;
}
}   // namespace f4m_142578d80

// @f4 0x142578f30
namespace f4m_142578f30 {
// Allocation-free string with an inline buffer; the constructor only touches the
// bookkeeping pointer and the first byte of the buffer.
namespace bnet
{
    namespace _impl
    {
        namespace _detail
        {
            template <int N>
            class FixedString
            {
            public:
                void* m_pFirst;
                char* m_pData;
                char m_buf[N];

                void Clear()
                {
                    m_pData = 0;
                    m_buf[0] = 0;
                }
            };
        }
    }

    class Product
    {
    public:
        enum BILoggingPlatform
        {
            kNone = 0
        };

        Product(const char* beamKey, const char* name, const char* version,
                const char* webPurifyKey, const char* gspKey);

    private:
        char m_name[128];
        char m_version[32];
        _impl::_detail::FixedString<256> m_beamKey;
        _impl::_detail::FixedString<33> m_webPurifyKey;
        _impl::_detail::FixedString<256> m_oauthClientId;
        _impl::_detail::FixedString<37> m_applicationId;
        _impl::_detail::FixedString<256> m_notificationsProductId;
        _impl::_detail::FixedString<33> m_gspApiKey;
        _impl::_detail::FixedString<256> m_bnetKey;
        bool m_shouldUseBeamAuth;
        unsigned __int64 m_loggingProductId;
        _impl::_detail::FixedString<129> m_loggingSecretKey;
        BILoggingPlatform m_BILoggingPlatform;
        bool m_automatedMetricsLogging;
    };
}

void FUN_14257a1c0(void* self, const char* value);
void FUN_14257a3e0(void* self, const char* value);
void FUN_14259b920(const char* source, char* destination, unsigned int size);

// src: PC_PDB_2019 0x142578f30
bnet::Product::Product(const char* beamKey, const char* name, const char* version,
                       const char* webPurifyKey, const char* gspKey)
{
    m_beamKey.Clear();
    FUN_14257a1c0(&m_beamKey, beamKey);
    m_webPurifyKey.Clear();
    FUN_14257a3e0(&m_webPurifyKey, webPurifyKey);
    m_oauthClientId.Clear();
    m_applicationId.Clear();
    m_notificationsProductId.Clear();
    m_gspApiKey.Clear();
    FUN_14257a3e0(&m_gspApiKey, gspKey);
    m_bnetKey.Clear();
    m_shouldUseBeamAuth = true;
    m_loggingProductId = 0;
    m_loggingSecretKey.Clear();
    m_BILoggingPlatform = kNone;
    m_automatedMetricsLogging = true;
    FUN_14259b920(name, m_name, sizeof(m_name));
    FUN_14259b920(version, m_version, sizeof(m_version));
}
}   // namespace f4m_142578f30
