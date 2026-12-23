// src/f4staging/f4blk_140500000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140509f70
namespace f4m_140509f70 {
class BSFixedString {
public:
    BSFixedString() {}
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
    long refCount;
};

struct ManagerPtr {
    BSAnimationGraphManager* ptr;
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
    virtual ~GraphHolder();
    virtual bool NotifyAnimationGraph(const BSFixedString& arEventName);
    virtual void* Other2();
    virtual void* Other3();
    virtual bool GetAnimationGraphManager(ManagerPtr& arManager) const;
};

class TESForm {
public:
    virtual ~TESForm();
    char pad[0x12];
    unsigned char formType;
    char pad2[0x2d];
};

class TESObjectREFR : public TESForm, public GraphHolder {
public:
    bool SendEvent(const BSFixedString& arEventName) { return NotifyAnimationGraph(arEventName); }
};

class RequestIdleFunctorTarget {
public:
    virtual ~RequestIdleFunctorTarget();
    long refCount;
};

struct TargetPtr {
    RequestIdleFunctorTarget* ptr;
    ~TargetPtr() {
        RequestIdleFunctorTarget* object = ptr;
        if (object) {
            if (_InterlockedExchangeAdd(&object->refCount, -1) - 1 == 0)
                delete object;
        }
    }
};

struct RequestIdleFunctor {
    BSFixedString first;
    BSFixedString second;
    TargetPtr target;
    void* extra;
};

extern bool FUN_1404e37d0(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset,
                          TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                          ScriptLocals* apScriptLocals, ...);
extern void FUN_1405150c0(BSAnimationGraphManager const* self, RequestIdleFunctor const& arFunctorC);
extern void FUN_1416a7500(RequestIdleFunctor* self, const BSFixedString& a, const BSFixedString& b, BSAnimationGraphManager* const* c);

extern ConsoleLog* DAT_1458e0ae0;
extern TESObjectREFR* DAT_145aa4388;

class Script {
public:
    static bool SendAnimEvent(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                              TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                              ScriptLocals* apScriptLocals, double& afReturnValue, unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x140509f70
bool Script::SendAnimEvent(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                           TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                           ScriptLocals* apScriptLocals, double& afReturnValue, unsigned int& auiOffset)
{
    char animPathA[512] = "";
    char eventNameA[512];
    bool ok = FUN_1404e37d0(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
                            apScriptLocals, eventNameA, animPathA);
    if (!apRefObject)
        apRefObject = DAT_145aa4388;
    if (ok && apRefObject) {
        if (!animPathA[0]) {
            if (!apRefObject->SendEvent(BSFixedString(eventNameA)))
                DAT_1458e0ae0->PrintLine("The event was not processed by the graph.");
        } else if (eventNameA[0]) {
            ManagerPtr spmanager;
            spmanager.ptr = 0;
            TESObjectREFR* actor = apRefObject->formType == 0x41 ? apRefObject : 0;
            if (actor && actor->GetAnimationGraphManager(spmanager)) {
                RequestIdleFunctor request;
                FUN_1416a7500(&request, BSFixedString(eventNameA), BSFixedString(animPathA), &spmanager.ptr);
                FUN_1405150c0(spmanager.ptr, request);
            }
        }
    }
    return ok;
}
}   // namespace f4m_140509f70
