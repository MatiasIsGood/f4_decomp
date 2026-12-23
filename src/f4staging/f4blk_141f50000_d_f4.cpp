// src/f4staging/f4blk_141f50000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f5d460
namespace f4m_141f5d460 {
// src: PC_PDB_2019 0x141f5d460 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkMeshTexture
{
public:
    hkMeshTexture() : unk08((uint32_t)0xffff0001) {}
    virtual ~hkMeshTexture();

    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
};

class hkStringPtr
{
public:
    hkStringPtr();
    ~hkStringPtr();

    uint8_t data[0x8];
};

struct hkArray_unsigned_char_hkContainerHeapAllocator
{
    hkArray_unsigned_char_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkEnum_enum_hkMeshTexture_Format_signed_char
{
    hkEnum_enum_hkMeshTexture_Format_signed_char() : unk00(0) {}

    uint8_t unk00;   // 00
};

struct hkBool
{
    hkBool() : unk00(0) {}

    uint8_t unk00;   // 00
};

struct hkEnum_enum_hkMeshTexture_FilterMode_signed_char
{
    hkEnum_enum_hkMeshTexture_FilterMode_signed_char() : unk00((uint8_t)0x2) {}

    uint8_t unk00;   // 00
};

struct hkEnum_enum_hkMeshTexture_TextureUsageType_signe_e0b6
{
    hkEnum_enum_hkMeshTexture_TextureUsageType_signe_e0b6() : unk00(0) {}

    uint8_t unk00;   // 00
};

class hkMemoryMeshTexture : public hkMeshTexture
{
public:
    hkMemoryMeshTexture();

    hkStringPtr m_filename;   // 10
    hkArray_unsigned_char_hkContainerHeapAllocator m_data;   // 18 hkArray<unsigned char,hkContainerHeapAllocator>
    hkEnum_enum_hkMeshTexture_Format_signed_char m_format;   // 28 hkEnum<enum hkMeshTexture::Format,signed char>
    hkBool m_hasMipMaps;   // 29 hkBool
    hkEnum_enum_hkMeshTexture_FilterMode_signed_char m_filterMode;   // 2A hkEnum<enum hkMeshTexture::FilterMode,signed char>
    hkEnum_enum_hkMeshTexture_TextureUsageType_signe_e0b6 m_usageHint;   // 2B hkEnum<enum hkMeshTexture::TextureUsageType,signed char>
    int m_textureCoordChannel;   // 2C
};

hkMemoryMeshTexture::hkMemoryMeshTexture()
    : m_filename(), m_data(), m_format(), m_hasMipMaps(), m_filterMode(), m_usageHint(), m_textureCoordChannel((int)0xffffffff)
{
}
}   // namespace f4m_141f5d460

// @f4 0x141f5db20
namespace f4m_141f5db20 {
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
    unsigned int m_memSizeAndRefCount;
};

class hkMeshVertexBuffer : public hkReferencedObject
{
public:
};

struct hkVertexFormat
{
public:
    hkVertexFormat() throw();
    char data[0x104];
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}
    hkBool& operator=(bool b) { m_bool = static_cast<char>(b); return *this; }
    char m_bool;
};

template <class T>
struct hkArray
{
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMemoryMeshVertexBuffer : public hkMeshVertexBuffer
{
public:
    hkMemoryMeshVertexBuffer(const hkVertexFormat& format, int numVertices);
    void setVertexFormat(const hkVertexFormat& format);
    void setNumVerticesAndZero(int numVertices);

    hkVertexFormat m_format;                // 0x10
    int m_elementOffsets[32];               // 0x114
    hkArray<unsigned char> m_memory;        // 0x198
    int m_vertexStride;                     // 0x1a8
    hkBool m_locked;                          // 0x1ac
    int m_numVertices;                      // 0x1b0
    hkBool m_isBigEndian;                     // 0x1b4
    hkBool m_isSharable;                      // 0x1b5
};

// src: PC_PDB_2019 0x141f5db20
hkMemoryMeshVertexBuffer::hkMemoryMeshVertexBuffer(const hkVertexFormat& format, int numVertices)
    : m_locked(false)
{
    setVertexFormat(format);
    setNumVerticesAndZero(numVertices);
    m_isBigEndian = false;
}
}   // namespace f4m_141f5db20

// @f4 0x141f5ddc0
namespace f4m_141f5ddc0 {
// Havok 2014.1: hkMeshVertexBuffer.h

struct hkVertexFormat
{
	enum { MAX_ELEMENTS = 32 };

	struct Element
	{
		hkUint8 m_dataType;
		hkUint8 m_numValues;
		hkUint8 m_usage;
		hkUint8 m_subUsage;
		hkUint8 m_flags;
		hkUint8 m_pad[3];
	};

	hkVertexFormat();
	hkVertexFormat(const hkVertexFormat& rhs);

	struct Element m_elements[hkVertexFormat::MAX_ELEMENTS];
	int m_numElements;
};

class hkMeshVertexBuffer : public hkReferencedObject
{
	public:
		struct LockedVertices;
		struct LockInput;
		struct PartialLockInput;
		enum LockResult { RESULT_FAILURE = 0, RESULT_SUCCESS = 1, RESULT_IN_USE = 2 };

		hkMeshVertexBuffer() {}

		virtual hkMeshVertexBuffer* clone() = 0;
		virtual bool isSharable() = 0;
		virtual void getVertexFormat( hkVertexFormat& formatOut ) = 0;
		virtual int getNumVertices() = 0;
		virtual LockResult lock( const LockInput& input, LockedVertices& lockedVerticesOut ) = 0;
		virtual LockResult partialLock( const LockInput& input, const PartialLockInput& partialInput, LockedVertices& lockedOut) = 0;
		virtual void getElementVectorArray(const LockedVertices& lockedVertices, int elementIndex, hkFloat32* compData) = 0;
		virtual void setElementVectorArray(const LockedVertices& lockedVertices, int elementIndex, const hkFloat32* compData) = 0;
		virtual void getElementIntArray(const LockedVertices& lockedVertices, int elementIndex, int* compData) = 0;
		virtual void setElementIntArray(const LockedVertices& lockedVertices, int elementIndex, const int* compData) = 0;
		virtual void unlock( const LockedVertices& lockedVertices ) = 0;
};

// Havok 2014.1: hkMemoryMeshVertexBuffer.h
class hkMemoryMeshVertexBuffer : public hkMeshVertexBuffer
{
	public:
		hkMemoryMeshVertexBuffer(const hkVertexFormat& format, int numVertices);
		virtual ~hkMemoryMeshVertexBuffer();

		virtual void getVertexFormat( hkVertexFormat& formatOut );
		virtual int getNumVertices() { return m_numVertices; }
		virtual LockResult lock( const LockInput& input, LockedVertices& lockedVerticesOut );
		virtual LockResult partialLock( const LockInput& input, const PartialLockInput& partialInput, LockedVertices& lockedOut);
		virtual void getElementVectorArray(const LockedVertices& lockedVertices, int elementIndex, hkFloat32* compData);
		virtual void setElementVectorArray(const LockedVertices& lockedVertices, int elementIndex, const hkFloat32* compData);
		virtual void getElementIntArray(const LockedVertices& lockedVertices, int elementIndex, int* compData);
		virtual void setElementIntArray(const LockedVertices& lockedVertices, int elementIndex, const int* compData);
		virtual void unlock( const LockedVertices& lockedVertices );
		virtual hkMeshVertexBuffer* clone();
		virtual bool isSharable() { return m_isSharable; }

	protected:
		struct hkVertexFormat m_format;
		int m_elementOffsets[hkVertexFormat::MAX_ELEMENTS];
		hkArray<hkUint8> m_memory;
		int m_vertexStride;
		hkBool m_locked;
		int m_numVertices;
		hkBool m_isBigEndian;
		hkBool m_isSharable;
};

// src: PC_PDB_2019 0x141f5ddc0
hkMeshVertexBuffer* hkMemoryMeshVertexBuffer::clone()
{
	if (m_isSharable)
	{
		addReference();
		return this;
	}

	hkMemoryMeshVertexBuffer* buffer = new hkMemoryMeshVertexBuffer(m_format, m_numVertices);
	const int size = m_numVertices * m_vertexStride;
	hkString::memCpy16(buffer->m_memory.begin(), m_memory.begin(), (size + 15) >> 4);
	buffer->m_memory.setSizeUnchecked(size);
	return buffer;
}
}   // namespace f4m_141f5ddc0
