// src/f4staging/f4blk_142310000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142311010
namespace f4m_142311010 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    uint8_t pad18[0x14];
    float m2c; // +0x2c
};

struct Object2
{
    uint8_t pad0[0x4];
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
};

struct StackObj20
{
    void* m0; // +0x0
    float m8; // +0x8
};

void FUN_1421da790(void*, int);
void FUN_142312fb0(void*, int);
void FUN_142313320(void*, int, int, int);

void FUN_142311010(Object* apArg1, Object2* apArg2, int apArg3, int apArg4, int apArg5, int apArg6, float apArg7, float apArg8)
{
    StackObj20 tmp;
    void* value = apArg1->m10;
    tmp.m8 = apArg1->m2c;
    float value2 = apArg1->m2c;
    tmp.m0 = value;
    FUN_142313320(&tmp, apArg3, apArg3, apArg4);
    FUN_1421da790(&tmp, apArg4);
    FUN_1421da790(&tmp, apArg5);
    FUN_1421da790(&tmp, apArg6);
    apArg2->mc = (int)(value2 * apArg7);
    apArg2->m4 = (int)(value2 * apArg7);
    FUN_142312fb0(&tmp, (int)(value2 * apArg7));
    apArg2->m10 = (int)(value2 * apArg8);
    apArg2->m8 = (int)(value2 * apArg8);
    FUN_142312fb0(&tmp, (int)(value2 * apArg8));
}
}   // namespace f4m_142311010

// @f4 0x1423110c0
namespace f4m_1423110c0 {
struct ViewportRect {
    uint32_t unk00;
    int32_t width;
    int32_t height;
    int32_t scaledWidth;
    int32_t scaledHeight;
};

struct Renderer {
    void FUN_1423110c0(ViewportRect* rect, uint32_t mode, uint32_t a, uint32_t b, uint32_t c, float width, float height);
    void FUN_142313320(uint32_t mode);
    void FUN_1421da790(uint32_t value);
    void FUN_142312fb0(int32_t value);

    uint64_t unk00;
    float scale;
};

// Applies the settings and the scaled size.
void Renderer::FUN_1423110c0(ViewportRect* rect, uint32_t mode, uint32_t a, uint32_t b, uint32_t c, float width, float height) {
    FUN_142313320(mode);
    FUN_1421da790(a);
    FUN_1421da790(b);
    FUN_1421da790(c);
    int32_t scaledWidth = static_cast<int32_t>(width * scale);
    rect->scaledWidth = scaledWidth;
    rect->width = scaledWidth;
    FUN_142312fb0(scaledWidth);
    int32_t scaledHeight = static_cast<int32_t>(height * scale);
    rect->scaledHeight = scaledHeight;
    rect->height = scaledHeight;
    FUN_142312fb0(scaledHeight);
}
}   // namespace f4m_1423110c0

// @f4 0x1423112c0
namespace f4m_1423112c0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);

void FUN_1423112c0(int64_t argument1,int64_t *argument2)
{
  uint64_t value1;
  uint64_t value2;
  int64_t value3;

  value1 = *(uint64_t *)(argument1 + 0x28);
  value2 = 0;
  if (value1 != 0) {
    value3 = 0;
    do {
      ((Callback3V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2), (uint64_t)(value2 & 0xffffffff), (uint64_t)(*(int64_t *)(argument1 + 0x20) + value3));
      value2 = value2 + 1;
      value3 = value3 + 0x40;
    } while (value2 < value1);
  }
  return;
}
}   // namespace f4m_1423112c0

// @f4 0x142311330
namespace f4m_142311330 {
struct Resource;
struct ResourceBinding;
struct TexturesVisitor {
    virtual ~TexturesVisitor() {}
    virtual void Visit(const uint32_t* id, Resource* resource) = 0;
};

struct ResourceHandle {
    uint64_t typeAndPtr;
    uint64_t data;
};

struct ResourceId {
    uint32_t id;
    uint32_t pad;
};

struct HashEntry {
    int64_t         NextInChain;    // +0, -2 marks an empty slot
    uint64_t        HashValue;      // +8
    ResourceId      First;          // +0x10
    ResourceHandle  Second;         // +0x18
};

struct Table {
    uint64_t    EntryCount;
    uint64_t    SizeMask;
    HashEntry   entries[1];         // +0x10, stride 0x28
};

struct Hash;
struct Iterator {
    const Hash* pHash;
    int64_t     Index;
    Iterator() : pHash(0), Index(0) {}
    Iterator(const Hash* h, int64_t i) : pHash(h), Index(i) {}
    bool IsEnd() const;
    bool operator != (const Iterator& it) const { return !(*this == it); }
    bool operator == (const Iterator& it) const;
    void operator ++ ();
};

struct Hash {
    Table* pTable;
    Iterator Begin() const;
    Iterator End() const;
};

inline Iterator Hash::Begin() const
{
    if (pTable == 0)
        return Iterator();
    uint64_t i0 = 0;
    while (i0 <= pTable->SizeMask && pTable->entries[i0].NextInChain == -2)
        ++i0;
    return Iterator(this, (int64_t)i0);
}

inline Iterator Hash::End() const { return Iterator(); }

inline bool Iterator::IsEnd() const
{
    return pHash == 0 || pHash->pTable == 0 || Index > (int64_t)pHash->pTable->SizeMask;
}

inline bool Iterator::operator == (const Iterator& it) const
{
    if (IsEnd() && it.IsEnd()) return true;
    return pHash == it.pHash && Index == it.Index;
}

inline void Iterator::operator ++ ()
{
    if (Index <= (int64_t)pHash->pTable->SizeMask) {
        ++Index;
        while ((uint64_t)Index <= pHash->pTable->SizeMask &&
               pHash->pTable->entries[Index].NextInChain == -2)
            ++Index;
    }
}

struct TextureGlyphData {
    uint8_t reserved[0x38];
    Hash    glyphsTextures;
};

void* FUN_1420ab940(const ResourceHandle* handle, const ResourceBinding* binding);

// src: the executable's symbol map names this TextureGlyphData::VisitTextures.
void FUN_142311330(TextureGlyphData* self, TexturesVisitor* pvisitor, ResourceBinding* pbinding)
{
    Iterator iter;
    iter = self->glyphsTextures.Begin();
    for (; !iter.IsEnd(); ++iter) {
        void* pres = FUN_1420ab940(&iter.pHash->pTable->entries[iter.Index].Second, pbinding);
        uint32_t id = iter.pHash->pTable->entries[iter.Index].First.id;
        pvisitor->Visit(&id, static_cast<Resource*>(pres));
    }
}
}   // namespace f4m_142311330

// @f4 0x1423115d0
namespace f4m_1423115d0 {
struct GrowBuffer_1423115d0
{
    uint8_t* data;                    
    uint64_t count;                   
    uint64_t capacity;                
};

struct BufferOwner_1423115d0
{
    GrowBuffer_1423115d0* buffer;     
};

void FUN_1421d9890(GrowBuffer_1423115d0* buffer, GrowBuffer_1423115d0* owner, uint64_t newCapacity);

int FUN_1423115d0(BufferOwner_1423115d0* owner)
{
    GrowBuffer_1423115d0* buffer = owner->buffer;
    uint64_t newCount = buffer->count;
    ++newCount;

    if (newCount < owner->buffer->count)
    {
        if (newCount < buffer->capacity / 2)
            FUN_1421d9890(buffer, buffer, newCount);
    }
    else
    {
        if (newCount > buffer->capacity)
            FUN_1421d9890(buffer, buffer, newCount + newCount / 4);
    }

    buffer->count = newCount;
    buffer->data[newCount - 1] = 0xf;
    return 1;
}
}   // namespace f4m_1423115d0

// @f4 0x142311640
namespace f4m_142311640 {
struct ByteArray;
void FUN_1421d9890(ByteArray *array, const void *heapOwner, size_t capacity);

struct ByteArray {
  uint8_t *data;
  size_t size;
  size_t capacity;
  __forceinline uint8_t &AppendSlot() {
    const size_t newSize = size + 1;
    if (newSize < size) {
      if (newSize < (capacity >> 1))
        Reserve(newSize);
    } else if (newSize > capacity) {
      Reserve(newSize + (newSize >> 2));
    }

    size = newSize;
    return data[size - 1];
  }
  void Reserve(size_t requested) { FUN_1421d9890(this, this, requested); }
};

struct ShapeEncoder {
  ByteArray *bytes;
  unsigned WriteHorizontalEdge(int delta);
};
// src: tags zero and one select horizontal edges in the shape record decoder.
unsigned ShapeEncoder::WriteHorizontalEdge(int delta) {
  if (delta >= -2048 && delta <= 2047) {
    const uint8_t byte0 =
        static_cast<uint8_t>(static_cast<unsigned>(delta) << 4);
    bytes->AppendSlot() = byte0;
    const uint8_t byte1 = static_cast<uint8_t>(delta >> 4);
    bytes->AppendSlot() = byte1;
    return 2;
  }
  const uint8_t byte0 =
      static_cast<uint8_t>((static_cast<unsigned>(delta) << 4) | 1);
  bytes->AppendSlot() = byte0;
  const uint8_t byte1 = static_cast<uint8_t>(delta >> 4);
  bytes->AppendSlot() = byte1;
  const uint8_t byte2 = static_cast<uint8_t>(delta >> 12);
  bytes->AppendSlot() = byte2;
  const uint8_t byte3 = static_cast<uint8_t>(delta >> 20);
  bytes->AppendSlot() = byte3;
  // The long form appends four bytes and reports three.
  return 3;
}
}   // namespace f4m_142311640

// @f4 0x142311870
namespace f4m_142311870 {
// src: PC_PDB_2019 0x142311870 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, GetCapacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 GetCapacity() const { return Capacity; }

        unsigned __int64 Capacity;
    };

    template <int Id>
    class AllocatorBaseLH
    {
    };

    // src: PDB 1.10.155 (Construct, DestructArray): plain data is copied in and needs no destruction
    template <class T>
    class ConstructorPOD
    {
    public:
        static void Construct(void* place, const T& source) { *static_cast<T*>(place) = source; }
        static void DestructArray(T*, unsigned __int64) {}
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorLH_POD : AllocatorBaseLH<Id>, ConstructorPOD<T>
    {
    };

    // src: PDB 1.10.155 (members, Reserve, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);

        // the new size without constructing the added elements: the caller does that
        void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
        {
            unsigned __int64 previousSize = Size;
            if (newSize < previousSize)
            {
                Allocation::DestructArray(Data + newSize, previousSize - newSize);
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

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, PushBack): the array itself is the address that names its heap
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        void PushBack(const T& value)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            Allocation::Construct(this->Data + this->Size - 1, value);
        }
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, PushBack)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        void PushBack(const T& value) { Data.PushBack(value); }

        ArrayData<T, Allocation, Sizing> Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, Id>, Sizing> >
    {
    };

    namespace Render
    {
        struct PathDataPackerTypes
        {
        };

        template <class Container> class PathDataEncoder;

        // src: PDB 1.10.155 (base, member, WriteLine)
        template <>
        class PathDataEncoder<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> > : public PathDataPackerTypes
        {
        public:
            unsigned int WriteLine(int x, int y);

            ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy>* Data;
        };

        // Appends one straight edge: a 4-bit edge code, then the two coordinates as signed values of the smallest
        // width that holds both (6, 10, 14 or 30 bits each), packed from the low bits up. Returns the number of
        // bytes written.
        unsigned int PathDataEncoder<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >::WriteLine(int x, int y)
        {
            // src: PDB 1.10.155 (enumerators): masks of 2 and 6 bits
            enum
            {
                m2 = 3,
                m6 = 0x3F
            };

            // 6 bits each: edge code 4, two bytes
            if (x >= -32 && x <= 31 && y >= -32 && y <= 31)
            {
                Data->PushBack((unsigned char)((x << 4) | 4));
                Data->PushBack((unsigned char)(((x >> 4) & m2) | (y << 2)));
                return 2;
            }
            // 10 bits each: edge code 5, three bytes
            if (x >= -512 && x <= 511 && y >= -512 && y <= 511)
            {
                Data->PushBack((unsigned char)((x << 4) | 5));
                Data->PushBack((unsigned char)(((x >> 4) & m6) | (y << 6)));
                Data->PushBack((unsigned char)(y >> 2));
                return 3;
            }
            // 14 bits each: edge code 6, four bytes
            if (x >= -8192 && x <= 8191 && y >= -8192 && y <= 8191)
            {
                Data->PushBack((unsigned char)((x << 4) | 6));
                Data->PushBack((unsigned char)(x >> 4));
                Data->PushBack((unsigned char)(((x >> 12) & m2) | (y << 2)));
                Data->PushBack((unsigned char)(y >> 6));
                return 4;
            }

            // 30 bits each: edge code 7, eight bytes
            Data->PushBack((unsigned char)((x << 4) | 7));
            Data->PushBack((unsigned char)(x >> 4));
            Data->PushBack((unsigned char)(x >> 12));
            Data->PushBack((unsigned char)(x >> 20));
            Data->PushBack((unsigned char)(((x >> 28) & m2) | (y << 2)));
            Data->PushBack((unsigned char)(y >> 6));
            Data->PushBack((unsigned char)(y >> 14));
            Data->PushBack((unsigned char)(y >> 22));
            return 8;
        }
    }
}
}   // namespace f4m_142311870

// @f4 0x142311e90
namespace f4m_142311e90 {
// src: PC_PDB_2019 0x142311e90 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, GetCapacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 GetCapacity() const { return Capacity; }

        unsigned __int64 Capacity;
    };

    template <int Id>
    class AllocatorBaseLH
    {
    };

    // src: PDB 1.10.155 (Construct, DestructArray): plain data is copied in and needs no destruction
    template <class T>
    class ConstructorPOD
    {
    public:
        static void Construct(void* place, const T& source) { *static_cast<T*>(place) = source; }
        static void DestructArray(T*, unsigned __int64) {}
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorLH_POD : AllocatorBaseLH<Id>, ConstructorPOD<T>
    {
    };

    // src: PDB 1.10.155 (members, Reserve, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);

        // the new size without constructing the added elements: the caller does that
        void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
        {
            unsigned __int64 previousSize = Size;
            if (newSize < previousSize)
            {
                Allocation::DestructArray(Data + newSize, previousSize - newSize);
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

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, PushBack): the array itself is the address that names its heap
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        void PushBack(const T& value)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            Allocation::Construct(this->Data + this->Size - 1, value);
        }
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, PushBack)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        void PushBack(const T& value) { Data.PushBack(value); }

        ArrayData<T, Allocation, Sizing> Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, Id>, Sizing> >
    {
    };

    namespace Render
    {
        struct PathDataPackerTypes
        {
        };

        template <class Container> class PathDataEncoder;

        // src: PDB 1.10.155 (base, member, WriteQuad)
        template <>
        class PathDataEncoder<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> > : public PathDataPackerTypes
        {
        public:
            unsigned int WriteQuad(int cx, int cy, int ax, int ay);

            ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy>* Data;
        };

        // Appends one quadratic curve edge: a 4-bit edge code, then the control point and the anchor point as four
        // signed values of the smallest width that holds all of them (5, 7, 9, 11, 13, 15 or 31 bits each), packed
        // from the low bits up. Returns the number of bytes written.
        unsigned int PathDataEncoder<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >::WriteQuad(int cx, int cy, int ax,
                                                                                               int ay)
        {
            int lowest = cx;
            int highest = cx;
            if (cy < lowest)
                lowest = cy;
            if (cy > highest)
                highest = cy;
            if (ax < lowest)
                lowest = ax;
            if (ax > highest)
                highest = ax;
            if (ay < lowest)
                lowest = ay;
            if (ay > highest)
                highest = ay;

            // src: PDB 1.10.155 (enumerators): masks of 1, 2, 3, 5, 6 and 7 bits
            enum
            {
                m1 = 1,
                m2 = 3,
                m3 = 7,
                m5 = 0x1F,
                m6 = 0x3F,
                m7 = 0x7F
            };

            // 5 bits each: edge code 8, three bytes
            if (lowest >= -16 && highest <= 15)
            {
                Data->PushBack((unsigned char)((cx << 4) | 8));
                Data->PushBack((unsigned char)(((cx >> 4) & m1) | ((cy << 1) & m6) | (ax << 6)));
                Data->PushBack((unsigned char)(((ax >> 2) & m3) | (ay << 3)));
                return 3;
            }
            // 7 bits each: edge code 9, four bytes
            if (lowest >= -64 && highest <= 63)
            {
                Data->PushBack((unsigned char)((cx << 4) | 9));
                Data->PushBack((unsigned char)(((cx >> 4) & m3) | (cy << 3)));
                Data->PushBack((unsigned char)(((cy >> 5) & m2) | (ax << 2)));
                Data->PushBack((unsigned char)(((ax >> 6) & m1) | (ay << 1)));
                return 4;
            }
            // 9 bits each: edge code 10, five bytes
            if (lowest >= -256 && highest <= 255)
            {
                Data->PushBack((unsigned char)((cx << 4) | 10));
                Data->PushBack((unsigned char)(((cx >> 4) & m5) | (cy << 5)));
                Data->PushBack((unsigned char)(((cy >> 3) & m6) | (ax << 6)));
                Data->PushBack((unsigned char)(((ax >> 2) & m7) | (ay << 7)));
                Data->PushBack((unsigned char)(ay >> 1));
                return 5;
            }
            // 11 bits each: edge code 11, six bytes
            if (lowest >= -1024 && highest <= 1023)
            {
                Data->PushBack((unsigned char)((cx << 4) | 11));
                Data->PushBack((unsigned char)(((cx >> 4) & m7) | (cy << 7)));
                Data->PushBack((unsigned char)(cy >> 1));
                Data->PushBack((unsigned char)(((cy >> 9) & m2) | (ax << 2)));
                Data->PushBack((unsigned char)(((ax >> 6) & m5) | (ay << 5)));
                Data->PushBack((unsigned char)(ay >> 3));
                return 6;
            }
            // 13 bits each: edge code 12, seven bytes
            if (lowest >= -4096 && highest <= 4095)
            {
                Data->PushBack((unsigned char)((cx << 4) | 12));
                Data->PushBack((unsigned char)(cx >> 4));
                Data->PushBack((unsigned char)(((cx >> 12) & m1) | (cy << 1)));
                Data->PushBack((unsigned char)(((cy >> 7) & m6) | (ax << 6)));
                Data->PushBack((unsigned char)(ax >> 2));
                Data->PushBack((unsigned char)(((ax >> 10) & m3) | (ay << 3)));
                Data->PushBack((unsigned char)(ay >> 5));
                return 7;
            }
            // 15 bits each: edge code 13, eight bytes
            if (lowest >= -16384 && highest <= 16383)
            {
                Data->PushBack((unsigned char)((cx << 4) | 13));
                Data->PushBack((unsigned char)(cx >> 4));
                Data->PushBack((unsigned char)(((cx >> 12) & m3) | (cy << 3)));
                Data->PushBack((unsigned char)(cy >> 5));
                Data->PushBack((unsigned char)(((cy >> 13) & m2) | (ax << 2)));
                Data->PushBack((unsigned char)(ax >> 6));
                Data->PushBack((unsigned char)(((ax >> 14) & m1) | (ay << 1)));
                Data->PushBack((unsigned char)(ay >> 7));
                return 8;
            }

            // 31 bits each: edge code 14, sixteen bytes
            Data->PushBack((unsigned char)((cx << 4) | 14));
            Data->PushBack((unsigned char)(cx >> 4));
            Data->PushBack((unsigned char)(cx >> 12));
            Data->PushBack((unsigned char)(cx >> 20));
            Data->PushBack((unsigned char)(((cx >> 28) & m3) | (cy << 3)));
            Data->PushBack((unsigned char)(cy >> 5));
            Data->PushBack((unsigned char)(cy >> 13));
            Data->PushBack((unsigned char)(cy >> 21));
            Data->PushBack((unsigned char)(((cy >> 29) & m2) | (ax << 2)));
            Data->PushBack((unsigned char)(ax >> 6));
            Data->PushBack((unsigned char)(ax >> 14));
            Data->PushBack((unsigned char)(ax >> 22));
            Data->PushBack((unsigned char)(((ax >> 30) & m1) | (ay << 1)));
            Data->PushBack((unsigned char)(ay >> 7));
            Data->PushBack((unsigned char)(ay >> 15));
            Data->PushBack((unsigned char)(ay >> 23));
            return 16;
        }
    }
}
}   // namespace f4m_142311e90
