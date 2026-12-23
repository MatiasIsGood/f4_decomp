// src/f4staging/f4blk_1425b0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include <memory>
#include <algorithm>
#include <string.h>
#include <cstdint>

// @f4 0x1425bf040
namespace f4m_1425bf040 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

namespace bnet {

enum BNetError { BNetError_None };

class AccountResult;

template <class T>
class UniquePtr
{
public:
    ~UniquePtr()
    {
        if (deleter)
            deleter(ptr);
        ptr = 0;
    }

    T* ptr;                 // 0x00
    void (*deleter)(T*);    // 0x08
};

class AccountAuthenticationStatus
{
public:
    class System
    {
    public:
        ~System();
        uint64_t data[0x258 / 8];
    };

    System systems[5];
};

class BaseCallback
{
public:
    virtual ~BaseCallback() {}

    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, false);
    }

    uint64_t m_operationId;     // 0x08
    bool m_dataSet;             // 0x10
};

template <class R, class A>
class Callback : public BaseCallback
{
public:
    virtual ~Callback() {}

    void* FUN_1425bf040(uint32_t flags);

    R m_data;                   // 0x18
    BNetError m_error;          // 0x28
    A m_status;                 // 0x30
};

template class Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>;

}

// src: PC_PDB_2019 0x1425bed40
template <class R, class A>
// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountResult>,bnet::AccountAuthenticationStatus>,BSPlatform::BSBNetAccountManager>::`scalar deleting de in the 2019 PC symbols; placeholder name kept (deleting destructor with 1 parameters)
void* bnet::Callback<R, A>::FUN_1425bf040(uint32_t flags)
{
    this->Callback<R, A>::~Callback();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1425bf040

// @f4 0x1425bf0f0
namespace f4m_1425bf0f0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143038348[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1425bf0f0(void** self, uint32_t flags) {
    *self = DAT_143038348;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425bf0f0

// @f4 0x1425bf140
namespace f4m_1425bf140 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143046008[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1425bf140(void** self, uint32_t flags) {
    *self = DAT_143046008;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425bf140

// @f4 0x1425bf190
namespace f4m_1425bf190 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143045fc8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1425bf190(void** self, uint32_t flags) {
    *self = DAT_143045fc8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425bf190

// @f4 0x1425bf1e0
namespace f4m_1425bf1e0 {
// Extern declarations from DECLS.txt and matching known functions
extern unsigned char DAT_143045f88[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// Matching declarations from pack.json callees
extern "C" void __fastcall FUN_141b0f2e0(unsigned char* cbuffer, void* ptr, int a3);
extern "C" void __fastcall FUN_141b0f450(unsigned char* cbuffer, unsigned* uinitFence);

// FUN_1425bf1e0: 79 bytes, scalar deleting destructor for std::_Func_base<...>, vtable slot 5
// thiscall: this in rcx, second arg in rdx (low byte tested) // src: PDB 1.10.155
void* __thiscall FUN_1425bf1e0(void* thisptr, int a2)
{
    // set vtable pointer at start of object
    *((void**)thisptr) = (void*)DAT_143045f88;

    // test a2 & 1: if bit 0 clear, skip deallocation (same as je to end)
    if ((a2 & 1) == 0) {
        return thisptr;
    }

    // if DAT_1438cce00 != 2, call UpdateInitState first
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450((unsigned char*)&DAT_1438cc980, &DAT_1438cce00);
    }

    // then call Deallocate
    FUN_141b0f2e0((unsigned char*)&DAT_1438cc980, thisptr, 0);
    return thisptr;
}
}   // namespace f4m_1425bf1e0

// @f4 0x1425bf230
namespace f4m_1425bf230 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143045f88[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1425bf230(void** self, uint32_t flags) {
    *self = DAT_143045f88;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425bf230

// @f4 0x1425bf280
namespace f4m_1425bf280 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143046008[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1425bf280(void** self, uint32_t flags) {
    *self = DAT_143046008;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425bf280

// @f4 0x1425bf2d0
namespace f4m_1425bf2d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143045fc8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1425bf2d0(void** self, uint32_t flags) {
    *self = DAT_143045fc8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425bf2d0

// @f4 0x1425bf320
namespace f4m_1425bf320 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14303b8b8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1425bf320(void** self, uint32_t flags) {
    *self = DAT_14303b8b8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425bf320

// @f4 0x1425bf370
namespace f4m_1425bf370 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// Destructor of the entitlement object. // src: PDB 1.10.155
extern "C" void FUN_1425be300(void* self);
// Brings the memory manager's init state up to date if needed. // src: PDB 1.10.155
extern "C" void FUN_141b0f450(void* buffer, unsigned* fence);
// Frees a block through the global allocator. // src: PDB 1.10.155
extern "C" void FUN_141b0f2e0(void* buffer, void* self, bool release);

// BSPlatform::BSEntitlement::`scalar deleting destructor' // src: PDB 1.10.155
void* FUN_1425bf370(void* self, int flags)
{
    FUN_1425be300(self);
    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1425bf370

// @f4 0x1425bf3d0
namespace f4m_1425bf3d0 {
extern void (*DAT_142c176f8)(void*);extern void (*DAT_1465a34c0)(void*);extern void* DAT_143045aa8[];extern int DAT_1438cce00;struct Allocator{void FUN_141b0f450(int*);void FUN_141b0f2e0(void*,bool);};extern Allocator DAT_1438cc980;struct Buffer{void* data;void* last;void* end;~Buffer(){if(data){DAT_142c176f8(this);DAT_1465a34c0(data);data=0;last=0;end=0;}}};struct Object{void* vtable;void* field8;Buffer buffer;~Object(){vtable=DAT_143045aa8;}Object* FUN_1425bf3d0(unsigned);};Object* Object::FUN_1425bf3d0(unsigned flags){this->~Object();if(flags&1){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);DAT_1438cc980.FUN_141b0f2e0(this,false);}return this;}
}   // namespace f4m_1425bf3d0

// @f4 0x1425bf460
namespace f4m_1425bf460 {
// src: RTTI bnet::ExternalAuthInfo; F03 owned-vector deleting destructor reference.
struct Buffer;extern void (*DAT_142c176f8)(Buffer*);extern void (*DAT_1465a34c0)(void*);extern const unsigned char DAT_143045aa8[];
extern MemoryManager DAT_1438cc980;extern int DAT_1438cce00;void FUN_141b0f450(MemoryManager*,int*);
struct Buffer{void* first;void* last;void* end;void clear(){if(first){DAT_142c176f8(this);DAT_1465a34c0(first);first=0;last=0;end=0;}}};
struct ExternalAuthView{const void* vptr;void* field8;Buffer data;ExternalAuthView* FUN_1425bf460(unsigned);};
ExternalAuthView* ExternalAuthView::FUN_1425bf460(unsigned flags){vptr=DAT_143045aa8;data.clear();if(flags&1){if(DAT_1438cce00!=2)FUN_141b0f450(&DAT_1438cc980,&DAT_1438cce00);DAT_1438cc980.Deallocate(this,false);}return this;}
}   // namespace f4m_1425bf460

// @f4 0x1425bf4f0
namespace f4m_1425bf4f0 {
// src: PC_PDB_2019 0x1425bf4f0

namespace BSPlatform {
class BSEntitlement {
public:
    BSEntitlement(const BSEntitlement& other);
    int iEntitlementId;
    int iMappingId;
    int eStatus;
    unsigned char pad0c[4];
    unsigned char sName[16];
    unsigned char sDescription[16];
};
}

extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// Hands the array's allocator to the untyped base for the length of one call.
struct Functor {
    Functor(BSTArrayHeapAllocator* apAllocator) : vtable(DAT_142c4a948), allocator(apAllocator) {}
    ~Functor() { vtable = DAT_142c496c8; }

    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};


class Arr {
public:
    BSPlatform::BSEntitlement* Data() const
    {
        return (BSPlatform::BSEntitlement*)allocator.data;
    }
    unsigned int Add(const BSPlatform::BSEntitlement& amValue);
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

unsigned int Arr::Add(const BSPlatform::BSEntitlement& amValue)
{
    unsigned int index;
    {
        Functor functor(&allocator);
        index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 0x30u);
    }
    new (&Data()[index]) BSPlatform::BSEntitlement(amValue);
    return index;
}
}   // namespace f4m_1425bf4f0

// @f4 0x1425bf580
namespace f4m_1425bf580 {
// src: PDB 1.10.155

namespace BSPlatform {
class BSEntitlement {
public:
    uint8_t unk00[0x30];
};
}

extern "C" void* DAT_142c4a948[];
extern "C" void* DAT_142c496c8[];

struct LocalFunctor_1425bf580 {
    void* vftable;
    BSTArrayHeapAllocator* allocator;
    __forceinline LocalFunctor_1425bf580(BSTArrayHeapAllocator* a) : vftable(DAT_142c4a948), allocator(a) {}
    __forceinline ~LocalFunctor_1425bf580() { vftable = DAT_142c496c8; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    template <class U>
    void ConstructItems(uint32_t idx, uint32_t count, U item);
public:
    uint32_t Add_1425bf580(const T& item);
};

template <>
uint32_t BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator>::Add_1425bf580(const BSPlatform::BSEntitlement& item) {
    uint32_t idx;
    {
        LocalFunctor_1425bf580 func(this);
        idx = AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&func), capacity, sizeof(BSPlatform::BSEntitlement));
    }
    if (idx != 0xffffffffu) {
        ConstructItems<const BSPlatform::BSEntitlement&>(idx, 1, item);
    }
    return idx;
}
}   // namespace f4m_1425bf580

// @f4 0x1425bf600
namespace f4m_1425bf600 {
template<class T,int Limit> class DynamicMemoryManagementPol {};
template<class T,int Limit,template<class,int> class Policy> class BSStringT : public Policy<T,Limit> {
public:
    T* pString;
    unsigned short sLen,sMaxLen;
};
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// Hands the array's allocator to the untyped base for the length of one call.
struct HeapAllocatorFunctorABI {
    HeapAllocatorFunctorABI(BSTArrayHeapAllocator* apAllocator) : vtable(DAT_142c4a948), allocator(apAllocator) {}
    ~HeapAllocatorFunctorABI() { vtable = DAT_142c496c8; }

    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};
namespace BSPlatform {
class BSLegalDocument {
public:
    enum DocumentType { UNKNOWN_DOCUMENT };
    int iDocumentId;
    DocumentType eType;
    BSStringT<char,-1,DynamicMemoryManagementPol> sInternalName,sInternalType,sInternalURL;
    std::unique_ptr<char[]> upBody;
    BSLegalDocument(BSLegalDocument&& other);
};
}
template<class T,class Allocator> class BSTArray : public Allocator,public BSTArrayBase {
public:
    unsigned int Add(T&& amValue);
};
// src: PC_PDB_2019 0x1425bf600
template<>
unsigned int BSTArray<BSPlatform::BSLegalDocument,BSTArrayHeapAllocator>::Add(BSPlatform::BSLegalDocument&& amValue) {
    unsigned int index;
    {
        HeapAllocatorFunctorABI allocator(this);
        index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(allocator),capacity,sizeof(BSPlatform::BSLegalDocument));
    }
    BSPlatform::BSLegalDocument* ploc=static_cast<BSPlatform::BSLegalDocument*>(data)+index;
    new(ploc)
        BSPlatform::BSLegalDocument(static_cast<BSPlatform::BSLegalDocument&&>(amValue));
    return index;
}
}   // namespace f4m_1425bf600

// @f4 0x1425bf690
namespace f4m_1425bf690 {
namespace bnet {
namespace _impl {

template <typename T>
class StdAllocator {};

} // namespace _impl
} // namespace bnet

namespace std {

template <typename T, typename Alloc>
class vector {
public:
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;

    void push_back(const T& val);
    bool empty() const { return _Myfirst == _Mylast; }
    size_t size() const { return static_cast<size_t>(_Mylast - _Myfirst); }
};

} // namespace std

namespace bnet {
namespace _impl {

template <typename T, size_t StaticCap, bool AllowDynamic, typename Alloc>
class FixedVector {
public:
    std::vector<T, Alloc> m_dynamic;
    size_t m_size;
    T m_static[StaticCap];

    void push_back(const T& val) {
        if (m_dynamic.empty()) {
            size_t newSize = m_size + 1;
            if (newSize > StaticCap) {
                CopyStaticToDynamic(newSize);
                m_dynamic.push_back(val);
                m_size = m_dynamic.size();
            } else {
                new (&m_static[newSize - 1]) T(val);
                ++m_size;
            }
        } else {
            m_dynamic.push_back(val);
            m_size = m_dynamic.size();
        }
    }

private:
    void CopyStaticToDynamic(size_t newCapacity);
};

} // namespace _impl

class AccountQuickCreationInfo {
public:
    uint8_t pad00[0xF0];
    _impl::FixedVector<int, 16, true, _impl::StdAllocator<int> > m_legalDocuments;

    void AddAcceptedLegalDocument(int documentId);
};

// src: PC_PDB_2019 0x1425bf690
void AccountQuickCreationInfo::AddAcceptedLegalDocument(int documentId) {
    m_legalDocuments.push_back(documentId);
}

} // namespace bnet
}   // namespace f4m_1425bf690

// @f4 0x1425bf700
namespace f4m_1425bf700 {
// src: PC_PDB_2019 0x1425bf700 (BSPlatform/BSBNetAccountManager.cpp)
// BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator>::AddUninitialized()


namespace BSPlatform
{
	class BSEntitlement
	{
		unsigned char m_storage[48];
	};
}

template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
	unsigned int FUN_1425bf700()
	{
		BSTArrayAllocatorFunctor<A> functor(this);
		try
		{
			return BSTArrayBase::AddUninitialized(functor, capacity, sizeof(T));
		}
		catch (...)
		{
			throw;
		}
	}
};

template unsigned int BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator>::FUN_1425bf700();
}   // namespace f4m_1425bf700

// @f4 0x1425bf740
namespace f4m_1425bf740 {
extern "C" {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
void FUN_142577820(int32_t level, const char* file, const char* msg);
size_t FUN_14259b740(const char* str);
void FUN_1425bf7b0(void* self, const char* src, size_t count);
}

void FUN_1425bf740(void* self, const char* src) {
    if (!src) {
        if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
            FUN_142577820(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = FUN_14259b740(src);
    FUN_1425bf7b0(self, src, len);
}
}   // namespace f4m_1425bf740

// @f4 0x1425bf7b0
namespace f4m_1425bf7b0 {
extern "C" {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];
void FUN_142577820(int32_t level, const char* file, const char* msg);
void FUN_14259b0e0(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
        FUN_142577820(4, DAT_1430383c0, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 31;
    }

    void FUN_1425bf7b0(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[32];
};

void FixedString::FUN_1425bf7b0(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                FUN_14259b0e0(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(DAT_14303b180);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace f4m_1425bf7b0

// @f4 0x1425bf9a0
namespace f4m_1425bf9a0 {
extern "C" {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
void FUN_142577820(int32_t level, const char* file, const char* msg);
size_t FUN_14259b740(const char* str);
void FUN_1425bfa10(void* self, const char* src, size_t count);
}

void FUN_1425bf9a0(void* self, const char* src) {
    if (!src) {
        if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
            FUN_142577820(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = FUN_14259b740(src);
    FUN_1425bfa10(self, src, len);
}
}   // namespace f4m_1425bf9a0

// @f4 0x1425bfa10
namespace f4m_1425bfa10 {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern uint8_t DAT_1430383c0;
extern const char DAT_14303b180[];

void FUN_142577820(int level, void* category, const char* message);
void FUN_14259b0e0(void* string, size_t capacity);

struct FixedString {
    char* heapBegin;
    char* field_08;
    char* heapEnd;
    size_t length;
    char buffer[0x400];

    size_t HeapSize() { return heapEnd - heapBegin; }
    bool IsHeap() { return HeapSize() != 0; }
    size_t Capacity() { return HeapSize() != 0 ? HeapSize() - 1 : 0x3ff; }
};

static inline void LogWarning(const char* message)
{
    if (DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
        FUN_142577820(4, &DAT_1430383c0, message);
    }
}

void FUN_1425bfa10(FixedString* string, const char* source, size_t count)
{
    if (source) {
        if (count != 0) {
            size_t newLength = string->length + count;
            bool heap = string->IsHeap();
            if (!heap && newLength <= string->Capacity()) {
                if (string->Capacity() < newLength) {
                    LogWarning("Source is bigger than available space on buffer");
                }
                size_t available = string->Capacity() - string->length;
                size_t copied = std::min(available, count);
                memcpy(string->buffer + string->length, source, copied);
                string->length += copied;
                string->buffer[string->length] = 0;
            } else {
                FUN_14259b0e0(string, newLength + 1);
                if (!heap) {
                    LogWarning(DAT_14303b180);
                    memcpy(string->heapBegin, string->buffer, string->length + 1);
                    string->buffer[0] = 0;
                }
                memcpy(string->heapBegin + string->length, source, count);
                string->heapBegin[newLength] = 0;
                string->length = newLength;
            }
        }
    } else if (count != 0) {
        LogWarning("Appending FixedString with nullptr");
    }
}
}   // namespace f4m_1425bfa10

// @f4 0x1425bfc00
namespace f4m_1425bfc00 {
extern "C" {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
void FUN_142577820(int32_t level, const char* file, const char* msg);
size_t FUN_14259b740(const char* str);
void FUN_1425bfc70(void* self, const char* src, size_t count);
}

void FUN_1425bfc00(void* self, const char* src) {
    if (!src) {
        if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
            FUN_142577820(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = FUN_14259b740(src);
    FUN_1425bfc70(self, src, len);
}
}   // namespace f4m_1425bfc00

// @f4 0x1425bfc70
namespace f4m_1425bfc70 {
extern "C" {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];
void FUN_142577820(int32_t level, const char* file, const char* msg);
void FUN_14259b0e0(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
        FUN_142577820(4, DAT_1430383c0, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 95;
    }

    void FUN_1425bfc70(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[96];
};

void FixedString::FUN_1425bfc70(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                FUN_14259b0e0(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(DAT_14303b180);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace f4m_1425bfc70

// @f4 0x1425bff20
namespace f4m_1425bff20 {
// src: PC_PDB_2019 0x1425bff20

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback_1425bff20 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_1425bff20> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_1425bff20::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_1425bff20

// @f4 0x1425bff90
namespace f4m_1425bff90 {
// src: PC_PDB_2019 0x1425bff90

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback_1425bff90 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_1425bff90> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_1425bff90::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_1425bff90
