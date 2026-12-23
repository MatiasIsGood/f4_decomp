#include "f4_common.h"
#include <intrin.h>

class Actor;
class BSFixedString;

struct MemoryManager
{
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised
extern __declspec(thread) int32_t DAT_146a8c9c0; // allocation context of the current thread

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
MemoryManager* FUN_1400048a0();
void* AllocateDefaultAlignedBytes(size_t size);

inline void* operator new(size_t, void* where) { return where; }
inline void operator delete(void*, void*) {}

inline void* AllocA(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}
inline void* AllocH(size_t size) { return AllocateDefaultAlignedBytes(size); }
inline void* AllocM(size_t size)
{
    MemoryManager* manager = FUN_1400048a0();
    return manager->Allocate(size, 0, false);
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

// Reference-counted description of a script object type.
struct ObjectType
{
    virtual ~ObjectType();
    long references;
};

inline void ReleaseObjectType(ObjectType* type)
{
    if (type && _InterlockedDecrement(&type->references) == 0)
        delete type;
}

// Type descriptor of a script value: a primitive kind, or a pointer to a complex type.
struct ScriptType
{
    enum Kind
    {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInteger = 3,
        kFloat = 4,
        kBoolean = 5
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

    ScriptType() : encoding(0) {}
    ScriptType(Kind kind) : encoding(0) { primitive.kind = kind; }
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

struct IFunction
{
    virtual void Unused();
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
    virtual bool GetObjectType(uint32_t formType, ObjectType*& type);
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
    virtual void BindNativeMethod(IFunction* function);
    virtual void Method28();
    virtual void SetCallableFromTasklets(const char* scriptClass, const char* name, bool callable);
};

ScriptType FUN_1426fcb40(ObjectType*& type, bool constant);
ScriptType FUN_1413a39d0(VirtualMachine* machine);

namespace BSScript
{
    struct StaticFunctionTag;
    template <class T> class ArrayWrapper;

    template <class T> struct TypeOf;
    template <> struct TypeOf<void> { static ScriptType Get(VirtualMachine*&) { return ScriptType(ScriptType::kNone); } };
    template <> struct TypeOf<const BSFixedString&> { static ScriptType Get(VirtualMachine*&) { return ScriptType(ScriptType::kString); } };
    template <> struct TypeOf<BSFixedString> { static ScriptType Get(VirtualMachine*&) { return ScriptType(ScriptType::kString); } };
    template <> struct TypeOf<int32_t> { static ScriptType Get(VirtualMachine*&) { return ScriptType(ScriptType::kInteger); } };
    template <> struct TypeOf<uint32_t> { static ScriptType Get(VirtualMachine*&) { return ScriptType(ScriptType::kInteger); } };
    template <> struct TypeOf<float> { static ScriptType Get(VirtualMachine*&) { return ScriptType(ScriptType::kFloat); } };
    template <> struct TypeOf<bool> { static ScriptType Get(VirtualMachine*&) { return ScriptType(ScriptType::kBoolean); } };
    template <> struct TypeOf<ArrayWrapper<Actor*> > { static ScriptType Get(VirtualMachine*& machine) { return FUN_1413a39d0(machine); } };

    struct NoReturnType {};

    // Stand-in for BSScript::NF_util::NativeFunctionBase; its constructor is the function named in the class name.
    class NativeFunctionBase_FUN_14270da50 : public IFunction
    {
    public:
        NativeFunctionBase_FUN_14270da50(const char* name, const char* scriptClass, bool isStatic, uint32_t parameterCount);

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
    };
    typedef NativeFunctionBase_FUN_14270da50 NativeFunctionBase;

    template <class Tag, class R> class NativeFunction0 : public NativeFunctionBase
    {
    public:
        NativeFunction0(const char* name, const char* scriptClass, NativeCallback function, VirtualMachine*& machine)
            : NativeFunctionBase(name, scriptClass, true, 0), callback(function)
        {
            AllocationContext context;
            context.Enter(0x12);
            returnType = TypeOf<R>::Get(machine);
            context.Leave();
        }
        NativeFunction0(const char* name, const char* scriptClass, NativeCallback function, NoReturnType)
            : NativeFunctionBase(name, scriptClass, true, 0), callback(function)
        {
        }
        virtual void Unused();
        NativeCallback callback;
    };

    template <class Tag, class R, class A> class NativeFunction1 : public NativeFunctionBase
    {
    public:
        NativeFunction1(const char* name, const char* scriptClass, NativeCallback function, VirtualMachine*& machine)
            : NativeFunctionBase(name, scriptClass, true, 1), callback(function)
        {
            AllocationContext context;
            context.Enter(0x12);
            returnType = TypeOf<R>::Get(machine);
            parameters[0].type = TypeOf<A>::Get(machine);
            context.Leave();
        }
        virtual void Unused();
        NativeCallback callback;
    };

    template <class Tag, class R, class A, class B> class NativeFunction2 : public NativeFunctionBase
    {
    public:
        NativeFunction2(const char* name, const char* scriptClass, NativeCallback function, VirtualMachine*& machine)
            : NativeFunctionBase(name, scriptClass, true, 2), callback(function)
        {
            AllocationContext context;
            context.Enter(0x12);
            returnType = TypeOf<R>::Get(machine);
            parameters[0].type = TypeOf<A>::Get(machine);
            parameters[1].type = TypeOf<B>::Get(machine);
            context.Leave();
        }
        virtual void Unused();
        NativeCallback callback;
    };

    template <class Tag, class R, class A, class B, class C> class NativeFunction3 : public NativeFunctionBase
    {
    public:
        NativeFunction3(const char* name, const char* scriptClass, NativeCallback function, VirtualMachine*& machine)
            : NativeFunctionBase(name, scriptClass, true, 3), callback(function)
        {
            AllocationContext context;
            context.Enter(0x12);
            returnType = TypeOf<R>::Get(machine);
            parameters[0].type = TypeOf<A>::Get(machine);
            parameters[1].type = TypeOf<B>::Get(machine);
            parameters[2].type = TypeOf<C>::Get(machine);
            context.Leave();
        }
        virtual void Unused();
        NativeCallback callback;
    };

    // Stand-in for the six-parameter native function class; its constructor is the function named in the class name.
    class NativeFunction6_FUN_1413c94e0 : public NativeFunctionBase
    {
    public:
        NativeFunction6_FUN_1413c94e0(const char* name, const char* scriptClass, NativeCallback function, VirtualMachine*& machine);
        NativeCallback callback;
    };

    template <class Tag, class R, class A, class B, class C, class D, class E, class F>
    class NativeLatentFunction6 : public NativeFunction6_FUN_1413c94e0
    {
    public:
        NativeLatentFunction6(const char* name, const char* scriptClass, NativeCallback function, VirtualMachine*& machine)
            : NativeFunction6_FUN_1413c94e0(name, scriptClass, function, machine)
        {
            returnType = TypeOf<R>::Get(machine);
            isLatent = true;
        }
        virtual void Unused();
    };
}

using namespace BSScript;

void FUN_1413c01f0();
void DAT_1413c02b0();
void FUN_1413c00e0();
void DAT_1413c5770();
void DAT_1413c5790();
void DAT_1413c57b0();
void FUN_1413c02f0();
void DAT_1413c03a0();
void FUN_1413c03e0();
void FUN_1413c0490();
void FUN_1413c05f0();
void FUN_1413c0850();
void FUN_1413c09b0();
void FUN_1413c0c10();
void FUN_1413c0ca0();
void DAT_1413c57c0();
void DAT_1413c57f0();
void DAT_1413c5810();
void FUN_1413c0dc0();
void FUN_1413c0e80();
void DAT_1413c5830();
void DAT_1413c5850();
void FUN_1413c10a0();
void FUN_1413c1110();
void FUN_1413c1170();
void FUN_1413c11d0();
void DAT_1413c1250();
void FUN_1413c1260();
void FUN_1413c14e0();
void DAT_1413c5860();
void FUN_1413c1550();
void FUN_1413c15c0();
void FUN_1413c1640();
void FUN_1413c1670();
void FUN_1413c1750();
void DAT_1413c5870();
void DAT_1413c1900();
void DAT_1413c1940();
void DAT_1413c1960();
void FUN_1413c1980();
void DAT_1413c1a00();
void DAT_1413c1a20();
void DAT_1413c1a40();
void DAT_1413c1a60();
void DAT_1413c1a80();
void DAT_1413c1aa0();
void FUN_1413c1ac0();
void DAT_1413c5880();
void DAT_1413c5890();
void DAT_1413c58a0();
void FUN_1413c1b10();
void DAT_1413c1b50();
void DAT_1413c1920();
void DAT_1413c58b0();
void DAT_1413c1b70();
void FUN_1413c1b90();
void DAT_1413c58d0();
void DAT_1413c58e0();
void FUN_1413c1c80();
void FUN_1413c1d50();
void DAT_1413c1dc0();
void FUN_1413c1de0();
void DAT_1413c1e80();
void DAT_1413c1ea0();
void DAT_1413c58f0();
void DAT_1413c5910();
void DAT_1413c5930();
void DAT_1413c5940();
void DAT_1413c5980();
void DAT_1413c59a0();
void DAT_1413c59b0();
void DAT_1413c59d0();
void DAT_1413c59f0();
void DAT_1413c5a00();
void DAT_1413c1ff0();
void FUN_1413c1ed0();
void FUN_1413c1f80();
void DAT_1413c5a20();
void DAT_1413c5a30();
void DAT_1413c5a40();
void DAT_1413c5a50();
void DAT_1413c5a60();
void DAT_1413c5a70();
void DAT_1413c5a80();
void DAT_1413c5ab0();
void DAT_1413c5ac0();
void DAT_1413c5ad0();
void FUN_1413c2010();
void DAT_1413c5af0();
void DAT_1413c5b10();
void DAT_1413c5b30();
void DAT_1413c5b50();
void FUN_1413c2130();
void FUN_1413c2160();
void FUN_1413c2180();
void FUN_1413c21a0();
void FUN_1413c21c0();
void FUN_1413c21e0();
void FUN_1413c2200();
void FUN_1413c2220();
void FUN_1413c2240();
void FUN_1413c2260();
void FUN_1413c2280();
void FUN_1413c22a0();
IFunction* FUN_1413c93e0(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* FUN_1413bc650(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* FUN_1413c9000(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* FUN_1413c8e60(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* FUN_1413c8d00(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* FUN_1413c7d30(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* FUN_1413c8260(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* FUN_1413c7880(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* FUN_1413c77a0(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* FUN_1413c86b0(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* FUN_1413c81c0(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* FUN_1413bc8f0(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* FUN_1413c7f80(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* FUN_1413c7b50(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* FUN_1413afd30(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* FUN_1413c8600(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* FUN_1413c80c0(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* FUN_1413c8c30(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* FUN_1413c84e0(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* FUN_1413bc850(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* FUN_1413c8020(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* FUN_1413c8ae0(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* FUN_1413c8a10(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* FUN_1413afc30(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* FUN_1413c91a0(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* FUN_1413c87d0(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* FUN_1413c8960(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* FUN_1413c7ad0(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
IFunction* FUN_1413c7960(void*, const char*, const char*, NativeCallback, VirtualMachine*&);
typedef IFunction* (*FunctionConstructor)(void*, const char*, const char*, NativeCallback, VirtualMachine*&);

inline IFunction* Make(void* memory, FunctionConstructor construct, const char* name, const char* scriptClass,
                       NativeCallback function, VirtualMachine*& machine)
{
    return memory ? construct(memory, name, scriptClass, function, machine) : 0;
}

void FUN_1413c22c0(VirtualMachine*& machine)
{
    AllocationContext context;
    context.Enter(0x17);
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction1<StaticFunctionTag, void, int32_t>("AddAchievement", "Game", FUN_1413c01f0, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction1<StaticFunctionTag, void, int32_t>("AddPerkPoints", "Game", DAT_1413c02b0, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction2<StaticFunctionTag, void, const BSFixedString&, float>("AdvanceSkill", "Game", FUN_1413c00e0, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, void>("ClearTempEffects", "Game", DAT_1413c5770, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, void>("ClearPrison", "Game", DAT_1413c5790, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction1<StaticFunctionTag, void, bool>("EnablePipboyHDRMask", "Game", DAT_1413c57b0, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction1<StaticFunctionTag, void, const BSFixedString&>("Error", "Game", FUN_1413c02f0, machine));
    machine->BindNativeMethod(Make(AllocA(0x58), FUN_1413c93e0, "FadeOutGame", "Game", DAT_1413c03a0, machine));
    machine->BindNativeMethod(Make(AllocA(0x58), FUN_1413bc650, "FastTravel", "Game", FUN_1413c03e0, machine));
    machine->BindNativeMethod(Make(AllocA(0x58), FUN_1413c9000, "FindClosestReferenceOfType", "Game", FUN_1413c0490, machine));
    machine->BindNativeMethod(Make(AllocA(0x58), FUN_1413c8e60, "FindClosestReferenceOfAnyTypeInList", "Game", FUN_1413c05f0, machine));
    machine->BindNativeMethod(Make(AllocA(0x58), FUN_1413c9000, "FindRandomReferenceOfType", "Game", FUN_1413c0850, machine));
    machine->BindNativeMethod(Make(AllocA(0x58), FUN_1413c8e60, "FindRandomReferenceOfAnyTypeInList", "Game", FUN_1413c09b0, machine));
    machine->BindNativeMethod(Make(AllocA(0x58), FUN_1413c8d00, "FindClosestActor", "Game", FUN_1413c0c10, machine));
    machine->BindNativeMethod(Make(AllocA(0x58), FUN_1413c8d00, "FindRandomActor", "Game", FUN_1413c0ca0, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction3<StaticFunctionTag, void, bool, bool, bool>("ForceDisableSSRGodraysDirLight", "Game", DAT_1413c57c0, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, void>("ForceThirdPerson", "Game", DAT_1413c57f0, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, void>("ForceFirstPerson", "Game", DAT_1413c5810, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction1<StaticFunctionTag, void, bool>("ShowFirstPersonGeometry", "Game", FUN_1413c0dc0, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, void>("ShowAllMapMarkers", "Game", FUN_1413c0e80, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, int32_t>("GetDifficulty", "Game", DAT_1413c5830, machine));
    machine->BindNativeMethod(Make(AllocA(0x58), FUN_1413c7d30, "GetForm", "Game", DAT_1413c5850, machine));
    machine->SetCallableFromTasklets("Game", "GetForm", true);
    machine->BindNativeMethod(Make(AllocA(0x58), FUN_1413c8260, "GetFormFromFile", "Game", FUN_1413c10a0, machine));
    machine->SetCallableFromTasklets("Game", "GetFormFromFile", true);
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction1<StaticFunctionTag, float, const BSFixedString&>("GetGameSettingFloat", "Game", FUN_1413c1110, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction1<StaticFunctionTag, int32_t, const BSFixedString&>("GetGameSettingInt", "Game", FUN_1413c1170, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction1<StaticFunctionTag, BSFixedString, const BSFixedString&>("GetGameSettingString", "Game", FUN_1413c11d0, machine));
    {
        ObjectType* playerType;
        NativeFunction0<StaticFunctionTag, Actor*>* player;
        void* memory = AllocA(0x58);
        if (memory) {
            player = new (memory) NativeFunction0<StaticFunctionTag, Actor*>("GetPlayer", "Game", DAT_1413c1250, NoReturnType());
            AllocationContext typeContext;
            typeContext.Enter(0x12);
            playerType = 0;
            ScriptType playerResult = machine->GetObjectType(0x41, playerType) ? FUN_1426fcb40(playerType, false) : ScriptType(ScriptType::kObject);
            ReleaseObjectType(playerType);
            player->returnType = playerResult;
            typeContext.Leave();
        } else {
            player = 0;
        }
        machine->BindNativeMethod(player);
    }
    machine->SetCallableFromTasklets("Game", "GetPlayer", true);
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, ArrayWrapper<Actor*>>("GetPlayerFollowers", "Game", FUN_1413c1260, machine));
    machine->BindNativeMethod(Make(AllocA(0x58), FUN_1413c7880, "GetPlayerGrabbedRef", "Game", FUN_1413c14e0, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, float>("GetPlayerRadioFrequency", "Game", DAT_1413c5860, machine));
    machine->BindNativeMethod(Make(AllocA(0x58), FUN_1413c77a0, "GetPlayersLastRiddenHorse", "Game", FUN_1413c1550, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, float>("GetRealHoursPassed", "Game", FUN_1413c15c0, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction1<StaticFunctionTag, uint32_t, uint32_t>("GetXPForLevel", "Game", FUN_1413c1640, machine));
    machine->SetCallableFromTasklets("Game", "GetXPForLevel", true);
    machine->BindNativeMethod(Make(AllocA(0x58), FUN_1413c86b0, "IncrementSkill", "Game", FUN_1413c1670, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction2<StaticFunctionTag, void, const BSFixedString&, int32_t>("IncrementStat", "Game", FUN_1413c1750, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, void>("InitializeMarkerDistances", "Game", DAT_1413c5870, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, bool>("IsActivateControlsEnabled", "Game", DAT_1413c1900, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, bool>("IsCamSwitchControlsEnabled", "Game", DAT_1413c1940, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, bool>("IsFastTravelControlsEnabled", "Game", DAT_1413c1960, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, bool>("IsFastTravelEnabled", "Game", FUN_1413c1980, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, bool>("IsFavoritesControlsEnabled", "Game", DAT_1413c1a00, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, bool>("IsFightingControlsEnabled", "Game", DAT_1413c1a20, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, bool>("IsJournalControlsEnabled", "Game", DAT_1413c1a40, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, bool>("IsJumpingControlsEnabled", "Game", DAT_1413c1a60, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, bool>("IsLookingControlsEnabled", "Game", DAT_1413c1a80, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, bool>("IsMenuControlsEnabled", "Game", DAT_1413c1aa0, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, bool>("IsMovementControlsEnabled", "Game", FUN_1413c1ac0, machine));
    machine->BindNativeMethod(Make(AllocA(0x58), FUN_1413c81c0, "IsPlayerInRadioRange", "Game", DAT_1413c5880, machine));
    machine->BindNativeMethod(Make(AllocA(0x58), FUN_1413c81c0, "IsPlayerListening", "Game", DAT_1413c5890, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, bool>("IsPlayerRadioOn", "Game", DAT_1413c58a0, machine));
    machine->BindNativeMethod(Make(AllocA(0x58), FUN_1413bc8f0, "IsPluginInstalled", "Game", FUN_1413c1b10, machine));
    machine->SetCallableFromTasklets("Game", "IsPluginInstalled", true);
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, bool>("IsSneakingControlsEnabled", "Game", DAT_1413c1b50, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, bool>("IsVATSControlsEnabled", "Game", DAT_1413c1920, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, bool>("IsVATSPlaybackActive", "Game", DAT_1413c58b0, machine));
    machine->BindNativeMethod(Make(AllocA(0x58), FUN_1413c7f80, "PassTime", "Game", DAT_1413c1b70, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeLatentFunction6<StaticFunctionTag, void, const BSFixedString&, bool, bool, bool, bool, bool>("PlayBink", "Game", FUN_1413c1b90, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, void>("PrecacheCharGen", "Game", DAT_1413c58d0, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, void>("PrecacheCharGenClear", "Game", DAT_1413c58e0, machine));
    machine->BindNativeMethod(Make(AllocA(0x58), FUN_1413c7b50, "QueryStat", "Game", FUN_1413c1c80, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, void>("QuitToMainMenu", "Game", FUN_1413c1d50, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, void>("RequestAutosave", "Game", DAT_1413c1dc0, machine));
    machine->BindNativeMethod(Make(AllocA(0x58), FUN_1413afd30, "RequestModel", "Game", FUN_1413c1de0, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, void>("RequestSave", "Game", DAT_1413c1e80, machine));
    machine->BindNativeMethod(Make(AllocA(0x58), FUN_1413c8600, "RewardPlayerXP", "Game", DAT_1413c1ea0, machine));
    machine->BindNativeMethod(new (AllocA(0x58)) NativeFunction0<StaticFunctionTag, void>("ServeTime", "Game", DAT_1413c58f0, machine));
    machine->BindNativeMethod(Make(AllocA(0x58), FUN_1413c80c0, "SetCameraTarget", "Game", DAT_1413c5910, machine));
    machine->BindNativeMethod(Make(AllocA(0x58), FUN_1413c7f80, "SetCharGenHUDMode", "Game", DAT_1413c5930, machine));
    machine->BindNativeMethod(Make(AllocA(0x58), FUN_1413c8c30, "SetInChargen", "Game", DAT_1413c5940, machine));
    machine->BindNativeMethod(Make(AllocA(0x58), FUN_1413c84e0, "ShowPerkVaultBoyOnHUD", "Game", DAT_1413c5980, machine));
    machine->SetCallableFromTasklets("Game", "ShowPerkVaultBoyOnHUD", true);
    machine->BindNativeMethod(Make(AllocA(0x58), FUN_1413bc850, "SetInsideMemoryHUDMode", "Game", DAT_1413c59a0, machine));
    machine->BindNativeMethod(Make(AllocA(0x58), FUN_1413bc850, "SetPlayerAIDriven", "Game", DAT_1413c59b0, machine));
    machine->BindNativeMethod(Make(AllocM(0x58), FUN_1413bc850, "SetPlayerOnElevator", "Game", DAT_1413c59d0, machine));
    machine->BindNativeMethod(Make(AllocM(0x58), FUN_1413c8020, "SetPlayerRadioFrequency", "Game", DAT_1413c59f0, machine));
    machine->BindNativeMethod(Make(AllocM(0x58), FUN_1413bc850, "SetPlayerReportCrime", "Game", DAT_1413c5a00, machine));
    machine->BindNativeMethod(Make(AllocM(0x58), FUN_1413c8020, "SetSittingRotation", "Game", DAT_1413c1ff0, machine));
    machine->BindNativeMethod(Make(AllocM(0x58), FUN_1413c8ae0, "ShakeCamera", "Game", FUN_1413c1ed0, machine));
    machine->BindNativeMethod(Make(AllocM(0x58), FUN_1413c8a10, "ShakeController", "Game", FUN_1413c1f80, machine));
    machine->BindNativeMethod(new (AllocM(0x58)) NativeFunction0<StaticFunctionTag, void>("ShowFatigueWarningOnHUD", "Game", DAT_1413c5a20, machine));
    machine->BindNativeMethod(new (AllocH(0x58)) NativeFunction0<StaticFunctionTag, void>("ShowTitleSequenceMenu", "Game", DAT_1413c5a30, machine));
    machine->BindNativeMethod(Make(AllocH(0x58), FUN_1413afc30, "HideTitleSequenceMenu", "Game", DAT_1413c5a40, machine));
    machine->BindNativeMethod(Make(AllocH(0x58), FUN_1413afd30, "StartTitleSequence", "Game", DAT_1413c5a50, machine));
    machine->BindNativeMethod(Make(AllocH(0x58), FUN_1413afd30, "ShowPipboyBootSequence", "Game", DAT_1413c5a60, machine));
    machine->BindNativeMethod(Make(AllocH(0x58), FUN_1413afc30, "ShowPipboyPlugin", "Game", DAT_1413c5a70, machine));
    machine->BindNativeMethod(Make(AllocH(0x58), FUN_1413c91a0, "ShowRaceMenu", "Game", DAT_1413c5a80, machine));
    machine->BindNativeMethod(Make(AllocH(0x58), FUN_1413afc30, "ShowSPECIALMenu", "Game", DAT_1413c5ab0, machine));
    machine->BindNativeMethod(Make(AllocH(0x58), FUN_1413c80c0, "ShowTrainingMenu", "Game", DAT_1413c5ac0, machine));
    machine->BindNativeMethod(Make(AllocH(0x58), FUN_1413c7f80, "TriggerScreenBlood", "Game", DAT_1413c5ad0, machine));
    machine->BindNativeMethod(Make(AllocH(0x58), FUN_1413c87d0, "PlayEventCamera", "Game", FUN_1413c2010, machine));
    machine->BindNativeMethod(Make(AllocH(0x58), FUN_1413bc650, "StartDialogueCameraOrCenterOnTarget", "Game", DAT_1413c5af0, machine));
    machine->BindNativeMethod(Make(AllocH(0x58), FUN_1413c8960, "StopDialogueCamera", "Game", DAT_1413c5b10, machine));
    machine->BindNativeMethod(Make(AllocH(0x58), FUN_1413bc850, "TurnPlayerRadioOn", "Game", DAT_1413c5b30, machine));
    machine->BindNativeMethod(Make(AllocH(0x58), FUN_1413c7ad0, "UsingGamepad", "Game", DAT_1413c5b50, machine));
    machine->BindNativeMethod(Make(AllocH(0x58), FUN_1413afd30, "Warning", "Game", FUN_1413c2130, machine));
    machine->BindNativeMethod(Make(AllocH(0x58), FUN_1413c7960, "GetAggressionAV", "Game", FUN_1413c2160, machine));
    machine->SetCallableFromTasklets("Game", "GetAggressionAV", true);
    machine->BindNativeMethod(Make(AllocH(0x58), FUN_1413c7960, "GetConfidenceAV", "Game", FUN_1413c2180, machine));
    machine->SetCallableFromTasklets("Game", "GetConfidenceAV", true);
    machine->BindNativeMethod(Make(AllocH(0x58), FUN_1413c7960, "GetSuspiciousAV", "Game", FUN_1413c21a0, machine));
    machine->SetCallableFromTasklets("Game", "GetSuspiciousAV", true);
    machine->BindNativeMethod(Make(AllocH(0x58), FUN_1413c7960, "GetHealthAV", "Game", FUN_1413c21c0, machine));
    machine->SetCallableFromTasklets("Game", "GetHealthAV", true);
    machine->BindNativeMethod(Make(AllocH(0x58), FUN_1413c7960, "GetStrengthAV", "Game", FUN_1413c21e0, machine));
    machine->SetCallableFromTasklets("Game", "GetStrengthAV", true);
    machine->BindNativeMethod(Make(AllocH(0x58), FUN_1413c7960, "GetPerceptionAV", "Game", FUN_1413c2200, machine));
    machine->SetCallableFromTasklets("Game", "GetPerceptionAV", true);
    machine->BindNativeMethod(Make(AllocH(0x58), FUN_1413c7960, "GetEnduranceAV", "Game", FUN_1413c2220, machine));
    machine->SetCallableFromTasklets("Game", "GetEnduranceAV", true);
    machine->BindNativeMethod(Make(AllocH(0x58), FUN_1413c7960, "GetCharismaAV", "Game", FUN_1413c2240, machine));
    machine->SetCallableFromTasklets("Game", "GetCharismaAV", true);
    machine->BindNativeMethod(Make(AllocH(0x58), FUN_1413c7960, "GetIntelligenceAV", "Game", FUN_1413c2260, machine));
    machine->SetCallableFromTasklets("Game", "GetIntelligenceAV", true);
    machine->BindNativeMethod(Make(AllocH(0x58), FUN_1413c7960, "GetAgilityAV", "Game", FUN_1413c2280, machine));
    machine->SetCallableFromTasklets("Game", "GetAgilityAV", true);
    machine->BindNativeMethod(Make(AllocH(0x58), FUN_1413c7960, "GetLuckAV", "Game", FUN_1413c22a0, machine));
    machine->SetCallableFromTasklets("Game", "GetLuckAV", true);
    context.Leave();
}
