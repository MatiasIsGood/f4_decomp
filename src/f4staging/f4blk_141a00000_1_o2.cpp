// src/f4staging/f4blk_141a00000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141a01030
namespace f4m_141a01030 {
namespace hkbInternal
{
    struct lua_State;
    const char* lua_pushfstring(lua_State* L, const char* fmt, ...);
}

// src: Havok SDK (hkVector4f holds one __m128; operator() reads a component)
class hkVector4f
{
public:
    float operator()(int i) const { return m_quad.m128_f32[i]; }

    __m128 m_quad;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

class hkQsTransformf
{
public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

class hkbLuaBase
{
private:
    static hkQsTransformf& hkQsTransform_check(hkbInternal::lua_State* L, int index);
    static int hkQsTransform___tostring(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x141a01030
int hkbLuaBase::hkQsTransform___tostring(hkbInternal::lua_State* L)
{
    const hkQsTransformf& t = hkQsTransform_check(L, 1);
    hkbInternal::lua_pushfstring(L, "Translation: %f %f %f  Rotation: %f %f %f %f  Scale: %f %f %f",
        t.m_translation(0), t.m_translation(1), t.m_translation(2),
        t.m_rotation.m_vec(0), t.m_rotation.m_vec(1), t.m_rotation.m_vec(2), t.m_rotation.m_vec(3),
        t.m_scale(0), t.m_scale(1), t.m_scale(2));
    return 1;
}
}   // namespace f4m_141a01030

// @f4 0x141a01130
namespace f4m_141a01130 {
extern uint8_t DAT_142df3128[];
extern uint8_t DAT_142df3150[];
extern void FUN_141a0fec0(uint64_t, uint64_t);
extern void FUN_141a10380(uint64_t, uint64_t, uint64_t);
extern void FUN_141a56400(uint64_t, uint64_t);
extern void FUN_141a56460(uint64_t, uint64_t);
extern void FUN_141a56570(uint64_t, uint64_t);

uint64_t FUN_141a01130(uint64_t argument1)
{
  FUN_141a0fec0((uint64_t)(argument1), (uint64_t)("Havok.hkQsTransform"));
  FUN_141a56400((uint64_t)(argument1), (uint64_t)("__index"));
  FUN_141a56460((uint64_t)(argument1), (uint64_t)(0xfffffffe));
  FUN_141a56570((uint64_t)(argument1), (uint64_t)(0xfffffffd));
  FUN_141a10380((uint64_t)(argument1), (uint64_t)(0), (uint64_t)(DAT_142df3150));
  FUN_141a10380((uint64_t)(argument1), (uint64_t)("hkQsTransform"), (uint64_t)(DAT_142df3128));
  return 1;
}
}   // namespace f4m_141a01130

// @f4 0x141a011b0
namespace f4m_141a011b0 {
extern const char DAT_142df3080[];

namespace hkbInternal
{
    struct lua_State;
    int __cdecl luaL_error(lua_State* L, const char* fmt, ...);
}

class hkbLuaBase
{
private:
    static hkQsTransformf& __cdecl hkQsTransform_check(hkbInternal::lua_State* L, int idx);
    static bool __cdecl hkQsTransform_isType(hkbInternal::lua_State* L, int idx);
    static hkQsTransformf& __cdecl hkQsTransform_push(hkbInternal::lua_State* L, const hkQsTransformf& val);
    static bool __cdecl hkVector4_isType(hkbInternal::lua_State* L, int idx);
    static hkVector4f& __cdecl hkVector4_check(hkbInternal::lua_State* L, int idx);
    static hkVector4f& __cdecl hkVector4_push(hkbInternal::lua_State* L, const hkVector4f& val);
    static int __cdecl hkQsTransform___mul(hkbInternal::lua_State* L);
};

static inline void mulRotScale(hkQsTransformf& out, const hkQsTransformf& a, const hkQsTransformf* __restrict b)
{
    out.m_rotation.setMul(a.m_rotation, b->m_rotation);
    out.m_scale.setMul(a.m_scale, b->m_scale);
}

// src: PDB 1.10.155
int hkbLuaBase::hkQsTransform___mul(hkbInternal::lua_State* L)
{
    hkQsTransformf& u = hkQsTransform_check(L, 1);
    if (hkQsTransform_isType(L, 2))
    {
        hkQsTransformf tmp;
        const hkQsTransformf* __restrict b = &hkQsTransform_check(L, 2);
        hkVector4f extraTrans;
        extraTrans._setRotatedDir(u.m_rotation, b->m_translation);
        tmp.m_translation.setAdd(u.m_translation, extraTrans);
        mulRotScale(tmp, u, b);
        hkQsTransform_push(L, tmp);
    }
    else if (hkVector4_isType(L, 2))
    {
        hkVector4f v = hkVector4_check(L, 2);
        hkVector4f tmp;
        tmp.setTransformedPos(u, v);
        hkVector4_push(L, tmp);
    }
    else
    {
        hkbInternal::luaL_error(L, DAT_142df3080);
    }
    return 1;
}
}   // namespace f4m_141a011b0

// @f4 0x141a01360
namespace f4m_141a01360 {
// src: PC_PDB_2019 0x141a01360

namespace hkbInternal
{
	struct lua_State;
}

class hkbLuaBase
{
private:
	static hkQsTransformf& __cdecl hkQsTransform_check(hkbInternal::lua_State* L, int idx);
	static hkQsTransformf& __cdecl hkQsTransform_push(hkbInternal::lua_State* L, const hkQsTransformf& val);
	static int __cdecl hkQsTransform___div(hkbInternal::lua_State* L);
};

static inline void mulRotScale(hkQsTransformf& out, const hkQsTransformf* __restrict a, const hkQuaternionf& invRot, const hkVector4f& invScale)
{
	out.m_rotation.setMul(a->m_rotation, invRot);
	out.m_scale.setMul(a->m_scale, invScale);
}

int hkbLuaBase::hkQsTransform___div(hkbInternal::lua_State* L)
{
	const hkQsTransformf* __restrict b = &hkQsTransform_check(L, 2);
	const hkQsTransformf* __restrict a = &hkQsTransform_check(L, 1);
	hkQsTransformf tmp;
	tmp.m_translation.setRotatedInverseDir(b->m_rotation, b->m_translation);
	hkVector4f invTrans;
	invTrans.setNeg<4>(tmp.m_translation);
	hkQuaternionf invRot;
	invRot.setInverse(b->m_rotation);
	hkVector4f invScale;
	invScale.setReciprocal(b->m_scale);
	invScale.zeroComponent<3>();
	hkVector4f extraTrans;
	extraTrans._setRotatedDir(a->m_rotation, invTrans);
	tmp.m_translation.setAdd(a->m_translation, extraTrans);
	mulRotScale(tmp, a, invRot, invScale);
	hkQsTransform_push(L, tmp);
	return 1;
}
}   // namespace f4m_141a01360

// @f4 0x141a01610
namespace f4m_141a01610 {
// FUN_141a01610: 306 bytes.
// Real name (PC_PDB_2019): hkbLuaBase::hkDebugDisplay_showPoint
// Declaration: static int hkbLuaBase::hkDebugDisplay_showPoint(hkbInternal::lua_State* L)
// Decorated: ?hkDebugDisplay_showPoint@hkbLuaBase@@CAHPEAUlua_State@hkbInternal@@@Z
// Locals: pos
// Original source file: Havok/Behavior/Behavior/Generator/Script/Lua/hkbLuaBase.cpp
// Tag it: // src: PC_PDB_2019 0x141a01610   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x141a01610` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


namespace hkbInternal
{
    struct lua_State;

    int lua_gettop(lua_State* L);
    float luaL_checknumber(lua_State* L, int narg);
    int luaL_error(lua_State* L, const char* fmt, ...);
}

using hkbInternal::lua_State;

class hkVector4f;

class hkDebugDisplay
{
public:
    void displayStar(const hkVector4f& position, float scale, unsigned int color, int id, int tag);
};

class hkbLuaBase
{
public:
    static int hkDebugDisplay_showPoint(lua_State* L);

private:
    static hkVector4f& hkVector4_check(lua_State* L, int narg);
};

extern const unsigned int DAT_142defa18;     // default point color
extern const float DAT_142c49180;            // star size
extern hkDebugDisplay* DAT_145b07bc8;        // hkDebugDisplay singleton
extern int DAT_145b07bd0;                    // debug display tag

// src: PC_PDB_2019 0x141a01610
int hkbLuaBase::hkDebugDisplay_showPoint(lua_State* L)
{
    unsigned int color = DAT_142defa18;
    __m128 point;

    switch (hkbInternal::lua_gettop(L)) {
    case 2:
        color = (unsigned int)hkbInternal::luaL_checknumber(L, 2);
    case 1:
        point = reinterpret_cast<const __m128&>(hkVector4_check(L, 1));
        break;
    case 4:
        color = (unsigned int)hkbInternal::luaL_checknumber(L, 4);
    case 3:
        {
            float x = hkbInternal::luaL_checknumber(L, 1);
            float y = hkbInternal::luaL_checknumber(L, 2);
            float z = hkbInternal::luaL_checknumber(L, 3);
            point = _mm_setr_ps(x, y, z, 0.0f);
        }
        break;
    default:
        hkbInternal::luaL_error(L, "Error: %s expected %s arguments, found %d.", "hkDebugDisplay.showPoint", "1, 2, 3 or 4", hkbInternal::lua_gettop(L));
        break;
    }

    DAT_145b07bc8->displayStar(reinterpret_cast<const hkVector4f&>(point), DAT_142c49180, color | 0xff000000, 0, DAT_145b07bd0);
    return 1;
}
}   // namespace f4m_141a01610

// @f4 0x141a01750
namespace f4m_141a01750 {
extern "C" int FUN_141a55fc0(void* L);
extern "C" float FUN_141a0f6e0(void* L, int idx);
extern "C" int FUN_141a0f9b0(void* L, const char* fmt, const char* a, const char* b, int n);
extern "C" hkVector4f* FUN_1419fdf90(void* L, int idx);
extern "C" void FUN_1418e7f10(void* self, const hkVector4f* a, const hkVector4f* b, unsigned int color, int p5, int p6);

extern "C" int DAT_142defa18;
extern "C" int DAT_145b07bd0;
extern "C" void* DAT_145b07bc8;
extern "C" const char DAT_142df3410[];
extern "C" const char DAT_142df3420[];
extern "C" const char DAT_142df1db8[];

// src: PC_PDB_2019 0x141a01750
int FUN_141a01750(void* L)
{
    int color = DAT_142defa18;
    hkVector4f start;
    hkVector4f end;
    int argc = FUN_141a55fc0(L);
    switch (argc)
    {
    case 2:
        start = *FUN_1419fdf90(L, 1);
        end = *FUN_1419fdf90(L, 2);
        break;
    case 3:
        color = (int)(int64_t)FUN_141a0f6e0(L, 3);
        start = *FUN_1419fdf90(L, 1);
        end = *FUN_1419fdf90(L, 2);
        break;
    case 7:
        color = (int)(int64_t)FUN_141a0f6e0(L, 7);
    case 6:
    {
        float f1 = FUN_141a0f6e0(L, 1);
        float f2 = FUN_141a0f6e0(L, 2);
        float f3 = FUN_141a0f6e0(L, 3);
        start = hkVector4f(f1, f2, f3, 0.0f);
        float f4 = FUN_141a0f6e0(L, 4);
        float f5 = FUN_141a0f6e0(L, 5);
        float f6 = FUN_141a0f6e0(L, 6);
        end = hkVector4f(f4, f5, f6, 0.0f);
        break;
    }
    default:
    {
        int n = FUN_141a55fc0(L);
        FUN_141a0f9b0(L, DAT_142df1db8, DAT_142df3420, DAT_142df3410, n);
        break;
    }
    }

    unsigned int c = (unsigned int)(color | 0xff000000);
    int v = DAT_145b07bd0;
    FUN_1418e7f10(DAT_145b07bc8, &start, &end, c, 0, v);
    return 1;
}
}   // namespace f4m_141a01750

// @f4 0x141a01c00
namespace f4m_141a01c00 {
// FUN_141a01c00: 72 bytes.
// Real name (PC_PDB_2019): hkbBehaviorGraph::setVariableValueQuad<hkQuaternionf>
// Declaration: void hkbBehaviorGraph::setVariableValueQuad<hkQuaternionf>(int externalVariableIndex, hkQuaternionf const& value)
// Decorated: ??$setVariableValueQuad@VhkQuaternionf@@@hkbBehaviorGraph@@QEAAXHAEBVhkQuaternionf@@@Z
// Original source file: Havok/Behavior/Behavior/Generator/Script/Lua/hkbLuaBase.cpp
// Tag it: // src: PC_PDB_2019 0x141a01c00   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x141a01c00` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`



class hkSymbolIdMapBase
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual int internalIdFromExternalId(int externalId) const;   // 0x28
};

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

struct hkbVariableValueSet
{
    char pad00[0x10];
    int* m_indexMapping;                // 0x10
    char pad18[8];
    hkVector4f* m_quadVariableValues;   // 0x20
};

class hkbGenerator
{
public:
    virtual void Slot0();
    char pad[0x88 - 8];
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    template <typename T>
    void setVariableValueQuad(int externalVariableIndex, const T& value);

    char pad88[0x100 - 0x88];
    hkSymbolIdMapBase* m_variableIdMap;         // 0x100
    char pad108[0x110 - 0x108];
    hkbVariableValueSet* m_variableValueSet;    // 0x110
};

template <>
// src: PC_PDB_2019 0x141a01c00
void hkbBehaviorGraph::setVariableValueQuad<hkQuaternionf>(int externalVariableIndex, const hkQuaternionf& value)
{
    int internalIndex = m_variableIdMap->internalIdFromExternalId(externalVariableIndex);
    int index = m_variableValueSet->m_indexMapping[internalIndex];
    m_variableValueSet->m_quadVariableValues[index].m_quad = value.m_vec.m_quad;
}
}   // namespace f4m_141a01c00

// @f4 0x141a01ca0
namespace f4m_141a01ca0 {
class hkbSymbolIdMap
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual int internalIdFromExternalId(int externalId) const;   // 0x28
};

struct hkbVariableInfo
{
    signed char m_min;      // 0x00
    char m_pad[3];
    signed char m_max;      // 0x04
    char m_pad2[3];
};

struct hkbBehaviorGraphData
{
    char pad00[0x50];
    hkbVariableInfo* m_variableInfos;   // 0x50
    int m_numVariableInfos;             // 0x58
};

struct hkbVariableValueSet
{
    char pad00[0x10];
    int* m_wordVariableValues;          // 0x10
};

class hkbGenerator
{
public:
    virtual void Slot0();
    char pad[0x88 - 8];
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    template <typename T>
    void setVariableValueWord(int externalVariableIndex, T value, bool clamp);

    char pad88[0xc8 - 0x88];
    hkbBehaviorGraphData* m_data;               // 0xc8
    char padd0[0x100 - 0xd0];
    hkbSymbolIdMap* m_variableIdMap;            // 0x100
    char pad108[0x110 - 0x108];
    hkbVariableValueSet* m_variableValueSet;    // 0x110
};

// src: PC_PDB_2019 0x141a01ca0
template <>
void hkbBehaviorGraph::setVariableValueWord<signed char>(int externalVariableIndex, signed char value, bool clamp)
{
    int internalIndex = m_variableIdMap->internalIdFromExternalId(externalVariableIndex);
    if (clamp && m_data->m_numVariableInfos != 0)
    {
        const hkbVariableInfo& info = m_data->m_variableInfos[internalIndex];
        const signed char minValue = info.m_min;
        const signed char maxValue = info.m_max;
        if (value < minValue)
            value = minValue;
        else if (value > maxValue)
            value = maxValue;
    }
    if (internalIndex != -1)
        m_variableValueSet->m_wordVariableValues[internalIndex] = value;
}
}   // namespace f4m_141a01ca0

// @f4 0x141a01d30
namespace f4m_141a01d30 {
class hkbSymbolIdMap
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual int internalIdFromExternalId(int externalId) const;   // 0x28
};

struct hkbVariableInfo
{
    short m_min;            // 0x00
    short m_pad;
    short m_max;            // 0x04
    short m_pad2;
};

struct hkbBehaviorGraphData
{
    char pad00[0x50];
    hkbVariableInfo* m_variableInfos;   // 0x50
    int m_numVariableInfos;             // 0x58
};

struct hkbVariableValueSet
{
    char pad00[0x10];
    int* m_wordVariableValues;          // 0x10
};

class hkbGenerator
{
public:
    virtual void Slot0();
    char pad[0x88 - 8];
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    template <typename T>
    void setVariableValueWord(int externalVariableIndex, T value, bool clamp);

    char pad88[0xc8 - 0x88];
    hkbBehaviorGraphData* m_data;               // 0xc8
    char padd0[0x100 - 0xd0];
    hkbSymbolIdMap* m_variableIdMap;            // 0x100
    char pad108[0x110 - 0x108];
    hkbVariableValueSet* m_variableValueSet;    // 0x110
};

// src: PC_PDB_2019 0x141a01d30
template <>
void hkbBehaviorGraph::setVariableValueWord<short>(int externalVariableIndex, short value, bool clamp)
{
    int internalIndex = m_variableIdMap->internalIdFromExternalId(externalVariableIndex);
    if (clamp && m_data->m_numVariableInfos != 0)
    {
        const hkbVariableInfo& info = m_data->m_variableInfos[internalIndex];
        const short minValue = info.m_min;
        const short maxValue = info.m_max;
        if (value < minValue)
            value = minValue;
        else if (value > maxValue)
            value = maxValue;
    }
    if (internalIndex != -1)
        m_variableValueSet->m_wordVariableValues[internalIndex] = value;
}
}   // namespace f4m_141a01d30

// @f4 0x141a01dc0
namespace f4m_141a01dc0 {
struct hkbSymbolIdMap {
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual int getInternal(int external) const;
};
struct hkbVariableBounds { int m_min; int m_max; };
struct hkbBehaviorGraphData {
	char pad[0x50];
	hkbVariableBounds* m_bounds;
	int m_boundsSize;
};
struct hkbVariableValueSet {
	char pad[0x10];
	int* m_words;
};
struct hkbBehaviorGraph {
	char pad0[0xc8];
	hkbBehaviorGraphData* m_data;
	char pad1[0x100 - 0xd0];
	hkbSymbolIdMap* m_variableIdMap;
	char pad2[0x110 - 0x108];
	hkbVariableValueSet* m_variableValueSet;
	template <typename T> void setVariableValueWord(int externalVariableIndex, T value, bool clamp);
};

// src: PC_PDB_2019 0x141a01dc0
template <>
void hkbBehaviorGraph::setVariableValueWord<int>(int externalVariableIndex, int value, bool clamp)
{
	int internalVariableIndex = m_variableIdMap->getInternal(externalVariableIndex);
	if (clamp && m_data->m_boundsSize != 0) {
		const hkbVariableBounds& bounds = m_data->m_bounds[internalVariableIndex];
		value = hkMath::clamp(value, bounds.m_min, bounds.m_max);
	}
	if (internalVariableIndex != -1) {
		m_variableValueSet->m_words[internalVariableIndex] = value;
	}
}
}   // namespace f4m_141a01dc0

// @f4 0x141a01e40
namespace f4m_141a01e40 {
struct hkbSymbolIdMap {
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual int getInternal(int external) const;
};
struct hkbVariableValue {
	int m_value;
	template <typename T> T get() const { union { int i; T t; } u; u.i = m_value; return u.t; }
};
struct hkbVariableBounds { hkbVariableValue m_min; hkbVariableValue m_max; };
struct hkbBehaviorGraphData {
	char pad[0x50];
	hkbVariableBounds* m_bounds;
	int m_boundsSize;
};
struct hkbVariableValueSet {
	char pad[0x10];
	int* m_words;
	template <typename T> void setWord(int i, T v) { union { T t; int w; } u; u.t = v; m_words[i] = u.w; }
};
struct hkbBehaviorGraph {
	char pad0[0xc8];
	hkbBehaviorGraphData* m_data;
	char pad1[0x100 - 0xd0];
	hkbSymbolIdMap* m_variableIdMap;
	char pad2[0x110 - 0x108];
	hkbVariableValueSet* m_variableValueSet;
	template <typename T> void setVariableValueWord(int externalVariableIndex, T value, bool clamp);
};

// src: PC_PDB_2019 0x141a01e40
template <>
void hkbBehaviorGraph::setVariableValueWord<float>(int externalVariableIndex, float value, bool clamp)
{
	int internalVariableIndex = m_variableIdMap->getInternal(externalVariableIndex);
	if (clamp && m_data->m_boundsSize != 0) {
		const hkbVariableBounds& bounds = m_data->m_bounds[internalVariableIndex];
		value = hkMath::clamp(value, bounds.m_min.get<float>(), bounds.m_max.get<float>());
	}
	if (internalVariableIndex != -1) {
		m_variableValueSet->setWord<float>(internalVariableIndex, value);
	}
}
}   // namespace f4m_141a01e40

// @f4 0x141a01ef0
namespace f4m_141a01ef0 {
class hkbGenerator
{
public:
    virtual ~hkbGenerator();
};

class hkbSymbolIdMap
{
public:
    virtual ~hkbSymbolIdMap();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual int getInternal(int externalId) const;
};

struct hkVariableBounds
{
    int m_min;
    int m_max;
};

struct hkVariableBoundsArray
{
    hkVariableBounds* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbBehaviorGraphData
{
public:
    char pad00[0x50];
    hkVariableBoundsArray m_variableBounds;
};

struct hkWordVariableValues
{
    char pad00[0x10];
    int* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbVariableValueSet
{
public:
    hkWordVariableValues m_wordVariableValues;
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    char pad08[0xC0];
    hkbBehaviorGraphData* m_data;
    char padD0[0x30];
    hkbSymbolIdMap* m_variableIdMap;
    char pad108[0x8];
    hkbVariableValueSet* m_variableValueSet;
};

// src: PC_PDB_2019 0x141a01ef0
void FUN_141a01ef0(hkbBehaviorGraph* obj, int externalVariableIndex, bool value, bool clamp)
{
    int internalVariableIndex = obj->m_variableIdMap->getInternal(externalVariableIndex);

    if (clamp && obj->m_data->m_variableBounds.m_size != 0)
    {
        hkVariableBounds* bounds = &obj->m_data->m_variableBounds.m_data[internalVariableIndex];
        bool maxValue = bounds->m_max != 0;
        bool minValue = bounds->m_min != 0;

        if (value < minValue)
            value = minValue;
        else if (value > maxValue)
            value = maxValue;
    }

    if (internalVariableIndex != -1)
        obj->m_variableValueSet->m_wordVariableValues.m_data[internalVariableIndex] = value;
}
}   // namespace f4m_141a01ef0
