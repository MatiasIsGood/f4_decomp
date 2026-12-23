// src/f4staging/f4blk_141cc0000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141cce7a0
namespace f4m_141cce7a0 {
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    float Dot(const NiPoint3& pt) const { return x * pt.x + y * pt.y + z * pt.z; }
};

class NiPlane
{
public:
    enum
    {
        NO_SIDE = 0,
        POSITIVE_SIDE = 1,
        NEGATIVE_SIDE = 2
    };

    float Distance(const NiPoint3& kPoint) const { return m_kNormal.Dot(kPoint) - m_fConstant; }

    NiPoint3 m_kNormal;
    float m_fConstant;
};

class NiBound
{
public:
    int WhichSide(const NiPlane& kPlane) const
    {
        float fDistance = kPlane.Distance(m_kCenter);
        if (fDistance <= -m_fRadius)
        {
            return NiPlane::NEGATIVE_SIDE;
        }
        if (fDistance >= m_fRadius)
        {
            return NiPlane::POSITIVE_SIDE;
        }
        return NiPlane::NO_SIDE;
    }

    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiFrustumPlanes
{
public:
    enum
    {
        MAX_PLANES = 6
    };

    const NiPlane& GetPlane(unsigned int uiPlane) const { return m_akCullingPlanes[uiPlane]; }
    bool IsPlaneActive(unsigned int uiPlane) const { return (m_uiActivePlanes & (1 << uiPlane)) != 0; }

    NiPlane m_akCullingPlanes[MAX_PLANES];
    unsigned int m_uiActivePlanes;  // +0x60
};

class NiCullingProcess
{
public:
    virtual ~NiCullingProcess();

    char m_pad08[0x3c - 0x08];
    NiFrustumPlanes m_kPlanes;  // +0x3c
    char m_padA0[0xac - 0xa0];
    NiFrustumPlanes m_kCustomPlanes;  // +0xac
    char m_pad110[0x11f - 0x110];
    bool m_bUseCustomPlanes;  // +0x11f
};

class BSCullingProcess : public NiCullingProcess
{
public:
    virtual bool TestBaseVisibility(const NiBound& aBound) const;
};

// src: PC_PDB_2019 0x141cce7a0
bool BSCullingProcess::TestBaseVisibility(const NiBound& aBound) const
{
    const NiFrustumPlanes& kPlanes = m_bUseCustomPlanes ? m_kCustomPlanes : m_kPlanes;
    bool bVisible = true;
    for (unsigned int i = 0; i < NiFrustumPlanes::MAX_PLANES && bVisible; ++i)
    {
        if (kPlanes.IsPlaneActive(i))
        {
            bVisible = aBound.WhichSide(kPlanes.GetPlane(i)) != NiPlane::NEGATIVE_SIDE;
        }
    }
    return bVisible;
}
}   // namespace f4m_141cce7a0

// @f4 0x141cceab0
namespace f4m_141cceab0 {
struct Controller_141cceab0
{
    uint8_t unk00[0x160];
    void* unk160;
    uint8_t unk168;
    uint8_t unk169;
};

struct Node_141cceab0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual Node_141cceab0* getChild();

    uint8_t unk08Data[0x100];
    uint64_t flags;

    inline bool TestFlag(unsigned int bit) const { return (unsigned char)(flags >> bit) & 1; }
};

struct Item_141cceab0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node_141cceab0* getLinked();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void* getSource();

    uint8_t unk08Data[0xA8];
    uint8_t unkB0[0xC];
    float unkBC;
    uint8_t unkC0[0x48];
    uint64_t flags;
};

struct Context_141cceab0
{
    Controller_141cceab0* unk00;
    void** unk08;
};

struct Local_141cceab0
{
    Controller_141cceab0* unk00;
    void** unk08;
};

extern "C" void FUN_141ccdcc0(Controller_141cceab0* controller, Item_141cceab0* item, uint8_t* buffer, int zero, bool first, bool second, void* value);
extern "C" void FUN_1427d1000(Node_141cceab0* node, void* data, int zero);
extern "C" void FUN_1427d1310(Node_141cceab0* node);
extern "C" void FUN_141cd0920(Controller_141cceab0* controller, Node_141cceab0* node, void* value);
extern "C" void FUN_141ccf370(Node_141cceab0* node, Local_141cceab0* local);

// src: PC_PDB_2019 0x141cceab0
int32_t FUN_141cceab0(Context_141cceab0* context, Item_141cceab0* item)
{
    uint64_t flags = item->flags;
    if (((uint8_t)(flags >> 11) & 1) == 0 && 0.0f == item->unkBC)
        goto done;
    if (flags & 1)
        goto done;

    void* source = item->getSource();
    if (source != 0)
    {
        FUN_141ccdcc0(context->unk00, item, item->unkB0, 0, false, false, *context->unk08);
        goto done;
    }

    Node_141cceab0* node = item->getLinked();
    if (node == 0)
        goto done;

    if (node->TestFlag(14))
    {
        Node_141cceab0* child = node->getChild();
        if (child != 0)
        {
            if (context->unk00->unk169 != 0)
                FUN_1427d1000(child, context->unk00->unk160, 0);
            else
                FUN_1427d1310(child);
            FUN_141cd0920(context->unk00, child, *context->unk08);
            goto done;
        }
    }

    void* value = *context->unk08;
    Local_141cceab0 local;
    local.unk00 = context->unk00;
    local.unk08 = &value;
    FUN_141ccf370(node, &local);
done:
    return 1;
}
}   // namespace f4m_141cceab0
