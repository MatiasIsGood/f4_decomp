// src/f4staging/f4blk_1424c0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include <DirectXMath.h>
#include <xmmintrin.h>

// @f4 0x1424c4040
namespace f4m_1424c4040 {
struct Item_1424c4040 {
    uint8_t unk00[0x24];
};

struct Arr_1424c4040 {
    Item_1424c4040* data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

Item_1424c4040** FUN_1424c4040(Arr_1424c4040* arr, Item_1424c4040** out, Item_1424c4040** pos) {
    uint32_t size = arr->base.size;
    intptr_t idx = *pos - arr->data;
    uint32_t moveCount = 1;
    if (size - (uint32_t)idx - 1 < moveCount) {
        moveCount = size - (uint32_t)idx - 1;
    }
    arr->base.MoveItems(arr->data, (uint32_t)idx, size - moveCount, moveCount, sizeof(Item_1424c4040));
    arr->base.size--;
    if (arr->base.size == 0) {
        *out = 0;
    } else {
        *out = &arr->data[(uint32_t)idx];
    }
    return out;
}
}   // namespace f4m_1424c4040

// @f4 0x1424c40f0
namespace f4m_1424c40f0 {
struct Record;
struct RecordArray
{
    Record* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

int FUN_141b10d10(uint32_t* count, Record* buffer, uint32_t destinationIndex,
                    uint32_t sourceIndex, uint32_t moveCount, uint32_t elementSize);

void FUN_1424c40f0(RecordArray* array, uint32_t first, uint32_t removeCount)
{
    const uint32_t count = array->count;
    const uint32_t trailing = count - first - removeCount;
    const uint32_t moveCount = trailing < removeCount ? trailing : removeCount;
    FUN_141b10d10(&array->count, array->entries, first, count - moveCount, moveCount, 36);
    array->count -= removeCount;
}
}   // namespace f4m_1424c40f0

// @f4 0x1424c4150
namespace f4m_1424c4150 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_1424c4150(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_1424c4150(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 56);
}
}   // namespace f4m_1424c4150

// @f4 0x1424c41d0
namespace f4m_1424c41d0 {
// A place on the navmesh: 48 bytes with an out-of-line destructor (size and destructor from the PDB
// class facts). Its fields are left opaque here because their types are not in the shared headers.
// src: PC_PDB_2019 0x1424891c0
class BSPathingLocation {
public:
	~BSPathingLocation();

private:
	unsigned char pData[0x30];
};

// One start point of a path request: 56 bytes, a location at offset 0 followed by 8 more bytes (the
// element stride shows 56 bytes and that the location's destructor runs when an element is destroyed;
// what the last 8 bytes hold, and the member names, are inferred).
class BSPathingStart {
public:
	BSPathingLocation kLocation;
	unsigned char unknownTail[8];
};

// The heap allocator's grow functions (BSTArrayHeapAllocator::Allocate and ::Reallocate); the shared
// header does not declare them yet, so they are called as free functions taking the allocator.
bool FUN_141b10ff0(BSTArrayHeapAllocator* apAllocator, uint32_t auiCount, uint32_t auiItemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* apAllocator, uint32_t auiMinCount, uint32_t auiFrontCount,
	uint32_t auiShiftCount, uint32_t auiBackCount, uint32_t auiItemSize);

// A growable array: the allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x1424c41d0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	bool SetSize(uint32_t aiNewSize);

private:
	void ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount);

	// DestructItems(aiStartIndex, aiCount): runs the destructor of aiCount elements from aiStartIndex.
	// Its code is shared with an identical copy whose name is bound elsewhere, so it is called by
	// its placeholder name.
	void FUN_1411f5480(uint32_t aiStartIndex, uint32_t aiCount);
};

typedef BSTArray<BSPathingStart, BSTArrayHeapAllocator> BSPathingStartArray;

// Resizes the array to aiNewSize elements: growing allocates or reallocates the block and
// default-constructs the new elements, shrinking destroys the extra ones. Returns false
// only when the block could not grow.
// src: PC_PDB_2019 0x1424c41d0
template <>
bool BSPathingStartArray::SetSize(uint32_t aiNewSize)
{
	bool bResult = true;
	if (aiNewSize == 0) {
		BSPathingStart* pItems = static_cast<BSPathingStart*>(data);
		if (pItems) {
			const uint32_t uiCount = size;
			for (uint32_t i = 0; i < uiCount; ++i) {
				pItems[i].~BSPathingStart();
			}
			size = 0;
		}
	} else if (aiNewSize == size) {
		bResult = true;
	} else if (aiNewSize > capacity) {
		if (capacity == 0) {
			bResult = FUN_141b10ff0(this, aiNewSize, sizeof(BSPathingStart));
		} else {
			bResult = FUN_141b11070(this, aiNewSize, size, 0, 0, sizeof(BSPathingStart));
		}
		if (bResult) {
			ConstructDefaultItems(size, aiNewSize - size);
		}
	} else if (aiNewSize < size) {
		FUN_1411f5480(aiNewSize, size - aiNewSize);
	} else {
		ConstructDefaultItems(size, aiNewSize - size);
	}
	if (bResult) {
		size = aiNewSize;
	}
	return bResult;
}
}   // namespace f4m_1424c41d0

// @f4 0x1424c42c0
namespace f4m_1424c42c0 {
class Listener;

class Source {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual uint32_t GetID();
    virtual void Attach(Listener* listener);
};

class Listener {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void SetID(uint32_t id);

    bool FUN_1424c42c0(Source** source);
};

// Binds to the source (or clears the id).
bool Listener::FUN_1424c42c0(Source** source) {
    if (*source) {
        uint32_t id = (*source)->GetID();
        SetID(id);
        (*source)->Attach(this);
    } else {
        SetID(0);
    }
    return true;
}
}   // namespace f4m_1424c42c0

// @f4 0x1424c4370
namespace f4m_1424c4370 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-2 (kylechoidev)

namespace BSNavmeshMath
{
class OrientedBoundingBox
{
public:
	bool Contains(NiPoint3 const& arPoint) const;

	NiTransform Transform;
	NiPoint3 MinLocalPos;
	NiPoint3 MaxLocalPos;
};
}

// Q14: Inlined NiPoint3A with 16-byte alignment and SIMD operators
// (shared NiPoint3A.h lacks align(16) and NiTransform.h declares Invert and operator* out of line).
struct __declspec(align(16)) OBB_AlignedPoint3 : public NiPoint3
{
	OBB_AlignedPoint3() {}
	OBB_AlignedPoint3(const NiPoint3& akPt) { x = akPt.x; y = akPt.y; z = akPt.z; }
	OBB_AlignedPoint3(float afX, float afY, float afZ) { x = afX; y = afY; z = afZ; }
	OBB_AlignedPoint3(const __m128& akVec) { *reinterpret_cast<__m128*>(this) = akVec; }

	OBB_AlignedPoint3 operator+(const OBB_AlignedPoint3& akOther) const
	{
		return OBB_AlignedPoint3(_mm_add_ps(*reinterpret_cast<const __m128*>(this), *reinterpret_cast<const __m128*>(&akOther)));
	}

	OBB_AlignedPoint3 operator*(float afScale) const
	{
		return OBB_AlignedPoint3(_mm_mul_ps(_mm_load_ps(&x), _mm_set_ps1(afScale)));
	}

	unsigned char pad_000c[0x4];
};

static inline void InvertTransform(const NiTransform& akSrc, NiTransform& arDest)
{
	using namespace DirectX;

	XMMATRIX mRotation(
		_mm_load_ps(akSrc.m_Rotate.m_pEntry[0].m_pt),
		_mm_load_ps(akSrc.m_Rotate.m_pEntry[1].m_pt),
		_mm_load_ps(akSrc.m_Rotate.m_pEntry[2].m_pt),
		g_XMIdentityR3.v);
	XMMATRIX mInverseRotation;

	// Q14: DirectX::XMMatrixTranspose expanded with vTranslateScale before vTemp4 and dead r[3] write.
	XMVECTOR vTemp1 = _mm_shuffle_ps(mRotation.r[0], mRotation.r[1], _MM_SHUFFLE(1, 0, 1, 0));
	XMVECTOR vTemp3 = _mm_shuffle_ps(mRotation.r[0], mRotation.r[1], _MM_SHUFFLE(3, 2, 3, 2));
	XMVECTOR vTemp2 = _mm_shuffle_ps(mRotation.r[2], mRotation.r[3], _MM_SHUFFLE(1, 0, 1, 0));
	XMVECTOR vTranslateScale = _mm_load_ps(&akSrc.m_Translate.x);
	XMVECTOR vTemp4 = _mm_shuffle_ps(mRotation.r[2], mRotation.r[3], _MM_SHUFFLE(3, 2, 3, 2));

	mInverseRotation.r[0] = _mm_shuffle_ps(vTemp1, vTemp2, _MM_SHUFFLE(2, 0, 2, 0));
	mInverseRotation.r[1] = _mm_shuffle_ps(vTemp1, vTemp2, _MM_SHUFFLE(3, 1, 3, 1));
	mInverseRotation.r[2] = _mm_shuffle_ps(vTemp3, vTemp4, _MM_SHUFFLE(2, 0, 2, 0));
	mInverseRotation.r[3] = _mm_shuffle_ps(vTemp3, vTemp4, _MM_SHUFFLE(3, 1, 3, 1));

	XMVECTOR vInvScale = XMVectorReciprocal(XMVectorSplatW(vTranslateScale));
	XMVECTOR vNegTranslate = XMVectorNegate(vTranslateScale);

	_mm_store_ps(arDest.m_Rotate.m_pEntry[0].m_pt, mInverseRotation.r[0]);
	_mm_store_ps(arDest.m_Rotate.m_pEntry[1].m_pt, mInverseRotation.r[1]);
	_mm_store_ps(arDest.m_Rotate.m_pEntry[2].m_pt, mInverseRotation.r[2]);

	XMVECTOR vRotatedTranslate =
		XMVectorSplatX(vNegTranslate) * mInverseRotation.r[0] +
		XMVectorSplatY(vNegTranslate) * mInverseRotation.r[1] +
		XMVectorSplatZ(vNegTranslate) * mInverseRotation.r[2];
	XMVECTOR vInvTranslate = XMVectorMultiply(vRotatedTranslate, vInvScale);

	XMVECTOR vSwapped = _mm_shuffle_ps(vInvTranslate, vInvTranslate, _MM_SHUFFLE(0, 2, 1, 3));
	vSwapped = _mm_move_ss(vSwapped, vInvScale);
	_mm_store_ps(&arDest.m_Translate.x, _mm_shuffle_ps(vSwapped, vSwapped, _MM_SHUFFLE(0, 2, 1, 3)));
}

static inline OBB_AlignedPoint3 TransformPoint(const NiTransform& akXF, const NiPoint3& akPoint)
{
	return OBB_AlignedPoint3(
		akXF.m_Rotate.m_pEntry[0].v.x * akPoint.x +
			akXF.m_Rotate.m_pEntry[1].v.x * akPoint.y +
			akXF.m_Rotate.m_pEntry[2].v.x * akPoint.z,
		akXF.m_Rotate.m_pEntry[0].v.y * akPoint.x +
			akXF.m_Rotate.m_pEntry[1].v.y * akPoint.y +
			akXF.m_Rotate.m_pEntry[2].v.y * akPoint.z,
		akXF.m_Rotate.m_pEntry[0].v.z * akPoint.x +
			akXF.m_Rotate.m_pEntry[1].v.z * akPoint.y +
			akXF.m_Rotate.m_pEntry[2].v.z * akPoint.z) *
		akXF.m_fScale +
		OBB_AlignedPoint3(akXF.m_Translate);
}

// src: PC_PDB_2019 0x1424c4370
bool BSNavmeshMath::OrientedBoundingBox::Contains(NiPoint3 const& arPoint) const
{
	NiTransform inverseXF;
	inverseXF.m_fScale = 1.0f;
	InvertTransform(Transform, inverseXF);

	OBB_AlignedPoint3 localPos = TransformPoint(inverseXF, arPoint);
	return localPos.x >= MinLocalPos.x && !(localPos.x > MaxLocalPos.x) &&
	       localPos.y >= MinLocalPos.y && !(localPos.y > MaxLocalPos.y) &&
	       localPos.z >= MinLocalPos.z && !(localPos.z > MaxLocalPos.z);
}
}   // namespace f4m_1424c4370

// @f4 0x1424c4a60
namespace f4m_1424c4a60 {
class NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(__m128 v) { _mm_store_ps(&x, v); }

    __m128 Get() const { return _mm_load_ps(&x); }

    NiPoint3A operator-(const NiPoint3A& o) const { return NiPoint3A(_mm_sub_ps(Get(), o.Get())); }
    NiPoint3A operator+(const NiPoint3A& o) const { return NiPoint3A(_mm_add_ps(Get(), o.Get())); }
    NiPoint3A operator*(float s) const { return NiPoint3A(_mm_mul_ps(Get(), _mm_set1_ps(s))); }
    float Dot(const NiPoint3A& o) const
    {
        __m128 m = _mm_mul_ps(Get(), o.Get());
        __m128 t = _mm_shuffle_ps(m, m, 0x99);
        m = _mm_add_ss(m, t);
        t = _mm_shuffle_ps(t, t, 0x55);
        m = _mm_add_ss(m, t);
        return _mm_cvtss_f32(m);
    }
    float SqrLength() const { return Dot(*this); }
};

class BSNavmeshMath
{
public:
    static float SqrDistanceFromLine(const NiPoint3A& arPointC, const NiPoint3A& arLineStartC, const NiPoint3A& arSlopeC);
};

// src: PC_PDB_2019 0x1424c4a60
float BSNavmeshMath::SqrDistanceFromLine(const NiPoint3A& arPointC, const NiPoint3A& arLineStartC, const NiPoint3A& arSlopeC)
{
    float num = (arPointC - arLineStartC).Dot(arSlopeC);
    float den = arSlopeC.Dot(arSlopeC);
    float t = num / den;
    NiPoint3A d = arPointC - (arSlopeC * t + arLineStartC);
    return d.Dot(d);
}
}   // namespace f4m_1424c4a60

// @f4 0x1424c4d60
namespace f4m_1424c4d60 {
class BSNavmeshMath
{
public:
    static float GetInnerAngle(const NiPoint3& aVertex, const NiPoint3& aV1, const NiPoint3& aV2);   // degrees
    static float GetTriangleSmallestAngle(const NiPoint3& aV0, const NiPoint3& aV1, const NiPoint3& aV2);
};

// BSNavmeshMath::GetTriangleSmallestAngle: the smallest inner angle of the triangle in degrees (0 for a degenerate
// one). The third angle is only measured when 180 minus the other two says it may be the smallest.
// src: PC_PDB_2019 0x1424c4d60
float BSNavmeshMath::GetTriangleSmallestAngle(const NiPoint3& aV0, const NiPoint3& aV1, const NiPoint3& aV2)
{
    float fAngle0 = GetInnerAngle(aV0, aV1, aV2);
    float fSmallest = fAngle0;
    float fAngle1 = GetInnerAngle(aV1, aV0, aV2);
    float fSum = fAngle0 + fAngle1;
    if (fSum >= 180.0f)
        return 0.0f;

    float fAngle2 = 180.0f - fSum;
    if (!(fAngle1 >= fSmallest))
        fSmallest = fAngle1;
    if (!(fAngle2 >= fSmallest))
        fSmallest = GetInnerAngle(aV2, aV1, aV0);
    return fSmallest;
}
}   // namespace f4m_1424c4d60
