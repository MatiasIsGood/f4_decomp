// src/f4staging/f4blk_1419f0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdarg.h>

// @f4 0x1419fa640
namespace f4m_1419fa640 {
// src: PC_PDB_2019 0x1419fa640 (hkbLuaBase::hklua_hkbAssignNullDockingTarget,
// Havok/Behavior/Behavior/Generator/Script/Lua/hkbLuaBase.cpp)
// Lua binding: clears the docking target of the current character's controller driver.

namespace hkbInternal
{
    struct lua_State;
}

class hkbContext;

// src: Havok (hkbCharacterControllerDriver, reduced)
class hkbCharacterControllerDriver : public hkReferencedObject
{
public:
    hkRefPtr<hkReferencedObject> m_dockingTarget;   // 10 (reasoned name, from the error text)
};

// src: Havok (hkbCharacter, reduced)
class hkbCharacter : public hkReferencedObject
{
public:
    char m_unk10[0x68 - 0x10];
    hkbCharacterControllerDriver* m_characterControllerDriver;   // 68
};

// src: PC_PDB_2019 (hkbLuaBase)
class hkbLuaBase
{
public:
    class LuaOptions;

private:
    static int hklua_hkbAssignNullDockingTarget(hkbInternal::lua_State* L);

    static int hklua_error(hkbInternal::lua_State* L, bool condition, const char* format, ...);
    static const LuaOptions* getOptions(hkbInternal::lua_State* L);
    static const hkbCharacter* accessCharacter(hkbInternal::lua_State* L, const hkbContext* context);
};

// hkbLuaBase::accessBehavior overload taking the options (src: PC_PDB_2019); the shared map binds this address under
// another overload's signature.
const hkbContext* FUN_1419fb1b0(hkbInternal::lua_State* L, const hkbLuaBase::LuaOptions* options);

int hkbLuaBase::hklua_hkbAssignNullDockingTarget(hkbInternal::lua_State* L)
{
    const hkbCharacter* character = accessCharacter(L, FUN_1419fb1b0(L, getOptions(L)));
    hklua_error(L, character->m_characterControllerDriver != 0,
        "Cannot set the docking target of a character that doesn't support a character controller.");
    character->m_characterControllerDriver->m_dockingTarget = 0;
    return 0;
}
}   // namespace f4m_1419fa640

// @f4 0x1419fa6e0
namespace f4m_1419fa6e0 {
extern uint64_t FUN_1418c1e10(uint64_t);
extern void FUN_1419fafb0(uint64_t, uint64_t, uint64_t);
extern uint64_t FUN_1419fb100(uint64_t);
extern uint64_t FUN_1419fb240(uint64_t, uint64_t);
extern void FUN_1419fdd80(uint64_t, uint64_t);

uint64_t FUN_1419fa6e0(uint64_t argument1)
{
  uint64_t value1;
  int64_t value2;

  FUN_1419fafb0((uint64_t)(argument1), (uint64_t)(0), (uint64_t)("getUpAxis"));
  value1 = FUN_1419fb100((uint64_t)(argument1));
  value2 = FUN_1419fb240((uint64_t)(argument1), (uint64_t)(value1));
  value1 = FUN_1418c1e10((uint64_t)(*(uint64_t *)(value2 + 0xa0)));
  FUN_1419fdd80((uint64_t)(argument1), (uint64_t)(value1));
  return 1;
}
}   // namespace f4m_1419fa6e0

// @f4 0x1419fab40
namespace f4m_1419fab40 {
struct LuaBufferWriter
{
    void* array;
};

struct Ostream
{
    void* a;
    void* b;
    void* c;
    void* d;
};

extern char DAT_142df36e8[];
extern char DAT_142df370c[];
extern char DAT_142df3770[];

void FUN_1416ddfb0(uint32_t a1, uint64_t a2, uint64_t a3, uint32_t a4);
void* FUN_1416de070(void* ostr, void* buf, int bufSize);
void FUN_1416de130(void* ostr);
void* FUN_14174d030(void* os, const char* text);
void* FUN_14174d6a0(void* os, void* str);
void FUN_1419f8390(void* bufferWriter, void* array);
int FUN_1419f83a0(void* state, const void* data, uint64_t size, void* bufferWriter);
void* FUN_141a02c80(void* vL);
int FUN_141a03310(void* state, void* writer, void* bufferWriter);
int FUN_141a0fe30(void* state, const void* data, uint64_t size, const char* name);
void FUN_141a560c0(void* state, int n);
char* FUN_141a56610(void* state, int index);

bool FUN_1419fab40(void* vL, void* outBytecode, void* fullPath, void* fileContents)
{
    void* luaState = FUN_141a02c80(vL);
    const char* name = *(const char**)fullPath;
    int size = *(int*)((uint8_t*)fileContents + 8);
    const void* data = *(void**)fileContents;
    if (FUN_141a0fe30(luaState, data, (uint64_t)(int64_t)size, name) != 0)
    {
        const char* errString = FUN_141a56610(luaState, -1);
        Ostream ostr;
        char assertBuf[0x200];
        FUN_1416de070(&ostr, assertBuf, 0x200);
        void* os = FUN_14174d030(&ostr, DAT_142df36e8);
        os = FUN_14174d6a0(os, fullPath);
        os = FUN_14174d030(os, DAT_142df370c);
        FUN_14174d030(os, errString);
        FUN_1416ddfb0(0x3b51aa2d, (uint64_t)assertBuf, (uint64_t)"Generator\\Script\\Lua\\hkbLuaBase.cpp", 499);
        FUN_1416de130(&ostr);
        FUN_141a560c0(luaState, 1);
        return false;
    }
    *(uint32_t*)((uint8_t*)outBytecode + 8) = 0;
    LuaBufferWriter bufferWriter;
    FUN_1419f8390(&bufferWriter, outBytecode);
    bool result = true;
    if (FUN_141a03310(luaState, (void*)FUN_1419f83a0, &bufferWriter) != 0)
    {
        Ostream ostr;
        char assertBuf[0x200];
        FUN_1416de070(&ostr, assertBuf, 0x200);
        void* os = FUN_14174d030(&ostr, DAT_142df3770);
        FUN_14174d6a0(os, fullPath);
        FUN_1416ddfb0(0x3a67ac8e, (uint64_t)assertBuf, (uint64_t)"Generator\\Script\\Lua\\hkbLuaBase.cpp", 0x200);
        FUN_1416de130(&ostr);
        result = false;
    }
    FUN_141a560c0(luaState, 1);
    return result;
}
}   // namespace f4m_1419fab40

// @f4 0x1419faf40
namespace f4m_1419faf40 {
void FUN_141a032e0(uint64_t a1, int a2);
uint64_t FUN_141a03320(uint64_t a1);
int64_t FUN_141a03410(uint64_t a1, uint64_t a2, uint64_t a3);
void FUN_141a104f0(uint64_t a1, int a2);

int FUN_1419faf40(uint64_t a1, char a2, uint64_t a3, ...)
{
    if (a2 != '\0')
        return 0;
    va_list args;
    va_start(args, a3);
    FUN_141a104f0(a1, 1);
    FUN_141a03410(a1, a3, (uint64_t)args);
    FUN_141a032e0(a1, 2);
    return (int)FUN_141a03320(a1);
}
}   // namespace f4m_1419faf40

// @f4 0x1419fafb0
namespace f4m_1419fafb0 {
int FUN_141a55fc0(void*);
int FUN_141a0f9b0(void*, const char*, ...);

void FUN_1419fafb0(void* apArg1, int apArg2, const char* apArg3)
{
    int result = FUN_141a55fc0(apArg1);
    if (result != apArg2)
    {
        FUN_141a0f9b0(apArg1, "Error: %s expected %d arguments, found %d.", apArg3, apArg2, result);
    }
}
}   // namespace f4m_1419fafb0
