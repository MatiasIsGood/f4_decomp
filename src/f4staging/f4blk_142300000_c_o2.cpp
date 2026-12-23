// src/f4staging/f4blk_142300000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include <new>

// @f4 0x14230c040
namespace f4m_14230c040 {
// Returns zero.
int FUN_14230c040() { return 0; }
}   // namespace f4m_14230c040

// @f4 0x14230c050
namespace f4m_14230c050 {
// FUN_14230c050: getter at offset 0x40 (src: reasoned from mov rax,[rcx+0x40]; ret).
struct Self14230c050 {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long value;
};

long long FUN_14230c050(Self14230c050* self)
{
    return self->value;
}
}   // namespace f4m_14230c050

// @f4 0x14230c060
namespace f4m_14230c060 {
// FUN_14230c060: getter at offset 0x40 (src: reasoned from mov rax,[rcx+0x40]; ret).
struct Self14230c060 {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long value;
};

long long FUN_14230c060(Self14230c060* self)
{
    return self->value;
}
}   // namespace f4m_14230c060

// @f4 0x14230c070
namespace f4m_14230c070 {
float FUN_14230c070()
{
    return 0.0f;
}
}   // namespace f4m_14230c070

// @f4 0x14230c080
namespace f4m_14230c080 {
extern double DAT_142d20de8;
extern double DAT_142eea1b0;

struct Target
{
    uint8_t unknown000[0x40];
    struct Value* value;
};

struct Value
{
    uint8_t unknown000[0x10];
    int unknown010;
};

float FUN_14230c080(Target* object)
{
    Value* value = object->value;
    if (value != nullptr)
    {
        double converted = (double)value->unknown010;
        converted = converted * DAT_142d20de8;
        converted = converted / DAT_142eea1b0;
        return (float)converted;
    }
    return 0.0f;
}
}   // namespace f4m_14230c080

// @f4 0x14230c0b0
namespace f4m_14230c0b0 {
// FUN_14230c0b0: calls virtual function 13 of the object held at +0x38.
// src: reasoned (name unknown)
class Inner_14230c0b0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();  // 68
};

struct Object_14230c0b0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    Inner_14230c0b0* inner;  // 38

    void FUN_14230c0b0();
};

void Object_14230c0b0::FUN_14230c0b0()
{
    inner->Unk0D();
}
}   // namespace f4m_14230c0b0

// @f4 0x14230c0c0
namespace f4m_14230c0c0 {
extern float DAT_142f00ce0;

struct Object
{
    uint8_t unknown000[0x10];
    int32_t value010;
};

float FUN_14230c0c0(const Object* object)
{
    return DAT_142f00ce0 / (float)object->value010;
}
}   // namespace f4m_14230c0c0

// @f4 0x14230c0e0
namespace f4m_14230c0e0 {
struct ObjectWithWords {
  void *unk00;
  uint32_t unk08;
  int16_t value0c;
  uint16_t unk0e;
  int16_t value10;
};

int FUN_14230c0e0(const ObjectWithWords *object) {
  return object->value10 - object->value0c;
}
}   // namespace f4m_14230c0e0

// @f4 0x14230c0f0
namespace f4m_14230c0f0 {
struct F4Struct
{
    uint8_t unknown000[0xc];
    int16_t unknown00c;
    uint8_t unknown00e[2];
    int16_t unknown010;
};

int32_t FUN_14230c0f0(const F4Struct* object)
{
    return object->unknown010 - object->unknown00c;
}
}   // namespace f4m_14230c0f0

// @f4 0x14230c100
namespace f4m_14230c100 {
class FUN_14230c100_Object
{
public:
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
    virtual void unknown050();
    virtual void* unknown058();
};

bool FUN_14230c100(FUN_14230c100_Object* object)
{
    return object->unknown058() != nullptr;
}
}   // namespace f4m_14230c100

// @f4 0x14230c120
namespace f4m_14230c120 {
// Always true (a trivial override).
bool FUN_14230c120()
{
    return true;
}
}   // namespace f4m_14230c120

// @f4 0x14230c130
namespace f4m_14230c130 {
namespace Scaleform
{
namespace GFx
{

struct CodeTableData
{
    size_t EntryCount;
};

struct CodeTableHash
{
    CodeTableData* pTable;

    size_t GetSize() const
    {
        return pTable == 0 ? 0 : pTable->EntryCount;
    }
};

class FontData
{
public:
    virtual ~FontData();
    virtual bool HasVectorOrRasterGlyphs() const;

    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint64_t f30;
    uint64_t f38;
    uint64_t f40;
    uint64_t f48;
    uint64_t f50;
    uint64_t f58;
    CodeTableHash CodeTable;
};

bool FontData::HasVectorOrRasterGlyphs() const
{
    return CodeTable.GetSize() != 0;
}

}
}
}   // namespace f4m_14230c130

// @f4 0x14230c150
namespace f4m_14230c150 {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void a18();
    virtual void target();
};
struct Obj {
    char m_pad[0x38];
    Base* m_obj;
};

void FUN_14230c150(Obj* self) { self->m_obj->target(); }
}   // namespace f4m_14230c150

// @f4 0x14230c160
namespace f4m_14230c160 {
// FUN_14230c160: whether the 32-bit value at +0x68 is not zero.
// src: reasoned (name unknown)
struct Object_14230c160 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint32_t value;  // 68

    bool FUN_14230c160();
};

bool Object_14230c160::FUN_14230c160()
{
    return value != 0;
}
}   // namespace f4m_14230c160

// @f4 0x14230c170
namespace f4m_14230c170 {
// FUN_14230c170: whether the 32-bit value at +0xB8 is not zero.
// src: reasoned (name unknown)
struct Object_14230c170 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint32_t value;  // B8

    bool FUN_14230c170();
};

bool Object_14230c170::FUN_14230c170()
{
    return value != 0;
}
}   // namespace f4m_14230c170

// @f4 0x14230c180
namespace f4m_14230c180 {
// Returns whether the 8-byte value pointed to holds the sentinel -2.
char FUN_14230c180(__int64 *pValue)
{
    return *pValue == -2;
}
}   // namespace f4m_14230c180

// @f4 0x14230c190
namespace f4m_14230c190 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14230c190 {
public:
    int64_t f00;        // +0x00

    bool FUN_14230c190();
};

bool Cls14230c190::FUN_14230c190()
{
    return f00 == -2;
}
}   // namespace f4m_14230c190

// @f4 0x14230c1a0
namespace f4m_14230c1a0 {
struct Inner
{
    uint8_t unknown000[8];
    int64_t unknown008;
};

struct Middle
{
    Inner* inner;
};

struct Outer
{
    Middle* middle;
    int64_t unknown008;
};

bool FUN_14230c1a0(Outer* object)
{
    Middle* middle = object->middle;
    return middle == nullptr ||
           middle->inner == nullptr ||
           object->unknown008 > middle->inner->unknown008;
}
}   // namespace f4m_14230c1a0

// @f4 0x14230c1c0
namespace f4m_14230c1c0 {
struct Inner
{
    uint8_t unknown000[8];
    int64_t unknown008;
};

struct Middle
{
    Inner* inner;
};

struct Outer
{
    Middle* middle;
    int64_t unknown008;
};

bool FUN_14230c1c0(Outer* object)
{
    Middle* middle = object->middle;
    return middle == nullptr ||
           middle->inner == nullptr ||
           object->unknown008 > middle->inner->unknown008;
}
}   // namespace f4m_14230c1c0

// @f4 0x14230c1e0
namespace f4m_14230c1e0 {
// FUN_14230c1e0: whether the 32-bit value at +0x1C is zero.
// src: reasoned (name unknown)
struct Object_14230c1e0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint32_t unk18;  // 18
    uint32_t value;  // 1C

    bool FUN_14230c1e0();
};

bool Object_14230c1e0::FUN_14230c1e0()
{
    return value == 0;
}
}   // namespace f4m_14230c1e0

// @f4 0x14230c1f0
namespace f4m_14230c1f0 {
// FUN_14230c1f0: whether the 32-bit value at +0x1C is zero.
// src: reasoned (name unknown)
struct Object_14230c1f0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint32_t unk18;  // 18
    uint32_t value;  // 1C

    bool FUN_14230c1f0();
};

bool Object_14230c1f0::FUN_14230c1f0()
{
    return value == 0;
}
}   // namespace f4m_14230c1f0

// @f4 0x14230c200
namespace f4m_14230c200 {
// Always false (a trivial override).
bool FUN_14230c200()
{
    return false;
}
}   // namespace f4m_14230c200

// @f4 0x14230c210
namespace f4m_14230c210 {
// FUN_14230c210: calls virtual function 9 of the object held at +0x38.
// src: reasoned (name unknown)
class Inner_14230c210 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();  // 48
};

struct Object_14230c210 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    Inner_14230c210* inner;  // 38

    void FUN_14230c210();
};

void Object_14230c210::FUN_14230c210()
{
    inner->Unk09();
}
}   // namespace f4m_14230c210

// @f4 0x14230c220
namespace f4m_14230c220 {
// Always false (a trivial override).
bool FUN_14230c220()
{
    return false;
}
}   // namespace f4m_14230c220

// @f4 0x14230c230
namespace f4m_14230c230 {
// FUN_14230c230: calls virtual function 8 of the object held at +0x38.
// src: reasoned (name unknown)
class Inner_14230c230 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();  // 40
};

struct Object_14230c230 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    Inner_14230c230* inner;  // 38

    void FUN_14230c230();
};

void Object_14230c230::FUN_14230c230()
{
    inner->Unk08();
}
}   // namespace f4m_14230c230

// @f4 0x14230c240
namespace f4m_14230c240 {
// Always true (a trivial override).
bool FUN_14230c240()
{
    return true;
}
}   // namespace f4m_14230c240

// @f4 0x14230c250
namespace f4m_14230c250 {
// Always true (a trivial override).
bool FUN_14230c250()
{
    return true;
}
}   // namespace f4m_14230c250

// @f4 0x14230c260
namespace f4m_14230c260 {
// Always true (a trivial override).
bool FUN_14230c260()
{
    return true;
}
}   // namespace f4m_14230c260

// @f4 0x14230c270
namespace f4m_14230c270 {
// Always true (a trivial override).
bool FUN_14230c270()
{
    return true;
}
}   // namespace f4m_14230c270

// @f4 0x14230c280
namespace f4m_14230c280 {
// Always true (a trivial override).
bool FUN_14230c280()
{
    return true;
}
}   // namespace f4m_14230c280

// @f4 0x14230c290
namespace f4m_14230c290 {
// FUN_14230c290: whether the 32-bit value at +0x20 is zero.
// src: reasoned (name unknown)
struct Object_14230c290 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t value;  // 20

    bool FUN_14230c290();
};

bool Object_14230c290::FUN_14230c290()
{
    return value == 0;
}
}   // namespace f4m_14230c290

// @f4 0x14230c2a0
namespace f4m_14230c2a0 {
// FUN_14230c2a0: whether the 32-bit value at +0x20 is zero.
// src: reasoned (name unknown)
struct Object_14230c2a0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t value;  // 20

    bool FUN_14230c2a0();
};

bool Object_14230c2a0::FUN_14230c2a0()
{
    return value == 0;
}
}   // namespace f4m_14230c2a0

// @f4 0x14230c2b0
namespace f4m_14230c2b0 {
struct NamedRecord_14230c2b0
{
    char pad00[0x10];
    unsigned __int64 id;          // 0x10
    unsigned __int64 nameTagged;  // 0x18: low two bits are tags, text starts 0xC into the target
    unsigned int kind;            // 0x20
};

struct RecordKey_14230c2b0
{
    void* owner;                         // 0x00
    NamedRecord_14230c2b0* record;       // 0x08
};

// True when the key belongs to the owner and its record has the same name, id and kind.
bool FUN_14230c2b0(void* owner, NamedRecord_14230c2b0* record, RecordKey_14230c2b0* key)
{
    if (owner != key->owner)
        return false;
    NamedRecord_14230c2b0* other = key->record;
    const char* name = (const char*)((record->nameTagged & ~(unsigned __int64)3) + 0xC);
    const char* otherName = (const char*)((other->nameTagged & ~(unsigned __int64)3) + 0xC);
    return strcmp(name, otherName) == 0
        && record->id == other->id
        && record->kind == other->kind;
}
}   // namespace f4m_14230c2b0

// @f4 0x14230c320
namespace f4m_14230c320 {
// src: PC_PDB_2019 0x14230c320
// Scaleform::Render::ShapeDataPacked<ArrayLH_POD<unsigned char,2,ArrayDefaultPolicy> >::LineTo
// (Scaleform/GFx/GFx_FontResource.cpp): scales the end point to integer units and encodes the edge from the
// last point as a horizontal, vertical or general line, then advances the last point.

namespace Scaleform
{
    struct ArrayDefaultPolicy
    {
    };

    template <class T, int SID, class SizePolicy>
    class ArrayLH_POD
    {
    };

    namespace Render
    {
        // src: PC_PDB_2019 (ShapePosInfo, reduced)
        struct ShapePosInfo
        {
            unsigned int Pos;   // 00
            int StartX;         // 04
            int StartY;         // 08
            int LastX;          // 0C
            int LastY;          // 10
        };

        // src: PC_PDB_2019 (PathDataEncoder<Container>); the edge writers are shared with other encoders
        // (identical code folded), so they are called by address
        template <class Container>
        class PathDataEncoder
        {
        public:
            PathDataEncoder(Container* data, float sfactor) : pData(data), Sfactor(sfactor) {}

            unsigned int FUN_142311640(int dx);           // WriteHLine
            unsigned int FUN_142313450(int dy);           // WriteVLine
            unsigned int FUN_142311870(int dx, int dy);   // WriteLine

            Container* pData;   // 00
            float Sfactor;      // 08
        };

        // src: PC_PDB_2019 (ShapeDataInterface, reduced)
        class ShapeDataInterface
        {
        public:
            virtual ~ShapeDataInterface();

            int RefCount;   // 08
        };

        // src: PC_PDB_2019 (ShapeDataPacked<Container>, reduced)
        template <class Container>
        class ShapeDataPacked : public ShapeDataInterface
        {
        public:
            virtual void LineTo(ShapePosInfo* pos, float x, float y);

            Container* pContainer;        // 10
            char Decoder[0x10];           // 18 ShapeDataPackedDecoder<Container>, not used here
            unsigned int StartingPos;     // 28
            float Multiplier;             // 2C
        };

        template <class Container>
        void ShapeDataPacked<Container>::LineTo(ShapePosInfo* pos, float x, float y)
        {
            PathDataEncoder<Container> encoder(pContainer, Multiplier);
            int dx = int(x * Multiplier) - pos->LastX;
            int dy = int(y * Multiplier) - pos->LastY;
            if (dy == 0)
                encoder.FUN_142311640(dx);
            else if (dx == 0)
                encoder.FUN_142313450(dy);
            else
                encoder.FUN_142311870(dx, dy);
            pos->LastX += dx;
            pos->LastY += dy;
        }

        template class ShapeDataPacked<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >;
    }
}
}   // namespace f4m_14230c320

// @f4 0x14230c3a0
namespace f4m_14230c3a0 {
struct Object;
struct Entry;

struct Object
{
    uint8_t unknown000[0x8];
    float unknown008;
};

struct Entry
{
    uint8_t unknown000[0xc];
    int unknown00c;
    int unknown010;
};

uint32_t FUN_142311640(Object*, int);  // ShapeEncoder::WriteHorizontalEdge (src: f4decomp symbol map)
uint32_t FUN_142311870(Object*, int, int);
uint32_t FUN_142313450(Object*, int);  // ShapeEncoder::WriteVerticalEdge (src: f4decomp symbol map)

void FUN_14230c3a0(Object* object, Entry* entry, float amount, float scale)
{
    int value;
    int count;

    count = (int)(object->unknown008 * amount) - entry->unknown00c;
    value = (int)(object->unknown008 * scale) - entry->unknown010;
    if (value == 0)
    {
        FUN_142311640(object, count);
    }
    else if (count == 0)
    {
        FUN_142313450(object, value);
    }
    else
    {
        FUN_142311870(object, count, value);
    }
    entry->unknown00c = entry->unknown00c + count;
    entry->unknown010 = entry->unknown010 + value;
}
}   // namespace f4m_14230c3a0

// @f4 0x14230c440
namespace f4m_14230c440 {
inline void* operator new(size_t, void* p) throw() { return p; }

struct Array_14230c440;
void FUN_1423103f0(Array_14230c440* a, Array_14230c440* b, uint64_t newCap);

struct Array_14230c440 {
    uint32_t* data;
    uint64_t size;
    uint64_t capacity;

    void Resize(const uint64_t& newSize)
    {
        if (newSize < size) {
            if (newSize < (capacity >> 1))
                FUN_1423103f0(this, this, newSize);
        } else if (newSize > capacity) {
            FUN_1423103f0(this, this, newSize + (newSize >> 2));
        }
        size = newSize;
    }

    void FUN_14230c440(const uint32_t* value);
};

void Array_14230c440::FUN_14230c440(const uint32_t* value)
{
    Resize(size + 1);
    new (&data[size - 1]) uint32_t(*value);
}
}   // namespace f4m_14230c440

// @f4 0x14230c4c0
namespace f4m_14230c4c0 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;
    extern "C++" void FUN_142310530(void *self, void const * pheapAddr, unsigned __int64 newCapacity);
    namespace GFx { namespace { struct Range { unsigned short a; unsigned short b; }; } }


    template<class T, int SID>
    struct AllocatorGH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity) { FUN_142310530(this, pheapAddr, newCapacity); }

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x14230c4c0
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<GFx::Range, AllocatorGH<GFx::Range, 2>, ArrayDefaultPolicy>::PushBack(GFx::Range const& val);
}
}   // namespace f4m_14230c4c0

// @f4 0x14230c560
namespace f4m_14230c560 {
// Stand-in for the object that supplies the payload and the scale factor.
struct Placement_14230c560 {
    unsigned char pad00[0x10];
    unsigned long long unk10;   // +0x10: payload qword
    unsigned char pad18[0x14];
    float unk2c;                // +0x2c: scale factor
};

// Stand-in for the block whose two accumulated offsets are updated.
struct OffsetBlock_14230c560 {
    unsigned char pad00[0x0c];
    int unk0c;                  // +0x0c
    int unk10;                  // +0x10
};

// Argument block handed to the sink: a qword payload and a float, 16 bytes wide.
struct Payload_14230c560 {
    unsigned long long unk00;
    float unk08;
};

extern void FUN_142311e90(Payload_14230c560* payload, int d, int r, int e, int b);

void FUN_14230c560(Placement_14230c560* self, OffsetBlock_14230c560* block,
                   float a3, float a4, float a5, float a6)
{
    float f = self->unk2c;
    Payload_14230c560 payload;
    payload.unk00 = self->unk10;
    payload.unk08 = f;

    int e = (int)(f * a5) - block->unk0c;
    int b = (int)(f * a6) - block->unk10;
    int r = (int)(f * a4) - block->unk10;
    int d = (int)(f * a3) - block->unk0c;

    FUN_142311e90(&payload, d, r, e, b);

    block->unk0c += e;
    block->unk10 += b;
}
}   // namespace f4m_14230c560

// @f4 0x14230c5f0
namespace f4m_14230c5f0 {
// Scaleform::Render::ShapeDataPackedEncoder<Scaleform::ArrayLH_POD<unsigned char,2,
// Scaleform::ArrayDefaultPolicy> >::QuadTo  // src: PDB 1.10.155

// Writes packed path records into its data array.  src: PDB 1.10.155
struct PathDataEncoder {
    void* Data;
};

// PathDataEncoder::WriteQuad  // src: PDB 1.10.155
void FUN_142311e90(PathDataEncoder* pEncoder, int x0, int y0, int x1, int y1);

// Scales incoming float coordinates into packed integer units and appends the quads.
// src: PDB 1.10.155
struct ShapeDataPackedEncoder {
    PathDataEncoder Encoder;
    float Multiplier;
};

// Cursor state of the packed path being written.  src: PDB 1.10.155
struct ShapePosInfo {
    unsigned int Pos;
    int StartX;
    int StartY;
    int LastX;
    int LastY;
};

void FUN_14230c5f0(ShapeDataPackedEncoder* pEncoder, ShapePosInfo* pos, float cx, float cy, float ax, float ay)
{
    int endX = (int)(pEncoder->Multiplier * ax) - pos->LastX;
    int endY = (int)(pEncoder->Multiplier * ay) - pos->LastY;

    FUN_142311e90(&pEncoder->Encoder,
                  (int)(pEncoder->Multiplier * cx) - pos->LastX,
                  (int)(pEncoder->Multiplier * cy) - pos->LastY,
                  endX,
                  endY);

    pos->LastX += endX;
    pos->LastY += endY;
}
}   // namespace f4m_14230c5f0
