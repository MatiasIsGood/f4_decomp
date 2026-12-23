// src/f4staging/f4blk_1425b0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray_inst.h"
#include <memory>
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1425b8010
namespace f4m_1425b8010 {
typedef void (*Callback)(void* apA, int aiB, void* apC, void* apD, void* apE, void* apF);

void FUN_1425b8010(void** apThis, int* apB, void** apC, void* apD)
{
	reinterpret_cast<Callback>(apThis[0])(apThis[6], *apB, *apC, apD, apThis[2], apThis[1]);
}
}   // namespace f4m_1425b8010

// @f4 0x1425b80b0
namespace f4m_1425b80b0 {
namespace BSTArrayInternal
{
    // Swaps two elements of auiSize bytes through the caller's scratch buffer.
    void SwapElements(void* apFirst, void* apSecond, void* apTemp, uint32_t auiSize);
}

// The string storage policy (empty: the string's fields hold the buffer).  src: PC_PDB_2019 BSStringT<char,-1,DynamicMemoryManagementPol>
template <class CharT, int MaxLen>
struct DynamicMemoryManagementPol
{
};

// The engine's counted string.  src: PC_PDB_2019 BSStringT<char,-1,DynamicMemoryManagementPol>
template <class CharT, int MaxLen, template <class, int> class Policy>
class BSStringT : public Policy<CharT, MaxLen>
{
public:
    CharT* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

namespace BSPlatform
{
    // One legal document shown at sign-in.  src: PC_PDB_2019 BSPlatform::BSLegalDocument
    class BSLegalDocument
    {
    public:
        enum DocumentType
        {
        };

        int iDocumentId;
        DocumentType eType;
        BSStringT<char, -1, DynamicMemoryManagementPol> sInternalName;
        BSStringT<char, -1, DynamicMemoryManagementPol> sInternalType;
        BSStringT<char, -1, DynamicMemoryManagementPol> sInternalURL;
        std::unique_ptr<char[]> upBody;
    };
}

// The sort's ordering of legal documents by type: negative, zero or positive.
// src: reasoned (stands in for the account manager's sort lambda; the code compares eType only)
struct LegalDocumentTypeOrder
{
    int operator()(const BSPlatform::BSLegalDocument& arA, const BSPlatform::BSLegalDocument& arB) const
    {
        if (arA.eType < arB.eType)
            return -1;
        return arA.eType > arB.eType;
    }
};

// Quicksort partition step: the low element is the pivot; elements that order after it move above the
// split point, and the pivot is swapped to its final index, which is returned.
// src: PC_PDB_2019 0x1425b80b0
unsigned int ArrayPartitionRecursive(BSTArray<BSPlatform::BSLegalDocument, BSTArrayHeapAllocator>& arArray,
                                     const LegalDocumentTypeOrder& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    char acTemp[sizeof(BSPlatform::BSLegalDocument)];
    const BSPlatform::BSLegalDocument& kPivot = static_cast<BSPlatform::BSLegalDocument*>(arArray.data)[aiLowIndex];
    unsigned int uiLow = aiLowIndex;
    unsigned int uiHigh = aiHighIndex;
    size_t uiStart = aiLowIndex;  // Q14: 64-bit scan start keeps the game's register for it
    while (uiLow < uiHigh)
    {
        // Q14: one element pointer per scan (re-read after each swap) gives the game's block layout
        const BSPlatform::BSLegalDocument* pHigh = static_cast<const BSPlatform::BSLegalDocument*>(arArray.data);
        while (uiLow < uiHigh && arFunctor(pHigh[uiHigh], kPivot) > 0)
            --uiHigh;
        const BSPlatform::BSLegalDocument* pDocuments = static_cast<const BSPlatform::BSLegalDocument*>(arArray.data);
        for (size_t uiScan = uiStart; uiLow < uiHigh && arFunctor(pDocuments[uiScan], kPivot) <= 0; ++uiScan)
            ++uiLow;
        if (uiLow < uiHigh)
        {
            uiStart = uiLow;  // Q14: set before the swap, as the game does
            BSTArrayInternal::SwapElements(&static_cast<BSPlatform::BSLegalDocument*>(arArray.data)[uiLow],
                                           &static_cast<BSPlatform::BSLegalDocument*>(arArray.data)[uiHigh],
                                           acTemp, sizeof(BSPlatform::BSLegalDocument));
        }
    }
    BSTArrayInternal::SwapElements(&static_cast<BSPlatform::BSLegalDocument*>(arArray.data)[aiLowIndex],
                                   &static_cast<BSPlatform::BSLegalDocument*>(arArray.data)[uiHigh],
                                   acTemp, sizeof(BSPlatform::BSLegalDocument));
    return uiHigh;
}
}   // namespace f4m_1425b80b0

// @f4 0x1425b81c0
namespace f4m_1425b81c0 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int FUN_1425b80b0(SortedRange* range, void* items, unsigned int low, unsigned int high);

void FUN_1425b81c0(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = FUN_1425b80b0(range, items, low, high);
        if (split != 0) {
            FUN_1425b81c0(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_1425b81c0

// @f4 0x1425b8250
namespace f4m_1425b8250 {
// src: PC_PDB_2019 0x1425b8250
// BSTArray<BSPlatform::BSEntitlement,BSTArrayHeapAllocator>::ConstructItems<BSPlatform::BSEntitlement const&>
// (BSPlatform/BSBNetAccountManager.cpp)

class DynamicMemoryManagementPol {
};

template <class T, int N, class Policy>
class BSStringT : public Policy {
public:
    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;

    BSStringT(const BSStringT& o) : pString(0), sLen(0), sMaxLen(0)
    {
        Set(o.pString ? o.pString : "", 0);
    }
    ~BSStringT();
    bool Set(const T* apString, unsigned __int64 auiMaxLen);
};

namespace BSPlatform {
class BSEntitlement {
public:
    enum Status { eNone };
    int iEntitlementId;
    int iMappingId;
    Status eStatus;
    BSStringT<char, -1, DynamicMemoryManagementPol> sName;
    BSStringT<char, -1, DynamicMemoryManagementPol> sDescription;
};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    template <class A0>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0);
};

template <class T, class Allocator>
template <class A0>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0)
{
    T* p = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        ::new (p) T(aP0);
        ++p;
    }
}

template void BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator>::ConstructItems<const BSPlatform::BSEntitlement&>(unsigned int, unsigned int, const BSPlatform::BSEntitlement&);
}   // namespace f4m_1425b8250

// @f4 0x1425b84d0
namespace f4m_1425b84d0 {
extern "C" {
    void FUN_1425b9230(void*);
    bool FUN_14259b540(const char*, const char*, const char*, int);
    extern const char DAT_143038420[];
}

struct UniquePtr_1425b84d0 {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr_1425b84d0(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (FUN_14259b540("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", DAT_143038420, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr_1425b84d0();
};

UniquePtr_1425b84d0 FUN_1425b84d0(void* ptr) {
    return UniquePtr_1425b84d0(ptr, &FUN_1425b9230);
}
}   // namespace f4m_1425b84d0

// @f4 0x1425b8530
namespace f4m_1425b8530 {
extern "C" {
    void FUN_1425b9350(void*);
    bool FUN_14259b540(const char*, const char*, const char*, int);
    extern const char DAT_143038420[];
}

struct UniquePtr_1425b8530 {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr_1425b8530(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (FUN_14259b540("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", DAT_143038420, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr_1425b8530();
};

UniquePtr_1425b8530 FUN_1425b8530(void* ptr) {
    return UniquePtr_1425b8530(ptr, &FUN_1425b9350);
}
}   // namespace f4m_1425b8530

// @f4 0x1425b8590
namespace f4m_1425b8590 {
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
namespace BSPlatform { class BSBNetAccountManager; }

typedef bnet::CallbackBind<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, BSPlatform::BSBNetAccountManager> Bind;

// src: PC_PDB_2019 0x1425b8590
template <>
bnet::UniquePtr<Bind> bnet::CallbackFactory::Create<Bind, const Bind&>(const Bind& a1)
{
    return _impl::UniquePtrFactory::Create(_impl::Memory::New<Bind, const Bind&>(a1));
}
}   // namespace f4m_1425b8590

// @f4 0x1425b8630
namespace f4m_1425b8630 {
namespace BSPlatform
{
class BSBNetAccountManager;
}

extern void* (*DAT_1465a34b8)(size_t);

namespace bnet_std
{
struct void_t
{
};
}

namespace bnet
{
class BaseCallback
{
public:
    virtual ~BaseCallback();
};

enum BNetError : unsigned __int64
{
    kNoError = 0
};

template <class T>
class UniquePtr
{
public:
    UniquePtr(const UniquePtr& other);
    ~UniquePtr();

private:
    T* m_ptr;
};

namespace _impl
{
template <class T>
class StdAllocator
{
};

template <size_t N, size_t A, size_t B, class Alloc>
class FixedString
{
public:
    FixedString()
    {
        m_length = 0;
        m_buffer[0] = '\0';
    }

private:
    char m_dynamicBuffer[8];
    unsigned __int64 m_length;
    char m_buffer[N];
};
}

class HttpResponseInfo
{
public:
    HttpResponseInfo() : m_status(-1), m_code(-1) {}

private:
    int m_status;
    int m_code;
    _impl::FixedString<512, 0, 0, _impl::StdAllocator<char>> m_serverMessage;
    _impl::FixedString<512, 0, 0, _impl::StdAllocator<char>> m_additionalInformation;
};

template <class Data, class Status>
class Callback : public BaseCallback
{
public:
    Callback();
    Callback(Callback&& other)
        : m_operationId(other.m_operationId),
          m_dataSet(other.m_dataSet),
          m_data(static_cast<Data&&>(other.m_data)),
          m_error(other.m_error),
          m_status()
    {
    }
    virtual ~Callback();

private:
    unsigned __int64 m_operationId;
    bool m_dataSet;
    Data m_data;
    BNetError m_error;
    Status m_status;
};

template <class Base, class Listener>
class CallbackBind : public Base
{
public:
    CallbackBind(CallbackBind&& other)
        : Base(static_cast<Base&&>(other)), m_listener(other.m_listener), m_fct(other.m_fct)
    {
    }
    virtual ~CallbackBind();

private:
    Listener* m_listener;
    void (*m_fct)();
};

typedef Callback<bnet_std::void_t, HttpResponseInfo> VoidCallback;
typedef CallbackBind<VoidCallback, BSPlatform::BSBNetAccountManager> BoundAccountCallback;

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
    template <class T, class Arg>
    static UniquePtr<T> Create(Arg&& arg1);
};

// src: PC_PDB_2019 0x1425b8630
template <>
UniquePtr<BoundAccountCallback> CallbackFactory::Create<BoundAccountCallback, BoundAccountCallback>(
    BoundAccountCallback&& arg1)
{
    void* ptr = DAT_1465a34b8(sizeof(BoundAccountCallback));
    BoundAccountCallback* callback = ::new (ptr) BoundAccountCallback(static_cast<BoundAccountCallback&&>(arg1));
    return _impl::UniquePtrFactory::Create(callback);
}
}
}   // namespace f4m_1425b8630

// @f4 0x1425b86f0
namespace f4m_1425b86f0 {
extern "C" {
    void FUN_1425b9380(void*);
    bool FUN_14259b540(const char*, const char*, const char*, int);
    extern const char DAT_143038420[];
}

struct UniquePtr_1425b86f0 {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr_1425b86f0(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (FUN_14259b540("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", DAT_143038420, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr_1425b86f0();
};

UniquePtr_1425b86f0 FUN_1425b86f0(void* ptr) {
    return UniquePtr_1425b86f0(ptr, &FUN_1425b9380);
}
}   // namespace f4m_1425b86f0

// @f4 0x1425b8750
namespace f4m_1425b8750 {
// src: PC_PDB_2019 0x1425b8750
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*DAT_1465a34b8)(unsigned int size);
extern void *DAT_143045e20;
void FUN_1425bb4c0(void *dst, const void *src);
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
		FUN_1425bb4c0(this, &source);
		vtable = &DAT_143045e20;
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

UniquePtr FUN_1425b86f0(BoundCallback *object);

UniquePtr FUN_1425b8750(const BoundCallback &source)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(source);
	return FUN_1425b86f0(object);
}
}   // namespace f4m_1425b8750

// @f4 0x1425b87f0
namespace f4m_1425b87f0 {
void* FUN_1425b9670(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_1425b86f0(void* self, void* value);

void* FUN_1425b87f0(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_1425b9670(input, input, settings, extra, 0);
    FUN_1425b86f0(self, value);
    return self;
}
}   // namespace f4m_1425b87f0

// @f4 0x1425b8820
namespace f4m_1425b8820 {
extern "C" {
    void FUN_1425b93b0(void*);
    bool FUN_14259b540(const char*, const char*, const char*, int);
    extern const char DAT_143038420[];
}

struct UniquePtr_1425b8820 {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr_1425b8820(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (FUN_14259b540("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", DAT_143038420, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr_1425b8820();
};

UniquePtr_1425b8820 FUN_1425b8820(void* ptr) {
    return UniquePtr_1425b8820(ptr, &FUN_1425b93b0);
}
}   // namespace f4m_1425b8820

// @f4 0x1425b8880
namespace f4m_1425b8880 {
// src: PC_PDB_2019 0x1425b8880
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*DAT_1465a34b8)(unsigned int size);
extern void *DAT_143045f20;
void FUN_1425bb610(void *dst, const void *src);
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
		FUN_1425bb610(this, &source);
		vtable = &DAT_143045f20;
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

UniquePtr FUN_1425b8820(BoundCallback *object);

UniquePtr FUN_1425b8880(const BoundCallback &source)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(source);
	return FUN_1425b8820(object);
}
}   // namespace f4m_1425b8880

// @f4 0x1425b8920
namespace f4m_1425b8920 {
void* FUN_1425b97a0(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_1425b8820(void* self, void* value);

void* FUN_1425b8920(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_1425b97a0(input, input, settings, extra, 0);
    FUN_1425b8820(self, value);
    return self;
}
}   // namespace f4m_1425b8920

// @f4 0x1425b8950
namespace f4m_1425b8950 {
extern "C" {
    void FUN_1425b93e0(void*);
    bool FUN_14259b540(const char*, const char*, const char*, int);
    extern const char DAT_143038420[];
}

struct UniquePtr_1425b8950 {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr_1425b8950(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (FUN_14259b540("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", DAT_143038420, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr_1425b8950();
};

UniquePtr_1425b8950 FUN_1425b8950(void* ptr) {
    return UniquePtr_1425b8950(ptr, &FUN_1425b93e0);
}
}   // namespace f4m_1425b8950

// @f4 0x1425b89b0
namespace f4m_1425b89b0 {
// src: PC_PDB_2019 0x1425b89b0
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*DAT_1465a34b8)(unsigned int size);
extern void *DAT_143045cd0;
void FUN_1425bb760(void *dst, const void *src);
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
		FUN_1425bb760(this, &source);
		vtable = &DAT_143045cd0;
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

UniquePtr FUN_1425b8950(BoundCallback *object);

UniquePtr FUN_1425b89b0(const BoundCallback &source)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(source);
	return FUN_1425b8950(object);
}
}   // namespace f4m_1425b89b0

// @f4 0x1425b8a50
namespace f4m_1425b8a50 {
void* FUN_1425b98d0(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_1425b8950(void* self, void* value);

void* FUN_1425b8a50(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_1425b98d0(input, input, settings, extra, 0);
    FUN_1425b8950(self, value);
    return self;
}
}   // namespace f4m_1425b8a50

// @f4 0x1425b8a80
namespace f4m_1425b8a80 {
extern "C" {
    void FUN_1425b9410(void*);
    bool FUN_14259b540(const char*, const char*, const char*, int);
    extern const char DAT_143038420[];
}

struct UniquePtr_1425b8a80 {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr_1425b8a80(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (FUN_14259b540("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", DAT_143038420, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr_1425b8a80();
};

UniquePtr_1425b8a80 FUN_1425b8a80(void* ptr) {
    return UniquePtr_1425b8a80(ptr, &FUN_1425b9410);
}
}   // namespace f4m_1425b8a80

// @f4 0x1425b8ae0
namespace f4m_1425b8ae0 {
namespace BSPlatform
{
class BSBNetAccountManager;
}

extern void* (*DAT_1465a34b8)(size_t);

namespace bnet
{
class AccountResult;
class AccountAuthenticationStatus;

template <class T>
class UniquePtr
{
public:
    UniquePtr(const UniquePtr& other);
    ~UniquePtr();

private:
    T* m_ptr;
};

template <class Data, class Status>
class Callback
{
public:
    Callback(const Callback& other);
    virtual ~Callback();

private:
    char state[3040];
};

template <class Base, class Listener>
class CallbackBind : public Base
{
public:
    CallbackBind(const CallbackBind& other)
        : Base(other), m_listener(other.m_listener), m_fct(other.m_fct)
    {
    }
    virtual ~CallbackBind();

private:
    Listener* m_listener;
    void (*m_fct)();
};

typedef Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus> AccountCallback;
typedef CallbackBind<AccountCallback, BSPlatform::BSBNetAccountManager> BoundAccountCallback;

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
    template <class T, class Arg>
    static UniquePtr<T> Create(Arg&& arg1);
};

// src: PC_PDB_2019 0x1425b8ae0
template <>
UniquePtr<BoundAccountCallback> CallbackFactory::Create<BoundAccountCallback, const BoundAccountCallback&>(
    const BoundAccountCallback& arg1)
{
    void* ptr = DAT_1465a34b8(sizeof(BoundAccountCallback));
    BoundAccountCallback* callback = ::new (ptr) BoundAccountCallback(arg1);
    return _impl::UniquePtrFactory::Create(callback);
}
}
}   // namespace f4m_1425b8ae0

// @f4 0x1425b8b80
namespace f4m_1425b8b80 {
namespace BSPlatform
{
class BSBNetAccountManager;
}

extern void* (*DAT_1465a34b8)(size_t);

namespace bnet
{
class AccountResult;
class AccountAuthenticationStatus;

template <class T>
class UniquePtr
{
public:
    UniquePtr(const UniquePtr& other);
    ~UniquePtr();

private:
    T* m_ptr;
};

template <class Data, class Status>
class Callback
{
public:
    Callback(Callback&& other);
    virtual ~Callback();

private:
    char state[3040];
};

template <class Base, class Listener>
class CallbackBind : public Base
{
public:
    CallbackBind(CallbackBind&& other)
        : Base(static_cast<Base&&>(other)), m_listener(other.m_listener), m_fct(other.m_fct)
    {
    }
    virtual ~CallbackBind();

private:
    Listener* m_listener;
    void (*m_fct)();
};

typedef Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus> AccountCallback;
typedef CallbackBind<AccountCallback, BSPlatform::BSBNetAccountManager> BoundAccountCallback;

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
    template <class T, class Arg>
    static UniquePtr<T> Create(Arg&& arg1);
};

// src: PC_PDB_2019 0x1425b8b80
template <>
UniquePtr<BoundAccountCallback> CallbackFactory::Create<BoundAccountCallback, BoundAccountCallback>(
    BoundAccountCallback&& arg1)
{
    void* ptr = DAT_1465a34b8(sizeof(BoundAccountCallback));
    BoundAccountCallback* callback = ::new (ptr) BoundAccountCallback(static_cast<BoundAccountCallback&&>(arg1));
    return _impl::UniquePtrFactory::Create(callback);
}
}
}   // namespace f4m_1425b8b80

// @f4 0x1425b8c20
namespace f4m_1425b8c20 {
extern "C" {
    void FUN_1425b9440(void*);
    bool FUN_14259b540(const char*, const char*, const char*, int);
    extern const char DAT_143038420[];
}

struct UniquePtr_1425b8c20 {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr_1425b8c20(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (FUN_14259b540("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", DAT_143038420, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr_1425b8c20();
};

UniquePtr_1425b8c20 FUN_1425b8c20(void* ptr) {
    return UniquePtr_1425b8c20(ptr, &FUN_1425b9440);
}
}   // namespace f4m_1425b8c20

// @f4 0x1425b8c80
namespace f4m_1425b8c80 {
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
namespace BSPlatform { class BSBNetAccountManager; }

typedef bnet::CallbackBind<bnet::Callback<bool, bnet::HttpResponseInfo>, BSPlatform::BSBNetAccountManager> Bind;

// src: PC_PDB_2019 0x1425b8c80
template <>
bnet::UniquePtr<Bind> bnet::CallbackFactory::Create<Bind, const Bind&>(const Bind& a1)
{
    return _impl::UniquePtrFactory::Create(_impl::Memory::New<Bind, const Bind&>(a1));
}
}   // namespace f4m_1425b8c80

// @f4 0x1425b8d20
namespace f4m_1425b8d20 {
namespace BSPlatform
{
class BSBNetAccountManager;
}

extern void* (*DAT_1465a34b8)(size_t);

namespace bnet
{
class BaseCallback
{
public:
    virtual ~BaseCallback();
};

enum BNetError : unsigned __int64
{
    kNoError = 0
};

template <class T>
class UniquePtr
{
public:
    UniquePtr(const UniquePtr& other);
    ~UniquePtr();

private:
    T* m_ptr;
};

namespace _impl
{
template <class T>
class StdAllocator
{
};

template <size_t N, size_t A, size_t B, class Alloc>
class FixedString
{
public:
    FixedString()
    {
        m_length = 0;
        m_buffer[0] = '\0';
    }

private:
    char m_dynamicBuffer[8];
    unsigned __int64 m_length;
    char m_buffer[N];
};
}

class HttpResponseInfo
{
public:
    HttpResponseInfo() : m_status(-1), m_code(-1) {}

private:
    int m_status;
    int m_code;
    _impl::FixedString<512, 0, 0, _impl::StdAllocator<char>> m_serverMessage;
    _impl::FixedString<512, 0, 0, _impl::StdAllocator<char>> m_additionalInformation;
};

template <class Data, class Status>
class Callback : public BaseCallback
{
public:
    Callback();
    Callback(Callback&& other)
        : m_operationId(other.m_operationId),
          m_dataSet(other.m_dataSet),
          m_data(static_cast<Data&&>(other.m_data)),
          m_error(other.m_error),
          m_status()
    {
    }
    virtual ~Callback();

private:
    unsigned __int64 m_operationId;
    bool m_dataSet;
    Data m_data;
    BNetError m_error;
    Status m_status;
};

template <class Base, class Listener>
class CallbackBind : public Base
{
public:
    CallbackBind(CallbackBind&& other)
        : Base(static_cast<Base&&>(other)), m_listener(other.m_listener), m_fct(other.m_fct)
    {
    }
    virtual ~CallbackBind();

private:
    Listener* m_listener;
    void (*m_fct)();
};

typedef Callback<bool, HttpResponseInfo> BoolCallback;
typedef CallbackBind<BoolCallback, BSPlatform::BSBNetAccountManager> BoundAccountCallback;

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
    template <class T, class Arg>
    static UniquePtr<T> Create(Arg&& arg1);
};

// src: PC_PDB_2019 0x1425b8d20
template <>
UniquePtr<BoundAccountCallback> CallbackFactory::Create<BoundAccountCallback, BoundAccountCallback>(
    BoundAccountCallback&& arg1)
{
    void* ptr = DAT_1465a34b8(sizeof(BoundAccountCallback));
    BoundAccountCallback* callback = ::new (ptr) BoundAccountCallback(static_cast<BoundAccountCallback&&>(arg1));
    return _impl::UniquePtrFactory::Create(callback);
}
}
}   // namespace f4m_1425b8d20

// @f4 0x1425b8ea0
namespace f4m_1425b8ea0 {
// src: PC_PDB_2019 0x1425b8ea0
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

void FUN_1425b8ea0(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace f4m_1425b8ea0

// @f4 0x1425b8ef0
namespace f4m_1425b8ef0 {
// src: PC_PDB_2019 0x1425b8ef0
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

void FUN_1425b8ef0(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace f4m_1425b8ef0

// @f4 0x1425b8f40
namespace f4m_1425b8f40 {
// src: PC_PDB_2019 0x1425b8f40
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

void FUN_1425b8f40(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace f4m_1425b8f40

// @f4 0x1425b8f90
namespace f4m_1425b8f90 {
namespace bnet {

class AccountResult;
enum AccountAuthenticationStatus { kStatus0 };
enum BNetError { kError0 };

template <class T>
class UniquePtr
{
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}
    __forceinline void Take(UniquePtr& rhs)
    {
        auto takenDeleter = rhs.m_deleter;
        rhs.m_deleter = 0;
        m_deleter = takenDeleter;
        auto takenPtr = rhs.m_ptr;
        rhs.m_ptr = 0;
        m_ptr = takenPtr;
    }
    ~UniquePtr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }
    void reset()
    {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = 0;
    }

    T* m_ptr;           // 0x00
    Deleter m_deleter;  // 0x08
};

class BaseCallback
{
public:
    virtual ~BaseCallback();
};

template <class Data, class Status>
class Callback : public BaseCallback
{
public:
    template <class T>
    void DefaultData();

    unsigned __int64 m_operationId;     // 0x08
    bool m_dataSet;                     // 0x10
    Data m_data;                        // 0x18
    BNetError m_error;                  // 0x28
    Status m_status;                    // 0x30
};

// src: PC_PDB_2019 0x1425b8f90
template <>
template <>
void Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>::DefaultData<UniquePtr<AccountResult> >()
{
    UniquePtr<AccountResult> old;
    old.Take(m_data);
    old.reset();
}

}
}   // namespace f4m_1425b8f90

// @f4 0x1425b8ff0
namespace f4m_1425b8ff0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425b8ff0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425b8ff0
