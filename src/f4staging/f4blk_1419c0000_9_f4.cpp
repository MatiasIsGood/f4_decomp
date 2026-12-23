// src/f4staging/f4blk_1419c0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419c9200
namespace f4m_1419c9200 {
// Havok 2014.1 hkLocalArray.h
template <typename T>
class hkLocalArray : public hkArray<T>
{
	public:

		__forceinline hkLocalArray( int capacity )
			: m_initialCapacity(capacity)
		{
			this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
			this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
			m_localMemory = this->m_data;
		}

		__forceinline hkBool wasReallocated() const
		{
			return m_localMemory != this->m_data;
		}

		__forceinline ~hkLocalArray()
		{
			if( wasReallocated() != true )
			{
				hkArray<T>::clear();
			}
			hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
		}

		T* m_localMemory;
		int m_initialCapacity;
};

// Havok 2014.1 hkStructureLayout.h
class hkStructureLayout
{
public:
	struct LayoutRules
	{
		hkUint8 m_bytesInPointer;
		hkUint8 m_littleEndian;
		hkUint8 m_reusePaddingOptimization;
		hkUint8 m_emptyBaseClassOptimization;
	};

	const LayoutRules& getRules() const { return m_rules; }

protected:
	LayoutRules m_rules;
};

// Havok 2014.1 hkClass.h
class hkClass
{
public:
	int getObjectSize() const;
};

// Havok 2014.1 hkOArchive.h
class hkOArchive : public hkReferencedObject
{
public:
	int writeRaw(const void* buf, int nbytes);

protected:
	hkRefPtr<hkStreamWriter> m_writer;
	hkBool m_byteSwap;
};

// Havok 2014.1 hkObjectCopier.h
class hkObjectCopier : public hkReferencedObject
{
public:
	enum ObjectCopierFlagBits
	{
		FLAG_NONE = 0x0,
		FLAG_APPLY_DEFAULT_IF_SERIALIZE_IGNORED = 0x1,
		FLAG_RESPECT_SERIALIZE_IGNORED = 0x2,
	};
	typedef hkFlags<ObjectCopierFlagBits, hkUint32> ObjectCopierFlags;

	const hkStructureLayout& getLayoutOut() const { return m_layoutOut; }
	const hkStructureLayout& getLayoutIn() const { return m_layoutIn; }

private:
	void writeZero( hkOArchive& oa, const hkClassMember& member, hkLocalArray<char>& zeroArray );

protected:
	hkStructureLayout m_layoutIn;
	hkStructureLayout m_layoutOut;
	ObjectCopierFlags m_flags;
	hkBool m_byteSwap;
};

int objectCopier_calcCArraySize( const hkClassMember* member );

// hkOArchive::write32u (not in the shared map)
extern "C" void FUN_1417c5a10( hkOArchive* oa, hkUint32 u );
// hkClassMember::getStructClass (not in the shared map)
extern "C" const hkClass* FUN_1417c4cb0( const hkClassMember* member );
// file-local zero writer of hkObjectCopier.cpp (not in the shared map)
extern "C" void FUN_1419cb0c0( hkOArchive* oa, int numBytes, hkLocalArray<char>* zeroArray );

// src: PC_PDB_2019 0x1419c9200
void hkObjectCopier::writeZero( hkOArchive& oa, const hkClassMember& member, hkLocalArray<char>& zeroArray )
{
	int size = 0;
	switch( member.getType() )
	{
		case hkClassMember::TYPE_BOOL:
		case hkClassMember::TYPE_CHAR:
		case hkClassMember::TYPE_INT8:
		case hkClassMember::TYPE_UINT8:
		case hkClassMember::TYPE_INT16:
		case hkClassMember::TYPE_UINT16:
		case hkClassMember::TYPE_INT32:
		case hkClassMember::TYPE_UINT32:
		case hkClassMember::TYPE_INT64:
		case hkClassMember::TYPE_UINT64:
		case hkClassMember::TYPE_REAL:
		case hkClassMember::TYPE_VECTOR4:
		case hkClassMember::TYPE_QUATERNION:
		case hkClassMember::TYPE_MATRIX3:
		case hkClassMember::TYPE_ROTATION:
		case hkClassMember::TYPE_QSTRANSFORM:
		case hkClassMember::TYPE_MATRIX4:
		case hkClassMember::TYPE_TRANSFORM:
		case hkClassMember::TYPE_ENUM:
		case hkClassMember::TYPE_FLAGS:
		case hkClassMember::TYPE_HALF:
		{
			size = member.getSizeInBytes();
			break;
		}
		case hkClassMember::TYPE_POINTER:
		case hkClassMember::TYPE_FUNCTIONPOINTER:
		case hkClassMember::TYPE_ULONG:
		case hkClassMember::TYPE_STRINGPTR:
		{
			size = objectCopier_calcCArraySize( &member ) * m_layoutOut.getRules().m_bytesInPointer;
			break;
		}
		case hkClassMember::TYPE_ARRAY:
		case hkClassMember::TYPE_INPLACEARRAY:
		case hkClassMember::TYPE_SIMPLEARRAY:
		case hkClassMember::TYPE_HOMOGENEOUSARRAY:
		{
			if( member.getType() == hkClassMember::TYPE_HOMOGENEOUSARRAY )
			{
				size = m_layoutOut.getRules().m_bytesInPointer;
			}
			size += m_layoutOut.getRules().m_bytesInPointer + 4;
			if( member.getType() == hkClassMember::TYPE_ARRAY )
			{
				char zero[12] = { 0 };
				oa.writeRaw( zero, size );
				FUN_1417c5a10( &oa, hkArray<char>::DONT_DEALLOCATE_FLAG );
				return;
			}
			break;
		}
		case hkClassMember::TYPE_STRUCT:
		{
			size = FUN_1417c4cb0( &member )->getObjectSize() * objectCopier_calcCArraySize( &member );
			break;
		}
		case hkClassMember::TYPE_VARIANT:
		{
			size = objectCopier_calcCArraySize( &member ) * m_layoutOut.getRules().m_bytesInPointer * 2;
			break;
		}
		default:
		{
			char assertBuf[512];
			hkErrStream ostr( assertBuf, sizeof(assertBuf) );
			ostr << "Unknown class member type found!";
			if( hkError::messageError( 0x5ef4e5a4, assertBuf, "Copier\\hkObjectCopier.cpp", 178 ) )
			{
				__debugbreak();
			}
		}
	}
	FUN_1419cb0c0( &oa, size, &zeroArray );
}
}   // namespace f4m_1419c9200
