// src/f4staging/f4blk_142560000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <float.h>

// @f4 0x142563010
namespace f4m_142563010 {
extern "C" void FUN_141b10d10(BSTArrayBase* self, void* items, uint32_t destIndex, uint32_t srcIndex, uint32_t count, uint32_t itemSize);

struct Array_1405f4ce0 {
    uint32_t flags;
    uint32_t pad04;
    void* data;
    BSTArrayBase base;
};

extern "C" void FUN_142563010(Array_1405f4ce0* self, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    void* items;
    if ((self->flags & 0x80000000U) != 0) {
        items = &self->data;
    } else {
        items = self->data;
    }
    FUN_141b10d10(&self->base, items, destIndex, srcIndex, count, 4);
}
}   // namespace f4m_142563010

// @f4 0x142563060
namespace f4m_142563060 {
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseInlineRangeByMovingTailOfItemSize4_142563060(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t oldCount = entries->size;
    uint32_t remaining = oldCount - first - count;
    uint32_t moved = remaining < count ? remaining : count;
    uint32_t from = oldCount - moved;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, from, moved, 0x4);
    entries->size -= count;
}
}   // namespace f4m_142563060

// @f4 0x1425630c0
namespace f4m_1425630c0 {
// The inline-buffer block of a BSTArray: bit 31 of the first field marks the inline buffer.  src: RTTI (the functor's
// class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;
    uint32_t unused4;
    union {
        void* heap;
        char local[N];
    };
    uint32_t GetCapacity() const
    {
        return capacityAndFlag & 0x7FFFFFFF;
    }
    void* GetData()
    {
        if (capacityAndFlag & 0x80000000) {
            return local;
        }
        return heap;
    }
};

struct Array_1425630c0 : public BSTSmallArrayHeapAllocator<4>, public BSTArrayBase {
};

void FUN_141b10f40(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes an array of 4-byte items with a 4-byte inline buffer to `count` items (FUN_141b10f40).
void FUN_1425630c0(Array_1425630c0* array, uint32_t count)
{
    uint32_t capacity = array->GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<4> > functor(array);
    FUN_141b10f40(array, functor, capacity, count, 4);
}
}   // namespace f4m_1425630c0

// @f4 0x142563100
namespace f4m_142563100 {
// The part of a small-buffer array block that does not depend on the buffer size.  src: modding community (Buffout 4 PDB)
class BSTSmallArrayHeapAllocatorCore {
public:
    // BSTSmallArrayHeapAllocatorCore::Allocate  // src: modding community (Buffout 4 PDB)
    bool FUN_141b119a0(uint32_t count, uint32_t itemSize, uint32_t localSize);
    // BSTSmallArrayHeapAllocatorCore::Reallocate  // src: modding community (Buffout 4 PDB)
    bool FUN_141b11a60(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
};

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool Allocate(uint32_t count, uint32_t itemSize) { return FUN_141b119a0(count, itemSize, LocalSize); }
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize)
    {
        return FUN_141b11a60(minCount, frontCount, shiftCount, backCount, itemSize, LocalSize);
    }

    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<uint, BSTSmallArrayHeapAllocator<4>>
struct UintArraySmall4 : BSTSmallArrayHeapAllocator<4>, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool UintArraySmall4::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (GetData()) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else {
        uint32_t capacity = GetCapacity();
        if (newSize > capacity) {
            if (capacity == 0) {
                result = Allocate(newSize, 4  /* sizeof(uint) */);
            } else {
                result = Reallocate(newSize, size, 0, 0, 4  /* sizeof(uint) */);
            }
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_142563100

// @f4 0x142563220
namespace f4m_142563220 {
class DispatchInterface142563220_1a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface142563220_28 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface142563220_36 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface142563220_44 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface142563220_52 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface142563220_60 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface142563220_78 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};

uint64_t FUN_142563220(uint64_t arg1, uint64_t arg2)
{
    const float value1 = *reinterpret_cast<const float*>(arg1);
    reinterpret_cast<DispatchInterface142563220_1a*>(arg2)->Invoke(value1);
    const float value5 = *reinterpret_cast<const float*>(arg1 + 0x4);
    reinterpret_cast<DispatchInterface142563220_28*>(arg2)->Invoke(value5);
    const float value8 = *reinterpret_cast<const float*>(arg1 + 0x8);
    reinterpret_cast<DispatchInterface142563220_36*>(arg2)->Invoke(value8);
    const float value11 = *reinterpret_cast<const float*>(arg1 + 0xc);
    reinterpret_cast<DispatchInterface142563220_44*>(arg2)->Invoke(value11);
    const float value14 = *reinterpret_cast<const float*>(arg1 + 0x10);
    reinterpret_cast<DispatchInterface142563220_52*>(arg2)->Invoke(value14);
    const float value17 = *reinterpret_cast<const float*>(arg1 + 0x14);
    reinterpret_cast<DispatchInterface142563220_60*>(arg2)->Invoke(value17);
    const float value20 = *reinterpret_cast<const float*>(arg1 + 0x18);
    return reinterpret_cast<DispatchInterface142563220_78*>(arg2)->Invoke(value20);
}
}   // namespace f4m_142563220

// @f4 0x1425632b0
namespace f4m_1425632b0 {
class DispatchInterface1425632b0_19 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1425632b0_26 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1425632b0_33 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1425632b0_40 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1425632b0_4d {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1425632b0_5a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1425632b0_71 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t FUN_1425632b0(uint64_t arg1, uint64_t arg2)
{
    reinterpret_cast<DispatchInterface1425632b0_19*>(arg2)->Invoke(arg1);
    reinterpret_cast<DispatchInterface1425632b0_26*>(arg2)->Invoke(arg1 + 0x4);
    reinterpret_cast<DispatchInterface1425632b0_33*>(arg2)->Invoke(arg1 + 0x8);
    reinterpret_cast<DispatchInterface1425632b0_40*>(arg2)->Invoke(arg1 + 0xc);
    reinterpret_cast<DispatchInterface1425632b0_4d*>(arg2)->Invoke(arg1 + 0x10);
    reinterpret_cast<DispatchInterface1425632b0_5a*>(arg2)->Invoke(arg1 + 0x14);
    return reinterpret_cast<DispatchInterface1425632b0_71*>(arg2)->Invoke(arg1 + 0x18);
}
}   // namespace f4m_1425632b0

// @f4 0x142563330
namespace f4m_142563330 {
struct Member98
{
	char data[0x8];
};

struct Object
{
	volatile unsigned int u0;
	volatile unsigned int u4;
	volatile unsigned int u8;
	volatile unsigned int uc;
	volatile unsigned int u10;
	volatile unsigned int u14;
	volatile unsigned int u18;
	char pad1c[0x7c];
	Member98 k98;
};
void FUN_141b10d00(void* apThis);

Object* FUN_142563330(Object* apThis)
{
	apThis->u0 = 0x7f7fffff;
	apThis->u4 = 0x7f7fffff;
	apThis->u8 = 0x7f7fffff;
	apThis->uc = 0xff7fffff;
	apThis->u10 = 0xff7fffff;
	apThis->u14 = 0xff7fffff;
	apThis->u18 = 0x80000000;
	FUN_141b10d00(&apThis->k98);
	return apThis;
}
}   // namespace f4m_142563330

// @f4 0x142563390
namespace f4m_142563390 {
// The inline-buffer block of a BSTArray: bit 31 of the first field marks the inline buffer.  src: RTTI (the functor's
// class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;
    uint32_t unused4;
    union {
        void* heap;
        char local[N];
    };
    uint32_t GetCapacity() const
    {
        return capacityAndFlag & 0x7FFFFFFF;
    }
    void* GetData()
    {
        if (capacityAndFlag & 0x80000000) {
            return local;
        }
        return heap;
    }
};

struct Array_142563390 : public BSTSmallArrayHeapAllocator<0x78>, public BSTArrayBase {
};

void FUN_141b11be0(void* allocator);  // frees the small array's block
void FUN_141b10fc0(void* array);  // the array base's destructor

// Destroys the small-buffer array at +0x18: frees its block and empties it when it has data, then runs the base's
// destructor.
void FUN_142563390(char* object)
{
    Array_142563390* array = reinterpret_cast<Array_142563390*>(object + 0x18);
    if (array->GetData()) {
        FUN_141b11be0(array);
        array->size = 0;
    }
    FUN_141b10fc0(&array->size);
}
}   // namespace f4m_142563390

// @f4 0x1425633e0
namespace f4m_1425633e0 {
void FUN_142566140(void* target, const void* source);

// Copies the record: its six 32-bit values, then the part at +0x18 with FUN_142566140; returns the target.
uint32_t* FUN_1425633e0(uint32_t* target, const uint32_t* source)
{
    target[0] = source[0];
    target[1] = source[1];
    target[2] = source[2];
    target[3] = source[3];
    target[4] = source[4];
    target[5] = source[5];
    FUN_142566140(target + 6, source + 6);
    return target;
}
}   // namespace f4m_1425633e0

// @f4 0x142563430
namespace f4m_142563430 {
struct Arg1;
struct Object;

struct Member18_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	Member18_Arg1 k18;
};

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	Member18_Object k18;
};

void FUN_142564fc0(void*, void*, Arg1*);

Object* FUN_142563430(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u4 = apArg1->u4;
	apThis->u8 = apArg1->u8;
	apThis->uc = apArg1->uc;
	apThis->u10 = apArg1->u10;
	apThis->u14 = apArg1->u14;
	FUN_142564fc0(&apArg1->k18, &apThis->k18, apArg1);
	return apThis;
}
}   // namespace f4m_142563430

// @f4 0x142563640
namespace f4m_142563640 {
void FUN_142563670(void* object, void* first, void* second, bool flag, void* scratch);

// Calls FUN_142563670 with the flag set and a scratch buffer on the stack.
void FUN_142563640(void* object, void* first, void* second)
{
    char scratch[0x20];
    FUN_142563670(object, first, second, true, scratch);
}
}   // namespace f4m_142563640

// @f4 0x1425638f0
namespace f4m_1425638f0 {
struct Object_1425638f0 {
    float x; 
    float y; 
    float z; 
};

struct Shape_1425638f0 {
    float f00; 
    float f04; 
    float f08; 
    float f0c; 
    float f10; 
    float f14; 
    uint32_t flags; 
    uint32_t unk1c; 
    union {
        Object_1425638f0* points; 
        Object_1425638f0 inlinePoints[1]; 
    };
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
    uint32_t count; 
};

class Stream_1425638f0 {
public:
    virtual void unk00();
    virtual void unk08(float value);
    virtual void unk02();
    virtual void unk03();
    virtual void unk20(uint32_t value);
};

void FUN_1425638f0(Shape_1425638f0* shape, Stream_1425638f0* stream)
{
    stream->unk08(shape->f00);
    stream->unk08(shape->f04);
    stream->unk08(shape->f08);
    stream->unk08(shape->f0c);
    stream->unk08(shape->f10);
    stream->unk08(shape->f14);
    stream->unk20(shape->count);

    for (uint32_t i = 0; i < shape->count; ++i) {
        Object_1425638f0* points = shape->inlinePoints;
        if ((shape->flags & 0x80000000) == 0)
            points = shape->points;
        stream->unk08(points[i].x);
        stream->unk08(points[i].y);
        stream->unk08(points[i].z);
    }
}
}   // namespace f4m_1425638f0

// @f4 0x1425639f0
namespace f4m_1425639f0 {
class BSPathingStreamRead {
public:
	virtual void Reserved0();
	virtual void ReadValue(void* apValue);
	virtual void Reserved2();
	virtual void Reserved3();
	virtual void ReadCount(unsigned int& auiCount);
};

struct NiPoint3ArraySmall120 {
	unsigned int capacityAndFlag;
	union {
		NiPoint3* heapData;
		NiPoint3 inlineData[10];
	};
	bool SetSize(unsigned int auiSize);
	NiPoint3* Data() { return (capacityAndFlag & 0x80000000) ? inlineData : heapData; }
};

namespace VelocityObstacle {
struct Polygon {
	NiPoint3 BoundsMin;
	NiPoint3 BoundsMax;
	NiPoint3ArraySmall120 Vertices;
	void Read(BSPathingStreamRead& arStream);
};
}

static void ReadPoint(BSPathingStreamRead& s, NiPoint3* p)
{
	s.ReadValue(&p->x);
	s.ReadValue(&p->y);
	s.ReadValue(&p->z);
}

// src: PC_PDB_2019 0x1425639f0
void VelocityObstacle::Polygon::Read(BSPathingStreamRead& arStream)
{
	ReadPoint(arStream, &BoundsMin);
	ReadPoint(arStream, &BoundsMax);
	unsigned int uinumVerts = 0;
	arStream.ReadCount(uinumVerts);
	Vertices.SetSize(uinumVerts);
	for (unsigned int i = 0; i < uinumVerts; ++i) {
		ReadPoint(arStream, &Vertices.Data()[i]);
	}
}
}   // namespace f4m_1425639f0

// @f4 0x142563af0
namespace f4m_142563af0 {
class NiColorA
{
public:
	float r;
	float g;
	float b;
	float a;
};

class BSGeometryConstructor
{
public:
	void AddLine(const NiPoint3& akStart, const NiPoint3& akEnd, const NiColorA& akColor);
};

// An array that keeps up to uiInlineCount elements inside the object before falling back to the heap.
template <class T, uint32_t uiInlineCount>
class BSTSmallArray
{
public:
	const T& operator[](uint32_t auiIndex) const
	{
		return (bUsingInternalBuffer ? kInternalBuffer : pHeapBuffer)[auiIndex];
	}

	uint32_t uiAllocSize : 31;
	uint32_t bUsingInternalBuffer : 1;
	uint32_t uiPadding;
	union
	{
		T* pHeapBuffer;
		T kInternalBuffer[uiInlineCount];
	};
	uint32_t uiSize;
};

namespace VelocityObstacle
{
class Polygon
{
public:
	void CreateDebugGeometry(BSGeometryConstructor& arConstructor, const NiColorA& arColor) const;

	NiPoint3 BoundsMin;
	NiPoint3 BoundsMax;
	BSTSmallArray<NiPoint3, 10> Vertices;
};
}

// src: PC_PDB_2019 0x142563af0
void VelocityObstacle::Polygon::CreateDebugGeometry(BSGeometryConstructor& arConstructor, const NiColorA& arColor) const
{
	for (uint32_t uiIndex = 0; uiIndex < Vertices.uiSize - 1; ++uiIndex)
	{
		arConstructor.AddLine(Vertices[uiIndex], Vertices[uiIndex + 1], arColor);
	}
}
}   // namespace f4m_142563af0

// @f4 0x142563ba0
namespace f4m_142563ba0 {
// Returns its argument unchanged.
void* FUN_142563ba0(void* object)
{
    return object;
}
}   // namespace f4m_142563ba0

// @f4 0x142563bb0
namespace f4m_142563bb0 {
// Does nothing (an empty override or callback).
void FUN_142563bb0()
{
}
}   // namespace f4m_142563bb0

// @f4 0x142563d30
namespace f4m_142563d30 {
struct Object;
struct Localm18;

struct Object
{
	float f0;
	float f4;
	float f8;
	float fc;
	float f10;
	float f14;
	float f18;
};

struct Localm18
{
	float f0;
	float f4;
	float f8;
	char pad0c[0x4];
};

extern char DAT_143848810[];
void FUN_141ce2d00(unsigned __int64, float, void*, unsigned __int64, void*);

void FUN_142563d30(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Localm18 kLocalm18;
	FUN_141ce2d00(auiArg1, apThis->fc, apThis, auiArg2, DAT_143848810);
	float v0 = apThis->f14 + apThis->f4;
	kLocalm18.f0 = apThis->f10 + apThis->f0;
	float v1 = apThis->f18;
	kLocalm18.f4 = v0;
	float v2 = v1 + apThis->f8;
	float v3 = apThis->fc;
	kLocalm18.f8 = v2;
	FUN_141ce2d00(auiArg1, v3, &kLocalm18, auiArg2, DAT_143848810);
}
}   // namespace f4m_142563d30

// @f4 0x142563e20
namespace f4m_142563e20 {
struct Member98
{
	char data[0x8];
};

struct Object
{
	volatile unsigned int u0;
	volatile unsigned int u4;
	volatile unsigned int u8;
	volatile unsigned int uc;
	volatile unsigned int u10;
	volatile unsigned int u14;
	volatile unsigned int u18;
	char pad1c[0x7c];
	Member98 k98;
	volatile unsigned int ua0;
};
void FUN_141b10d00(void* apThis);

Object* FUN_142563e20(Object* apThis)
{
	apThis->u0 = 0x7f7fffff;
	apThis->u4 = 0x7f7fffff;
	apThis->u8 = 0x7f7fffff;
	apThis->uc = 0xff7fffff;
	apThis->u10 = 0xff7fffff;
	apThis->u14 = 0xff7fffff;
	apThis->u18 = 0x80000000;
	FUN_141b10d00(&apThis->k98);
	apThis->ua0 = 1;
	return apThis;
}
}   // namespace f4m_142563e20

// @f4 0x142563e80
namespace f4m_142563e80 {
// The inline-buffer block of a BSTArray: bit 31 of the first field marks the inline buffer.  src: RTTI (the functor's
// class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;
    uint32_t unused4;
    union {
        void* heap;
        char local[N];
    };
    uint32_t GetCapacity() const
    {
        return capacityAndFlag & 0x7FFFFFFF;
    }
    void* GetData()
    {
        if (capacityAndFlag & 0x80000000) {
            return local;
        }
        return heap;
    }
};

struct Array_142563e80 : public BSTSmallArrayHeapAllocator<0x78>, public BSTArrayBase {
};

void FUN_141b11be0(void* allocator);  // frees the small array's block
void FUN_141b10fc0(void* array);  // the array base's destructor

// Tears down the small-buffer array at +0x18: releases its block and clears its size when it holds data, then runs the
// base's destructor.
void FUN_142563e80(char* object)
{
    Array_142563e80* array = reinterpret_cast<Array_142563e80*>(object + 0x18);
    if (array->GetData()) {
        FUN_141b11be0(array);
        array->size = 0;
    }
    FUN_141b10fc0(&array->size);
}
}   // namespace f4m_142563e80

// @f4 0x142563ed0
namespace f4m_142563ed0 {
extern const float DAT_142c8951c;

namespace VelocityObstacle {

class Polygon {
public:
  struct CheckRayResult {
    float fFirstIntersection;
    float fLastIntersection;
    unsigned int uiFirstEdge;
    unsigned int uiLastEdge;
    bool bStartInside;
    bool bEndInside;
    CheckRayResult() : bStartInside(true), bEndInside(false) {}
  };
  bool GetSide(const NiPoint3 &arPointToTest) const;
  unsigned int CheckRay(const NiPoint3 &arRayStart, const NiPoint3 &arRayEnd,
                        bool abPositiveOnly, CheckRayResult &arResult) const;
  unsigned char pad_0000[0xa0];
};

class ObstaclePolygon {
public:
  Polygon PolygonData;
  unsigned int eType;
  bool IsPointInside(const NiPoint3 &arPointToTest) const;
  bool CheckVelocity(const NiPoint3 &arActorPos, const NiPoint3 &arVector,
                     float &arfRetFirstIntersection,
                     float &arfRetLastIntersection) const;
};

// src: PC_PDB_2019 0x142563ed0
bool ObstaclePolygon::CheckVelocity(const NiPoint3 &arActorPos,
                                    const NiPoint3 &arVector,
                                    float &arfRetFirstIntersection,
                                    float &arfRetLastIntersection) const {
  arfRetFirstIntersection = FLT_MAX;
  arfRetLastIntersection = FLT_MAX;
  bool bResult = true;
  if (!(arVector.x * arVector.x + arVector.y * arVector.y >= DAT_142c8951c)) {
    switch (eType) {
    case 0:
      if (IsPointInside(arActorPos)) {
        arfRetFirstIntersection = 0.0f;
        arfRetLastIntersection = FLT_MAX;
        bResult = false;
      }
      break;
    case 1:
      if (!PolygonData.GetSide(arActorPos)) {
        arfRetFirstIntersection = 0.0f;
        arfRetLastIntersection = FLT_MAX;
        bResult = false;
      }
      break;
    }
  } else {
    NiPoint3 rayEnd = arActorPos;
    rayEnd.x += arVector.x;
    rayEnd.y += arVector.y;
    rayEnd.z += arVector.z;
    Polygon::CheckRayResult result;
    unsigned int uiHit = PolygonData.CheckRay(arActorPos, rayEnd, true, result);
    arfRetFirstIntersection = result.fFirstIntersection;
    arfRetLastIntersection = result.fLastIntersection;
    switch (eType) {
    case 0:
      if (uiHit) {
        if (uiHit & 1) {
          arfRetLastIntersection = arfRetFirstIntersection;
          arfRetFirstIntersection = 0.0f;
        }
        bResult = false;
      }
      break;
    case 1:
      if (uiHit) {
        if (result.bStartInside) {
          arfRetLastIntersection = FLT_MAX;
        } else {
          arfRetLastIntersection = arfRetFirstIntersection;
          arfRetFirstIntersection = 0.0f;
        }
        bResult = false;
      } else if (!PolygonData.GetSide(arActorPos)) {
        arfRetFirstIntersection = 0.0f;
        arfRetLastIntersection = FLT_MAX;
        bResult = false;
      }
      break;
    }
  }
  return bResult;
}

} // namespace VelocityObstacle
}   // namespace f4m_142563ed0
