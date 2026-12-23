// src/f4staging/f4blk_1427d0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x1427d60b0
namespace f4m_1427d60b0 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface1427d60b0_37 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface1427d60b0_22 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void FUN_1427d60b0(uint64_t arg1)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x1b8);
    if (!(value131 == 0)) {
        const uint32_t atomicValue251 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value131)->value));
        if (!(atomicValue251 != 0)) {
            const uint64_t value311 = *reinterpret_cast<const uint64_t*>(value131);
            reinterpret_cast<DispatchInterface1427d60b0_22*>(value131)->Invoke();
        }
    }
    const uint64_t value371 = *reinterpret_cast<const uint64_t*>(arg1 + 0x68);
    if (!(value371 == 0)) {
        const uint32_t atomicValue461 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value371)->value));
        if (!(atomicValue461 != 0)) {
            const uint64_t value521 = *reinterpret_cast<const uint64_t*>(value371);
            reinterpret_cast<DispatchInterface1427d60b0_37*>(value371)->Invoke();
        }
    }
}
}   // namespace f4m_1427d60b0

// @f4 0x1427d6100
namespace f4m_1427d6100 {
extern uint8_t DAT_146721bc4;
extern float DAT_1467333d4;
extern float DAT_1467333d8;

void FUN_1427d6100(uint8_t value)
{
    DAT_146721bc4 = value;
    DAT_1467333d4 = 200000.0f;
    DAT_1467333d8 = 40000000000.0f;
}
}   // namespace f4m_1427d6100

// @f4 0x1427d6130
namespace f4m_1427d6130 {
extern "C" void FUN_1427d7d70(void* arg1, void** arg2);

extern "C" void FUN_1427d6130(void* param_rcx, void* param_rdx)
{
    if (param_rcx != nullptr)
    {
        void* ptr = param_rdx;
        FUN_1427d7d70(param_rcx, &ptr);
    }
}
}   // namespace f4m_1427d6130

// @f4 0x1427d6160
namespace f4m_1427d6160 {
extern "C" void FUN_1427d7e30(void* arg1, void** arg2);

extern "C" void FUN_1427d6160(void* param_rcx, void* param_rdx)
{
    if (param_rcx != nullptr)
    {
        void* ptr = param_rdx;
        FUN_1427d7e30(param_rcx, &ptr);
    }
}
}   // namespace f4m_1427d6160

// @f4 0x1427d6190
namespace f4m_1427d6190 {
extern void* DAT_146721b70[];

// Stores value in slot index of the global table at 0x146721b70.
void FUN_1427d6190(int32_t index, void* value)
{
    DAT_146721b70[index] = value;
}
}   // namespace f4m_1427d6190

// @f4 0x1427d61b0
namespace f4m_1427d61b0 {
extern void* DAT_146721b70[];
void FUN_142812b50(void* entry);

// Calls FUN_142812b50 on slot index of the table at 0x146721b70.
void FUN_1427d61b0(int32_t index)
{
    FUN_142812b50(DAT_146721b70[index]);
}
}   // namespace f4m_1427d61b0

// @f4 0x1427d61d0
namespace f4m_1427d61d0 {
extern void* DAT_146721b70[];

// The pointer at +0x230 of entry index of the table at 0x146721b70.
void* FUN_1427d61d0(int32_t index)
{
    return *reinterpret_cast<void**>(static_cast<char*>(DAT_146721b70[index]) + 0x230);
}
}   // namespace f4m_1427d61d0

// @f4 0x1427d6390
namespace f4m_1427d6390 {
int32_t FUN_141c96bf0(const char* text);

// True for an empty or missing text, or one FUN_141c96bf0 does not classify as 3.
bool FUN_1427d6390(const char* text)
{
    if (text && *text) {
        return FUN_141c96bf0(text) != 3;
    }
    return true;
}
}   // namespace f4m_1427d6390

// @f4 0x1427d63c0
namespace f4m_1427d63c0 {
extern uint32_t DAT_146721ab8;
extern void* DAT_146722db0[];
extern void* DAT_146722ef0[];
extern void* DAT_146722ee8;
extern void* DAT_146723028;

// Selects entry index of both tables (entry 0 when it is empty) as the current pair.
void FUN_1427d63c0(uint32_t index)
{
    DAT_146721ab8 = index;
    void* first = DAT_146722db0[index];
    if (!first) {
        first = DAT_146722db0[0];
    }
    DAT_146722ee8 = first;
    void* second = DAT_146722ef0[index];
    if (!second) {
        second = DAT_146722ef0[0];
    }
    DAT_146723028 = second;
}
}   // namespace f4m_1427d63c0

// @f4 0x1427d6420
namespace f4m_1427d6420 {
class NiColor {
public:
    float r, g, b;
};
class NiColorA {
public:
    float r, g, b, a;
};
class NiPoint4 {
public:
    float x, y, z, w;

    // Q14: Matrix rows use component-wise assignment.
    NiPoint4& operator=(const NiPoint4& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        w = other.w;
        return *this;
    }
};
class __declspec(align(16)) NiMatrix3 {
public:
    NiPoint4 entry[3];
};
class NiTransform {
public:
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};
class BSShaderManager {
public:
    static void SetFlatAmbientColor(const NiColor& arColor);
};

extern NiColor DAT_146722030[3][2];
extern const NiMatrix3 DAT_145c08e40;
extern NiTransform DAT_146721c30;
extern const NiColorA DAT_143848cb0;
extern __declspec(align(16)) NiColorA DAT_146721cb0;
extern bool DAT_146721cc0;

// src: PC_PDB_2019 0x1427d6420
void BSShaderManager::SetFlatAmbientColor(const NiColor& arColor) {
    for (unsigned axis = 0; axis < 3; ++axis) {
        for (unsigned side = 0; side < 2; ++side)
            DAT_146722030[axis][side] = arColor;
    }
    DAT_146721c30.rotate = DAT_145c08e40;
    DAT_146721c30.translate.x = arColor.r;
    DAT_146721c30.translate.y = arColor.g;
    DAT_146721c30.translate.z = arColor.b;
    DAT_146721c30.scale = 1.0f;
    DAT_146721cb0 = DAT_143848cb0;
    DAT_146721cc0 = false;
}
}   // namespace f4m_1427d6420

// @f4 0x1427d64e0
namespace f4m_1427d64e0 {
struct AxisPoint {
    float x, y, z;
    AxisPoint() {}
    AxisPoint(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}
    AxisPoint operator+(const AxisPoint& rhs) const {
        AxisPoint result = *this;
        result.x += rhs.x;
        result.y += rhs.y;
        result.z += rhs.z;
        return result;
    }
    AxisPoint operator-(const AxisPoint& rhs) const {
        AxisPoint result = *this;
        result.x -= rhs.x;
        result.y -= rhs.y;
        result.z -= rhs.z;
        return result;
    }
    AxisPoint operator*(float scale) const {
        return AxisPoint(x * scale, y * scale, z * scale);
    }
};

struct AxisLine {
    AxisPoint ends[2];
};

struct AxisTransformRow {
    AxisPoint direction;
    float w;
};

struct AxisTransform {
    AxisTransformRow basis[3];
    AxisPoint translation;
    float scale;
};

extern AxisPoint DAT_145c0a048;
extern AxisLine DAT_146722030[3];
extern AxisTransform DAT_146721c30;

extern AxisPoint DAT_146721cb0;
extern float DAT_146721cbc;
extern bool DAT_146721cc0;

void FUN_1427d64e0(const AxisLine* lines, const AxisPoint& weights, float scale)
{
    AxisPoint center = DAT_145c0a048;
    for (int i = 0; i < 3; ++i) {
        const AxisPoint& start = lines[i].ends[0];
        const AxisPoint& end = lines[i].ends[1];
        DAT_146722030[i].ends[0] = start;
        DAT_146722030[i].ends[1] = end;
        const AxisPoint sum = start + end;
        center.x += sum.x;
        center.y += sum.y;
        center.z += sum.z;
        DAT_146721c30.basis[i].direction = (end - start) * 0.5f;
    }
    DAT_146721c30.translation = center * (1.0f / 6.0f);
    DAT_146721c30.scale = 1.0f;
    DAT_146721cc0 = weights.x + weights.y + weights.z > 0.0f;
    DAT_146721cb0.x = weights.x;
    DAT_146721cb0.y = weights.y;
    DAT_146721cb0.z = weights.z;
    DAT_146721cbc = scale > 1.0f ? scale : 1.0f;
}
}   // namespace f4m_1427d64e0

// @f4 0x1427d67b0
namespace f4m_1427d67b0 {
struct AxisPoint {
    float x, y, z;

    float &operator[](unsigned axis) {
        return (&x)[axis];
    }
};

struct __declspec(align(16)) AxisVector {
    union {
        float v[4];
        __m128 reg;
    };
    AxisVector &operator+=(AxisVector rhs) {
        reg = _mm_add_ps(reg, rhs.reg);
        return *this;
    }
    AxisVector operator+(AxisVector rhs) const {
        AxisVector sum = *this;
        sum += rhs;
        return sum;
    }
};

struct AxisLine {
    AxisPoint ends[2];
};

struct AxisTransform {
    float basis[3][4];
    AxisPoint translation;
    float scale;
};

extern AxisLine DAT_146722030[3];
extern AxisTransform DAT_146721c30;
extern AxisPoint DAT_145c08da0;

void FUN_1427d67b0(AxisLine *lines, bool cached) {
    if (cached) {
        for (unsigned i = 0; i < 3; ++i)
            for (int j = 0; j < 2; ++j) {
                lines[i].ends[j] = DAT_146722030[i].ends[j];
            }
        return;
    }

    for (unsigned axis = 0; axis < 3; ++axis) {
        for (unsigned end = 0; end < 2; ++end) {
            AxisPoint unit = DAT_145c08da0;
            unit[axis] = end ? 1.0f : -1.0f;
            const AxisTransform &t = DAT_146721c30;
            AxisVector offset;
            offset.v[0] = t.translation.x;
            offset.v[1] = t.translation.y;
            offset.v[2] = t.translation.z;
            __declspec(align(16)) float rotated[4];
            rotated[0] = t.basis[1][0] * unit.y + t.basis[0][0] * unit.x + t.basis[2][0] * unit.z;
            rotated[1] = t.basis[1][1] * unit.y + t.basis[0][1] * unit.x + t.basis[2][1] * unit.z;
            rotated[2] = t.basis[1][2] * unit.y + t.basis[0][2] * unit.x + t.basis[2][2] * unit.z;
            AxisVector step;
            step.reg = _mm_mul_ps(_mm_load_ps(rotated), _mm_set1_ps(t.scale));
            AxisVector result = offset + step;
            __m128 point = result.reg;
            lines[axis].ends[end].x = point.m128_f32[0];
            lines[axis].ends[end].y = point.m128_f32[1];
            lines[axis].ends[end].z = point.m128_f32[2];
        }
    }
}
}   // namespace f4m_1427d67b0

// @f4 0x1427d69c0
namespace f4m_1427d69c0 {
struct AxisPoint {
    float x, y, z;
    AxisPoint() {}
    AxisPoint(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}
    AxisPoint operator+(const AxisPoint& rhs) const {
        AxisPoint result = *this;
        result.x += rhs.x;
        result.y += rhs.y;
        result.z += rhs.z;
        return result;
    }
    AxisPoint operator-(const AxisPoint& rhs) const {
        AxisPoint result = *this;
        result.x -= rhs.x;
        result.y -= rhs.y;
        result.z -= rhs.z;
        return result;
    }
    AxisPoint operator*(float scale) const {
        return AxisPoint(x * scale, y * scale, z * scale);
    }
};

struct AxisLine {
    AxisPoint ends[2];
};

struct AxisTransformRow {
    AxisPoint direction;
    float w;
};

struct AxisTransform {
    AxisTransformRow basis[3];
    AxisPoint translation;
    float scale;
};

extern AxisPoint DAT_145c0a048;
extern AxisLine DAT_146722080[3];
extern AxisTransform DAT_146721c70;

void FUN_1427d69c0(const AxisLine* lines)
{
    AxisPoint center = DAT_145c0a048;
    for (int i = 0; i < 3; ++i) {
        const AxisPoint& start = lines[i].ends[0];
        const AxisPoint& end = lines[i].ends[1];
        DAT_146722080[i].ends[0] = start;
        DAT_146722080[i].ends[1] = end;
        const AxisPoint sum = start + end;
        center.x += sum.x;
        center.y += sum.y;
        center.z += sum.z;
        DAT_146721c70.basis[i].direction = (end - start) * 0.5f;
    }
    DAT_146721c70.translation = center * (1.0f / 6.0f);
    DAT_146721c70.scale = 1.0f;
}
}   // namespace f4m_1427d69c0

// @f4 0x1427d6c20
namespace f4m_1427d6c20 {
struct AxisPoint {
    union {
        struct {
            float x, y, z;
        };
        float coordinates[3];
    };

    float& operator[](unsigned axis) {
        return coordinates[axis];
    }
};

struct __declspec(align(16)) AxisVector {
    // Only the three spatial lanes are stored in an endpoint.
    union {
        float coordinates[3];
        __m128 packed;
    };

    AxisVector operator*(float scale) const {
        AxisVector result;
        result.packed = _mm_mul_ps(_mm_load_ps(packed.m128_f32), _mm_set1_ps(scale));
        return result;
    }

    AxisVector& operator+=(AxisVector rhs) {
        packed = _mm_add_ps(packed, rhs.packed);
        return *this;
    }

    AxisVector operator+(AxisVector rhs) const {
        AxisVector sum = *this;
        sum += rhs;
        return sum;
    }
};

struct AxisLine {
    AxisPoint ends[2];
};

struct AxisTransform {
    float basis[3][4];
    AxisPoint translation;
    float scale;
};

extern AxisLine DAT_146722080[3];
extern AxisTransform DAT_146721c70;
extern AxisPoint DAT_145c08da0;

void FUN_1427d6c20(AxisLine* lines, bool cached) {
    if (cached) {
        for (unsigned axis = 0; axis < 3; ++axis) {
            for (int end = 0; end < 2; ++end) {
                lines[axis].ends[end] = DAT_146722080[axis].ends[end];
            }
        }
        return;
    }

    for (unsigned axis = 0; axis < 3; ++axis) {
        for (unsigned end = 0; end < 2; ++end) {
            AxisPoint unit = DAT_145c08da0;
            unit[axis] = end ? 1.0f : -1.0f;
            const AxisTransform& transform = DAT_146721c70;
            AxisVector offset;
            offset.coordinates[0] = transform.translation.x;
            offset.coordinates[1] = transform.translation.y;
            offset.coordinates[2] = transform.translation.z;
            AxisVector rotated;
            rotated.coordinates[0] = transform.basis[1][0] * unit.y + transform.basis[0][0] * unit.x +
                                     transform.basis[2][0] * unit.z;
            rotated.coordinates[1] = transform.basis[1][1] * unit.y + transform.basis[0][1] * unit.x +
                                     transform.basis[2][1] * unit.z;
            rotated.coordinates[2] = transform.basis[1][2] * unit.y + transform.basis[0][2] * unit.x +
                                     transform.basis[2][2] * unit.z;
            const AxisVector result = offset + rotated * transform.scale;
            lines[axis].ends[end].x = result.coordinates[0];
            lines[axis].ends[end].y = result.coordinates[1];
            lines[axis].ends[end].z = result.coordinates[2];
        }
    }
}
}   // namespace f4m_1427d6c20

// @f4 0x1427d6e30
namespace f4m_1427d6e30 {
// Does nothing (an empty override or callback).
void FUN_1427d6e30()
{
}
}   // namespace f4m_1427d6e30

// @f4 0x1427d6e40
namespace f4m_1427d6e40 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint8_t DAT_146721f60[];
extern uint64_t DAT_1467220e8;
extern void FUN_141b48090(uint8_t);
extern void FUN_1427d9dd0(uint64_t);
extern void FUN_14283b040(void);
extern void FUN_142860370(void);
extern void FUN_142860520(void);
extern void FUN_14286e0f0(void);

void FUN_1427d6e40(uint8_t argument1)
{
  int64_t *value1;
  int64_t *value2;
  int64_t value3;

  FUN_141b48090((uint8_t)(1));
  value2 = (int64_t *)DAT_146721f60;
  value3 = 0xd;
  do {
    value1 = (int64_t *)*value2;
    if (value1 != (int64_t *)0x0) {
      ((Callback2V)(*(uint64_t *)(*value1 + 0x58)))((uint64_t)(value1), (uint64_t)(argument1));
    }
    value2 = value2 + 1;
    value3 = value3 + -1;
  } while (value3 != 0);
  FUN_1427d9dd0((uint64_t)(DAT_1467220e8));
  FUN_142860370();
  FUN_14283b040();
  FUN_142860520();
  FUN_14286e0f0();
  return;
}
}   // namespace f4m_1427d6e40

// @f4 0x1427d6ec0
namespace f4m_1427d6ec0 {
// Does nothing (an empty override or callback).
void FUN_1427d6ec0()
{
}
}   // namespace f4m_1427d6ec0

// @f4 0x1427d6ed0
namespace f4m_1427d6ed0 {
// Does nothing (an empty override or callback).
void FUN_1427d6ed0()
{
}
}   // namespace f4m_1427d6ed0

// @f4 0x1427d6ee0
namespace f4m_1427d6ee0 {
// Does nothing (an empty override or callback).
void FUN_1427d6ee0()
{
}
}   // namespace f4m_1427d6ee0

// @f4 0x1427d6ef0
namespace f4m_1427d6ef0 {
// BSShaderManager::SetLoadedRange  // src: PDB 1.10.155
// Stores the loaded rectangle's centre and half-extents into the global range.

extern float DAT_146721bb4; // r
extern float DAT_146721bb8; // g
extern float DAT_146721bbc; // b
extern float DAT_146721bc0; // a

struct tagRECT {
    int left;
    int top;
    int right;
    int bottom;
};

void FUN_1427d6ef0(tagRECT* apLoadedRect)
{
    int halfWidth = (apLoadedRect->right - apLoadedRect->left) / 2;
    int halfHeight = (apLoadedRect->top - apLoadedRect->bottom) / 2;

    DAT_146721bb4 = (float)apLoadedRect->left + (float)halfWidth;
    DAT_146721bb8 = (float)apLoadedRect->bottom + (float)halfHeight;
    DAT_146721bbc = (float)halfWidth;
    DAT_146721bc0 = (float)halfHeight;
}
}   // namespace f4m_1427d6ef0

// @f4 0x1427d6f60
namespace f4m_1427d6f60 {
struct Node_1427d6f60
{
    uint32_t        FUN_141cbcd50();               // child count
    Node_1427d6f60* FUN_141cbcd30(uint32_t index); // child
};

struct Root_1427d6f60
{
    uint8_t         unk000[0x238];
    Node_1427d6f60* children; // 0x238
};

extern Root_1427d6f60* DAT_146721b70;

inline Node_1427d6f60* Children_1427d6f60()
{
    return DAT_146721b70->children;
}

void FUN_1428201d0(void* object);

// Processes the root and then each of its children.
void FUN_1427d6f60()
{
    FUN_1428201d0(DAT_146721b70);
    if (Children_1427d6f60())
    {
        for (uint32_t i = 0; i < Children_1427d6f60()->FUN_141cbcd50(); ++i)
        {
            FUN_1428201d0(Children_1427d6f60()->FUN_141cbcd30(i));
        }
    }
}
}   // namespace f4m_1427d6f60

// @f4 0x1427d6ff0
namespace f4m_1427d6ff0 {
extern void* DAT_146721ab0;

void* FUN_1427d6ff0()
{
    return DAT_146721ab0;
}
}   // namespace f4m_1427d6ff0
