// src/f4staging/f4blk_1421d0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1421dfba0
namespace f4m_1421dfba0 {
// src: PC_PDB_2019 0x1421dfba0

namespace Scaleform {
namespace Render {

class TreeShape
{
public:
    class NodeData;
};

namespace ContextImpl {

// Wraps a pointer to an object that must be cloned rather than shared.
template <class T>
struct NonlocalCloneArg
{
    NonlocalCloneArg(const T* p = 0) : pC(p) {}
    NonlocalCloneArg(const NonlocalCloneArg& other) : pC(other.pC) {}
    const T* pC;
};

} // namespace ContextImpl

class TreeShape::NodeData
{
public:
    NodeData(ContextImpl::NonlocalCloneArg<NodeData> source);
};

} // namespace Render

// Placement-constructs T at p and returns it; a null p yields a null result.
template <class T, class U>
T* ConstructAlt(void* p, const U& source)
{
    if (p)
        return new (p) T(source);
    return 0;
}

template Scaleform::Render::TreeShape::NodeData*
Scaleform::ConstructAlt<Scaleform::Render::TreeShape::NodeData,
    Scaleform::Render::ContextImpl::NonlocalCloneArg<Scaleform::Render::TreeShape::NodeData> >(
    void*, Scaleform::Render::ContextImpl::NonlocalCloneArg<Scaleform::Render::TreeShape::NodeData> const&);

} // namespace Scaleform
}   // namespace f4m_1421dfba0
