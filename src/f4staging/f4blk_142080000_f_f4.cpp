// src/f4staging/f4blk_142080000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14208f010
namespace f4m_14208f010 {
// src: PC_PDB_2019 0x14208f010
// Scaleform ConstructorMov<Render::StrokeStyleType>::DestructArray: destroys count stroke styles, last first.

namespace Scaleform
{
namespace Render
{
class StrokeStyleRef
{
public:
    void FUN_14210ec90();   // drops a reference (not bound to its name)
};

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->FUN_14210ec90();
    }

    C* pObject;
};

struct StrokeStyleType
{
    uint8_t unk00[0x18];
    Ptr<StrokeStyleRef> pFill;
    Ptr<StrokeStyleRef> pImage;
};
}

template <class T>
struct ConstructorMov
{
    static void DestructArray(T* p, unsigned __int64 count);
    static void Destruct(T* p);
};

template <>
void ConstructorMov<Render::StrokeStyleType>::DestructArray(Render::StrokeStyleType* p, unsigned __int64 count)
{
    p += count - 1;
    for (unsigned __int64 i = 0; i < count; ++i, --p)
        p->~StrokeStyleType();
}
}
}   // namespace f4m_14208f010
