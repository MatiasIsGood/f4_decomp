// src/f4staging/f4blk_141fa0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <cstdint>

// @f4 0x141faa030
namespace f4m_141faa030 {
void FUN_141fa9fa0(void*, void*, int);

void FUN_141faa030(void* apArg1, void* apArg2)
{
    FUN_141fa9fa0(apArg1, apArg2, 2);
}
}   // namespace f4m_141faa030

// @f4 0x141faa050
namespace f4m_141faa050 {
void FUN_141fa9f10(void*, int);
void FUN_141fa9fa0(void*, void*, int);

void FUN_141faa050(void* apArg1, void* apArg2)
{
    FUN_141fa9f10(apArg1, 4);
    FUN_141fa9fa0(apArg1, apArg2, 4);
}
}   // namespace f4m_141faa050

// @f4 0x141faa090
namespace f4m_141faa090 {
void FUN_141fa9fa0(void* target, float* value, int count);

void FUN_141faa090(void* target, const float* source)
{
    float value = *source;
    FUN_141fa9fa0(target, &value, 4);
}
}   // namespace f4m_141faa090

// @f4 0x141faa0c0
namespace f4m_141faa0c0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
};

// The heap allocator behind hkContainerHeapAllocator (unnamed in the symbol map).
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

class hkArrayUtil {
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T, typename Allocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    const T& operator[](int i) const { return m_data[i]; }

    static void construct(T* p, int n, const T& e)
    {
        for (int i = 0; i < n; ++i)
            p[i] = e;
    }

    void pushBack(const T& t)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        construct(m_data + m_size, 1, t);
        m_size++;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkaSkeleton;
namespace hkaAnimation { enum AnimationType {}; }
template <typename E, typename S>
class hkEnum { S m_storage; };

// Writes quantized animation data into caller-owned storage.  src: PC_PDB_2019
class hkaQuantizedAnimationBuilder {
public:
    void appendData(const hkArray<unsigned char, hkContainerHeapAllocator>& data);

    hkArray<unsigned char, hkContainerHeapAllocator>& m_data;
    unsigned int& m_endian;
    const hkaSkeleton*& m_skeleton;
    hkEnum<hkaAnimation::AnimationType, int>& m_type;
};

// src: PC_PDB_2019 0x141faa0c0
void hkaQuantizedAnimationBuilder::appendData(const hkArray<unsigned char, hkContainerHeapAllocator>& data)
{
    for (int i = 0; i < data.getSize(); i++)
        m_data.pushBack(data[i]);
}
}   // namespace f4m_141faa0c0

// @f4 0x141faa160
namespace f4m_141faa160 {
extern void FUN_141fa9f10(uint64_t, uint64_t);
extern void FUN_141faa030(uint64_t, uint64_t);

void FUN_141faa160(uint64_t argument1,int64_t *argument2)
{
  int value1;

  FUN_141fa9f10((uint64_t)(argument1), (uint64_t)(2));
  value1 = 0;
  if (0 < (int)argument2[1]) {
    do {
      FUN_141faa030((uint64_t)(argument1), (uint64_t)(*argument2 + 0x10 + (int64_t)value1 * 0x20));
      value1 = value1 + 1;
    } while (value1 < (int)argument2[1]);
  }
  return;
}
}   // namespace f4m_141faa160

// @f4 0x141faa1d0
namespace f4m_141faa1d0 {
extern void FUN_141fa9f10(uint64_t, uint64_t);
extern void FUN_141faa030(uint64_t, uint64_t);

void FUN_141faa1d0(uint64_t argument1,int64_t *argument2)
{
  int value1;

  FUN_141fa9f10((uint64_t)(argument1), (uint64_t)(2));
  value1 = 0;
  if (0 < (int)argument2[1]) {
    do {
      FUN_141faa030((uint64_t)(argument1), (uint64_t)(*argument2 + 0x10 + (int64_t)value1 * 0x20));
      value1 = value1 + 1;
    } while (value1 < (int)argument2[1]);
  }
  return;
}
}   // namespace f4m_141faa1d0

// @f4 0x141faa240
namespace f4m_141faa240 {
extern void FUN_141fa9f10(uint64_t, uint64_t);
extern void FUN_141faa030(uint64_t, uint64_t);

void FUN_141faa240(uint64_t argument1,int64_t *argument2)
{
  int value1;

  FUN_141fa9f10((uint64_t)(argument1), (uint64_t)(2));
  value1 = 0;
  if (0 < (int)argument2[1]) {
    do {
      FUN_141faa030((uint64_t)(argument1), (uint64_t)(*argument2 + 0x22 + (int64_t)value1 * 0x30));
      value1 = value1 + 1;
    } while (value1 < (int)argument2[1]);
  }
  return;
}
}   // namespace f4m_141faa240

// @f4 0x141faa2b0
namespace f4m_141faa2b0 {
extern void FUN_141fa9f10(uint64_t, uint64_t);
extern void FUN_141faa030(uint64_t, uint64_t);

void FUN_141faa2b0(uint64_t argument1,int64_t *argument2)
{
  int value1;

  FUN_141fa9f10((uint64_t)(argument1), (uint64_t)(2));
  value1 = 0;
  if (0 < (int)argument2[1]) {
    do {
      FUN_141faa030((uint64_t)(argument1), (uint64_t)(*argument2 + 2 + (int64_t)value1 * 4));
      value1 = value1 + 1;
    } while (value1 < (int)argument2[1]);
  }
  return;
}
}   // namespace f4m_141faa2b0

// @f4 0x141faa320
namespace f4m_141faa320 {
struct hkContainerHeapAllocator;

class hkaQuantizedAnimationBuilder
{
public:
    struct StaticScalar
    {
        __m128 value;
        unsigned char pad10[0x10];
    };

    void appendValues(const hkArray<StaticScalar, hkContainerHeapAllocator>& data);
    void align(int alignment);
    void appendData(const float& value);
};

// src: PC_PDB_2019 0x141faa320
void hkaQuantizedAnimationBuilder::appendValues(const hkArray<StaticScalar, hkContainerHeapAllocator>& data)
{
    align(4);
    int index = 0;
    if (*(const int*)((const uint8_t*)&data + 8) > 0)
    {
        size_t offset = 0;
        do
        {
            float value;
            const StaticScalar* scalars = *(StaticScalar* const*)((const uint8_t*)&data + 0);
            __m128 scalar = scalars[index].value;
            _mm_store_ss(&value, scalar);
            appendData(value);
            ++index;
            offset += 0x20;
        } while (index < *(const int*)((const uint8_t*)&data + 8));
    }
}
}   // namespace f4m_141faa320

// @f4 0x141faa390
namespace f4m_141faa390 {
struct SourceEntry_141faa390 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct SourceList_141faa390 {
    SourceEntry_141faa390* entries;
    int count;
};

void FUN_141faa6a0(void* out, SourceEntry_141faa390* entry);
void FUN_141faa030(void* writer, void* field);

void FUN_141faa390(void* writer, SourceList_141faa390* list)
{
    for (int i = 0; i < list->count; ++i) {
        uint8_t buffer[8];
        FUN_141faa6a0(buffer, &list->entries[i]);
        FUN_141faa030(writer, buffer);
        FUN_141faa030(writer, buffer + 2);
        FUN_141faa030(writer, buffer + 4);
    }
}
}   // namespace f4m_141faa390

// @f4 0x141faa410
namespace f4m_141faa410 {
// src: PC_PDB_2019 0x141faa410
class hkSimdFloat32
{
public:
    float getReal() const { return _mm_cvtss_f32(m_real); }
    __m128 m_real;
};

struct hkContainerHeapAllocator;

template <class T, class A> class hkArray
{
public:
    int getSize() const { return m_size; }
    const T& operator[](int i) const { return m_data[i]; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkaQuantizedAnimationBuilder
{
public:
    struct DynamicScalar
    {
        hkSimdFloat32 m_minimum;
        hkSimdFloat32 m_span;
        hkSimdFloat32 m_extra;
    };
    void appendRangeMinimums(const hkArray<DynamicScalar, hkContainerHeapAllocator>& data);
    void align(int alignment);
    void appendData(const float& value);
};

void hkaQuantizedAnimationBuilder::appendRangeMinimums(const hkArray<DynamicScalar, hkContainerHeapAllocator>& data)
{
    align(4);
    for (int i = 0; i < data.getSize(); i++)
    {
        float minimum = data[i].m_minimum.getReal();
        appendData(minimum);
    }
}
}   // namespace f4m_141faa410

// @f4 0x141faa480
namespace f4m_141faa480 {
struct DynamicScalar
{
    char head[0x10];
    __m128 value;
    char tail[0x10];
};

struct hkArrayDynamicScalar
{
    DynamicScalar* data;
    int count;
};

struct hkaQuantizedAnimationBuilder
{
    void appendRangeSpans(const hkArrayDynamicScalar& data);
};

extern "C" float DAT_142c92198;
extern "C" void FUN_141fa9f10(void* self, int align);
extern "C" void FUN_141faa090(void* self, const float* value);

// src: PC_PDB_2019 0x141faa480
void hkaQuantizedAnimationBuilder::appendRangeSpans(const hkArrayDynamicScalar& data)
{
    FUN_141fa9f10(this, 4);
    float value = DAT_142c92198;
    __m128 first = _mm_load_ss(&value);
    __m128 scale = _mm_shuffle_ps(first, first, 0);
    for (int i = 0; i < data.count; ++i)
    {
        const DynamicScalar& item = data.data[i];
        value = _mm_cvtss_f32(_mm_mul_ps(item.value, scale));
        FUN_141faa090(this, &value);
    }
}
}   // namespace f4m_141faa480

// @f4 0x141faa520
namespace f4m_141faa520 {
// Havok 2014.1: hkaQuantizedAnimation.h
class hkaQuantizedAnimationBuilder
{
	public:
		struct Range
		{
			hkSimdReal m_minimum;
			hkSimdReal m_span;
		};

		struct DynamicScalar
		{
			Range m_range;
			hkUint16 m_trackElement;
			hkUint16 m_boneElement;
		};

		void appendData( const hkUint16& val );
		void appendValues( const hkArray< DynamicScalar >& data, const hkReal* base );

		static hkUint16 __cdecl quantize16( hkReal value, const Range& range );

		hkArray< hkUint8 >& m_data;
};

// src: PC_PDB_2019 0x141faa520
void hkaQuantizedAnimationBuilder::appendValues( const hkArray< DynamicScalar >& data, const hkReal* base )
{
	for ( int i = 0; i < data.getSize(); i++ )
	{
		const DynamicScalar& element = data[i];
		const hkUint16 value = quantize16( base[ element.m_trackElement ], element.m_range );
		appendData( value );
	}
}
}   // namespace f4m_141faa520

// @f4 0x141faa5a0
namespace f4m_141faa5a0 {
struct SourceEntry_141faa390;

struct IndexEntry_141faa5a0 {
    uint16_t index;
    uint16_t unk02;
};

struct IndexList_141faa5a0 {
    IndexEntry_141faa5a0* indices;
    int count;
};

struct Vertex_141faa5a0 {
    uint64_t unk00;
    uint64_t unk08;
};

struct Writer_141faa5a0;
void FUN_141faa6a0(void*,SourceEntry_141faa390*);
void FUN_141faa030(void*,void*);

void FUN_141faa5a0(Writer_141faa5a0* writer, IndexList_141faa5a0* list, Vertex_141faa5a0* vertices)
{
    for (int i = 0; i < list->count; ++i) {
        uint16_t index = list->indices[i].index;
        uint8_t buffer[8];
        FUN_141faa6a0(buffer, (SourceEntry_141faa390*)(&vertices[index]));
        FUN_141faa030((void*)writer, buffer);
        FUN_141faa030((void*)writer, buffer + 2);
        FUN_141faa030((void*)writer, buffer + 4);
    }
}
}   // namespace f4m_141faa5a0

// @f4 0x141faa640
namespace f4m_141faa640 {

class hkaSkeleton;
class hkaAnimation { public: enum AnimationType : int; };
class hkaQuantizedAnimationBuilder
{
    hkArray<hkUint8>& m_data;
    hkUint32& m_endian;
    const hkaSkeleton*& m_skeleton;
    hkEnum<hkaAnimation::AnimationType, int>& m_type;
public:
    struct Range
    {
        hkSimdFloat32 m_minimum;
        hkSimdFloat32 m_span;
    };
    static hkUint16 quantize16(float value, const Range& range);
};

// src: PC_PDB_2019 0x141faa640
hkUint16 hkaQuantizedAnimationBuilder::quantize16(float value, const Range& range)
{
    hkSimdFloat32 scaled = (hkSimdFloat32::fromFloat(value) - range.m_minimum) / range.m_span;
    scaled.mul(hkSimdFloat32::fromInt32(65535));
    hkUint16 result;
    scaled.storeSaturateUint16(&result);
    return result;
}
}   // namespace f4m_141faa640

// @f4 0x141faa6a0
namespace f4m_141faa6a0 {
void FUN_141fbf380(void*, void*);

void FUN_141faa6a0(void* apArg1, void* apArg2)
{
    FUN_141fbf380(apArg2, apArg1);
}
}   // namespace f4m_141faa6a0

// @f4 0x141faa6b0
namespace f4m_141faa6b0 {
struct Object {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int* value);
};

void* FUN_141faa6b0(Object* object, uint32_t& value)
{
    int scaled = value << 5;
    void* result = object->unknown018(&scaled);
    value = scaled / 32;
    return result;
}
}   // namespace f4m_141faa6b0

// @f4 0x141faa6f0
namespace f4m_141faa6f0 {
class hkMemoryAllocator {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void* bufAlloc(int& reqNumBytesInOut);   // src: reasoned (slot 3)

    template <class T> T* _bufAlloc(int& numElemsInOut);
};

class hkaQuantizedAnimation {
public:
    struct TrackCompressionParams {
        char d[16];   // src: reasoned
    };
};

// src: PC_PDB_2019 0x14193b610
template <class T>
T* hkMemoryAllocator::_bufAlloc(int& numElemsInOut)
{
    int numBytes = numElemsInOut * (int)sizeof(T);
    T* p = (T*)bufAlloc(numBytes);
    numElemsInOut = numBytes / (int)sizeof(T);
    return p;
}

template hkaQuantizedAnimation::TrackCompressionParams* hkMemoryAllocator::_bufAlloc<hkaQuantizedAnimation::TrackCompressionParams>(int&);
}   // namespace f4m_141faa6f0

// @f4 0x141faa740
namespace f4m_141faa740 {
struct Item16_141faa740
{
    uint8_t unk00[0x10];
};

void FUN_141fa8040(Item16_141faa740* item);

void FUN_141faa740(Item16_141faa740* items, int count)
{
    if (count <= 0)
        return;

    uint64_t remaining = (uint32_t)count;
    Item16_141faa740* current = items;
    do
    {
        if (current != 0)
            FUN_141fa8040(current);
        current = (Item16_141faa740*)((uint8_t*)current + 0x10);
        --remaining;
    } while (remaining != 0);
}
}   // namespace f4m_141faa740

// @f4 0x141faac50
namespace f4m_141faac50 {
// src: PC_PDB_2019 0x140060630 (twin 0x141faac50)

struct hkMemoryAllocator_141faac50 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141faac50 {
    uint32_t f;
};

template <typename T>
struct hkArray_141faac50 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141faac50*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141faac50<Elem_141faac50>;
}   // namespace f4m_141faac50

// @f4 0x141faacb0
namespace f4m_141faacb0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141faacb0)

struct hkMemoryAllocator_141faacb0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141faacb0 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_141faacb0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141faacb0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141faacb0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141faacb0<Elem_141faacb0>;
}   // namespace f4m_141faacb0

// @f4 0x141faad10
namespace f4m_141faad10 {
// src: PC_PDB_2019 0x140060630 (twin 0x141faad10)

struct hkMemoryAllocator_141faad10 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141faad10 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141faad10 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141faad10*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141faad10<Elem_141faad10>;
}   // namespace f4m_141faad10

// @f4 0x141faad70
namespace f4m_141faad70 {
// src: PC_PDB_2019 0x140060630 (twin 0x141faad70)

struct hkMemoryAllocator_141faad70 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141faad70 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141faad70 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141faad70*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141faad70<Elem_141faad70>;
}   // namespace f4m_141faad70

// @f4 0x141faadd0
namespace f4m_141faadd0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141faadd0)

struct hkMemoryAllocator_141faadd0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141faadd0 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141faadd0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141faadd0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141faadd0<Elem_141faadd0>;
}   // namespace f4m_141faadd0

// @f4 0x141faae30
namespace f4m_141faae30 {
// src: PC_PDB_2019 0x140060630 (twin 0x141faae30)

struct hkMemoryAllocator_141faae30 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141faae30 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141faae30 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141faae30*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141faae30<Elem_141faae30>;
}   // namespace f4m_141faae30

// @f4 0x141faaf80
namespace f4m_141faaf80 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141faaf80)

struct hkMemoryAllocator_141faaf80 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141faaf80 {
    uint32_t f;
};

template <typename T>
struct hkArrayBase_141faaf80 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141faaf80& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141faaf80<Elem_141faaf80>;
}   // namespace f4m_141faaf80

// @f4 0x141faafe0
namespace f4m_141faafe0 {
// src: PC_PDB_2019 0x141faafe0

struct hkMemoryAllocator_141faafe0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_141faafe0 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_141faafe0(hkArrayBase_141faafe0* self, hkMemoryAllocator_141faafe0* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 48u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_141faafe0
