// src/f4staging/f4blk_142030000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include <new>

// @f4 0x142038260
namespace f4m_142038260 {
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

namespace hkImage
{
    struct Descriptor
    {
        unsigned int m_imageWidth;
        unsigned int m_imageHeight;
        unsigned char m_channelInfos[16];
        int __cdecl getNumBitsPerPixel() const;
    };
}

namespace hkString
{
    void __cdecl memCpy(void* dst, const void* c, int nBytes);
}

typedef void (__cdecl *CopyRowFn)(void* dst, unsigned __int64 src, int nBytes);

template <typename T>
__forceinline T* bufAllocFor(hkMemoryAllocator& a, int& reqNumInOut)
{
    int nbytes = reqNumInOut;
    void* p = a.bufAlloc(nbytes);
    reqNumInOut = nbytes;
    return static_cast<T*>(p);
}

struct hkTgaDecoderImpl
{
    static void __cdecl flipY(unsigned char*& data, hkImage::Descriptor& textureInfo);
};

// src: PC_PDB_2019 0x142038260
void hkTgaDecoderImpl::flipY(unsigned char*& data, hkImage::Descriptor& textureInfo)
{
    if (data)
    {
        const int bytesPerLine = (textureInfo.getNumBitsPerPixel() / 8) * static_cast<int>(textureInfo.m_imageWidth);
        hkMemoryAllocator& alloc = DAT_14382a4d0;

        int n = bytesPerLine;
        unsigned char* temp = n ? bufAllocFor<unsigned char>(alloc, n) : 0;
        const int allocSize = n ? n : 0x80000000;

        unsigned char* src = data;
        const unsigned int height = textureInfo.m_imageHeight;
        const int iterations = static_cast<int>(height >> 1);
        unsigned char* dst = src + (height - 2) * static_cast<unsigned int>(bytesPerLine);

        CopyRowFn copyRow = (CopyRowFn)&hkString::memCpy;
        for (int i = 0; i < iterations; ++i)
        {
            copyRow(temp, (unsigned __int64)dst, bytesPerLine);
            copyRow(dst, (unsigned __int64)src, bytesPerLine);
            copyRow(src, (unsigned __int64)temp, bytesPerLine);
            dst -= bytesPerLine;
            src += bytesPerLine;
        }

        if (allocSize >= 0)
        {
            alloc.bufFree(temp, allocSize & 0x3fffffff);
        }
    }
}
}   // namespace f4m_142038260

// @f4 0x1420383d0
namespace f4m_1420383d0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1420383d0)

struct hkMemoryAllocator_1420383d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1420383d0 {
    uint32_t f[3];
};

template <typename T>
struct hkArray_1420383d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1420383d0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1420383d0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1420383d0<Elem_1420383d0>;
}   // namespace f4m_1420383d0

// @f4 0x142038440
namespace f4m_142038440 {
class Object_142038440 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object_142038440 DAT_14382a4d0;

struct RecordBuffer_142038440 {
    uint32_t field00;
    uint32_t unk04;
    void* data;
    uint32_t field10;
    int32_t count;
};

void FUN_142038440(RecordBuffer_142038440* buffer)
{
    int32_t count = buffer->count;
    buffer->field10 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 12;
        Object_142038440* allocator = &DAT_14382a4d0;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_142038440

// @f4 0x1420384d0
namespace f4m_1420384d0 {
// src: PC_PDB_2019 0x1420384d0

struct hkMemoryAllocator_1420384d0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_1420384d0 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_1420384d0(hkArrayBase_1420384d0* self, hkMemoryAllocator_1420384d0* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 12u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_1420384d0

// @f4 0x142038520
namespace f4m_142038520 {
// src: PC_PDB_2019 0x142038520
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

struct Quad_142038520
{
	char m_pad[12];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<Quad_142038520>;
}   // namespace f4m_142038520

// @f4 0x142038580
namespace f4m_142038580 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x142038580)

struct hkMemoryAllocator_142038580 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_142038580 {
    uint32_t f[3];
};

template <typename T>
struct hkArray_142038580 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_142038580() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_142038580*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_142038580<Elem_142038580>;
}   // namespace f4m_142038580

// @f4 0x1420385e0
namespace f4m_1420385e0 {
// addr: 0x1414b88f0
// src: reasoned

struct Elem12_1414b88f0
{
    float v[3];
};

struct Array_1414b88f0
{
    Elem12_1414b88f0* m_data;
    int m_size;
    int m_capacityAndFlags;
};

extern uint8_t DAT_14382a4d0;

void FUN_1414d7200(uint8_t& alloc, void* array, int sizeElem);

Elem12_1414b88f0* FUN_1420385e0(Array_1414b88f0* array)
{
    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff))
        FUN_1414d7200(DAT_14382a4d0, array, sizeof(Elem12_1414b88f0));
    return &array->m_data[array->m_size++];
}
}   // namespace f4m_1420385e0

// @f4 0x142038660
namespace f4m_142038660 {
// src: PC_PDB_2019 0x142038660 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

struct hkArray_hkImage_ChannelInfo_hkContainerHeapAlloc_4280
{
    hkArray_hkImage_ChannelInfo_hkContainerHeapAlloc_4280() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

namespace hkImage {
class Descriptor
{
public:
    Descriptor();

    unsigned int m_imageWidth;   // 00
    unsigned int m_imageHeight;   // 04
    hkArray_hkImage_ChannelInfo_hkContainerHeapAlloc_4280 m_channelInfos;   // 08 hkArray<hkImage::ChannelInfo,hkContainerHeapAllocator>
};
}


hkImage::Descriptor::Descriptor()
    : m_imageWidth(0), m_imageHeight(0), m_channelInfos()
{
}
}   // namespace f4m_142038660

// @f4 0x142038680
namespace f4m_142038680 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// the container heap allocator instance
extern unsigned char DAT_14382a4d0[];

struct hkContainerHeapAllocator;

template <class T, class Allocator>
struct hkArray
{
    T* m_data;
    int m_size;
    unsigned int m_capacityAndFlags;
};

class hkImage
{
public:
    struct ChannelInfo;
    struct Descriptor
    {
        Descriptor(const Descriptor& other);
        unsigned int m_imageWidth;
        unsigned int m_imageHeight;
        hkArray<ChannelInfo, hkContainerHeapAllocator> m_channelInfos;
    };
};

void FUN_142038e60(void*, void*, const hkImage::ChannelInfo*, int);

// src: PC_PDB_2019 0x142038680
hkImage::Descriptor::Descriptor(const Descriptor& other)
{
    m_imageWidth = other.m_imageWidth;
    m_imageHeight = other.m_imageHeight;
    hkArray<ChannelInfo, hkContainerHeapAllocator>* infos = &m_channelInfos;
    infos->m_capacityAndFlags = 0x80000000;
    infos->m_data = 0;
    infos->m_size = 0;
    FUN_142038e60(infos, DAT_14382a4d0, other.m_channelInfos.m_data, other.m_channelInfos.m_size);
}
}   // namespace f4m_142038680

// @f4 0x1420386d0
namespace f4m_1420386d0 {
template <typename T>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkImage
{
    struct ChannelInfo
    {
        int m_offset;       // 0
        int m_rowStride;    // 4
        int m_extra;        // 8
    };

    struct Descriptor
    {
        bool isInterleaved() const;

        unsigned int m_imageWidth;      // 0
        unsigned int m_imageHeight;     // 4
        hkArray<ChannelInfo> m_channelInfos;    // 8
    };
};

// src: PC_PDB_2019 0x1420386d0
bool hkImage::Descriptor::isInterleaved() const
{
    const int n = m_channelInfos.getSize();
    for (int i = n - 1; i >= 0; i--)
    {
        const ChannelInfo& ci = m_channelInfos[i];
        int end = ci.m_offset + ci.m_rowStride * m_imageHeight;
        for (int j = n - 1; j >= 0; j--)
        {
            if (m_channelInfos[j].m_offset >= end)
                return false;
        }
    }
    return true;
}
}   // namespace f4m_1420386d0

// @f4 0x142038750
namespace f4m_142038750 {
extern uint64_t FUN_1420386d0(void);
extern uint64_t FUN_142038830(uint64_t);

int FUN_142038750(int64_t argument1)
{
  char value1;
  int value2;
  uint8_t *value3;
  int64_t value4;
  int value5;

  value1 = (char)FUN_1420386d0();
  if (value1 == '\0') {
    return -1;
  }
  value4 = (int64_t)*(int *)(argument1 + 0x10);
  value5 = 0;
  if (0 < value4) {
    value3 = (uint8_t *)(*(int64_t *)(argument1 + 8) + 10);
    do {
      value2 = (int)FUN_142038830((uint64_t)(*value3));
      value3 = value3 + 0xc;
      value5 = value5 + value2;
      value4 = value4 + -1;
    } while (value4 != 0);
  }
  return value5 * 8;
}
}   // namespace f4m_142038750

// @f4 0x1420387c0
namespace f4m_1420387c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_1420387c0(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_1420387c0

// @f4 0x1420387e0
namespace f4m_1420387e0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_142038860(uint64_t, uint64_t);

void FUN_1420387e0(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x38));
  if (value1 == 0) {
    return;
  }
  FUN_142038860((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_1420387e0

// @f4 0x142038830
namespace f4m_142038830 {
int FUN_142038830(int mode)
{
    switch (mode)
    {
    case 0: return 1;
    case 1: return 2;
    case 2: return 4;
    case 3: return 4;
    default: return -1;
    }
}
}   // namespace f4m_142038830

// @f4 0x142038860
namespace f4m_142038860 {
// src: PC_PDB_2019 0x142038860

extern "C" {
    extern char DAT_142eae200[];   // ??_7hkDefaultImage@@6B@
}

extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

namespace hkImage
{
    struct ChannelInfo
    {
        unsigned int m_field0;   // +0x00
        unsigned int m_field4;   // +0x04
        unsigned int m_field8;   // +0x08
    };

    struct Descriptor
    {
        unsigned int m_imageWidth;    // +0x00
        unsigned int m_imageHeight;   // +0x04
        ChannelInfo* m_channelData;   // +0x08
        int m_channelSize;            // +0x10
        int m_channelCapacity;        // +0x14

        Descriptor() throw() {}
        Descriptor(const Descriptor& other) throw();
    };
}

struct hkImageBase
{
    void* m_vptr;                       // +0x00
    unsigned int m_memSizeAndRefCount;  // +0x08
    unsigned int m_pad;                 // +0x0c

    hkImageBase() throw()
    {
        m_memSizeAndRefCount = 0xffff0001;
        m_vptr = DAT_142eae200;
    }
};

struct ByteData
{
    void* m_data;              // +0x00
    int m_size;                // +0x08
    int m_capacityAndFlags;    // +0x0c

    ByteData() throw() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
};

struct hkDefaultImage : hkImageBase
{
    ByteData m_data;                    // +0x10
    hkImage::Descriptor m_descriptor;   // +0x20

    hkDefaultImage(const hkImage::Descriptor& imgInfo) throw();
};

hkDefaultImage::hkDefaultImage(const hkImage::Descriptor& imgInfo) throw()
    : m_descriptor(imgInfo)
{
    const hkImage::Descriptor& d = imgInfo;
    int maxBytes = 0;
    int n = d.m_channelSize;
    for (int i = n - 1; i >= 0; --i)
    {
        const hkImage::ChannelInfo& ch = d.m_channelData[i];
        int bytes = ch.m_field4 * d.m_imageHeight + ch.m_field0;
        if (maxBytes > bytes)
            bytes = maxBytes;
        maxBytes = bytes;
    }

    ByteData& data = m_data;
    int cap = data.m_capacityAndFlags & 0x3fffffff;
    if (cap < maxBytes)
    {
        int cap2 = cap + cap;
        int req = maxBytes;
        if (req < cap2)
            req = cap2;
        hkArrayUtil::_reserve(DAT_14382a4d0, &data, req, 1);
    }
    data.m_size = maxBytes;
}
}   // namespace f4m_142038860

// @f4 0x142038930
namespace f4m_142038930 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void FUN_142038c70(void*, void*);

void FUN_142038930(Object* apArg1, void* apArg2)
{
    FUN_142038c70(apArg2, &apArg1->m20);
}
}   // namespace f4m_142038930

// @f4 0x142038950
namespace f4m_142038950 {
// FUN_142038950: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t FUN_142038950(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_142038950

// @f4 0x142038960
namespace f4m_142038960 {
int FUN_142038960(int apArg1, int apArg2)
{
    return (apArg1 > apArg2 ? apArg1 : apArg2);
}
}   // namespace f4m_142038960

// @f4 0x142038970
namespace f4m_142038970 {
template <class ENUM, class STORAGE>
class hkEnum {
public:
    STORAGE m_storage;
};

class hkImage {
public:
    enum DataType {
        DATA_TYPE_NONE
    };
    enum UsageType {
        USAGE_TYPE_NONE
    };

    struct ChannelInfo {
        unsigned int m_offset;
        unsigned int m_pitch;
        unsigned short m_elementStride;
        hkEnum<DataType, unsigned char> m_dataType;
        hkEnum<UsageType, unsigned char> m_usage;
    };
};

namespace hkTrait {
template <bool VALUE>
struct TraitBool {};
} // namespace hkTrait

struct hkArrayUtil {
    template <typename T>
    static void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<false>) {
        for (int i = 0; i < n; ++i) {
            new (t + i) T(tcopy[i]);
        }
    }
};

// src: PC_PDB_2019 0x142038970
template void hkArrayUtil::constructWithArray<hkImage::ChannelInfo>(hkImage::ChannelInfo* t, int n,
                                                                    const hkImage::ChannelInfo* tcopy,
                                                                    hkTrait::TraitBool<false>);
}   // namespace f4m_142038970

// @f4 0x1420389b0
namespace f4m_1420389b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* FUN_1420389b0(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace f4m_1420389b0

// @f4 0x1420389d0
namespace f4m_1420389d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* FUN_1420389d0(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace f4m_1420389d0

// @f4 0x1420389f0
namespace f4m_1420389f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char DAT_142eae1c8[];

Object* FUN_1420389f0(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142eae1c8;
    return apArg1;
}
}   // namespace f4m_1420389f0

// @f4 0x142038a10
namespace f4m_142038a10 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
    uint8_t pad20[0x8];
    void* m28; // +0x28
    int m30; // +0x30
    int m34; // +0x34
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char DAT_14382a4d0[];
void FUN_1420387c0(Object*);

void FUN_142038a10(Object* apArg1)
{
    int value = apArg1->m34;
    apArg1->m30 = 0;
    if (value >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m28, ((value & 0x3fffffff) + (value & 0x3fffffff) * 2) * 4);
    }
    apArg1->m28 = 0;
    apArg1->m34 = 0x80000000;
    int value3 = (&apArg1->m1c)[0];
    apArg1->m18 = 0;
    if (value3 >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m10, value3 & 0x3fffffff);
    }
    apArg1->m10 = 0;
    apArg1->m1c = 0x80000000;
    FUN_1420387c0(apArg1);
}
}   // namespace f4m_142038a10

// @f4 0x142038aa0
namespace f4m_142038aa0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_142038aa0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_142038aa0

// @f4 0x142038ad0
namespace f4m_142038ad0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_142038ad0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_142038ad0

// @f4 0x142038b20
namespace f4m_142038b20 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_142038b20(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_142038b20

// @f4 0x142038b70
#pragma push_macro("s_alloc")
namespace f4m_142038b70 {
extern "C" unsigned char DAT_14382a4d0[];
#define s_alloc DAT_14382a4d0

namespace hkImage
{
struct ChannelInfo
{
	unsigned int m_offset;
	unsigned int m_pitch;
	unsigned int m_elementStride;
};
}

// src: PC_PDB_2019 0x142038b70
hkArray<hkImage::ChannelInfo,hkContainerHeapAllocator>& FUN_142038b70(hkArray<hkImage::ChannelInfo,hkContainerHeapAllocator>* self, hkArray<hkImage::ChannelInfo,hkContainerHeapAllocator> const* a)
{
	*self = *a;
	return *self;
}
}   // namespace f4m_142038b70
#pragma pop_macro("s_alloc")

// @f4 0x142038da0
namespace f4m_142038da0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_142038a10(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_142038da0(hkObj* self, uint32_t flags) {
    FUN_142038a10(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x38 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_142038da0

// @f4 0x142038e00
namespace f4m_142038e00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1420387c0(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_142038e00(hkObj* self, uint32_t flags) {
    FUN_1420387c0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_142038e00

// @f4 0x142038f10
namespace f4m_142038f10 {
struct HashSlot_142038f10
{
    uint32_t value;
};

struct HashTable_142038f10
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void FUN_1414d7140(HashSlot_142038f10* slot, void* key, HashTable_142038f10* table, int capacity, int mode);

HashSlot_142038f10* FUN_142038f10(HashTable_142038f10* table, HashSlot_142038f10* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(slot, key, table, capacity, 0xc);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_142038f10

// @f4 0x142038fc0
namespace f4m_142038fc0 {
// src: PC_PDB_2019 0x142038fc0

class hkMemoryAllocator;

// src: Havok (hkResult)
struct hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

namespace hkTrait
{
    template <int VALUE>
    struct TraitBool
    {
    };
}

// src: Havok (hkArrayUtil)
struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

    template <class T>
    static inline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    template <class T>
    static inline void constructWithArray(T* dst, int n, const T* src)
    {
        for (int i = 0; i < n; ++i)
            new (dst + i) T(src[i]);
    }
};

// src: Havok (hkImage)
class hkImage
{
public:
    struct ChannelInfo
    {
        int m_type;
        int m_offset;
        int m_size;
    };
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    int getSize() const { return m_size; }

    void reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n) {
            int capacity2 = 2 * capacity;
            int newCapacity = (n < capacity2) ? capacity2 : n;
            hkArrayUtil::_reserve(alloc, this, newCapacity, sizeof(T));
        }
    }

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<0>);

public:
    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

template <class T>
hkArrayBase<T>& hkArrayBase<T>::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase<T>& a, hkTrait::TraitBool<0>)
{
    const int oldSize = m_size;
    const int newSize = a.getSize();
    const int copiedSize = newSize > oldSize ? oldSize : newSize;

    reserve(alloc, newSize);
    hkArrayUtil::copy<T>(m_data, a.m_data, copiedSize);
    hkArrayUtil::constructWithArray<T>(m_data + copiedSize, newSize - copiedSize, a.m_data + copiedSize);

    m_size = newSize;
    return *this;
}

template class hkArrayBase<hkImage::ChannelInfo>;
}   // namespace f4m_142038fc0
