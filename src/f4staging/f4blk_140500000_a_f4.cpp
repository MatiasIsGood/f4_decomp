// src/f4staging/f4blk_140500000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14050a2c0
namespace f4m_14050a2c0 {
class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    const char* pString;
};

class ConsoleLog {
public:
    void PrintLine(const char* apFormat, ...);
};

class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();
    bool IsChannelRegistered(const BSFixedString& arChannelName) const;
    long refCount;
};

struct ManagerPtr {
    BSAnimationGraphManager* ptr;
    BSAnimationGraphManager* operator->() const { return ptr; }
    ~ManagerPtr() {
        BSAnimationGraphManager* object = ptr;
        if (object) {
            if (_InterlockedDecrement(&object->refCount) == 0)
                delete object;
        }
    }
};

class GraphHolder {
public:
    struct Methods {
        void* other[4];
        bool (*get)(const GraphHolder*, ManagerPtr&);
    } * methods;
};

class TESObjectREFR {
public:
    char formAndHandle[0x48];
    GraphHolder holder;
};

namespace {
struct SetAnimationGraphVarFunctor {
    BSFixedString varName;
    char* varVal;
    char* varValOpt1;
    char* varValOpt2;
    bool success;
};
}

namespace AnimationSystemUtils {
template <class F> struct VisithkbGraphFunctor {
    F& functor;
};
}

extern bool FUN_1404e37d0(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset,
                          TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                          ScriptLocals* apScriptLocals, ...);
extern void FUN_140514320(BSAnimationGraphManager* self,
                          AnimationSystemUtils::VisithkbGraphFunctor<SetAnimationGraphVarFunctor>& arFunctor);

extern ConsoleLog* DAT_1458e0ae0;
extern TESObjectREFR* DAT_145aa4388;

class Script {
public:
    static bool SetAnimGraphVariable(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                     TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                     ScriptLocals* apScriptLocals, double& afReturnValue, unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x14050a2c0
bool Script::SetAnimGraphVariable(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                  TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                  ScriptLocals* apScriptLocals, double& afReturnValue, unsigned int& auiOffset)
{
    char varNameA[512];
    char varValA[512];
    char varValOpt1A[64] = "0";
    char varValOpt2A[64] = "0";
    char varValOpt3A[64] = "0";
    bool ok = FUN_1404e37d0(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
                            apScriptLocals, varNameA, varValA, varValOpt1A, varValOpt2A, varValOpt3A);
    if (!apRefObject)
        apRefObject = DAT_145aa4388;
    if (ok && apRefObject) {
        ManagerPtr spmgr;
        spmgr.ptr = 0;
        if (apRefObject->holder.methods->get(&apRefObject->holder, spmgr)) {
            if (spmgr->IsChannelRegistered(BSFixedString(varNameA))) {
                DAT_1458e0ae0->PrintLine("Data channel mapped to variable %s. Value not set.", varNameA);
            } else {
                SetAnimationGraphVarFunctor setVarFunctor = {BSFixedString(varNameA), varValA, varValOpt1A,
                                                              varValOpt2A, false};
                AnimationSystemUtils::VisithkbGraphFunctor<SetAnimationGraphVarFunctor> visithkbGraphFunctor = {
                    setVarFunctor};
                FUN_140514320(spmgr.ptr, visithkbGraphFunctor);
                if (!setVarFunctor.success)
                    DAT_1458e0ae0->PrintLine("Could not find variable or variable not using supported type (%s)",
                                             varNameA);
            }
        }
    }
    return ok;
}
}   // namespace f4m_14050a2c0
