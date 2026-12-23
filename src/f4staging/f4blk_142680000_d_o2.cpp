// src/f4staging/f4blk_142680000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>
#include <new>
#include <stdint.h>
#include <utility>
#include <vector>

// @f4 0x14268d010
namespace f4m_14268d010 {
extern "C" {
    void FUN_14268ce10(void* param1, void* param2, void* param3);
}

struct TargetObject {
    void* unk_field_0;
    void* unk_field_1;
};

void FUN_14268d010(TargetObject* self, void* unk_arg1) {
    void* arg_r8 = self->unk_field_1;
    void* arg_rdx = self->unk_field_0;
    
    FUN_14268ce10(self, arg_rdx, arg_r8);
    
    self->unk_field_0 = self->unk_field_0; 
    
    
    
    
    self->unk_field_1 = self->unk_field_0;
}
}   // namespace f4m_14268d010

// @f4 0x14268d080
namespace f4m_14268d080 {
extern "C" void (*DAT_1465a34c0)(void*);

struct FUN_1426649e0_Struct
{
    void* unk00;
    void* unk08;
    void* unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* unk48;
    void* unk50;
    void* unk58;
};

extern "C" void FUN_14268d080(FUN_1426649e0_Struct* self, FUN_1426649e0_Struct* obj)
{
    if (obj == nullptr)
        return;

    void* p48 = obj->unk48;
    if (p48 != nullptr)
    {
        DAT_1465a34c0(p48);
        obj->unk48 = nullptr;
        obj->unk50 = nullptr;
        obj->unk58 = nullptr;
    }

    void* p00 = obj->unk00;
    if (p00 != nullptr)
    {
        DAT_1465a34c0(p00);
        obj->unk00 = nullptr;
        obj->unk08 = nullptr;
        obj->unk10 = nullptr;
    }
}
}   // namespace f4m_14268d080

// @f4 0x14268d0e0
namespace f4m_14268d0e0 {
// src: PC_PDB_2019 0x14268d0e0
// Drops the owning flag of the block, releases the counted handle it carries and then hands the
// block's own allocation back to the allocator slot and clears the three bookkeeping pointers.
// If releasing the handle throws, the block's allocation is given back before the throw continues.

struct CountedHandle;

void FUN_142612120(CountedHandle* handle);

extern "C" void (*DAT_1465a34c0)(void*);

// A handle holding one counted object; the reference count sits at +0x238.
struct CountedHandle
{
	unsigned char abReserved[0x238];
	unsigned int uiRefCount;
};

// Text block with its allocation, plus the handle and the flag guarding reentrant release.
struct OwnedTextBlock
{
	void* pText;
	void* pAlloc;
	void* pItem;
	void* pEnd;
	unsigned char abReserved0x20[0x18];
	CountedHandle handle;
	unsigned char abReserved0x274[0x1c];
	unsigned char bReleasing;
};

void FUN_14268d0e0(void* pContext, OwnedTextBlock* pBlock)
{
	if (!pBlock)
	{
		return;
	}
	try
	{
		if (pBlock->bReleasing)
		{
			pBlock->bReleasing = 0;
		}
		FUN_142612120(&pBlock->handle);
	}
	catch (...)
	{
		if (pBlock->pAlloc)
		{
			DAT_1465a34c0(pBlock->pAlloc);
			pBlock->pAlloc = 0;
		}
		throw;
	}
	void* pAlloc = pBlock->pAlloc;
	if (pAlloc)
	{
		DAT_1465a34c0(pAlloc);
		pBlock->pAlloc = 0;
		pBlock->pItem = 0;
		pBlock->pEnd = 0;
	}
}
}   // namespace f4m_14268d0e0

// @f4 0x14268d510
namespace f4m_14268d510 {
struct BNetOwnedObject
{
    virtual void* Destroy(unsigned int flags) = 0;
};

void DAT_14268d5d0(BNetOwnedObject* object);

typedef std::unique_ptr<BNetOwnedObject, void (*)(BNetOwnedObject*)> BNetOwnedObjectPtr;

// src: reasoned name (bnet object pointer wrapped with its delete function)
BNetOwnedObjectPtr MakeBNetUniquePtr_14268d510(BNetOwnedObject* object)
{
    return BNetOwnedObjectPtr(object, DAT_14268d5d0);
}
}   // namespace f4m_14268d510

// @f4 0x14268d550
namespace f4m_14268d550 {
extern "C" void FUN_14268c030(void* self);
extern "C" void* DAT_1465a34c0;

struct Cls_14268d550 {
    uint8_t* begin;
    uint8_t* end;
    uint8_t* unk10;
};

extern "C" void FUN_14268d550(Cls_14268d550* self)
{
    if (self == nullptr) {
        return;
    }
    uint8_t* rbx = self->begin;
    if (rbx != nullptr) {
        uint8_t* rsi = self->end;
        if (rbx != rsi) {
            do {
                if (rbx != nullptr) {
                    FUN_14268c030(rbx);
                }
                rbx += 0x4bd8;
            } while (rbx != rsi);
        }
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self->begin);
        self->begin = nullptr;
        self->end = nullptr;
        self->unk10 = nullptr;
    }
    reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self);
}
}   // namespace f4m_14268d550

// @f4 0x14268d5d0
namespace f4m_14268d5d0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14268d550();

void FUN_14268d5d0(void)
{
    FUN_14268d550();
    return;
}
}   // namespace f4m_14268d5d0

// @f4 0x14268d5e0
namespace f4m_14268d5e0 {
namespace std {
// src: MSVC 2012 runtime
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

// A std::vector of pointers as MSVC 2012 writes it; its out-of-line members keep their addresses.
// src: MSVC 2012 <vector> (reserve, push_back, _Inside)
template <class T>
class Unknown14268d5e0Vector {
public:
    size_t capacity() const { return m_pEnd - m_pFirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(T); }

    void clear() { m_pLast = m_pFirst; }

    void reserve(size_t auiCount)
    {
        if (capacity() < auiCount) {
            if (max_size() < auiCount) {
                std::_Xlength_error("vector<T> too long");
            }
            FUN_142626b60(auiCount);
        }
    }

    bool _Inside(const T* apValue) const { return apValue < m_pLast && m_pFirst <= apValue; }

    void push_back(const T& arValue)
    {
        if (_Inside(&arValue)) {
            size_t uiIndex = &arValue - m_pFirst;
            if (m_pLast == m_pEnd) {
                FUN_142626cf0(1);
            }
            ::new (static_cast<void*>(m_pLast)) T(m_pFirst[uiIndex]);
            ++m_pLast;
        } else {
            if (m_pLast == m_pEnd) {
                FUN_142626cf0(1);
            }
            ::new (static_cast<void*>(m_pLast)) T(arValue);
            ++m_pLast;
        }
    }

    // vector::_Reallocate.
    void FUN_142626b60(size_t auiCount);
    // vector::_Reserve.
    void FUN_142626cf0(size_t auiCount);

    T* m_pFirst;
    T* m_pLast;
    T* m_pEnd;
};

namespace bnet {

// One element of a parsed reply.  src: bnet SDK (mangled names), layout from the code
class ElementNode {
public:
    enum ErrorCode {
        kOK = 0
    };

    // Finds the named child element of the given kind.
    ErrorCode FUN_14269fb20(const char* apName, const ElementNode*& arpChild, int aiKind) const;

    // Collects the children of the named array element (ElementNode::GetElementNodeArray for a std::vector).
    ErrorCode FUN_14268d5e0(const char* apName, Unknown14268d5e0Vector<const ElementNode*>& arNodes) const;

    // The children of an array element.
    struct Children {
        const ElementNode* begin() const { return pData; }
        const ElementNode* end() const { return pData + uiCount; }
        size_t size() const { return uiCount; }

        size_t uiCount;             // 30
        const ElementNode* pData;   // 38
    };

    char acHeader[0x30];
    Children m_kChildren;           // 30
    uint64_t m_uiUnused40;
};

// Collects the children of the named array element.
// src: reasoned from the code (bnet SDK ElementNode::GetElementNodeArray<std::vector>)
ElementNode::ErrorCode ElementNode::FUN_14268d5e0(const char* apName, Unknown14268d5e0Vector<const ElementNode*>& arNodes) const
{
    arNodes.clear();
    const ElementNode* pArray;
    ErrorCode eResult = FUN_14269fb20(apName, pArray, 2);
    if (eResult == kOK) {
        const ElementNode* pChild = pArray->m_kChildren.begin();
        arNodes.reserve(pArray->m_kChildren.size());
        for (; pChild != pArray->m_kChildren.end(); ++pChild) {
            arNodes.push_back(pChild);
        }
    }
    return eResult;
}

}  // namespace bnet
}   // namespace f4m_14268d5e0

// @f4 0x14268d730
namespace f4m_14268d730 {
extern void* (*DAT_1465a34b8)(size_t size);
struct Block_14268d730 {
    void* a;
    void* b;
    void* c;
};

// Clears the block's three pointers.
inline Block_14268d730* InitBlock_14268d730(Block_14268d730* block)
{
    block->a = 0;
    block->b = 0;
    block->c = 0;
    return block;
}

// Allocates a cleared three-pointer block through the function at 0x1465a34b8.
Block_14268d730* FUN_14268d730()
{
    void* memory = DAT_1465a34b8(0x18);
    return memory ? InitBlock_14268d730(static_cast<Block_14268d730*>(memory)) : 0;
}
}   // namespace f4m_14268d730

// @f4 0x14268d780
namespace f4m_14268d780 {
namespace FUN_14268ec60
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

FUN_14268ec60::Entitlement* FUN_14268d780(void* ptr, const FUN_14268ec60::Entitlement& value)
{
    return ::new (ptr) FUN_14268ec60::Entitlement(value);
}
}   // namespace f4m_14268d780

// @f4 0x14268d7b0
namespace f4m_14268d7b0 {
namespace FUN_14268ed30
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

FUN_14268ed30::Entitlement* FUN_14268d7b0(void* ptr, const FUN_14268ed30::Entitlement& value)
{
    return ::new (ptr) FUN_14268ed30::Entitlement(value);
}
}   // namespace f4m_14268d7b0

// @f4 0x14268d7e0
namespace f4m_14268d7e0 {
namespace FUN_14268ede0
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

FUN_14268ede0::Entitlement* FUN_14268d7e0(void* ptr, const FUN_14268ede0::Entitlement& value)
{
    return ::new (ptr) FUN_14268ede0::Entitlement(value);
}
}   // namespace f4m_14268d7e0

// @f4 0x14268d810
namespace f4m_14268d810 {
namespace FUN_14268f020
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

FUN_14268f020::Entitlement* FUN_14268d810(void* ptr, const FUN_14268f020::Entitlement& value)
{
    return ::new (ptr) FUN_14268f020::Entitlement(value);
}
}   // namespace f4m_14268d810

// @f4 0x14268d840
namespace f4m_14268d840 {
namespace FUN_14268f600
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

FUN_14268f600::Entitlement* FUN_14268d840(void* ptr, const FUN_14268f600::Entitlement& value)
{
    return ::new (ptr) FUN_14268f600::Entitlement(value);
}
}   // namespace f4m_14268d840

// @f4 0x14268d880
namespace f4m_14268d880 {
struct Object;
struct Object2;

struct Object
{
    char pad0[0x10];
    unsigned char m10; // +0x10
    bool pad11[0x7];
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    void FUN_14268d880(Object2* apArg2) throw();
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};


void Object::FUN_14268d880(Object2* apArg2)
{
    this->m10 = 1;
    void* value = (&this->m20)[0];
    (&this->m20)[0] = apArg2->m8;
    void* value2 = (&apArg2->m0)[0];
    (&apArg2->m8)[0] = value;
    void* value3 = this->m18;
    this->m18 = value2;
    void* value4 = (&apArg2->m8)[0];
    (&apArg2->m0)[0] = value3;
    if (0 != value4)
    {
        ((void* (*)(void*, Object2*, void*))value4)(value3, apArg2, value);
    }
    apArg2->m0 = 0;
    this->m28 = (&apArg2->m10)[0];
    this->m30 = apArg2->m18;
}
}   // namespace f4m_14268d880

// @f4 0x14268d8e0
namespace f4m_14268d8e0 {
namespace bnet {

class BaseTarget_14268d8e0 {};
class DerivedSource_14268d8e0 : public BaseTarget_14268d8e0 {};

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
bnet::UniquePtr<bnet::BaseTarget_14268d8e0> FUN_14268d8e0(
    bnet::UniquePtr<bnet::DerivedSource_14268d8e0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14268d8e0*))
{
    bnet::UniquePtr<bnet::DerivedSource_14268d8e0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14268d8e0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14268d8e0>(static_cast<bnet::BaseTarget_14268d8e0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14268d8e0

// @f4 0x14268d910
namespace f4m_14268d910 {
extern const char DAT_1425fbb30[];
void FUN_14268d8e0(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_14268d910(void* self, void* input, const void*, uintptr_t key)
{
    FUN_14268d8e0(self, input, DAT_1425fbb30, key, 0);
    return self;
}
}   // namespace f4m_14268d910

// @f4 0x14268d950
namespace f4m_14268d950 {
// src: PC_PDB_2019 0x14268d950
// Copies a range of entries that each hold a key and two fixed-capacity strings.
template<unsigned long long N>
struct FixedStr
{
    char* pStart;
    char* pCur;
    char* pAlloc;
    unsigned long long uiLen;
    char acBuf[N];

    const char* Data() const { const char* p = pStart; if (pAlloc != p) return p; return acBuf; }
    void Clear() { uiLen = 0; acBuf[0] = 0; pCur = pStart; }
    void Append(const char* apData, unsigned long long auiLen);
    FixedStr& operator=(const FixedStr& arOther)
    {
        Clear();
        unsigned long long uiOtherLen = arOther.uiLen;
        Append(arOther.Data(), uiOtherLen);
        return *this;
    }
};

void FUN_1426715f0(FixedStr<200>* apThis, const char* apData, unsigned long long auiLen);
void FUN_142691140(FixedStr<1000>* apThis, const char* apData, unsigned long long auiLen);

template<> inline void FixedStr<200>::Append(const char* apData, unsigned long long auiLen) { FUN_1426715f0(this, apData, auiLen); }
template<> inline void FixedStr<1000>::Append(const char* apData, unsigned long long auiLen) { FUN_142691140(this, apData, auiLen); }

struct Entry
{
    int iKey;
    FixedStr<200> kName;
    FixedStr<1000> kValue;
};

Entry* FUN_14268d950(const Entry* apFirst, const Entry* apLast, Entry* apDest)
{
    for (; apFirst != apLast; ++apDest, ++apFirst)
        *apDest = *apFirst;
    return apDest;
}
}   // namespace f4m_14268d950

// @f4 0x14268da50
namespace f4m_14268da50 {
void FUN_1425ab850(void*, const void*, void*);
void FUN_142690f50(void*, const char*, size_t);

struct StringMember
{
    void* data;
    void* size;
    void* limit;
    void* length;
    char buffer[0x28];

    StringMember& operator=(const StringMember& rhs)
    {
        length = 0;
        buffer[0] = 0;
        size = data;
        FUN_1425ab850(this, rhs.limit == rhs.data ? (const void*)rhs.buffer : rhs.data, rhs.length);
        return *this;
    }
};

struct BufferMember
{
    void* data;
    void* size;
    void* limit;
    void* length;
    char buffer[0x18];

    BufferMember& operator=(const BufferMember& rhs)
    {
        length = 0;
        buffer[0] = 0;
        size = data;
        void* pData = rhs.data;
        void* pLength = rhs.length;
        FUN_142690f50(this, rhs.limit == pData ? rhs.buffer : (const char*)rhs.data, (size_t)pLength);
        return *this;
    }
};

struct FieldData
{
    StringMember name;
    BufferMember value;
    char rest[0x118];

    FieldData& operator=(const FieldData& rhs)
    {
        name = rhs.name;
        value = rhs.value;
        return *this;
    }
};

FieldData* FUN_14268da50(FieldData* first, FieldData* last, FieldData* dest)
{
    for (; first != last; ++dest, ++first)
        *dest = *first;
    return dest;
}
}   // namespace f4m_14268da50

// @f4 0x14268db30
namespace f4m_14268db30 {
extern void (*DAT_1465a34c0)(void* apBlock);   // the library's deallocator
extern void* (*DAT_1465a34b8)(size_t auiSize);   // the library's allocator

namespace bnet {
namespace _impl {

// The library's allocator: the deallocator above and its allocator counterpart.
template <class T>
class StdAllocator {
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef StdAllocator<U> other; };

    StdAllocator() {}
    template <class U> StdAllocator(const StdAllocator<U>&) {}

    pointer address(reference arValue) const { return &arValue; }
    pointer allocate(size_type auiCount) { return static_cast<pointer>(DAT_1465a34b8(auiCount * sizeof(T))); }
    void deallocate(pointer apBlock, size_type) { DAT_1465a34c0(apBlock); }
    size_type max_size() const { return size_t(-1) / sizeof(T); }
    template <class U, class A> void construct(U* apWhere, A&& arValue) { ::new (static_cast<void*>(apWhere)) U(std::forward<A>(arValue)); }
    template <class U> void destroy(U* apWhere) { apWhere->~U(); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

}  // namespace _impl
}  // namespace bnet

typedef std::vector<char, bnet::_impl::StdAllocator<char> > CharVector;

// The map's DynFixedString_1426123e0: a FixedString of 16 characters (heap vector, length, characters in place).
class DynFixedString_1426123e0 {
public:
    DynFixedString_1426123e0& operator=(const DynFixedString_1426123e0& arOther) {
        Clear();
        Append(arOther.c_str(), arOther.size());
        return *this;
    }
    void Clear() {
        uiLength = 0;
        acBuffer[0] = 0;
        kHeap.clear();
    }
    const char* c_str() const { return kHeap.capacity() ? &*kHeap.begin() : acBuffer; }
    unsigned __int64 size() const { return uiLength; }
    void Append(const char* apText, unsigned __int64 auiLength);

private:
    CharVector kHeap;
    unsigned __int64 uiLength;
    char acBuffer[16];
};

// An optional value: the value and whether it holds one.
template <class T>
struct Optional_14268db30 {
    Optional_14268db30& operator=(const Optional_14268db30& arOther) {
        if (bEngaged) {
            if (arOther.bEngaged) {
                Value() = arOther.Value();
            } else {
                Value().~T();
                bEngaged = false;
            }
        } else if (arOther.bEngaged) {
            ::new (&Value()) T(arOther.Value());
            bEngaged = true;
        }
        return *this;
    }
    T& Value() { return *reinterpret_cast<T*>(acValue); }
    const T& Value() const { return *reinterpret_cast<const T*>(acValue); }

    __declspec(align(8)) unsigned char acValue[sizeof(T)];
    bool bEngaged;
};

// The part of a record assigned out of line (0x240 bytes).
struct Details_14268db30 {
    Details_14268db30& FUN_1426122e0(const Details_14268db30& arOther);   // its copy assignment

    unsigned char acData[0x240];
};

// One 0x298-byte record, assigned member by member.
struct Record_14268db30 {
    Record_14268db30& operator=(const Record_14268db30& arOther) {
        iId = arOther.iId;
        kName = arOther.kName;
        kDetails.FUN_1426122e0(arOther.kDetails);
        iValue = arOther.iValue;
        bFlag = arOther.bFlag;
        kOptional = arOther.kOptional;
        return *this;
    }

    __int64 iId;                                   // 0x000
    DynFixedString_1426123e0 kName;                // 0x008
    Details_14268db30 kDetails;                    // 0x038
    __int64 iValue;                                // 0x278
    bool bFlag;                                    // 0x280
    Optional_14268db30<unsigned __int64> kOptional;  // 0x288
};

// src: reasoned name 0x14268db30: std::copy's loop over 0x298-byte records (each assigned member by member).
Record_14268db30* FUN_14268db30(const Record_14268db30* apFirst, const Record_14268db30* apLast, Record_14268db30* apDest) {
    for (; apFirst != apLast; ++apDest, ++apFirst)
        *apDest = *apFirst;
    return apDest;
}
}   // namespace f4m_14268db30

// @f4 0x14268dc60
namespace f4m_14268dc60 {
extern void (*DAT_1465a34c0)(void* apBlock);   // the library's deallocator
extern void* (*DAT_1465a34b8)(size_t auiSize);   // the library's allocator

namespace bnet {
namespace _impl {

// The library's allocator: the deallocator above and its allocator counterpart.
template <class T>
class StdAllocator {
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef StdAllocator<U> other; };

    StdAllocator() {}
    template <class U> StdAllocator(const StdAllocator<U>&) {}

    pointer address(reference arValue) const { return &arValue; }
    pointer allocate(size_type auiCount) { return static_cast<pointer>(DAT_1465a34b8(auiCount * sizeof(T))); }
    void deallocate(pointer apBlock, size_type) { DAT_1465a34c0(apBlock); }
    size_type max_size() const { return size_t(-1) / sizeof(T); }
    template <class U, class A> void construct(U* apWhere, A&& arValue) { ::new (static_cast<void*>(apWhere)) U(std::forward<A>(arValue)); }
    template <class U> void destroy(U* apWhere) { apWhere->~U(); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

}  // namespace _impl
}  // namespace bnet

typedef std::vector<char, bnet::_impl::StdAllocator<char> > CharVector;

// A FixedString of 200 characters: the heap vector, the length and the characters in place.
struct Name_14268dc60 {
    Name_14268dc60& operator=(const Name_14268dc60& arOther) {
        Clear();
        FUN_1426715f0(arOther.c_str(), arOther.size());
        return *this;
    }
    void Clear() {
        uiLength = 0;
        acBuffer[0] = 0;
        kHeap.clear();
    }
    const char* c_str() const {
        return kHeap.capacity() ? &*kHeap.begin() : acBuffer;
    }
    unsigned __int64 size() const { return uiLength; }
    void FUN_1426715f0(const char* apText, unsigned __int64 auiLength);   // Append

    CharVector kHeap;
    unsigned __int64 uiLength;
    char acBuffer[200];
};

// The map's StringRecord: three fixed strings (only their heap vectors matter to its destructor).
struct StringRecord_142611f30 {
    StringRecord_142611f30(const StringRecord_142611f30& arOther);
    StringRecord_142611f30& operator=(const StringRecord_142611f30& arOther);

    CharVector kFirst;              // 0x00
    unsigned __int64 uiFirstLength;
    char acFirst[0x10];
    CharVector kSecond;             // 0x30
    unsigned __int64 uiSecondLength;
    char acSecond[0x18];
    CharVector kThird;              // 0x68
    unsigned __int64 uiThirdLength;
    char acThird[0x50];
};

// The map's Optional_1426d7aa0: a StringRecord and whether it holds one.
struct Optional_1426d7aa0 {
    Optional_1426d7aa0& operator=(const Optional_1426d7aa0& arOther) {
        if (bEngaged) {
            if (arOther.bEngaged) {
                Value() = arOther.Value();
            } else {
                Value().StringRecord_142611f30::~StringRecord_142611f30();
                bEngaged = false;
            }
        } else if (arOther.bEngaged) {
            ::new (&Value()) StringRecord_142611f30(arOther.Value());
            bEngaged = true;
        }
        return *this;
    }
    StringRecord_142611f30& Value() { return *reinterpret_cast<StringRecord_142611f30*>(acValue); }
    const StringRecord_142611f30& Value() const { return *reinterpret_cast<const StringRecord_142611f30*>(acValue); }

    unsigned char acValue[sizeof(StringRecord_142611f30)];
    bool bEngaged;
};

// The part of a record assigned out of line (0x518 bytes).
struct Details_14268dc60 {
    Details_14268dc60& FUN_14268fb70(const Details_14268dc60& arOther);   // its copy assignment

    unsigned char acData[0x518];
};

// The common head of a record: its kind and the fields every record carries.
struct RecordHeader_14268dc60 {
    int iKind;
    __int64 iFirst;
    __int64 iSecond;
    bool bFlag;
};

// The map's RequestRecord (0x710 bytes), assigned member by member.
class RequestRecord : public RecordHeader_14268dc60 {
public:
    RequestRecord(const RequestRecord& arOther);
    RequestRecord& operator=(const RequestRecord& arOther) {
        iKind = arOther.iKind;
        iFirst = arOther.iFirst;
        iSecond = arOther.iSecond;
        bFlag = arOther.bFlag;
        kName = arOther.kName;
        iThird = arOther.iThird;
        iFourth = arOther.iFourth;
        kDetails.FUN_14268fb70(arOther.kDetails);
        kOptional = arOther.kOptional;
        return *this;
    }

    Name_14268dc60 kName;           // 0x020
    __int64 iThird;                 // 0x108
    __int64 iFourth;                // 0x110
    Details_14268dc60 kDetails;     // 0x118
    Optional_1426d7aa0 kOptional;   // 0x630
};

// src: reasoned name 0x14268dc60: std::copy's loop over the map's RequestRecords (each assigned member by member).
RequestRecord* FUN_14268dc60(const RequestRecord* apFirst, const RequestRecord* apLast, RequestRecord* apDest) {
    for (; apFirst != apLast; ++apDest, ++apFirst)
        *apDest = *apFirst;
    return apDest;
}
}   // namespace f4m_14268dc60

// @f4 0x14268de10
namespace f4m_14268de10 {
typedef uint8_t SlotStorage4BD8[0x4bd8];
extern void FUN_14268c030(SlotStorage4BD8*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStride4BD8(SlotStorage4BD8* begin, SlotStorage4BD8* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            FUN_14268c030(begin);
        }
    }
}
}   // namespace f4m_14268de10

// @f4 0x14268de50
namespace f4m_14268de50 {
typedef uint8_t SlotStorage4BD8[0x4bd8];
extern void FUN_14268c030(SlotStorage4BD8*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStride4BD8_14268de50(SlotStorage4BD8* begin, SlotStorage4BD8* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            FUN_14268c030(begin);
        }
    }
}
}   // namespace f4m_14268de50

// @f4 0x14268dea0
namespace f4m_14268dea0 {
struct Arg_14268dea0;

struct Obj_FUN_14268ec60
{
    Obj_FUN_14268ec60(Arg_14268dea0* arg);
    void* data[2];
};

void FUN_14268dea0(void* alloc, void* unused, Obj_FUN_14268ec60* dest, Arg_14268dea0* arg)
{
    new (dest) Obj_FUN_14268ec60(arg);
}
}   // namespace f4m_14268dea0

// @f4 0x14268dee0
namespace f4m_14268dee0 {
class Object_FUN_14268ed30
{
public:
    Object_FUN_14268ed30(void* arg);
    static void* operator new(size_t, void* p) throw() { return p; }
    char pad[8];
};

void operator delete(void*, void*) throw();

void FUN_14268dee0(void* unused0, void* unused1, void* mem, void* arg)
{
    new (mem) Object_FUN_14268ed30(arg);
}
}   // namespace f4m_14268dee0

// @f4 0x14268df30
namespace f4m_14268df30 {
// The element type; its constructor from another element is FUN_14268ede0.
struct Element_14268df30;

Element_14268df30* FUN_14268ede0(Element_14268df30* a_this, Element_14268df30& a_source);

struct Element_14268df30
{
    void* m_unk00;

    Element_14268df30(Element_14268df30&& a_source) { FUN_14268ede0(this, a_source); }
};

// The element's allocator (stateless, without a construct member of its own).
struct ElementAllocator_14268df30
{
};

// std::_Alloc_construct's default path for an allocator without construct: a placement new of the element at
// a_where from a_value (nothing when a_where is null). The tag and the allocator are not used.
void FUN_14268df30(std::_Wrap_int, ElementAllocator_14268df30&, Element_14268df30* a_where, Element_14268df30&& a_value)
{
    ::new (static_cast<void*>(a_where)) Element_14268df30(std::forward<Element_14268df30>(a_value));
}
}   // namespace f4m_14268df30

// @f4 0x14268df70
namespace f4m_14268df70 {
// The element type; its constructor from another element is FUN_14268f020.
struct Element_14268df70;

Element_14268df70* FUN_14268f020(Element_14268df70* a_this, Element_14268df70& a_source);

struct Element_14268df70
{
    void* m_unk00;

    Element_14268df70(Element_14268df70&& a_source) { FUN_14268f020(this, a_source); }
};

// The element's allocator (stateless, without a construct member of its own).
struct ElementAllocator_14268df70
{
};

// std::_Alloc_construct's default path for an allocator without construct: a placement new of the element at
// a_where from a_value (nothing when a_where is null). The tag and the allocator are not used.
void FUN_14268df70(std::_Wrap_int, ElementAllocator_14268df70&, Element_14268df70* a_where, Element_14268df70&& a_value)
{
    ::new (static_cast<void*>(a_where)) Element_14268df70(std::forward<Element_14268df70>(a_value));
}
}   // namespace f4m_14268df70

// @f4 0x14268dfb0
namespace f4m_14268dfb0 {
// The element type; its constructor from another element is FUN_14268f600.
struct Element_14268dfb0;

Element_14268dfb0* FUN_14268f600(Element_14268dfb0* a_this, Element_14268dfb0& a_source);

struct Element_14268dfb0
{
    void* m_unk00;

    Element_14268dfb0(Element_14268dfb0&& a_source) { FUN_14268f600(this, a_source); }
};

// The element's allocator (stateless, without a construct member of its own).
struct ElementAllocator_14268dfb0
{
};

// std::_Alloc_construct's default path for an allocator without construct: a placement new of the element at
// a_where from a_value (nothing when a_where is null). The tag and the allocator are not used.
void FUN_14268dfb0(std::_Wrap_int, ElementAllocator_14268dfb0&, Element_14268dfb0* a_where, Element_14268dfb0&& a_value)
{
    ::new (static_cast<void*>(a_where)) Element_14268dfb0(std::forward<Element_14268dfb0>(a_value));
}
}   // namespace f4m_14268dfb0

// @f4 0x14268dff0
namespace f4m_14268dff0 {
struct CopiedRecord;
typedef std::_Wrap_alloc<std::allocator<CopiedRecord> > RecordAllocator;
extern CopiedRecord *FUN_14268e0f0(const CopiedRecord *first,
    const CopiedRecord *last, CopiedRecord *destination,
    RecordAllocator &allocator, std::_Nonscalar_ptr_iterator_tag tag);
class UninitializedRangeCopier {
public:
  CopiedRecord *FUN_14268dff0(const CopiedRecord *first,
      const CopiedRecord *last, CopiedRecord *destination);
};
// src: reasoned allocator-aware non-scalar range-copy dispatch.
CopiedRecord *UninitializedRangeCopier::FUN_14268dff0(
    const CopiedRecord *first, const CopiedRecord *last,
    CopiedRecord *destination) {
  RecordAllocator allocator;
  std::_Nonscalar_ptr_iterator_tag tag;
  return FUN_14268e0f0(first, last, destination, allocator,
                     tag);
}
}   // namespace f4m_14268dff0
