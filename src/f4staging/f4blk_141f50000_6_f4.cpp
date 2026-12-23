// src/f4staging/f4blk_141f50000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f56e70
namespace f4m_141f56e70 {
class hkMeshMaterial;
struct hkMeshBoneIndexMapping;

// Havok 2014.1 hkMeshVertexBuffer.h
struct hkVertexFormat
{
	enum { MAX_ELEMENTS = 32 };

	enum ComponentUsage
	{
		USAGE_NONE = 0,
		USAGE_POSITION = 1,
		USAGE_NORMAL,
		USAGE_COLOR,
		USAGE_TANGENT,
		USAGE_BINORMAL,
		USAGE_BLEND_MATRIX_INDEX,
		USAGE_BLEND_WEIGHTS,
		USAGE_BLEND_WEIGHTS_LAST_IMPLIED,
		USAGE_TEX_COORD,
		USAGE_POINT_SIZE,
		USAGE_USER,
		USAGE_LAST
	};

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

	int findElementIndex(ComponentUsage dataUsage, int subUsage) const;

	struct Element m_elements[hkVertexFormat::MAX_ELEMENTS];
	int m_numElements;
};

class hkMeshVertexBuffer : public hkReferencedObject
{
	public:
		struct LockedVertices
		{
			struct Buffer
			{
				void* m_start;
				int m_stride;
				struct hkVertexFormat::Element m_element;
			};

			struct Buffer m_buffers[hkVertexFormat::MAX_ELEMENTS];
			int m_numBuffers;
			int m_numVertices;
			bool m_isInterleaved;
		};
		struct LockInput
		{
			__forceinline LockInput() : m_startVertex(0), m_numVertices(-1), m_noWait(false), m_contiguousAccess(false), m_lockFlags(ACCESS_READ_WRITE) {}

			int m_startVertex;
			int m_numVertices;
			hkBool m_noWait;
			hkBool m_contiguousAccess;
			int m_lockFlags;
		};
		struct PartialLockInput;
		enum LockFlags { ACCESS_READ = 1, ACCESS_WRITE = 2, ACCESS_READ_WRITE = 3, ACCESS_WRITE_DISCARD = 4, ACCESS_ELEMENT_ARRAY = 8 };
		enum LockResult { RESULT_FAILURE = 0, RESULT_SUCCESS = 1, RESULT_IN_USE = 2 };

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

// Havok 2014.1 hkMeshShape.h
struct hkMeshSection
{
	enum MeshSectionIndexType
	{
		INDEX_TYPE_NONE,
		INDEX_TYPE_UINT16,
		INDEX_TYPE_UINT32
	};

	enum PrimitiveType
	{
		PRIMITIVE_TYPE_UNKNOWN,
		PRIMITIVE_TYPE_POINT_LIST,
		PRIMITIVE_TYPE_LINE_LIST,
		PRIMITIVE_TYPE_TRIANGLE_LIST,
		PRIMITIVE_TYPE_TRIANGLE_STRIP
	};

	hkEnum<PrimitiveType,hkUint8> m_primitiveType;
	int m_numPrimitives;
	int m_numIndices;
	int m_vertexStartIndex;
	int m_transformIndex;
	hkEnum<MeshSectionIndexType,hkUint8> m_indexType;
	const void* m_indices;
	hkMeshVertexBuffer* m_vertexBuffer;
	hkMeshMaterial* m_material;
	const hkMeshBoneIndexMapping* m_boneMatrixMap;
	int m_sectionIndex;
};

class hkMeshShape : public hkReferencedObject
{
	public:
		enum AccessFlags
		{
			ACCESS_INDICES = 1,
			ACCESS_VERTEX_BUFFER = 2
		};

		virtual int getNumSections() const = 0;
		virtual void lockSection(int sectionIndex, hkUint8 accessFlags, hkMeshSection& sectionOut) const = 0;
		virtual void unlockSection(const hkMeshSection& section) const = 0;
};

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
			BoneSection();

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

		virtual ~hkSkinnedMeshShape();
		virtual int getNumBoneSections() const = 0;
		virtual void getBoneSection(int boneSectionIndex, BoneSection& boneSectionOut) const = 0;
		virtual void getBoneSet(BoneSetId boneSetId, BoneSet& boneSetOut) const = 0;
		virtual void getBoneSetBones(BoneSetId boneSetId, hkArray<hkInt16>& bonesOut) const = 0;
		virtual int getNumParts() const = 0;
		virtual void getPart(int partIndex, Part& partOut) const = 0;
		virtual void dbgOut() const;
};

// src: PC_PDB_2019 0x141f56e70
void hkSkinnedMeshShape::dbgOut() const
{
	hkStringBuf strb;
	const int numBoneSections = getNumBoneSections();
	const int numParts = getNumParts();

	{
		char reportBuf[512];
		hkErrStream ostr(reportBuf, sizeof(reportBuf));
		ostr << "---------------------------------------------------";
		hkError::messageReport(-1, reportBuf, "Mesh\\Skin\\hkSkinnedMeshShape.cpp", 62);
	}
	strb.printf("Num bone sections: %d. Num parts: %d.", numBoneSections, numParts);
	{
		char reportBuf[512];
		hkErrStream ostr(reportBuf, sizeof(reportBuf));
		ostr << strb;
		hkError::messageReport(-1, reportBuf, "Mesh\\Skin\\hkSkinnedMeshShape.cpp", 64);
	}

	for (int bsi = 0; bsi < numBoneSections; bsi++)
	{
		BoneSection boneSection;
		getBoneSection(bsi, boneSection);
		hkArray<hkVector4> positions;
		const hkMeshShape* mesh = boneSection.m_meshBuffer;

		strb.printf("Bone section %d. Start boneSet %d, numBoneSets %d. Num sections %d", bsi, boneSection.m_startBoneSetId.m_value, boneSection.m_numBoneSets, mesh->getNumSections());
		{
			char reportBuf[512];
			hkErrStream ostr(reportBuf, sizeof(reportBuf));
			ostr << strb;
			hkError::messageReport(-1, reportBuf, "Mesh\\Skin\\hkSkinnedMeshShape.cpp", 75);
		}

		for (int pi = 0; pi < numParts; pi++)
		{
			Part part;
			getPart(pi, part);

			if (part.m_boneSetId >= boneSection.m_startBoneSetId && part.m_boneSetId.m_value < boneSection.m_startBoneSetId.m_value + boneSection.m_numBoneSets)
			{
				hkMeshSection subMesh;
				mesh->lockSection(part.m_meshSectionIndex, hkMeshShape::ACCESS_INDICES | hkMeshShape::ACCESS_VERTEX_BUFFER, subMesh);

				strb.printf("Part %d. BoneSet %d. Sub-mesh %d. Start vertex %d. NumVerts %d. Start Index %d. NumIndices %d.", pi, part.m_boneSetId.m_value, part.m_meshSectionIndex, part.m_startVertex, part.m_numVertices, part.m_startIndex, part.m_numIndices);
				{
					char reportBuf[512];
					hkErrStream ostr(reportBuf, sizeof(reportBuf));
					ostr << strb;
					hkError::messageReport(-1, reportBuf, "Mesh\\Skin\\hkSkinnedMeshShape.cpp", 90);
				}

				{
					hkMeshVertexBuffer::LockInput lockInput;
					hkMeshVertexBuffer* vb = subMesh.m_vertexBuffer;
					lockInput.m_startVertex = part.m_startVertex;
					lockInput.m_numVertices = part.m_numVertices;
					lockInput.m_lockFlags = hkMeshVertexBuffer::ACCESS_READ;

					hkMeshVertexBuffer::LockedVertices lockedVerts;
					vb->lock(lockInput, lockedVerts);

					hkVertexFormat vfmt;
					vb->getVertexFormat(vfmt);
					const int posIdx = vfmt.findElementIndex(hkVertexFormat::USAGE_POSITION, 0);

					positions.setSize(part.m_numVertices);
					{
						hkArray<hkFloat32>::Temp va;
						va.setSize(part.m_numVertices * 4);
						vb->getElementVectorArray(lockedVerts, posIdx, va.begin());

						int i;

						for (i = 0; i < part.m_numVertices; i++)
						{
							positions[i].load<4, HK_IO_NATIVE_ALIGNED>(&va[i * 4]);
						}

						for (i = 0; i < part.m_numVertices; i++)
						{
							hkVector4 v = positions[i];
							strb.printf("Vtx %d.\t(%f, %f, %f)", part.m_startVertex + i, v(0), v(1), v(2));
							{
								char reportBuf[512];
								hkErrStream ostr(reportBuf, sizeof(reportBuf));
								ostr << strb;
								hkError::messageReport(-1, reportBuf, "Mesh\\Skin\\hkSkinnedMeshShape.cpp", 118);
							}
						}
					}

					vb->unlock(lockedVerts);
				}

				if (subMesh.m_indexType == hkMeshSection::INDEX_TYPE_UINT16)
				{
					const hkInt16* indices = (const hkInt16*)subMesh.m_indices;
					for (int i = 0; i < part.m_numIndices; i += 3)
					{
						const hkInt16* tri = indices + part.m_startIndex + i;
						strb.printf("Tri (%d, %d, %d).", tri[0], tri[1], tri[2]);
						{
							char reportBuf[512];
							hkErrStream ostr(reportBuf, sizeof(reportBuf));
							ostr << strb;
							hkError::messageReport(-1, reportBuf, "Mesh\\Skin\\hkSkinnedMeshShape.cpp", 136);
						}
					}
				}
				else if (subMesh.m_indexType == hkMeshSection::INDEX_TYPE_UINT32)
				{
					const hkUint32* indices = (const hkUint32*)subMesh.m_indices;
					for (int i = 0; i < part.m_numIndices; i += 3)
					{
						const hkUint32* tri = indices + part.m_startIndex + i;
						strb.printf("Tri (%d, %d, %d).", tri[0], tri[1], tri[2]);
						{
							char reportBuf[512];
							hkErrStream ostr(reportBuf, sizeof(reportBuf));
							ostr << strb;
							hkError::messageReport(-1, reportBuf, "Mesh\\Skin\\hkSkinnedMeshShape.cpp", 148);
						}
					}
				}

				mesh->unlockSection(subMesh);
			}
		}
	}
}
}   // namespace f4m_141f56e70
