// src/f4staging/f4blk_141ab0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141ab56f0
namespace f4m_141ab56f0 {
class hkStringPtr
{
public:
    hkStringPtr();
    hkStringPtr(const char* value);

private:
    const char* m_stringAndFlag;
};

namespace hkTrait
{
template <int Value>
struct TraitBool {};
}

class hkArrayUtil
{
public:
    template <class Type>
    static void construct(Type* elements, int count, hkTrait::TraitBool<0>);
};
extern const char DAT_142c4bb83[];

template <class Enum, class Storage>
class hkEnum
{
public:
    hkEnum(Enum value) : m_storage(static_cast<Storage>(value)) {}

private:
    Storage m_storage;
};

class hkxVertexDescription
{
public:
    enum DataType { TYPE_NONE = 0 };
    enum DataUsage { USAGE_NONE = 0 };

    struct ElementDecl
    {
        ElementDecl() : m_byteOffset(0), m_type(TYPE_NONE), m_usage(USAGE_NONE),
                        m_byteStride(0), m_channelID(DAT_142c4bb83) {}

        unsigned int m_byteOffset;
        hkEnum<DataType, unsigned short> m_type;
        hkEnum<DataUsage, unsigned short> m_usage;
        unsigned int m_byteStride;
        unsigned char m_numElements;
        hkStringPtr m_channelID;
    };
};

// src: PC_PDB_2019 0x141ab56f0
template <>
void hkArrayUtil::construct<hkxVertexDescription::ElementDecl>(
    hkxVertexDescription::ElementDecl* elements, int count, hkTrait::TraitBool<0>)
{
    for (int index = 0; index < count; ++index)
        new (elements + index) hkxVertexDescription::ElementDecl;
}
}   // namespace f4m_141ab56f0

// @f4 0x141ab5830
namespace f4m_141ab5830 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

// Havok's allocator interface: slot 0 is the destructor, slot 2 frees a block.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

// Each thread's allocators; heap() serves the class allocators of Havok objects.
class hkMemoryRouter {
public:
    hkMemoryAllocator& heap() { return *m_heap; }

    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }

    char m_stackAndTemp[0x58];
    hkMemoryAllocator* m_heap;

    // s_memoryRouter: the thread-local slot that holds each thread's router
    static unsigned long DAT_145b02960;
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// The reference-counted base of Havok objects; the allocated size lives in the top half of the count word.
class hkReferencedObject : public hkBaseObject {
public:
    hkReferencedObject() : m_referenceCount(1), m_memSize(0xffff) {}
    virtual ~hkReferencedObject() {}

    uint16_t m_referenceCount;
    uint16_t m_memSize;
};

// Describes the layout of the vertices in a vertex buffer.  src: PC_PDB_2019
class hkxVertexDescription {
public:
    hkxVertexDescription();
    ~hkxVertexDescription();

    char m_decls[16];
};

// A vertex buffer: the vertex data and the description of its layout.  src: PC_PDB_2019
class hkxVertexBuffer : public hkReferencedObject {
public:
    // The vertex data, one array per element type.
    class VertexData {
    public:
        VertexData();
        ~VertexData();

        char m_storage[0x68];
    };

    hkxVertexBuffer() {}

    // The class allocator: blocks go back to the heap of the calling thread's router.
    static void operator delete(void* p)
    {
        hkxVertexBuffer* object = static_cast<hkxVertexBuffer*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSize == 0xffff ? sizeof(hkxVertexBuffer) : object->m_memSize);
    }

    VertexData m_data;
    hkxVertexDescription m_desc;
};

// Constructing one here emits the class's vtable, and with it the scalar deleting destructor.
// src: PC_PDB_2019 0x141ab5830
template <class T> void ConstructInPlace(void* where) { ::new (where) T; }
template void ConstructInPlace<hkxVertexBuffer>(void*);
}   // namespace f4m_141ab5830

// @f4 0x141ab5910
namespace f4m_141ab5910 {
typedef unsigned short hkUint16;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Default-constructs n elements (the non-POD path).
    template<typename T>
    static void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // src: PC_PDB_2019 0x141ab5910
    T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1);
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkStringPtr
{
public:
    hkStringPtr(const char* s);

    const char* m_stringAndFlag;
};

template<typename ENUM, typename STORAGE>
class hkEnum
{
public:
    hkEnum(ENUM e) : m_storage(static_cast<STORAGE>(e)) {}

    STORAGE m_storage;
};

// The default channel name string (in the game's read-only data).
extern const char DAT_142c4bb83[];

class hkxVertexDescription
{
public:
    enum DataType
    {
        HKX_DT_NONE = 0
    };

    enum DataUsage
    {
        HKX_DU_NONE = 0
    };

    struct ElementDecl
    {
        ElementDecl()
            : m_byteOffset(0), m_type(HKX_DT_NONE), m_usage(HKX_DU_NONE), m_byteStride(0), m_channelID(DAT_142c4bb83)
        {
        }

        unsigned int               m_byteOffset;
        hkEnum<DataType, hkUint16>  m_type;
        hkEnum<DataUsage, hkUint16> m_usage;
        unsigned int               m_byteStride;
        unsigned char              m_numElements;
        hkStringPtr                m_channelID;
    };
};

template hkxVertexDescription::ElementDecl& hkArrayBase<hkxVertexDescription::ElementDecl>::_expandOne(hkMemoryAllocator& alloc);
}   // namespace f4m_141ab5910

// @f4 0x141ab5a00
namespace f4m_141ab5a00 {
typedef unsigned short hkUint16;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Default-constructs n elements (the non-POD path).
    template<typename T>
    static void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1);
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkStringPtr
{
public:
    hkStringPtr(const char* s);

    const char* m_stringAndFlag;
};

template<typename ENUM, typename STORAGE>
class hkEnum
{
public:
    hkEnum(ENUM e) : m_storage(static_cast<STORAGE>(e)) {}

    STORAGE m_storage;
};

// The default channel name string (in the game's read-only data).
extern const char DAT_142c4bb83[];

class hkxVertexDescription
{
public:
    enum DataType
    {
        HKX_DT_NONE = 0
    };

    enum DataUsage
    {
        HKX_DU_NONE = 0
    };

    struct ElementDecl
    {
        ElementDecl()
            : m_byteOffset(0), m_type(HKX_DT_NONE), m_usage(HKX_DU_NONE), m_byteStride(0), m_channelID(DAT_142c4bb83)
        {
        }

        unsigned int               m_byteOffset;
        hkEnum<DataType, hkUint16>  m_type;
        hkEnum<DataUsage, hkUint16> m_usage;
        unsigned int               m_byteStride;
        unsigned char              m_numElements;
        hkStringPtr                m_channelID;
    };
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return DAT_14382a4d0;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x141ab5a00
    T& expandOne()
    {
        return this->_expandOne(Allocator::get(this));
    }
};

template hkxVertexDescription::ElementDecl& hkArray<hkxVertexDescription::ElementDecl, hkContainerHeapAllocator>::expandOne();
}   // namespace f4m_141ab5a00

// @f4 0x141ab5ae0
namespace f4m_141ab5ae0 {
class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" char DAT_14382a4d0[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0);
    }
};

class hkStringPtr {
public:
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void vfn08();
    virtual void vfn10();
    virtual void deleteThis() const;

    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };

    __forceinline void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refCountAndSize), nextVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(nextVal) == 0) {
                deleteThis();
            }
        }
    }
};

template <class T>
struct hkRefPtr {
    T* m_pntr;

    __forceinline ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

template <class T>
struct hkObjArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkObjArray() {
        T* data = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            data[i].~T();
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

class hkxAttributeHolder : public hkReferencedObject {
public:
    virtual ~hkxAttributeHolder();
    uint8_t unk10[0x10];
};

class hkxMaterial : public hkxAttributeHolder {
public:
    struct TextureStage {
        hkRefPtr<hkReferencedObject> m_texture;
        uint64_t unk08;
    };

    virtual ~hkxMaterial();

    hkStringPtr m_name;
    hkObjArray<TextureStage> m_stages;
    uint8_t unk38[0x48];
    hkObjArray<hkRefPtr<hkReferencedObject> > m_subMaterials;
    hkRefPtr<hkReferencedObject> m_extraData;
    uint8_t unk98[0x30];
    hkPodArray<uint64_t> m_properties;
};

// src: PC_PDB_2019 0x141ab5ae0
hkxMaterial::~hkxMaterial() {
}
}   // namespace f4m_141ab5ae0

// @f4 0x141ab5d20
namespace f4m_141ab5d20 {
class hkxMaterial {
public:
  enum TextureType { Unknown };
  struct TextureStage {
    hkRefVariant m_texture;
    hkEnum<TextureType, int> m_usageHint;
    int m_tcoordChannel;
    bool operator<(const TextureStage &other) const {
      return m_usageHint < other.m_usageHint ||
             (m_usageHint == other.m_usageHint &&
              m_tcoordChannel < other.m_tcoordChannel);
    }
  };
  char materialHeader[40];
  hkArray<TextureStage> m_stages;
  void sortTextureStageOrder();
};

// src: PC_PDB_2019 0x141ab5d20
void hkxMaterial::sortTextureStageOrder() {
  TextureStage *stages = m_stages.begin();
  int count = m_stages.getSize();
  for (int i = 0; i < count; ++i) {
    TextureStage value = stages[i];
    int j = i;
    while (j > 0 && value < stages[j - 1]) {
      stages[j] = stages[j - 1];
      --j;
    }
    stages[j] = value;
  }
}
}   // namespace f4m_141ab5d20
