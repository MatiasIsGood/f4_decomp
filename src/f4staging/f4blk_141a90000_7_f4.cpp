// src/f4staging/f4blk_141a90000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141a977b0
namespace f4m_141a977b0 {
class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void bufFree(void* p, int numBytes);  // 20
};

extern hkMemoryAllocator DAT_14382a4d0;  // container heap allocator

struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

template <class T, class Allocator = hkContainerHeapAllocator> class hkArray
{
public:
	enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
	~hkArray()
	{
		m_size = 0;
		if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
			Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
		m_data = 0;
		m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	}
	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

class hkBaseObject
{
public:
	virtual ~hkBaseObject() {}
};

class __declspec(novtable) hkReferencedObject : public hkBaseObject
{
public:
	uint32_t m_memSizeAndRefCount;  // 08
};

class __declspec(novtable) hkxIndexBuffer : public hkReferencedObject
{
public:
	virtual ~hkxIndexBuffer();

	uint64_t unk10;                    // 10
	hkArray<uint16_t> m_indices16;     // 18
	hkArray<uint32_t> m_indices32;     // 28
};

// src: PC_PDB_2019 0x141a977b0
hkxIndexBuffer::~hkxIndexBuffer()
{
}
}   // namespace f4m_141a977b0

// @f4 0x141a97eb0
namespace f4m_141a97eb0 {
// src: PC_PDB_2019 0x141a97eb0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

class hkxAttributeHolder
{
public:
    virtual ~hkxAttributeHolder();

    uint8_t pad08[0x18];
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag);
    ~hkStringPtr();

    uint8_t data[0x8];
};

class hkxMaterial : public hkxAttributeHolder
{
public:
    hkxMaterial(hkFinishLoadedObjectFlag);

    hkStringPtr m_name;   // 20
    uint8_t m_stages[0x18];   // 28 hkArray<hkxMaterial::TextureStage,hkContainerHeapAllocator>
    uint8_t m_diffuseColor[0x10];   // 40 hkVector4f
    uint8_t m_ambientColor[0x10];   // 50 hkVector4f
    uint8_t m_specularColor[0x10];   // 60 hkVector4f
    uint8_t m_emissiveColor[0x10];   // 70 hkVector4f
    uint8_t m_subMaterials[0x10];   // 80 hkArray<hkRefPtr<hkxMaterial>,hkContainerHeapAllocator>
    uint8_t m_extraData[0x8];   // 90 hkRefVariant
    uint8_t m_uvMapScale[0x8];   // 98 float[8B]
    uint8_t m_uvMapOffset[0x8];   // A0 float[8B]
    float m_uvMapRotation;   // A8
    uint8_t m_uvMapAlgorithm[0x4];   // AC hkEnum<enum hkxMaterial::UVMappingAlgorithm,unsigned int>
    float m_specularMultiplier;   // B0
    float m_specularExponent;   // B4
    uint8_t m_transparency[0x8];   // B8 hkEnum<enum hkxMaterial::Transparency,unsigned char>
    unsigned __int64 m_userData;   // C0
    uint8_t m_properties[0x18];   // C8 hkArray<hkxMaterial::Property,hkContainerHeapAllocator>
};

hkxMaterial::hkxMaterial(hkFinishLoadedObjectFlag f)
    : m_name(f)
{
}
}   // namespace f4m_141a97eb0
