// src/f4staging/f4blk_142260000_4_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>

// @f4 0x1422647a0
namespace f4m_1422647a0 {
namespace Scaleform {
namespace Render {
class Cxform;
template <class T> class Matrix2x4;
template <class T> class __declspec(align(16)) Matrix3x4 {
public:
    T M[3][4];
    Matrix3x4()
    {
        memset(M, 0, sizeof(M));
        M[0][0] = T(1);
        M[1][1] = T(1);
        M[2][2] = T(1);
    }
};
template <class T> class __declspec(align(16)) Matrix4x4 {
public:
    T M[4][4];
    Matrix4x4()
    {
        memset(M, 0, sizeof(M));
        M[0][0] = T(1);
        M[1][1] = T(1);
        M[2][2] = T(1);
        M[3][3] = T(1);
    }
};

struct TreeNodeData {
    unsigned char refAndState[10];
    unsigned short Flags;
    enum { Matrix3DBit = 9 };
    bool Is3D() const { return ((Flags >> Matrix3DBit) & 1) != 0; }
};
struct ContextEntry;
struct ContextEntryTable {
    unsigned char header[0x28];
    TreeNodeData* data[73];
};
struct ContextEntry {
    unsigned char storage[0x38];

    const TreeNodeData* GetNativeData() const;
};
struct ContextEntryPage {
    unsigned char header[0x20];
    ContextEntryTable* nativeTable;
    void* displayTable;
    void* context;
    ContextEntry entries[72];
};
inline const TreeNodeData* ContextEntry::GetNativeData() const
{
    const ContextEntryPage* page = reinterpret_cast<const ContextEntryPage*>(
        reinterpret_cast<uintptr_t>(this) & ~uintptr_t(4095));
    unsigned index = static_cast<unsigned>(this - page->entries);
    return page->nativeTable->data[index];
}
}

namespace GFx {
class DisplayObjectBase {
public:
    virtual ~DisplayObjectBase();
    virtual void Restart();
    virtual const Render::Matrix2x4<float>& GetMatrix() const;
    virtual void SetMatrix(const Render::Matrix2x4<float>&);
    virtual const Render::Matrix3x4<float>& GetMatrix3D() const;
    virtual void SetMatrix3D(const Render::Matrix3x4<float>&);
    virtual bool GetProjectionMatrix3D(Render::Matrix4x4<float>*, bool) const;
    virtual void SetProjectionMatrix3D(const Render::Matrix4x4<float>&);
    virtual void ClearProjectionMatrix3D();
    virtual bool GetViewMatrix3D(Render::Matrix3x4<float>*, bool) const;
    virtual void SetViewMatrix3D(const Render::Matrix3x4<float>&);

    const Render::Cxform& GetCxform() const;
    void SetCxform(const Render::Cxform&);

    bool Is3D() const { return pRenNode && pRenNode->GetNativeData()->Is3D(); }

private:
    unsigned char displayState[0x40];
    Render::ContextEntry* pRenNode;
};

namespace AS3 {
class Value;
namespace Instances {
namespace fl_geom {
class Transform {
public:
    unsigned char objectBase[0x40];
    DisplayObjectBase* pDispObj;
};
}
namespace fl_display {
class DisplayObject {
public:
    void transformSet(const Value&, fl_geom::Transform* transform);
private:
    unsigned char objectBase[0x60];
    DisplayObjectBase* pDispObj;
};

// src: PC_PDB_2019 0x1422647a0
void DisplayObject::transformSet(const Value&, fl_geom::Transform* transform)
{
    DisplayObjectBase* destination = pDispObj;
    destination->SetCxform(transform->pDispObj->GetCxform());
    destination = pDispObj;
    if (destination->Is3D())
        destination->SetMatrix3D(transform->pDispObj->GetMatrix3D());
    else
        destination->SetMatrix(transform->pDispObj->GetMatrix());

    Render::Matrix3x4<float> view;
    if (transform->pDispObj->GetViewMatrix3D(&view, false))
        pDispObj->SetViewMatrix3D(view);

    Render::Matrix4x4<float> projection;
    if (transform->pDispObj->GetProjectionMatrix3D(&projection, false))
        pDispObj->SetProjectionMatrix3D(projection);
}
}
}
}
}
}
}   // namespace f4m_1422647a0

// @f4 0x142264d40
namespace f4m_142264d40 {
struct Scaleform_GFx_ImageSize
{
    uint32_t left;
    uint32_t top;
    uint32_t right;
    uint32_t bottom;
};

struct Scaleform_GFx_ImageResource
{
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual Scaleform_GFx_ImageSize* GetImageSize(void* out);
};

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_display
{

class BitmapData
{
public:
    uint8_t pad00[0x48];
    Scaleform_GFx_ImageResource* pImageResource;
    uint8_t pad50[8];
    uint32_t Width;
    uint32_t Height;
    bool Transparent;
    uint8_t pad61[3];
    uint32_t ClearColor;

    // src: PC_PDB_2019 0x142264d40
    void widthGet(long& result);
};

}
}
}
}
}

// src: PC_PDB_2019 0x142264d40
void Scaleform::GFx::AS3::Instances::fl_display::BitmapData::widthGet(long& result)
{
    uint8_t local[16];
    if (pImageResource != nullptr)
    {
        Scaleform_GFx_ImageSize* size = pImageResource->GetImageSize(local);
        result = static_cast<long>(size->right - size->left);
    }
    else
    {
        result = static_cast<long>(Width);
    }
}
}   // namespace f4m_142264d40

// @f4 0x142264e40
namespace f4m_142264e40 {
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

struct RectF { float x1, y1, x2, y2; };

class DispObjStandIn
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void* GetParentLike();     // slot 2
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual void Unk0e();
    virtual void Unk0f();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1a();
    virtual void Unk1b();
    virtual void Unk1c();
    virtual void Unk1d();
    virtual void Unk1e();
    virtual void Unk1f();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2a();
    virtual void Unk2b();
    virtual void Unk2c();
    virtual void Unk2d();
    virtual void Unk2e();
    virtual void Unk2f();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3a();
    virtual void Unk3b();
    virtual void Unk3c();
    virtual void GetBounds(RectF* out, void* relativeTo);   // slot 61
};

class DisplayObjectContainer
{
public:
    virtual void Unk00();
    char pad[0x58];
    DispObjStandIn* pDispObj;   // 0x60
};

class Stage : public DisplayObjectContainer
{
public:
    void widthGet(double& result);
};

// src: PC_PDB_2019 0x142264e40
void Stage::widthGet(double& result)
{
    RectF rect;
    DispObjStandIn* obj = pDispObj;
    obj->GetBounds(&rect, obj->GetParentLike());
    result = (double)(rect.x2 - rect.x1) * 0.05;
}

} } } } }
}   // namespace f4m_142264e40
