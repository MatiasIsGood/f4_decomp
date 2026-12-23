// src/f4staging/f4blk_1413e0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1413eb5f0
namespace f4m_1413eb5f0 {
class TESFaction { public: bool IsFactionInCrimeGroup(TESFaction*) const; };

bool FUN_1413eb5f0(void*, void*, const TESFaction* self, TESFaction* other)
{
    return self->IsFactionInCrimeGroup(other);
}
}   // namespace f4m_1413eb5f0

// @f4 0x1413eb610
namespace f4m_1413eb610 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void FUN_1405a5510(void*, void*, void*);

void FUN_1413eb610(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_1405a5510(apArg3, apArg2, apArg3);
}
}   // namespace f4m_1413eb610

// @f4 0x1413eb620
namespace f4m_1413eb620 {
struct Record_1413eb620
{
    unsigned char unknown[0x58];
    unsigned value;
};

unsigned char FUN_1413eb620(void*, void*, const Record_1413eb620* self)
{
    return (self->value & 0x4u) != 0;
}
}   // namespace f4m_1413eb620

// @f4 0x1413eb630
namespace f4m_1413eb630 {
class TESFaction { public: void SetPCAnEnemy(bool, bool); };

void FUN_1413eb630(void*, void*, TESFaction* faction, bool enabled)
{
    faction->SetPCAnEnemy(enabled, true);
}
}   // namespace f4m_1413eb630

// @f4 0x1413eb650
namespace f4m_1413eb650 {
void FUN_1405a61c0(void*, unsigned, bool);

void FUN_1413eb650(void*, void*, void* faction, bool enabled)
{
    FUN_1405a61c0(faction, 4, enabled);
}
}   // namespace f4m_1413eb650

// @f4 0x1413eb680
namespace f4m_1413eb680 {
struct Entry;

struct EntryDB {
    char pad[0x200];
    char EStreamer[1];
};

extern EntryDB* DAT_1438ccfd8;

void FUN_140006840(void* streamer, Entry* entry, unsigned int id);

// <lambda_9ab90ed0b7bc99b7fe48bcb1807068f4>::operator() // src: PDB 1.10.155
bool FUN_1413eb680(const unsigned int* aHandle, Entry** a2) {
    Entry* entry = *a2;
    if (entry != nullptr) {
        FUN_140006840(&DAT_1438ccfd8->EStreamer, entry, *aHandle);
    }
    return false;
}
}   // namespace f4m_1413eb680

// @f4 0x1413eb700
namespace f4m_1413eb700 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413eb700(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413eb700

// @f4 0x1413eb7b0
namespace f4m_1413eb7b0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1413eb7b0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1413eb7b0

// @f4 0x1413eb7d0
namespace f4m_1413eb7d0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_1413eb7d0(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1413eb7d0

// @f4 0x1413eb820
namespace f4m_1413eb820 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413eb820(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1413eb820

// @f4 0x1413eb870
namespace f4m_1413eb870 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413eb870(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1413eb870

// @f4 0x1413eb8f0
namespace f4m_1413eb8f0 {
struct EntryFilter1413eb8f0 { const uint8_t* acceptedType; void** receiver; };
void FUN_140011500(void* receiver, const void* const* entry);

int FUN_1413eb8f0(const EntryFilter1413eb8f0* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        FUN_140011500(*self->receiver, entry);
    }
    return 1;
}
}   // namespace f4m_1413eb8f0

// @f4 0x1413eb930
namespace f4m_1413eb930 {
void FUN_1400115b0(void* apArg1);

int FUN_1413eb930(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1413eb930

// @f4 0x1413eb970
namespace f4m_1413eb970 {
struct Form_1413eb970
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_1413eb970
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_1413eb970** form);

struct Functor_1413eb970
{
    const uint8_t* formType;
    Collector_1413eb970** collector;

    uint32_t operator()(Form_1413eb970** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_1413eb970(Functor_1413eb970* self, Form_1413eb970** form)
{
    return (*self)(form);
}
}   // namespace f4m_1413eb970

// @f4 0x1413eb9c0
namespace f4m_1413eb9c0 {
// GameScript::ConcreteDelayFunctorFactory<SendPlayerToJailFunctor, 18>
struct SendPlayerToJailFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da3dd8[];  // ConcreteDelayFunctorFactory<SendPlayerToJailFunctor, 18> vftable

void FUN_1412d4920(uint32_t functorType, SendPlayerToJailFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<SendPlayerToJailFunctor,18> (constructor: vtable store, then registers the factory)
SendPlayerToJailFunctorFactory* SendPlayerToJailFunctorFactory_Construct(SendPlayerToJailFunctorFactory* factory)
{
    factory->vtable = DAT_142da3dd8;
    FUN_1412d4920(0x12, factory);
    return factory;
}
}   // namespace f4m_1413eb9c0

// @f4 0x1413eb9f0
namespace f4m_1413eb9f0 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142da3f88[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = DAT_146a8c9c0; DAT_146a8c9c0 = auiContext; }
	~ContextScope() { DAT_146a8c9c0 = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* FUN_1413eb9f0(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142da3f88;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(3);
	}
	return apThis;
}
}   // namespace f4m_1413eb9f0

// @f4 0x1413eba70
namespace f4m_1413eba70 {
class TESFaction;
struct NativeFactionFunction;
typedef void (*FactionCallback)(TESFaction*);

extern void* DAT_142da43e8;
extern __declspec(thread) int32_t DAT_146a8c9c0;

NativeFactionFunction* FUN_14270da50(NativeFactionFunction* function, const char* name,
                                   const char* scriptClass, bool isStatic, uint32_t parameterCount);

struct ScriptType
{
    enum PrimitiveKind { kNone = 0 };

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

    explicit ScriptType(PrimitiveKind kind)
        : encoding(0)
    {
        primitive.kind = kind;
    }
};

struct AllocationContextScope
{
    int32_t previous;

    void Enter() { previous = DAT_146a8c9c0; }
    void Leave() { DAT_146a8c9c0 = previous; }
};

struct NativeFactionFunction
{
    void** dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    ScriptType returnType;
    void* parameters;
    uint32_t parameterCount;
    uint32_t parameterCapacity;
    uint32_t flags;
    uint32_t callFlags;
    const char* documentation;
    FactionCallback callback;

    NativeFactionFunction* FUN_1413eba70(const char* name, const char* scriptClass, FactionCallback invoke);
};

NativeFactionFunction* NativeFactionFunction::FUN_1413eba70(const char* name, const char* scriptClass,
                                                           FactionCallback invoke)
{
    FUN_14270da50(this, name, scriptClass, false, 0);
    callback = invoke;
    dispatch = &DAT_142da43e8;

    AllocationContextScope scope;
    scope.Enter();
    returnType = ScriptType(ScriptType::kNone);
    scope.Leave();
    return this;
}
}   // namespace f4m_1413eba70

// @f4 0x1413ebaf0
namespace f4m_1413ebaf0 {
extern char DAT_142da3ec8;
extern __declspec(thread) int DAT_146a8c9c0;
void FUN_14270da50(void* object, void* first, void* second, int third, int fourth);

struct TypeCode {
    struct Fields {
        uint32_t type;
        uint32_t field_04;
    };
    TypeCode() { raw = 0; }
    union {
        uint64_t raw;
        Fields fields;
    };
};

struct ScopedTag {
    int previous;
    ScopedTag(int tag) {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = tag;
    }
    ~ScopedTag() { DAT_146a8c9c0 = previous; }
};

struct Function {
    void* vtable;
    char field_08[0x20];
    TypeCode returnType;
    char field_30[0x20];
    void* callback;
};

// Constructs a function object: base setup, vtable, callback and return type.
Function* FUN_1413ebaf0(Function* object, void* first, void* second, void* callback) {
    FUN_14270da50(object, first, second, 0, 0);
    object->callback = callback;
    object->vtable = &DAT_142da3ec8;
    TypeCode code;
    code.fields.type = 5;
    ScopedTag scope(5);
    object->returnType = code;
    return object;
}
}   // namespace f4m_1413ebaf0

// @f4 0x1413ebc70
namespace f4m_1413ebc70 {
class TESFaction;
typedef void (*FactionCallback)(TESFaction*, uint32_t);

extern void* DAT_142da4708;
extern __declspec(thread) int32_t DAT_146a8c9c0;

struct NativeFactionFunction;
void FUN_14270da50(NativeFactionFunction* function, const char* name,
                    const char* scriptClass, bool isStatic, uint32_t parameterCount);

struct ScriptType
{
    enum Kind { kNone = 0, kInteger = 3 };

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

    ScriptType& operator=(const ScriptType& other)
    {
        encoding = other.encoding;
        return *this;
    }

    explicit ScriptType(Kind kind) : encoding(0)
    {
        primitive.kind = kind;
    }
};

struct ScriptParameter
{
    const char* name;
    ScriptType type;
};

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

struct NativeFactionFunction
{
    void** dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    ScriptType returnType;
    ScriptParameter* parameters;
    uint32_t parameterCount;
    uint32_t parameterCapacity;
    uint32_t flags;
    uint32_t callFlags;
    const char* documentation;
    FactionCallback callback;

    NativeFactionFunction* FUN_1413ebc70(const char* name, const char* scriptClass, FactionCallback function);
};

NativeFactionFunction* NativeFactionFunction::FUN_1413ebc70(const char* name, const char* scriptClass,
                                                            FactionCallback function)
{
    FUN_14270da50(this, name, scriptClass, false, 1);
    callback = function;
    dispatch = &DAT_142da4708;

    AllocationContextScope scope;
    scope.Enter(0x12);
    returnType = ScriptType(ScriptType::kNone);
    parameters[0].type = ScriptType(ScriptType::kInteger);
    scope.Leave();
    return this;
}
}   // namespace f4m_1413ebc70

// @f4 0x1413ebd10
namespace f4m_1413ebd10 {
extern char DAT_142da47e8;
extern __declspec(thread) int DAT_146a8c9c0;

// An eight byte type descriptor: the type code and a reserved word.
union TypeDesc {
    uint64_t raw;

    struct {
        uint32_t type;
        uint32_t reserved;
    } value;

    explicit TypeDesc(uint32_t code) {
        raw = 0;
        value.type = code;
    }

    ~TypeDesc() { raw = 0; }
    TypeDesc& operator=(const TypeDesc& other) { raw = other.raw; return *this; }
};

struct SlotOwner {
    uint64_t field_00;
    TypeDesc type;
};

struct ScopeObject {
    void* vtable;
    uint8_t field_08[0x20];
    TypeDesc field_28;
    SlotOwner* field_30;
    uint8_t field_38[0x18];
    void* field_50;
};

struct AllocationTagScope {
    int previous;
    explicit AllocationTagScope(int tag) {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = tag;
    }
    ~AllocationTagScope() { DAT_146a8c9c0 = previous; }
};

void FUN_14270da50(ScopeObject* object, void* first, void* second, void* third, int flag);

// Constructs the object, then fills two type descriptors under a tag scope.
ScopeObject* FUN_1413ebd10(ScopeObject* object, void* first, void* second, void* extra)
{
    FUN_14270da50(object, first, second, 0, 1);
    object->vtable = &DAT_142da47e8;
    object->field_50 = extra;
    AllocationTagScope scope(0x12);
    object->field_28 = TypeDesc(0);
    SlotOwner* owner = object->field_30;
    owner->type = TypeDesc(5);
    return object;
}
}   // namespace f4m_1413ebd10

// @f4 0x1413ebeb0
namespace f4m_1413ebeb0 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142da4248[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = DAT_146a8c9c0; DAT_146a8c9c0 = auiContext; }
	~ContextScope() { DAT_146a8c9c0 = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* FUN_1413ebeb0(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 2);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142da4248;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(3);
		kArray[1].kType = TypeInfo(5);
	}
	return apThis;
}
}   // namespace f4m_1413ebeb0

// @f4 0x1413ebf60
namespace f4m_1413ebf60 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142da4308[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = DAT_146a8c9c0; DAT_146a8c9c0 = auiContext; }
	~ContextScope() { DAT_146a8c9c0 = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* FUN_1413ebf60(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 2);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142da4308;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(5);
		kArray[1].kType = TypeInfo(5);
	}
	return apThis;
}
}   // namespace f4m_1413ebf60
