// src/f4staging/f4blk_141580000_b_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14158b7b0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14158b7b0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Q14: private stand-ins for the static mesh tree types the shared headers lack (layouts from the debug-info sizes).
namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		hkUint8 m_x;
		hkUint8 m_y;
		hkUint8 m_z;
	};

	struct Codec3Axis4 : public Codec3Axis
	{
		hkUint8 m_data;
	};

	struct Codec3Axis5 : public Codec3Axis
	{
		hkUint8 m_hiData;
		hkUint8 m_loData;
	};

	template <typename CodecType>
	class DynamicStorage
	{
	public:
		hkArray<CodecType, hkContainerHeapAllocator> m_nodes;
	};

	template <typename StorageType>
	class Tree : public StorageType
	{
	public:
		hkAabb m_domain;
	};
}

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree< hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis5> >
{
	struct Primitive
	{
		enum Type
		{
			INVALID = 0,
			TRIANGLE = 1,
			QUAD = 2,
			CUSTOM = 3,
			NUM_TYPES = 4
		};

		// Q14: stand-in body of the library's primitive type query.
		Type getType() const
		{
			const int d = m_indices[3];
			const int c = m_indices[2];
			const int b = m_indices[1];
			const int a = m_indices[0];
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (a == 0xde && b == 0xad && c == 0xde && d == 0xad)
			{
				return INVALID;
			}
			return QUAD;
		}

		hkUint8 m_indices[4];
	};

	struct ExpandedPrimitiveKey
	{
		// Q14: stand-in body of the library's key decoder.
		ExpandedPrimitiveKey(hkUint32 primitiveKey)
		{
			m_section = primitiveKey >> 8;
			m_primitive = (primitiveKey >> 1) & 0x7f;
			m_triangle = primitiveKey & 1;
		}

		int m_section;
		int m_primitive;
		int m_triangle;
	};

	struct Section : public hkcdStaticTree::Tree< hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis4> >
	{
		struct SharedVertices
		{
			hkUint32 m_data;
		};

		struct Primitives
		{
			// Q14: stand-in accessors of the packed primitive range (count in the low byte, first index above it).
			int getCount() const { return m_data & 0xff; }
			hkUint64 getFirst() const { return static_cast<hkUint64>(m_data) >> 8; }
			const Primitive* begin(const Primitive* base) const { return base + getFirst(); }
			hkUint32 m_data;
		};

		struct DataRuns
		{
			hkUint32 m_data;
		};

		float m_codecParms[6];
		hkUint32 m_firstPackedVertex;
		SharedVertices m_sharedVertices;
		Primitives m_primitives;
		DataRuns m_dataRuns;
		hkUint8 m_numPackedVertices;
		hkUint8 m_numSharedIndices;
		hkUint16 m_leafIndex;
		hkUint8 m_page;
		hkUint8 m_flags;
		hkUint8 m_layerData;
		hkUint8 m_unusedData;
	};

	struct Links
	{
		// Q14: stand-in for the link validity test (both top bits set marks an open edge).
		static bool isValid(hkUint32 link) { return (link & 0xc0000000) != 0xc0000000; }

		hkUint32 m_links[3];
	};

	struct Connectivity
	{
		struct SectionHeader
		{
			hkUint32 m_baseLocal;
			int m_baseGlobal;
		};

		void reset();

		template <typename MESH>
		void build(const MESH& mesh);

		hkArray<SectionHeader, hkContainerHeapAllocator> m_headers;
		hkArray<hkUint8, hkContainerHeapAllocator> m_localLinks;
		hkArray<hkUint32, hkContainerHeapAllocator> m_globalLinks;
	};

	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;
	hkUint32 m_keyRangePadding;
	hkArray<Section, hkContainerHeapAllocator> m_sections;
	hkArray<Primitive, hkContainerHeapAllocator> m_primitives;
	hkArray<hkUint16, hkContainerHeapAllocator> m_sharedVerticesIndex;
};

template <typename KeyType, typename PackedType, int NumBitsX, int NumBitsY>
struct hkcdStaticMeshTreeCommonConfig
{
};

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

template <typename ConfigType, typename DataRunType>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
	// Q14: stand-in body of the tree's primitive type lookup.
	Primitive::Type getPrimitiveType(hkUint32 primitiveKey) const
	{
		const ExpandedPrimitiveKey expKey(primitiveKey);
		const Primitive* primitives = 0;
		if (expKey.m_section != -1)
		{
			primitives = m_sections[expKey.m_section].m_primitives.begin(m_primitives.begin());
		}
		return primitives[expKey.m_primitive].getType();
	}

	void computeConnectivity(hkArray<Links, hkContainerHeapAllocator>& links) const;

	hkArray<hkUint32, hkContainerHeapAllocator> m_packedVertices;
	hkArray<hkUint64, hkContainerHeapAllocator> m_sharedVertices;
	hkArray<DataRunType, hkContainerHeapAllocator> m_primitiveDataRuns;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>
{
};

// src: PC_PDB_2019 0x14158b7b0
template <>
void hkcdStaticMeshTreeBase::Connectivity::build<hknpCompressedMeshShapeTree>(const hknpCompressedMeshShapeTree& mesh)
{
	hkArray<Links, hkContainerHeapAllocator> links;
	mesh.computeConnectivity(links);

	reset();

	m_headers.setSize(mesh.m_sections.getSize());
	for (hkUint32 sectionIndex = 0; sectionIndex < (hkUint32)mesh.m_sections.getSize(); ++sectionIndex)
	{
		const hkUint32 numPrimitives = mesh.m_sections[sectionIndex].m_primitives.getCount();
		SectionHeader& sectionHeader = m_headers[sectionIndex];
		sectionHeader.m_baseLocal = m_localLinks.getSize();
		sectionHeader.m_baseGlobal = m_globalLinks.getSize();

		hkUint8* lnks = m_localLinks.expandBy(numPrimitives * 5);

		for (hkUint32 primitiveIndex = 0; primitiveIndex < numPrimitives; ++primitiveIndex)
		{
			const hkUint32 pKey = ((sectionIndex << 7) | primitiveIndex) << 1;
			hkUint8* edge = lnks + primitiveIndex * 5;
			// Q14: the neighbour edge byte is named once and used for its reset and for each update.
			hkUint8& edgeBits = edge[4];
			edge[0] = edge[1] = edge[2] = edge[3] = 0xff;
			edgeBits = 0;

			Primitive::Type type0;
			{
				const ExpandedPrimitiveKey expKeyA(pKey);
				const Primitive* primitivesA = 0;
				if (expKeyA.m_section != -1)
				{
					const Section* __restrict sectionA = &mesh.m_sections[expKeyA.m_section];
					primitivesA = mesh.m_primitives.begin() + sectionA->m_primitives.getFirst();
				}
				type0 = primitivesA[expKeyA.m_primitive].getType();
			}
			switch (type0)
			{
			case Primitive::TRIANGLE:
			case Primitive::QUAD:
				{
				const int lut[2][8] = { { 0, 0, 0, 1, 0, 2, -1, -1 }, { 0, 0, 0, 1, 1, 1, 1, 2 } };
				int type;
				{
					const ExpandedPrimitiveKey expKeyB(pKey);
					const Primitive* primitivesB = 0;
					if (expKeyB.m_section != -1)
					{
						const Section* __restrict sectionB = &mesh.m_sections[expKeyB.m_section];
						primitivesB = mesh.m_primitives.begin() + sectionB->m_primitives.getFirst();
					}
					type = primitivesB[expKeyB.m_primitive].getType() == Primitive::QUAD ? 1 : 0;
				}
				const Links* lnkPtrs[2] = { &links[pKey], type ? &links[pKey | 1] : 0 };

				for (int j = 0; j < 4; ++j)
				{
					if (lut[type][j * 2] == -1)
					{
						break;
					}

					// Q14: the link is read through a reference so the validity tests read it again after the byte stores.
					const hkUint32& link = lnkPtrs[lut[type][j * 2]]->m_links[lut[type][j * 2 + 1]];
					const hkUint32 nKey = link;
					const hkUint32 globalKey = nKey & 0x3fffffff;
					const hkUint32 edgeIndex = nKey >> 30;
					const ExpandedPrimitiveKey edgeExpKey(globalKey);

					if (edgeIndex != 3)
					{
						hkUint8 bits;
						Primitive::Type type3;
						{
							const ExpandedPrimitiveKey expKeyC(nKey & 0x3fffffff);
							const Primitive* primitivesC = 0;
							if (expKeyC.m_section != -1)
							{
								const Section* __restrict sectionC = &mesh.m_sections[expKeyC.m_section];
								primitivesC = mesh.m_primitives.begin() + sectionC->m_primitives.getFirst();
							}
							type3 = primitivesC[expKeyC.m_primitive].getType();
						}
						if (type3 == Primitive::TRIANGLE)
						{
							bits = hkUint8(edgeIndex & 3);
						}
						else
						{
							// Q14: the quad half is built in place in the result byte.
							bits = hkUint8((nKey & 1) << 1);
							if (bits)
							{
								bits |= hkUint8((edgeIndex - 1) & 1);
							}
							else
							{
								bits = hkUint8(edgeIndex & 1);
							}
						}
						edgeBits |= bits << (j * 2);
					}

					if (edgeExpKey.m_section == (int)sectionIndex && Links::isValid(link))
					{
						edge[j] = hkUint8(edgeExpKey.m_primitive);
					}
					else
					{
						const hkUint32 globalIndex = Links::isValid(link) ? (link & 0x3fffffff) : 0xffffffff;
						int index = -1;
						for (int k = sectionHeader.m_baseGlobal; k < m_globalLinks.getSize(); ++k)
						{
							if (m_globalLinks[k] == globalIndex)
							{
								index = k;
								break;
							}
						}
						if (index == -1)
						{
							index = m_globalLinks.getSize();
							m_globalLinks.pushBack(globalIndex);
						}
						edge[j] = hkUint8(index - sectionHeader.m_baseGlobal) | 0x80;
					}
				}
				}
				break;
			default:
				break;
			}
		}

		if (m_globalLinks.getSize() - sectionHeader.m_baseGlobal > 127)
		{
			m_globalLinks.setSize(sectionHeader.m_baseGlobal);
			sectionHeader.m_baseGlobal = (sectionHeader.m_baseGlobal << 1) | 1;
			for (hkUint32 primitiveIndex = 0; primitiveIndex < numPrimitives; ++primitiveIndex)
			{
				const hkUint32 pKey = ((sectionIndex << 7) | primitiveIndex) << 1;
				hkUint32* globals = m_globalLinks.expandBy(4);
				hkUint8* edge = lnks + primitiveIndex * 5;
				edge[0] = edge[1] = edge[2] = edge[3] = 0;
				edge[4] = 0;
				globals[0] = globals[1] = globals[2] = globals[3] = 0xffffffff;

				const ExpandedPrimitiveKey expKey4(pKey);
				const Primitive* primitives4 = 0;
				if (expKey4.m_section != -1)
				{
					const Section* __restrict section4 = &mesh.m_sections[expKey4.m_section];
					primitives4 = mesh.m_primitives.begin() + section4->m_primitives.getFirst();
				}
				switch (primitives4[expKey4.m_primitive].getType())
				{
				case Primitive::TRIANGLE:
					{
						edge[3] = 0xff;
						hkUint32 nKey = links[pKey].m_links[0];
						if (Links::isValid(nKey)) globals[0] = (nKey << 2) | (nKey >> 30);
						nKey = links[pKey].m_links[1];
						if (Links::isValid(nKey)) globals[1] = (nKey << 2) | (nKey >> 30);
						nKey = links[pKey].m_links[2];
						if (Links::isValid(nKey)) globals[2] = (nKey << 2) | (nKey >> 30);
					}
					break;
				case Primitive::QUAD:
					{
						// Q14: the second triangle's key is named before the first loads.
						const hkUint32 pKey1 = pKey | 1;
						hkUint32 nKey = links[pKey].m_links[0];
						if (Links::isValid(nKey)) globals[0] = (nKey << 2) | (nKey >> 30);
						nKey = links[pKey].m_links[1];
						if (Links::isValid(nKey)) globals[1] = (nKey << 2) | (nKey >> 30);
						nKey = links[pKey1].m_links[1];
						if (Links::isValid(nKey)) globals[2] = (nKey << 2) | (nKey >> 30);
						nKey = links[pKey1].m_links[2];
						if (Links::isValid(nKey)) globals[3] = (nKey << 2) | (nKey >> 30);
					}
					break;
				default:
					break;
				}
			}
		}
		else
		{
			sectionHeader.m_baseGlobal <<= 1;
		}
	}

	m_headers.optimizeCapacity(0, true);
	m_localLinks.optimizeCapacity(0, true);
	m_globalLinks.optimizeCapacity(0, true);
}
}   // namespace f4m_14158b7b0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
