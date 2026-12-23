// src/f4staging/f4blk_1419f0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1419fb000
namespace f4m_1419fb000 {
int FUN_141a55fc0(void* self);
void FUN_141a0f9b0(void* self, const char* format, void* arg, int min, int max, int value);

extern char DAT_142df3898;

int FUN_1419fb000(void* self, int min, int max, void* arg)
{
    int value = FUN_141a55fc0(self);
    if (value < min || value > max)
    {
        FUN_141a0f9b0(self, &DAT_142df3898, arg, min, max, value);
        return -1;
    }
    return value;
}
}   // namespace f4m_1419fb000

// @f4 0x1419fb070
namespace f4m_1419fb070 {
namespace hkbInternal {
struct lua_State;
void* lua_touserdata(lua_State* L, int idx);
void lua_pop(lua_State* L, int n);
int lua_rawequal(lua_State* L, int a, int b);
}
int FUN_141a55fa0(hkbInternal::lua_State* L, int idx);
void FUN_141a55f80(hkbInternal::lua_State* L, int idx, const char* name);

class hkbLuaBase
{
public:
    static bool isUserData(hkbInternal::lua_State* L, int i, const char* name);
};

// src: PC_PDB_2019 0x1419fb070
bool hkbLuaBase::isUserData(hkbInternal::lua_State* L, int i, const char* name)
{
    if (hkbInternal::lua_touserdata(L, i))
    {
        if (FUN_141a55fa0(L, i))
        {
            FUN_141a55f80(L, -10000, name);
            if (hkbInternal::lua_rawequal(L, -1, -2))
            {
                hkbInternal::lua_pop(L, 2);
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_1419fb070

// @f4 0x1419fb100
namespace f4m_1419fb100 {
namespace hkbInternal {
    struct lua_State;

    void lua_getglobal(lua_State* L, const char* name);
    int lua_isnil(lua_State* L, int n);
    void lua_pop(lua_State* L, int n);
    lua_State* lua_tothread(lua_State* L, int idx);
}

class hkbLuaBase {
public:
    class LuaOptions;

private:
    static int hklua_error(hkbInternal::lua_State* L, bool cond, const char* fmt, ...);
    static const LuaOptions* getOptions(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fb100
const hkbLuaBase::LuaOptions* hkbLuaBase::getOptions(hkbInternal::lua_State* L) {
    hkbInternal::lua_getglobal(L, "hkbSelf");
    hklua_error(L, !hkbInternal::lua_isnil(L, 1), "The Behavior Context is not available from this callback.");
    const LuaOptions* options = (const LuaOptions*)hkbInternal::lua_tothread(L, -1);
    hkbInternal::lua_pop(L, 1);
    return options;
}
}   // namespace f4m_1419fb100

// @f4 0x1419fb170
namespace f4m_1419fb170 {
namespace hkbInternal
{
    struct lua_State;
}

class hkbContext;
class hkbGeneratorOutput;
class hkbEvent;
class hkbSpatialQueryInterface;

extern const char DAT_142df39a8[];

int FUN_1419faf40(hkbInternal::lua_State* L, bool condition, const char* message, ...);

class hkbLuaBase_9fb170
{
public:
    class LuaOptions
    {
    public:
        const char* m_script;
        const char* m_rootPath;
        const hkbContext* m_context;
        hkbGeneratorOutput* m_output;
        const hkbEvent* m_event;
        hkbSpatialQueryInterface* m_queryInterface;
        float m_timestep;
        int m_refId;
        unsigned int m_internalData;
        const char* m_callerName;
    };

    static float accessTimestep(hkbInternal::lua_State* L, const LuaOptions* options);
};

// src: PC_PDB_2019 0x1419fb170
float hkbLuaBase_9fb170::accessTimestep(hkbInternal::lua_State* L, const LuaOptions* options)
{
    float timestep = options->m_timestep;
    FUN_1419faf40(L, timestep >= 0.0f, DAT_142df39a8);
    return timestep;
}
}   // namespace f4m_1419fb170

// @f4 0x1419fb1b0
namespace f4m_1419fb1b0 {
extern const char DAT_142df3968[];

class hkbBehaviorGraph;
class hkbContext;

namespace hkbInternal
{
struct lua_State;
}

class hkbLuaBase
{
    static int hklua_error(hkbInternal::lua_State* L, bool a2, const char* a3, ...);
    static const hkbBehaviorGraph* accessBehavior(hkbInternal::lua_State* L, const hkbContext* context);
};

// src: PC_PDB_2019 0x1419fb1b0
const hkbBehaviorGraph* hkbLuaBase::accessBehavior(hkbInternal::lua_State* L, const hkbContext* context)
{
    const hkbBehaviorGraph* behavior = *reinterpret_cast<const hkbBehaviorGraph* const*>(reinterpret_cast<const char*>(context) + 0x10);
    hklua_error(L, behavior != 0, DAT_142df3968);
    return behavior;
}
}   // namespace f4m_1419fb1b0

// @f4 0x1419fb1e0
namespace f4m_1419fb1e0 {
namespace hkbInternal {
    struct lua_State;
}

class hkbBehaviorGraph;

class hkbContext {
public:
    void* m_character;                  // +0x00
    hkbBehaviorGraph* m_rootBehavior;   // +0x08
    hkbBehaviorGraph* m_behavior;       // +0x10
};

class hkbLuaBase {
    static int hklua_error(hkbInternal::lua_State* L, bool condition, const char* fmt, ...);
    static hkbBehaviorGraph const* FUN_1419fb1e0(hkbInternal::lua_State* L, hkbContext const* context);
};

extern uint8_t DAT_142df39e0[];

// src: PC_PDB_2019 0x1419fb1e0
hkbBehaviorGraph const* hkbLuaBase::FUN_1419fb1e0(hkbInternal::lua_State* L, hkbContext const* context)
{
    hkbBehaviorGraph const* behavior = context->m_behavior;
    hklua_error(L, behavior != 0, (const char*)DAT_142df39e0);
    return behavior;
}
}   // namespace f4m_1419fb1e0

// @f4 0x1419fb210
namespace f4m_1419fb210 {
// Stand-ins for the Havok types used here; names and field offsets follow the game's own layouts.
namespace hkbInternal
{
struct lua_State;
}

class hkbCharacter;

class hkbContext
{
public:
    const hkbCharacter* m_character; // +0x00
};

extern "C"
{
extern const char DAT_142df3a18[];
}

class hkbLuaBase
{
public:
    // src: PC_PDB_2019 0x1419fb210
    static const hkbCharacter* accessCharacter(hkbInternal::lua_State* L, const hkbContext* context);

private:
    static int hklua_error(hkbInternal::lua_State* L, bool condition, const char* message, ...);
};

const hkbCharacter* hkbLuaBase::accessCharacter(hkbInternal::lua_State* L, const hkbContext* context)
{
    const hkbCharacter* character = context->m_character;
    hklua_error(L, character != nullptr, DAT_142df3a18);
    return character;
}
}   // namespace f4m_1419fb210

// @f4 0x1419fb240
namespace f4m_1419fb240 {
extern uint64_t FUN_1419fb1b0(void);
extern void FUN_1419fb210(uint64_t, uint64_t);

void FUN_1419fb240(uint64_t argument1)
{
  uint64_t value1;

  value1 = FUN_1419fb1b0();
  FUN_1419fb210((uint64_t)(argument1), (uint64_t)(value1));
  return;
}
}   // namespace f4m_1419fb240

// @f4 0x1419fb270
namespace f4m_1419fb270 {
namespace hkbInternal { struct lua_State { }; }
struct Rig { unsigned char pad[0x20]; void* skeleton; };
struct HkbCharacter { unsigned char pad[0x78]; Rig* rig; };
class hkaSkeleton { };

extern "C" void FUN_1419faf40(hkbInternal::lua_State* L, int available,
                              const void* message);
extern unsigned char DAT_142df3a50[];

class hkbLuaBase {
public:
    static const hkaSkeleton* accessSkeleton(hkbInternal::lua_State* L,
                                              const HkbCharacter* character);
};

// src: PC_PDB_2019 0x1419fb270
const hkaSkeleton* hkbLuaBase::accessSkeleton(hkbInternal::lua_State* L,
                                               const HkbCharacter* character)
{
    void* skeleton = character->rig->skeleton;
    struct B { bool b; } x; if (skeleton) x.b = true; else x.b = false;

    FUN_1419faf40(L, x.b, DAT_142df3a50);
    return (const hkaSkeleton*)skeleton;
}
}   // namespace f4m_1419fb270

// @f4 0x1419fb2b0
namespace f4m_1419fb2b0 {
extern uint64_t FUN_1419fb1b0(void);
extern uint64_t FUN_1419fb210(uint64_t, uint64_t);
extern void FUN_1419fb270(uint64_t, uint64_t);

void FUN_1419fb2b0(uint64_t argument1)
{
  uint64_t value1;

  value1 = FUN_1419fb1b0();
  value1 = FUN_1419fb210((uint64_t)(argument1), (uint64_t)(value1));
  FUN_1419fb270((uint64_t)(argument1), (uint64_t)(value1));
  return;
}
}   // namespace f4m_1419fb2b0

// @f4 0x1419fb2e0
namespace f4m_1419fb2e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    void* m28;
};

void FUN_1419faf40(void*, bool, const char*, ...);

void* FUN_1419fb2e0(void* apArg1, Object* apArg2)
{
    void* value = apArg2->m28;
    FUN_1419faf40(apArg1, value != 0, "The Spatial Query Interface is not available from this callback.");
    return value;
}
}   // namespace f4m_1419fb2e0

// @f4 0x1419fb310
namespace f4m_1419fb310 {
// src: PC_PDB_2019 0x1419fb310
// src: Havok Content Tools 2012.1.0

class hkbEvent;
class hkbContext;
class hkbGeneratorOutput;
class hkbSpatialQueryInterface;

namespace hkbInternal {
    struct lua_State;
}

class hkbLuaBase {
    // Stand-in for the layout in the 2019 PDB; only field offsets matter here.
    class LuaOptions {
    public:
        const char* m_script;                        // 0
        const char* m_rootPath;                      // 8
        const hkbContext* m_context;                 // 16
        hkbGeneratorOutput* m_output;                // 24
        const hkbEvent* m_event;                     // 32
        hkbSpatialQueryInterface* m_queryInterface;  // 40
        float m_timestep;                            // 48
        int m_refId;                                 // 52
        unsigned int m_internalData;                 // 56
        const char* m_callerName;                    // 64
    };

    static int hklua_error(hkbInternal::lua_State* L, bool isError, const char* message, ...);

    // Declaration from the 2019 PDB:
    // static hkbEvent const* hkbLuaBase::accessHandleEvent(hkbInternal::lua_State* L, hkbLuaBase::LuaOptions const* options)
    static const hkbEvent* accessHandleEvent(hkbInternal::lua_State* L, const LuaOptions* options);
};

// src: PC_PDB_2019 0x1419fb310
const hkbEvent* hkbLuaBase::accessHandleEvent(hkbInternal::lua_State* L, const LuaOptions* options) {
    hklua_error(L, options->m_event != nullptr,
                "The hkbEvent is not available from this callback.");
    return options->m_event;
}
}   // namespace f4m_1419fb310

// @f4 0x1419fb340
namespace f4m_1419fb340 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void FUN_1419faf40(void*, int, const char*);
unsigned char FUN_1419fb3b0(void*, void*);

void* FUN_1419fb340(void* apArg1, Object* apArg2)
{
    FUN_1419faf40(apArg1, FUN_1419fb3b0(apArg2, apArg2), "The Generator Output is not available from this callback.");
    return apArg2->m18;
}
}   // namespace f4m_1419fb340

// @f4 0x1419fb380
namespace f4m_1419fb380 {
// src: symbol map
class hkQsTransformf;
class GeneratorOutput_1419fb380;
namespace hkbInternal { struct lua_State; }

class LuaBase_1419fb380 {
private:
    static hkQsTransformf* getLocalPose(hkbInternal::lua_State* L, GeneratorOutput_1419fb380* output);
};

struct TrackHeader_1419fb380 {
    short capacity;
    short numData;
    short dataOffset;
    short elementSize;
    float onFraction;
    char flags;
    char type;
    char pad[2];

    int getNumData() const { return numData; }
};

struct Tracks_1419fb380 {
    int numBytes;
    int numTracks;
    int unused[2];
    TrackHeader_1419fb380 headers[1];
};

class GeneratorOutput_1419fb380 {
public:
    Tracks_1419fb380* tracks;
};

struct PoseView_1419fb380 {
    int size;
    TrackHeader_1419fb380* header;

    PoseView_1419fb380(TrackHeader_1419fb380* h, int n) : size(n), header(h) {}
};

inline PoseView_1419fb380 getPose_1419fb380(Tracks_1419fb380* tracks)
{
    TrackHeader_1419fb380* header = &tracks->headers[2];
    return PoseView_1419fb380(header, header->getNumData());
}

// src: PC_PDB_2019 0x1419fb380
hkQsTransformf* LuaBase_1419fb380::getLocalPose(hkbInternal::lua_State*, GeneratorOutput_1419fb380* output)
{
    Tracks_1419fb380* tracks = output->tracks;
    if (tracks->numTracks > 2 && !(tracks->headers[2].flags & 0x10)) {
        PoseView_1419fb380 pose = getPose_1419fb380(tracks);
        if (pose.size > 0) {
            return reinterpret_cast<hkQsTransformf*>(reinterpret_cast<char*>(tracks) + pose.header->dataOffset);
        }
    }
    return 0;
}
}   // namespace f4m_1419fb380

// @f4 0x1419fb3b0
namespace f4m_1419fb3b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};


bool FUN_1419fb3b0(Object* apArg1)
{
    return (apArg1->m18 != 0);
}
}   // namespace f4m_1419fb3b0

// @f4 0x1419fb3c0
namespace f4m_1419fb3c0 {
namespace hkbInternal {
struct lua_State;
void lua_pushinteger(lua_State *, int);
void lua_pushboolean(lua_State *, int);
void lua_pushnumber(lua_State *, float);
int luaL_error(lua_State *, const char *, ...);
} // namespace hkbInternal
struct hkbVariableValue {
  int m_value;
  template <class T> T get() const {
    int bits = m_value;
    T out;
    memcpy(&out, &bits, sizeof(T));
    return out;
  }
};

class hkbVariableValueSet : public hkReferencedObject {
public:
  hkArray<hkbVariableValue> m_wordVariableValues;
  hkArray<hkVector4f> m_quadVariableValues;
};
struct hkbVariableInfo {
  short role, flags;
  signed char m_type;
};
struct hkbVariableBounds {
  hkbVariableValue m_min, m_max;
};
class hkbBehaviorGraphData : public hkReferencedObject {
public:
  hkArray<float> m_attributeDefaults;
  hkArray<hkbVariableInfo> m_variableInfos, m_characterPropertyInfos;
  hkArray<int> m_eventInfos;
  hkArray<hkbVariableBounds> m_variableBounds;
};
class hkbSymbolIdMap : public hkReferencedObject {
public:
  virtual int getExternal(int) const;
  virtual int getInternal(int) const;
};
class hkbBehaviorGraph {
public:
  char m_nodeState[200];
  hkbBehaviorGraphData *m_data;
  char m_instanceState[48];
  hkbSymbolIdMap *m_variableIdMap;
  void *m_characterPropertyIdMap;
  hkbVariableValueSet *m_variableValueSet;
};
class hkbCharacter {
public:
  char m_characterState[128];
  hkbBehaviorGraph *m_behaviorGraph;
};
class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior, *m_behavior;
  hkbBehaviorGraph &getRootBehavior() const {
    return *(m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph);
  }
};

namespace hkbUtils {
inline int convertInternalIdToInternalId(const hkbSymbolIdMap *aToExternalIdMap,
                                         const hkbSymbolIdMap *bToExternalIdMap,
                                         const int aInternalIndex) {
  if (aToExternalIdMap == bToExternalIdMap)
    return aInternalIndex;
  int externalIndex = (aToExternalIdMap == 0)
                          ? aInternalIndex
                          : aToExternalIdMap->getExternal(aInternalIndex);
  return (bToExternalIdMap == 0) ? externalIndex
                                 : bToExternalIdMap->getInternal(externalIndex);
}

} // namespace hkbUtils
class hkbLuaBase {
  static hkVector4f &hkVector4_push(hkbInternal::lua_State *,
                                    const hkVector4f &);
  static hkQuaternionf &hkQuaternion_push(hkbInternal::lua_State *,
                                          const hkQuaternionf &);
  static void pushVariableValueInternal(hkbInternal::lua_State *, int,
                                        const hkbContext &);
};
// src: PC_PDB_2019 0x1419fb3c0
void hkbLuaBase::pushVariableValueInternal(hkbInternal::lua_State *L,
                                           int variableId,
                                           const hkbContext &context) {

  const hkbBehaviorGraph *current = context.m_behavior;
  const hkbBehaviorGraphData *data = context.m_behavior->m_data;
  const hkbBehaviorGraph &root = context.getRootBehavior();
  const int id = hkbUtils::convertInternalIdToInternalId(
      current->m_variableIdMap, root.m_variableIdMap, variableId);
  switch (data->m_variableInfos[variableId].m_type) {
  case 0:
    hkbInternal::lua_pushboolean(
        L, context.getRootBehavior()
                   .m_variableValueSet->m_wordVariableValues[id]
                   .m_value != 0);
    break;
  case 1:
    hkbInternal::lua_pushinteger(
        L, context.getRootBehavior()
               .m_variableValueSet->m_wordVariableValues[id]
               .get<signed char>());
    break;
  case 2:
    hkbInternal::lua_pushinteger(
        L, context.getRootBehavior()
               .m_variableValueSet->m_wordVariableValues[id]
               .get<short>());
    break;
  case 3:
    hkbInternal::lua_pushinteger(
        L, context.getRootBehavior()
               .m_variableValueSet->m_wordVariableValues[id]
               .get<int>());
    break;
  case 4:
    hkbInternal::lua_pushnumber(
        L, context.getRootBehavior()
               .m_variableValueSet->m_wordVariableValues[id]
               .get<float>());
    break;

  case 7: {
    hkbVariableValueSet *set = context.getRootBehavior().m_variableValueSet;
    hkVector4_push(
        L, set->m_quadVariableValues[set->m_wordVariableValues[id].m_value]);
    break;
  }
  case 8: {
    hkbVariableValueSet *set = context.getRootBehavior().m_variableValueSet;
    hkQuaternion_push(
        L,
        reinterpret_cast<const hkQuaternionf &>(
            set->m_quadVariableValues[set->m_wordVariableValues[id].m_value]));
    break;
  }
  default:
    hkbInternal::luaL_error(L, "Variable type is not supported");
    break;
  }
}
}   // namespace f4m_1419fb3c0

// @f4 0x1419fb630
namespace f4m_1419fb630 {
namespace hkbInternal {
struct lua_State;
float luaL_checknumber(lua_State *, int);
int luaL_error(lua_State *, const char *, ...);
} // namespace hkbInternal
extern int FUN_141a565c0(hkbInternal::lua_State *, int);
struct hkbVariableValue {
  int m_value;
  template <class T> T get() const {
    int bits = m_value;
    T out;
    memcpy(&out, &bits, sizeof(T));
    return out;
  }
  template <class T> void set(T v) { m_value = int(v); }
};
template <> inline void hkbVariableValue::set<float>(float v) {
  m_value = *reinterpret_cast<int *>(&v);
}
class hkbVariableValueSet : public hkReferencedObject {
public:
  hkArray<hkbVariableValue> m_wordVariableValues;
  hkArray<hkVector4f> m_quadVariableValues;
};
struct hkbVariableInfo {
  short role, flags;
  signed char m_type;
};
struct hkbVariableBounds {
  hkbVariableValue m_min, m_max;
};
class hkbBehaviorGraphData : public hkReferencedObject {
public:
  hkArray<float> m_attributeDefaults;
  hkArray<hkbVariableInfo> m_variableInfos, m_characterPropertyInfos;
  hkArray<int> m_eventInfos;
  hkArray<hkbVariableBounds> m_variableBounds;
};
class hkbSymbolIdMap : public hkReferencedObject {
public:
  virtual int getExternal(int) const;
  virtual int getInternal(int) const;
};
class hkbBehaviorGraph {
public:
  char m_nodeState[200];
  hkbBehaviorGraphData *m_data;
  char m_instanceState[48];
  hkbSymbolIdMap *m_variableIdMap;
  void *m_characterPropertyIdMap;
  hkbVariableValueSet *m_variableValueSet;
  template <class T>
  __forceinline void setVariableValueWord(int id, T value, bool clamp) {
    int index = m_variableIdMap->getInternal(id);
    if (clamp && m_data->m_variableBounds.getSize()) {
      const hkbVariableBounds *bound = m_data->m_variableBounds.begin() + index;
      const T high = bound->m_max.get<T>();
      const T low = bound->m_min.get<T>();
      value = hkMath::clamp(value, low, high);
    }
    if (index != -1)
      m_variableValueSet->m_wordVariableValues[index].set(value);
  }
  __forceinline void setVariableValueQuad(int id, const hkVector4f &v) {
    int i = m_variableIdMap->getInternal(id);
    m_variableValueSet->m_quadVariableValues
        [m_variableValueSet->m_wordVariableValues[i].m_value] = v;
  }
};
class hkbCharacter {
public:
  char m_characterState[128];
  hkbBehaviorGraph *m_behaviorGraph;
};
class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior, *m_behavior;
  hkbBehaviorGraph &root() const {
    return *(m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph);
  }
};
class hkbLuaBase {
  static hkVector4f &hkVector4_check(hkbInternal::lua_State *, int);
  static hkQuaternionf &hkQuaternion_check(hkbInternal::lua_State *, int);
  static void setVariableValueInternal(hkbInternal::lua_State *, int, int, int,
                                       bool, const hkbContext &);
};
// src: PC_PDB_2019 0x1419fb630
void hkbLuaBase::setVariableValueInternal(hkbInternal::lua_State *L,
                                          int externalBehaviorID,
                                          int internalBehaviorID,
                                          int stackIndex, bool clamp,
                                          const hkbContext &context) {
  switch (
      context.m_behavior->m_data->m_variableInfos[internalBehaviorID].m_type) {
  case 0:
    context.root().setVariableValueWord(
        externalBehaviorID, FUN_141a565c0(L, stackIndex) != 0, false);
    break;
  case 1:
    context.root().setVariableValueWord(
        externalBehaviorID,
        (signed char)hkbInternal::luaL_checknumber(L, stackIndex), clamp);
    break;
  case 2:
    context.root().setVariableValueWord(
        externalBehaviorID, (short)hkbInternal::luaL_checknumber(L, stackIndex),
        clamp);
    break;
  case 3:
    context.root().setVariableValueWord(
        externalBehaviorID, (int)hkbInternal::luaL_checknumber(L, stackIndex),
        clamp);
    break;
  case 4:
    context.root().setVariableValueWord(
        externalBehaviorID, hkbInternal::luaL_checknumber(L, stackIndex),
        clamp);
    break;
  case 7:
    context.root().setVariableValueQuad(externalBehaviorID,
                                        hkVector4_check(L, stackIndex));
    break;
  case 8:
    context.root().setVariableValueQuad(
        externalBehaviorID, hkQuaternion_check(L, stackIndex).m_vec);
    break;
  default:
    hkbInternal::luaL_error(L, "Variable type is not supported");
    break;
  }
}
}   // namespace f4m_1419fb630

// @f4 0x1419fba20
namespace f4m_1419fba20 {
namespace hkbInternal {
struct lua_State;
int lua_isnumber(lua_State* L, int idx);
int lua_isthread(lua_State* L, int idx);
int lua_tointeger(lua_State* L, int idx);
const char* lua_tostring(lua_State* L, int idx);
int luaL_error(lua_State* L, const char* fmt, ...);
}

class hkaSkeleton;
class hkbGeneratorOutput;
extern const char DAT_142df3c48[];

class hkbLuaBase
{
public:
    static int checkBoneIndexInternal(hkbInternal::lua_State* L, int i, const hkaSkeleton* skeleton, bool throwContextError, const hkbGeneratorOutput* output);
private:
    static int hklua_error(hkbInternal::lua_State* L, bool cond, const char* fmt, ...);
    static int getBoneIndexFromNameInternal(const hkaSkeleton* s, const char* name);
    static bool isBoneValidInternal(int idx, const hkaSkeleton* s, const hkbGeneratorOutput* out);
};

// src: PC_PDB_2019 0x1419fba20
int hkbLuaBase::checkBoneIndexInternal(hkbInternal::lua_State* L, int i, const hkaSkeleton* skeleton, bool throwContextError, const hkbGeneratorOutput* output)
{
    int boneIndex = -1;
    if (hkbInternal::lua_isnumber(L, i))
    {
        boneIndex = hkbInternal::lua_tointeger(L, i);
    }
    else if (hkbInternal::lua_isthread(L, i))
    {
        const char* name = hkbInternal::lua_tostring(L, i);
        boneIndex = getBoneIndexFromNameInternal(skeleton, name);
    }
    else
    {
        hkbInternal::luaL_error(L, "Expected bone index or bone name.");
    }
    if (!isBoneValidInternal(boneIndex, skeleton, output))
    {
        hklua_error(L, !throwContextError, DAT_142df3c48, boneIndex);
        return -1;
    }
    return boneIndex;
}
}   // namespace f4m_1419fba20

// @f4 0x1419fbaf0
namespace f4m_1419fbaf0 {
// hkbLuaBase::getBoneIndexFromNameInternal
// src: PC_PDB_2019 0x1419fbaf0

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> DAT_145b02f18;
extern const char DAT_142c630d0[];

class hkMonitorStream {
public:
    struct TimerCommand {
        const char* m_commandAndMonitor;  // 00
        hkUint32 m_time0;                 // 08
        hkUint32 m_time1;                 // 0C

        __forceinline void setTime() { m_time0 = hkUint32(__rdtsc()); }
    };

    static __forceinline hkMonitorStream& getInstance() { return *DAT_145b02f18.getData(); }
    __forceinline hkBool memoryAvailable() const { return m_end < m_capacityMinus16; }
    __forceinline void* getEnd() { return m_end; }
    __forceinline void setEnd(void* ptr) { m_end = static_cast<char*>(ptr); }

    char* m_start;            // 00
    char* m_end;              // 08
    char* m_capacity;         // 10
    char* m_capacityMinus16;  // 18
};

struct hkaBone {
    hkStringPtr m_name;       // 00
    hkBool m_lockTranslation; // 08
};

class hkaSkeleton {
public:
    char pad00[0x28];         // 00
    hkArray<hkaBone> m_bones; // 28
};

struct hkbInternal_lua_State;

class hkbLuaBase {
private:
    static int getBoneIndexFromNameInternal(const hkaSkeleton* skeleton, const char* boneName);
};

static __forceinline int findBoneWithName(const hkaSkeleton* skeleton, const char* boneName)
{
    for (int i = 0; i < skeleton->m_bones.getSize(); ++i) {
        const char* name = skeleton->m_bones[i].m_name.cString();
        if (name != 0 && hkString::strCmp(boneName, name) == 0) {
            return i;
        }
    }
    return -1;
}

int hkbLuaBase::getBoneIndexFromNameInternal(const hkaSkeleton* skeleton, const char* boneName)
{
    hkMonitorStream& stream = hkMonitorStream::getInstance();
    if (stream.memoryAvailable()) {
        hkMonitorStream::TimerCommand* h = static_cast<hkMonitorStream::TimerCommand*>(stream.getEnd());
        h->m_commandAndMonitor = "TthkbLuaBase::getBoneIndexFromNameInternal";
        h->setTime();
        stream.setEnd(h + 1);
    }
    int boneIndex = findBoneWithName(skeleton, boneName);
    if (stream.memoryAvailable()) {
        hkMonitorStream::TimerCommand* h = static_cast<hkMonitorStream::TimerCommand*>(stream.getEnd());
        h->m_commandAndMonitor = DAT_142c630d0;
        h->setTime();
        stream.setEnd(h + 1);
    }
    return boneIndex;
}
}   // namespace f4m_1419fbaf0

// @f4 0x1419fbbd0
namespace f4m_1419fbbd0 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?isBoneValidInternal@hkbLuaBase@@CA_NHPEBVhkaSkeleton@@PEBVhkbGeneratorOutput@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuBehavior/Behavior/hkbBehavior.h -Gd -TP
// source: Havok/Behavior/Behavior/Generator/Script/Lua/hkbLuaBase.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
class hkLocalFrame;
class hkaBone;
class hkaSkeleton;
class hkbGeneratorOutput;
class hkbGeneratorOutputUtils;
class hkbGeneratorPartitionInfo;
class hkbLuaBase;
class hkbLuaBase
{
public:
private:
	static bool isBoneValidInternal(int bone, hkaSkeleton const * __restrict skeleton, hkbGeneratorOutput const * __restrict output) throw();
public:
};
class hkaSkeleton : public hkReferencedObject
{
public:
	struct LocalFrameOnBone;
	struct Partition;
	hkStringPtr m_name;
	hkArray<short,hkContainerHeapAllocator> m_parentIndices;
	hkArray<hkaBone,hkContainerHeapAllocator> m_bones;
	hkArray<hkQsTransformf,hkContainerHeapAllocator> m_referencePose;
	hkArray<float,hkContainerHeapAllocator> m_referenceFloats;
	hkArray<hkStringPtr,hkContainerHeapAllocator> m_floatSlots;
	hkArray<hkaSkeleton::LocalFrameOnBone,hkContainerHeapAllocator> m_localFrames;
	hkArray<hkaSkeleton::Partition,hkContainerHeapAllocator> m_partitions;
};
class hkaBone
{
public:
	hkStringPtr m_name;
	hkBool m_lockTranslation;
};
class hkbGeneratorOutput
{
public:
	struct TrackHeader;
	struct TrackMasterHeader;
	struct Tracks;
	enum TrackFlags {};
	enum TrackTypes {};
	struct TrackHeader
	{
		short m_capacity;
		short m_numData;
		short m_dataOffset;
		short m_elementSizeBytes;
		float m_onFraction;
		hkFlags<hkbGeneratorOutput::TrackFlags,signed char> m_flags;
		hkEnum<hkbGeneratorOutput::TrackTypes,signed char> m_type;
	};
	struct TrackMasterHeader
	{
		int m_numBytes;
		int m_numTracks;
		char m_unused[8];
	};
	struct Tracks
	{
		hkbGeneratorOutput::TrackMasterHeader m_masterHeader;
		hkbGeneratorOutput::TrackHeader m_trackHeaders[1];
	};
	hkbGeneratorOutput::Tracks* m_tracks;
	bool m_deleteTracks;
};
class hkbGeneratorOutputUtils
{
public:
	static bool hasBoneIndex(hkbGeneratorPartitionInfo const & partitionInfo, int numPoseLocal, short boneIdx);
};
bool hkbLuaBase::isBoneValidInternal(int bone, hkaSkeleton const * __restrict skeleton, hkbGeneratorOutput const * __restrict output)
{
    if (bone >= 0 && bone < skeleton->m_bones.getSize())
    {
        if (output != 0)
        {
            hkbGeneratorOutput::Tracks* t = output->m_tracks;
            t = output->m_tracks;
int boneIdx = (int)(short)bone;
            if (t->m_masterHeader.m_numTracks > 2)
            {
                hkbGeneratorOutput::TrackHeader const& h = t->m_trackHeaders[2];
                if (h.m_flags.noneIsSet(0x10))
                {
                    int numPoseLocal = h.m_numData;
                    if (numPoseLocal > 0)
                    {
                        float* __restrict data = (float*)((char*)t + t->m_trackHeaders[2].m_dataOffset);
                        hkbGeneratorPartitionInfo const* info = (hkbGeneratorPartitionInfo const*)(data + (((__int64)(numPoseLocal + 4) & ~0x3) + (__int64)t->m_trackHeaders[2].m_numData * 12));
                        return hkbGeneratorOutputUtils::hasBoneIndex(*info, numPoseLocal, (short)boneIdx);
                    }
                }
            }
            return false;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_1419fbbd0

// @f4 0x1419fbc40
#pragma push_macro("g_vectorfConstants")
namespace f4m_1419fbc40 {
// The game's vector constant table is external data at a known address; bind the
// shared header's table name to that placeholder so every constant load resolves.
#define g_vectorfConstants DAT_143828450


// src: PC_PDB_2019 0x1419fbc40

class hkaSkeleton : public hkReferencedObject
{
public:
    void const* m_name;                                          // 0x10
    hkArray<short, hkContainerHeapAllocator> m_parentIndices;    // 0x18
    hkArray<char, hkContainerHeapAllocator> m_bones;             // 0x28
    hkArray<char, hkContainerHeapAllocator> m_referencePose;     // 0x38
    hkArray<char, hkContainerHeapAllocator> m_referenceFloats;   // 0x48
    char m_reserved58[0x30];                                     // 0x58 .. 0x88
};

class hkbLuaBase
{
private:
    static void getBoneModelSpaceInternal(int bone, hkaSkeleton const* skeleton,
                                          hkQsTransformf const* poseLocal, hkQsTransformf& boneMSOut);
};

void hkbLuaBase::getBoneModelSpaceInternal(int bone, hkaSkeleton const* skeleton,
                                           hkQsTransformf const* poseLocal, hkQsTransformf& boneMSOut)
{
    boneMSOut.setIdentity();
    if (!poseLocal || bone < 0) return;
    for (int index = bone; index >= 0; index = skeleton->m_parentIndices[index])
    {
        boneMSOut.setMul(poseLocal[index], boneMSOut);
    }
}
}   // namespace f4m_1419fbc40
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1419fbdc0
namespace f4m_1419fbdc0 {
int FUN_141a565c0();

bool FUN_1419fbdc0()
{
    return (FUN_141a565c0() != 0);
}
}   // namespace f4m_1419fbdc0

// @f4 0x1419fbde0
namespace f4m_1419fbde0 {
void FUN_141a560d0(void*, int);

void FUN_1419fbde0(void* apArg1, unsigned char apArg2)
{
    FUN_141a560d0(apArg1, apArg2);
}
}   // namespace f4m_1419fbde0

// @f4 0x1419fbdf0
namespace f4m_1419fbdf0 {
extern uint64_t FUN_141a565c0(uint64_t, uint64_t);

uint64_t FUN_1419fbdf0(uint64_t argument1,uint64_t argument2,uint32_t argument3)
{
  int value1;

  value1 = (int)FUN_141a565c0((uint64_t)(argument2), (uint64_t)(argument3));
  *(bool *)argument1 = value1 != 0;
  return argument1;
}
}   // namespace f4m_1419fbdf0

// @f4 0x1419fbe20
namespace f4m_1419fbe20 {
void FUN_141a560d0(void* L, int b);

void FUN_1419fbe20(void* L, int b)
{
    FUN_141a560d0(L, b != 0);
}
}   // namespace f4m_1419fbe20

// @f4 0x1419fbe40
namespace f4m_1419fbe40 {
int FUN_141a565c0(void* apState, int aiIndex);

// src: PC_PDB_2019 0x1419fbe40
unsigned int FUN_1419fbe40(void* apState, int aiIndex)
{
    return FUN_141a565c0(apState, aiIndex) != 0;
}
}   // namespace f4m_1419fbe40

// @f4 0x1419fbe60
namespace f4m_1419fbe60 {
namespace hkbInternal
{
struct lua_State;
void lua_pushboolean(lua_State* L, int b);
}

class hkbLuaBase
{
public:
    static void hkBool32_push(hkbInternal::lua_State* L, int b);
};

// src: PC_PDB_2019 0x1419fbe60
void hkbLuaBase::hkBool32_push(hkbInternal::lua_State* L, int b)
{
    hkbInternal::lua_pushboolean(L, b != 0);
}
}   // namespace f4m_1419fbe60

// @f4 0x1419fbe80
namespace f4m_1419fbe80 {
namespace hkbInternal
{
	struct lua_State;
}

class hkbLuaBase
{
	static void hkBool_open(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fbe80
void hkbLuaBase::hkBool_open(hkbInternal::lua_State* L)
{
}
}   // namespace f4m_1419fbe80

// @f4 0x1419fbe90
namespace f4m_1419fbe90 {
void FUN_141a0f6e0();

void FUN_1419fbe90(void)
{
    FUN_141a0f6e0();
    return;
}
}   // namespace f4m_1419fbe90

// @f4 0x1419fbea0
namespace f4m_1419fbea0 {
void FUN_141a563e0();

void FUN_1419fbea0(void)
{
    FUN_141a563e0();
    return;
}
}   // namespace f4m_1419fbea0

// @f4 0x1419fbeb0
namespace f4m_1419fbeb0 {
int FUN_141a56040();

bool FUN_1419fbeb0()
{
    return (FUN_141a56040() != 0);
}
}   // namespace f4m_1419fbeb0

// @f4 0x1419fbef0
namespace f4m_1419fbef0 {
void FUN_141a560f0();

void FUN_1419fbef0(void)
{
    FUN_141a560f0();
    return;
}
}   // namespace f4m_1419fbef0

// @f4 0x1419fbf00
namespace f4m_1419fbf00 {
int FUN_141a56040();

bool FUN_1419fbf00()
{
    return (FUN_141a56040() != 0);
}
}   // namespace f4m_1419fbf00

// @f4 0x1419fbf30
namespace f4m_1419fbf30 {
struct Quaternion_1419feae0;

extern const char DAT_142df1760;
void* FUN_1419fafb0(void*,int,const char*);
float FUN_1419fbe90(Quaternion_1419feae0*,int);
void* FUN_1419fdf90(void* context, int index);

int FUN_1419fbf30(void* context)
{
    FUN_1419fafb0(context, 5, &DAT_142df1760);

    float fifth = FUN_1419fbe90((Quaternion_1419feae0*)context, 5);
    float fourth = FUN_1419fbe90((Quaternion_1419feae0*)context, 4);
    float third = FUN_1419fbe90((Quaternion_1419feae0*)context, 3);
    float second = FUN_1419fbe90((Quaternion_1419feae0*)context, 2);

    __m128 packed = _mm_set_ps(fifth, fourth, third, second);
    float* target = (float*)FUN_1419fdf90(context, 1);
    _mm_store_ps(target, packed);

    return 0;
}
}   // namespace f4m_1419fbf30

// @f4 0x1419fbff0
namespace f4m_1419fbff0 {
namespace hkbInternal { struct lua_State; }

float FUN_1419fbe90(hkbInternal::lua_State* L, int narg);  // checked float arg

class hkVector4f
{
public:
	void setAll(float x) { m_quad = _mm_set1_ps(x); }
	__m128 m_quad;
};

class hkbLuaBase
{
public:
	static int hkVector4_setAll(hkbInternal::lua_State* L);
private:
	static void checkNumArgs(hkbInternal::lua_State* L, int numArgs, const char* funcName);
	static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int narg);
};

// src: PC_PDB_2019 0x1419fbff0
int hkbLuaBase::hkVector4_setAll(hkbInternal::lua_State* L)
{
	checkNumArgs(L, 2, "hkVector4:setAll");
	float value = FUN_1419fbe90(L, 2);
	hkVector4_check(L, 1).setAll(value);
	return 0;
}
}   // namespace f4m_1419fbff0
