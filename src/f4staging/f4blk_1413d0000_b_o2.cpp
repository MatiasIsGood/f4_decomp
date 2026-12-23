// src/f4staging/f4blk_1413d0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1413db070
namespace f4m_1413db070 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised
extern __declspec(thread) int32_t DAT_146a8c9c0; // allocation context of the current thread

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateScriptMemory(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

// Saves the thread's allocation context on entry and puts it back on exit.
struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};

// Type descriptor of a script value: a primitive kind, or a pointer to a complex type.
struct ScriptType
{
    enum Kind
    {
        kNone = 0,
        kString = 2,
        kInteger = 3,
        kFloat = 4,
        kBoolean = 5,
        kVariable = 6,
        kVariableArray = 16
    };

    struct Primitive
    {
        uint32_t kind;
        uint32_t detail;
    };

    union
    {
        uint64_t encoding;
        Primitive primitive;
    };

    explicit ScriptType(Kind kind) : encoding(0) { primitive.kind = kind; }
    static ScriptType ForParameter(Kind kind)
    {
        if (kind == kVariableArray) {
            ScriptType element(kVariable);
            return element.AsArray();
        }
        return ScriptType(kind);
    }
    ScriptType AsArray() const
    {
        ScriptType array(*this);
        array.primitive.kind += 10;
        return array;
    }
    ScriptType& operator=(const ScriptType& other)
    {
        encoding = other.encoding;
        return *this;
    }
};

struct ScriptParameter
{
    const char* name;
    ScriptType type;
};

typedef void (*NativeCallback)();

// Layout of BSScript::NF_util::NativeFunctionBase followed by the callback of the NativeFunction classes.
struct NativeFunction
{
    const void* dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    ScriptType returnType;
    ScriptParameter* parameters;
    uint16_t parameterCount;
    uint16_t parameterCapacity;
    uint32_t parameterFlags;
    bool isStatic;
    bool isCallableFromTasklets;
    bool isLatent;
    uint32_t userFlags;
    const char* documentation;
    NativeCallback callback;
};

struct VirtualMachine
{
    virtual void Method00();
    virtual void Method01();
    virtual void Method02();
    virtual void Method03();
    virtual void Method04();
    virtual void Method05();
    virtual void Method06();
    virtual void Method07();
    virtual void Method08();
    virtual void Method09();
    virtual void Method10();
    virtual void Method11();
    virtual void Method12();
    virtual void Method13();
    virtual void Method14();
    virtual void Method15();
    virtual void Method16();
    virtual void Method17();
    virtual void Method18();
    virtual void Method19();
    virtual void Method20();
    virtual void Method21();
    virtual void Method22();
    virtual void Method23();
    virtual void Method24();
    virtual void Method25();
    virtual void Method26();
    virtual void BindNativeMethod(NativeFunction* function);
    virtual void Method28();
    virtual void SetCallableFromTasklets(const char* scriptClass, const char* name, bool callable);
};

NativeFunction* FUN_14270da50(NativeFunction* function, const char* name, const char* scriptClass, bool isStatic,
                              uint32_t parameterCount);

void FUN_1413d66c0();
NativeFunction* FUN_1413df060(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_1413d6830();
extern const void* const DAT_142da1428[];
extern const void* const DAT_142da14e8[];
void FUN_1413d69d0();
extern const void* const DAT_142da15a8[];
void FUN_1413d6cd0();
extern const void* const DAT_142da1688[];
void FUN_1413d6d60();
void FUN_1413d6df0();
NativeFunction* FUN_1413ded10(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_1413d6f80();
extern const void* const DAT_142da1848[];
extern const void* const DAT_142da1908[];
void FUN_1413d7030();
extern const void* const DAT_142da19e8[];
void FUN_1413d7080();
NativeFunction* FUN_1413dfe90(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_1413d7210();
NativeFunction* FUN_1413df4d0(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_1413d74a0();
NativeFunction* FUN_1413df790(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_1413d7640();
void FUN_1413d77e0();
NativeFunction* FUN_1413e0330(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_1413d79c0();
void FUN_1413d7ba0();
NativeFunction* FUN_1413dffb0(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_1413d7dd0();
void FUN_1413d8000();
NativeFunction* FUN_1413e04c0(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_1413d8310();
extern const void* const DAT_142da2078[];
void FUN_1413d8440();
NativeFunction* FUN_1413e0160(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_1413d8680();
extern const void* const DAT_142da2248[];
void FUN_1413d8820();
void FUN_1413d8950();
void FUN_1413d8a80();
void FUN_1413d8bb0();
NativeFunction* FUN_1413def60(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_1413d8d50();
NativeFunction* FUN_1413dfd60(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_1413d8fa0();
extern const void* const DAT_142da2538[];
void FUN_1413d91b0();
void FUN_1413d9340();
void FUN_1413d93d0();
void FUN_1413d9460();
void FUN_1413d9590();
extern const void* const DAT_142da2688[];
extern const void* const DAT_142da2748[];
void FUN_1413d9660();
extern const void* const DAT_142da2828[];
void FUN_1413d98a0();
extern const void* const DAT_142da2908[];
void FUN_1413d99f0();
void FUN_1413d9b40();
void FUN_1413d9bd0();
void FUN_1413d9c60();
void FUN_1413d9d20();
void FUN_1413d9de0();
void FUN_1413d9e70();
void FUN_1413d9f00();
void FUN_1413d9f90();
void FUN_1413da020();
NativeFunction* FUN_1413df920(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_1413da160();
void FUN_1413da2e0();
NativeFunction* FUN_1413df5f0(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_1413da440();
void FUN_1413da660();
void FUN_1413da6f0();
NativeFunction* FUN_1413dfa40(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_1413da870();
void FUN_1413da9e0();
NativeFunction* FUN_1413dee20(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void FUN_1413dab40();
void FUN_1413dabd0();
void FUN_1413dac60();
void FUN_1413dacf0();
void FUN_1413dae20();
void FUN_1413daf50();
void FUN_1413dafe0();

inline NativeFunction* ConstructFunction0(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result)
{
    FUN_14270da50(function, name, scriptClass, false, 0);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    context.Leave();
    return function;
}

inline NativeFunction* ConstructFunction1(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first)
{
    FUN_14270da50(function, name, scriptClass, false, 1);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType::ForParameter(first);
    context.Leave();
    return function;
}

inline NativeFunction* ConstructLatentFunction1(NativeFunction* function, const char* name, const char* scriptClass,
                                                NativeCallback callback, const void* baseDispatch,
                                                const void* dispatch, ScriptType::Kind result, ScriptType::Kind first)
{
    ConstructFunction1(function, name, scriptClass, callback, baseDispatch, ScriptType::kBoolean, first);
    function->dispatch = dispatch;
    function->returnType = ScriptType(result);
    function->isLatent = true;
    return function;
}

inline NativeFunction* ConstructFunction2(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first, ScriptType::Kind second)
{
    FUN_14270da50(function, name, scriptClass, false, 2);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType::ForParameter(first);
    function->parameters[1].type = ScriptType::ForParameter(second);
    context.Leave();
    return function;
}

inline NativeFunction* NewFunction0(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction0(function, name, scriptClass, callback, dispatch, result) : 0;
}

inline NativeFunction* NewFunction1(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction1(function, name, scriptClass, callback, dispatch, result, first) : 0;
}

inline NativeFunction* NewLatentFunction1(const char* name, const char* scriptClass, NativeCallback callback,
                                          const void* baseDispatch, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function
        ? ConstructLatentFunction1(function, name, scriptClass, callback, baseDispatch, dispatch, result, first)
        : 0;
}

inline NativeFunction* NewFunction2(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first,
                                    ScriptType::Kind second)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction2(function, name, scriptClass, callback, dispatch, result, first, second) : 0;
}

typedef NativeFunction* (*ObjectFunctionConstructor)(NativeFunction* function, const char* name,
                                                     const char* scriptClass, NativeCallback callback,
                                                     VirtualMachine*& machine);

inline NativeFunction* NewObjectFunction(ObjectFunctionConstructor construct, const char* name,
                                         const char* scriptClass, NativeCallback callback, VirtualMachine*& machine)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? construct(function, name, scriptClass, callback, machine) : 0;
}

inline NativeFunction* ConstructLatentFunction2(NativeFunction* function, const char* name, const char* scriptClass,
                                                NativeCallback callback, const void* baseDispatch,
                                                const void* dispatch, ScriptType::Kind result, ScriptType::Kind first, ScriptType::Kind second)
{
    ConstructFunction2(function, name, scriptClass, callback, baseDispatch, ScriptType::kBoolean, first, second);
    function->dispatch = dispatch;
    function->returnType = ScriptType(result);
    function->isLatent = true;
    return function;
}

inline NativeFunction* NewLatentFunction2(const char* name, const char* scriptClass, NativeCallback callback,
                                          const void* baseDispatch, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first, ScriptType::Kind second)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function
        ? ConstructLatentFunction2(function, name, scriptClass, callback, baseDispatch, dispatch, result, first, second)
        : 0;
}


void FUN_1413db070(VirtualMachine*& machine)
{
    AllocationContext context;
    context.Enter(0x17);
    machine->BindNativeMethod(NewObjectFunction(FUN_1413df060, "AddInventoryEventFilter", "ScriptObject", FUN_1413d66c0, machine));
    machine->SetCallableFromTasklets("ScriptObject", "AddInventoryEventFilter", true);
    machine->BindNativeMethod(NewLatentFunction2("CallFunction", "ScriptObject", FUN_1413d6830, DAT_142da1428, DAT_142da14e8, ScriptType::kVariable, ScriptType::kString, ScriptType::kVariableArray));
    machine->SetCallableFromTasklets("ScriptObject", "CallFunction", true);
    machine->BindNativeMethod(NewFunction2("CallFunctionNoWait", "ScriptObject", FUN_1413d69d0, DAT_142da15a8, ScriptType::kNone, ScriptType::kString, ScriptType::kVariableArray));
    machine->SetCallableFromTasklets("ScriptObject", "CallFunctionNoWait", true);
    machine->BindNativeMethod(NewFunction1("CancelTimer", "ScriptObject", FUN_1413d6cd0, DAT_142da1688, ScriptType::kNone, ScriptType::kInteger));
    machine->SetCallableFromTasklets("ScriptObject", "CancelTimer", true);
    machine->BindNativeMethod(NewFunction1("CancelTimerGameTime", "ScriptObject", FUN_1413d6d60, DAT_142da1688, ScriptType::kNone, ScriptType::kInteger));
    machine->SetCallableFromTasklets("ScriptObject", "CancelTimerGameTime", true);
    machine->BindNativeMethod(NewObjectFunction(FUN_1413ded10, "CastAs", "ScriptObject", FUN_1413d6df0, machine));
    machine->SetCallableFromTasklets("ScriptObject", "CastAs", true);
    machine->BindNativeMethod(NewLatentFunction1("GetPropertyValue", "ScriptObject", FUN_1413d6f80, DAT_142da1848, DAT_142da1908, ScriptType::kVariable, ScriptType::kString));
    machine->SetCallableFromTasklets("ScriptObject", "GetPropertyValue", true);
    machine->BindNativeMethod(NewFunction0("IsBoundGameObjectAvailable", "ScriptObject", FUN_1413d7030, DAT_142da19e8, ScriptType::kBoolean));
    machine->SetCallableFromTasklets("ScriptObject", "IsBoundGameObjectAvailable", true);
    machine->BindNativeMethod(NewObjectFunction(FUN_1413dfe90, "RegisterForAnimationEvent", "ScriptObject", FUN_1413d7080, machine));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForAnimationEvent", true);
    machine->BindNativeMethod(NewObjectFunction(FUN_1413df4d0, "RegisterForCustomEvent", "ScriptObject", FUN_1413d7210, machine));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForCustomEvent", true);
    machine->BindNativeMethod(NewObjectFunction(FUN_1413df790, "RegisterForDetectionLOSGain", "ScriptObject", FUN_1413d74a0, machine));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForDetectionLOSGain", true);
    machine->BindNativeMethod(NewObjectFunction(FUN_1413df790, "RegisterForDetectionLOSLost", "ScriptObject", FUN_1413d7640, machine));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForDetectionLOSLost", true);
    machine->BindNativeMethod(NewObjectFunction(FUN_1413e0330, "RegisterForDirectLOSGain", "ScriptObject", FUN_1413d77e0, machine));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForDirectLOSGain", true);
    machine->BindNativeMethod(NewObjectFunction(FUN_1413e0330, "RegisterForDirectLOSLost", "ScriptObject", FUN_1413d79c0, machine));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForDirectLOSLost", true);
    machine->BindNativeMethod(NewObjectFunction(FUN_1413dffb0, "RegisterForDistanceLessThanEvent", "ScriptObject", FUN_1413d7ba0, machine));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForDistanceLessThanEvent", true);
    machine->BindNativeMethod(NewObjectFunction(FUN_1413dffb0, "RegisterForDistanceGreaterThanEvent", "ScriptObject", FUN_1413d7dd0, machine));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForDistanceGreaterThanEvent", true);
    machine->BindNativeMethod(NewObjectFunction(FUN_1413e04c0, "RegisterForHitEvent", "ScriptObject", FUN_1413d8000, machine));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForHitEvent", true);
    machine->BindNativeMethod(NewFunction0("RegisterForLooksMenuEvent", "ScriptObject", FUN_1413d8310, DAT_142da2078, ScriptType::kNone));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForLooksMenuEvent", true);
    machine->BindNativeMethod(NewObjectFunction(FUN_1413e0160, "RegisterForMagicEffectApplyEvent", "ScriptObject", FUN_1413d8440, machine));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForMagicEffectApplyEvent", true);
    machine->BindNativeMethod(NewFunction1("RegisterForMenuOpenCloseEvent", "ScriptObject", FUN_1413d8680, DAT_142da2248, ScriptType::kNone, ScriptType::kString));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForMenuOpenCloseEvent", true);
    machine->BindNativeMethod(NewFunction0("RegisterForPlayerSleep", "ScriptObject", FUN_1413d8820, DAT_142da2078, ScriptType::kNone));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForPlayerSleep", true);
    machine->BindNativeMethod(NewFunction0("RegisterForPlayerTeleport", "ScriptObject", FUN_1413d8950, DAT_142da2078, ScriptType::kNone));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForPlayerTeleport", true);
    machine->BindNativeMethod(NewFunction0("RegisterForPlayerWait", "ScriptObject", FUN_1413d8a80, DAT_142da2078, ScriptType::kNone));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForPlayerWait", true);
    machine->BindNativeMethod(NewObjectFunction(FUN_1413def60, "RegisterForRadiationDamageEvent", "ScriptObject", FUN_1413d8bb0, machine));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForRadiationDamageEvent", true);
    machine->BindNativeMethod(NewObjectFunction(FUN_1413dfd60, "RegisterForRemoteEvent", "ScriptObject", FUN_1413d8d50, machine));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForRemoteEvent", true);
    machine->BindNativeMethod(NewFunction2("RegisterForTrackedStatsEvent", "ScriptObject", FUN_1413d8fa0, DAT_142da2538, ScriptType::kNone, ScriptType::kString, ScriptType::kInteger));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForTrackedStatsEvent", true);
    machine->BindNativeMethod(NewFunction1("RegisterForTutorialEvent", "ScriptObject", FUN_1413d91b0, DAT_142da2248, ScriptType::kNone, ScriptType::kString));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForTutorialEvent", true);
    machine->BindNativeMethod(NewFunction0("RemoveAllInventoryEventFilters", "ScriptObject", FUN_1413d9340, DAT_142da2078, ScriptType::kNone));
    machine->SetCallableFromTasklets("ScriptObject", "RemoveAllInventoryEventFilters", true);
    machine->BindNativeMethod(NewObjectFunction(FUN_1413df060, "RemoveInventoryEventFilter", "ScriptObject", FUN_1413d93d0, machine));
    machine->SetCallableFromTasklets("ScriptObject", "RemoveInventoryEventFilter", true);
    machine->BindNativeMethod(NewFunction2("SendCustomEvent", "ScriptObject", FUN_1413d9460, DAT_142da15a8, ScriptType::kNone, ScriptType::kString, ScriptType::kVariableArray));
    machine->SetCallableFromTasklets("ScriptObject", "SendCustomEvent", true);
    machine->BindNativeMethod(NewLatentFunction2("SetPropertyValue", "ScriptObject", FUN_1413d9590, DAT_142da2688, DAT_142da2748, ScriptType::kNone, ScriptType::kString, ScriptType::kVariable));
    machine->SetCallableFromTasklets("ScriptObject", "SetPropertyValue", true);
    machine->BindNativeMethod(NewFunction2("SetPropertyValueNoWait", "ScriptObject", FUN_1413d9660, DAT_142da2828, ScriptType::kNone, ScriptType::kString, ScriptType::kVariable));
    machine->SetCallableFromTasklets("ScriptObject", "SetPropertyValueNoWait", true);
    machine->BindNativeMethod(NewFunction2("StartTimer", "ScriptObject", FUN_1413d98a0, DAT_142da2908, ScriptType::kNone, ScriptType::kFloat, ScriptType::kInteger));
    machine->SetCallableFromTasklets("ScriptObject", "StartTimer", true);
    machine->BindNativeMethod(NewFunction2("StartTimerGameTime", "ScriptObject", FUN_1413d99f0, DAT_142da2908, ScriptType::kNone, ScriptType::kFloat, ScriptType::kInteger));
    machine->SetCallableFromTasklets("ScriptObject", "StartTimerGameTime", true);
    machine->BindNativeMethod(NewFunction0("UnregisterForAllEvents", "ScriptObject", FUN_1413d9b40, DAT_142da2078, ScriptType::kNone));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForAllEvents", true);
    machine->BindNativeMethod(NewFunction0("UnregisterForAllCustomEvents", "ScriptObject", FUN_1413d9bd0, DAT_142da2078, ScriptType::kNone));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForAllCustomEvents", true);
    machine->BindNativeMethod(NewObjectFunction(FUN_1413def60, "UnregisterForAllHitEvents", "ScriptObject", FUN_1413d9c60, machine));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForAllHitEvents", true);
    machine->BindNativeMethod(NewObjectFunction(FUN_1413def60, "UnregisterForAllMagicEffectApplyEvents", "ScriptObject", FUN_1413d9d20, machine));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForAllMagicEffectApplyEvents", true);
    machine->BindNativeMethod(NewFunction0("UnregisterForAllMenuOpenCloseEvents", "ScriptObject", FUN_1413d9de0, DAT_142da2078, ScriptType::kNone));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForAllMenuOpenCloseEvents", true);
    machine->BindNativeMethod(NewFunction0("UnregisterForAllRadiationDamageEvents", "ScriptObject", FUN_1413d9e70, DAT_142da2078, ScriptType::kNone));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForAllRadiationDamageEvents", true);
    machine->BindNativeMethod(NewFunction0("UnregisterForAllRemoteEvents", "ScriptObject", FUN_1413d9f00, DAT_142da2078, ScriptType::kNone));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForAllRemoteEvents", true);
    machine->BindNativeMethod(NewFunction0("UnregisterForAllTrackedStatsEvents", "ScriptObject", FUN_1413d9f90, DAT_142da2078, ScriptType::kNone));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForAllTrackedStatsEvents", true);
    machine->BindNativeMethod(NewObjectFunction(FUN_1413df920, "UnregisterForAnimationEvent", "ScriptObject", FUN_1413da020, machine));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForAnimationEvent", true);
    machine->BindNativeMethod(NewObjectFunction(FUN_1413df4d0, "UnregisterForCustomEvent", "ScriptObject", FUN_1413da160, machine));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForCustomEvent", true);
    machine->BindNativeMethod(NewObjectFunction(FUN_1413df5f0, "UnregisterForDistanceEvents", "ScriptObject", FUN_1413da2e0, machine));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForDistanceEvents", true);
    machine->BindNativeMethod(NewObjectFunction(FUN_1413e04c0, "UnregisterForHitEvent", "ScriptObject", FUN_1413da440, machine));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForHitEvent", true);
    machine->BindNativeMethod(NewFunction0("UnregisterForLooksMenuEvent", "ScriptObject", FUN_1413da660, DAT_142da2078, ScriptType::kNone));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForLooksMenuEvent", true);
    machine->BindNativeMethod(NewObjectFunction(FUN_1413dfa40, "UnregisterForLOS", "ScriptObject", FUN_1413da6f0, machine));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForLOS", true);
    machine->BindNativeMethod(NewObjectFunction(FUN_1413e0160, "UnregisterForMagicEffectApplyEvent", "ScriptObject", FUN_1413da870, machine));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForMagicEffectApplyEvent", true);
    machine->BindNativeMethod(NewObjectFunction(FUN_1413dee20, "UnregisterForMenuOpenCloseEvent", "ScriptObject", FUN_1413da9e0, machine));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForMenuOpenCloseEvent", true);
    machine->BindNativeMethod(NewFunction0("UnregisterForPlayerSleep", "ScriptObject", FUN_1413dab40, DAT_142da2078, ScriptType::kNone));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForPlayerSleep", true);
    machine->BindNativeMethod(NewFunction0("UnregisterForPlayerTeleport", "ScriptObject", FUN_1413dabd0, DAT_142da2078, ScriptType::kNone));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForPlayerTeleport", true);
    machine->BindNativeMethod(NewFunction0("UnregisterForPlayerWait", "ScriptObject", FUN_1413dac60, DAT_142da2078, ScriptType::kNone));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForPlayerWait", true);
    machine->BindNativeMethod(NewObjectFunction(FUN_1413def60, "UnregisterForRadiationDamageEvent", "ScriptObject", FUN_1413dacf0, machine));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForRadiationDamageEvent", true);
    machine->BindNativeMethod(NewObjectFunction(FUN_1413df4d0, "UnregisterForRemoteEvent", "ScriptObject", FUN_1413dae20, machine));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForRemoteEvent", true);
    machine->BindNativeMethod(NewObjectFunction(FUN_1413dee20, "UnregisterForTrackedStatsEvent", "ScriptObject", FUN_1413daf50, machine));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForTrackedStatsEvent", true);
    machine->BindNativeMethod(NewObjectFunction(FUN_1413dee20, "UnregisterForTutorialEvent", "ScriptObject", FUN_1413dafe0, machine));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForTutorialEvent", true);
    context.Leave();
}
}   // namespace f4m_1413db070
