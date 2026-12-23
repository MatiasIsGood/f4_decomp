// src/f4staging/f4blk_141630000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"

// @f4 0x141634190
namespace f4m_141634190 {
// hkaSkeleton copy constructor (src: RTTI vtable ??_7hkaSkeleton@@6B@).
// Havok container code written out from the game: every hkArray member is
// copied with the POD or non-POD hkArray copy rules.

class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* p, int numBytes);
	virtual void* bufAlloc(int& reqNumBytesInOut);
	virtual void bufFree(void* p, int numBytes);
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator DAT_14382a4d0;

static inline hkMemoryAllocator& ContainerHeap() { return DAT_14382a4d0; }

struct hkResult { int m_enum; };

void FUN_1414d7140(hkResult* out, hkMemoryAllocator* alloc, void* array, int numElements, int sizeElem);

class hkStringPtr
{
public:
	hkStringPtr() { FUN_1414b0100(); }
	hkStringPtr(const hkStringPtr& s) { FUN_1414b0180(s); }
	~hkStringPtr() { FUN_1414b01c0(); }
	hkStringPtr& operator=(const hkStringPtr& s) { FUN_1414b0210(s); return *this; }

	void FUN_1414b0100();
	void FUN_1414b0180(const hkStringPtr& s);
	void FUN_1414b01c0();
	void FUN_1414b0210(const hkStringPtr& s);

	const char* m_stringAndFlag;
};

class hkReferencedObject
{
public:
	hkReferencedObject(const hkReferencedObject&) { m_memSizeAndRefCount = 0xffff0001; }
	virtual ~hkReferencedObject();
	virtual void unk08();
	virtual void unk10();
	virtual void deleteThisReferencedObject();

	void addReference()
	{
		if (m_memSize != 0)
		{
			long oldValue;
			long newValue;
			do
			{
				oldValue = m_refCountValue;
				newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
			} while (_InterlockedCompareExchange(&m_refCountValue, newValue, oldValue) != oldValue);
		}
	}

	void removeReference()
	{
		if (m_memSize != 0)
		{
			long oldValue;
			long newValue;
			do
			{
				oldValue = m_refCountValue;
				newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
			} while (_InterlockedCompareExchange(&m_refCountValue, newValue, oldValue) != oldValue);
			if ((uint16_t)newValue == 0)
				deleteThisReferencedObject();
		}
	}

	union
	{
		uint32_t m_memSizeAndRefCount;
		long m_refCountValue;
		struct
		{
			uint16_t m_refCount;
			uint16_t m_memSize;
		};
	};
};

template <class T>
class hkRefPtr
{
public:
	hkRefPtr(const hkRefPtr& rp)
	{
		if (rp.m_pntr)
			rp.m_pntr->addReference();
		m_pntr = rp.m_pntr;
	}
	~hkRefPtr()
	{
		if (m_pntr)
			m_pntr->removeReference();
		m_pntr = 0;
	}
	T* m_pntr;
};

class hkLocalFrame : public hkReferencedObject
{
};

class hkVector4
{
public:
	hkVector4& operator=(const hkVector4& v) { m_quad = v.m_quad; return *this; }
	__m128 m_quad;
};

class hkQuaternion
{
public:
	hkQuaternion& operator=(const hkQuaternion& q) { m_vec = q.m_vec; return *this; }
	hkVector4 m_vec;
};

struct hkQsTransform
{
	hkVector4 m_translation;
	hkQuaternion m_rotation;
	hkVector4 m_scale;
};

struct hkaBone
{
	hkaBone(const hkaBone& b) { *this = b; }
	hkaBone& operator=(const hkaBone& b)
	{
		if (this != &b)
		{
			m_name = b.m_name;
			m_lockTranslation = b.m_lockTranslation;
		}
		return *this;
	}
	hkStringPtr m_name;
	bool m_lockTranslation;
};

struct hkaSkeletonLocalFrameOnBone
{
	hkaSkeletonLocalFrameOnBone& operator=(const hkaSkeletonLocalFrameOnBone& o) { FUN_141639cb0(o); return *this; }
	void FUN_141639cb0(const hkaSkeletonLocalFrameOnBone& o);

	hkRefPtr<hkLocalFrame> m_localFrame;
	int16_t m_boneIndex;
};

struct hkaSkeletonPartition
{
	hkStringPtr m_name;
	int16_t m_startBoneIndex;
	int16_t m_numBones;
};

template <class T>
class hkArray
{
public:
	enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };

	hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

class hkaSkeleton : public hkReferencedObject
{
public:
	hkaSkeleton(const hkaSkeleton& skel);
	virtual ~hkaSkeleton();

	hkStringPtr m_name;
	hkArray<int16_t> m_parentIndices;
	hkArray<hkaBone> m_bones;
	hkArray<hkQsTransform> m_referencePose;
	hkArray<float> m_referenceFloats;
	hkArray<hkStringPtr> m_floatSlots;
	hkArray<hkaSkeletonLocalFrameOnBone> m_localFrames;
	hkArray<hkaSkeletonPartition> m_partitions;
};


hkaSkeleton::hkaSkeleton(const hkaSkeleton& skel) : hkReferencedObject(skel)
{
	m_name = skel.m_name;

	// parent indices (plain data)
	{
		hkArray<int16_t>& a = m_parentIndices;
		const hkArray<int16_t>& s = skel.m_parentIndices;
		int capacity = a.getCapacity();
		if (capacity < s.m_size)
		{
			if ((a.m_capacityAndFlags & 0x80000000) == 0)
				ContainerHeap().bufFree(a.m_data, capacity * int(sizeof(int16_t)));
			int numBytes = s.m_size * int(sizeof(int16_t));
			a.m_data = (int16_t*)ContainerHeap().bufAlloc(numBytes);
			a.m_capacityAndFlags = numBytes / int(sizeof(int16_t));
		}
		a.m_size = s.m_size;
		{
			int n = a.m_size;
			const int16_t* src = s.m_data;
			int16_t* dst = a.m_data;
			for (int i = 0; i < n; ++i)
				dst[i] = src[i];
		}
	}

	// bones
	{
		hkArray<hkaBone>& a = m_bones;
		const hkArray<hkaBone>& s = skel.m_bones;
		int oldSize = a.m_size;
		int newSize = s.m_size;
		int copiedSize = newSize;
		if (newSize > oldSize)
			copiedSize = oldSize;
		int capacity = a.getCapacity();
		if (capacity < newSize)
		{
			int cap2 = 2 * capacity;
			hkResult res;
			FUN_1414d7140(&res, &ContainerHeap(), &a, newSize < cap2 ? cap2 : newSize, sizeof(hkaBone));
		}
		{
			hkaBone* p = a.m_data + newSize;
			int n = oldSize - newSize;
			for (int i = n - 1; i >= 0; --i)
				p[i].~hkaBone();
		}
		{
			int n = copiedSize;
			const hkaBone* src = s.m_data;
			hkaBone* dst = a.m_data;
			for (int i = 0; i < n; ++i)
				dst[i] = src[i];
		}
		{
			const hkaBone* src = s.m_data + copiedSize;
			int n = newSize - copiedSize;
			hkaBone* p = a.m_data + copiedSize;
			for (int i = 0; i < n; ++i)
				new (&p[i]) hkaBone(src[i]);
		}
		a.m_size = newSize;
	}

	// reference pose (plain data)
	{
		hkArray<hkQsTransform>& a = m_referencePose;
		const hkArray<hkQsTransform>& s = skel.m_referencePose;
		int capacity = a.getCapacity();
		if (capacity < s.m_size)
		{
			if ((a.m_capacityAndFlags & 0x80000000) == 0)
				ContainerHeap().bufFree(a.m_data, capacity * int(sizeof(hkQsTransform)));
			int numBytes = s.m_size * int(sizeof(hkQsTransform));
			a.m_data = (hkQsTransform*)ContainerHeap().bufAlloc(numBytes);
			a.m_capacityAndFlags = numBytes / int(sizeof(hkQsTransform));
		}
		a.m_size = s.m_size;
		{
			int n = a.m_size;
			const hkQsTransform* src = s.m_data;
			hkQsTransform* dst = a.m_data;
			for (int i = 0; i < n; ++i)
				dst[i] = src[i];
		}
	}

	// reference floats (plain data)
	{
		hkArray<float>& a = m_referenceFloats;
		const hkArray<float>& s = skel.m_referenceFloats;
		int capacity = a.getCapacity();
		if (capacity < s.m_size)
		{
			if ((a.m_capacityAndFlags & 0x80000000) == 0)
				ContainerHeap().bufFree(a.m_data, capacity * int(sizeof(float)));
			int numBytes = s.m_size * int(sizeof(float));
			a.m_data = (float*)ContainerHeap().bufAlloc(numBytes);
			a.m_capacityAndFlags = numBytes / int(sizeof(float));
		}
		a.m_size = s.m_size;
		{
			int n = a.m_size;
			const float* src = s.m_data;
			float* dst = a.m_data;
			for (int i = 0; i < n; ++i)
				dst[i] = src[i];
		}
	}

	// float slot names
	{
		hkArray<hkStringPtr>& a = m_floatSlots;
		const hkArray<hkStringPtr>& s = skel.m_floatSlots;
		int oldSize = a.m_size;
		int newSize = s.m_size;
		int copiedSize = newSize > oldSize ? oldSize : newSize;
		int capacity = a.getCapacity();
		if (capacity < newSize)
		{
			int cap2 = 2 * capacity;
			hkResult res;
			FUN_1414d7140(&res, &ContainerHeap(), &a, newSize < cap2 ? cap2 : newSize, sizeof(hkStringPtr));
		}
		{
			hkStringPtr* p = a.m_data + newSize;
			int n = oldSize - newSize;
			for (int i = n - 1; i >= 0; --i)
				p[i].~hkStringPtr();
		}
		{
			int n = copiedSize;
			const hkStringPtr* src = s.m_data;
			hkStringPtr* dst = a.m_data;
			for (int i = 0; i < n; ++i)
				dst[i] = src[i];
		}
		{
			const hkStringPtr* src = s.m_data + copiedSize;
			hkStringPtr* p = a.m_data + copiedSize;
			int n = newSize - copiedSize;
			for (int i = 0; i < n; ++i)
				new (&p[i]) hkStringPtr(src[i]);
		}
		a.m_size = newSize;
	}

	// local frames
	{
		hkArray<hkaSkeletonLocalFrameOnBone>& a = m_localFrames;
		const hkArray<hkaSkeletonLocalFrameOnBone>& s = skel.m_localFrames;
		int oldSize = a.m_size;
		int newSize = s.m_size;
		int copiedSize = newSize > oldSize ? oldSize : newSize;
		int capacity = a.getCapacity();
		if (capacity < newSize)
		{
			int cap2 = 2 * capacity;
			hkResult res;
			FUN_1414d7140(&res, &ContainerHeap(), &a, newSize < cap2 ? cap2 : newSize, sizeof(hkaSkeletonLocalFrameOnBone));
		}
		{
			hkaSkeletonLocalFrameOnBone* p = a.m_data + newSize;
			int n = oldSize - newSize;
			for (int i = n - 1; i >= 0; --i)
				p[i].~hkaSkeletonLocalFrameOnBone();
		}
		{
			int n = copiedSize;
			const hkaSkeletonLocalFrameOnBone* src = s.m_data;
			hkaSkeletonLocalFrameOnBone* dst = a.m_data;
			for (int i = 0; i < n; ++i)
				dst[i] = src[i];
		}
		{
			const hkaSkeletonLocalFrameOnBone* src = s.m_data + copiedSize;
			int n = newSize - copiedSize;
			hkaSkeletonLocalFrameOnBone* p = a.m_data + copiedSize;
			for (int i = 0; i < n; ++i)
				new (&p[i]) hkaSkeletonLocalFrameOnBone(src[i]);
		}
		a.m_size = newSize;
	}

	// partitions
	{
		hkArray<hkaSkeletonPartition>& a = m_partitions;
		const hkArray<hkaSkeletonPartition>& s = skel.m_partitions;
		int oldSize = a.m_size;
		int newSize = s.m_size;
		int copiedSize = newSize > oldSize ? oldSize : newSize;
		int capacity = a.getCapacity();
		if (capacity < newSize)
		{
			int cap2 = 2 * capacity;
			hkResult res;
			FUN_1414d7140(&res, &ContainerHeap(), &a, newSize < cap2 ? cap2 : newSize, sizeof(hkaSkeletonPartition));
		}
		{
			hkaSkeletonPartition* p = a.m_data + newSize;
			int n = oldSize - newSize;
			for (int i = n - 1; i >= 0; --i)
				p[i].~hkaSkeletonPartition();
		}
		{
			int n = copiedSize;
			const hkaSkeletonPartition* src = s.m_data;
			hkaSkeletonPartition* dst = a.m_data;
			for (int i = 0; i < n; ++i)
				dst[i] = src[i];
		}
		{
			const hkaSkeletonPartition* src = s.m_data + copiedSize;
			int n = newSize - copiedSize;
			hkaSkeletonPartition* p = a.m_data + copiedSize;
			for (int i = 0; i < n; ++i)
				new (&p[i]) hkaSkeletonPartition(src[i]);
		}
		a.m_size = newSize;
	}
}
}   // namespace f4m_141634190

// @f4 0x141634e60
namespace f4m_141634e60 {
// An interned string.  src: RTTI / modding community
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

// A 72-byte record with four strings.
struct StringRecord {
    uint64_t unk00;
    BSFixedString unk08;
    uint64_t unk10;
    BSFixedString unk18;
    uint64_t unk20;
    BSFixedString unk28;
    BSFixedString unk30;
    uint64_t unk38;
    uint64_t unk40;
};

// The block of a BSScrapArray, taken from a scrap heap.  src: modding community
struct BSScrapArrayAllocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

void FUN_141b114b0(BSScrapArrayAllocator* allocator);
void FUN_141b10fc0(BSTArrayBase* base);

// A scrap-heap array of string records.  src: modding community (BSScrapArray)
struct StringRecordArray : BSScrapArrayAllocator, BSTArrayBase {
    ~StringRecordArray();
};

// src: reasoned name (the destructor of a BSScrapArray of these records)
// Destroys every record, returns the block to the scrap heap and empties the array.
StringRecordArray::~StringRecordArray()
{
    if (data) {
        StringRecord* records = static_cast<StringRecord*>(data);
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            records[i].~StringRecord();
        }
        FUN_141b114b0(this);
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_141634e60

// @f4 0x141634ef0
namespace f4m_141634ef0 {
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

struct NamePair {
    BSFixedString first;
    BSFixedString second;
    uint64_t unk10;
};

struct ScrapAllocator;
void FUN_141b114b0(ScrapAllocator* allocator);
void FUN_141b10fc0(BSTArrayBase* base);

struct NamePairArray {
    void FUN_141634ef0();

    void* heap;
    NamePair* data;
    uint32_t capacity;
    uint32_t unk14;
    BSTArrayBase base;
};

// Destroys every pair and releases the storage.
void NamePairArray::FUN_141634ef0() {
    NamePair* items = data;
    if (items) {
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~NamePair();
        }
        FUN_141b114b0(reinterpret_cast<ScrapAllocator*>(this));
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_141634ef0
