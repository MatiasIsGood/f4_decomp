// src/f4staging/f4blk_142300000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142309050
namespace f4m_142309050 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_FontResource.cpp, TextureGlyphData::AddTextureGlyph
// src: Scaleform GFx 4.3.28, Src/Render/Render_GlyphParam.h, TextureGlyph
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_FontResource.h, TextureGlyphData
// src: PC_PDB_2019 0x142309050
// Note: volatile is copied from the library's own declaration: RefCount (Kernel/SF_RefCount.h:70).

namespace Scaleform {

typedef size_t UPInt;

class RefCountImplCore
{
protected:
    volatile int RefCount; // SF_RefCount.h:70
public:
    virtual ~RefCountImplCore();
};

namespace Render {

class Image;

template<class T>
class Ptr
{
public:
    T* pObject;
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
};

__declspec(align(16)) struct RectF
{
    float x1, y1, x2, y2;
};

struct PointF
{
    float x, y;
};

struct TextureGlyph : public RefCountImplCore
{
    Ptr<Image> pImage;
    RectF      UvBounds;
    PointF     UvOrigin;
    unsigned   BindIndex;

    TextureGlyph& operator = (const TextureGlyph& src);
};

} // Render

namespace GFx {

template<class T>
class ArrayLH
{
public:
    T*    pData;
    UPInt Size;
    UPInt Capacity;

    UPInt GetSize() const { return Size; }
    void  FUN_142136d10(UPInt n);
    T&    operator [] (UPInt i) { return pData[i]; }
};

class TextureGlyphData
{
public:
    char RefBase[16];
    char PackTextureConfig[16];
    ArrayLH<Render::TextureGlyph> TextureGlyphs;
    char GlyphsTextures[24];
    bool FileCreation;

    void AddTextureGlyph(unsigned glyphIndex, const Render::TextureGlyph& glyph);
};

void TextureGlyphData::AddTextureGlyph(unsigned glyphIndex, const Render::TextureGlyph& glyph)
{
    if (TextureGlyphs.GetSize() <= glyphIndex)
    {
        TextureGlyphs.FUN_142136d10(glyphIndex + 1);
        if (TextureGlyphs.GetSize() <= glyphIndex)
            return;
    }
    TextureGlyphs[glyphIndex] = glyph;
}

} // GFx
} // Scaleform
}   // namespace f4m_142309050

// @f4 0x142309670
namespace f4m_142309670 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void FUN_142313d50(Container* object, void* context, uint64_t size);

void FUN_142309670(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        FUN_142313d50(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    FUN_142313d50(object, context, capacity * 2 + 2);
}
}   // namespace f4m_142309670

// @f4 0x1423096c0
namespace f4m_1423096c0 {
struct HashBuckets
{
    size_t used;
    size_t mask;
};

struct HashTable
{
    HashBuckets* buckets;
};

struct BucketAllocator;
void FUN_142313ea0(HashTable* table, BucketAllocator* allocator, size_t capacity);

void FUN_1423096c0(HashTable* table, BucketAllocator* allocator)
{
    HashBuckets* buckets = table->buckets;
    if (!buckets)
    {
        return FUN_142313ea0(table, allocator, 8);
    }
    const size_t mask = buckets->mask;
    if (buckets->used * 5 > mask * 4 + 4)
    {
        return FUN_142313ea0(table, allocator, mask * 2 + 2);
    }
}
}   // namespace f4m_1423096c0

// @f4 0x142309710
namespace f4m_142309710 {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* DAT_146577eb0;

void FUN_142309710(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        Buffer* buffer = object->buffer;
        DAT_146577eb0->unknown060(buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_142309710

// @f4 0x142309770
namespace f4m_142309770 {
struct ResourceHeap;
struct ResourceHeapDispatch
{
    void* allocationMethods[12];
    void (*free)(ResourceHeap* heap, void* memory);
};

struct ResourceHeap
{
    const ResourceHeapDispatch* dispatch;
    void Free(void* memory) { dispatch->free(this, memory); }
};

extern ResourceHeap* DAT_146577eb0;

struct ResourceHashEntry
{
    static const intptr_t Empty = -2;
    intptr_t next;
    const void* key;
    void* value;

    void Clear()
    {
        if (next != Empty)
            next = Empty;
    }
};

struct ResourceHashStorage
{
    size_t count;
    size_t bucketMask;
    ResourceHashEntry entries[1];
};

struct ResourceHash
{
    ResourceHashStorage* storage;

    void FUN_142309770();
};

void ResourceHash::FUN_142309770()
{
    if (storage)
    {
        const size_t mask = storage->bucketMask;
        for (size_t index = 0; index <= mask; ++index)
            storage->entries[index].Clear();

        DAT_146577eb0->Free(storage);
        storage = 0;
    }
}
}   // namespace f4m_142309770

// @f4 0x1423097d0
namespace f4m_1423097d0 {
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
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
    virtual void Free(void* ptr);
};

extern MemoryHeap* DAT_146577eb0;

struct GlobalHeap
{
    static MemoryHeap& get() { return *DAT_146577eb0; }
};

namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, class H> class HashsetCachedNodeEntry {};

namespace GFx {

class ResourceId { public: int64_t id; };

class Resource
{
public:
    void Release();
};
class ImageResource : public Resource {};

template <class T>
class ResourcePtr
{
public:
    ~ResourcePtr() throw()
    {
        if (Type == 0 && pResource)
            pResource->Release();
    }
    int64_t pad;
    int Type;
    T* pResource;
};

}

template <class T> class FixedSizeHash {};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF {};
    struct NodeAltHashF {};
    C First;
    U Second;
};

typedef HashNode<GFx::ResourceId, GFx::ResourcePtr<GFx::ImageResource>, FixedSizeHash<GFx::ResourceId> > ImageNode_1423097d0;

struct SetEntry
{
    int64_t nextInChain;            // 0x00
    ImageNode_1423097d0 value;      // 0x08
};

struct SetTable
{
    uint64_t entryCount;            // 0x00
    uint64_t sizeMask;              // 0x08
    SetEntry entries[1];            // 0x10
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    void Clear();

    SetTable* pTable;
};

// src: PC_PDB_2019 0x1423097d0
template <>
void HashSetBase<ImageNode_1423097d0, ImageNode_1423097d0::NodeHashF, ImageNode_1423097d0::NodeAltHashF,
                 AllocatorLH<GFx::ResourceId, 261>, HashsetCachedNodeEntry<ImageNode_1423097d0, ImageNode_1423097d0::NodeHashF> >::Clear()
{
    if (pTable)
    {
        uint64_t mask = pTable->sizeMask;
        for (uint64_t i = 0; i <= mask; ++i)
        {
            SetEntry& entry = pTable->entries[i];
            if (entry.nextInChain != -2)
            {
                entry.value.~HashNode();
                entry.nextInChain = -2;
            }
        }
        GlobalHeap::get().Free(pTable);
        pTable = 0;
    }
}

}
}   // namespace f4m_1423097d0

// @f4 0x142309880
namespace f4m_142309880 {
struct ArrayData;
void FUN_1421d9890(ArrayData* array, ArrayData* allocator, uint64_t size);

struct ArrayData {
    void* data;
    uint64_t size;
    uint64_t capacity;
};

struct ArrayOwner {
    void FUN_142309880();

    uint8_t unk00[0x60];
    ArrayData items;
};

// Empties the array, releasing its storage when it owns more than one slot.
void ArrayOwner::FUN_142309880() {
    ArrayData* array = &items;
    if (array->size > 0 && (array->capacity & ~static_cast<uint64_t>(1)) > 0) {
        FUN_1421d9890(array, array, 0);
    }
    array->size = 0;
}
}   // namespace f4m_142309880

// @f4 0x1423098c0
namespace f4m_1423098c0 {
// The heap the engine allocates from.  src: reasoned name (the global heap the
// allocation helpers in this build share); its Free entry sits at vtable 0x60.
class IMemoryHeap {
public:
    virtual void* Allocate(size_t size, uint32_t alignment);
    virtual void* Reallocate(void* memory, size_t size, uint32_t alignment);
    virtual size_t GetSize();
    virtual size_t GetFreeSize();
    virtual size_t GetLargestFreeBlock();
    virtual size_t GetTotalFreeSize();
    virtual void SetFull();
    virtual void ClearFull();
    virtual const char* GetName();
    virtual void SetName(const char* name);
    virtual void* GetHandle();
    virtual void* GetParent();
    virtual void Free(void* memory);
};

extern IMemoryHeap* DAT_146577eb0;

struct HeapPointerBlock {
    void* link00;
    void* link08;
    size_t count;
    void* link18;
    void** items;
};

void FUN_1423098c0(HeapPointerBlock* self)
{
    if (self->count != 0) {
        void** item = self->items + self->count - 1;
        for (; self->count != 0; --item) {
            --self->count;
            DAT_146577eb0->Free(*item);
        }
        --self->count;
        DAT_146577eb0->Free(self->items);
    }
    self->link18 = 0;
    self->count = 0;
    self->link08 = 0;
    self->items = 0;
}
}   // namespace f4m_1423098c0

// @f4 0x142309950
namespace f4m_142309950 {
struct ScrollTarget {
    void* view;
    float scale;
};

void FUN_142311640(ScrollTarget* target, int32_t dx);
void FUN_142313450(ScrollTarget* target, int32_t dy);
void FUN_142311870(ScrollTarget* target, int32_t dx, int32_t dy);

struct ScrollState {
    uint32_t unk00;
    int32_t x;
    int32_t y;
    int32_t currentX;
    int32_t currentY;
};

struct ScrollView {
    void FUN_142309950(ScrollState* state);

    uint8_t unk00[0x10];
    void* view;
    uint8_t unk18[0x14];
    float scale;
};

// Scrolls by the difference between the wanted and current positions.
void ScrollView::FUN_142309950(ScrollState* state) {
    ScrollTarget target;
    target.view = view;
    target.scale = scale;
    if (state->currentX == state->x && state->currentY == state->y) {
        return;
    }
    int32_t dx = state->x - state->currentX;
    int32_t dy = state->y - state->currentY;
    if (dy == 0) {
        FUN_142311640(&target, dx);
    } else if (dx == 0) {
        FUN_142313450(&target, dy);
    } else {
        FUN_142311870(&target, dx, dy);
    }
    state->currentX += dx;
    state->currentY += dy;
}
}   // namespace f4m_142309950

// @f4 0x1423099d0
namespace f4m_1423099d0 {
void FUN_142311640(uint64_t, uint32_t);
void FUN_142313450(uint64_t, uint32_t);
void FUN_142311870(uint64_t, uint32_t, uint32_t);

void FUN_1423099d0(uint64_t argument1,int64_t argument2)

{
  int value1;
  int value2;
  
  if ((*(int *)(argument2 + 0xc) != *(int *)(argument2 + 4)) ||
     (*(int *)(argument2 + 0x10) != *(int *)(argument2 + 8))) {
    value2 = *(int *)(argument2 + 4) - *(int *)(argument2 + 0xc);
    value1 = *(int *)(argument2 + 8) - *(int *)(argument2 + 0x10);
    if (value1 == 0) {
      FUN_142311640((uint64_t)(argument1),(uint32_t)(value2));
    }
    else if (value2 == 0) {
      FUN_142313450((uint64_t)(argument1),(uint32_t)(value1));
    }
    else {
      FUN_142311870((uint64_t)(argument1),(uint32_t)(value2),(uint32_t)(value1));
    }
    *(int *)(argument2 + 0xc) = *(int *)(argument2 + 0xc) + value2;
    *(int *)(argument2 + 0x10) = *(int *)(argument2 + 0x10) + value1;
  }
  return;
}
}   // namespace f4m_1423099d0

// @f4 0x142309aa0
namespace f4m_142309aa0 {
void FUN_14210ebf0(void* value);

struct ReferenceHolder
{
    void* unknown000;
};

void FUN_142309aa0(ReferenceHolder* object, ReferenceHolder* source)
{
    if (object == NULL)
        return;
    void* value = source->unknown000;
    if (value != NULL)
        FUN_14210ebf0(value);
    object->unknown000 = source->unknown000;
}
}   // namespace f4m_142309aa0

// @f4 0x142309ca0
namespace f4m_142309ca0 {
// src: Scaleform's memory heap interface (Alloc is virtual 0x50)
class FUN_142309ca0_Heap
{
public:
    virtual void  Unk00();
    virtual void  Unk01();
    virtual void  Unk02();
    virtual void  Unk03();
    virtual void  Unk04();
    virtual void  Unk05();
    virtual void  Unk06();
    virtual void  Unk07();
    virtual void  Unk08();
    virtual void  Unk09();
    virtual void* Alloc(uint64_t size, uint64_t flags); // 0x50
};

extern FUN_142309ca0_Heap* DAT_146577eb0; // the global heap
extern uint8_t             DAT_1438725d8[];

struct FUN_142309ca0_Object;
FUN_142309ca0_Object* FUN_142306be0(void* memory, void* a, int32_t b, void* c); // constructor
void                  FUN_14210ec90(FUN_142309ca0_Object* object);              // releases a reference

// Reasoned: builds a value holding a newly created object (the value keeps its own reference).
struct FUN_142309ca0_Value
{
    void                 FUN_1421270d0(void* type, FUN_142309ca0_Object* object);
    FUN_142309ca0_Value* FUN_142309ca0(void* a, int32_t b, void* c);
};

FUN_142309ca0_Value* FUN_142309ca0_Value::FUN_142309ca0(void* a, int32_t b, void* c)
{
    void* memory = DAT_146577eb0->Alloc(0x28, 0);
    FUN_142309ca0_Object* object = memory ? FUN_142306be0(memory, a, b, c) : NULL;
    FUN_1421270d0(DAT_1438725d8, object);
    if (object)
        FUN_14210ec90(object);
    return this;
}
}   // namespace f4m_142309ca0

// @f4 0x142309da0
namespace f4m_142309da0 {
struct Item_142309da0;

void FUN_14210ec90(Item_142309da0* item) throw();

void FUN_142309da0(Item_142309da0** items, size_t count)
{
    Item_142309da0** p = items - 1;
    p += count;
    for (size_t i = count; i != 0; --i)
    {
        Item_142309da0* item = *p;
        if (item)
            FUN_14210ec90(item);
        --p;
    }
}
}   // namespace f4m_142309da0

// @f4 0x142309ec0
namespace f4m_142309ec0 {
namespace Scaleform {

struct ArrayDefaultPolicy
{
    uint64_t Capacity;
    uint64_t GetCapacity() const { return Capacity; }
};

template <class T, int SID> struct AllocatorLH_POD {};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;                // 0x00
    uint64_t Size;          // 0x08
    SizePolicy Policy;      // 0x10

    void Reserve(const void* pheapAddr, uint64_t newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, uint64_t newSize)
    {
        uint64_t oldSize = Size;
        if (newSize < oldSize)
        {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    void PushBack(const T& val)
    {
        uint64_t newSize = Size + 1;
        ResizeNoConstruct(this, newSize);
        Data[newSize - 1] = val;
    }
};

template <class T, int SID, class SizePolicy>
struct ArrayLH_POD
{
    ArrayDataBase<T, AllocatorLH_POD<T, SID>, SizePolicy> Data;
    void PushBack(const T& val) { Data.PushBack(val); }
};

namespace Render {

class ShapeDataInterface
{
public:
    virtual ~ShapeDataInterface();
    long RefCount;      // 0x08
};

template <class ContainerType>
class ShapeDataPacked : public ShapeDataInterface
{
public:
    void EndPath();
    ContainerType* pContainer;      // 0x10
};

// src: PC_PDB_2019 0x142309ec0
template <>
void ShapeDataPacked<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >::EndPath()
{
    pContainer->PushBack(0xf);
}

}
}
}   // namespace f4m_142309ec0

// @f4 0x142309f20
namespace f4m_142309f20 {
// Reallocates the byte array to the requested capacity.  src: reasoned name
extern "C" void FUN_1421d9890(void* array, void* dummy, uint64_t capacity);

// A growable byte array: heap block, element count and capacity.  src: reasoned name
struct ByteArray {
    uint8_t* data;      // +0x00
    uint64_t size;      // +0x08
    uint64_t capacity;  // +0x10

    // Makes room for newSize elements, compacting or growing the heap block.
    __forceinline void Resize(uint64_t newSize)
    {
        if (newSize < size) {
            if (newSize < (capacity >> 1))
                FUN_1421d9890(this, this, newSize);
        } else if (newSize > capacity) {
            FUN_1421d9890(this, this, newSize + (newSize >> 2));
        }
        size = newSize;
    }

    // Appends one byte.
    void PushBack(uint8_t value)
    {
        Resize(size + 1);
        data[size - 1] = value;
    }
};

// Appends one 0x0f byte to the array reached through the holder.
void FUN_142309f20(ByteArray** holder)
{
    (*holder)->PushBack(0xf);
}
}   // namespace f4m_142309f20

// @f4 0x142309f80
namespace f4m_142309f80 {
struct ArrayData
{
    uint8_t* volatile m0; // +0x0
    uint64_t m8; // +0x8
    uint64_t m10; // +0x10
};

extern "C" void FUN_1421d9890(ArrayData*, ArrayData*, uint64_t);

void FUN_142309f80(void* shape)
{
    uint64_t oldSize;
    
    ArrayData* __restrict data;

    data = *(ArrayData**)(((uint8_t*)shape) + 0x10);
    oldSize = data->m8;
    uint64_t newSize = oldSize + 1;
    if (newSize < oldSize) {
        if (newSize < (data->m10 >> 1))
            FUN_1421d9890(data, data, newSize);
    } else {
        if (newSize > data->m10)
            FUN_1421d9890(data, data, newSize + (newSize >> 2));
    }
    data->m8 = newSize;
    *(data->m0 + newSize - 1) = 0;
}
}   // namespace f4m_142309f80

// @f4 0x142309fe0
namespace f4m_142309fe0 {
namespace Scaleform {

struct ArrayDefaultPolicy
{
    uint64_t Capacity;
    uint64_t GetCapacity() const { return Capacity; }
};

template <class T, int SID> struct AllocatorLH_POD {};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;                // 0x00
    uint64_t Size;          // 0x08
    SizePolicy Policy;      // 0x10

    void Reserve(const void* pheapAddr, uint64_t newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, uint64_t newSize)
    {
        uint64_t oldSize = Size;
        if (newSize < oldSize)
        {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    void PushBack(const T& val)
    {
        ResizeNoConstruct(this, Size + 1);
        Data[Size - 1] = val;
    }
};

template <class T, int SID, class SizePolicy>
struct ArrayLH_POD
{
    ArrayDataBase<T, AllocatorLH_POD<T, SID>, SizePolicy> Data;
    void PushBack(const T& val) { Data.PushBack(val); }
};

namespace Render {

template <class ContainerType>
class PathDataEncoder
{
public:
    void WriteChar(char v) { pData->PushBack((unsigned char)v); }
    ContainerType* pData;
};

template <class ContainerType>
class ShapeDataPackedEncoder
{
public:
    void EndShape();
    PathDataEncoder<ContainerType> Encoder;
    float Multiplier;
};

// src: PC_PDB_2019 0x142309fe0
template <>
void ShapeDataPackedEncoder<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >::EndShape()
{
    Encoder.WriteChar(0);
}

}
}
}   // namespace f4m_142309fe0
