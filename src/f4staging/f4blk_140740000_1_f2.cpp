// src/f4staging/f4blk_140740000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>
#include <math.h>

// @f4 0x140741630
namespace f4m_140741630 {
extern float DAT_142cfe8d8;

class NavMesh
{
public:
    static bool IsValidVertexLocation(NiPoint3 const& aLocation);
};

// src: PC_PDB_2019 0x140741630
bool NavMesh::IsValidVertexLocation(NiPoint3 const& aLocation)
{
    return _finite(aLocation.x) && fabsf(aLocation.x) <= DAT_142cfe8d8
        && _finite(aLocation.y) && fabsf(aLocation.y) <= DAT_142cfe8d8
        && _finite(aLocation.z) && fabsf(aLocation.z) <= DAT_142cfe8d8;
}
}   // namespace f4m_140741630
