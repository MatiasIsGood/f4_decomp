// src/f4staging/f4blk_1426b0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x1426ba370
namespace f4m_1426ba370 {
int RemapCodes8And11(int code);
const char* FUN_1425acaf0(int language);

class Result_FUN_1426ba3f0
{
public:
	Result_FUN_1426ba3f0(void* a, int b, const char* lang, void* extra, int flag);
	~Result_FUN_1426ba3f0();

	void* data;
};

Result_FUN_1426ba3f0 FUN_1426ba370(void* a, int b, int code, void* extra, int flag)
{
	const char* lang = FUN_1425acaf0(RemapCodes8And11(code));
	return Result_FUN_1426ba3f0(a, b, lang, extra, flag);
}
}   // namespace f4m_1426ba370

// @f4 0x1426ba3f0
namespace f4m_1426ba3f0 {
// bnet::Url, named after its destructor.
class FUN_14260c320;
typedef FUN_14260c320 Url;

void FUN_1426848d0(Url* url, const char* key, const char* value);

class FUN_14260c320
{
public:
    FUN_14260c320(const FUN_14260c320& other);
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
enum Country : int;
}

Url FUN_1426ba450(const char* basePath, bnet::Platform platform, const char* language, bnet::Country country);

namespace bnet
{
namespace Legal
{
// A format name, kept in its own buffer unless it outgrows it.
class DocumentFormat
{
public:
    const char* first;
    const char* last;
    const char* limit;
    uint64_t length;
    char local[1];
};
}
}

namespace bnet
{
// The original function is local to its source file; this namespace stands in for that file.
namespace ListRequiredFile
{
// src: PDB 1.10.155 0x1426ba3f0
Url ListRequiredUrl(const char* const basePath, Platform platform, const char* const language, const Legal::DocumentFormat& format, Country country)
{
    Url url = FUN_1426ba450(basePath, platform, language, country);
    const char* name = format.first;
    if (format.limit - name == 0)
        name = format.local;
    FUN_1426848d0(&url, "format", name);
    return url;
}
}
}
}   // namespace f4m_1426ba3f0

// @f4 0x1426ba450
namespace f4m_1426ba450 {
// bnet::Url, named after its destructor.
class FUN_14260c320;
typedef FUN_14260c320 Url;

void FUN_1426848d0(Url* url, const char* key, const char* value);

class FUN_14260c320
{
public:
    FUN_14260c320(const FUN_14260c320& other);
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
enum Country : int;
}

Url FUN_1426ba4b0(const char* basePath, bnet::Platform platform, bnet::Country country);

namespace bnet
{
// The original function is local to its source file; this namespace stands in for that file.
namespace ListRequiredFile
{
// src: PDB 1.10.155 0x1426ba450
Url ListRequiredUrl(const char* const basePath, Platform platform, const char* const language, Country country)
{
    Url url = FUN_1426ba4b0(basePath, platform, country);
    FUN_1426848d0(&url, "language", language);
    return url;
}
}
}
}   // namespace f4m_1426ba450

// @f4 0x1426ba4b0
namespace f4m_1426ba4b0 {
// bnet::Url, named after its destructor.
class FUN_14260c320;
typedef FUN_14260c320 Url;

void FUN_1426842c0(Url* url, const char* text, char separator);
void FUN_1426848d0(Url* url, const char* key, const char* value);

class FUN_14260c320
{
public:
    FUN_14260c320(const char* text, char separator) { FUN_1426842c0(this, text, separator); }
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
enum Country : int;
const char* PlatformEnumToString(Platform platform);
}

const char* FUN_1425abaa0(bnet::Country country);

namespace bnet
{
// The original function is local to its source file; this namespace stands in for that file.
namespace ListRequiredFile
{
// src: PDB 1.10.155 0x1426ba4b0
Url ListRequiredUrl(const char* const basePath, Platform platform, Country country)
{
    Url url(basePath, '&');
    FUN_1426848d0(&url, "platform", PlatformEnumToString(platform));
    FUN_1426848d0(&url, "country", FUN_1425abaa0(country));
    return url;
}
}
}
}   // namespace f4m_1426ba4b0

// @f4 0x1426ba560
namespace f4m_1426ba560 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_1426ba730(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_1426ba560(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_1426ba730);
}
}   // namespace f4m_1426ba560

// @f4 0x1426ba590
namespace f4m_1426ba590 {
extern "C" void* (*DAT_1465a34b8)(size_t);
extern "C" void FUN_1426ba560(void* dst, void* ptr);

namespace bnet {

class FileChunk;
class HttpResponseInfo;
class LegalDocument;

template <class T>
class UniquePtr {
public:
    T* ptr;
    UniquePtr(T* p);
    ~UniquePtr();
};

struct SubStruct {
    uint64_t unk00;
    uint8_t unk08;
    uint8_t pad[0x1ff];

    SubStruct() : unk00(0), unk08(0) {}
};

struct TimerStruct {
    uint64_t unk18;  // +0x18
    uint64_t unk20;  // +0x20
    uint64_t unk28;  // +0x28
    int64_t unk30;   // +0x30
    uint64_t pad38;

    TimerStruct() : unk18(0), unk20(0), unk28(0), unk30(-1) {}
};

template <class R, class Arg>
class Callback {
public:
    virtual ~Callback() {}

    uint64_t unk08;  // +0x08
    uint8_t unk10;   // +0x10
    uint8_t pad11[7];
    TimerStruct timer; // +0x18
    SubStruct sub1;  // +0x40
    uint64_t pad248;
    SubStruct sub2;  // +0x250

    Callback(const Callback& other)
        : unk08(other.unk08),
          unk10(other.unk10) {}
};

template <class Base, class T>
class CallbackBind : public Base {
public:
    uint64_t unk458; // +0x458
    uint64_t unk460; // +0x460

    CallbackBind(const CallbackBind& other)
        : Base(other), unk458(other.unk458), unk460(other.unk460) {}

    void* operator new(size_t sz) {
        return DAT_1465a34b8(sz);
    }
    void operator delete(void*) {}
};

} // namespace bnet

typedef bnet::Callback<bnet::UniquePtr<bnet::FileChunk>, bnet::HttpResponseInfo> CallbackType;
typedef bnet::CallbackBind<CallbackType, bnet::LegalDocument> CallbackBindType;

template <>
bnet::UniquePtr<CallbackType>::UniquePtr(CallbackType* p) {
    FUN_1426ba560(this, p);
}

// src: placeholder (unknown symbol)
bnet::UniquePtr<CallbackType> FUN_1426ba590(const CallbackBindType* src) {
    return bnet::UniquePtr<CallbackType>(new CallbackBindType(*src));
}
}   // namespace f4m_1426ba590

// @f4 0x1426ba650
namespace f4m_1426ba650 {
void* FUN_1426ba830(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_1426ba560(void* self, void* value);

void* FUN_1426ba650(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_1426ba830(input, input, settings, extra, 0);
    FUN_1426ba560(self, value);
    return self;
}
}   // namespace f4m_1426ba650

// @f4 0x1426ba680
namespace f4m_1426ba680 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_1426ba760(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_1426ba680(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_1426ba760);
}
}   // namespace f4m_1426ba680

// @f4 0x1426ba6d0
namespace f4m_1426ba6d0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1426ba6d0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426ba6d0

// @f4 0x1426ba700
namespace f4m_1426ba700 {
extern void* DAT_1465a34c0;

void FUN_1426daa00(void* apArg1);

void FUN_1426ba700(void* apArg1)
{
    if (apArg1 != 0)
    {
        FUN_1426daa00(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_1426ba700

// @f4 0x1426ba730
namespace f4m_1426ba730 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1426ba730(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426ba730

// @f4 0x1426ba760
namespace f4m_1426ba760 {
extern void* DAT_1465a34c0;

void FUN_1426daa00(void* apArg1);

void FUN_1426ba760(void* apArg1)
{
    if (apArg1 != 0)
    {
        FUN_1426daa00(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_1426ba760

// @f4 0x1426ba790
namespace f4m_1426ba790 {
extern "C" void* (*DAT_1465a34b8)(size_t size);

namespace bnet {

template <class T> class UniquePtr;
class FileChunk;
class HttpResponseInfo;
class LegalDocument;

// src: PDB 1.10.155
template <class Result, class Info>
class Callback
{
public:
    struct RequestSlot
    {
        RequestSlot() : token(0), id(-1) {}
        void* token;    // 0x28
        int64_t id;     // 0x30
    };

    Callback(const Callback& other)
        : m_target(other.m_target), m_ownsTarget(other.m_ownsTarget),
          m_requestChunk(0), m_requestOwner(0),
          m_responseData(0), m_responseReady(false),
          m_responseSize(0), m_responseComplete(false) {}
    virtual ~Callback();
    virtual void Invoke(Info& info);

private:
    void* m_target;                 // 0x08
    bool m_ownsTarget;              // 0x10
    void* m_requestChunk;           // 0x18
    void* m_requestOwner;           // 0x20
    RequestSlot m_slot;             // 0x28
    int32_t m_queueSlot;            // 0x38
    void* m_responseData;           // 0x40
    bool m_responseReady;           // 0x48
    char m_requestBuffer[0x200];    // 0x50
    size_t m_responseSize;          // 0x250
    bool m_responseComplete;        // 0x258
    char m_responseBuffer[0x1f8];   // 0x260
};

// src: PDB 1.10.155
template <class Bound, class Bind>
class CallbackBind : public Bound
{
public:
    CallbackBind(const CallbackBind& other)
        : Bound(other), m_boundObject(other.m_boundObject), m_boundHandler(other.m_boundHandler) {}
    virtual ~CallbackBind();

    static void* operator new(size_t bytes) throw() { return DAT_1465a34b8(bytes); }
    static void operator delete(void* memory) {}

private:
    void* m_boundObject;    // 0x458
    void* m_boundHandler;   // 0x460
};

namespace _impl {

class Memory
{
public:
    template <class T>
    static T* New(const T& value);
};

template <class T>
T* Memory::New(const T& value)
{
    return new T(value);
}

} // namespace _impl
} // namespace bnet

typedef bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::FileChunk>, bnet::HttpResponseInfo>, bnet::LegalDocument> LegalDocumentCallback;

template LegalDocumentCallback* bnet::_impl::Memory::New<LegalDocumentCallback>(const LegalDocumentCallback& value);
}   // namespace f4m_1426ba790

// @f4 0x1426ba830
namespace f4m_1426ba830 {
extern "C" {
    extern void* (__fastcall *DAT_1465a34b8)(size_t);
    extern void* DAT_14303b4d8[];
    extern void* DAT_14306f3a0[];
}

struct _1426ba830_MovePair {
    uint64_t p18;
    uint64_t p20;
    _1426ba830_MovePair(_1426ba830_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _1426ba830_Sub1 {
    uint64_t m00;
    _1426ba830_Sub1() : m00((uint64_t)-1) {}
};

struct _1426ba830_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1426ba830_Sub2() : m00(0), m08(0) {}
};

struct _1426ba830_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _1426ba830_MovePair mp;
    uint64_t p28;
    _1426ba830_Sub1 s1;
    uint8_t pad38[8];
    _1426ba830_Sub2 s2;
    uint8_t pad50[0x200];
    _1426ba830_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return DAT_1465a34b8(sz);
    }

    _1426ba830_Base(_1426ba830_Base& o)
        : vtbl(DAT_14303b4d8), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _1426ba830_Tail {
    uint64_t q0;
    uint64_t q1;
};

struct _1426ba830_CallbackWrapper : public _1426ba830_Base {
    _1426ba830_Tail tail;

    _1426ba830_CallbackWrapper(_1426ba830_CallbackWrapper& o)
        : _1426ba830_Base(o)
    {
        vtbl = DAT_14306f3a0;
        tail = o.tail;
    }

    // Move-clones callback wrapper onto the allocator heap.
    // src: reasoned name
    _1426ba830_CallbackWrapper* MoveClone();
};

_1426ba830_CallbackWrapper* _1426ba830_CallbackWrapper::MoveClone() {
    return new _1426ba830_CallbackWrapper(*this);
}
}   // namespace f4m_1426ba830

// @f4 0x1426ba8e0
namespace f4m_1426ba8e0 {
typedef unsigned __int64 (*AllocateFn)(unsigned __int64 size);
extern AllocateFn DAT_1465a34b8;

inline void* operator new(size_t, void* place) { return place; }
inline void operator delete(void*, void*) {}

namespace FUN_14261f320 {
struct Downloader {
    char storage[0x408];
    Downloader(__int64 first, __int64 second, __int64 third, __int64 fourth, __int64 fifth, __int64 sixth);
};
}

__int64 FUN_1426ba8e0(__int64* firstArg, __int64* secondArg, __int64* thirdArg, __int64 fourthArg, __int64 fifthArg, __int64 sixthArg)
{
    void* memory = (void*)DAT_1465a34b8(0x408);
    return (__int64)new (memory) FUN_14261f320::Downloader(*firstArg, *secondArg, *thirdArg, fourthArg, fifthArg, sixthArg);
}
}   // namespace f4m_1426ba8e0

// @f4 0x1426ba980
namespace f4m_1426ba980 {
extern void* (*DAT_1465a34b8)(size_t size);
extern char DAT_1466a4cf0[];
struct Block_1426ba980 {
    void* type;  // 00
    void* a;     // 08
    void* b;     // 10
    void* c;     // 18
    bool flag;   // 20
};

// Sets up the block for the type at 0x1466a4cf0.
inline Block_1426ba980* InitBlock_1426ba980(Block_1426ba980* block)
{
    block->type = DAT_1466a4cf0;
    block->a = 0;
    block->b = 0;
    block->c = 0;
    block->flag = false;
    return block;
}

// Allocates a block for the type at 0x1466a4cf0 through the function at 0x1465a34b8.
Block_1426ba980* FUN_1426ba980()
{
    void* memory = DAT_1465a34b8(0x28);
    return memory ? InitBlock_1426ba980(static_cast<Block_1426ba980*>(memory)) : 0;
}
}   // namespace f4m_1426ba980

// @f4 0x1426ba9c0
namespace f4m_1426ba9c0 {
namespace bnet {

class BaseTarget_1426ba9c0 {};
class DerivedSource_1426ba9c0 : public BaseTarget_1426ba9c0 {};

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
bnet::UniquePtr<bnet::BaseTarget_1426ba9c0> FUN_1426ba9c0(
    bnet::UniquePtr<bnet::DerivedSource_1426ba9c0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_1426ba9c0*))
{
    bnet::UniquePtr<bnet::DerivedSource_1426ba9c0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_1426ba9c0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_1426ba9c0>(static_cast<bnet::BaseTarget_1426ba9c0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_1426ba9c0

// @f4 0x1426ba9f0
namespace f4m_1426ba9f0 {
struct Request1426ba9f0;
// The completion callback.
void FUN_1425875b0(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_1426ba9c0(Request1426ba9f0* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request1426ba9f0 {
    Request1426ba9f0* FUN_1426ba9f0(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_1425875b0 as its callback.
Request1426ba9f0* Request1426ba9f0::FUN_1426ba9f0(void* name, void* unused, void* context)
{
    FUN_1426ba9c0(this, name, FUN_1425875b0, context, 0);
    return this;
}
}   // namespace f4m_1426ba9f0

// @f4 0x1426bac20
namespace f4m_1426bac20 {
extern "C" {
    extern void* DAT_14303b4d8;
    extern void* DAT_143038348;
}

struct CallbackBase_1426bac20 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1426bac20() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1426bac20 : public CallbackBase_1426bac20 {
    ~Callback_1426bac20();
};

// src: PDB 1.10.155
Callback_1426bac20::~Callback_1426bac20() {
    vftable = &DAT_14303b4d8;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_1426bac20

// @f4 0x1426bac70
namespace f4m_1426bac70 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1426bac70(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426bac70

// @f4 0x1426bacd0
namespace f4m_1426bacd0 {
struct CallbackOwnedPointer1426bacd0 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer1426bacd0* MoveCallbackOwnedPointer_1426bacd0(CallbackOwnedPointer1426bacd0* destination, CallbackOwnedPointer1426bacd0* source)
{
    const CallbackOwnedPointer1426bacd0::Release sourceRelease = source->release;
    const CallbackOwnedPointer1426bacd0::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer1426bacd0::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_1426bacd0

// @f4 0x1426bad40
namespace f4m_1426bad40 {
struct CallbackOwnedPointer1426bad40 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer1426bad40* MoveCallbackOwnedPointer_1426bad40(CallbackOwnedPointer1426bad40* destination, CallbackOwnedPointer1426bad40* source)
{
    const CallbackOwnedPointer1426bad40::Release sourceRelease = source->release;
    const CallbackOwnedPointer1426bad40::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer1426bad40::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_1426bad40

// @f4 0x1426badc0
namespace f4m_1426badc0 {
// src: placeholder name FUN_1426badc0 (scalar deleting destructor of a bnet Callback<UniquePtr<T>, HttpResponseInfo>; PC_PDB_2019 0x1426badc0)
// Store the Callback vtable, run the bound function once if one is set and clear its argument, store the
// BaseCallback vtable, and free the object when the delete flag is set.
extern void *DAT_14303b4d8;
extern void *DAT_143038348;
void FreeDefaultAlignedAllocation(void *memory);

struct BoundFunction {
	void *argument;
	void (*function)(void *argument);
	~BoundFunction()
	{
		if (function)
			function(argument);
		argument = 0;
	}
};

struct BaseStep {
	void *vtable;
	~BaseStep() { vtable = &DAT_143038348; }
};

struct BoundCallback : BaseStep {
	char pad[0x10];
	BoundFunction bound;
};

void *FUN_1426badc0(BoundCallback *self, unsigned int flags)
{
	self->vtable = &DAT_14303b4d8;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace f4m_1426badc0

// @f4 0x1426bae30
namespace f4m_1426bae30 {
void FUN_1426daa00(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1426bae30(void* apArg1, int apArg2)
{
    FUN_1426daa00(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1426bae30

// @f4 0x1426bae60
namespace f4m_1426bae60 {
typedef void (*ChunkDeleter)(void* chunk);

struct FileChunkPtr
{
    void* chunk;
    ChunkDeleter deleter;

    FileChunkPtr(FileChunkPtr& other)
    {
        ChunkDeleter movedDeleter = other.deleter;
        other.deleter = 0;
        deleter = movedDeleter;
        void* movedChunk = other.chunk;
        other.chunk = 0;
        chunk = movedChunk;
    }
    ~FileChunkPtr()
    {
        if (deleter)
            deleter(chunk);
    }
    void Reset()
    {
        if (deleter)
            deleter(chunk);
        chunk = 0;
    }
};

typedef void (*ResultHandler)(void* context, void* request, FileChunkPtr* chunk, void* responseInfo, void* document);

struct LegalDocumentCallbackBind
{
    void* vtable;
    void* request;
    bool cancelled;
    FileChunkPtr chunk;
    void* responseInfo;
    char document[0x428];
    void* handlerContext;
    ResultHandler handler;

    void FUN_1426bae60();
};

void LegalDocumentCallbackBind::FUN_1426bae60()
{
    void* info = responseInfo;
    if (!cancelled)
    {
        FileChunkPtr discarded(chunk);
        discarded.Reset();
    }
    handler(handlerContext, request, &chunk, info, document);
}
}   // namespace f4m_1426bae60

// @f4 0x1426baef0
namespace f4m_1426baef0 {
class CallbackBind_1426baef0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590fb0
{
public:
    ~FUN_142590fb0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1426baef0Ptr
{
public:
    ~CallbackBind_1426baef0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1426baef0* m_ptr;
    void (*m_deleter)(CallbackBind_1426baef0*);
};

CallbackBind_1426baef0Ptr FUN_1426ba590(const CallbackBind_1426baef0& source);
FUN_142590fb0 FUN_1426ba9f0(CallbackBind_1426baef0Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1426baef0.
class CallbackBind_1426baef0
{
public:
    virtual FUN_142590fb0 Clone() const;
};

// src: PDB 1.10.155 0x1426baef0
FUN_142590fb0 CallbackBind_1426baef0::Clone() const
{
    return FUN_1426ba9f0(FUN_1426ba590(*this));
}
}   // namespace f4m_1426baef0
