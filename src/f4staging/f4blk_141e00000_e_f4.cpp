// src/f4staging/f4blk_141e00000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141e0e580
namespace f4m_141e0e580 {
// src: PC_PDB_2019 0x141e0e580 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };
struct hknpExternMeshShapeBuildContext;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint8_t pad08[0x8];
};

struct hkcdSimdTree
{
public:
    hkcdSimdTree(hkFinishLoadedObjectFlag);
    ~hkcdSimdTree();

    uint8_t data[0x18];
};

class hknpExternMeshShapeData : public hkReferencedObject
{
public:
    hknpExternMeshShapeData(hkFinishLoadedObjectFlag);

    uint8_t m_aabbTree[0x30];   // 10 hkcdStaticTree::DefaultTreeStorage6
    hkcdSimdTree m_simdTree;   // 40
    hknpExternMeshShapeBuildContext* m_buildContext;   // 58
};

hknpExternMeshShapeData::hknpExternMeshShapeData(hkFinishLoadedObjectFlag flag)
    : m_simdTree(flag), m_buildContext(0)
{
}
}   // namespace f4m_141e0e580
