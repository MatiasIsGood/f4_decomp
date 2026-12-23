// src/f4staging/f4blk_1421e0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1421ea080
namespace f4m_1421ea080 {
extern void FUN_1421cf7c0(uint64_t, uint64_t);
extern uint64_t FUN_1421e6400(void);

void FUN_1421ea080(uint64_t argument1,uint64_t argument2)
{
  uint64_t value1;

  value1 = FUN_1421e6400();
  FUN_1421cf7c0((uint64_t)(value1), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_1421ea080

// @f4 0x1421ea810
namespace f4m_1421ea810 {
// void Scaleform::GFx::DisplayObjectBase::SetVisibleFlag(bool v)
// src: PC_PDB_2019 0x1421ea810
namespace Scaleform {
namespace Render { class TreeNode { public: void SetVisible(bool visible); }; }
namespace GFx {

class DisplayObjectBase
{
public:
    enum { Mask_Visible = 0x4000 };
    char pad[0x48];
    Render::TreeNode* pRenNode;
    char pad2[0x6a - 0x50];
    unsigned short Flags;

    Render::TreeNode* GetRenderNode() const;
    void SetVisibleFlag(bool v);
};

// src: PC_PDB_2019 0x1421ea810
void DisplayObjectBase::SetVisibleFlag(bool v)
{
    if (v)
    {
        Flags |= Mask_Visible;
        if (pRenNode)
            pRenNode->SetVisible(v);
    }
    else
    {
        Flags &= ~Mask_Visible;
        GetRenderNode()->SetVisible(false);
    }
}

}}
}   // namespace f4m_1421ea810

// @f4 0x1421eaeb0
namespace f4m_1421eaeb0 {

namespace Scaleform {
namespace Render { class TreeNode; }
namespace GFx {
class InteractiveObject;
class MovieImpl {
public:
    struct Methods {
        void* preceding[70];
        bool (MovieImpl::*GetMovieFlagBit0)() const;
    };
    const Methods* methods;
};
class ASMovieRootBase {
public:
    void* vtable;
    int refCount;
    MovieImpl* movieImpl;
    void* asSupport;
    unsigned char avmVersion;
};
class DisplayObjectBase {
public:
    struct GeomDataType {
        int X, Y;
        double XScale, YScale, Rotation;
        float originalMatrix[2][4];
        double Z, ZScale, XRotation, YRotation;
    };
    struct Methods {
        void* beforeTransform[13];
        void (DisplayObjectBase::*UpdateTransform3D)();
        void* beforeAnimation[39];
        void (DisplayObjectBase::*SetAcceptAnimMoves)(bool);
    };
    struct Dispatch { const Methods* methods; };
    int refCount;
    void* weakProxy;
    void* logVTable;
    ASMovieRootBase* pASRoot;
    unsigned Id;
    int Depth;
    unsigned CreateFrame;
    InteractiveObject* pParent;
    float LastHitTestX, LastHitTestY;
    Render::TreeNode* pRenNode;
    GeomDataType* pGeomData;

    void EnsureGeomDataCreated();
    virtual void SetXRotation(double rotation);
};

union RotationBits { double number; uint64_t bits; };
static inline bool IsNaN(double value)
{
    RotationBits rep = { value };
    const uint64_t exponent = 0x7ff0000000000000ULL & rep.bits;
    const uint64_t fraction = rep.bits & 0xfffffffffffffULL;
    if (0x7ff0000000000000ULL == exponent)
        return fraction != 0;
    return false;
}

// src: PC_PDB_2019 0x1421eaeb0
void DisplayObjectBase::SetXRotation(double rotation)
{
    if (IsNaN(rotation))
        return;

    const Dispatch* dispatch = reinterpret_cast<const Dispatch*>(this);
    if (pASRoot && (pASRoot->movieImpl->*pASRoot->movieImpl->methods->GetMovieFlagBit0)())
        EnsureGeomDataCreated();
    else
        (this->*dispatch->methods->SetAcceptAnimMoves)(false);

    if (pASRoot->avmVersion == 1) {
        double angle = fmod(rotation, 360.0);
        if (angle > 180.0)
            angle -= 360.0;
        else if (angle < -180.0)
            angle += 360.0;
        pGeomData->XRotation = angle;
    } else {
        pGeomData->XRotation = rotation;
    }
    (this->*dispatch->methods->UpdateTransform3D)();
}
}
}
}   // namespace f4m_1421eaeb0
