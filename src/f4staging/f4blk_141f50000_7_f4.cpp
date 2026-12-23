// src/f4staging/f4blk_141f50000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f57640
namespace f4m_141f57640 {
class hkMeshShape : public hkReferencedObject {};
struct hkMeshBoneIndexMapping {
    hkArray<short> m_mapping;
};
class hkSkinnedMeshShape : public hkReferencedObject {
public:
    struct BoneSetIdDiscriminant {};
    typedef hkHandle<unsigned short, 65535, BoneSetIdDiscriminant> BoneSetId;
    struct BoneSection {
        hkRefPtr<hkMeshShape> m_meshBuffer;
        BoneSetId m_startBoneSetId;
        short m_numBoneSets;
        BoneSection();
    };
    virtual int getNumBoneSections() const = 0;
    virtual void getBoneSection(int index, BoneSection &section) const = 0;
    struct BoneSet;
    virtual void getBoneSet(BoneSetId, BoneSet &) const = 0;
    virtual void getBoneSetBones(BoneSetId boneSet, hkArray<short> &bones) const = 0;
    void computeBoneSectionMapping(int boneSectionIdx, hkMeshBoneIndexMapping &mappingOut) const;
};
struct hkBitField {
    hkArray<unsigned> m_words;
    int m_numBits;
    hkBitField(int count) : m_words((count + 31) >> 5), m_numBits(count) {}
    void clear(int count) {
        m_words.setSize((count + 31) >> 5);
        unsigned *words = m_words.begin();
        for (int i = m_words.getSize() - 1; i >= 0; --i)
            *words++ = 0;
    }
    void set(int bit) { m_words[bit >> 5] |= 1u << (bit & 31); }
    bool get(int bit) const { return ((m_words[bit >> 5] >> (bit & 31)) & 1) != 0; }
};
// src: PC_PDB_2019 0x141f57640
void hkSkinnedMeshShape::computeBoneSectionMapping(int boneSectionIdx, hkMeshBoneIndexMapping &mappingOut) const {
    BoneSection section;
    getBoneSection(boneSectionIdx, section);
    short minBone = 32767, maxBone = 0;
    hkArray<short> bones;
    for (short i = 0; i < section.m_numBoneSets; ++i) {
        getBoneSetBones(BoneSetId(section.m_startBoneSetId.value() + i), bones);
        for (int j = bones.getSize()-1; j >= 0; --j) {
            minBone = hkMath::min2(minBone, bones[j]);
            maxBone = hkMath::max2(maxBone, bones[j]);
        }
    }
    int count = maxBone - minBone + 1;
    hkBitField usedBones(count);
    usedBones.clear(count);
    for (short i = 0; i < section.m_numBoneSets; ++i) {
        getBoneSetBones(BoneSetId(section.m_startBoneSetId.value() + i), bones);
        for (int j = bones.getSize()-1; j >= 0; --j)
            usedBones.set(bones[j] - minBone);
    }
    for (int i = 0; i < usedBones.m_numBits; ++i)
        if (usedBones.get(i))
            mappingOut.m_mapping.pushBack(static_cast<short>(minBone + i));
}
}   // namespace f4m_141f57640

// @f4 0x141f57950
namespace f4m_141f57950 {
struct hkMeshSection;

// Havok 2014.1 hkMeshShape.h
class hkMeshShape : public hkReferencedObject
{
	public:

		virtual int getNumSections() const = 0;
		virtual void lockSection(int sectionIndex, hkUint8 accessFlags, hkMeshSection& sectionOut) const = 0;
		virtual void unlockSection(const hkMeshSection& section) const = 0;
};

// Havok 2014.1 hkIndexedTransformSet.h
struct hkMeshBoneIndexMapping
{
	hkArray<hkInt16> m_mapping;
	hkMeshBoneIndexMapping(){}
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

		void computeBoneSectionMapping(int boneSectionIdx, hkMeshBoneIndexMapping& mappingOut) const;
		void computeMeshSectionMappings(hkArray<hkMeshBoneIndexMapping>& boneSectionMappingsOut, hkArray<hkUint16>& perSectionBoneMappingIndicesOut);
};

// src: PC_PDB_2019 0x141f57950
void hkSkinnedMeshShape::computeMeshSectionMappings(hkArray<hkMeshBoneIndexMapping>& boneSectionMappingsOut, hkArray<hkUint16>& perSectionBoneMappingIndicesOut)
{
	const int numBoneSections = getNumBoneSections();
	boneSectionMappingsOut.setSize(numBoneSections);

	hkArray<const hkMeshShape*> meshShapes;
	meshShapes.setSize(numBoneSections);
	hkArray<int> sectionOffsets;
	sectionOffsets.setSize(numBoneSections);

	int numSections = 0;
	for (int i = 0; i < numBoneSections; i++)
	{
		computeBoneSectionMapping(i, boneSectionMappingsOut[i]);

		BoneSection boneSection;
		getBoneSection(i, boneSection);
		const hkMeshShape* meshShape = boneSection.m_meshBuffer;
		meshShapes[i] = meshShape;

		int j = i - 1;
		for (; j >= 0; j--)
		{
			if (meshShapes[j] == meshShape)
			{
				break;
			}
		}

		if (j >= 0)
		{
			sectionOffsets[i] = sectionOffsets[j];
		}
		else
		{
			sectionOffsets[i] = numSections;
			numSections += meshShape->getNumSections();
		}
	}

	perSectionBoneMappingIndicesOut.setSize(numSections, 0xFFFF);

	for (int p = getNumParts() - 1; p >= 0; p--)
	{
		Part part;
		getPart(p, part);
		const BoneSetId boneSetId = part.m_boneSetId;

		int s = numBoneSections - 1;
		for (; s >= 0; s--)
		{
			BoneSection boneSection;
			getBoneSection(s, boneSection);
			const hkInt16 d = (hkInt16)(boneSetId.m_value - boneSection.m_startBoneSetId.m_value);
			if (d >= 0 && d < boneSection.m_numBoneSets)
			{
				break;
			}
		}

		perSectionBoneMappingIndicesOut[sectionOffsets[s] + part.m_meshSectionIndex] = (hkUint16)s;
	}
}
}   // namespace f4m_141f57950

// @f4 0x141f57dd0
namespace f4m_141f57dd0 {
// src: PC_PDB_2019 0x141f57dd0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkSkinnedMeshShape
{
public:
    hkSkinnedMeshShape();
    virtual ~hkSkinnedMeshShape();
    uint8_t pad08[0x8];
};

struct hkArray_short_hkContainerHeapAllocator
{
    hkArray_short_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkSkinnedMeshShape_BoneSet_hkContainerHe_c902
{
    hkArray_hkSkinnedMeshShape_BoneSet_hkContainerHe_c902() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkSkinnedMeshShape_BoneSection_hkContain_6d68
{
    hkArray_hkSkinnedMeshShape_BoneSection_hkContain_6d68() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkSkinnedMeshShape_Part_hkContainerHeapA_825a
{
    hkArray_hkSkinnedMeshShape_Part_hkContainerHeapA_825a() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

class hkStringPtr
{
public:
    hkStringPtr(char const*);
    ~hkStringPtr();

    uint8_t data[0x8];
};

class hkStorageSkinnedMeshShape : public hkSkinnedMeshShape
{
public:
    hkStorageSkinnedMeshShape();

    hkArray_short_hkContainerHeapAllocator m_bonesBuffer;   // 10 hkArray<short,hkContainerHeapAllocator>
    hkArray_hkSkinnedMeshShape_BoneSet_hkContainerHe_c902 m_boneSets;   // 20 hkArray<hkSkinnedMeshShape::BoneSet,hkContainerHeapAllocator>
    hkArray_hkSkinnedMeshShape_BoneSection_hkContain_6d68 m_boneSections;   // 30 hkArray<hkSkinnedMeshShape::BoneSection,hkContainerHeapAllocator>
    hkArray_hkSkinnedMeshShape_Part_hkContainerHeapA_825a m_parts;   // 40 hkArray<hkSkinnedMeshShape::Part,hkContainerHeapAllocator>
    hkStringPtr m_name;   // 50
};

hkStorageSkinnedMeshShape::hkStorageSkinnedMeshShape()
    : hkSkinnedMeshShape(), m_bonesBuffer(), m_boneSets(), m_boneSections(), m_parts(), m_name(0)
{
}
}   // namespace f4m_141f57dd0
