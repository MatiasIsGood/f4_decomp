// src/f4staging/f4blk_141280000_f_f2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x14128f880
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14128f880 {
#define NIPOINT3_SPECIAL_MEMBERS

static inline NiPoint3 operator+(const NiPoint3& a, const NiPoint3& b)
{
    return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z);
}

class NiCamera {
public:
    void WorldPtToScreenPtNoClip(const NiPoint3& worldPt, float& screenX, float& screenY, float extentTest) const;
};

struct Inventory3DManager {
    char pad[0x30];
    float fOffset30;      // 0x30
    float fZoomOffset;     // 0x34
    float fHeightOffset;   // 0x38
};

struct lambda_14128f880 {
    const NiPoint3& position;
    Inventory3DManager* owner;
    NiCamera* const& camera;
    int operator()(float aDelta) const;
};

// src: PC_PDB_2019 0x14128f880
int lambda_14128f880::operator()(float aDelta) const
{
    NiPoint3 worldPt = NiPoint3(aDelta - owner->fOffset30, 0.0f, 0.0f) + position;
    float screenX = 0.0f;
    float screenY = 0.0f;
    const float extentTest = 0.00001f;
    camera->WorldPtToScreenPtNoClip(worldPt, screenX, screenY, extentTest);
    if (!(screenX >= 0.7f))
        return -1;
    return screenX > 0.7f;
}
}   // namespace f4m_14128f880
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14128f940
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14128f940 {
#define NIPOINT3_SPECIAL_MEMBERS

static inline NiPoint3 operator+(const NiPoint3& a, const NiPoint3& b)
{
    return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z);
}

class NiCamera {
public:
    void WorldPtToScreenPtNoClip(const NiPoint3& worldPt, float& screenX, float& screenY, float extentTest) const;
};

struct Inventory3DItem {
    char pad[1];
};


struct Inventory3DOwner {
    void* vtable;
    void* parent;
    void* firstChild;
    void* secondChild;
    void* thirdChild;
    void* fourthChild;
    float offsetX;
};

struct CameraHolder {
    NiCamera* camera;
};

struct lambda_14128f940 {
    NiPoint3* position;
    Inventory3DOwner* owner;
    CameraHolder* holder;
    int operator()(float aDelta) const;
};

// src: PC_PDB_2019 0x14128f940
int lambda_14128f940::operator()(float aDelta) const
{
    NiPoint3 worldPt = NiPoint3(aDelta + owner->offsetX, 0.0f, 0.0f) + *position;
    float screenX = 0.0f;
    float screenY = 0.0f;
    const float extentTest = 0.00001f;
    holder->camera->WorldPtToScreenPtNoClip(worldPt, screenX, screenY, extentTest);
    if (!(screenX >= 0.25f))
        return -1;
    return screenX > 0.25f;
}
}   // namespace f4m_14128f940
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14128fa00
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14128fa00 {
#define NIPOINT3_SPECIAL_MEMBERS

static inline NiPoint3 operator+(const NiPoint3& a, const NiPoint3& b)
{
    return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z);
}

class NiCamera {
public:
    void WorldPtToScreenPtNoClip(const NiPoint3& worldPt, float& screenX, float& screenY, float extentTest) const;
};

struct Inventory3DManager {
    char pad[0x34];
    float fZoomOffset;     // 0x34
    float fHeightOffset;   // 0x38
};

struct OffsetLambda {
    const NiPoint3& position;
    Inventory3DManager* owner;
    NiCamera* const& camera;
    int operator()(float aDelta) const;
};

// src: PC_PDB_2019 0x14128fa00
int OffsetLambda::operator()(float aDelta) const
{
    NiPoint3 worldPt = NiPoint3(0.0f, 0.0f, aDelta - owner->fZoomOffset + owner->fHeightOffset) + position;
    float screenX = 0.0f;
    float screenY = 0.0f;
    const float extentTest = 0.00001f;
    camera->WorldPtToScreenPtNoClip(worldPt, screenX, screenY, extentTest);
    if (!(screenY >= 0.7f))
        return -1;
    return screenY > 0.7f;
}
}   // namespace f4m_14128fa00
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14128fac0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14128fac0 {
#define NIPOINT3_SPECIAL_MEMBERS

static inline NiPoint3 operator+(const NiPoint3& a, const NiPoint3& b)
{
    return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z);
}

class NiCamera {
public:
    void WorldPtToScreenPtNoClip(const NiPoint3& worldPt, float& screenX, float& screenY, float extentTest) const;
};

struct Inventory3DManager {
    char pad[0x34];
    float fZoomOffset;     // 0x34
    float fHeightOffset;   // 0x38
};

struct lambda_14128fac0 {
    const NiPoint3& position;
    Inventory3DManager* owner;
    NiCamera* const& camera;
    int operator()(float aDelta) const;
};

// src: PC_PDB_2019 0x14128fac0
int lambda_14128fac0::operator()(float aDelta) const
{
    NiPoint3 worldPt = NiPoint3(0.0f, 0.0f, aDelta + owner->fZoomOffset + owner->fHeightOffset) + position;
    float screenX = 0.0f;
    float screenY = 0.0f;
    const float extentTest = 0.00001f;
    camera->WorldPtToScreenPtNoClip(worldPt, screenX, screenY, extentTest);
    if (!(screenY >= 0.25f))
        return -1;
    return screenY > 0.25f;
}
}   // namespace f4m_14128fac0
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
