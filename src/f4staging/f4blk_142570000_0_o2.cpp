// src/f4staging/f4blk_142570000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include <cassert>
#include <memory>
#include <type_traits>
#include <vector>

// @f4 0x142570160
namespace f4m_142570160 {
struct BSTArrayHeapAllocator_FUN_141b10fd0 : BSTArrayHeapAllocator
{
    BSTArrayHeapAllocator_FUN_141b10fd0();
    ~BSTArrayHeapAllocator_FUN_141b10fd0();
};

struct BSTArrayBase_FUN_141b10d00 : BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00();
};

namespace BSPlatform
{
    namespace BSUserContent
    {
        class ReleaseNote;
    }
}

template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray();
};

// src: PC_PDB_2019 0x142570160
template <>
BSTArray<BSPlatform::BSUserContent::ReleaseNote, BSTArrayHeapAllocator>::BSTArray()
{
}
}   // namespace f4m_142570160

// @f4 0x142570190
namespace f4m_142570190 {
// src: PC_PDB_2019 0x142570190
class _FUN_141b10fd0 {
public:
    _FUN_141b10fd0();
    ~_FUN_141b10fd0();
    unsigned char pad[16];
};

class _FUN_141b10d00 {
public:
    _FUN_141b10d00();
    ~_FUN_141b10d00();
    unsigned char pad[8];
};

class BSTArray : public _FUN_141b10fd0, public _FUN_141b10d00 {
public:
    BSTArray();
};

BSTArray::BSTArray() {}
}   // namespace f4m_142570190

// @f4 0x1425701c0
namespace f4m_1425701c0 {
void FUN_141b10d00(void* pThis);
void FUN_141b10fd0(void* pThis);

namespace BSPlatform
{
namespace BSUserContent
{
enum DLC { DLC_AutumnLeaves = 0 };
} // namespace BSUserContent
} // namespace BSPlatform

// The heap block base of the array, constructed first and destroyed if a later base throws.
template <class Allocator>
struct ArrayHeapGuard : Allocator
{
    __forceinline ArrayHeapGuard() { FUN_141b10fd0(this); }
    ~ArrayHeapGuard();
};

// The element count base of the array.
struct ArrayBaseGuard : BSTArrayBase
{
    __forceinline ArrayBaseGuard() { FUN_141b10d00(this); }
};

template <class T, class Allocator>
class BSTArray : public ArrayHeapGuard<Allocator>, public ArrayBaseGuard
{
public:
    BSTArray() {}
};

// src: PC_PDB_2019 0x1425701c0
template class BSTArray<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator>;
}   // namespace f4m_1425701c0

// @f4 0x1425701f0
namespace f4m_1425701f0 {
void FUN_141b10d00(void* pThis);
void FUN_141b10fd0(void* pThis);

namespace BSPlatform
{
namespace BSUserContent
{
enum DLC { DLC_AutumnLeaves = 0 };
} // namespace BSUserContent
} // namespace BSPlatform

// The heap block base of the array, constructed first and destroyed if a later base throws.
template <class Allocator>
struct ArrayHeapGuard : Allocator
{
    __forceinline ArrayHeapGuard() { FUN_141b10fd0(this); }
    ~ArrayHeapGuard();
};

// The element count base of the array.
struct ArrayBaseGuard : BSTArrayBase
{
    __forceinline ArrayBaseGuard() { FUN_141b10d00(this); }
};

template <class T, class Allocator>
class BSTArrayCopy : public ArrayHeapGuard<Allocator>, public ArrayBaseGuard
{
public:
    BSTArrayCopy() {}
};

// src: PC_PDB_2019 0x1425701f0
// A second, byte-identical copy of BSTArray<DLC, BSTArrayHeapAllocator>. The shared symbol map binds that
// constructor name to 0x1425701c0, one name per address (Q6), so this copy keeps its own class name.
template class BSTArrayCopy<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator>;
}   // namespace f4m_1425701f0

// @f4 0x142570290
namespace f4m_142570290 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
};

void FUN_140044040(Object*, unsigned __int64, unsigned int);

Object* FUN_142570290(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	FUN_140044040(apThis, auiArg1, 0);
	apThis->u10 = auiArg2;
	return apThis;
}
}   // namespace f4m_142570290

// @f4 0x1425702d0
namespace f4m_1425702d0 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The empty string.  src: reasoned (.rdata)
extern const char DAT_142c4bb83[];

// A string that owns its characters.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSStringT {
public:
    BSStringT() : data(0), length(0), capacity(0) { FUN_140044040(DAT_142c4bb83, 0); }

    // BSStringT<char,-1,DynamicMemoryManagementPol>::Set  // src: modding community (Buffout 4 PDB)
    void FUN_140044040(const char* text, uint64_t length);

    char* data;
    uint16_t length;
    uint16_t capacity;
};

namespace BSPlatform {
// An image downloaded from Bethesda.net.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BNetImage {
public:
    BNetImage();

    BSStringT url;
    void* texture;
};

// src: modding community (Buffout 4 PDB)
BNetImage::BNetImage() : texture(0)
{
}
}
}   // namespace f4m_1425702d0

// @f4 0x142570310
namespace f4m_142570310 {
namespace bnet {
class UgcReleaseNote {};
}

struct BSString {
    char* data;
    uint32_t sizeAndCapacity;

    BSString() : data(0), sizeAndCapacity(0) {}
    ~BSString();
};

namespace BSPlatform {
namespace BSUserContent {

struct ReleaseNote;
extern void FUN_14256cc50(ReleaseNote* self, const bnet::UgcReleaseNote& arReleaseNote);

struct ReleaseNote {
    BSString str0;
    BSString str1;
    BSString str2;
    BSString str3;
    BSString str4;

    ReleaseNote(const bnet::UgcReleaseNote& arReleaseNote);
};

// src: PC_PDB_2019 0x142570310
ReleaseNote::ReleaseNote(const bnet::UgcReleaseNote& arReleaseNote) {
    FUN_14256cc50(this, arReleaseNote);
}

}
}
}   // namespace f4m_142570310

// @f4 0x1425703a0
namespace f4m_1425703a0 {
extern "C" void FUN_140044040(void* self, void* str, uint32_t flags);
extern "C" char DAT_142c4bb83;

struct Cls_1425703a0 {
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" Cls_1425703a0* FUN_1425703a0(Cls_1425703a0* self, Cls_1425703a0* src)
{
    void* str = src->unk00;
    void* p = str != nullptr ? str : &DAT_142c4bb83;
    FUN_140044040(self, p, 0);
    self->unk10 = src->unk10;
    return self;
}
}   // namespace f4m_1425703a0

// @f4 0x1425703e0
namespace f4m_1425703e0 {
uint64_t FUN_140044040(uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_142c4bb83[];

uint64_t FUN_1425703e0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    FUN_140044040(arg1, (value1 != 0) ? value1 : reinterpret_cast<uintptr_t>(DAT_142c4bb83), 0);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    FUN_140044040(arg1 + 0x10, (value3 != 0) ? value3 : reinterpret_cast<uintptr_t>(DAT_142c4bb83), 0);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2 + 0x20);
    FUN_140044040(arg1 + 0x20, (value5 != 0) ? value5 : reinterpret_cast<uintptr_t>(DAT_142c4bb83), 0);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg2 + 0x30);
    FUN_140044040(arg1 + 0x30, (value7 != 0) ? value7 : reinterpret_cast<uintptr_t>(DAT_142c4bb83), 0);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg2 + 0x40);
    FUN_140044040(arg1 + 0x40, (value9 != 0) ? value9 : reinterpret_cast<uintptr_t>(DAT_142c4bb83), 0);
    const uint32_t value11 = *reinterpret_cast<const uint32_t*>(arg2 + 0x50);
    *reinterpret_cast<uint32_t*>(arg1 + 0x50) = value11;
    return arg1;
}
}   // namespace f4m_1425703e0

// @f4 0x1425705d0
namespace f4m_1425705d0 {
// src: PDB 1.10.155

namespace BSPlatform { enum BNetPlatform { kNone = 0 }; }

extern "C" void* DAT_142c4a948[];
extern "C" void* DAT_142c496c8[];

struct LocalFunctor_1425705d0 {
    void* vftable;
    BSTArrayHeapAllocator* allocator;
    __forceinline LocalFunctor_1425705d0(BSTArrayHeapAllocator* a) : vftable(DAT_142c4a948), allocator(a) {}
    __forceinline ~LocalFunctor_1425705d0() { vftable = DAT_142c496c8; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add_1425705d0(BSPlatform::BNetPlatform&& item);
};

template <>
uint32_t BSTArray<BSPlatform::BNetPlatform, BSTArrayHeapAllocator>::Add_1425705d0(BSPlatform::BNetPlatform&& item) {
    uint32_t idx;
    {
        LocalFunctor_1425705d0 func(this);
        idx = AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&func), capacity, sizeof(BSPlatform::BNetPlatform));
    }
    ::new (static_cast<BSPlatform::BNetPlatform*>(data) + idx) BSPlatform::BNetPlatform(item);
    return idx;
}
}   // namespace f4m_1425705d0

// @f4 0x142570650
namespace f4m_142570650 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

extern char DAT_142c4bb83[];
unsigned __int64 FUN_140044040(Object*, void*, unsigned int);

void FUN_142570650(Object* apThis)
{
	unsigned __int64 r0 = FUN_140044040(apThis, DAT_142c4bb83, 0);
	unsigned __int64 v0 = r0;
	apThis->u10 = 0;
}
}   // namespace f4m_142570650

// @f4 0x1425706b0
namespace f4m_1425706b0 {
// src: PC_PDB_2019 0x1425706b0
#pragma pack(push, 4)
class DynamicMemoryManagementPol {};
template <typename CharT, int MaxLen, class MemoryPolicy>
class BSStringT {
public:
    char* pString; unsigned short sLen; unsigned short sMaxLen;
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    bool Set(char const* s, size_t n);
};
struct BNetImage {
    BSStringT<char, -1, DynamicMemoryManagementPol> name;
    char pad0c[4]; unsigned long long field10;
    BNetImage() : name() { name.Set("", 0); field10 = 0; }
};
#pragma pack(pop)
static unsigned int loadN(unsigned int n) { return n; }
void FUN_1425706b0(void* ar, unsigned int aiStartIndex, unsigned int aiCount) {
    if (aiCount == 0) return;
    BNetImage* base = *(BNetImage**)ar;
    unsigned int idx = aiStartIndex;
    ar = (void*)(base + idx * 1);
    size_t n = loadN(aiCount);
    do { ::new (ar) BNetImage(); ar = (void*)((BNetImage*)ar + 1); } while (--n != 0);
}
}   // namespace f4m_1425706b0

// @f4 0x142570730
namespace f4m_142570730 {
// A pointer with a 32-bit count.
struct F4PtrCount {
    void*    ptr;
    uint32_t count;

    F4PtrCount() : ptr(0), count(0) {}
};

// A pointer with two 16-bit values.
struct F4PtrPair {
    void*    ptr;
    uint16_t lo;
    uint16_t hi;

    F4PtrPair() : ptr(0), lo(0), hi(0) {}
};

struct F4Slot58 {
    F4PtrCount entry00;
    F4PtrPair  entry10;
    F4PtrCount entry20;
    F4PtrCount entry30;
    F4PtrCount entry40;
    uint32_t   value50;
    uint32_t   value54;

    F4Slot58() : value50(0) {}
};

struct F4SlotHolder {
    F4Slot58* slots;
};

// Default-constructs count slots in place, starting at slot index.
void FUN_142570730(F4SlotHolder* holder, uint32_t index, uint32_t count)
{
    F4Slot58* slot = holder->slots + index;
    for (uint32_t i = 0; i < count; ++i, ++slot)
        new (slot) F4Slot58;
}
}   // namespace f4m_142570730

// @f4 0x142570790
namespace f4m_142570790 {
// Does nothing (an empty override or callback).
void FUN_142570790()
{
}
}   // namespace f4m_142570790

// @f4 0x1425707a0
namespace f4m_1425707a0 {
// Does nothing (an empty override or callback).
void FUN_1425707a0()
{
}
}   // namespace f4m_1425707a0

// @f4 0x1425707b0
namespace f4m_1425707b0 {
// The holder whose second pointer field this accessor returns.
struct Holder {
    void* unk00;
    void* unk08;
};

// Return the pointer stored at offset 8 of the holder.
void* FUN_1425707b0(Holder* self)
{
    return self->unk08;
}
}   // namespace f4m_1425707b0

// @f4 0x1425707c0
namespace f4m_1425707c0 {
// src: reasoned name
struct Item {
    char unknown000[1];
};

// Two item pointers and inline storage.  src: reasoned name
struct Slots {
    char unknown000[0x2128];
    Item* first;
    char unknown2130[0x8];
    Item* other;
    char unknown2140[0x8];
    Item storage;

    Item* FUN_1425707c0();
};

// The first item, or the inline storage when both pointers agree.
Item* Slots::FUN_1425707c0()
{
    return other != first ? first : &storage;
}
}   // namespace f4m_1425707c0

// @f4 0x1425707e0
namespace f4m_1425707e0 {
struct Object_1425707e0
{
    uint32_t FUN_1425707e0() const;

    uint8_t  unk0000[0x21D4];
    uint32_t value; // 0x21D4
};

// Returns the value at 0x21D4.
uint32_t Object_1425707e0::FUN_1425707e0() const
{
    return value;
}
}   // namespace f4m_1425707e0

// @f4 0x1425707f0
namespace f4m_1425707f0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1425707f0(Obj* self) { return (Obj*)((char*)self + 0x420); }
}   // namespace f4m_1425707f0

// @f4 0x142570800
namespace f4m_142570800 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* FUN_142570800(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace f4m_142570800

// @f4 0x142570810
namespace f4m_142570810 {
struct Obj {
    char m_pad_0x0[0x8734];
    int m_value;
};

int FUN_142570810(Obj* self) { return self->m_value; }
}   // namespace f4m_142570810

// @f4 0x142570820
#pragma push_macro("BNET_ASSERT_MSG")
namespace f4m_142570820 {
// src: PC_PDB_2019 0x142570820
// bnet::VCCS::Price::GetCurrencyInfo, 137 bytes.
// A price only has currency information once the shop has filled it in: the accessor answers null until then,
// and the two Optional accessors it then goes through each re-check the flag through BNET_ASSERT (Optional.h
// lines 192 and 327). The assertion helper takes the stringised expression, the message, the header and the
// line, and breaks when it asks to.

extern "C"
{
    // bool FUN_14259b540(char const* expression, char const* message, char const* file, int line)
    bool FUN_14259b540(const char* apExpression, const char* apMessage, const char* apFile, int aLine);
}

inline void BNetAssertFailed(const char* apExpression, const char* apMessage, const char* apFile, int aLine)
{
    if (FUN_14259b540(apExpression, apMessage, apFile, aLine))
        __debugbreak();
}

#define BNET_ASSERT_MSG(aExpression, aMessage) { bool const bExpressionOk = (aExpression); if (!bExpressionOk) { BNetAssertFailed(#aExpression, aMessage, "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\Optional.h", __LINE__); } }

namespace bnet
{
    namespace VCCS
    {
        namespace Currency
        {
            class Info
            {
            public:
                char m_kFields[0xd8];  // +0x000 the currency and currency type strings, the id and the external id
            };
        }

        // bnet::Optional<T,1>: the value followed by its flag.
        template <class T, int N>
        class Optional
        {
        public:
            bool HasData() const { return m_bHasData; }

            T const& Get() const
            {
#line 192
                BNET_ASSERT_MSG(HasData(), "Optional did not have valid data, check HasData()");
                return *operator->();
            }

            T const* operator->() const
            {
#line 327
                BNET_ASSERT_MSG(HasData(), "Optional did not have valid data, fix the implementation!");
                return &m_data;
            }

            T m_data;        // +0x000
            bool m_bHasData;  // +0x0D8
        };

        class Price
        {
        public:
            Currency::Info const* GetCurrencyInfo() const;

            char m_kHead[0x630];                         // +0x000 the id, amount, tag, times and media
            Optional<Currency::Info, 1> m_currencyInfo;  // +0x630
        };
    }
}

bnet::VCCS::Currency::Info const* bnet::VCCS::Price::GetCurrencyInfo() const
{
    if (m_currencyInfo.HasData())
        return &m_currencyInfo.Get();

    return 0;
}
}   // namespace f4m_142570820
#pragma pop_macro("BNET_ASSERT_MSG")

// @f4 0x1425708b0
namespace f4m_1425708b0 {
extern "C" bool FUN_14259b540(const char* a, const char* b, void* c, uint32_t d);
extern "C" char DAT_1430370d0;
extern "C" char DAT_143037118;
extern "C" char DAT_143037160;

struct Cls_1425708b0 {
    uint8_t unk00[0xd8];
    uint8_t hasData;
};

extern "C" Cls_1425708b0* FUN_1425708b0(Cls_1425708b0* self)
{
    if (self->hasData == 0) {
        if (FUN_14259b540("HasData()", &DAT_143037118, &DAT_1430370d0, 0xc0)) {
            __debugbreak();
        }
    }
    if (self->hasData == 0) {
        if (FUN_14259b540("HasData()", &DAT_143037160, &DAT_1430370d0, 0x147)) {
            __debugbreak();
        }
    }
    return self;
}
}   // namespace f4m_1425708b0

// @f4 0x142570a80
namespace f4m_142570a80 {
extern "C" int FUN_14259b6d0(const char* left, const char* right);

namespace bnet
{
namespace _impl
{
// src: PDB 1.10.155 (class template FixedString: members, c_str and IsUsingDynamicBuffer)
template <int N>
class FixedString
{
public:
    const char* c_str() const { return IsUsingDynamicBuffer() ? m_dynamicBuffer.data() : m_buffer; }
    bool IsUsingDynamicBuffer() const { return m_dynamicBuffer.capacity() != 0; }

    std::vector<char> m_dynamicBuffer;
    size_t m_length;
    char m_buffer[N];
};

// src: PDB 1.10.155 (class template FixedVector: members, data, size, begin)
template <class T, int N>
class FixedVector
{
public:
    bool IsUsingDynamicBuffer() const { return !m_dynamicBuffer.empty(); }
    const T* data() const { return IsUsingDynamicBuffer() ? m_dynamicBuffer.data() : reinterpret_cast<const T*>(m_buffer); }
    size_t size() const { return m_size; }
    const T* begin() const { return data(); }

    std::vector<T> m_dynamicBuffer;
    size_t m_size;
    unsigned char m_buffer[N * sizeof(T)];
};
}

namespace detail
{
// src: PDB 1.10.155 (class template Optional: members, HasData and GetPtrData)
template <class T>
class Optional
{
public:
    bool HasData() const { return m_hasData; }
    const T* GetPtrData() const { return HasData() ? std::addressof(GetRefData()) : nullptr; }
    const T& GetRefData() const
    {
        assert(m_hasData);
        return reinterpret_cast<const T&>(m_data);
    }

    typename std::aligned_storage<0xd8, 8>::type m_data;
    bool m_hasData;
};
}

namespace VCCS
{
// src: PDB 1.10.155 (class Currency::Info, member m_currencyExternalId and GetExternalId)
class Info
{
public:
    const char* GetExternalId() const { return m_currencyExternalId.c_str(); }

    unsigned char unknown000[0x68];
    _impl::FixedString<80> m_currencyExternalId;
};

// src: PDB 1.10.155 (class Price, member m_currencyInfo and GetCurrencyInfo)
class Price
{
public:
    const Info* GetCurrencyInfo() const { return m_currencyInfo.GetPtrData(); }

    unsigned char unknown000[0x630];
    detail::Optional<Info> m_currencyInfo;
};
}

// src: PDB 1.10.155 (class UgcContent, member m_priceList)
class UgcContent
{
public:
    const VCCS::Price* GetPrice(const char* externalCurrencyId) const;

    unsigned char unknown000[0x8738];
    _impl::FixedVector<VCCS::Price, 8> m_priceList;
};

// src: PC_PDB_2019 0x142570a80
const VCCS::Price* UgcContent::GetPrice(const char* externalCurrencyId) const
{
    const size_t priceCount = m_priceList.size(); // Q14: count read before the element pointer
    const VCCS::Price* price = m_priceList.begin();
    const VCCS::Price* end = price + priceCount;
    for (; price != end; ++price)
    {
        if (price->GetCurrencyInfo() && FUN_14259b6d0(price->GetCurrencyInfo()->GetExternalId(), externalCurrencyId) == 0)
            return price;
    }
    return nullptr;
}
}
}   // namespace f4m_142570a80

// @f4 0x142570b40
namespace f4m_142570b40 {
extern "C" int FUN_14259b6d0(const char* left, const char* right);

namespace bnet
{
namespace _impl
{
// src: PDB 1.10.155 (class template FixedString: members, c_str and IsUsingDynamicBuffer)
template <int N>
class FixedString
{
public:
    const char* c_str() const { return IsUsingDynamicBuffer() ? m_dynamicBuffer.data() : m_buffer; }
    bool IsUsingDynamicBuffer() const { return m_dynamicBuffer.capacity() != 0; }

    std::vector<char> m_dynamicBuffer;
    size_t m_length;
    char m_buffer[N];
};
}

namespace detail
{
// src: PDB 1.10.155 (class template Optional: members, HasData and GetPtrData)
template <class T>
class Optional
{
public:
    bool HasData() const { return m_hasData; }
    const T* GetPtrData() const { return HasData() ? std::addressof(GetRefData()) : nullptr; }
    const T& GetRefData() const
    {
        assert(m_hasData);
        return reinterpret_cast<const T&>(m_data);
    }

    typename std::aligned_storage<0xd8, 8>::type m_data;
    bool m_hasData;
};
}

template <class T>
class ArrayView
{
public:
    const T* m_array;
    size_t m_size;
};

namespace VCCS
{
// src: PDB 1.10.155 (class Currency::Info, member m_currencyExternalId and GetExternalId)
class Info
{
public:
    const char* GetExternalId() const { return m_currencyExternalId.c_str(); }

    unsigned char unknown000[0x68];
    _impl::FixedString<80> m_currencyExternalId;
};

// src: PDB 1.10.155 (class Price, member m_currencyInfo and GetCurrencyInfo)
class Price
{
public:
    const Info* GetCurrencyInfo() const { return m_currencyInfo.GetPtrData(); }

    unsigned char unknown000[0x630];
    detail::Optional<Info> m_currencyInfo;
};

const Price* GetPrice(const ArrayView<Price>& priceArray, const char* externalCurrencyId);

// src: PC_PDB_2019 0x142570b40
const Price* GetPrice(const ArrayView<Price>& priceArray, const char* externalCurrencyId)
{
    const Price* price = priceArray.m_array;
    const Price* end = price + priceArray.m_size;
    for (; price != end; ++price)
    {
        if (price->GetCurrencyInfo() && FUN_14259b6d0(price->GetCurrencyInfo()->GetExternalId(), externalCurrencyId) == 0)
            return price;
    }
    return nullptr;
}
}
}
}   // namespace f4m_142570b40

// @f4 0x142570c60
namespace f4m_142570c60 {
extern "C" bool FUN_14259b540(const char* a, const char* b, void* c, uint32_t d);
extern "C" char DAT_1430370d0;
extern "C" char DAT_143037160;

struct Cls_142570c60 {
    uint8_t unk00[0xD8];
    uint8_t hasData;
};

extern "C" Cls_142570c60* FUN_142570c60(Cls_142570c60* self)
{
    if (self->hasData == 0) {
        if (FUN_14259b540("HasData()", &DAT_143037160, &DAT_1430370d0, 0x147)) {
            __debugbreak();
        }
    }
    return self;
}
}   // namespace f4m_142570c60

// @f4 0x142570e80
namespace f4m_142570e80 {
uint32_t FUN_142570e80(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x8730);
}
}   // namespace f4m_142570e80

// @f4 0x142570e90
namespace f4m_142570e90 {
struct FlagByteView142570e90
{
    void *field00;
    void *field08;
    void *field10;
    uint8_t value;
};

uint8_t FUN_142570e90(const FlagByteView142570e90 *object)
{
    return object->value;
}
}   // namespace f4m_142570e90

// @f4 0x142570ea0
namespace f4m_142570ea0 {
uint32_t FUN_142570ea0(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x2326);
}
}   // namespace f4m_142570ea0

// @f4 0x142570eb0
namespace f4m_142570eb0 {
uint32_t FUN_142570eb0(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x2324);
}
}   // namespace f4m_142570eb0

// @f4 0x142570ec0
namespace f4m_142570ec0 {
uint32_t FUN_142570ec0(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x2325);
}
}   // namespace f4m_142570ec0

// @f4 0x142570ed0
namespace f4m_142570ed0 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool FUN_142570ed0() const;
};

// True once the cursor has moved from where it started.
bool Cursor::FUN_142570ed0() const
{
    return current - start != 0;
}
}   // namespace f4m_142570ed0

// @f4 0x142570ee0
namespace f4m_142570ee0 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool FUN_142570ee0() const;
};

// True once the cursor has moved from where it started.
bool Cursor::FUN_142570ee0() const
{
    return current - start != 0;
}
}   // namespace f4m_142570ee0

// @f4 0x142570ef0
namespace f4m_142570ef0 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool FUN_142570ef0() const;
};

// True once the cursor has moved from where it started.
bool Cursor::FUN_142570ef0() const
{
    return current - start != 0;
}
}   // namespace f4m_142570ef0

// @f4 0x142570f00
namespace f4m_142570f00 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool FUN_142570f00() const;
};

// True once the cursor has moved from where it started.
bool Cursor::FUN_142570f00() const
{
    return current - start != 0;
}
}   // namespace f4m_142570f00

// @f4 0x142570f10
namespace f4m_142570f10 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool FUN_142570f10() const;
};

// True once the cursor has moved from where it started.
bool Cursor::FUN_142570f10() const
{
    return current - start != 0;
}
}   // namespace f4m_142570f10

// @f4 0x142570f20
namespace f4m_142570f20 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool FUN_142570f20() const;
};

// True once the cursor has moved from where it started.
bool Cursor::FUN_142570f20() const
{
    return current - start != 0;
}
}   // namespace f4m_142570f20

// @f4 0x142570f30
namespace f4m_142570f30 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool FUN_142570f30() const;
};

// True once the cursor has moved from where it started.
bool Cursor::FUN_142570f30() const
{
    return current - start != 0;
}
}   // namespace f4m_142570f30

// @f4 0x142570f40
namespace f4m_142570f40 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool FUN_142570f40() const;
};

// True once the cursor has moved from where it started.
bool Cursor::FUN_142570f40() const
{
    return current - start != 0;
}
}   // namespace f4m_142570f40

// @f4 0x142570f50
namespace f4m_142570f50 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
};

bool FUN_142570f50(Object* object)
{
    return object->unknown000 != object->unknown008;
}
}   // namespace f4m_142570f50

// @f4 0x142570f60
namespace f4m_142570f60 {
class TESForm {
public:
    bool FUN_142570f60();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_142570f60()
{
    return vtable != unk08;
}
}   // namespace f4m_142570f60

// @f4 0x142570f70
namespace f4m_142570f70 {
class TESForm {
public:
    bool FUN_142570f70();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_142570f70()
{
    return vtable != unk08;
}
}   // namespace f4m_142570f70

// @f4 0x142570f80
namespace f4m_142570f80 {
class TESForm {
public:
    bool FUN_142570f80();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_142570f80()
{
    return vtable != unk08;
}
}   // namespace f4m_142570f80

// @f4 0x142570f90
namespace f4m_142570f90 {
class TESForm {
public:
    bool FUN_142570f90();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_142570f90()
{
    return vtable != unk08;
}
}   // namespace f4m_142570f90

// @f4 0x142570fa0
namespace f4m_142570fa0 {
class TESForm {
public:
    bool FUN_142570fa0();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_142570fa0()
{
    return vtable != unk08;
}
}   // namespace f4m_142570fa0

// @f4 0x142570fb0
namespace f4m_142570fb0 {
class TESForm {
public:
    bool FUN_142570fb0();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_142570fb0()
{
    return vtable != unk08;
}
}   // namespace f4m_142570fb0

// @f4 0x142570fc0
namespace f4m_142570fc0 {
uint32_t FUN_142570fc0(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x2370);
}
}   // namespace f4m_142570fc0

// @f4 0x142570fd0
namespace f4m_142570fd0 {
struct BSStringTChar1DynamicMemoryManagementPol;  // BSStringT<char,-1,DynamicMemoryManagementPol>

// BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>, BSTArrayHeapAllocator>
struct BSStringTChar1DynamicMemoryManagementPolArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSStringTChar1DynamicMemoryManagementPolArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(BSStringT<char,-1,DynamicMemoryManagementPol>) */);
}
}   // namespace f4m_142570fd0
