// src/f4staging/f4blk_1425c0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x1425cc0e0
namespace f4m_1425cc0e0 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int FUN_1425cbf80(SortedRange* range, void* items, unsigned int low, unsigned int high);

void FUN_1425cc0e0(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = FUN_1425cbf80(range, items, low, high);
        if (split != 0) {
            FUN_1425cc0e0(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_1425cc0e0

// @f4 0x1425cc2f0
namespace f4m_1425cc2f0 {
extern "C" {
    void FUN_1425cd2b0(void*);
    bool FUN_14259b540(const char*, const char*, const char*, int);
    extern const char DAT_143038420[];
}

struct UniquePtr_1425cc2f0 {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr_1425cc2f0(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (FUN_14259b540("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", DAT_143038420, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr_1425cc2f0();
};

UniquePtr_1425cc2f0 FUN_1425cc2f0(void* ptr) {
    return UniquePtr_1425cc2f0(ptr, &FUN_1425cd2b0);
}
}   // namespace f4m_1425cc2f0

// @f4 0x1425cc350
namespace f4m_1425cc350 {
// bnet callback helpers: copy a bound callback into bnet's heap (and wrap it in an owning pointer).

// bnet's allocation function.
extern void* (*DAT_1465a34b8)(size_t size);

namespace bnet_std {
struct void_t
{
};
}

namespace bnet {

class HttpResponseInfo;

// A completion callback for a request returning R with details A.
template <class R, class A>
class Callback
{
public:
    typedef R ResultType;
    typedef A InfoType;

    Callback(const Callback& other);
    virtual ~Callback();
    virtual void Invoke(ResultType& result, const InfoType& info);

    unsigned char unk008[0x440];
};

// A callback bound to a member function of an object.
template <class CB, class T>
class CallbackBind : public CB
{
public:
    virtual void Invoke(typename CB::ResultType& result, const typename CB::InfoType& info);

    T* object;
    void* method;
};

// Owning pointer that deletes through bnet's allocator.
template <class T>
class UniquePtr
{
public:
    ~UniquePtr();

    T* ptr;
};

namespace _impl {
class Memory
{
public:
    template <class T, class A1>
    static __forceinline T* New(A1 a1) { return new (DAT_1465a34b8(sizeof(T))) T(a1); }
};

class UniquePtrFactory
{
public:
    template <class T>
    static UniquePtr<T> Create(T* p);
};
}

class CallbackFactory
{
public:
    template <class T, class A1>
    static UniquePtr<T> Create(A1 a1);
};

}

namespace bnet { class HttpResponseInfo; }
namespace BSPlatform { class BSCreationClubManager; }

typedef bnet::CallbackBind<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, BSPlatform::BSCreationClubManager> Bind;

// src: PC_PDB_2019 0x1425cc350
template <>
bnet::UniquePtr<Bind> bnet::CallbackFactory::Create<Bind, const Bind&>(const Bind& a1)
{
    return _impl::UniquePtrFactory::Create(_impl::Memory::New<Bind, const Bind&>(a1));
}
}   // namespace f4m_1425cc350

// @f4 0x1425cc3f0
namespace f4m_1425cc3f0 {
extern void* (*DAT_1465a34b8)(size_t);

namespace bnet_std {
struct void_t {};
}

namespace BSPlatform {
class BSCreationClubManager;
}

namespace bnet {

class HttpResponseInfo {};

template <class T>
class UniquePtr {
public:
    ~UniquePtr();
    T* m_ptr;
};

namespace _impl {
class UniquePtrFactory {
public:
    template <class T>
    static UniquePtr<T> Create(T* ptr);
};
}

struct CallbackString {
    uint64_t unk00;
    char buf[0x208];

    CallbackString() : unk00(0) {
        buf[0] = 0;
    }
};

struct CallbackStringShort {
    uint64_t unk00;
    char buf[0x200];

    CallbackStringShort() : unk00(0) {
        buf[0] = 0;
    }
};

struct CallbackHandle {
    uint64_t value;
    uint64_t pad;

    CallbackHandle() : value(~uint64_t(0)) {}
};

template <class TResult, class TArg>
class Callback {
public:
    virtual ~Callback() {}

    Callback(const Callback& other)
        : unk08(other.unk08),
          unk10(other.unk10),
          unk18(other.unk18),
          handle20(),
          str30(),
          str240() {}

    uint64_t unk08;
    uint8_t unk10;
    uint8_t pad11[7];
    uint64_t unk18;
    CallbackHandle handle20;
    CallbackString str30;
    CallbackStringShort str240;
};

template <class TCallback, class TListener>
class CallbackBind : public TCallback {
public:
    CallbackBind(const CallbackBind& other)
        : TCallback(other),
          m_listener(other.m_listener),
          m_fct(other.m_fct) {}

    TListener* m_listener;
    void* m_fct;
};

class CallbackFactory {
public:
    template <class TResult, class TArg>
    static UniquePtr<TResult> Create(TArg&& arg1);
};

// src: PC_PDB_2019 0x1425cc3f0
template <>
UniquePtr<CallbackBind<Callback<bnet_std::void_t, HttpResponseInfo>, BSPlatform::BSCreationClubManager> >
CallbackFactory::Create<
    CallbackBind<Callback<bnet_std::void_t, HttpResponseInfo>, BSPlatform::BSCreationClubManager>,
    CallbackBind<Callback<bnet_std::void_t, HttpResponseInfo>, BSPlatform::BSCreationClubManager> >(
    CallbackBind<Callback<bnet_std::void_t, HttpResponseInfo>, BSPlatform::BSCreationClubManager>&& arg1) {
    typedef CallbackBind<Callback<bnet_std::void_t, HttpResponseInfo>, BSPlatform::BSCreationClubManager> BindType;
    void* mem = DAT_1465a34b8(sizeof(BindType));
    BindType* obj = mem ? new (mem) BindType(arg1) : nullptr;
    return _impl::UniquePtrFactory::Create<BindType>(obj);
}

}
}   // namespace f4m_1425cc3f0

// @f4 0x1425cc4b0
namespace f4m_1425cc4b0 {
extern "C" {
    void FUN_1425cd2e0(void*);
    bool FUN_14259b540(const char*, const char*, const char*, int);
    extern const char DAT_143038420[];
}

struct UniquePtr_1425cc4b0 {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr_1425cc4b0(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (FUN_14259b540("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", DAT_143038420, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr_1425cc4b0();
};

UniquePtr_1425cc4b0 FUN_1425cc4b0(void* ptr) {
    return UniquePtr_1425cc4b0(ptr, &FUN_1425cd2e0);
}
}   // namespace f4m_1425cc4b0

// @f4 0x1425cc510
namespace f4m_1425cc510 {
// src: PC_PDB_2019 0x1425cc510
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*DAT_1465a34b8)(unsigned int size);
extern void *DAT_143048668;
void FUN_14258c640(void *dst, const void *src);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	static void *operator new(unsigned long long size) throw()
	{
		return DAT_1465a34b8((unsigned int)size);
	}
	static void operator delete(void *memory)
	{
		FreeDefaultAlignedAllocation(memory);
	}

	BoundCallback(const BoundCallback &source)
	{
		FUN_14258c640(this, &source);
		vtable = &DAT_143048668;
		first = source.first;
		second = source.second;
	}
};

struct UniquePtr {
	void *ptr;
	void *deleter;
	~UniquePtr()
	{
		if (ptr)
			FreeDefaultAlignedAllocation(ptr);
	}
};

UniquePtr FUN_1425cc4b0(BoundCallback *object);

UniquePtr FUN_1425cc510(const BoundCallback &source)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(source);
	return FUN_1425cc4b0(object);
}
}   // namespace f4m_1425cc510

// @f4 0x1425cc5b0
namespace f4m_1425cc5b0 {
void* FUN_1425cd630(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_1425cc4b0(void* self, void* value);

void* FUN_1425cc5b0(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_1425cd630(input, input, settings, extra, 0);
    FUN_1425cc4b0(self, value);
    return self;
}
}   // namespace f4m_1425cc5b0

// @f4 0x1425cc5e0
namespace f4m_1425cc5e0 {
extern "C" {
    void FUN_1425cd310(void*);
    bool FUN_14259b540(const char*, const char*, const char*, int);
    extern const char DAT_143038420[];
}

struct UniquePtr_1425cc5e0 {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr_1425cc5e0(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (FUN_14259b540("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", DAT_143038420, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr_1425cc5e0();
};

UniquePtr_1425cc5e0 FUN_1425cc5e0(void* ptr) {
    return UniquePtr_1425cc5e0(ptr, &FUN_1425cd310);
}
}   // namespace f4m_1425cc5e0

// @f4 0x1425cc640
namespace f4m_1425cc640 {
// src: PC_PDB_2019 0x1425cc640
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*DAT_1465a34b8)(unsigned int size);
extern void *DAT_143048528;
void FUN_1425d12d0(void *dst, const void *src);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	static void *operator new(unsigned long long size) throw()
	{
		return DAT_1465a34b8((unsigned int)size);
	}
	static void operator delete(void *memory)
	{
		FreeDefaultAlignedAllocation(memory);
	}

	BoundCallback(const BoundCallback &source)
	{
		FUN_1425d12d0(this, &source);
		vtable = &DAT_143048528;
		first = source.first;
		second = source.second;
	}
};

struct UniquePtr {
	void *ptr;
	void *deleter;
	~UniquePtr()
	{
		if (ptr)
			FreeDefaultAlignedAllocation(ptr);
	}
};

UniquePtr FUN_1425cc5e0(BoundCallback *object);

UniquePtr FUN_1425cc640(const BoundCallback &source)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(source);
	return FUN_1425cc5e0(object);
}
}   // namespace f4m_1425cc640

// @f4 0x1425cc6e0
namespace f4m_1425cc6e0 {
void* FUN_1425cd760(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_1425cc5e0(void* self, void* value);

void* FUN_1425cc6e0(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_1425cd760(input, input, settings, extra, 0);
    FUN_1425cc5e0(self, value);
    return self;
}
}   // namespace f4m_1425cc6e0

// @f4 0x1425cc710
namespace f4m_1425cc710 {
extern "C" {
    void FUN_1425cd340(void*);
    bool FUN_14259b540(const char*, const char*, const char*, int);
    extern const char DAT_143038420[];
}

struct UniquePtr_1425cc710 {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr_1425cc710(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (FUN_14259b540("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", DAT_143038420, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr_1425cc710();
};

UniquePtr_1425cc710 FUN_1425cc710(void* ptr) {
    return UniquePtr_1425cc710(ptr, &FUN_1425cd340);
}
}   // namespace f4m_1425cc710

// @f4 0x1425cc770
namespace f4m_1425cc770 {
// src: PC_PDB_2019 0x1425cc770
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*DAT_1465a34b8)(unsigned int size);
extern void *DAT_143048790;
void FUN_1425d1420(void *dst, const void *src);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	static void *operator new(unsigned long long size) throw()
	{
		return DAT_1465a34b8((unsigned int)size);
	}
	static void operator delete(void *memory)
	{
		FreeDefaultAlignedAllocation(memory);
	}

	BoundCallback(const BoundCallback &source)
	{
		FUN_1425d1420(this, &source);
		vtable = &DAT_143048790;
		first = source.first;
		second = source.second;
	}
};

struct UniquePtr {
	void *ptr;
	void *deleter;
	~UniquePtr()
	{
		if (ptr)
			FreeDefaultAlignedAllocation(ptr);
	}
};

UniquePtr FUN_1425cc710(BoundCallback *object);

UniquePtr FUN_1425cc770(const BoundCallback &source)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(source);
	return FUN_1425cc710(object);
}
}   // namespace f4m_1425cc770

// @f4 0x1425cc810
namespace f4m_1425cc810 {
void* FUN_1425cd890(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_1425cc710(void* self, void* value);

void* FUN_1425cc810(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_1425cd890(input, input, settings, extra, 0);
    FUN_1425cc710(self, value);
    return self;
}
}   // namespace f4m_1425cc810

// @f4 0x1425cc840
namespace f4m_1425cc840 {
extern "C" {
    void FUN_1425cd370(void*);
    bool FUN_14259b540(const char*, const char*, const char*, int);
    extern const char DAT_143038420[];
}

struct UniquePtr_1425cc840 {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr_1425cc840(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (FUN_14259b540("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", DAT_143038420, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr_1425cc840();
};

UniquePtr_1425cc840 FUN_1425cc840(void* ptr) {
    return UniquePtr_1425cc840(ptr, &FUN_1425cd370);
}
}   // namespace f4m_1425cc840

// @f4 0x1425cc8a0
namespace f4m_1425cc8a0 {
// src: PC_PDB_2019 0x1425cc8a0
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*DAT_1465a34b8)(unsigned int size);
extern void *DAT_143048498;
void FUN_1425d1570(void *dst, const void *src);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	static void *operator new(unsigned long long size) throw()
	{
		return DAT_1465a34b8((unsigned int)size);
	}
	static void operator delete(void *memory)
	{
		FreeDefaultAlignedAllocation(memory);
	}

	BoundCallback(const BoundCallback &source)
	{
		FUN_1425d1570(this, &source);
		vtable = &DAT_143048498;
		first = source.first;
		second = source.second;
	}
};

struct UniquePtr {
	void *ptr;
	void *deleter;
	~UniquePtr()
	{
		if (ptr)
			FreeDefaultAlignedAllocation(ptr);
	}
};

UniquePtr FUN_1425cc840(BoundCallback *object);

UniquePtr FUN_1425cc8a0(const BoundCallback &source)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(source);
	return FUN_1425cc840(object);
}
}   // namespace f4m_1425cc8a0

// @f4 0x1425cc940
namespace f4m_1425cc940 {
void* FUN_1425cd9c0(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_1425cc840(void* self, void* value);

void* FUN_1425cc940(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_1425cd9c0(input, input, settings, extra, 0);
    FUN_1425cc840(self, value);
    return self;
}
}   // namespace f4m_1425cc940

// @f4 0x1425cc970
namespace f4m_1425cc970 {
extern "C" {
    void FUN_1425cd3a0(void*);
    bool FUN_14259b540(const char*, const char*, const char*, int);
    extern const char DAT_143038420[];
}

struct UniquePtr_1425cc970 {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr_1425cc970(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (FUN_14259b540("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", DAT_143038420, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr_1425cc970();
};

UniquePtr_1425cc970 FUN_1425cc970(void* ptr) {
    return UniquePtr_1425cc970(ptr, &FUN_1425cd3a0);
}
}   // namespace f4m_1425cc970

// @f4 0x1425cc9d0
namespace f4m_1425cc9d0 {
// src: PC_PDB_2019 0x1425cc9d0
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*DAT_1465a34b8)(unsigned int size);
extern void *DAT_143048418;
void FUN_14258ca30(void *dst, const void *src);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	static void *operator new(unsigned long long size) throw()
	{
		return DAT_1465a34b8((unsigned int)size);
	}
	static void operator delete(void *memory)
	{
		FreeDefaultAlignedAllocation(memory);
	}

	BoundCallback(const BoundCallback &source)
	{
		FUN_14258ca30(this, &source);
		vtable = &DAT_143048418;
		first = source.first;
		second = source.second;
	}
};

struct UniquePtr {
	void *ptr;
	void *deleter;
	~UniquePtr()
	{
		if (ptr)
			FreeDefaultAlignedAllocation(ptr);
	}
};

UniquePtr FUN_1425cc970(BoundCallback *object);

UniquePtr FUN_1425cc9d0(const BoundCallback &source)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(source);
	return FUN_1425cc970(object);
}
}   // namespace f4m_1425cc9d0

// @f4 0x1425cca70
namespace f4m_1425cca70 {
void* FUN_1425cdaf0(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_1425cc970(void* self, void* value);

void* FUN_1425cca70(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_1425cdaf0(input, input, settings, extra, 0);
    FUN_1425cc970(self, value);
    return self;
}
}   // namespace f4m_1425cca70

// @f4 0x1425ccaa0
namespace f4m_1425ccaa0 {
extern "C" {
    void FUN_1425cd3d0(void*);
    bool FUN_14259b540(const char*, const char*, const char*, int);
    extern const char DAT_143038420[];
}

struct UniquePtr_1425ccaa0 {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr_1425ccaa0(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (FUN_14259b540("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", DAT_143038420, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr_1425ccaa0();
};

UniquePtr_1425ccaa0 FUN_1425ccaa0(void* ptr) {
    return UniquePtr_1425ccaa0(ptr, &FUN_1425cd3d0);
}
}   // namespace f4m_1425ccaa0

// @f4 0x1425ccb00
namespace f4m_1425ccb00 {
// src: PC_PDB_2019 0x1425ccb00
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*DAT_1465a34b8)(unsigned int size);
extern void *DAT_1430487f8;
void FUN_14258cb80(void *dst, const void *src);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	static void *operator new(unsigned long long size) throw()
	{
		return DAT_1465a34b8((unsigned int)size);
	}
	static void operator delete(void *memory)
	{
		FreeDefaultAlignedAllocation(memory);
	}

	BoundCallback(const BoundCallback &source)
	{
		FUN_14258cb80(this, &source);
		vtable = &DAT_1430487f8;
		first = source.first;
		second = source.second;
	}
};

struct UniquePtr {
	void *ptr;
	void *deleter;
	~UniquePtr()
	{
		if (ptr)
			FreeDefaultAlignedAllocation(ptr);
	}
};

UniquePtr FUN_1425ccaa0(BoundCallback *object);

UniquePtr FUN_1425ccb00(const BoundCallback &source)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(source);
	return FUN_1425ccaa0(object);
}
}   // namespace f4m_1425ccb00

// @f4 0x1425ccba0
namespace f4m_1425ccba0 {
void* FUN_1425cdc20(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_1425ccaa0(void* self, void* value);

void* FUN_1425ccba0(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_1425cdc20(input, input, settings, extra, 0);
    FUN_1425ccaa0(self, value);
    return self;
}
}   // namespace f4m_1425ccba0

// @f4 0x1425ccbd0
namespace f4m_1425ccbd0 {
extern "C" {
    void FUN_1425cd400(void*);
    bool FUN_14259b540(const char*, const char*, const char*, int);
    extern const char DAT_143038420[];
}

struct UniquePtr_1425ccbd0 {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr_1425ccbd0(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (FUN_14259b540("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", DAT_143038420, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr_1425ccbd0();
};

UniquePtr_1425ccbd0 FUN_1425ccbd0(void* ptr) {
    return UniquePtr_1425ccbd0(ptr, &FUN_1425cd400);
}
}   // namespace f4m_1425ccbd0

// @f4 0x1425ccc30
namespace f4m_1425ccc30 {
// src: PC_PDB_2019 0x1425ccc30
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*DAT_1465a34b8)(unsigned int size);
extern void *DAT_1430486c8;
void FUN_14258ccd0(void *dst, const void *src);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	static void *operator new(unsigned long long size) throw()
	{
		return DAT_1465a34b8((unsigned int)size);
	}
	static void operator delete(void *memory)
	{
		FreeDefaultAlignedAllocation(memory);
	}

	BoundCallback(const BoundCallback &source)
	{
		FUN_14258ccd0(this, &source);
		vtable = &DAT_1430486c8;
		first = source.first;
		second = source.second;
	}
};

struct UniquePtr {
	void *ptr;
	void *deleter;
	~UniquePtr()
	{
		if (ptr)
			FreeDefaultAlignedAllocation(ptr);
	}
};

UniquePtr FUN_1425ccbd0(BoundCallback *object);

UniquePtr FUN_1425ccc30(const BoundCallback &source)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(source);
	return FUN_1425ccbd0(object);
}
}   // namespace f4m_1425ccc30

// @f4 0x1425cccd0
namespace f4m_1425cccd0 {
void* FUN_1425cdd50(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_1425ccbd0(void* self, void* value);

void* FUN_1425cccd0(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_1425cdd50(input, input, settings, extra, 0);
    FUN_1425ccbd0(self, value);
    return self;
}
}   // namespace f4m_1425cccd0

// @f4 0x1425ccd00
namespace f4m_1425ccd00 {
extern "C" {
    void FUN_1425cd430(void*);
    bool FUN_14259b540(const char*, const char*, const char*, int);
    extern const char DAT_143038420[];
}

struct UniquePtr_1425ccd00 {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr_1425ccd00(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (FUN_14259b540("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", DAT_143038420, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr_1425ccd00();
};

UniquePtr_1425ccd00 FUN_1425ccd00(void* ptr) {
    return UniquePtr_1425ccd00(ptr, &FUN_1425cd430);
}
}   // namespace f4m_1425ccd00

// @f4 0x1425ccd60
namespace f4m_1425ccd60 {
// src: PC_PDB_2019 0x1425ccd60
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*DAT_1465a34b8)(unsigned int size);
extern void *DAT_143048620;
void FUN_14258ce20(void *dst, const void *src);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	static void *operator new(unsigned long long size) throw()
	{
		return DAT_1465a34b8((unsigned int)size);
	}
	static void operator delete(void *memory)
	{
		FreeDefaultAlignedAllocation(memory);
	}

	BoundCallback(const BoundCallback &source)
	{
		FUN_14258ce20(this, &source);
		vtable = &DAT_143048620;
		first = source.first;
		second = source.second;
	}
};

struct UniquePtr {
	void *ptr;
	void *deleter;
	~UniquePtr()
	{
		if (ptr)
			FreeDefaultAlignedAllocation(ptr);
	}
};

UniquePtr FUN_1425ccd00(BoundCallback *object);

UniquePtr FUN_1425ccd60(const BoundCallback &source)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(source);
	return FUN_1425ccd00(object);
}
}   // namespace f4m_1425ccd60

// @f4 0x1425cce00
namespace f4m_1425cce00 {
void* FUN_1425cde80(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_1425ccd00(void* self, void* value);

void* FUN_1425cce00(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_1425cde80(input, input, settings, extra, 0);
    FUN_1425ccd00(self, value);
    return self;
}
}   // namespace f4m_1425cce00

// @f4 0x1425ccef0
namespace f4m_1425ccef0 {
// src: PC_PDB_2019 0x1425ccef0
// A Bethesda.net callback object's reset of its owning pointer (custom deleter): move the pointer and its
// deleter into a local, release the pointer through the deleter, and let the local's destructor run the
// deleter once more on the now-null pointer.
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
	char pad[0x18];
	DeleterPtrStub owned;
};

void FUN_1425ccef0(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace f4m_1425ccef0

// @f4 0x1425ccf40
namespace f4m_1425ccf40 {
// src: PC_PDB_2019 0x1425ccf40
// A Bethesda.net callback object's reset of its owning pointer (custom deleter): move the pointer and its
// deleter into a local, release the pointer through the deleter, and let the local's destructor run the
// deleter once more on the now-null pointer.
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
	char pad[0x18];
	DeleterPtrStub owned;
};

void FUN_1425ccf40(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace f4m_1425ccf40

// @f4 0x1425ccf90
namespace f4m_1425ccf90 {
// src: PC_PDB_2019 0x1425ccf90
// A Bethesda.net callback object's reset of its owning pointer (custom deleter): move the pointer and its
// deleter into a local, release the pointer through the deleter, and let the local's destructor run the
// deleter once more on the now-null pointer.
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
	char pad[0x18];
	DeleterPtrStub owned;
};

void FUN_1425ccf90(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace f4m_1425ccf90

// @f4 0x1425ccfe0
namespace f4m_1425ccfe0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425ccfe0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425ccfe0
