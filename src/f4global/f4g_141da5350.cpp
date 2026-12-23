#include "f4_common.h"
#include "hkPlanarPrelude.h"

// hkString::memSet (the shared map names its neighbour)
void FUN_1416550c0(void* dst, const int c, int n);

// hknpShape.h / hknpShapeInstance.h / hknpShapeInstance.inl (Havok 2014.1 Physics)
class hknpShape : public hkReferencedObject
{
};

struct hknpShapeInstance
{
public:
	enum Flags
	{
		IS_ENABLED = 1 << 6,
		DEFAULT_FLAGS = IS_ENABLED
	};

	__forceinline hknpShapeInstance()
		: m_transform(hkTransform::getIdentity())
		, m_scale(hkVector4::getConstant<HK_QUADREAL_1>())
	{
		m_shapeTag = 0xffff;
		m_destructionTag = 0xffff;
		setFlags(DEFAULT_FLAGS);
		FUN_1416550c0(m_padding, 0, sizeof(m_padding));
	}

	__forceinline void setFlags(int flags) { m_transform.getColumn(0).setInt24W(flags); }

protected:
	hkTransform m_transform;
	hkVector4 m_scale;
	hkRefPtr<const hknpShape> m_shape;
	hkUint16 m_shapeTag;
	hkUint16 m_destructionTag;
	hkUint8 m_padding[30];
};

// src: PC_PDB_2019 0x141da5350
template void hkArrayBase<hknpShapeInstance>::_setSize(hkMemoryAllocator& alloc, int n);
