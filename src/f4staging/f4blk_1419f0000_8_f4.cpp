// src/f4staging/f4blk_1419f0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419f8440
namespace f4m_1419f8440 {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x1419f8440; hkbLuaBase::LuaFileInfo layout from tools\pdb_types.py); no SDK source; string literals read from the game image

class hkaRaycastInterface;
class hkbAttachmentManager;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbEvent;
class hkbEventBase;
class hkbEventPayload;
class hkbEventQueue;
class hkbGeneratorOutput;
class hkbGeneratorOutputListener;
namespace hkbInternal {
    struct lua_State;
}
class hkbLuaBase;
class hkbNode;
class hkbNodeInternalStateInfo;
class hkbPhysicsInterface;
class hkbSharedEventQueue;
class hkbSpatialQueryInterface;
struct hkbSyncVariableSetup;
class hkbLuaBase
{
public:
    struct LuaFileInfo
    {
        hkStringPtr m_fileName;   // 0x0
        int m_lineNumber;   // 0x8
    };
    class LuaOptions;
    class LuaOptions
    {
    public:
        bool isValid() const;   // callee 0x1419f8330
        hkbInternal::lua_State * getLuaState() const;   // callee 0x1419f8370
        const char* m_script;   // 0x0
        const char* m_rootPath;   // 0x8
        const hkbContext* m_context;   // 0x10
        hkbGeneratorOutput* m_output;   // 0x18
        const hkbEvent* m_event;   // 0x20
        hkbSpatialQueryInterface* m_queryInterface;   // 0x28
        float m_timestep;   // 0x30
        int m_refId;   // 0x34
        unsigned int m_internalData;   // 0x38
        const char* m_callerName;   // 0x40
    };
    static int callLua(hkbLuaBase::LuaOptions const * options, bool createRef, bool * returnValue);   // the target
    static void changeLuaPath(hkbInternal::lua_State * L, char const * path);   // callee 0x1419f8980
    static void hklua_setglobal(hkbInternal::lua_State * L, char const * k);   // callee 0x1419f8a00
private:
    static hkBool hkBool_check(hkbInternal::lua_State * L, int i);   // callee 0x1419fbdf0
public:
    static int getFileInfoFromFunction(void * vL, char const * functionName, hkbLuaBase::LuaFileInfo & result);   // callee 0x141a02b90
};
class hkbContext
{
public:
    hkbCharacter* m_character;   // 0x0
    hkbBehaviorGraph* m_rootBehavior;   // 0x8
    hkbBehaviorGraph* m_behavior;   // 0x10
    const hkPointerMap<hkbNode const *,int,hkContainerHeapAllocator>* m_nodeToIndexMap;   // 0x18
    hkbEventQueue* m_eventQueue;   // 0x20
    hkbSharedEventQueue* m_sharedEventQueue;   // 0x28
    hkbGeneratorOutputListener* m_generatorOutputListener;   // 0x30
    hkbSyncVariableSetup* m_syncVariableSetup;   // 0x38
    hkBool m_eventTriggeredTransition;   // 0x40
    hkPointerMap<short,hkbNodeInternalStateInfo const *,hkContainerHeapAllocator>* m_nodeIdToInternalState;   // 0x48
    hkRefPtr<hkbPhysicsInterface> m_physicsInterface;   // 0x50
    hkbAttachmentManager* m_attachmentManager;   // 0x58
};
class hkbGeneratorOutput
{
public:
    struct Tracks;
    hkbGeneratorOutput::Tracks* m_tracks;   // 0x0
    bool m_deleteTracks;   // 0x8
};
class hkbEventBase
{
public:
    int m_id;   // 0x0
    hkbEventPayload* m_payload;   // 0x8
};
class hkbEvent : public hkbEventBase
{
public:
    hkbNode* m_sender;   // 0x10
};
class hkaRaycastInterface
{
public:
    virtual ~hkaRaycastInterface();   // the vptr at 0 (declared only)
};
class hkbSpatialQueryInterface : public hkaRaycastInterface
{
public:
};
namespace hkString {
    int strCmp(char const * a, char const * b);   // callee 0x141654840
}
namespace hkbInternal {
    void lua_pushlightuserdata(hkbInternal::lua_State * s, void * p);   // callee 0x141a56110
    int lua_pcall(hkbInternal::lua_State * s, int nargs, int nresults, int errfunc);   // call site +0x162 (?lua_pcall@hkbInternal@@YAHPEAUlua_State@1@HHH@Z)
}
namespace hkString {
    char const * strStr(char const * haystack, char const * needle);   // callee 0x141654af0
}
namespace hkbInternal {
    int luaL_loadstring(hkbInternal::lua_State * s, char const * str);   // callee 0x141a0fe90
}
namespace hkbInternal {
    void lua_rawget(hkbInternal::lua_State * s, int index);   // callee 0x141a56460
}
namespace hkbInternal {
    void lua_rawgeti(hkbInternal::lua_State * s, int index, int n);   // callee 0x141a56490
}
namespace hkbInternal {
    char const * lua_pushvfstring(hkbInternal::lua_State * s, char const * fmt, char * argp);   // callee 0x141a033d0
}
namespace hkbInternal {
    char const * lua_tostring(hkbInternal::lua_State * s, int index);   // callee 0x141a56610
}
namespace hkbInternal {
    int lua_isboolean(hkbInternal::lua_State * s, int index);   // callee 0x141a55fe0
}
namespace hkbInternal {
    int lua_gettop(hkbInternal::lua_State * s);   // callee 0x141a55fc0
}
namespace hkbInternal {
    void lua_pop(hkbInternal::lua_State * s, int n);   // callee 0x141a560c0
}
extern "C" int FUN_141a101d0(hkbInternal::lua_State * s, int t);   // hkbInternal::luaL_ref (its decorated name ?luaL_ref@hkbInternal@@YAHPEAUlua_State@1@H@Z is not in the checker's symbol map, so the call binds by address)
extern "C" int FUN_1416ddfb0(int id, char const * description, char const * file, int line);   // hkError::messageAssert (its decorated name ?messageAssert@hkError@@SAHHPEBD0H@Z is not in the checker's symbol map, so the call binds by address)


int hkbLuaBase::callLua(const hkbLuaBase::LuaOptions* options, bool createRef, bool* returnValue)
{
    if (!options || !options->m_script || !options->m_rootPath || hkString::strCmp(options->m_script, "") == 0 || !options->isValid())
    {
        return -1;
    }
    hkbInternal::lua_State* L = options->getLuaState();
    changeLuaPath(L, options->m_rootPath);
    hkbInternal::lua_pushlightuserdata(L, (void*)options);
    hklua_setglobal(L, "hkbSelf");

    int ref = options->m_refId;
    if (ref == -1)
    {
        const char* script = options->m_script;
        hkStringPtr scriptStringWithReturn;
        if (returnValue && !hkString::strStr(script, "return"))
        {
            scriptStringWithReturn.printf("return %s", script);
            script = scriptStringWithReturn.cString();
        }
        hkbInternal::luaL_loadstring(L, script);
        if (createRef)
        {
            hkbInternal::lua_rawget(L, -1);
            ref = FUN_141a101d0(L, -10000);
        }
    }
    else
    {
        hkbInternal::lua_rawgeti(L, -10000, ref);
    }


    const int err = hkbInternal::lua_pcall(L, 0, returnValue != 0, 0);
    hkStringPtr msg;
    {

        if (err)
        {
            msg.printf("\t%s\n", hkbInternal::lua_tostring(L, -1));
            hkbInternal::lua_pop(L, 1);
        }
        else if (returnValue)
        {
            if (!hkbInternal::lua_isboolean(L, -1))
            {
                msg.printf("\tError: expecting boolean return value from conditional statement.\n");
                *returnValue = true;
            }
            else
            {
                *returnValue = hkBool_check(L, -1);
            }
            if (hkbInternal::lua_gettop(L))
            {
                hkbInternal::lua_pop(L, 1);
            }
        }
    }
    if (msg.cString())
    {
        hkStringBuf scriptFunction(options->m_script);
        hkStringBuf warningMessage;
        hkbLuaBase::LuaFileInfo fileInfo;
        scriptFunction.replace(" ", "", hkStringBuf::REPLACE_ALL);
        if (scriptFunction.endsWithCase("()"))
        {
            scriptFunction.chompEnd(2);
        }
        fileInfo.m_fileName.set("", -1);
        fileInfo.m_lineNumber = -1;
        const char* callerName = options->m_callerName ? options->m_callerName : "<unknown>";
        if (getFileInfoFromFunction(L, scriptFunction, fileInfo))
        {
            hkStringBuf fileName(fileInfo.m_fileName.cString());
            fileName.pathBasename();
            warningMessage.appendJoin("Warning in file ", fileName, "(", 0, 0, 0);
            warningMessage.appendPrintf("%d", fileInfo.m_lineNumber);
            warningMessage.appendJoin(") called from ", callerName, " : \n", msg, 0, 0);
        }
        else
        {
            warningMessage.appendJoin("Warning in script ", scriptFunction, " called from ", callerName, ": \n", msg);
        }
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << warningMessage.cString();
        FUN_1416ddfb0(0xabbab020, assertBuf, "Generator\\Script\\Lua\\hkbLuaBase.cpp", 666);
    }
    return ref;
}
}   // namespace f4m_1419f8440
