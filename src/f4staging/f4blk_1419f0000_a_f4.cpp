// src/f4staging/f4blk_1419f0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1419fa140
namespace f4m_1419fa140 {
namespace hkbInternal
{
struct lua_State;
const char* luaL_checklstring(lua_State* L, int narg, size_t* len);
int lua_gettop(lua_State* L);
}

class hkbCharacter;
class hkbProjectAssetManager
{
public:
    void unloadAnimations(hkbCharacter& character, const hkArrayBase<const char*>* animationNames,
                          const hkArrayBase<hkbCharacter*>* characters);
};

class hkbCharacter
{
public:
    char m_reserved[0xc8];
    hkbProjectAssetManager* m_assetManager;
};

template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity, "hkLocalArray") : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
            this->m_size = 0;
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

class hkbLuaBase
{
public:
    class LuaOptions;

private:
    static const LuaOptions* getOptions(hkbInternal::lua_State* L);
    static bool isGenerating(const LuaOptions* options);
    static int hklua_error(hkbInternal::lua_State* L, bool condition, const char* format, ...);
    static const hkbCharacter* accessCharacter(hkbInternal::lua_State* L, const LuaOptions* options);
    static int hklua_hkbUnloadAnimationAssets(hkbInternal::lua_State* L);
};

extern const char DAT_142df3dc0[];

// src: PC_PDB_2019 0x1419fa140
int hkbLuaBase::hklua_hkbUnloadAnimationAssets(hkbInternal::lua_State* L)
{
    hklua_error(L, !isGenerating(getOptions(L)), DAT_142df3dc0);

    int numArgs = hkbInternal::lua_gettop(L);
    hkLocalArray<const char*> assetsToUnload(numArgs == 0 ? 1 : numArgs);
    for (int i = 0; i < numArgs; i++)
    {
        assetsToUnload.pushBack(hkbInternal::luaL_checklstring(L, i + 1, 0));
    }

    const hkbCharacter* character = accessCharacter(L, getOptions(L));
    hkbProjectAssetManager* manager = character->m_assetManager;
    if (manager)
    {
        if (assetsToUnload.getSize() > 0)
            manager->unloadAnimations(const_cast<hkbCharacter&>(*character), &assetsToUnload, 0);
        else if (numArgs == 0)
            manager->unloadAnimations(const_cast<hkbCharacter&>(*character), 0, 0);
    }
    return 0;
}
}   // namespace f4m_1419fa140

// @f4 0x1419fa350
namespace f4m_1419fa350 {
// Assigns a line docking target built from two Lua vectors to the character's docking driver.
// hkbLuaBase::hklua_hkbAssignLineDockingTarget  // src: PC_PDB_2019 0x1419fa350

namespace hkbInternal {
struct lua_State;
}

struct Vec4 {
    __m128 m_quad;
    Vec4& operator=(const Vec4& other)
    {
        m_quad = other.m_quad;
        return *this;
    }
};

struct Quat {
    Vec4 m_vec;
    Quat& operator=(const Quat& other)
    {
        m_vec = other.m_vec;
        return *this;
    }
};

struct Transform {
    Vec4 m_translation;
    Quat m_rotation;
    Vec4 m_scale;
};

struct hkbDockingDriver;
struct hkbDockingTarget;

struct DriverRef {
    hkbDockingDriver* m_pntr;
    operator bool() const { return m_pntr != nullptr; }
};

struct __declspec(align(16)) hkbCharacter {
    char reserved[0x68];
    DriverRef m_dockingDriver;
};

struct hkbDockingTarget : hkReferencedObject {
};

struct hkBoolValue {
    char m_bool;
};

struct hkbLineDockingTarget : hkbDockingTarget {
    hkBoolValue m_active;
    hkBoolValue m_constrainRotation;
    float m_lineParam;
    Transform m_endPointA;
    Transform m_endPointB;

    hkbLineDockingTarget();
};

struct hkbDockingDriver {
    char reserved[0x10];
    hkbDockingTarget* m_dockingTarget;
};

extern const char DAT_142df3e00[];

extern Vec4* FUN_1419fdf90(hkbInternal::lua_State* L, int index);
extern Quat* FUN_1419ff100(hkbInternal::lua_State* L, int index);
extern int FUN_141a55fc0(hkbInternal::lua_State* L);
extern const void* FUN_1419fb100(hkbInternal::lua_State* L);
extern const void* FUN_1419fb1b0(hkbInternal::lua_State* L, const void* options);
extern const hkbCharacter* FUN_1419fb210(hkbInternal::lua_State* L, const void* behavior);
extern int FUN_1419faf40(hkbInternal::lua_State* L, bool condition, const char* message, ...); // hklua_error is variadic

int FUN_1419fa350(hkbInternal::lua_State* L)
{
    Vec4* pointA = FUN_1419fdf90(L, 1);
    Vec4* pointB = FUN_1419fdf90(L, 2);

    hkbLineDockingTarget* target = new hkbLineDockingTarget;
    target->m_endPointA.m_translation = *pointA;
    target->m_endPointB.m_translation = *pointB;
    target->m_constrainRotation.m_bool = 0;

    if (FUN_141a55fc0(L) == 3)
    {
        Quat* rotation = FUN_1419ff100(L, 3);
        target->m_endPointA.m_rotation = *rotation;
        target->m_endPointB.m_rotation = *rotation;
        target->m_constrainRotation.m_bool = 1;
    }

    const void* options = FUN_1419fb100(L);
    const void* behavior = FUN_1419fb1b0(L, options);
    const hkbCharacter* character = FUN_1419fb210(L, behavior);
    FUN_1419faf40(L, character->m_dockingDriver.m_pntr != nullptr, DAT_142df3e00);

    hkbDockingDriver* driver = character->m_dockingDriver.m_pntr;
    target->addReference();

    hkbDockingTarget* previous = driver->m_dockingTarget;
    if (previous != nullptr)
        previous->removeReference();

    driver->m_dockingTarget = target;
    target->removeReference();
    return 0;
}
}   // namespace f4m_1419fa350

// @f4 0x1419fa4f0
namespace f4m_1419fa4f0 {
namespace hkbInternal
{
struct lua_State;
}

class hkbContext;

class hkbDockingTarget : public hkReferencedObject
{
};

class hkbPlaneDockingTarget : public hkbDockingTarget
{
public:
    hkbPlaneDockingTarget(const hkVector4f& plane);

    hkVector4f m_plane;
    hkVector4f m_reserved;
};

class hkbDockingDriver : public hkReferencedObject
{
public:
    hkRefPtr<hkbDockingTarget> m_dockingTarget;
};

class hkbCharacter
{
public:
    char m_reserved[0x68];
    hkbDockingDriver* m_dockingDriver;
};

class hkbLuaBase
{
public:
    class LuaOptions;

private:
    static const LuaOptions* getOptions(hkbInternal::lua_State* L);
    static int hklua_error(hkbInternal::lua_State* L, bool condition, const char* format, ...);
    static const hkbCharacter* accessCharacter(hkbInternal::lua_State* L, const hkbContext* context);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
    static int hklua_hkbAssignPlaneDockingTarget(hkbInternal::lua_State* L);
};

const hkbContext* FUN_1419fb1b0(hkbInternal::lua_State* L, const hkbLuaBase::LuaOptions* options);

extern const char DAT_142df3e00[];

// src: PC_PDB_2019 0x1419fa4f0
int hkbLuaBase::hklua_hkbAssignPlaneDockingTarget(hkbInternal::lua_State* L)
{
    hkVector4f& plane = hkVector4_check(L, 1);
    hkbPlaneDockingTarget* target = new hkbPlaneDockingTarget(plane);
    const hkbCharacter* character = accessCharacter(L, FUN_1419fb1b0(L, getOptions(L)));
    hklua_error(L, character->m_dockingDriver != 0, DAT_142df3e00);
    hkbDockingDriver* driver = character->m_dockingDriver;
    driver->m_dockingTarget = target;
    target->removeReference();
    return 0;
}
}   // namespace f4m_1419fa4f0

// @f4 0x1419fa740
namespace f4m_1419fa740 {
extern unsigned char DAT_14382a4c8[];
extern char DAT_142df36e8[];
extern char DAT_142df370c[];
extern char DAT_142df3748[];

struct LuaOptions
{
    void* m0;
    const char* path;
};

struct Ostream
{
    void* a;
    void* b;
    void* c;
    void* d;
};

void FUN_1416ddfb0(uint32_t a1, uint64_t a2, uint64_t a3, uint32_t a4);
void* FUN_1416de070(void* ostr, void* buf, int bufSize);
void FUN_1416de130(void* ostr);
void* FUN_14174d030(void* os, const char* text);
void* FUN_14174d6a0(void* os, void* str);
void FUN_1419927b0(const char* basePath, const char* filename, void* outPath);
void FUN_1419f8980(void* state, const char* path);
void FUN_1419f8a00(void* state, const char* name);
void* FUN_141a02c80(void* vL);
int FUN_141a033d0(void* state, int nargs, int nresults, int errfunc);
int FUN_141a0fe70(void* state, const char* filename);
int FUN_141a55fc0(void* state);
void FUN_141a560c0(void* state, int n);
void FUN_141a56110(void* state, const void* p);
char* FUN_141a56610(void* state, int index);

int FUN_1419fa740(void* vL, const LuaOptions* options, const char* filename)
{
    void* luaState = FUN_141a02c80(vL);
    hkStringBuf finalPath;
    FUN_1419927b0(options->path, filename, &finalPath);
    FUN_1419f8980(luaState, options->path);
    FUN_141a56110(luaState, options);
    FUN_1419f8a00(luaState, "hkbSelf");
    if (FUN_141a0fe70(luaState, finalPath.cString()) != 0)
    {
        const char* errString = FUN_141a56610(luaState, -1);
        Ostream ostr;
        char assertBuf[0x200];
        FUN_1416de070(&ostr, assertBuf, 0x200);
        void* os = FUN_14174d030(&ostr, DAT_142df36e8);
        os = FUN_14174d6a0(os, &finalPath);
        os = FUN_14174d030(os, DAT_142df370c);
        FUN_14174d030(os, errString);
        FUN_1416ddfb0(0xabbafe79, (uint64_t)assertBuf, (uint64_t)"Generator\\Script\\Lua\\hkbLuaBase.cpp", 426);
        FUN_1416de130(&ostr);
        FUN_141a560c0(luaState, 1);
    }
    else
    {
        if (FUN_141a033d0(luaState, 0, -1, 0) != 0)
        {
            const char* errString = FUN_141a56610(luaState, -1);
            Ostream ostr;
            char assertBuf[0x200];
            FUN_1416de070(&ostr, assertBuf, 0x200);
            void* os = FUN_14174d030(&ostr, DAT_142df3748);
            os = FUN_14174d6a0(os, &finalPath);
            os = FUN_14174d030(os, DAT_142df370c);
            FUN_14174d030(os, errString);
            FUN_1416ddfb0(0xabbafe79, (uint64_t)assertBuf, (uint64_t)"Generator\\Script\\Lua\\hkbLuaBase.cpp", 434);
            FUN_1416de130(&ostr);
            FUN_141a560c0(luaState, 1);
            return FUN_141a55fc0(luaState);
        }
    }
    return FUN_141a55fc0(luaState);
}
}   // namespace f4m_1419fa740

// @f4 0x1419fa930
namespace f4m_1419fa930 {
// src: PC_PDB_2019 0x1419fa930
// Runs a script held in memory. The options become the script's "hkbSelf"
// global, the buffer is loaded as a Lua chunk under the path resolved against
// the behavior's root, and a compile or run error is reported on the Havok
// error stream. Returns the number of values the chunk left on the stack.

namespace hkbInternal
{
    struct lua_State;

    int luaL_loadbuffer(lua_State* L, const char* buff, unsigned __int64 size, const char* name);
    const char* lua_tostring(lua_State* L, int idx);
    void lua_pop(lua_State* L, int n);
    void lua_pushlightuserdata(lua_State* L, void* p);
    int lua_gettop(lua_State* L);
    int lua_pcall(lua_State* L, int nargs, int nresults, int errfunc);
}

class hkbContext;
class hkbGeneratorOutput;
class hkbEvent;
class hkbSpatialQueryInterface;

class hkbLuaBase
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

    static hkbInternal::lua_State* convertToLuaState(void* vL);
    static void changeLuaPath(hkbInternal::lua_State* L, const char* rootPath);
    static void hklua_setglobal(hkbInternal::lua_State* L, const char* name);

    static int loadFileContents(void* vL, LuaOptions const* options,
                                hkArray<char, hkContainerHeapAllocator> const* fileContents,
                                char const* filepath);
};

// hkError::messageWarning; identical-code folding put it at PC_PDB_2019 0x1416ddfb0 under the name
// hkError::messageAssert, and the symbol map has no name there, so it is called by its address name
int FUN_1416ddfb0(int id, const char* description, const char* file, int line);

class hkbProjectAssetManager
{
public:
    static void getFullNormalizedPath(const char* rootPath, const char* path, hkStringBuf& result);
};

int hkbLuaBase::loadFileContents(void* vL, LuaOptions const* options,
                                 hkArray<char, hkContainerHeapAllocator> const* fileContents,
                                 char const* filepath)
{
    hkbInternal::lua_State* L = convertToLuaState(vL);
    hkStringBuf finalPath;
    hkbProjectAssetManager::getFullNormalizedPath(options->m_rootPath, filepath, finalPath);
    hkbLuaBase::changeLuaPath(L, options->m_rootPath);
    hkbInternal::lua_pushlightuserdata(L, (void*)options);
    hkbLuaBase::hklua_setglobal(L, "hkbSelf");
    if (hkbInternal::luaL_loadbuffer(L, fileContents->begin(), fileContents->getSize(), finalPath.cString()) != 0)
    {
        // the warning macro's own scope: the message buffer and stream live only inside it
        {
            const char* err = hkbInternal::lua_tostring(L, -1);
            char assertBuf[512];
            hkErrStream ostr(assertBuf, 512);
            ostr << "Script could not be compiled: \n\t" << finalPath << ":\n\t\t" << err;
            FUN_1416ddfb0(0x3b51aa2d, assertBuf, "Generator\\Script\\Lua\\hkbLuaBase.cpp", 469);
        }
        hkbInternal::lua_pop(L, 1);
    }
    else if (hkbInternal::lua_pcall(L, 0, -1, 0) != 0)
    {
        // the warning macro's own scope: the message buffer and stream live only inside it
        {
            const char* err = hkbInternal::lua_tostring(L, -1);
            char assertBuf[512];
            hkErrStream ostr(assertBuf, 512);
            ostr << "Script could not be executed: \n\t" << finalPath << ":\n\t\t" << err;
            FUN_1416ddfb0(0xabbafe79, assertBuf, "Generator\\Script\\Lua\\hkbLuaBase.cpp", 477);
        }
        hkbInternal::lua_pop(L, 1);
        // Q14: the run-error path returns here, as in the verified sibling loader 0x1419fa740 (the shared return gives another epilogue)
        return hkbInternal::lua_gettop(L);
    }
    return hkbInternal::lua_gettop(L);
}
}   // namespace f4m_1419fa930

// @f4 0x1419face0
namespace f4m_1419face0 {
// src: PC_PDB_2019 0x1419face0 (function name and the locals)
// src: PDB 1.10.155 (namespace, class, struct, member, method and parameter names, the layouts of the stand-in
// types; untouched ranges are gaps named by their offset)

namespace hkbInternal
{
    // src: PDB 1.10.155 (struct, used only through a pointer here)
    struct lua_State;

    int lua_gettop(lua_State* s);
    const char* luaL_checklstring(lua_State* s, int narg, unsigned __int64* l);
    void lua_settop(lua_State* s, int index);
    void lua_getglobal(lua_State* s, const char* k);
    void lua_pop(lua_State* s, int n);
    int lua_pcall(lua_State* s, int nargs, int nresults, int errfunc);
    const char* lua_tostring(lua_State* s, int index);

    // hkbInternal::luaL_loadfile (src: PDB 1.10.155): the shared map has no name at this address
    int FUN_141a0fe70(lua_State* s, const char* filename);
}

// hkStringBuf::compareToIgnoreCase (src: PDB 1.10.155): the shared map has no name at this address
int FUN_14175be10(const hkStringBuf* buffer, const char* other);

// hkError::messageWarning (src: PDB 1.10.155): the shared map has no name at this address
int FUN_1416ddfb0(int id, const char* description, const char* file, int line);

// a .rdata string with no name in the shared map
extern const char DAT_142df36d0[];
// a .rdata string with no name in the shared map
extern const char DAT_142df36e0[];
// a .rdata string with no name in the shared map
extern const char DAT_142df36e8[];
// a .rdata string with no name in the shared map
extern const char DAT_142df370c[];
// a .rdata string with no name in the shared map
extern const char DAT_142df3718[];

// src: PDB 1.10.155 (class and the static member)
class hkbProjectAssetManager
{
public:
    static void getFullNormalizedPath(const char* rootPath, const char* fileName, hkStringBuf& fullPath);
};

// src: PDB 1.10.155 (class and the static member)
class hkbLuaBase
{
private:
    static int hklua_dofile(hkbInternal::lua_State* L);
};

int hkbLuaBase::hklua_dofile(hkbInternal::lua_State* L)
{
    using namespace hkbInternal;

    hkStringBuf scriptPath;
    if (lua_gettop(L) > 0)
    {
        scriptPath = luaL_checklstring(L, 1, 0);
        lua_settop(L, 0);
    }

    lua_getglobal(L, DAT_142df36d0);
    hkStringBuf rootPath(luaL_checklstring(L, 1, 0));
    hkStringBuf finalPath(scriptPath);
    if (FUN_14175be10(&rootPath, DAT_142df36e0) != 0)
    {
        hkbProjectAssetManager::getFullNormalizedPath(rootPath.cString(), scriptPath.cString(), finalPath);
    }
    lua_pop(L, 1);

    if (FUN_141a0fe70(L, finalPath.cString()) == 0 && lua_pcall(L, 0, -1, 0) == 0)
    {
        return lua_gettop(L);
    }

    const char* errorText = lua_tostring(L, -1);
    {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, 512);
        ostr << DAT_142df36e8 << finalPath << DAT_142df370c << errorText;
        FUN_1416ddfb0(0xabbafe79, assertBuf, DAT_142df3718, 354);
    }
    lua_pop(L, 1);

    return lua_gettop(L);
}
}   // namespace f4m_1419face0
