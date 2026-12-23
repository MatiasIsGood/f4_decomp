// src/f4staging/f4blk_141290000_a_f2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x14129a070
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14129a070 {
#define NIPOINT3_SPECIAL_MEMBERS

static inline NiPoint3 operator+(const NiPoint3& a, const NiPoint3& b)
{
    return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z);
}

class NiCamera {
public:
    void WorldPtToScreenPtNoClip(const NiPoint3& worldPt, float& screenX, float& screenY, float extentTest) const;
};

struct LoadingMenu {
    char pad[0x1b0];
    NiCamera* pCamera;
    float fOffset;
};

struct lambda_14129a070 {
    const NiPoint3& position;
    LoadingMenu* owner;
    LoadingMenu* const& menu;
    int operator()(float aDelta) const;
};

// src: PC_PDB_2019 0x14129a070
int lambda_14129a070::operator()(float aDelta) const
{
    NiPoint3 worldPt = NiPoint3(aDelta - owner->fOffset, 0.0f, 0.0f) + position;
    float screenX = 0.0f;
    float screenY = 0.0f;
    const float extentTest = 0.00001f;
    menu->pCamera->WorldPtToScreenPtNoClip(worldPt, screenX, screenY, extentTest);
    if (!(screenX >= 0.85f))
        return -1;
    return screenX > 0.85f;
}
}   // namespace f4m_14129a070
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14129a210
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14129a210 {
#define NIPOINT3_SPECIAL_MEMBERS

static inline NiPoint3 operator+(const NiPoint3& a, const NiPoint3& b)
{
    return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z);
}

class NiCamera {
public:
    void WorldPtToScreenPtNoClip(const NiPoint3& worldPt, float& screenX, float& screenY, float extentTest) const;
};

struct LoadingMenu {
    char pad[0x1b0];
    NiCamera* pCamera;
    float fOffset;         // 0x1b8
    float fZoomOffset;     // 0x1bc
    float fHeightOffset;   // 0x1c0
};

struct lambda_14129a210 {
    const NiPoint3& position;
    LoadingMenu* owner;
    LoadingMenu* const& menu;
    int operator()(float aDelta) const;
};

// src: PC_PDB_2019 0x14129a210
int lambda_14129a210::operator()(float aDelta) const
{
    NiPoint3 worldPt = NiPoint3(0.0f, 0.0f, aDelta - owner->fZoomOffset + owner->fHeightOffset) + position;
    float screenX = 0.0f;
    float screenY = 0.0f;
    const float extentTest = 0.00001f;
    menu->pCamera->WorldPtToScreenPtNoClip(worldPt, screenX, screenY, extentTest);
    if (!(screenY >= 0.65f))
        return -1;
    return screenY > 0.65f;
}
}   // namespace f4m_14129a210
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14129a2e0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14129a2e0 {
#define NIPOINT3_SPECIAL_MEMBERS

static inline NiPoint3 operator+(const NiPoint3& a, const NiPoint3& b)
{
    return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z);
}

class NiCamera {
public:
    void WorldPtToScreenPtNoClip(const NiPoint3& worldPt, float& screenX, float& screenY, float extentTest) const;
};

struct LoadingMenu {
    char pad[0x1b0];
    NiCamera* pCamera;
    float fOffset;         // 0x1b8
    float fZoomOffset;     // 0x1bc
    float fHeightOffset;   // 0x1c0
};

struct lambda_14129a2e0 {
    const NiPoint3& position;
    LoadingMenu* owner;
    LoadingMenu* const& menu;
    int operator()(float aDelta) const;
};

// src: PC_PDB_2019 0x14129a2e0
int lambda_14129a2e0::operator()(float aDelta) const
{
    NiPoint3 worldPt = NiPoint3(0.0f, 0.0f, aDelta + owner->fZoomOffset + owner->fHeightOffset) + position;
    float screenX = 0.0f;
    float screenY = 0.0f;
    const float extentTest = 0.00001f;
    menu->pCamera->WorldPtToScreenPtNoClip(worldPt, screenX, screenY, extentTest);
    if (!(screenY >= 0.35f))
        return -1;
    return screenY > 0.35f;
}
}   // namespace f4m_14129a2e0
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
