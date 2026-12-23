// src/f4staging/f4blk_142430000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142436670
namespace f4m_142436670 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void FUN_142436680(void*);

void FUN_142436670(Object* apArg1)
{
    FUN_142436680(&apArg1->m18);
}
}   // namespace f4m_142436670

// @f4 0x142436680
namespace f4m_142436680 {
// src: PC_PDB_2019 0x142436680 (Scaleform::Render::ShapeDataPackedDecoder<ArrayLH_POD<UByte> >::ReadEdge,
// Scaleform/Render/Render_GlyphCache.cpp): decodes the next packed edge, advances the pen and returns the
// edge's end (and control) point scaled back to float coordinates.

namespace Scaleform
{
    // src: PC_PDB_2019 (Scaleform::ArrayDefaultPolicy)
    struct ArrayDefaultPolicy
    {
    };

    // src: PC_PDB_2019 (Scaleform::ArrayLH_POD)
    template <class T, int SID, class SizePolicy>
    class ArrayLH_POD
    {
    };

    namespace Render
    {
        // src: Scaleform SDK (Render_Path.h)
        enum PathEdgeType
        {
            Edge_EndPath = 0,
            Edge_LineTo = 1,
            Edge_QuadTo = 2
        };

        // src: Scaleform SDK (Render_PathDataPacker.h)
        enum
        {
            Edge_HLine = 0,
            Edge_VLine = 1,
            Edge_Line = 2,
            Edge_Quad = 3,
            Edge_MaxCoord = 5
        };

        // src: PC_PDB_2019 (Scaleform::Render::ShapePosInfo)
        struct ShapePosInfo
        {
            unsigned int Pos;            // 00
            int StartX;                  // 04
            int StartY;                  // 08
            int LastX;                   // 0c
            int LastY;                   // 10
            unsigned int FillBase;       // 14
            unsigned int StrokeBase;     // 18
            unsigned int NumFillBits;    // 1c
            unsigned int NumStrokeBits;  // 20
            unsigned int Fill0;          // 24
            unsigned int Fill1;          // 28
            unsigned int Stroke;         // 2c
            float Sfactor;               // 30
            bool Initialized;            // 34
        };

        // src: PC_PDB_2019 (Scaleform::Render::PathDataDecoder)
        template <class ContainerType>
        class PathDataDecoder
        {
        public:
            unsigned ReadEdge(unsigned pos, int* data) const;

            const ContainerType* pData;   // 00
        };

        // src: PC_PDB_2019 (Scaleform::Render::ShapeDataPackedDecoder)
        template <class ContainerType>
        class ShapeDataPackedDecoder
        {
        public:
            PathEdgeType ReadEdge(ShapePosInfo* pos, float* coord) const;

            PathDataDecoder<ContainerType> Decoder;   // 00
            float OneOverMultiplier;                  // 08
        };

        template <>
        PathEdgeType ShapeDataPackedDecoder<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >::ReadEdge(ShapePosInfo* pos, float* coord) const
        {
            int tmp[Edge_MaxCoord];
            pos->Pos += Decoder.ReadEdge(pos->Pos, tmp);
            switch (tmp[0])
            {
            case Edge_HLine:
                pos->LastX += tmp[1];
                coord[0] = pos->LastX * OneOverMultiplier;
                coord[1] = pos->LastY * OneOverMultiplier;
                return Edge_LineTo;

            case Edge_VLine:
                pos->LastY += tmp[1];
                coord[0] = pos->LastX * OneOverMultiplier;
                coord[1] = pos->LastY * OneOverMultiplier;
                return Edge_LineTo;

            case Edge_Line:
                pos->LastX += tmp[1];
                pos->LastY += tmp[2];
                coord[0] = pos->LastX * OneOverMultiplier;
                coord[1] = pos->LastY * OneOverMultiplier;
                return Edge_LineTo;

            case Edge_Quad:
                tmp[1] += pos->LastX;
                tmp[2] += pos->LastY;
                tmp[3] += pos->LastX;
                tmp[4] += pos->LastY;
                coord[0] = tmp[1] * OneOverMultiplier;
                coord[1] = tmp[2] * OneOverMultiplier;
                coord[2] = tmp[3] * OneOverMultiplier;
                coord[3] = tmp[4] * OneOverMultiplier;
                pos->LastX = tmp[3];
                pos->LastY = tmp[4];
                return Edge_QuadTo;
            }
            return Edge_EndPath;
        }
    }
}
}   // namespace f4m_142436680

// @f4 0x1424367c0
namespace f4m_1424367c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void FUN_1424367d0(void*);

void FUN_1424367c0(Object* apArg1)
{
    FUN_1424367d0(&apArg1->m18);
}
}   // namespace f4m_1424367c0

// @f4 0x1424367d0
namespace f4m_1424367d0 {
// src: PC_PDB_2019 0x1424367d0
// Scaleform::Render::ShapeDataPackedDecoder<Scaleform::ArrayLH_POD<unsigned char, 2,
// Scaleform::ArrayDefaultPolicy> >::ReadPathInfo(ShapePosInfo*, float*, unsigned*)
// const, from Scaleform/Render/Render_GlyphCache.cpp.

namespace Scaleform {

typedef size_t        UPInt;
typedef unsigned char UByte;
typedef unsigned char UInt8;
typedef unsigned      UInt32;

// Resize policy of the shape arrays. Only the capacity field is stored.
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    bool  NeverShrinking() const { return false; }
    UPInt GetCapacity() const { return Capacity; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
private:
    UPInt Capacity;
};

// Array of plain data with a heap-allocated buffer.
template<class T, int SID = 0, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH_POD
{
public:
    typedef T ValueType;

    UPInt GetSize() const { return Size; }
    T     ValueAt(UPInt index) const { return pData[index]; }

    T*         pData;
    UPInt      Size;
    SizePolicy Policy;
};

namespace Render {

enum ShapePathType
{
    Shape_EndShape = 0,
    Shape_NewPath  = 1,
    Shape_NewLayer = 2
};

struct ShapePosInfo
{
    unsigned Pos;
    int StartX, StartY;
    int LastX, LastY;
    unsigned FillBase, StrokeBase;
    unsigned NumFillBits, NumStrokeBits;
    unsigned Fill0, Fill1, Stroke;
    float Sfactor;
    bool Initialized;
};

struct FillStyleType;
struct StrokeStyleType;

struct PathDataPackerTypes
{
};

// Reads the packed path records out of the shape byte container.
template<class ContainerType>
class PathDataDecoder : public PathDataPackerTypes
{
public:
    PathDataDecoder(const ContainerType& data) : pData(&data) {}

    char ReadChar(unsigned pos) const
    {
        return (char)pData->ValueAt(pos);
    }

    float ReadFloat(unsigned pos) const
    {
        float v = 0;
        UInt8* p = (UInt8*)&v;
        p[0] = pData->ValueAt(pos+0);
        p[1] = pData->ValueAt(pos+1);
        p[2] = pData->ValueAt(pos+2);
        p[3] = pData->ValueAt(pos+3);
        return v;
    }

    unsigned ReadUInt15(unsigned pos, unsigned* v) const
    {
        unsigned t = UInt8(pData->ValueAt(pos));
        if (!(t & 1))
        {
            *v = t >> 1;
            return 1;
        }
        *v = (t >> 1) | (pData->ValueAt(pos+1) << 7);
        return 2;
    }

    unsigned ReadUInt30(unsigned pos, unsigned* v) const
    {
        unsigned t = UInt8(pData->ValueAt(pos));
        switch(t & 3)
        {
        case 0:
            *v = t >> 2;
            return 1;

        case 1:
            t  = t >> 2;
            *v = t | (pData->ValueAt(pos+1) << 6);
            return 2;

        case 2:
            t  = t >> 2;
            t  = t | (pData->ValueAt(pos+1) << 6);
            *v = t | (pData->ValueAt(pos+2) << 14);
            return 3;
        }
        t  = t >> 2;
        t  = t | (pData->ValueAt(pos+1) << 6);
        t  = t | (pData->ValueAt(pos+2) << 14);
        *v = t | (pData->ValueAt(pos+3) << 22);
        return 4;
    }

    unsigned ReadSInt30(unsigned pos, int* v) const;

private:
    const ContainerType* pData;
};

// Packed shape data: a byte container plus the multiplier that turns the
// stored integer coordinates into floats.
template<class ContainerType>
class ShapeDataPackedDecoder
{
    enum DataTags
    {
        Tag_EndShape = 0,
        Tag_NewPath  = 1,
        Tag_NewLayer = 2
    };

public:
    ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coord,
                               unsigned* styles) const;

private:
    PathDataDecoder<ContainerType> Decoder;
    float                          OneOverMultiplier;
};

//------------------------------------------------------------------------
template<class ContainerType>
ShapePathType ShapeDataPackedDecoder<ContainerType>::ReadPathInfo(
    ShapePosInfo* pos, float* coord, unsigned* styles) const
{
    unsigned tag;
    pos->Pos += Decoder.ReadUInt15(pos->Pos, &tag);
    if (tag != Tag_EndShape)
    {
        pos->Pos += Decoder.ReadUInt30(pos->Pos, &styles[0]);
        pos->Pos += Decoder.ReadUInt30(pos->Pos, &styles[1]);
        pos->Pos += Decoder.ReadUInt30(pos->Pos, &styles[2]);
        pos->Pos += Decoder.ReadSInt30(pos->Pos, &pos->StartX);
        pos->Pos += Decoder.ReadSInt30(pos->Pos, &pos->StartY);

        pos->LastX = pos->StartX;
        pos->LastY = pos->StartY;
        coord[0] = pos->StartX * OneOverMultiplier;
        coord[1] = pos->StartY * OneOverMultiplier;
    }
    return (ShapePathType)tag;
}

template class ShapeDataPackedDecoder<
    ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >;

}} // Scaleform::Render
}   // namespace f4m_1424367d0

// @f4 0x142436a90
namespace f4m_142436a90 {
extern "C" const unsigned char DAT_142f1aeb8[16];

namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T, int SID, class SizePolicy>
class ArrayLH_POD {
public:
    const T& operator[](size_t index) const { return Data[index]; }
    T* Data;
    size_t Size;
};

namespace Render {
class PathDataPackerTypes {};

template <class ContainerType>
class PathDataDecoder : public PathDataPackerTypes {
public:
    unsigned ReadRawEdge(unsigned pos, unsigned char* data) const;
    const ContainerType* Data;
};

// src: PC_PDB_2019 0x142436a90
template <>
unsigned PathDataDecoder<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >::ReadRawEdge(unsigned pos, unsigned char* data) const
{
    unsigned i;
    data[0] = (*Data)[pos++];
    unsigned nb = DAT_142f1aeb8[data[0] & 0xF];
    ++data;
    for (i = 0; i < nb; ++i) {
        *data++ = (*Data)[pos++];
    }
    return nb + 1;
}
}
}
}   // namespace f4m_142436a90

// @f4 0x142436b00
namespace f4m_142436b00 {
struct Buf_142436b00 { const signed char* data; };
struct Reader_142436b00 { Buf_142436b00* buf; };

int FUN_142436b00(Reader_142436b00* self, uint32_t pos, int* out)
{
    const signed char* d = self->buf->data;
    int value = d[pos];
    int tag = value & 3;
    value >>= 2;
    switch (tag) {
    case 0:
        *out = value;
        return 1;
    case 1:
        *out = (d[pos + 1] << 6) | (value & 0x3f);
        return 2;
    case 2:
        *out = (((d[pos + 2] << 8) | (uint8_t)d[pos + 1]) << 6) | (value & 0x3f);
        return 3;
    default:
        *out = (((((d[pos + 3] << 8) | (uint8_t)d[pos + 2]) << 8) | (uint8_t)d[pos + 1]) << 6) | (value & 0x3f);
        return 4;
    }
}
}   // namespace f4m_142436b00

// @f4 0x142436bb0
namespace f4m_142436bb0 {
extern "C" uint32_t FUN_142436bb0(void* self, uint32_t index, uint32_t* out)
{
    uint8_t* base = *reinterpret_cast<uint8_t**>(self);
    uint8_t* data = *reinterpret_cast<uint8_t**>(base);
    uint32_t value = data[index];
    if ((value & 1) == 0) {
        *out = value >> 1;
        return 1;
    }
    *out = (static_cast<uint32_t>(data[index + 1]) << 7) | (value >> 1);
    return 2;
}
}   // namespace f4m_142436bb0

// @f4 0x142436bf0
namespace f4m_142436bf0 {
namespace Scaleform
{
    template <class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }
        C* operator->() const { return pObject; }
        operator C*() const { return pObject; }
        C* pObject;
    };

    namespace Render
    {
        class Font;
        class FontCacheHandle;

        class FontCacheHandleManager
        {
        public:
            FontCacheHandle* RegisterFont(Font* font);
        };

        class HAL
        {
        public:
            virtual void v0();
            virtual void v1();
            virtual void v2();
            virtual void v3();
            virtual bool IsInitialized() const;
        };

        class GlyphCache
        {
        public:
            FontCacheHandle* RegisterFont(Font* font);
            bool ensureInitialized()
            {
                if (!pFontHandleManager)
                {
                    if (!pRenderer || !pRenderer->IsInitialized())
                        return false;
                    initialize();
                }
                return pFontHandleManager != 0;
            }
        private:
            void initialize();
        public:
            char pad00[0x60];
            HAL* pRenderer;                                 // 0x60
            char pad68[0x1270 - 0x68];
            Ptr<FontCacheHandleManager> pFontHandleManager; // 0x1270
        };
    }
}

// src: PC_PDB_2019 0x142436bf0
Scaleform::Render::FontCacheHandle* Scaleform::Render::GlyphCache::RegisterFont(Font* font)
{
    if (ensureInitialized())
        return pFontHandleManager->RegisterFont(font);
    return 0;
}
}   // namespace f4m_142436bf0

// @f4 0x142436cb0
namespace f4m_142436cb0 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};
}



namespace Scaleform {
// src: PC_PDB_2019 0x142436cb0
template <>
void ArrayDataBase<float, AllocatorLH_POD<float, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH_POD<float, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (float*)Allocator::Realloc(Data, sizeof(float) * newCapacity);
        } else {
            Data = (float*)Allocator::Alloc(pheapAddr, sizeof(float) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_142436cb0

// @f4 0x142436d50
namespace f4m_142436d50 {
// The two head fields of a record block: its storage and its live count.
struct BlockSpan {
    void *data;
    size_t count;
};

// A growable block of fixed-size records.
struct RecordBlock {
    BlockSpan span;
    size_t capacity;

    // src: reasoned name (replaces the storage when the requested count grows)
    void SetCapacity(size_t minCount, size_t extraCount);
};

// The block heap behind the shared global allocator.
class IBlockHeap {
public:
    virtual void vt00() = 0;
    virtual void vt01() = 0;
    virtual void vt02() = 0;
    virtual void vt03() = 0;
    virtual void vt04() = 0;
    virtual void vt05() = 0;
    virtual void vt06() = 0;
    virtual void vt07() = 0;
    virtual void vt08() = 0;
    virtual void vt09() = 0;
    virtual void vt10() = 0;
    virtual void vt11() = 0;
    virtual void Release(void *block) = 0;
    virtual void vt13() = 0;
    virtual void *Allocate(RecordBlock *owner, size_t bytes, int *type) = 0;
};

extern IBlockHeap *DAT_146577eb0;

// FUN_142436d50: replaces the block when minCount exceeds the capacity, then
// clears the live count.
void RecordBlock::SetCapacity(size_t minCount, size_t extraCount)
{
    if (minCount > this->capacity) {
        DAT_146577eb0->Release(this->span.data);
        size_t total = minCount + extraCount;
        this->capacity = total;
        if (total != 0) {
            int type = 2;
            void *block = DAT_146577eb0->Allocate(this, total * 0x38, &type);
            this->span.count = 0;
            this->span.data = block;
        } else {
            memset(&this->span, 0, sizeof(this->span));
        }
        return;
    }
    this->span.count = 0;
}
}   // namespace f4m_142436d50

// @f4 0x142436e10
namespace f4m_142436e10 {
extern "C" void FUN_142436cb0(void* self, void* param_rdx, uint64_t param_r8);

struct FUN_142334dd0_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void FUN_142436e10(FUN_142334dd0_Struct* self, uint64_t newSize)
{
    if (newSize < self->unk08)
    {
        if (newSize < (self->unk10 >> 1))
        {
            FUN_142436cb0(self, self, newSize);
            self->unk08 = newSize;
            return;
        }
    }
    else if (newSize > self->unk10)
    {
        FUN_142436cb0(self, self, newSize + (newSize >> 2));
        self->unk08 = newSize;
        return;
    }
    self->unk08 = newSize;
}
}   // namespace f4m_142436e10

// @f4 0x142436e90
namespace f4m_142436e90 {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t unknown008;
};

void FUN_142436d50(Object* object, uint64_t value);

void FUN_142436e90(Object* object, uint64_t value)
{
    FUN_142436d50(object, value);
    object->unknown008 = value;
}
}   // namespace f4m_142436e90

// @f4 0x142436ec0
namespace f4m_142436ec0 {
// Scaleform::ArrayDataBase<float, Scaleform::AllocatorLH_POD<float, 2>,
// Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct  // src: PDB 1.10.155
// Scaleform::ArrayDataBase<...>::Reserve  // src: PDB 1.10.155

struct ArrayDefaultPolicy {
    unsigned __int64 Capacity;
};

struct FloatArrayData {
    float* Data;
    unsigned __int64 Size;
    ArrayDefaultPolicy Policy;

    void FUN_142436ec0(const void* pheapAddr, unsigned __int64 newSize);
};

void FUN_142436cb0(FloatArrayData* pArray, const void* pheapAddr, unsigned __int64 newCapacity);

void FloatArrayData::FUN_142436ec0(const void* pheapAddr, unsigned __int64 newSize)
{
    unsigned __int64 originalSize = newSize;
    unsigned __int64 reserveSize = newSize;
    if (newSize < Size)
    {
        if (originalSize >= (Policy.Capacity >> 1))
        {
            Size = originalSize;
            return;
        }
    }
    else
    {
        if (originalSize <= Policy.Capacity)
        {
            Size = originalSize;
            return;
        }
        reserveSize += reserveSize >> 2;
    }
    FUN_142436cb0(this, pheapAddr, reserveSize);
    Size = originalSize;
}
}   // namespace f4m_142436ec0
