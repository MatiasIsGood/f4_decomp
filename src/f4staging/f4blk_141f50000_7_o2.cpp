// src/f4staging/f4blk_141f50000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141f57e40
namespace f4m_141f57e40 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
};

extern unsigned char DAT_142ea36e8[];
void FUN_1414b01b0(void*, int);
void FUN_141f56e30(void*, int);

void* FUN_141f57e40(Object* apArg1, int apArg2)
{
    FUN_141f56e30(apArg1, apArg2);
    apArg1->m0 = DAT_142ea36e8;
    FUN_1414b01b0(&apArg1->m50, apArg2);
    return apArg1;
}
}   // namespace f4m_141f57e40

// @f4 0x141f57e80
namespace f4m_141f57e80 {
// src: PC_PDB_2019 0x141f57e80
class hkStorageSkinnedMeshShape {
public:
    virtual int getNumBoneSections() const;
};

int hkStorageSkinnedMeshShape::getNumBoneSections() const
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x38);
}
}   // namespace f4m_141f57e80

// @f4 0x141f57e90
namespace f4m_141f57e90 {
extern void FUN_141f58e20(uint64_t, uint64_t);

void FUN_141f57e90(int64_t argument1,int argument2,uint64_t argument3)
{
  FUN_141f58e20((uint64_t)(argument3), (uint64_t)((int64_t)argument2 * 0x10 + *(int64_t *)(argument1 + 0x30)));
  return;
}
}   // namespace f4m_141f57e90

// @f4 0x141f57eb0
namespace f4m_141f57eb0 {
// src: PC_PDB_2019 0x141f57eb0

class hkStringPtr
{
public:
    void* m_stringAndFlag;
};

template <typename T>
class hkArray
{
public:
    T& operator[](int index) const { return m_data[index]; }

private:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, int MaxValue, typename Discriminant>
struct hkHandle
{
    T m_value;
};

class hkSkinnedMeshShape
{
public:
    struct BoneSet
    {
        unsigned short m_boneBufferOffset;
        unsigned short m_numBones;
    };

    struct BoneSetIdDiscriminant
    {
    };

    struct BoneSection
    {
    };

    struct Part
    {
    };

    virtual ~hkSkinnedMeshShape();

private:
    unsigned __int64 m_reserved;
};

class hkStorageSkinnedMeshShape : public hkSkinnedMeshShape
{
public:
    virtual void getBoneSet(hkHandle<unsigned short, 65535, BoneSetIdDiscriminant> boneSetId,
                            BoneSet& boneSetOut) const;

private:
    hkArray<short> m_bonesBuffer;
    hkArray<BoneSet> m_boneSets;
    hkArray<BoneSection> m_boneSections;
    hkArray<Part> m_parts;
    hkStringPtr m_name;
};

void hkStorageSkinnedMeshShape::getBoneSet(hkHandle<unsigned short, 65535, BoneSetIdDiscriminant> boneSetId,
                                           BoneSet& boneSetOut) const
{
    boneSetOut = m_boneSets[boneSetId.m_value];
}
}   // namespace f4m_141f57eb0

// @f4 0x141f57ed0
namespace f4m_141f57ed0 {
class hkMeshShape;

// Havok 2014.1 hkSkinnedMeshShape.h
class hkSkinnedMeshShape : public hkReferencedObject
{
	public:

		struct BoneSetIdDiscriminant;
		typedef hkHandle<hkUint16, 0xFFFF, BoneSetIdDiscriminant> BoneSetId;

		struct BoneSet
		{
			hkUint16 m_boneBufferOffset;
			hkUint16 m_numBones;
		};

		struct BoneSection
		{
			hkRefPtr<hkMeshShape> m_meshBuffer;
			BoneSetId m_startBoneSetId;
			hkInt16 m_numBoneSets;
		};

		struct Part
		{
			int m_startVertex;
			int m_numVertices;
			int m_startIndex;
			int m_numIndices;
			BoneSetId m_boneSetId;
			hkUint16 m_meshSectionIndex;
			hkVector4 m_boundingSphere;
		};

		virtual void getBoneSetBones(BoneSetId boneSetId, hkArray<hkInt16>& bonesOut) const = 0;
};

// Havok 2014.1 hkSkinnedMeshShape.h
class hkStorageSkinnedMeshShape : public hkSkinnedMeshShape
{
	public:

		virtual void getBoneSetBones(BoneSetId boneSetId, hkArray<hkInt16>& bonesOut) const;

	protected:

		hkArray<hkInt16> m_bonesBuffer;
		hkArray<BoneSet> m_boneSets;
		hkArray<BoneSection> m_boneSections;
		hkArray<Part> m_parts;
};

// src: PC_PDB_2019 0x141f57ed0
void hkStorageSkinnedMeshShape::getBoneSetBones(BoneSetId boneSetId, hkArray<hkInt16>& bonesOut) const
{
	const BoneSet& boneSet = m_boneSets[boneSetId.value()];
	bonesOut.setSize(0);
	bonesOut.append(&m_bonesBuffer[boneSet.m_boneBufferOffset], boneSet.m_numBones);
}
}   // namespace f4m_141f57ed0

// @f4 0x141f57f60
namespace f4m_141f57f60 {
// src: PC_PDB_2019 0x141f57f60
class hkStorageSkinnedMeshShape {
public:
    virtual int getNumParts() const;
};

int hkStorageSkinnedMeshShape::getNumParts() const
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x48);
}
}   // namespace f4m_141f57f60

// @f4 0x141f57f70
namespace f4m_141f57f70 {
struct Object_141f57f70
{
    uint32_t unk00;      
    uint32_t unk04;      
    uint32_t unk08;      
    uint32_t unk0c;      
    uint16_t unk10;      
    uint16_t unk12;      
    uint8_t unk14;       
    uint8_t unk15;       
    uint8_t unk16;       
    uint8_t unk17;       
    uint8_t unk18;       
    uint8_t unk19;       
    uint8_t unk1a;       
    uint8_t unk1b;       
    uint8_t unk1c;       
    uint8_t unk1d;       
    uint8_t unk1e;       
    uint8_t unk1f;       
    uint8_t unk20[16];   
};

struct Container_141f57f70
{
    uint8_t unk00[0x40];
    Object_141f57f70* entries;   
};

void FUN_141f57f70(Container_141f57f70* container, int index, Object_141f57f70* out)
{
    Object_141f57f70* entry = &container->entries[index];
    out->unk00 = entry->unk00;
    out->unk04 = entry->unk04;
    out->unk08 = entry->unk08;
    out->unk0c = entry->unk0c;
    out->unk10 = entry->unk10;
    out->unk12 = entry->unk12;
    __m128 vec = _mm_load_ps((const float*)&entry->unk20[0]);
    _mm_store_ps((float*)&out->unk20[0], vec);
}
}   // namespace f4m_141f57f70

// @f4 0x141f57fc0
namespace f4m_141f57fc0 {
struct Container_141f57fc0
{
    uint8_t unk00[0x40];
    void* items;        
    int32_t count;      
};

void FUN_141f583f0(void* items, int32_t index, int32_t count, void* callback);

void FUN_141f59850();

void FUN_141f57fc0(Container_141f57fc0* container)
{
    int32_t count = container->count;
    if (count <= 1)
        return;

    FUN_141f583f0(container->items, 0, count - 1, (void*)&FUN_141f59850);
}
}   // namespace f4m_141f57fc0

// @f4 0x141f57ff0
namespace f4m_141f57ff0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int numBytes);
};

extern char DAT_14382a4d0;

class hkContainerHeapAllocator
{
public:
    static hkMemoryAllocator& getInstance()
    {
        return *reinterpret_cast<hkMemoryAllocator*>(&DAT_14382a4d0);
    }
};

template <class T, class Allocator>
class hkArray
{
public:
    int getCapacity() const
    {
        return m_capacityAndFlags & 0x3fffffff;
    }

    T* data() const
    {
        return m_data;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMeshShape
{
public:
    virtual ~hkMeshShape();

    void addReference() const
    {
        if (m_memSize != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (oldValue & 0xffff0000) | ((oldValue + 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference() const
    {
        if (m_memSize != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (oldValue & 0xffff0000) | ((oldValue - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if (static_cast<uint16_t>(newValue) == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable long m_memSizeAndRefCount;
        struct
        {
            uint16_t m_refCount;
            uint16_t m_memSize;
        };
    };

    void deleteThisReferencedObject() const
    {
        void** vtbl = *(void***)this;
        ((void(__cdecl*)(const hkMeshShape*))vtbl[3])(this);
    }
};

struct hkHandle1402d9650
{
    uint16_t m_value;
};

struct BoneSection
{
    hkMeshShape* m_shape;
    uint16_t m_startBoneSetId;
    uint16_t m_numBoneSets;
};

void FUN_141f56de0(BoneSection* section);

class hkStorageSkinnedMeshShape
{
public:
    char pad00[0x28];
    hkArray<BoneSection, hkContainerHeapAllocator> m_boneSections;
    char pad3c[4];

    // src: PC_PDB_2019 0x141f57ff0
    virtual void addBoneSection(hkMeshShape* meshShape, hkHandle1402d9650 startBoneSetId, short numBoneSets);
};

// src: PC_PDB_2019 0x141f57ff0
void hkStorageSkinnedMeshShape::addBoneSection(hkMeshShape* meshShape, hkHandle1402d9650 startBoneSetId, short numBoneSets)
{
    hkArray<BoneSection, hkContainerHeapAllocator>& sections = m_boneSections;
    int capacity = sections.getCapacity();

    if (sections.m_size == capacity)
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator::getInstance(), &sections, sizeof(BoneSection));

    if (sections.data() + sections.m_size)
        FUN_141f56de0(sections.data() + sections.m_size);
    BoneSection* section = sections.data() + sections.m_size;
    sections.m_size = sections.m_size + 1;

    if (meshShape)
        meshShape->addReference();

    hkMeshShape* previous = section->m_shape;
    if (previous)
        previous->removeReference();

    section->m_shape = meshShape;
    uint16_t* p = &section->m_startBoneSetId;
    *p++ = startBoneSetId.m_value;
    *p = (uint16_t)numBoneSets;
}
}   // namespace f4m_141f57ff0
