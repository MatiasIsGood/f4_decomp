// src/f4staging/f4blk_1417e0000_6_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417e6990
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417e6990 {
// src: Havok 2013.2 Common/Serialize/Tagfile/Binary/hkBinaryTagfileReader.cpp + Havok 2014.1.0 Common/Serialize/Tagfile/Binary/hkBinaryTagfileCommon.h + PC_PDB_2019 0x1417e6990
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

int __cdecl FUN_1416ddfb0(int id, const char* description, const char* file, int line); // src: PC_PDB_2019 0x1416ddfb0 (hkError::messageWarning)

// Havok/common/base/system/io/reader/hkstreamreader.h:20  (size 0x10)
class hkStreamReader : public hkReferencedObject
{
public:
};

class hkDataObjectImpl;
class hkDataClassImpl;
class hkDataWorld;
class hkOstreamLogger;

// src: Havok 2013.2 Common/Base/System/Io/IArchive/hkIArchive.h + hkIArchive.inl
class hkIArchive : public hkReferencedObject
{
public:
	virtual ~hkIArchive();

	__forceinline hkUchar read8u()
	{
		hkUchar t;
		readArrayGeneric(&t, sizeof(hkUchar), 1);
		return t;
	}

	__forceinline hkUint16 read16u()
	{
		hkUint16 t;
		readArrayGeneric(&t, sizeof(hkUint16), 1);
		return t;
	}

	__forceinline hkInt32 read32()
	{
		hkInt32 t;
		readArrayGeneric(&t, sizeof(hkInt32), 1);
		return t;
	}

	void readArrayGeneric(void* buf, int sizeelem, int nelem);
	hkBool isOk() const;

protected:
	hkRefPtr<hkStreamReader> m_streamReader;   // 0x10
	hkBool m_byteSwap;                         // 0x18
};

// src: Havok 2014.1.0 Common/Serialize/Tagfile/Binary/hkBinaryTagfileCommon.h
namespace hkBinaryTagfile
{
	enum
	{
		BINARY_MAGIC_0 = 0xCAB00D1E,
		BINARY_MAGIC_1 = 0xD011FACE,
	};

	struct Header
	{
		hkUint32 m_magic1;                     // 0x00
		hkUint32 m_magic2;                     // 0x04
		int m_fileInfo;                        // 0x08
		int m_version;                         // 0x0c
		hkStringPtr m_sdk;                     // 0x10
		hkUint16 m_numPredicates;              // 0x18

		bool supportsPredicates() const { return m_version >= 5; }
		hkUint16 m_maxpredicate;               // 0x1a
		hkArray<hkUint16> m_truePredicates;    // 0x20
	};

	inline hkUint32 __cdecl convertEndianU32(hkUint32 n)
	{
		hkUint8 b[4];
		b[0] = hkUint8(n >> 24);
		b[1] = hkUint8(n >> 16);
		b[2] = hkUint8(n >> 8);
		b[3] = hkUint8(n);
		return *reinterpret_cast<const hkUint32*>(b);
	}

	inline hkBool __cdecl isBinaryMagic(hkUint32 number0, hkUint32 number1)
	{
		return (((number0 == hkBinaryTagfile::BINARY_MAGIC_0) && (number1 == hkBinaryTagfile::BINARY_MAGIC_1))
			|| ((convertEndianU32(number0) == hkUint32(hkBinaryTagfile::BINARY_MAGIC_0)) && (convertEndianU32(number1) == hkUint32(hkBinaryTagfile::BINARY_MAGIC_1))));
	}
}

namespace
{
	struct Reader
	{
		typedef hkDataObjectImpl ObjectImpl;
		typedef hkDataClassImpl ClassImpl;
		typedef hkArray<ClassImpl*> ReadClasses;

		hkResult readHeader(hkBinaryTagfile::Header& out);
		const char* readString();

		template<typename T>
		__forceinline T readInt()
		{
			hkUint32 b = m_ia.read8u();
			hkUint32 u = (b & ~0x80) >> 1;
			hkBool32 neg = unsigned(b) & 1;
			unsigned shift = 6;
			while (b & 0x80)
			{
				b = m_ia.read8u();
				u |= (b & ~0x80) << shift;
				shift += 7;
			}
			hkInt32 s = neg ? -hkInt32(u) : hkInt32(u);
			return T(s);
		}

		int m_tagfileVersion;                          // 0x00
		hkIArchive m_ia;                               // 0x08
		hkDataWorld* m_world;                          // 0x28
		hkOstreamLogger* m_log;                        // 0x30
		ReadClasses m_classes;                         // 0x38
		hkArray<char*> m_prevStrings;                  // 0x48
		int m_numPrevStringsStatic;                    // 0x58
		hkArray<hkDataObjectImpl*> m_rememberedObjects; // 0x60
	};

	// src: Havok 2013.2 Common/Serialize/Tagfile/Binary/hkBinaryTagfileReader.cpp:153 + Havok 2014.1.0 + PC_PDB_2019 0x1417e6990
	hkResult Reader::readHeader(hkBinaryTagfile::Header& out)
	{
		const hkInt32 magic1 = m_ia.read32();
		if (!m_ia.isOk()) { return HK_FAILURE; }
		const hkInt32 magic2 = m_ia.read32();
		if (!m_ia.isOk()) { return HK_FAILURE; }

		if (hkBinaryTagfile::isBinaryMagic(magic1, magic2))
		{
			out.m_magic1 = magic1;
			out.m_magic2 = magic2;
			out.m_fileInfo = readInt<int>();
			if (!m_ia.isOk()) { return HK_FAILURE; }

			out.m_version = readInt<int>();
			if (!m_ia.isOk()) { return HK_FAILURE; }

			switch (out.m_version)
			{
				case 0:
				case 1:
				case 2:
				case 3:
				{
					break;
				}

				case 4:
				case 5:
				{
					m_rememberedObjects.pushBack(0);
					out.m_sdk = readString();
					if (out.m_version == 4)
					{
						break;
					}
					out.m_maxpredicate = m_ia.read16u();
					out.m_numPredicates = m_ia.read16u();
					if (!m_ia.isOk())
					{
						return HK_FAILURE;
					}
					for (int i = 0; i < out.m_numPredicates; ++i)
					{
						out.m_truePredicates.pushBack(m_ia.read16u());
						if (!m_ia.isOk())
						{
							return HK_FAILURE;
						}
					}
					break;
				}

				default:
				{
					{
						char assertBuf[512];
						hkErrStream ostr(assertBuf, sizeof(assertBuf));
						ostr << "Unrecognised tagfile version " << m_tagfileVersion;
						FUN_1416ddfb0(0x2ab6036f, assertBuf, "Tagfile\\Binary\\hkBinaryTagfileReader.cpp", 208);
					}
					return HK_FAILURE;
				}
			}

			return HK_SUCCESS;
		}

		return HK_FAILURE;
	}
}
}   // namespace f4m_1417e6990
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
