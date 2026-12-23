// src/f4staging/f4blk_1421f0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <windows.h>

// @f4 0x1421fa3f0
namespace f4m_1421fa3f0 {
namespace Scaleform {

template <class C> class Ptr
{
public:
    C* pObject;
    C* operator->() const { return pObject; }
};

namespace GFx {

class MovieDataDef
{
public:
    // Load-time data shared by the movie definition; only the frame count is used here.
    class LoadTaskData
    {
    public:
        char         Unknown00[0x74];
        unsigned int FrameCount;     // offset 0x74
    };

    virtual ~MovieDataDef();
    virtual unsigned int GetFrameCount() const;

    char              Unknown08[0x38];
    Ptr<LoadTaskData> pData;         // offset 0x40
};

// src: PC_PDB_2019 0x1421fa3f0
// The frame count is read from the shared load data.
unsigned int MovieDataDef::GetFrameCount() const
{
    return pData->FrameCount;
}

} }
}   // namespace f4m_1421fa3f0

// @f4 0x1421fa400
namespace f4m_1421fa400 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18; // +0x18
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
};


void FUN_1421fa400(Object* apArg1)
{
    apArg1->m38->m18->vf10();
}
}   // namespace f4m_1421fa400

// @f4 0x1421fa4a0
namespace f4m_1421fa4a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};

void FUN_1421fa410(void*);

void FUN_1421fa4a0(Object* apArg1)
{
    FUN_1421fa410(apArg1->m40);
}
}   // namespace f4m_1421fa4a0

// @f4 0x1421fa640
namespace f4m_1421fa640 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};

void FUN_1421fa4b0(void*);

void FUN_1421fa640(Object* apArg1)
{
    FUN_1421fa4b0(apArg1->m40);
}
}   // namespace f4m_1421fa640

// @f4 0x1421fa650
namespace f4m_1421fa650 {
struct Inner_1421fa650
{
    uint8_t unk00[0x70];
    float value;                 
};

struct Outer_1421fa650
{
    uint8_t unk00[0x40];
    Inner_1421fa650* inner;      
};

float FUN_1421fa650(Outer_1421fa650* obj)
{
    return obj->inner->value;
}
}   // namespace f4m_1421fa650

// @f4 0x1421fa660
namespace f4m_1421fa660 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct FrameRateSource
{
    uint8_t unknown000[0x70];
    float frameRate;
};

struct MovieDefData
{
    uint8_t unknown000[0x40];
    FrameRateSource* source;
};

struct FrameRateHolder
{
    uint8_t unknown000[0x18];
    MovieDefData* data;
};

struct MovieDefImpl
{
    uint8_t unknown000[0x38];
    FrameRateHolder* holder;
};

float FUN_1421fa660(const MovieDefImpl* object)
{
    FrameRateHolder* holder = object->holder;
    MovieDefData* data = holder->data;
    FrameRateSource* source = data->source;
    return source->frameRate;
}
}   // namespace f4m_1421fa660

// @f4 0x1421fa680
namespace f4m_1421fa680 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    int8_t pad0[0x40];
    Object2* m40; // +0x40
    Object3* FUN_1421fa680(Object3* __restrict apArg2);
};

struct Object2
{
    char pad0[0x60];
    float m60; // +0x60
    float m64; // +0x64
    float m68; // +0x68
    float m6c; // +0x6c
};

struct Object3
{
    float m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
    float mc; // +0xc
};


Object3* Object::FUN_1421fa680(Object3* __restrict apArg2)
{
    Object2* __restrict value = this->m40;
    apArg2->m0 = this->m40->m60 * 0.05f;
    float value3 = value->m64;
    apArg2->m4 = 0.05f * value3;
    apArg2->m8 = (this->m40->m68 * 0.05f);
    auto t1 = value->m6c;
    apArg2->mc = t1 * 0.05f;
    return apArg2;
}
}   // namespace f4m_1421fa680

// @f4 0x1421fa6d0
namespace f4m_1421fa6d0 {
// virtual Scaleform::Render::Rect<float> Scaleform::GFx::MovieDefImpl::GetFrameRect() const
// src: PC_PDB_2019 0x1421fa6d0
namespace Scaleform {
namespace Render {
template <class T> class Rect
{
public:
    T x1, y1, x2, y2;
    Rect(T left, T top, T right, T bottom) : x1(left), y1(top), x2(right), y2(bottom) {}
};
}
namespace GFx {

inline float TwipsToPixels(float x) { return x * 0.05f; }
inline Render::Rect<float> TwipsToPixels(const Render::Rect<float>& r)
{
    return Render::Rect<float>(TwipsToPixels(r.x1), TwipsToPixels(r.y1), TwipsToPixels(r.x2), TwipsToPixels(r.y2));
}

class MovieDataDef
{
public:
    char pad[0x60];
    Render::Rect<float> FrameRect;
};

class MovieDataDefHolder
{
public:
    char pad[0x40];
    MovieDataDef* pData;
    const Render::Rect<float>& GetFrameRect() const { return pData->FrameRect; }
};

class BindData
{
public:
    char pad[0x18];
    MovieDataDefHolder* pDataDef;
};

class MovieDefImpl
{
public:
    virtual Render::Rect<float> GetFrameRect() const;
    char pad[0x30];
    BindData* pBindData;
};

// src: PC_PDB_2019 0x1421fa6d0
Render::Rect<float> MovieDefImpl::GetFrameRect() const
{
    return TwipsToPixels(pBindData->pDataDef->GetFrameRect());
}

}}
}   // namespace f4m_1421fa6d0

// @f4 0x1421fa720
namespace f4m_1421fa720 {
int64_t FUN_1421fa720(int64_t argument1)
{
  int64_t value1;
  int64_t value2;
  int64_t value3;

  value2 = 0x1505;
  value3 = 8;
  do {
    value1 = value3 + -1;
    value3 = value3 + -1;
    value2 = value2 * 0x1003f + (uint64_t)*(uint8_t *)(value1 + argument1);
  } while (value3 != 0);
  return value2;
}
}   // namespace f4m_1421fa720

// @f4 0x1421fa750
namespace f4m_1421fa750 {
uint64_t FUN_1421fa750(uint32_t* value)
{
    uint32_t v = *value;
    return (uint64_t)v ^ ((uint64_t)v >> 8);
}
}   // namespace f4m_1421fa750

// @f4 0x1421fa760
namespace f4m_1421fa760 {
int64_t FUN_1421fa760(int64_t argument1)
{
  int64_t value1;
  int64_t value2;
  int64_t value3;

  value2 = 0x1505;
  value3 = 4;
  do {
    value1 = value3 + -1;
    value3 = value3 + -1;
    value2 = value2 * 0x1003f + (uint64_t)*(uint8_t *)(value1 + argument1);
  } while (value3 != 0);
  return value2;
}
}   // namespace f4m_1421fa760

// @f4 0x1421fa790
namespace f4m_1421fa790 {
// src: PC_PDB_2019 0x1421fa790
namespace Scaleform
{

class String
{
public:
    static unsigned __int64 BernsteinHashFunctionCIS(void const* pdataIn, unsigned __int64 size,
                                                     unsigned __int64 seed);
};

// The header a tagged string pointer points at: the length word's top field is
// a flag, and the characters follow the header.
struct StringHeader
{
    unsigned __int64 m_lengthAndFlags; // 0x00
    unsigned int m_flags;              // 0x08
    char m_chars[1];                   // 0x0c
};

class StringLH_HashNode
{
public:
    unsigned __int64 GetHash() const;

private:
    char const* m_pData; // 0x00: pointer with the low bits tagged
};

// Hashes the node's string with the case-insensitive Bernstein function.
unsigned __int64 StringLH_HashNode::GetHash() const
{
    StringHeader const* pHeader = reinterpret_cast<StringHeader const*>(
        reinterpret_cast<uintptr_t>(m_pData) & ~static_cast<uintptr_t>(3));
    return String::BernsteinHashFunctionCIS(pHeader->m_chars,
                                            pHeader->m_lengthAndFlags & 0x7FFFFFFFFFFFFFFFULL, 5381);
}

} // namespace Scaleform
}   // namespace f4m_1421fa790

// @f4 0x1421fa7c0
namespace f4m_1421fa7c0 {
// src: PC_PDB_2019 0x1421fa7c0
namespace Scaleform
{

class String
{
public:
    static unsigned __int64 BernsteinHashFunctionCIS(void const* pdataIn, unsigned __int64 size,
                                                     unsigned __int64 seed);
};

// The header a tagged string pointer points at: the length word's top field is
// a flag, and the characters follow the header.
struct StringHeader
{
    unsigned __int64 m_lengthAndFlags; // 0x00
    unsigned int m_flags;              // 0x08
    char m_chars[1];                   // 0x0c
};

class StringLH_HashNode
{
public:
    unsigned __int64 FUN_1421fa7c0() const;

private:
    char const* m_pData; // 0x00: pointer with the low bits tagged
};

// Hashes the node's string with the case-insensitive Bernstein function.
unsigned __int64 StringLH_HashNode::FUN_1421fa7c0() const
{
    StringHeader const* pHeader = reinterpret_cast<StringHeader const*>(
        reinterpret_cast<uintptr_t>(m_pData) & ~static_cast<uintptr_t>(3));
    return String::BernsteinHashFunctionCIS(pHeader->m_chars,
                                            pHeader->m_lengthAndFlags & 0x7FFFFFFFFFFFFFFFULL, 5381);
}

} // namespace Scaleform
}   // namespace f4m_1421fa7c0

// @f4 0x1421fa7f0
namespace f4m_1421fa7f0 {
// src: PC_PDB_2019 0x1421fa7f0
namespace Scaleform
{

class String
{
public:
    static unsigned __int64 BernsteinHashFunctionCIS(void const* pdataIn, unsigned __int64 size,
                                                     unsigned __int64 seed);
};

// The header a tagged string pointer points at: the length word's top field is
// a flag, and the characters follow the header.
struct StringHeader
{
    unsigned __int64 m_lengthAndFlags; // 0x00
    unsigned int m_flags;              // 0x08
    char m_chars[1];                   // 0x0c
};

class StringLH_HashNode
{
public:
    unsigned __int64 FUN_1421fa7f0() const;

private:
    char const* m_pData; // 0x00: pointer with the low bits tagged
};

// Hashes the node's string with the case-insensitive Bernstein function.
unsigned __int64 StringLH_HashNode::FUN_1421fa7f0() const
{
    StringHeader const* pHeader = reinterpret_cast<StringHeader const*>(
        reinterpret_cast<uintptr_t>(m_pData) & ~static_cast<uintptr_t>(3));
    return String::BernsteinHashFunctionCIS(pHeader->m_chars,
                                            pHeader->m_lengthAndFlags & 0x7FFFFFFFFFFFFFFFULL, 5381);
}

} // namespace Scaleform
}   // namespace f4m_1421fa7f0

// @f4 0x1421fa820
namespace f4m_1421fa820 {
namespace Scaleform {
namespace GFx {
struct ResourceId {
    uint8_t data[8];
};
}
struct StringLH;
template<class T> struct FixedSizeHash;
template<class A, class B, class C> struct HashNode {
    struct NodeRef {
        const A* pFirst;
        const B* pSecond;
        unsigned __int64 GetHash() const;
    };
};
}

unsigned __int64 Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::StringLH,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >::NodeRef::GetHash() const
{
    int64_t index;
    uint64_t hash;
    index = 8;
    hash = 0x1505u;
    do {
        --index;
        hash = 0x1003f * hash + (((const uint8_t*)pFirst)[index]);
    } while (index);
    return hash;
}
}   // namespace f4m_1421fa820

// @f4 0x1421fa850
namespace f4m_1421fa850 {
uint64_t FUN_1421fa850(uint32_t** handle)
{
    uint32_t value = **handle;
    return (value >> 8) ^ value;
}
}   // namespace f4m_1421fa850

// @f4 0x1421fa860
namespace f4m_1421fa860 {
struct StringStub
{
    const char* m_data;
};

// djb2-style hash over the four bytes of a string field (multiplier 0x1003f, seed 0x1505).
unsigned __int64 FUN_1421fa860(const StringStub& str)
{
    unsigned __int64 length = 4;
    unsigned __int64 hash = 0x1505;
    const char* data = str.m_data;
    do
    {
        --length;
        unsigned char ch = data[length];
        hash = hash * 0x1003f + ch;
    } while (length);
    return hash;
}
}   // namespace f4m_1421fa860

// @f4 0x1421fa890
namespace f4m_1421fa890 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef long             SInt32;

    class String
    {
    public:
        // Set when GetLength() == GetSize() for this string.
        static const UPInt Flag_LengthIsSize = (UPInt)1 << (sizeof(UPInt) * 8 - 1);

        enum HeapType
        {
            HT_Global  = 0,
            HT_Local   = 1,
            HT_Dynamic = 2,
            HT_Mask    = 3
        };

        struct DataDesc
        {
            UPInt           Size;
            volatile SInt32 RefCount;
            char            Data[1];

            UPInt GetSize() const { return Size & ~(UPInt)String::Flag_LengthIsSize; }
        };

        // The heap type of the string lives in the low bits of the data pointer.
        union
        {
            DataDesc* pData;
            UPInt     HeapTypeBits;
        };

        DataDesc* GetData() const
        {
            union
            {
                DataDesc* pData;
                UPInt     HeapTypeBits;
            } desc;

            desc.pData = pData;
            desc.HeapTypeBits &= ~(UPInt)HT_Mask;
            return desc.pData;
        }

        const char* ToCStr() const  { return GetData()->Data; }
        UPInt       GetSize() const { return GetData()->GetSize(); }

        static UPInt BernsteinHashFunctionCIS(const void* pdataIn, UPInt size, UPInt seed = 5381);

        struct NoCaseHashFunctor
        {
            UPInt operator()(const String& data) const
            {
                UPInt size = data.GetSize();
                return String::BernsteinHashFunctionCIS((const char*)data.ToCStr(), size);
            }
        };
    };

    template <class C, class U, class HashF>
    struct HashNode
    {
        typedef HashNode<C, U, HashF> SelfType;

        C First;
        U Second;

        struct NodeRef
        {
            const C* pFirst;
            const U* pSecond;

            NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) { }
            NodeRef(const NodeRef& src) : pFirst(src.pFirst), pSecond(src.pSecond) { }

            // src: PC_PDB_2019 0x1421fa890
            UPInt GetHash() const { return HashF()(*pFirst); }
        };
    };

    template struct HashNode<String, bool, String::NoCaseHashFunctor>::NodeRef;
}
}   // namespace f4m_1421fa890

// @f4 0x1421fa8c0
namespace f4m_1421fa8c0 {
struct StringData_1421fa8c0 {
    volatile uint64_t info;
    uint16_t unk08;
    uint16_t unk08_hi;
    char text[0x1];
};

struct TaggedString_1421fa8c0 {
    volatile int64_t tagged;
    TaggedString_1421fa8c0(const TaggedString_1421fa8c0& rhs_) { tagged = rhs_.tagged; }
    TaggedString_1421fa8c0() {}
};

struct StringHolder_1421fa8c0 {
    TaggedString_1421fa8c0* value;
    uint64_t FUN_1421fa8c0();
    __forceinline StringHolder_1421fa8c0& operator=(const StringHolder_1421fa8c0& rhs_) { value = rhs_.value; return *this; }
};

extern "C" uint64_t FUN_142124630(const char* text, uint64_t info, int);

template<class T> inline T QLoad(const T& v) { return v; }

uint64_t StringHolder_1421fa8c0::FUN_1421fa8c0()
{
    TaggedString_1421fa8c0* tagged;
    tagged = (&this->value)[0];
    union { StringData_1421fa8c0* data; unsigned char pad_1[8]; }; data = (StringData_1421fa8c0*)((QLoad(tagged->tagged)) & ~3ULL);
    return (uint64_t)(FUN_142124630((&data->text)[0], (((&data->info))[0]) & 0x7fffffffffffffffULL, 0x1505));
}
}   // namespace f4m_1421fa8c0

// @f4 0x1421fa8f0
namespace f4m_1421fa8f0 {
struct StringData_1421fa8c0 {
    volatile uint64_t info;
    uint16_t unk08;
    uint16_t unk08_hi;
    char text[0x1];
};

struct TaggedString_1421fa8c0 {
    volatile int64_t tagged;
    TaggedString_1421fa8c0(const TaggedString_1421fa8c0& rhs_) { tagged = rhs_.tagged; }
    TaggedString_1421fa8c0() {}
};

struct StringHolder_1421fa8c0 {
    TaggedString_1421fa8c0* value;
    uint64_t FUN_1421fa8f0();
    __forceinline StringHolder_1421fa8c0& operator=(const StringHolder_1421fa8c0& rhs_) { value = rhs_.value; return *this; }
};

extern "C" uint64_t FUN_142124630(const char* text, uint64_t info, int);

template<class T> inline T QLoad(const T& v) { return v; }

uint64_t StringHolder_1421fa8c0::FUN_1421fa8f0()
{
    TaggedString_1421fa8c0* tagged;
    tagged = (&this->value)[0];
    union { StringData_1421fa8c0* data; unsigned char pad_1[8]; }; data = (StringData_1421fa8c0*)((QLoad(tagged->tagged)) & ~3ULL);
    return (uint64_t)(FUN_142124630((&data->text)[0], (((&data->info))[0]) & 0x7fffffffffffffffULL, 0x1505));
}
}   // namespace f4m_1421fa8f0

// @f4 0x1421fa920
namespace f4m_1421fa920 {
struct HashState_1421fa920
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t dataPtr;   
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

uint64_t FUN_142124600(const void* data, uint64_t length, uint32_t seed);

uint64_t FUN_1421fa920(HashState_1421fa920* state)
{
    uint64_t ptr = state->dataPtr & ~(uint64_t)3;
    uint64_t length = *(uint64_t*)ptr & 0x7fffffffffffffffULL;
    uint64_t hash = FUN_142124600((const void*)(ptr + 0xc), length, 0x1505);

    uint64_t h = state->unk18;
    h ^= state->unk28;
    h >>= 7;
    h ^= state->unk20;
    h ^= state->unk18;
    h ^= state->unk28;
    h ^= hash;
    return h;
}
}   // namespace f4m_1421fa920

// @f4 0x1421fa980
namespace f4m_1421fa980 {
struct HashSource_1421fa980
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

uint64_t FUN_142124600(const void* data, uint64_t length, uint32_t seed);

uint64_t FUN_1421fa980(void* unused, HashSource_1421fa980* source)
{
    uint64_t* block = (uint64_t*)(source->unk10 & 0xfffffffffffffffcULL);
    uint64_t length = *block & 0x7fffffffffffffffULL;
    const void* data = (const uint8_t*)block + 0xc;

    uint64_t hash = FUN_142124600(data, length, 0x1505);

    uint64_t result = source->unk18 ^ source->unk28;
    result >>= 7;
    result ^= source->unk20;
    result ^= source->unk18;
    result ^= source->unk28;
    result ^= hash;
    return result;
}
}   // namespace f4m_1421fa980

// @f4 0x1421fa9e0
namespace f4m_1421fa9e0 {
uint64_t FUN_1421fa9e0(int64_t argument1)
{
  int64_t value1;

  value1 = *(int64_t *)(argument1 + 0x18);
  return *(uint64_t *)(argument1 + 0x10) ^
         ((*(uint64_t *)(argument1 + 0x10) ^ *(uint64_t *)(value1 + 0x10) ^
          *(uint64_t *)(value1 + 0x18) ^ *(uint64_t *)(value1 + 0x20) ^ *(uint64_t *)(value1 + 0x30)
          ^ *(uint64_t *)(value1 + 0x38) ^ *(uint64_t *)(value1 + 0x40) ^
         *(uint64_t *)(value1 + 0x48)) >> 7) ^ *(uint64_t *)(value1 + 0x10) ^
         *(uint64_t *)(value1 + 0x18) ^ *(uint64_t *)(value1 + 0x20) ^ *(uint64_t *)(value1 + 0x30)
         ^ *(uint64_t *)(value1 + 0x38) ^ *(uint64_t *)(value1 + 0x40) ^
         *(uint64_t *)(value1 + 0x48);
}
}   // namespace f4m_1421fa9e0

// @f4 0x1421faa50
namespace f4m_1421faa50 {
uint64_t FUN_1421faa50(uint64_t argument1,int64_t argument2)
{
  int64_t value1;

  value1 = *(int64_t *)(argument2 + 0x18);
  return *(uint64_t *)(argument2 + 0x10) ^
         ((*(uint64_t *)(argument2 + 0x10) ^ *(uint64_t *)(value1 + 0x10) ^
          *(uint64_t *)(value1 + 0x18) ^ *(uint64_t *)(value1 + 0x20) ^ *(uint64_t *)(value1 + 0x30)
          ^ *(uint64_t *)(value1 + 0x38) ^ *(uint64_t *)(value1 + 0x40) ^
         *(uint64_t *)(value1 + 0x48)) >> 7) ^ *(uint64_t *)(value1 + 0x10) ^
         *(uint64_t *)(value1 + 0x18) ^ *(uint64_t *)(value1 + 0x20) ^ *(uint64_t *)(value1 + 0x30)
         ^ *(uint64_t *)(value1 + 0x38) ^ *(uint64_t *)(value1 + 0x40) ^
         *(uint64_t *)(value1 + 0x48);
}
}   // namespace f4m_1421faa50

// @f4 0x1421fab30
namespace f4m_1421fab30 {
struct Inner_1421fab30
{
    char pad00[0x64];
    float low;      
    char pad68[4];
    float high;     
};

struct Middle_1421fab30
{
    char pad00[0x40];
    Inner_1421fab30* inner;
};

struct Outer_1421fab30
{
    char pad00[0x18];
    Middle_1421fab30* middle;
};

struct Root_1421fab30
{
    char pad00[0x38];
    Outer_1421fab30* outer;
};

extern float DAT_142c54428;

float FUN_1421fab30(Root_1421fab30* root)
{
    Inner_1421fab30* inner = root->outer->middle->inner;
    return ceilf((inner->high - inner->low) * DAT_142c54428);
}
}   // namespace f4m_1421fab30

// @f4 0x1421fab60
namespace f4m_1421fab60 {
namespace Scaleform {
class MemoryHeap {
public:
    struct HeapDesc {
        unsigned Flags;
        size_t MinAlign, Granularity, Reserve, Threshold, Limit, HeapId;
        void* Arena;
        HeapDesc() { Arena=0; Flags=4; MinAlign=32; Granularity=4096; Reserve=0; Threshold=~size_t(0); Limit=0; HeapId=5; }
    };
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&);
    virtual void Slot5(); virtual void Slot6(); virtual void Slot7();
    virtual void Release();
};
namespace GFx { class MovieDataDef { public: class LoadTaskData {
    char loadState[0x38];
    MemoryHeap* pHeap;
    MemoryHeap* pImageHeap;
public:
    MemoryHeap* GetImageHeap();
}; };
// src: PC_PDB_2019 0x1421fab60
MemoryHeap* MovieDataDef::LoadTaskData::GetImageHeap() {
    if (!pImageHeap) {
        MemoryHeap::HeapDesc desc;
        MemoryHeap* heap = pHeap->CreateHeap("_Images", desc);
        if (pImageHeap) pImageHeap->Release();
        pImageHeap = heap;
    }
    return pImageHeap;
}
} }
}   // namespace f4m_1421fab60

// @f4 0x1421fac00
namespace f4m_1421fac00 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};

void FUN_1421fab60(void*);

void FUN_1421fac00(Object* apArg1)
{
    FUN_1421fab60(apArg1->m38->m18->m40);
}
}   // namespace f4m_1421fac00

// @f4 0x1421fac20
namespace f4m_1421fac20 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp, MovieDefImpl::BindTaskData::GetImportSourceMovie
// src: PC_PDB_2019 0x1421fac20
struct CRITICAL_SECTION {
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION*);

namespace Scaleform {

typedef unsigned __int64 UPInt;

class Lock {
public:
    CRITICAL_SECTION cs;
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }
    class Locker {
    public:
        Lock* pLock;
        inline Locker(Lock* plock) { pLock = plock; pLock->DoLock(); }
        inline ~Locker() { pLock->Unlock(); }
    };
};

namespace GFx {

class MovieDefImpl;

template<class T> class Ptr {
public:
    T* pObject;
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
};

template<class T, int Shift, class Policy> class ArrayLH {
public:
    T*    Data;
    UPInt Size;
    UPInt Policy;
    UPInt GetSize() const { return Size; }
    T& operator[](UPInt i) const { return Data[i]; }
};

class ArrayDefaultPolicy {};

class MovieDefImpl
{
public:
    class BindTaskData
    {
    public:
        MovieDefImpl* GetImportSourceMovie(unsigned importIndex);
    private:
        char          Unused0[128];
        ArrayLH<Ptr<MovieDefImpl>, 264, ArrayDefaultPolicy> ImportSourceMovies;
        Lock          ImportSourceLock;
        char          Unused1[64];
    };
};

MovieDefImpl* MovieDefImpl::BindTaskData::GetImportSourceMovie(unsigned importIndex)
{
    Lock::Locker loc(&ImportSourceLock);
    if (importIndex >= ImportSourceMovies.GetSize())
        return 0;
    return ImportSourceMovies[importIndex];
}

}

}
}   // namespace f4m_1421fac20

// @f4 0x1421fac80
namespace f4m_1421fac80 {
struct CRITICAL_SECTION
{
    void* DebugInfo;                                        // +0x00
    long LockCount;                                         // +0x08
    long RecursionCount;                                    // +0x0C
    void* OwningThread;                                     // +0x10
    void* LockSemaphore;                                    // +0x18
    unsigned __int64 SpinCount;                             // +0x20
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

class CriticalSectionGuard
{
public:
    explicit CriticalSectionGuard(CRITICAL_SECTION& rLock) : m_pLock(&rLock) { EnterCriticalSection(m_pLock); }
    ~CriticalSectionGuard() { LeaveCriticalSection(m_pLock); }

private:
    CRITICAL_SECTION* m_pLock;
};

namespace Scaleform
{
namespace GFx
{
class MovieDataDef
{
public:
    class LoadTaskData
    {
    public:
        unsigned int GetInitActionListSize() const;

        unsigned char m_pad_0000[0x190];                    // +0x000
        mutable CRITICAL_SECTION m_Lock;                    // +0x190
        unsigned char m_pad_01B8[0x1D8 - 0x1B8];            // +0x1B8
        unsigned int m_uiInitActionListSize;                // +0x1D8
    };
};
}
}

// src: PC_PDB_2019 0x1421fac80
unsigned int Scaleform::GFx::MovieDataDef::LoadTaskData::GetInitActionListSize() const
{
    CriticalSectionGuard kGuard(m_Lock);

    return m_uiInitActionListSize;
}
}   // namespace f4m_1421fac80

// @f4 0x1421facc0
#pragma push_macro("WIN32_LEAN_AND_MEAN")
namespace f4m_1421facc0 {
#define WIN32_LEAN_AND_MEAN

namespace Scaleform {
    struct Lock {
        CRITICAL_SECTION cs;

        struct Locker {
            Locker(Lock* lock) throw() : pLock(lock) {
                EnterCriticalSection(&pLock->cs);
            }
            ~Locker() throw() {
                LeaveCriticalSection(&pLock->cs);
            }
            Lock* pLock;
        };
    };

    struct ArrayDefaultPolicy {};

    template <class T, int SID, class Policy>
    class ArrayLH {
    public:
        T* Data;
        uint64_t Size;
        uint64_t Capacity;
    };

    namespace GFx {
        class ExecuteTag;

        struct TimelineDef {
            struct Frame {
                Frame& operator=(const Frame& rhs) {
                    pTagPtrList = rhs.pTagPtrList;
                    TagCount = rhs.TagCount;
                    return *this;
                }
                ExecuteTag** pTagPtrList;
                unsigned int TagCount;
            };
        };

        class MovieDataDef {
        public:
            class LoadTaskData {
            public:
                bool GetInitActions(TimelineDef::Frame* pframe, int frameNumber) const;

                uint8_t pad0[400];
                mutable Lock PlaylistLock;
                ArrayLH<TimelineDef::Frame, 2, ArrayDefaultPolicy> Playlist;
                ArrayLH<TimelineDef::Frame, 2, ArrayDefaultPolicy> InitActionList;
            };
        };
    }
}

// src: PC_PDB_2019 0x1421facc0
bool Scaleform::GFx::MovieDataDef::LoadTaskData::GetInitActions(
    TimelineDef::Frame* pframe,
    int frameNumber) const
{
    Lock::Locker lock(&PlaylistLock);
    if (static_cast<unsigned int>(frameNumber) >= InitActionList.Size) {
        return false;
    }
    *pframe = InitActionList.Data[frameNumber];
    return true;
}
}   // namespace f4m_1421facc0
#pragma pop_macro("WIN32_LEAN_AND_MEAN")

// @f4 0x1421fad40
namespace f4m_1421fad40 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};

void FUN_1421facc0(void*);

void FUN_1421fad40(Object* apArg1)
{
    FUN_1421facc0(apArg1->m40);
}
}   // namespace f4m_1421fad40

// @f4 0x1421fad50
namespace f4m_1421fad50 {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
};

void FUN_142127090(void*, void*);

void* FUN_1421fad50(Object* apArg1, void* apArg2)
{
    FUN_142127090(apArg2, &apArg1->m28);
    return apArg2;
}
}   // namespace f4m_1421fad50

// @f4 0x1421fad70
namespace f4m_1421fad70 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void FUN_1421f84f0(void*, void*, void*);

void* FUN_1421fad70(Object* apArg1, void* apArg2)
{
    FUN_1421f84f0(apArg2, apArg1->m38->m18, apArg1->m30);
    return apArg2;
}
}   // namespace f4m_1421fad70

// @f4 0x1421fadc0
namespace f4m_1421fadc0 {
// src: PC_PDB_2019 0x1421fadc0

namespace Scaleform {
namespace GFx {
namespace ResourceKey {

enum KeyType {
    KEY_TYPE_2 = 2
};

} // namespace ResourceKey

class GFxMovieDefImplKeyInterface {
public:
    virtual ResourceKey::KeyType GetKeyType(void* hdata) const;
};

ResourceKey::KeyType GFxMovieDefImplKeyInterface::GetKeyType(void* hdata) const {
    return ResourceKey::KEY_TYPE_2;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421fadc0

// @f4 0x1421fadd0
namespace f4m_1421fadd0 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int FUN_1421fadd0()
{
    return 1;
}
}   // namespace f4m_1421fadd0

// @f4 0x1421fae70
namespace f4m_1421fae70 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};

void FUN_1421fade0(void*);

void FUN_1421fae70(Object* apArg1)
{
    FUN_1421fade0(apArg1->m40);
}
}   // namespace f4m_1421fae70

// @f4 0x1421fae80
namespace f4m_1421fae80 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x40];
    Object4* m40; // +0x40
};

struct Object4
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
};


void* FUN_1421fae80(Object* apArg1)
{
    return apArg1->m38->m18->m40->m38;
}
}   // namespace f4m_1421fae80

// @f4 0x1421faea0
namespace f4m_1421faea0 {
namespace Scaleform
{
    class MemoryHeap;

    template<class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    template<class T>
    struct ArrayLHStandIn
    {
        T*     Data;
        size_t Size;
        size_t Capacity;
    };

    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class Lock
    {
    public:
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
    };

    namespace GFx
    {
        class MovieDataDef;
        class LoadUpdateSync;

        class ResourceBinding
        {
        public:
            uint64_t unk00;
            uint64_t unk08;
            uint64_t unk10;
            uint64_t unk18;
            uint64_t unk20;
            uint64_t unk28;
            uint64_t unk30;
            uint64_t unk38;
            uint64_t unk40;
            uint64_t unk48;
        };

        class MovieDefImpl
        {
        public:
            class BindTaskData : public RefCountImplCore
            {
            public:
                unsigned GetLoadingFrame() const;

                MemoryHeap*                      pHeap;
                Ptr<MovieDataDef>                pDataDef;
                MovieDefImpl*                    pDefImpl_Unsafe;
                unsigned                         LoadFlags;
                ResourceBinding                  ResourceBinding;
                ArrayLHStandIn<Ptr<MovieDefImpl> > ImportSourceMovies;
                Lock                             ImportSourceLock;
                ArrayLHStandIn<Ptr<MovieDefImpl> > ResourceImports;
                void*                            BoundShapeMeshProviders;
                volatile unsigned                BindState;
                Ptr<LoadUpdateSync>              pBindUpdate;
                volatile unsigned                BindingFrame;
                volatile unsigned long           BytesLoaded;
                volatile bool                    BindingCanceled;
            };
        };

        // src: PC_PDB_2019 0x1421faea0
        unsigned MovieDefImpl::BindTaskData::GetLoadingFrame() const
        {
            return BindingFrame;
        }
    }
}
}   // namespace f4m_1421faea0

// @f4 0x1421faeb0
namespace f4m_1421faeb0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    Object2* m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0xe8];
    int me8; // +0xe8
};


int FUN_1421faeb0(Object* apArg1)
{
    return apArg1->m40->me8;
}
}   // namespace f4m_1421faeb0

// @f4 0x1421faec0
namespace f4m_1421faec0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0xf0];
    int mf0; // +0xf0
};


int FUN_1421faec0(Object* apArg1)
{
    return apArg1->m38->mf0;
}
}   // namespace f4m_1421faec0

// @f4 0x1421faed0
namespace f4m_1421faed0 {
uint32_t FUN_1421faed0(int64_t argument1,int64_t argument2,uint32_t argument3)
{
  uint32_t value1;

  if (argument2 == 0) {
    return *(uint32_t *)(argument1 + 0xe0);
  }
  value1 = *(uint32_t *)(argument1 + 0xe0);
  if (argument3 < *(uint32_t *)(argument1 + 0xe0)) {
    value1 = argument3;
  }
  if (*(int64_t *)(argument1 + 0xd8) != 0) {
    memcpy((void *)(argument2), (const void *)(*(int64_t *)(argument1 + 0xd8)), (size_t)(value1));
  }
  return value1;
}
}   // namespace f4m_1421faed0

// @f4 0x1421faf20
namespace f4m_1421faf20 {
uint32_t FUN_1421faf20(int64_t argument1,int64_t argument2,uint32_t argument3)
{
  int64_t value1;
  uint32_t value2;

  value1 = *(int64_t *)(argument1 + 0x40);
  if (argument2 == 0) {
    return *(uint32_t *)(value1 + 0xe0);
  }
  value2 = *(uint32_t *)(value1 + 0xe0);
  if (argument3 < *(uint32_t *)(value1 + 0xe0)) {
    value2 = argument3;
  }
  if (*(int64_t *)(value1 + 0xd8) != 0) {
    memcpy((void *)(argument2), (const void *)(*(int64_t *)(value1 + 0xd8)), (size_t)(value2));
  }
  return value2;
}
}   // namespace f4m_1421faf20

// @f4 0x1421faf70
namespace f4m_1421faf70 {
uint32_t FUN_1421faf70(int64_t argument1,int64_t argument2,uint32_t argument3)
{
  int64_t value1;
  uint32_t value2;

  value1 = *(int64_t *)(*(int64_t *)(*(int64_t *)(argument1 + 0x38) + 0x18) + 0x40);
  if (argument2 == 0) {
    return *(uint32_t *)(value1 + 0xe0);
  }
  value2 = *(uint32_t *)(value1 + 0xe0);
  if (argument3 < *(uint32_t *)(value1 + 0xe0)) {
    value2 = argument3;
  }
  if (*(int64_t *)(value1 + 0xd8) != 0) {
    memcpy((void *)(argument2), (const void *)(*(int64_t *)(value1 + 0xd8)), (size_t)(value2));
  }
  return value2;
}
}   // namespace f4m_1421faf70

// @f4 0x1421fafd0
namespace f4m_1421fafd0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};


void* FUN_1421fafd0(Object* apArg1)
{
    return apArg1->m38->m18;
}
}   // namespace f4m_1421fafd0
