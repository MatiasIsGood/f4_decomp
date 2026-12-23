// src/f4staging/f4blk_1423e0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1423e3000
namespace f4m_1423e3000 {
// permuter: matched under flags: /O2 /GS /MD /GR
// src: PDB 1.10.155
extern void* DAT_142f0f358;

namespace Scaleform
{
struct StringLH
{
    void* handle;
    StringLH();
};
}

struct HTMLImageTagDesc;

struct CountField
{
    int value;
    CountField(HTMLImageTagDesc* owner, void* vtable);
};

struct ZeroBlock
{
    void* data0;
    void* data2;
    void* data1;
    ZeroBlock();
};

struct HTMLImageTagDesc
{
    void* vtable;
    int tagType;
    ZeroBlock zeros;
    void* unused28;
    float rectX;
    float rectY;
    void* data38;
    int count40;
    float rect2X;
    float rect2Y;
    CountField count4c;
    Scaleform::StringLH name;
    Scaleform::StringLH className;
    void* data60;
    int index;
    bool enabled;

    HTMLImageTagDesc();
};

CountField::CountField(HTMLImageTagDesc* owner, void* vtable)
    : value(0)
{
    (&owner->vtable)[0] = vtable;
}

ZeroBlock::ZeroBlock() : data0(0), data1(0), data2(0) {}

// Change vs base: count4c listed first in the mem-initializer list.
HTMLImageTagDesc::HTMLImageTagDesc()
    : count4c(this, &DAT_142f0f358),
      tagType(1),
      zeros(),
      rectX(1.0f),
      rectY(0.0f),
      data38(0),
      count40(0),
      rect2X(1.0f),
      rect2Y(0.0f)
{
    data60 = 0;
    index = -1;
    enabled = false;
}
}   // namespace f4m_1423e3000

// @f4 0x1423e3080
namespace f4m_1423e3080 {
// An object counted without locking.
class RefCounted {
public:
    virtual ~RefCounted();

    void AddRef() { ++refCount; }

    int32_t refCount;
};

// A counted pointer.
template <class T>
struct Ptr {
    Ptr(const Ptr& other)
    {
        if (other.object) {
            other.object->AddRef();
        }
        object = other.object;
    }

    T* object;
};

// A list of elements; FUN_1421247a0 builds it from a number of another list's elements.
struct ElementList {
    ElementList(const ElementList& other) { FUN_1421247a0(other, other.size); }

    void FUN_1421247a0(const ElementList& source, size_t count);

    void* data;
    size_t size;
};

// A shared object with two lists, five numbers and a flag.
struct ListsAndNumbers {
    ListsAndNumbers(const ListsAndNumbers& other);

    Ptr<RefCounted> shared;
    ElementList first;
    ElementList second;
    uint32_t unk28;
    uint32_t unk2C;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    bool unk3C;
};

// Copies every member: a reference on the shared object, the two lists, the numbers and the flag.
ListsAndNumbers::ListsAndNumbers(const ListsAndNumbers& other)
    : shared(other.shared),
      first(other.first),
      second(other.second),
      unk28(other.unk28),
      unk2C(other.unk2C),
      unk30(other.unk30),
      unk34(other.unk34),
      unk38(other.unk38),
      unk3C(other.unk3C)
{
}
}   // namespace f4m_1423e3080

// @f4 0x1423e3100
namespace f4m_1423e3100 {
// src: PC_PDB_2019 0x1423e3100

struct MemoryHeap;

void FUN_142123160(void* self, MemoryHeap* pheap);

namespace Scaleform {
namespace Render {
namespace Text {
namespace StyledText {

struct HTMLImageTagInfo {
    void* pTextImageDesc;
    unsigned char Url[16];
    unsigned char Id[16];
    unsigned int Width;
    unsigned int Height;
    int VSpace;
    int HSpace;
    unsigned int ParaId;
    unsigned char Alignment;

    HTMLImageTagInfo(MemoryHeap* pheap);
};

HTMLImageTagInfo::HTMLImageTagInfo(MemoryHeap* pheap)
{
    pTextImageDesc = 0;
    FUN_142123160(Url, pheap);
    FUN_142123160(Id, pheap);
    Width = 0;
    Height = 0;
    VSpace = 0;
    HSpace = 0;
    ParaId = 0xffffffff;
    Alignment = 0;
}

} // namespace StyledText
} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1423e3100

// @f4 0x1423e3180
namespace f4m_1423e3180 {
struct TextFormat_1423e3180
{
    uint8_t unk00[0x50];             
};

struct ParagraphFormat_1423e3180
{
    uint8_t unk00[0x28];             
};

struct StackElemDesc_1423e3180
{
    uint8_t unk00[0x20];                          
    TextFormat_1423e3180 textFormat;              
    ParagraphFormat_1423e3180 paragraphFormat;    
};

struct Object_1423e3180
{
    StackElemDesc_1423e3180* data;    
    uint64_t count;                   
};

struct Manager_1423e3180
{
    virtual void unk00();             
    virtual void unk08();             
    virtual void unk10();             
    virtual void unk18();             
    virtual void unk20();             
    virtual void unk28();             
    virtual void unk30();             
    virtual void unk38();             
    virtual void unk40();             
    virtual void unk48();             
    virtual void unk50();             
    virtual void unk58();             
    virtual void unk60(StackElemDesc_1423e3180* data); 
};

extern Manager_1423e3180* DAT_146577eb0;

void FUN_14226e9b0(ParagraphFormat_1423e3180* paragraph);
void FUN_14226ea00(TextFormat_1423e3180* text);

void FUN_1423e3180(Object_1423e3180* array)
{
    uint64_t count = array->count;
    StackElemDesc_1423e3180* element = (&array->data)[0] + count - 1;

    if (count != 0)
    {
        do
        {
            FUN_14226e9b0(&element->paragraphFormat);
            FUN_14226ea00(&element->textFormat);
            --element;
            --count;
        } while (count != 0);
    }

    DAT_146577eb0->unk60(array->data);
}
}   // namespace f4m_1423e3180

// @f4 0x1423e3220
namespace f4m_1423e3220 {
// src: reasoned name
struct First {
    char unknown000[1];
};

struct Second {
    char unknown000[1];
};

// An object with members at +0x20 and +0x70.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    First first;
    char unknown021[0x4f];
    Second second;

    void FUN_1423e3220();
};

void FUN_14226e9b0(Second* second);
void FUN_14226ea00(First* first);

// Tears the members down, last first.
void Owner::FUN_1423e3220()
{
    FUN_14226e9b0(&second);
    FUN_14226ea00(&first);
}
}   // namespace f4m_1423e3220

// @f4 0x1423e3240
namespace f4m_1423e3240 {
// Scaleform string data: refcount at +8 (the holder's pointer carries 2 flag bits).
struct StringData1423e3240 {
    char pad00[8];
    int32_t refCount;  // 08
};

// The allocator; slot 12 frees a block.
struct Allocator1423e3240 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* block);
};
extern Allocator1423e3240* DAT_146577eb0;

inline void ReleaseString1423e3240(uintptr_t tagged)
{
    StringData1423e3240* data = reinterpret_cast<StringData1423e3240*>(tagged & ~static_cast<uintptr_t>(3));
    if (_InterlockedDecrement(reinterpret_cast<long*>(&data->refCount)) == 0)
    {
        DAT_146577eb0->Free(data);
    }
}

struct RefCounted1423e3240 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release();
};

struct Object1423e3240 {
    char pad00[0x10];
    RefCounted1423e3240* object;  // 10
    char pad18[0x38];
    uintptr_t name;               // 50
    uintptr_t path;               // 58

    void FUN_1423e3240();
};
// Base class destructor.
void FUN_14210eae0(Object1423e3240* object);

// Destructor: release both strings and the held object, then destroy the base.
void Object1423e3240::FUN_1423e3240()
{
    ReleaseString1423e3240(path);
    ReleaseString1423e3240(name);
    if (object != NULL)
    {
        object->Release();
    }
    FUN_14210eae0(this);
}
}   // namespace f4m_1423e3240

// @f4 0x1423e32d0
namespace f4m_1423e32d0 {
extern "C" void FUN_1423e3650(void* self);

struct Cls_1423e32d0 {
    uint8_t* unk00;
    uint8_t* unk08;
    uint8_t* unk10;
    uint32_t unk18;
    uint8_t unk1c;
};

extern "C" void FUN_1423e32d0(Cls_1423e32d0* self)
{
    uint8_t* rdx = self->unk08;
    self->unk00 = rdx;
    if (self->unk1c != 0) {
        if (*reinterpret_cast<uint16_t*>(rdx) == 0x26) {
            FUN_1423e3650(self);
            return;
        }
    }
    if (rdx < self->unk10) {
        self->unk18 = *reinterpret_cast<uint16_t*>(rdx);
        self->unk08 = rdx + 2;
    }
}
}   // namespace f4m_1423e32d0

// @f4 0x1423e3300
namespace f4m_1423e3300 {
// A counted handle: the count drops while it is positive.
struct Counter_1423e3300
{
    Counter_1423e3300* FUN_1423e3300();

    void*   owner; // 0x00
    int64_t count; // 0x08
};

// Decrements the count when the counter has an owner and the count is not negative.
Counter_1423e3300* Counter_1423e3300::FUN_1423e3300()
{
    if (owner && count >= 0)
    {
        --count;
    }
    return this;
}
}   // namespace f4m_1423e3300

// @f4 0x1423e3320
namespace f4m_1423e3320 {
extern "C" void FUN_14226e9b0(void* self);
extern "C" void FUN_14226ea00(void* self);
extern "C" void FUN_140003110(void* ptr);

struct Cls_1423e3320 {
    uint8_t unk00[0x20];
    uint8_t unk20[0x50];
    uint8_t unk70[0x8];
};

extern "C" Cls_1423e3320* FUN_1423e3320(Cls_1423e3320* self, uint32_t flags)
{
    FUN_14226e9b0(reinterpret_cast<uint8_t*>(self) + 0x70);
    FUN_14226ea00(reinterpret_cast<uint8_t*>(self) + 0x20);
    if (flags & 1) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_1423e3320

// @f4 0x1423e3360
namespace f4m_1423e3360 {
namespace Scaleform
{
    // Only the slot this unit calls is named; Free is the thirteenth virtual function.
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void unk08();
        virtual void unk10();
        virtual void unk18();
        virtual void unk20();
        virtual void unk28();
        virtual void unk30();
        virtual void unk38();
        virtual void unk40();
        virtual void unk48();
        virtual void unk50();
        virtual void unk58();
        virtual void Free(void* ptr);  // 60
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
    struct AtomicOpsRaw_4ByteImpl
    {
        typedef unsigned int T;
        typedef volatile long* InterlockTPtr;

        static T ExchangeAdd_NoSync(volatile T* p, T val) { return (T)_InterlockedExchangeAdd((InterlockTPtr)p, (long)val); }
    };

    template <class C>
    class AtomicOps
    {
        typedef AtomicOpsRaw_4ByteImpl Ops;
        typedef Ops::T T;
        typedef volatile T* PT;
        union C2T_union
        {
            C c;
            T t;
        };

    public:
        static C ExchangeAdd_NoSync(volatile C* p, C val)
        {
            C2T_union u;
            u.c = val;
            u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t);
            return u.c;
        }
    };
}

namespace Scaleform
{
    class Memory
    {
    public:
        static void Free(void* p) { DAT_146577eb0->Free(p); }
    };
}

namespace Scaleform
{
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        int RefCount;  // 08
    };

    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    };

    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        virtual void AddRef();
        virtual void Release();
    };

    template <class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* pObject;
    };

    class String
    {
    public:
        struct DataDesc
        {
            size_t Size;              // 00
            volatile int RefCount;    // 08
            char Data[1];             // 0C

            void Release()
            {
                if ((AtomicOps<int>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                    Memory::Free(this);
            }
        };

        ~String() { GetData()->Release(); }

        typedef union
        {
            DataDesc* pData;
            size_t HeapTypeBits;
        } DataDescUnion;

        DataDesc* GetData() const
        {
            DataDescUnion u;
            u.pData = pData;
            u.HeapTypeBits = (u.HeapTypeBits & ~(size_t)3);
            return u.pData;
        }

        union
        {
            DataDesc* pData;
            size_t HeapTypeBits;
        };
    };

    class StringLH : public String
    {
    };

    namespace Render
    {
        class Image : public RefCountVImpl
        {
        };

        namespace Text
        {
            class ImageDesc : public RefCountNTSImpl
            {
            public:
                Ptr<Image> pImage;  // 10
                char unk18[0x38];   // 18: the rest of the base's fields, not needed here
            };

            struct HTMLImageTagDesc : public ImageDesc
            {
                StringLH Url;             // 50
                StringLH Id;              // 58
                int VSpace;               // 60
                int HSpace;               // 64
                unsigned int ParaId;      // 68
                unsigned char Alignment;  // 6C

                void operator delete(void* p) { Memory::Free(p); }
                void* FUN_1423e3360(unsigned int flags);
            };

            // Q14: the compiler-generated scalar deleting destructor, written by hand.
            // src: PC_PDB_2019 0x1423e3360
            void* HTMLImageTagDesc::FUN_1423e3360(unsigned int flags)
            {
                Id.~StringLH();
                Url.~StringLH();
                pImage.~Ptr<Image>();
                this->RefCountNTSImplCore::~RefCountNTSImplCore();
                if (flags & 1)
                    operator delete(this);
                return this;
            }
        }
    }
}
}   // namespace f4m_1423e3360

// @f4 0x1423e33f0
namespace f4m_1423e33f0 {
struct BufferHeap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void* unknown050(uint64_t size, uint32_t flags);
    virtual void* unknown058(void* oldPointer, uint64_t size);
};

struct Buffer
{
    BufferHeap* heap;
    uint8_t unknown008[0x28];
    uint16_t* data;
    uint64_t capacity;
    uint64_t count;
};

extern BufferHeap* DAT_146577eb0;

void FUN_1423e33f0(Buffer* buffer, uint32_t value)
{
    uint64_t capacity = buffer->capacity;
    if (buffer->count + 6 > capacity)
    {
        uint16_t* data = buffer->data;
        uint64_t newCapacity = capacity + 6;
        buffer->capacity = newCapacity;
        if (!data)
            buffer->data = static_cast<uint16_t*>(buffer->heap->unknown050(newCapacity * 2, 0));
        else
            buffer->data = static_cast<uint16_t*>(DAT_146577eb0->unknown058(data, newCapacity * 2));
    }
    buffer->data[buffer->count] = value;
    buffer->count++;
}
}   // namespace f4m_1423e33f0

// @f4 0x1423e3470
namespace f4m_1423e3470 {
void FUN_142278750(unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64, unsigned __int64);

void FUN_1423e3470(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	FUN_142278750(auiArg0, auiArg1, auiArg2, 1, auiArg3, auiArg4);
}
}   // namespace f4m_1423e3470

// @f4 0x1423e34a0
namespace f4m_1423e34a0 {
void FUN_142278aa0(unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64, unsigned __int64);

void FUN_1423e34a0(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	FUN_142278aa0(auiArg0, auiArg1, auiArg2, 1, auiArg3, auiArg4);
}
}   // namespace f4m_1423e34a0

// @f4 0x1423e34d0
namespace f4m_1423e34d0 {
// src: PC_PDB_2019 0x1423e34d0
// Scaleform::Render::Text::SGMLParser<wchar_t>::AppendToBuf

namespace Scaleform { namespace Render { namespace Text {

class MemoryHeap
{
public:
    virtual void* Slot00();
    virtual void* Slot08();
    virtual void* Slot10();
    virtual void* Slot18();
    virtual void* Slot20();
    virtual void* Slot28();
    virtual void* Slot30();
    virtual void* Slot38();
    virtual void* Slot40();
    virtual void* Slot48();
    virtual void* Alloc(size_t size, size_t align);
    virtual void* Realloc(void* ptr, size_t size);
};

extern MemoryHeap* DAT_146577eb0;

template <class CharType>
class SGMLParser;

template <>
class SGMLParser<wchar_t>
{
public:
    void AppendToBuf(const wchar_t* pstr, uint64_t sz);

private:
    MemoryHeap* pHeap;      // 0x00
    uint64_t    field08;    // 0x08
    uint64_t    field10;    // 0x10
    uint64_t    field18;    // 0x18
    uint64_t    field20;    // 0x20
    uint64_t    field28;    // 0x28
    wchar_t*    pBuf;       // 0x30
    uint64_t    bufSize;    // 0x38
    uint64_t    bufLen;     // 0x40
};

void SGMLParser<wchar_t>::AppendToBuf(const wchar_t* pstr, uint64_t sz)
{
    if (bufLen + sz > bufSize)
    {
        bufSize += sz;
        if (!pBuf)
            pBuf = static_cast<wchar_t*>(pHeap->Alloc(bufSize * sizeof(wchar_t), 0));
        else
            pBuf = static_cast<wchar_t*>(DAT_146577eb0->Realloc(pBuf, bufSize * sizeof(wchar_t)));
    }
    memcpy(pBuf + bufLen, pstr, sz * sizeof(wchar_t));
    bufLen += sz;
}

}}}
}   // namespace f4m_1423e34d0

// @f4 0x1423e3560
namespace f4m_1423e3560 {
// Compares a counted wide string against a narrow string and returns the comparison the other way
// round: the wide string is the one that carries the length, and the narrow string is read as plain
// bytes, so only the wide string bounds the comparison.

// A run of 16-bit characters with its length kept next to it.
struct WideText
{
    uint16_t* text;                   // 0x00  the characters
    uint64_t length;                  // 0x08  how many characters to compare
};

// A run of 8-bit characters.  Only its first field is read here.
struct NarrowText
{
    char* text;                       // 0x00  the characters
};

// Compares `length` characters of `wide` against the bytes of `narrow`, and answers how `wide`
// stands relative to `narrow`.
int FUN_1423e5860(const uint16_t* wide, const char* narrow, uint64_t length);

int FUN_1423e3560(const NarrowText* narrow, const WideText* wide)
{
    return -FUN_1423e5860(wide->text, narrow->text, wide->length);
}
}   // namespace f4m_1423e3560

// @f4 0x1423e3650
namespace f4m_1423e3650 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_SGMLParser.h, SGMLCharIter<Char>::DecodeEscapedChar / StrCompare
// src: PC_PDB_2019 0x1423e3650
extern "C" int isdigit(int c);
extern "C" int isxdigit(int c);

namespace Scaleform {

typedef uint32_t UInt32;
typedef size_t UPInt;
typedef ptrdiff_t SPInt;

int SFtowlower(wchar_t c);

namespace Render { namespace Text {

typedef wchar_t Char;
class SGMLCharIter
{
public:
    const Char* pCurChar;
    const Char* pNextChar;
    const Char* pEnd;
    UInt32      CurChar;
    bool        DoContentParsing;

    UInt32 FUN_1423e3650();

    static bool IsDigit(UInt32 c) { return (isdigit((int)c) != 0); }
    static bool IsXDigit(UInt32 c) { return (isxdigit((int)c) != 0); }
    static UInt32 ToLower(UInt32 c) { return SFtowlower((wchar_t)c); }
    static int StrCompare(const Char* wstr, const char* str, UPInt len)
    {
        if (len)
        {
            int f, l;
            SPInt slen = (SPInt)len;
            const char* s = str;
            do {
                f = (int)ToLower((UInt32)(*(wstr++)));
                l = (int)ToLower((UInt32)(*(str++)));
            } while (--len && f && (f == l) && *str != 0);

            if (f == l && (len != 0 || *str != 0))
            {
                f = (int)slen;
                l = (int)strlen(s);
                return f - l;
            }
            return f - l;
        }
        else
            return 0;
    }
};

UInt32 SGMLCharIter::FUN_1423e3650()
{
    if (pCurChar < pEnd)
    {
        pNextChar = pCurChar;
        if (*pNextChar == '&')
        {
            CurChar = *pNextChar;
            ++pNextChar;
            do
            {
                if (pNextChar + 5 <= pEnd)
                {
                    if (StrCompare(pNextChar, "quot;", 5) == 0)
                    {
                        CurChar = '\"';
                        pNextChar += 5;
                        break;
                    }
                    else if (StrCompare(pNextChar, "apos;", 5) == 0)
                    {
                        CurChar = '\'';
                        pNextChar += 5;
                        break;
                    }
                    else if (StrCompare(pNextChar, "nbsp;", 5) == 0)
                    {
                        CurChar = 160;
                        pNextChar += 5;
                        break;
                    }
                }
                if (pNextChar + 4 <= pEnd)
                {
                    if (StrCompare(pNextChar, "amp;", 4) == 0)
                    {
                        CurChar = '&';
                        pNextChar += 4;
                        break;
                    }
                }
                if (pNextChar + 3 <= pEnd)
                {
                    if (StrCompare(pNextChar, "lt;", 3) == 0)
                    {
                        CurChar = '<';
                        pNextChar += 3;
                        break;
                    }
                    if (StrCompare(pNextChar, "gt;", 3) == 0)
                    {
                        CurChar = '>';
                        pNextChar += 3;
                        break;
                    }
                }
                if (pNextChar + 2 <= pEnd)
                {
                    if (*pNextChar == '#')
                    {
                        const Char* psavedNext = pNextChar;
                        ++pNextChar;
                        UInt32 code = 0;
                        if (ToLower(*pNextChar == 'x'))
                        {
                            ++pNextChar;
                            while (pNextChar < pEnd && *pNextChar != ';')
                            {
                                if (!IsXDigit(*pNextChar))
                                {
                                    code = ~0u;
                                    break;
                                }
                                code <<= 4;
                                Char c = (Char)ToLower(*pNextChar);
                                if (c >= '0' && c <= '9')
                                    code |= ((c - '0') & 0xF);
                                else if (c >= 'a' && c <= 'f')
                                    code |= (((c - 'a') & 0xF) + 10);
                                ++pNextChar;
                            }
                            if (code != ~0u && *pNextChar == ';')
                                ++pNextChar;
                        }
                        else if (IsDigit(*pNextChar))
                        {
                            while (pNextChar < pEnd && *pNextChar != ';')
                            {
                                if (!IsDigit(*pNextChar))
                                {
                                    code = ~0u;
                                    break;
                                }
                                code *= 10;
                                code += (*pNextChar - '0');
                                ++pNextChar;
                            }
                            if (code != ~0u && *pNextChar == ';')
                                ++pNextChar;
                        }
                        else
                        {
                            code = ~0u;
                        }
                        if (code != ~0u)
                            CurChar = code;
                        else
                            pNextChar = psavedNext;
                    }
                    break;
                }
            } while (0);
        }
        return CurChar;
    }
    return 0;
}


}}}
}   // namespace f4m_1423e3650

// @f4 0x1423e3a80
namespace f4m_1423e3a80 {
// src: reasoned name
struct First {
    char unknown000[1];
};

struct Second {
    char unknown000[1];
};

// An object with members at +0x20 and +0x70.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    First first;
    char unknown021[0x4f];
    Second second;

    void FUN_1423e3a80();
};

void FUN_14226e9b0(Second* second);
void FUN_14226ea00(First* first);

// Tears the members down, last first.
void Owner::FUN_1423e3a80()
{
    FUN_14226e9b0(&second);
    FUN_14226ea00(&first);
}
}   // namespace f4m_1423e3a80

// @f4 0x1423e3b00
namespace f4m_1423e3b00 {
void FUN_14226e9b0(void* member);
void FUN_14226ea00(void* member);

struct PairedEntry {
    char header[0x20];
    char first[0x50];
    char second[0x28];
    ~PairedEntry()
    {
        FUN_14226e9b0(second);
        FUN_14226ea00(first);
    }
};

// src: reasoned name (destroys an array of entries from the last to the first)
void DestroyPairedEntries(PairedEntry* entries, size_t count)
{
    for (size_t i = count; i > 0; --i)
        entries[i - 1].~PairedEntry();
}
}   // namespace f4m_1423e3b00

// @f4 0x1423e3bb0
namespace f4m_1423e3bb0 {
// Advancing the SGML parser to its next item: what is left of the current item (element name, attributes, content,
// end tag) is skipped, then the next '<' tag, end tag, empty-element end or text run is classified.

namespace Scaleform {

typedef unsigned short UInt16;
typedef unsigned int UInt32;
typedef unsigned __int64 UPInt;

struct AllocInfo;

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
};

extern MemoryHeap* DAT_146577eb0;

extern const UInt16 DAT_142eb4d00[];

inline int UnicodeCharIs(const UInt16* table, wchar_t charCode)
{
    unsigned offset = table[charCode >> 8];
    if (offset == 0)
        return 0;
    if (offset == 1)
        return 1;
    return (table[offset + ((charCode >> 4) & 15)] & (1 << (charCode & 15))) != 0;
}

extern const UInt16 DAT_142eb5e00[];

inline int SFiswspace(wchar_t charCode)
{
    return UnicodeCharIs(DAT_142eb5e00, charCode);
}

inline int SFiswalnum(wchar_t charCode)
{
    return UnicodeCharIs(DAT_142eb4d00, charCode);
}

namespace Render { namespace Text {

template <class Char>
class SGMLCharIter
{
public:
    bool IsFinished() const { return pCurChar >= pEnd; }
    bool IsEscapedChar() const { return HandleEscapes && *pCurChar == '&'; }
    const Char* GetCurCharPtr() const { return pCurChar; }
    UPInt GetCurCharLen() const { return unsigned(pNextChar - pCurChar); }
    UInt32 GetChar() const { return CurChar; }

    void operator++()
    {
        pCurChar = pNextChar;
        if (HandleEscapes && *pCurChar == '&')
            DecodeEscapedChar();
        else if (pCurChar < pEnd)
        {
            CurChar = *pCurChar;
            pNextChar = pCurChar + 1;
        }
    }

private:
    unsigned long DecodeEscapedChar();

public:
    const Char* pCurChar;
    const Char* pNextChar;
    const Char* pEnd;
    UInt32 CurChar;
    bool HandleEscapes;
};

template <class Char>
class SGMLParser
{
public:
    enum ParserState
    {
        SGMLPS_NONE,
        SGMLPS_ERROR,
        SGMLPS_START_ELEMENT,
        SGMLPS_CONTENT,
        SGMLPS_END_ELEMENT,
        SGMLPS_EMPTY_ELEMENT,
        SGMLPS_EMPTY_ELEMENT_FINISHED,
        SGMLPS_ATTRIBUTE = 7,
        SGMLPS_VALUE = 8,
        SGMLPS_END_OF_ELEMENT = 9,
        SGMLPS_FINISHED = 0x8000
    };

    void AppendToBuf(const Char* str, UPInt len);

    void AppendCharToBuf(Char c)
    {
        if (BufPos + 6 > BufSize)
        {
            BufSize += 6;
            if (!pBuffer)
                pBuffer = (Char*)pHeap->Alloc(BufSize * sizeof(Char));
            else
                pBuffer = (Char*)DAT_146577eb0->Realloc(pBuffer, BufSize * sizeof(Char));
        }
        pBuffer[BufPos++] = c;
    }

    int GetNext();

protected:
    void SkipComment();
    void ParseName(const Char** name, UPInt* nameSz);
    void SkipSpaces();
    void SkipAttribute();
    void SkipName();

public:
    MemoryHeap* pHeap;
    ParserState State;
    SGMLCharIter<Char> SGMLStrIter;
    Char* pBuffer;
    UPInt BufSize;
    UPInt BufPos;
};

template <class Char>
int SGMLParser<Char>::GetNext()
{
    if (State == SGMLPS_ERROR)
        return SGMLPS_ERROR;

    if (!(State & SGMLPS_FINISHED))
    {
        switch (State)
        {
        case SGMLPS_START_ELEMENT:
            SkipName();
        case SGMLPS_ATTRIBUTE:
        case SGMLPS_VALUE:
            while (State == SGMLPS_ATTRIBUTE || State == SGMLPS_VALUE)
                SkipAttribute();
        case SGMLPS_END_OF_ELEMENT:
            if (SGMLStrIter.GetChar() == '>')
            {
                ++SGMLStrIter;
                State = (ParserState)(SGMLPS_START_ELEMENT | SGMLPS_FINISHED);
            }
            break;
        case SGMLPS_CONTENT:
            while (!SGMLStrIter.IsFinished() && SGMLStrIter.GetChar() != '<')
                ++SGMLStrIter;
            State = (ParserState)(SGMLPS_CONTENT | SGMLPS_FINISHED);
            break;
        case SGMLPS_END_ELEMENT:
            while (!SGMLStrIter.IsFinished() && SGMLStrIter.GetChar() != '>')
                ++SGMLStrIter;
            if (SGMLStrIter.GetChar() == '>')
            {
                ++SGMLStrIter;
                State = (ParserState)(SGMLPS_END_ELEMENT | SGMLPS_FINISHED);
            }
            else
                State = SGMLPS_ERROR;
            break;
        default:
            break;
        }
    }
    if (State == SGMLPS_ERROR)
        return SGMLPS_ERROR;

    int newState = SGMLPS_NONE;
    while (!SGMLStrIter.IsFinished())
    {
        if (newState != SGMLPS_NONE)
            break;
        switch (SGMLStrIter.GetChar())
        {
        case 0:
            newState = SGMLPS_ERROR;
            break;
        case '<':
            ++SGMLStrIter;
            if (SGMLStrIter.GetChar() == '!')
                SkipComment();
            else if (SGMLStrIter.GetChar() == '/')
            {
                ++SGMLStrIter;
                newState = SGMLPS_END_ELEMENT;
            }
            else
                newState = SGMLPS_START_ELEMENT;
            break;
        case '/':
            if (State == SGMLPS_END_OF_ELEMENT || State == SGMLPS_EMPTY_ELEMENT_FINISHED)
            {
                ++SGMLStrIter;
                if (SGMLStrIter.GetChar() == '>')
                {
                    ++SGMLStrIter;
                    newState = SGMLPS_EMPTY_ELEMENT | SGMLPS_FINISHED;
                }
                else
                    newState = SGMLPS_ERROR;
            }
            else
                newState = SGMLPS_CONTENT;
            break;
        default:
            newState = SGMLPS_CONTENT;
            break;
        }
    }
    if (newState == SGMLPS_NONE)
        State = SGMLPS_FINISHED;
    else
        State = (ParserState)newState;
    return State;
}

// src: PC_PDB_2019 0x1423e3bb0
template int SGMLParser<wchar_t>::GetNext();

}}
}
}   // namespace f4m_1423e3bb0

// @f4 0x1423e3eb0
namespace f4m_1423e3eb0 {
// Moving to the next attribute of an element: an unread value is skipped, then names are read until one is
// followed by '=' (its value comes next); running off the end is an error.

namespace Scaleform {

typedef unsigned short UInt16;
typedef unsigned int UInt32;
typedef unsigned __int64 UPInt;

struct AllocInfo;

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
};

extern MemoryHeap* DAT_146577eb0;

extern const UInt16 DAT_142eb4d00[];

inline int UnicodeCharIs(const UInt16* table, wchar_t charCode)
{
    unsigned offset = table[charCode >> 8];
    if (offset == 0)
        return 0;
    if (offset == 1)
        return 1;
    return (table[offset + ((charCode >> 4) & 15)] & (1 << (charCode & 15))) != 0;
}

extern const UInt16 DAT_142eb5e00[];

inline int SFiswspace(wchar_t charCode)
{
    return UnicodeCharIs(DAT_142eb5e00, charCode);
}

inline int SFiswalnum(wchar_t charCode)
{
    return UnicodeCharIs(DAT_142eb4d00, charCode);
}

namespace Render { namespace Text {

template <class Char>
class SGMLCharIter
{
public:
    bool IsFinished() const { return pCurChar >= pEnd; }
    bool IsEscapedChar() const { return HandleEscapes && *pCurChar == '&'; }
    const Char* GetCurCharPtr() const { return pCurChar; }
    UPInt GetCurCharLen() const { return unsigned(pNextChar - pCurChar); }
    UInt32 GetChar() const { return CurChar; }

    void operator++()
    {
        pCurChar = pNextChar;
        if (HandleEscapes && *pCurChar == '&')
            DecodeEscapedChar();
        else if (pCurChar < pEnd)
        {
            CurChar = *pCurChar;
            pNextChar = pCurChar + 1;
        }
    }

private:
    unsigned long DecodeEscapedChar();

public:
    const Char* pCurChar;
    const Char* pNextChar;
    const Char* pEnd;
    UInt32 CurChar;
    bool HandleEscapes;
};

template <class Char>
class SGMLParser
{
public:
    enum ParserState
    {
        SGMLPS_START,
        SGMLPS_ERROR,
        SGMLPS_START_ELEMENT,
        SGMLPS_EMPTY_ELEMENT_FINISHED = 6,
        SGMLPS_ATTRIBUTE = 7,
        SGMLPS_VALUE = 8,
        SGMLPS_END_OF_ELEMENT = 9,
        SGMLPS_FINISHED = 0x8000
    };

    void AppendToBuf(const Char* str, UPInt len);

    void AppendCharToBuf(Char c)
    {
        if (BufPos + 6 > BufSize)
        {
            BufSize += 6;
            if (!pBuffer)
                pBuffer = (Char*)pHeap->Alloc(BufSize * sizeof(Char));
            else
                pBuffer = (Char*)DAT_146577eb0->Realloc(pBuffer, BufSize * sizeof(Char));
        }
        pBuffer[BufPos++] = c;
    }

    bool GetNextAttribute(const Char** name, UPInt* nameSz);
    bool ParseStartElement(const Char** name, UPInt* nameSz);

protected:
    void ParseName(const Char** name, UPInt* nameSz);
    void SkipSpaces();
    void SkipAttribute();
    void SkipName();

public:
    MemoryHeap* pHeap;
    ParserState State;
    SGMLCharIter<Char> SGMLStrIter;
    Char* pBuffer;
    UPInt BufSize;
    UPInt BufPos;
};

template <class Char>
void SGMLParser<Char>::SkipSpaces()
{
    while (!SGMLStrIter.IsFinished() && SFiswspace((wchar_t)SGMLStrIter.GetChar()))
        ++SGMLStrIter;
}

template <class Char>
bool SGMLParser<Char>::GetNextAttribute(const Char** name, UPInt* nameSz)
{
    if (State == SGMLPS_ERROR)
        return false;
    if (State == SGMLPS_VALUE)
        SkipAttribute();
    bool rv = false;
    while (State == SGMLPS_ATTRIBUTE && !SGMLStrIter.IsFinished())
    {
        ParseName(name, nameSz);
        SkipSpaces();
        if (!SGMLStrIter.IsFinished())
        {
            if (SGMLStrIter.GetChar() == '=')
            {
                ++SGMLStrIter;
                SkipSpaces();
                State = SGMLPS_VALUE;
                rv = true;
            }
            else
                SkipAttribute();
        }
    }
    if (SGMLStrIter.IsFinished())
        State = SGMLPS_ERROR;
    return rv;
}

// src: PC_PDB_2019 0x1423e3eb0
template bool SGMLParser<wchar_t>::GetNextAttribute(const wchar_t** name, UPInt* nameSz);

}}
}
}   // namespace f4m_1423e3eb0
