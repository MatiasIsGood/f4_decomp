// src/f4staging/f4blk_142580000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <cstring>
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x1425860a0
namespace f4m_1425860a0 {
struct BSString {
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
    uint32_t pad;

    const char* c_str() const {
        return pString ? pString : "";
    }
};

namespace BSTArrayInternal {
void SwapElements(void* apFirst, void* apSecond, void* apTemp, uint32_t auiSize);
}

template <typename T, typename Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) {
        return static_cast<T*>(this->data)[index];
    }

    void Swap(uint32_t a, uint32_t b) {
        char temp[sizeof(T)];
        BSTArrayInternal::SwapElements(&(*this)[a], &(*this)[b], temp, sizeof(T));
    }
};

struct CompareStrings {
    bool operator()(const BSString& a, const BSString& b) const {
        return std::strcmp(a.c_str(), b.c_str()) > 0;
    }
};

uint32_t FUN_1425860a0(BSTArray<BSString>& arArray, const CompareStrings& arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex) {
    uint32_t iLeft = aiLowIndex;
    uint32_t iRight = aiHighIndex;
    BSString* pPivot = &arArray[aiLowIndex];
    while (iLeft < iRight) {
        while (iLeft < iRight && arFunctor(arArray[iRight], *pPivot)) {
            --iRight;
        }
        while (iLeft < iRight && !arFunctor(arArray[iLeft], *pPivot)) {
            ++iLeft;
        }
        if (iLeft < iRight) {
            arArray.Swap(iLeft, iRight);
        }
    }
    arArray.Swap(aiLowIndex, iRight);
    return iRight;
}
}   // namespace f4m_1425860a0

// @f4 0x142586200
namespace f4m_142586200 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int FUN_1425860a0(SortedRange* range, void* items, unsigned int low, unsigned int high);

void FUN_142586200(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = FUN_1425860a0(range, items, low, high);
        if (split != 0) {
            FUN_142586200(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_142586200

// @f4 0x142586290
namespace f4m_142586290 {
extern "C" {
    void FUN_1425876d0(void*);
    bool FUN_14259b540(const char*, const char*, const char*, int);
    extern const char DAT_143038420[];
}

struct UniquePtr_142586290 {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr_142586290(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (FUN_14259b540("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", DAT_143038420, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr_142586290();
};

UniquePtr_142586290 FUN_142586290(void* ptr) {
    return UniquePtr_142586290(ptr, &FUN_1425876d0);
}
}   // namespace f4m_142586290

// @f4 0x1425862f0
namespace f4m_1425862f0 {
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
namespace BSPlatform { class BSModsManager; }

typedef bnet::CallbackBind<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, BSPlatform::BSModsManager> Bind;

// src: PC_PDB_2019 0x1425862f0
template <>
bnet::UniquePtr<Bind> bnet::CallbackFactory::Create<Bind, const Bind&>(const Bind& a1)
{
    return _impl::UniquePtrFactory::Create(_impl::Memory::New<Bind, const Bind&>(a1));
}
}   // namespace f4m_1425862f0

// @f4 0x142586390
namespace f4m_142586390 {
struct Src {
    uint8_t pad0[0x8];
    uint64_t a;
    uint8_t b;
    uint8_t pad11[0x7];
    uint64_t c;
    uint8_t pad20[0x428];
    uint64_t d;
    uint64_t e;
};

extern "C" void* DAT_14303b2f8;
extern "C" void* DAT_14303b330;
extern "C" void* (*DAT_1465a34b8)(uint64_t size);
extern "C" void* FUN_142586290(void* self, void* obj);

struct Obj {
    void* volatile vtable;
    uint64_t a;
    uint8_t b;
    uint8_t pad11[0x7];
    volatile uint64_t c;
    volatile int64_t d;
    uint8_t pad28[0x8];
    volatile uint64_t e;
    volatile uint8_t f;
    uint8_t pad39[0x207];
    volatile uint64_t g;
    volatile uint8_t h;
    uint8_t pad249[0x1ff];
    uint64_t i;
    uint64_t j;

    Obj(Src* src)
    {
        vtable = &DAT_14303b2f8;
        a = src->a;
        b = src->b;
        c = src->c;
        d = -1;
        e = 0;
        f = 0;
        g = 0;
        h = 0;
        vtable = &DAT_14303b330;
        i = src->d;
        j = src->e;
    }
};

struct Guard {
    volatile uint32_t v;
    uint32_t pad;
    uint64_t q;
};

void* FUN_142586390(void* self, Src* src)
{
    Guard guard;
    guard.v = 0;
    void* mem = DAT_1465a34b8(0x458);
    Obj* obj = mem ? new (mem) Obj(src) : 0;
    FUN_142586290(self, obj);
    return self;
}
}   // namespace f4m_142586390

// @f4 0x142586450
namespace f4m_142586450 {
extern "C" {
    void FUN_142587700(void*);
    bool FUN_14259b540(const char*, const char*, const char*, int);
    extern const char DAT_143038420[];
}

struct UniquePtr_142586450 {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr_142586450(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (FUN_14259b540("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", DAT_143038420, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr_142586450();
};

UniquePtr_142586450 FUN_142586450(void* ptr) {
    return UniquePtr_142586450(ptr, &FUN_142587700);
}
}   // namespace f4m_142586450

// @f4 0x1425864b0
namespace f4m_1425864b0 {
// src: PC_PDB_2019 0x1425864b0
// Change from candidate_retval: split allocation and construction (class operator new +
// placement new) so each step can keep its own EH slot for the pointer (note next idea;
// L0429: <new> forces a cleanup scope).
extern void *(*DAT_1465a34b8)(unsigned int size);
extern void *DAT_14303b858;
void FUN_14258c4f0(void *dst, const void *src);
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
		FUN_14258c4f0(this, &source);
		vtable = &DAT_14303b858;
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

UniquePtr FUN_142586450(BoundCallback *object);

UniquePtr FUN_1425864b0(const BoundCallback &source)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(source);
	return FUN_142586450(object);
}
}   // namespace f4m_1425864b0

// @f4 0x142586550
namespace f4m_142586550 {
void* FUN_142587a20(void* source, void* reference, void* context, void* userData, int flags);
void FUN_142586450(void* object, void* value);

void* FUN_142586550(void* object, void* source, void* context, void* userData)
{
    void* value = FUN_142587a20(source, source, context, userData, 0);
    FUN_142586450(object, value);
    return object;
}
}   // namespace f4m_142586550

// @f4 0x142586580
namespace f4m_142586580 {
extern "C" {
    void FUN_142587730(void*);
    bool FUN_14259b540(const char*, const char*, const char*, int);
    extern const char DAT_143038420[];
}

struct UniquePtr_142586580 {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr_142586580(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (FUN_14259b540("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", DAT_143038420, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr_142586580();
};

UniquePtr_142586580 FUN_142586580(void* ptr) {
    return UniquePtr_142586580(ptr, &FUN_142587730);
}
}   // namespace f4m_142586580

// @f4 0x1425865e0
namespace f4m_1425865e0 {
// src: PC_PDB_2019 0x1425865e0
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*DAT_1465a34b8)(unsigned int size);
extern void *DAT_14303b718;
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
		vtable = &DAT_14303b718;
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

UniquePtr FUN_142586580(BoundCallback *object);

UniquePtr FUN_1425865e0(const BoundCallback &source)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(source);
	return FUN_142586580(object);
}
}   // namespace f4m_1425865e0

// @f4 0x142586680
namespace f4m_142586680 {
void* FUN_142587b50(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_142586580(void* self, void* value);

void* FUN_142586680(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_142587b50(input, input, settings, extra, 0);
    FUN_142586580(self, value);
    return self;
}
}   // namespace f4m_142586680

// @f4 0x1425866b0
namespace f4m_1425866b0 {
extern "C" {
    void FUN_142587760(void*);
    bool FUN_14259b540(const char*, const char*, const char*, int);
    extern const char DAT_143038420[];
}

struct UniquePtr_1425866b0 {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr_1425866b0(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (FUN_14259b540("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", DAT_143038420, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr_1425866b0();
};

UniquePtr_1425866b0 FUN_1425866b0(void* ptr) {
    return UniquePtr_1425866b0(ptr, &FUN_142587760);
}
}   // namespace f4m_1425866b0

// @f4 0x142586710
namespace f4m_142586710 {
// src: PC_PDB_2019 0x142586710
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*DAT_1465a34b8)(unsigned int size);
extern void *DAT_14303b510;
void FUN_14258c790(void *dst, const void *src);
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
		FUN_14258c790(this, &source);
		vtable = &DAT_14303b510;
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

UniquePtr FUN_1425866b0(BoundCallback *object);

UniquePtr FUN_142586710(const BoundCallback &source)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(source);
	return FUN_1425866b0(object);
}
}   // namespace f4m_142586710

// @f4 0x1425867b0
namespace f4m_1425867b0 {
void* FUN_142587c80(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_1425866b0(void* self, void* value);

void* FUN_1425867b0(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_142587c80(input, input, settings, extra, 0);
    FUN_1425866b0(self, value);
    return self;
}
}   // namespace f4m_1425867b0

// @f4 0x1425867e0
namespace f4m_1425867e0 {
extern "C" {
    void FUN_142587790(void*);
    bool FUN_14259b540(const char*, const char*, const char*, int);
    extern const char DAT_143038420[];
}

struct UniquePtr_1425867e0 {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr_1425867e0(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (FUN_14259b540("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", DAT_143038420, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr_1425867e0();
};

UniquePtr_1425867e0 FUN_1425867e0(void* ptr) {
    return UniquePtr_1425867e0(ptr, &FUN_142587790);
}
}   // namespace f4m_1425867e0

// @f4 0x142586840
namespace f4m_142586840 {
// src: PC_PDB_2019 0x142586840 (bnet::CallbackFactory::Create<CallbackBind<...>, const CallbackBind<...>&>, BSModsManager.cpp)

namespace BSPlatform
{
	class BSModsManager;
}

namespace bnet
{
	extern void* (*DAT_1465a34b8)(unsigned __int64 size);
	class UgcChunkUploadResult;

	class HttpResponseInfo
	{
	public:
		__int64 m_statusCode;
		__int64 m_contentLength;
		__int64 m_bytesReceived;
		unsigned __int64 m_headersLength;
		char m_headers[0x208];
		unsigned __int64 m_bodyLength;
		char m_body[0x200];
	};

	template <class T>
	class UniquePtr
	{
	public:
		~UniquePtr()
		{
			if (m_ptr)
				m_deleter(m_ptr);
		}

		T* m_ptr;
		void (*m_deleter)(T*);
	};

	template <class R, class I>
	class Callback
	{
	public:
		Callback(const Callback& other);
		virtual ~Callback();

		void* m_context;
		bool m_dataSet;
		R m_result;
		I m_info;
	};

	template <class C, class L>
	class CallbackBind : public C
	{
	public:
		L* m_listener;
		void (*m_fct)(L*);
	};

	namespace _impl
	{
		class UniquePtrFactory
		{
		public:
			template <class T>
			static UniquePtr<T> Create(T* ptr);
		};
	}

	class CallbackFactory
	{
	public:
		template <class T, class A>
		static UniquePtr<T> Create(A arg1);
	};

	template <class T, class A>
	UniquePtr<T> CallbackFactory::Create(A arg1)
	{
		return _impl::UniquePtrFactory::Create<T>(new (DAT_1465a34b8(sizeof(T))) T(arg1));
	}

	typedef CallbackBind<Callback<UniquePtr<UgcChunkUploadResult>, HttpResponseInfo>, BSPlatform::BSModsManager> UgcChunkUploadBind;
	template UniquePtr<UgcChunkUploadBind> CallbackFactory::Create<UgcChunkUploadBind, const UgcChunkUploadBind&>(const UgcChunkUploadBind& arg1);
}
}   // namespace f4m_142586840

// @f4 0x1425868e0
namespace f4m_1425868e0 {
void* FUN_142587db0(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_1425867e0(void* self, void* value);

void* FUN_1425868e0(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_142587db0(input, input, settings, extra, 0);
    FUN_1425867e0(self, value);
    return self;
}
}   // namespace f4m_1425868e0

// @f4 0x142586910
namespace f4m_142586910 {
extern "C" {
    void FUN_1425877c0(void*);
    bool FUN_14259b540(const char*, const char*, const char*, int);
    extern const char DAT_143038420[];
}

struct UniquePtr_142586910 {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr_142586910(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (FUN_14259b540("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", DAT_143038420, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr_142586910();
};

UniquePtr_142586910 FUN_142586910(void* ptr) {
    return UniquePtr_142586910(ptr, &FUN_1425877c0);
}
}   // namespace f4m_142586910

// @f4 0x142586970
namespace f4m_142586970 {
// src: PC_PDB_2019 0x142586970
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*DAT_1465a34b8)(unsigned int size);
extern void *DAT_14303b3b8;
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
		vtable = &DAT_14303b3b8;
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

UniquePtr FUN_142586910(BoundCallback *object);

UniquePtr FUN_142586970(const BoundCallback &source)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(source);
	return FUN_142586910(object);
}
}   // namespace f4m_142586970

// @f4 0x142586a10
namespace f4m_142586a10 {
void* FUN_142587ee0(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_142586910(void* self, void* value);

void* FUN_142586a10(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_142587ee0(input, input, settings, extra, 0);
    FUN_142586910(self, value);
    return self;
}
}   // namespace f4m_142586a10

// @f4 0x142586a40
namespace f4m_142586a40 {
extern "C" {
    void FUN_1425877f0(void*);
    bool FUN_14259b540(const char*, const char*, const char*, int);
    extern const char DAT_143038420[];
}

struct UniquePtr_142586a40 {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr_142586a40(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (FUN_14259b540("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", DAT_143038420, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr_142586a40();
};

UniquePtr_142586a40 FUN_142586a40(void* ptr) {
    return UniquePtr_142586a40(ptr, &FUN_1425877f0);
}
}   // namespace f4m_142586a40

// @f4 0x142586aa0
namespace f4m_142586aa0 {
// src: PC_PDB_2019 0x142586aa0
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*DAT_1465a34b8)(unsigned int size);
extern void *DAT_14303b2a8;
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
		vtable = &DAT_14303b2a8;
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

UniquePtr FUN_142586a40(BoundCallback *object);

UniquePtr FUN_142586aa0(const BoundCallback &source)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(source);
	return FUN_142586a40(object);
}
}   // namespace f4m_142586aa0

// @f4 0x142586b40
namespace f4m_142586b40 {
void* FUN_142588010(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_142586a40(void* self, void* value);

void* FUN_142586b40(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_142588010(input, input, settings, extra, 0);
    FUN_142586a40(self, value);
    return self;
}
}   // namespace f4m_142586b40

// @f4 0x142586b70
namespace f4m_142586b70 {
extern "C" {
    void FUN_142587820(void*);
    bool FUN_14259b540(const char*, const char*, const char*, int);
    extern const char DAT_143038420[];
}

struct UniquePtr_142586b70 {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr_142586b70(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (FUN_14259b540("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", DAT_143038420, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr_142586b70();
};

UniquePtr_142586b70 FUN_142586b70(void* ptr) {
    return UniquePtr_142586b70(ptr, &FUN_142587820);
}
}   // namespace f4m_142586b70

// @f4 0x142586bd0
namespace f4m_142586bd0 {
// src: PC_PDB_2019 0x142586bd0
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*DAT_1465a34b8)(unsigned int size);
extern void *DAT_14303b7b8;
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
		vtable = &DAT_14303b7b8;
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

UniquePtr FUN_142586b70(BoundCallback *object);

UniquePtr FUN_142586bd0(const BoundCallback &source)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(source);
	return FUN_142586b70(object);
}
}   // namespace f4m_142586bd0

// @f4 0x142586c70
namespace f4m_142586c70 {
void* FUN_142588140(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_142586b70(void* self, void* value);

void* FUN_142586c70(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_142588140(input, input, settings, extra, 0);
    FUN_142586b70(self, value);
    return self;
}
}   // namespace f4m_142586c70

// @f4 0x142586ca0
namespace f4m_142586ca0 {
// The function that releases the owned pointer.  src: traced callee
extern "C" void FUN_142587850(void* object);

// Reports a failed assert and asks the caller to break.  src: reasoned name
extern "C" bool FUN_14259b540(const char* expression, const char* message,
                              const char* file, uint32_t line);

// The owning pointer: the target and the function that releases it.
// src: RTTI (bnet UniquePtrFactory.h)
struct UniquePtr {
    void* m_ptr;                    // 0x00
    void (*m_deleter)(void*);       // 0x08
};

// The factory's scratch word, published while the pointer is installed.
// src: reasoned name
struct FactoryState {
    volatile int32_t state;         // 0x00
    char pad[0x0c];
};

// The leaker diagnostic and the source location it is raised from.
// src: string in the executable
static const char* const kExpression = "m_ptr == nullptr || m_deleter != nullptr";
static const char* const kMessage = "Expected no deleter with null pointer";
static const char* const kFile =
    "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\impl/memory/UniquePtrFactory.h";

// Takes ownership of the pointer with the factory's deleter and rejects a null
// pointer that would otherwise carry a deleter.  src: reasoned name
UniquePtr* FUN_142586ca0(UniquePtr* self, void* ptr)
{
    FactoryState state = { 0 };

    self->m_ptr = ptr;
    self->m_deleter = FUN_142587850;

    if (ptr != NULL && self->m_deleter == NULL)
    {
        if (FUN_14259b540(kExpression, kMessage, kFile, 0x5a))
            __debugbreak();
    }

    return self;
}
}   // namespace f4m_142586ca0

// @f4 0x142586d00
namespace f4m_142586d00 {
// src: PC_PDB_2019 0x142586d00
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*DAT_1465a34b8)(unsigned int size);
extern void *DAT_14303b640;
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
		vtable = &DAT_14303b640;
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

UniquePtr FUN_142586ca0(BoundCallback *object);

UniquePtr FUN_142586d00(const BoundCallback &source)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(source);
	return FUN_142586ca0(object);
}
}   // namespace f4m_142586d00

// @f4 0x142586da0
namespace f4m_142586da0 {
void* FUN_142588270(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_142586ca0(void* self, void* value);

void* FUN_142586da0(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_142588270(input, input, settings, extra, 0);
    FUN_142586ca0(self, value);
    return self;
}
}   // namespace f4m_142586da0

// @f4 0x142586f10
namespace f4m_142586f10 {
// src: PC_PDB_2019 0x142586f10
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

void FUN_142586f10(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace f4m_142586f10

// @f4 0x142586f60
namespace f4m_142586f60 {
// src: PC_PDB_2019 0x142586f60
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

void FUN_142586f60(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace f4m_142586f60

// @f4 0x142586fb0
namespace f4m_142586fb0 {
namespace bnet {

class FileChunk;
class HttpResponseInfo;
enum BNetError { BNetError_None };

template <class T>
class UniquePtr
{
public:
    typedef void (*Deleter)(T*);

    UniquePtr() throw() : ptr(0), deleter(0) {}
    __forceinline void Take(UniquePtr& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.ptr;
        other.ptr = 0;
        ptr = takenPtr;
    }
    void reset()
    {
        if (deleter)
            deleter(ptr);
        ptr = 0;
    }
    ~UniquePtr()
    {
        if (deleter)
            deleter(ptr);
    }

    T* ptr;             // 0x00
    Deleter deleter;    // 0x08
};

class BaseCallback
{
public:
    virtual ~BaseCallback() throw() {}
    uint64_t m_operationId;     // 0x08
    bool m_dataSet;             // 0x10
};

template <class R, class A>
class Callback : public BaseCallback
{
public:
    R m_data;                   // 0x18
    BNetError m_error;          // 0x28
    char m_status[0x400];       // 0x30

private:
    template <class T> void DefaultData();
};

// src: PC_PDB_2019 0x142586fb0
template <class R, class A>
template <class T>
void Callback<R, A>::DefaultData()
{
    T old;
    old.Take(m_data);
    old.reset();
}

template void Callback<UniquePtr<FileChunk>, HttpResponseInfo>::DefaultData<UniquePtr<FileChunk> >();

}
}   // namespace f4m_142586fb0
