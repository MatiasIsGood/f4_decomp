// src/f4staging/f4blk_141fb0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x141fb0000
namespace f4m_141fb0000 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void FUN_141507190(void* block, int numBytes);

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            FUN_141507190(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long DAT_145b02960;

// src: RTTI (class key)
class hkbModifier;

// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<hkbModifier*>(hkbModifier** elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(hkbModifier*)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    allocator.blockFree(elements, numBytes);
}
}   // namespace f4m_141fb0000

// @f4 0x141fb0070
namespace f4m_141fb0070 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* FUN_141506f20(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return FUN_141506f20(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long DAT_145b02960;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// src: RTTI (class key)
class hkbModifier;

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hkbModifier*>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hkbModifier*>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141fb0070

// @f4 0x141fb0230
namespace f4m_141fb0230 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void FUN_1414d7200(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void FUN_141fb0230(Allocator& allocator, const Element& value);
};
void Array::FUN_141fb0230(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) FUN_1414d7200(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_141fb0230

// @f4 0x141fb0280
namespace f4m_141fb0280 {
// Shared state hanging off the source object at 0xc8; its count sits at 0x18 and the
// pointer kept beside it at 0x10.
struct BGSSharedData {
    uint64_t unk00;
    uint64_t unk08;
    void* payload10;
    int32_t count18;
};

// The source object: a shared-data pointer at 0xc8.
struct BGSSourceObject {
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
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    BGSSharedData* sharedC8;
};

// The target object: a pending pointer at 0x60 and a pending count at 0x76.
struct BGSTargetObject {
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
    uint64_t unk50;
    uint64_t unk58;
    void* pending60;
    uint64_t unk68;
    uint32_t unk70;
    uint16_t unk74;
    uint16_t pending76;
};

int FUN_14173ccc0(BGSSourceObject* source);

// Takes the count the source object reports and, while the target holds no pending
// pointer yet, records the count and the pointer stored beside it.
void FUN_141fb0280(BGSTargetObject* target, BGSSourceObject* source)
{
    int32_t count = FUN_14173ccc0(source);
    if (count != 0 && target->pending60 == 0) {
        target->pending76 = static_cast<uint16_t>(count);
        target->pending60 = source->sharedC8->payload10;
    }
}
}   // namespace f4m_141fb0280

// @f4 0x141fb02e0
namespace f4m_141fb02e0 {
// FUN_141fb02e0: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4d0;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void FUN_141fb02e0(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_141fb02e0(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_141fb02e0(const uint64_t& t);
}   // namespace f4m_141fb02e0

// @f4 0x141fb0350
namespace f4m_141fb0350 {
struct Element_141fb0350
{
    uint8_t unk00[0x128];                
};

struct BuildContext_141fb0350
{
    uint64_t unk00;                      
    Element_141fb0350* elements;         
    int32_t count;                       
    int32_t selection;                   
};

struct Object_141fb0350
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38(BuildContext_141fb0350* context);
};

struct Record_141fb0350
{
    int32_t id;                          
    uint8_t unk04[0x0c];                 
};

struct Item_141fb0350
{
    uint8_t unk00[0x18];                 
    int32_t* indices;                    
    int32_t indexCount;                  
    uint8_t unk24[4];                    
    Record_141fb0350* records;           
    int32_t recordCount;                 
};

struct Root_141fb0350
{
    uint8_t unk00[0x48];                 
    Object_141fb0350** objects;          
    uint8_t unk50[8];                    
    Item_141fb0350** items;              
    int32_t count;                       
};

struct Database_141fb0350
{
    void (**unk00)(Database_141fb0350*, Element_141fb0350*, int32_t); 
};

extern Database_141fb0350 DAT_14382a4d0;

void FUN_141fb0740(BuildContext_141fb0350* context, Root_141fb0350* root);
void FUN_141fb0870(BuildContext_141fb0350* context, int32_t id, void* data);
void FUN_141fb0da0(Element_141fb0350* element);

void FUN_141fb0350(Root_141fb0350* root)
{
    for (int32_t index = 0; index < root->count; ++index)
    {
        Item_141fb0350* item = root->items[index];
        BuildContext_141fb0350 context;
        FUN_141fb0740(&context, root);

        for (int32_t i = 0; i < item->indexCount; ++i)
        {
            int32_t objectIndex = item->indices[i];
            Object_141fb0350* object = root->objects[objectIndex];
            object->unk38(&context);
        }

        for (int32_t i = 0; i < item->recordCount; ++i)
        {
            Record_141fb0350* record = &item->records[i];
            FUN_141fb0870(&context, record->id, &record->unk04);
        }

        int32_t remaining = context.count - 1;
        if (remaining >= 0)
        {
            Element_141fb0350* element = &context.elements[remaining];
            do
            {
                FUN_141fb0da0(element);
                --element;
                --remaining;
            } while (remaining >= 0);
        }

        int32_t selection = context.selection;
        context.count = 0;
        if (selection >= 0)
            DAT_14382a4d0.unk00[4](&DAT_14382a4d0, context.elements, (selection & 0x3fffffff) * static_cast<int32_t>(sizeof(Element_141fb0350)));
    }
}
}   // namespace f4m_141fb0350

// @f4 0x141fb04b0
namespace f4m_141fb04b0 {
struct LayerState {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void FUN_140fa0db0(LayerState* state, void* unused1, uint32_t mode, void* unused2);

struct LayerGrid {
    void FUN_141fb04b0(uint32_t mode);

    LayerState first[4];
    LayerState second[4];
    LayerState third[4];
    bool dirty;
};

// Resets every layer to mode and clears the dirty flag.
void LayerGrid::FUN_141fb04b0(uint32_t mode) {
    for (uint32_t i = 0; i < 4; ++i) {
        FUN_140fa0db0(&first[i], 0, mode, 0);
        FUN_140fa0db0(&second[i], 0, mode, 0);
        FUN_140fa0db0(&third[i], 0, mode, 0);
    }
    dirty = false;
}
}   // namespace f4m_141fb04b0

// @f4 0x141fb0540
namespace f4m_141fb0540 {
struct hkBitField
{
    uint32_t* m_words;
    int32_t m_wordCount;
    int32_t m_wordCapacity;
    int32_t m_numBits;
    int32_t m_padding;

    void set(int index) { m_words[index >> 5] |= (1 << (index & 0x1f)); }
    bool get(int index) const { return ((m_words[index >> 5] >> (index & 31)) & 1) != 0; }
};

struct hclClothData;

namespace hclBufferUsage
{
enum Component
{
    COMPONENT_POSITION,
    COMPONENT_NORMAL,
    COMPONENT_TANGENT,
    COMPONENT_BITANGENT
};
}

class hclBufferUsageTracker
{
public:
    struct BufferTracker
    {
        hkBitField m_verticesRead[4];
        hkBitField m_verticesReadBeforeWrite[4];
        hkBitField m_verticesWritten[4];
        uint8_t m_trailing[0x8];
    };

    void flagAllVerticesRead(unsigned int buffer, hclBufferUsage::Component component);

    const hclClothData* m_clothData;
    BufferTracker* m_bufferUsage;
    int32_t m_bufferUsageSize;
    int32_t m_bufferUsageCapacity;
};

// src: PC_PDB_2019 0x141fb0540
void hclBufferUsageTracker::flagAllVerticesRead(unsigned int buffer, hclBufferUsage::Component component)
{
    BufferTracker& tracker = m_bufferUsage[(int)buffer];
    const int numVertices = tracker.m_verticesReadBeforeWrite[component].m_numBits;
    for (int vertex = 0; vertex < numVertices; ++vertex)
    {
        tracker.m_verticesRead[component].set(vertex);
        if (!tracker.m_verticesWritten[component].get(vertex))
        {
            tracker.m_verticesReadBeforeWrite[component].set(vertex);
        }
    }
}
}   // namespace f4m_141fb0540

// @f4 0x141fb0600
namespace f4m_141fb0600 {
template <class Array>
struct hkBitFieldStorage
{
    Array m_words;
    int m_numBits;
};

template <class Storage>
class hkBitFieldBase
{
public:
    void assignAll(int value)
    {
        hkString::memSet4(m_storage.m_words.begin(), -value, m_storage.m_words.getSize());
    }

private:
    Storage m_storage;
};

typedef hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32> > > hkBitField;

struct hclBufferUsage
{
    enum Component : int;
    enum { NUM_COMPONENTS = 4 };
};

class hclClothData;

class hclBufferUsageTracker
{
public:
    void flagAllVerticesWritten(unsigned int bufferIndex, hclBufferUsage::Component component);

private:
    struct BufferTracker
    {
        hkBitField m_verticesRead[hclBufferUsage::NUM_COMPONENTS];
        hkBitField m_verticesReadBeforeWrite[hclBufferUsage::NUM_COMPONENTS];
        hkBitField m_verticesWritten[hclBufferUsage::NUM_COMPONENTS];
        hkBool m_trianglesRead;
    };

    const hclClothData* m_clothData;
    hkArray<BufferTracker> m_bufferTrackers;
};

// src: PC_PDB_2019 0x141fb0600
void hclBufferUsageTracker::flagAllVerticesWritten(unsigned int bufferIndex, hclBufferUsage::Component component)
{
    m_bufferTrackers[bufferIndex].m_verticesWritten[component].assignAll(1);
}
}   // namespace f4m_141fb0600

// @f4 0x141fb0650
namespace f4m_141fb0650 {
namespace hclBufferUsage
{
    enum Component
    {
        COMPONENT_0 = 0
    };
}

struct hclClothData;

struct BitField_141fb0650
{
    uint32_t* m_data;
    int m_size;
    int m_capacityAndFlags;
    int m_numBits;
    int m_pad14;
};

struct BufferTracker_141fb0650
{
    BitField_141fb0650 m_flagsA[4];
    BitField_141fb0650 m_flagsB[4];
    BitField_141fb0650 m_flagsC[4];
    uint64_t m_unk120;
};

struct BufferTrackerArray_141fb0650
{
    BufferTracker_141fb0650* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hclBufferUsageTracker
{
public:
    void flagVertexRead(unsigned int buffer, unsigned int vertex, hclBufferUsage::Component component);

    const hclClothData* m_clothData;
    BufferTrackerArray_141fb0650 m_bufferUsage;
};

// src: PC_PDB_2019 0x141fb0650
void hclBufferUsageTracker::flagVertexRead(unsigned int buffer, unsigned int vertex, hclBufferUsage::Component component)
{
    BufferTracker_141fb0650& tracker = m_bufferUsage.m_data[(int)buffer];
    int64_t wordIdx = (int64_t)(int)vertex >> 5;
    tracker.m_flagsA[component].m_data[wordIdx] |= 1u << (vertex & 0x1f);
    if (!((tracker.m_flagsC[component].m_data[wordIdx] >> (vertex & 0x1f)) & 1))
    {
        tracker.m_flagsB[component].m_data[wordIdx] |= 1u << (vertex & 0x1f);
    }
}
}   // namespace f4m_141fb0650

// @f4 0x141fb06c0
namespace f4m_141fb06c0 {
namespace hclBufferUsage
{
enum Component : int
{
};
}

struct hclClothData;

struct hclBufferUsageTracker
{
    const hclClothData* m_clothData;
    void* m_bufferUsage;
    uint8_t pad10[8];

    // src: PC_PDB_2019 0x141fb06c0
    void flagVertexWritten(int buffer, unsigned int vertex, hclBufferUsage::Component component);
};

void hclBufferUsageTracker::flagVertexWritten(int buffer, unsigned int vertex, hclBufferUsage::Component component)
{
    __int64 index = (__int64)component + 8;
    index = index * 3;
    __int64 offset = (__int64)buffer * 0x128 + index * 8;
    uint8_t* usage = (uint8_t*)m_bufferUsage + offset;
    __int64 wordIndex = (__int64)(int)vertex >> 5;
    unsigned int bitIndex = (unsigned int)vertex & 0x1f;
    unsigned int* flags = (unsigned int*)(*(uint8_t**)usage + wordIndex * 4);
    *flags |= 1u << bitIndex;
}
}   // namespace f4m_141fb06c0

// @f4 0x141fb0710
namespace f4m_141fb0710 {
struct Item_141fb0710 {
    char unused0[0x120];
    bool dirty;
    char unused121[7];
};

// Marks item `index` of the object's 0x128-byte item table (+0x8) as dirty.
void FUN_141fb0710(const char* object, int index)
{
    (*reinterpret_cast<Item_141fb0710* const*>(object + 8))[index].dirty = true;
}
}   // namespace f4m_141fb0710

// @f4 0x141fb0730
namespace f4m_141fb0730 {
struct Object_141fb0730
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_141fb0730(const Object_141fb0730* object)
{
    return object->value;
}
}   // namespace f4m_141fb0730

// @f4 0x141fb0870
namespace f4m_141fb0870 {
struct DisplayModeTable;
extern "C" bool* FUN_141fb0950(DisplayModeTable*, bool*, int, int);
extern "C" bool* FUN_141fb09c0(DisplayModeTable*, bool*, int, int);
extern "C" bool* FUN_141fb0a30(DisplayModeTable*, bool*, int, int);
extern "C" bool* FUN_141fb0ab0(DisplayModeTable*, bool*, int, int);
extern "C" uint8_t* FUN_141fb0b30(DisplayModeTable*, bool*, int);

void FUN_141fb0870(DisplayModeTable* table, int mode, uint8_t* output)
{
    uint8_t* entry = output;
    bool first;
    for (int index = 0; index < 4; ++index, ++entry) {
        bool second, fourth, third;
        uint8_t flags = 0;
        if (*FUN_141fb0950(table, &first, mode, index))
            flags |= 1;
        if (*FUN_141fb0a30(table, &second, mode, index))
            flags |= 2;
        if (*FUN_141fb09c0(table, &fourth, mode, index))
            flags |= 8;
        if (*FUN_141fb0ab0(table, &third, mode, index))
            flags |= 4;
        *entry = flags;
    }

    output[4] = *FUN_141fb0b30(table, &first, mode);
}
}   // namespace f4m_141fb0870

// @f4 0x141fb0950
namespace f4m_141fb0950 {
class hkBool
{
public:
    char m_bool;
};

namespace hclBufferUsage
{
enum Component
{
    COMPONENT_0 = 0
};
}

class hclClothData;

class hclBufferUsageTracker
{
public:
    hkBool isRead(unsigned int buffer, hclBufferUsage::Component component) const;

    const hclClothData* m_clothData;
    char* m_bufferUsage;
};

// src: PC_PDB_2019 0x141fb0950
hkBool hclBufferUsageTracker::isRead(unsigned int buffer, hclBufferUsage::Component component) const
{
    hkBool result;
    int index = (int)component;
    char* tracker = m_bufferUsage + (long long)(int)buffer * 0x128;
    int count = *(int*)(tracker + index * 24 + 0x10);
    int i = 0;
    if (count > 0)
    {
        unsigned int* bits = *(unsigned int**)(tracker + index * 24);
        for (; i < count; i++)
        {
            unsigned int value = bits[i >> 5] >> (i & 0x1f);
            if ((value & 1) != 0)
            {
                result.m_bool = 1;
                return result;
            }
        }
    }
    result.m_bool = 0;
    return result;
}
}   // namespace f4m_141fb0950

// @f4 0x141fb09c0
namespace f4m_141fb09c0 {
// FUN_141fb09c0: reports whether any bit is set in the bit field of sub-entry a_subIndex of entry
// a_index.

struct hkBool
{
    hkBool(bool a_value) : value(a_value) {}

    char value;
};

struct BitField
{
    uint32_t* words;
    unsigned char pad08[8];
    int numBits;
    int pad14;
};

struct SubEntry
{
    BitField bits;
};

struct Entry128
{
    unsigned char pad000[0x60];
    SubEntry subEntries[8];
    unsigned char pad120[0x8];
};

struct BitTable
{
    hkBool FUN_141fb09c0(int a_index, int a_subIndex) const;

    void* unk00;
    Entry128* entries;
};

hkBool BitTable::FUN_141fb09c0(int a_index, int a_subIndex) const
{
    const Entry128* entry = &entries[a_index];
    int numBits = entry->subEntries[a_subIndex].bits.numBits;
    for (int i = 0; i < numBits; ++i) {
        if ((entry->subEntries[a_subIndex].bits.words[i >> 5] >> (i & 0x1f)) & 1) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141fb09c0

// @f4 0x141fb0a30
namespace f4m_141fb0a30 {
struct BitArray
{
    const uint32_t* words;
    uint64_t storageInfo;
    int32_t bitCount;
};

struct BitArrayGroup
{
    uint8_t groupData[0xc0];
    BitArray masks[3];
    uint8_t groupState[0x20];
};

struct BitArrayCollection
{
    uint64_t groupStorageInfo;
    const BitArrayGroup* groups;
};

bool* FUN_141fb0a30(const BitArrayCollection* collection, bool* result,
                   int32_t groupIndex, int32_t maskIndex)
{
    const BitArrayGroup& group = collection->groups[groupIndex];
    int32_t count = group.masks[maskIndex].bitCount;
    int32_t index = 0;
    if (count > 0)
    {
        const uint32_t* words = group.masks[maskIndex].words;
        do
        {
            bool isSet = (words[static_cast<int64_t>(index) >> 5] >> (index & 31)) & 1;
            if (isSet)
            {
                *result = true;
                return result;
            }
        } while (++index < count);
    }
    *result = false;
    return result;
}
}   // namespace f4m_141fb0a30

// @f4 0x141fb0ab0
namespace f4m_141fb0ab0 {
struct Cls_141fb0ab0 {
    uint8_t unk00[8];
    uint8_t* base;
};

extern "C" uint8_t* FUN_141fb0ab0(Cls_141fb0ab0* self, uint8_t* out, int32_t a3, int32_t a4)
{
    int64_t r11 = static_cast<int64_t>(a3) * 0x128;
    r11 += reinterpret_cast<int64_t>(self->base);
    int64_t rcx = static_cast<int64_t>(a4);
    int64_t rax = rcx + rcx * 2;
    int32_t r9d = *reinterpret_cast<int32_t*>(r11 + rax * 8 + 0xd0);
    int32_t eax = 0;
    if (r9d > 0) {
        int64_t rcx2 = rcx + rcx * 2;
        uint32_t* r11b = *reinterpret_cast<uint32_t**>(r11 + rcx2 * 8 + 0xc0);
        do {
            int64_t rdx = static_cast<int64_t>(eax);
            uint32_t ecx = static_cast<uint32_t>(eax);
            rdx >>= 5;
            ecx &= 0x1f;
            uint32_t r8d = r11b[rdx];
            r8d >>= ecx;
            if ((r8d & 1) == 0) {
                out[0] = 0;
                return out;
            }
            ++eax;
        } while (eax < r9d);
    }
    out[0] = 1;
    return out;
}
}   // namespace f4m_141fb0ab0

// @f4 0x141fb0b30
namespace f4m_141fb0b30 {
struct Bool_141fb0b30 {
    char value;
    Bool_141fb0b30(char b) : value(b) {}
};

struct Item_141fb0b30 {
    char unused0[0x120];
    char dirty;
    char unused121[7];
};

struct Table_141fb0b30 {
    void* unused0;
    Item_141fb0b30* items;
    Bool_141fb0b30 FUN_141fb0b30(int index) const;
};

// Returns, as a one-byte boolean by value, the dirty flag of item `index` of the 0x128-byte item table.
Bool_141fb0b30 Table_141fb0b30::FUN_141fb0b30(int index) const
{
    return Bool_141fb0b30(items[index].dirty);
}
}   // namespace f4m_141fb0b30

// @f4 0x141fb0bf0
namespace f4m_141fb0bf0 {
// hkArrayUtil::destruct<hclBufferUsageTracker::BufferTracker>: destroys n trackers, last first.
// src: claim signature (the specialisation for non-POD types)

class hclBufferUsageTracker
{
public:
    struct BufferTracker
    {
        ~BufferTracker();

        uint8_t unk000[0x128];
    };
};

namespace hkTrait
{
    template <int VALUE>
    struct TraitBool
    {
    };
}

class hkArrayUtil
{
public:
    template <typename T>
    static void destruct(T* t, int n, hkTrait::TraitBool<0>);
};

template <>
void hkArrayUtil::destruct<hclBufferUsageTracker::BufferTracker>(hclBufferUsageTracker::BufferTracker* t, int n,
                                                                  hkTrait::TraitBool<0>)
{
    for (int i = n - 1; i >= 0; i--)
        t[i].~BufferTracker();
}
}   // namespace f4m_141fb0bf0

// @f4 0x141fb0c70
namespace f4m_141fb0c70 {
struct Range_141fb0c70
{
    uint64_t unk00;         
    uint32_t unk08;         
    uint32_t unk0c;         
    uint32_t unk10;         
};

struct Group_141fb0c70
{
    Range_141fb0c70 ranges[4];  
};

Group_141fb0c70* FUN_141fb0c70(Group_141fb0c70* groups)
{
    int count = 3;
    int index1;
    Range_141fb0c70* range = groups[0].ranges;
    index1 = count;
    do
    {
        --index1;
        range->unk00 = 0;
        range->unk08 = 0;
        range->unk0c = 0x80000000;
        range->unk10 = 0;
        ++range;
    } while (index1 >= 0);

    int index2 = count;
    uint8_t* p = (uint8_t*)&groups[1].ranges[0].unk0c;
    do
    {
        --index2;
        *(uint64_t*)(p - 0xc) = 0;
        *(uint32_t*)(p - 4) = 0;
        *(uint32_t*)p = 0x80000000;
        *(uint32_t*)(p + 4) = 0;
        p += 0x18;
    } while (index2 >= 0);

    p = (uint8_t*)&groups[2].ranges[0].unk0c;
    do
    {
        --count;
        *(uint64_t*)(p - 0xc) = 0;
        *(uint32_t*)(p - 4) = 0;
        *(uint32_t*)p = 0x80000000;
        *(uint32_t*)(p + 4) = 0;
        p += 0x18;
    } while (count >= 0);

    return groups;
}
}   // namespace f4m_141fb0c70

// @f4 0x141fb0d00
namespace f4m_141fb0d00 {
// src: PC_PDB_2019 0x141fb0d00
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

namespace hclBufferUsageTracker
{
	class BufferTracker
	{
	public:
		~BufferTracker();

		char m_pad[296];
	};
}

template <typename T, typename A>
class hkArrayOut_141fb0d00
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut_141fb0d00();
};

// src: PC_PDB_2019 0x141fb0d00
template <typename T, typename A>
hkArrayOut_141fb0d00<T, A>::~hkArrayOut_141fb0d00()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut_141fb0d00<hclBufferUsageTracker::BufferTracker, hkContainerHeapAllocator>::~hkArrayOut_141fb0d00();
}   // namespace f4m_141fb0d00

// @f4 0x141fb0ed0
namespace f4m_141fb0ed0 {
class hclClothData;

// src: PC_PDB_2019 0x141fb0ed0
class hclBufferUsageTracker
{
    // src: Reasoned from the component read and write tracking methods.
    struct VertexMask
    {
        hkArray<hkUint32> m_words;
        int m_numBits;
    };

    struct ComponentTracker
    {
        VertexMask m_read;
        VertexMask m_written;
        VertexMask m_readBeforeWrite;
    };

    // src: PC_PDB_2019 0x141fb0da0
    struct BufferTracker
    {
        ~BufferTracker();

        // src: Reasoned from per-component vertex usage and the element stride.
        ComponentTracker m_components[4];
        unsigned int m_numVertices;
        unsigned int m_componentMask;
    };

public:
    ~hclBufferUsageTracker();

private:
    const hclClothData* m_clothData;
    hkArray<BufferTracker, hkContainerHeapAllocator> m_bufferUsage;
};

// src: PC_PDB_2019 0x141fb0ed0
hclBufferUsageTracker::~hclBufferUsageTracker()
{
}
}   // namespace f4m_141fb0ed0

// @f4 0x141fb0f60
namespace f4m_141fb0f60 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void FUN_141fb0f60(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x128);
    }
}
}   // namespace f4m_141fb0f60

// @f4 0x141fb0fd0
namespace f4m_141fb0fd0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void FUN_141fb0da0(void* p);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

void* FUN_141fb0fd0(void* p, uint32_t flags) {
    FUN_141fb0da0(p);
    if ((flags & 1) && p) {
        hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
        r->m_heap->blockFree(p, 0x128);
    }
    return p;
}
}   // namespace f4m_141fb0fd0
