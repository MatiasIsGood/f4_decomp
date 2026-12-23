// src/f4staging/f4blk_1413a0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <utility>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include <new>

// @f4 0x1413a5060
namespace f4m_1413a5060 {
struct Record_1413a5060 { unsigned char unknown[0xb0]; int count; };

bool FUN_1413a5060(void*, void*, const Record_1413a5060* self)
{
    return self->count > 0;
}
}   // namespace f4m_1413a5060

// @f4 0x1413a5090
namespace f4m_1413a5090 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void FUN_140006840(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_1413a5090(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1413a5090

// @f4 0x1413a5110
namespace f4m_1413a5110 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413a5110(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413a5110

// @f4 0x1413a51a0
namespace f4m_1413a51a0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1413a51a0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1413a51a0

// @f4 0x1413a51c0
namespace f4m_1413a51c0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_1413a51c0(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1413a51c0

// @f4 0x1413a51f0
namespace f4m_1413a51f0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1413a51f0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1413a51f0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1413a51f0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry1413a51f0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1413a51f0(void* context, Entry1413a51f0** item)
{
    EntryManager1413a51f0* manager = DAT_1458cd0a0;
    Entry1413a51f0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1413a51f0

// @f4 0x1413a5240
namespace f4m_1413a5240 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413a5240(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1413a5240

// @f4 0x1413a52a0
namespace f4m_1413a52a0 {
struct AlchemyItem;
struct NativeAlchemyPredicate;

typedef bool (*AlchemyPredicate)(AlchemyItem*);

extern void* DAT_142d98a38;
extern __declspec(thread) int32_t DAT_146a8c9c0;

NativeAlchemyPredicate* FUN_14270da50(NativeAlchemyPredicate* function, const char* name,
                                   const char* scriptClass, bool isStatic, uint32_t parameterCount);

struct ScriptType
{
    enum PrimitiveKind { kBoolean = 5 };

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

struct NativeAlchemyPredicate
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
    AlchemyPredicate predicate;

    NativeAlchemyPredicate* FUN_1413a52a0(const char* name, const char* scriptClass, AlchemyPredicate callback);
};

NativeAlchemyPredicate* NativeAlchemyPredicate::FUN_1413a52a0(const char* name, const char* scriptClass,
                                                          AlchemyPredicate callback)
{
    FUN_14270da50(this, name, scriptClass, false, 0);
    predicate = callback;
    dispatch = &DAT_142d98a38;

    AllocationContextScope scope;
    scope.Enter();
    returnType = ScriptType(ScriptType::kBoolean);
    scope.Leave();
    return this;
}
}   // namespace f4m_1413a52a0

// @f4 0x1413a5330
namespace f4m_1413a5330 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413a5330(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1413a5330

// @f4 0x1413a5390
namespace f4m_1413a5390 {
// src: RTTI
class Actor;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void FUN_1426f0960(Variable* variable);

// The script virtual machine's interface as the native stubs see it; only passed on here.
struct IVirtualMachine_14139e0e0;

// The script variable as the unit's object lookup takes it; only passed on by reference here.
struct Variable_14139e0e0;

namespace BSScript
{
	namespace Internal
	{
		class VirtualMachine;
	}
}

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_1413a5390
{
	TypeInfo_1413a5390() {}
	explicit TypeInfo_1413a5390(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t FUN_1404de1a0() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1413a5390
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_1413a5390(int abValue)
	{
		uiValue = 0;
		VarType = TypeInfo_1413a5390(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_1413a5390() { FUN_1426f0960(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (VarType.FUN_1404de1a0() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1413a5390& operator=(Variable_1413a5390&& arOther)
	{
		std::swap(arOther.VarType, VarType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	// src: PC_PDB_2019 BSScript::Variable
	TypeInfo_1413a5390 VarType;  // 00
	// src: PC_PDB_2019 BSScript::Variable
	uint64_t uiValue;            // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* FUN_1413a5450(const Variable_14139e0e0& arVariable, IVirtualMachine_14139e0e0& arVM);

// The native call stub for a no-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it and stores the boolean result in arRetValue.
// Returns false when the object cannot be resolved.
bool FUN_1413a5390(Variable_14139e0e0& arSelf, bool (*apStub)(IVirtualMachine_14139e0e0*, unsigned int, Actor*),
	BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable_1413a5390& arRetValue)
{
	Actor* pSelf = FUN_1413a5450(arSelf, *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1413a5390 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM), auiStackID, pSelf));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_1413a5390

// @f4 0x1413a5450
namespace f4m_1413a5450 {
struct ScriptObjectRef_1413a5450 {
    void* obj;
};

struct HandlePolicy_1413a5450 {
    virtual void Slot0();
    virtual bool IsHandleObjectAvailable(uint32_t typeId, uint64_t handle);
    virtual void Slot2();
    virtual bool HandleIsType(uint64_t handle);
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void* GetObjectForHandle(uint32_t typeId, uint64_t handle);
};

extern HandlePolicy_1413a5450* DAT_14671e578;
extern uint32_t FUN_1404de1a0(const void* var);
extern ScriptObjectRef_1413a5450* FUN_1426ef0f0(const void* var);
extern uint64_t FUN_1426ec110(void* obj);

static inline bool IsObjectType_1413a5450(const void* var) {
    return FUN_1404de1a0(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x30)
void* UnpackScriptForm_1413a5450(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_1413a5450(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0x30u, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0x30u, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_1413a5450

// @f4 0x1413a5510
namespace f4m_1413a5510 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413a5510(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413a5510

// @f4 0x1413a5520
namespace f4m_1413a5520 {
// src: reasoned - non-null pointer at 0x0
bool FUN_1413a5520(void* self)
{
    return (*(void**)((char*)self + 0x0)) != nullptr;
}
}   // namespace f4m_1413a5520

// @f4 0x1413a5530
namespace f4m_1413a5530 {
struct VMValue;
struct VMStack;
struct VirtualMachine;

// One call frame on a script stack.
struct StackFrame
{
    VMStack* stack;
};

typedef bool (*AlchemyItemCallback)();

uint32_t FUN_142704000(VMStack* stack, StackFrame* frame);
bool FUN_1413a5390(VMValue* result, AlchemyItemCallback callback, VirtualMachine* vm, uint32_t stackID, void* baseValue);

// Papyrus native function binding on an AlchemyItem taking no arguments and returning a bool.
struct AlchemyItemNativeFunction
{
    uint8_t pad00[0x50];
    AlchemyItemCallback callback;  // 0x50

    bool FUN_1413a5530(VMValue* result, VirtualMachine* vm, uint32_t stackID, void* baseValue, StackFrame* frame);
};

// Sets up the frame's arguments (there are none) and invokes the bound callback.
bool AlchemyItemNativeFunction::FUN_1413a5530(VMValue* result, VirtualMachine* vm, uint32_t stackID, void* baseValue,
                                              StackFrame* frame)
{
    FUN_142704000(frame->stack, frame);
    return FUN_1413a5390(result, callback, vm, stackID, baseValue);
}
}   // namespace f4m_1413a5530

// @f4 0x1413a5590
namespace f4m_1413a5590 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _1413a5590_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413a5590_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413a5590(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0x30, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413a5590

// @f4 0x1413a5600
namespace f4m_1413a5600 {
// Receives named entries by id.  src: reasoned name
struct Sink {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Report(uint32_t id, const char* name) = 0;  // vtable +0x38
};

struct Holder {
    Sink* sink;
};

// Reports entry 6 as "Action".  src: STRING "Action"
void FUN_1413a5600(Holder* holder)
{
    holder->sink->Report(6, "Action");
}
}   // namespace f4m_1413a5600

// @f4 0x1413a5620
namespace f4m_1413a5620 {
// Receives named entries by id.  src: reasoned name
struct Sink {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Report(uint32_t id, const char* name) = 0;  // vtable +0x38
};

struct Holder {
    Sink* sink;
};

// Reports entry 127 as "AssociationType".  src: STRING "AssociationType"
void FUN_1413a5620(Holder* holder)
{
    holder->sink->Report(127, "AssociationType");
}
}   // namespace f4m_1413a5620

// @f4 0x1413a5640
namespace f4m_1413a5640 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_1413a5640(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1413a5640

// @f4 0x1413a5670
namespace f4m_1413a5670 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_1413a5670(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1413a5670

// @f4 0x1413a56a0
namespace f4m_1413a56a0 {
// BSScript::Internal::CachedErrorMessageImpl<const char*> as it lies in memory: its constructor, the base's
// constructor and destructor and the cached string's routines are out of line, so they are called by address.
struct CachedErrorMessage
{
	void* m_vtable;
	const char* m_message;
	void* m_converted;
};

struct ProfileTarget
{
	virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
	virtual void v04(); virtual void v05(); virtual void v06();
	virtual void* Query(unsigned int a_kind, void* a_name);
};

struct ProfileSource_1413a56a0
{
	virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
	virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
	virtual void v08(); virtual void v09(); virtual void v0A(); virtual void v0B();
	virtual void v0C(); virtual void v0D(); virtual void v0E(); virtual void v0F();
	virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
	virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
	virtual void v18(); virtual void v19(); virtual void v1A(); virtual void v1B();
	virtual void v1C(); virtual void v1D(); virtual void v1E(); virtual void v1F();
	virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
	virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
	virtual void v28(); virtual void v29(); virtual void v2A(); virtual void v2B();
	virtual void v2C(); virtual void v2D(); virtual void v2E(); virtual void v2F();
	virtual void v30(); virtual void v31(); virtual void v32();
	virtual ProfileTarget* GetTarget();
	virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
	virtual void v38(); virtual void v39(); virtual void v3A(); virtual void v3B();
	virtual void TraceError(const CachedErrorMessage& a_message, unsigned int a_stack, int a_severity);

	void FUN_1413a56a0(unsigned int a_stack, void* a_name);
};

extern void* DAT_1458d3308;
void* FUN_141374820(void* a_profiler);
void FUN_141343300(void* a_entry, void* a_target);
void FUN_14270a120(CachedErrorMessage* a_message);
void FUN_14270a140(CachedErrorMessage* a_message);
void FUN_141b41ca0(void** a_string);
void FUN_141b41e60(void** a_string);
extern void* DAT_142d8dce0[];

void ProfileSource_1413a56a0::FUN_1413a56a0(unsigned int a_stack, void* a_name)
{
	void* entry = FUN_141374820(DAT_1458d3308);
	if (entry) {
		FUN_141343300(entry, GetTarget()->Query(0xA0, a_name));
	} else {
		CachedErrorMessage message;
		FUN_14270a120(&message);
		message.m_vtable = DAT_142d8dce0;
		message.m_message = "Script profiling is disabled - profiling request ignored";
		FUN_141b41ca0(&message.m_converted);
		TraceError(message, a_stack, 1);
		FUN_141b41e60(&message.m_converted);
		FUN_14270a140(&message);
	}
}
}   // namespace f4m_1413a56a0

// @f4 0x1413a5770
namespace f4m_1413a5770 {
// BSScript::Internal::CachedErrorMessageImpl<const char*> as it lies in memory: its constructor, the base's
// constructor and destructor and the cached string's routines are out of line, so they are called by address.
struct CachedErrorMessage
{
	void* m_vtable;
	const char* m_message;
	void* m_converted;
};

struct ProfileTarget
{
	virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
	virtual void v04(); virtual void v05(); virtual void v06();
	virtual void* Query(unsigned int a_kind, void* a_name);
};

struct ProfileSource_1413a5770
{
	virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
	virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
	virtual void v08(); virtual void v09(); virtual void v0A(); virtual void v0B();
	virtual void v0C(); virtual void v0D(); virtual void v0E(); virtual void v0F();
	virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
	virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
	virtual void v18(); virtual void v19(); virtual void v1A(); virtual void v1B();
	virtual void v1C(); virtual void v1D(); virtual void v1E(); virtual void v1F();
	virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
	virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
	virtual void v28(); virtual void v29(); virtual void v2A(); virtual void v2B();
	virtual void v2C(); virtual void v2D(); virtual void v2E(); virtual void v2F();
	virtual void v30(); virtual void v31(); virtual void v32();
	virtual ProfileTarget* GetTarget();
	virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
	virtual void v38(); virtual void v39(); virtual void v3A(); virtual void v3B();
	virtual void TraceError(const CachedErrorMessage& a_message, unsigned int a_stack, int a_severity);

	void FUN_1413a5770(unsigned int a_stack, void* a_name);
};

extern void* DAT_1458d3308;
void* FUN_141374820(void* a_profiler);
void FUN_141343680(void* a_entry, void* a_target);
void FUN_14270a120(CachedErrorMessage* a_message);
void FUN_14270a140(CachedErrorMessage* a_message);
void FUN_141b41ca0(void** a_string);
void FUN_141b41e60(void** a_string);
extern void* DAT_142d8dce0[];

void ProfileSource_1413a5770::FUN_1413a5770(unsigned int a_stack, void* a_name)
{
	void* entry = FUN_141374820(DAT_1458d3308);
	if (entry) {
		FUN_141343680(entry, GetTarget()->Query(0xA0, a_name));
	} else {
		CachedErrorMessage message;
		FUN_14270a120(&message);
		message.m_vtable = DAT_142d8dce0;
		message.m_message = "Script profiling is disabled - profiling request ignored";
		FUN_141b41ca0(&message.m_converted);
		TraceError(message, a_stack, 1);
		FUN_141b41e60(&message.m_converted);
		FUN_14270a140(&message);
	}
}
}   // namespace f4m_1413a5770

// @f4 0x1413a5840
namespace f4m_1413a5840 {
// Receives named entries by id.  src: reasoned name
struct Sink {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Report(uint32_t id, const char* name) = 0;  // vtable +0x38
};

struct Holder {
    Sink* sink;
};

// Reports entry 160 as "Alias".  src: STRING "Alias"
void FUN_1413a5840(Holder* holder)
{
    holder->sink->Report(160, "Alias");
}
}   // namespace f4m_1413a5840

// @f4 0x1413a5860
namespace f4m_1413a5860 {
class BGSBaseAlias;
class TESQuest;
struct ObjectTypeInfo {
    virtual ~ObjectTypeInfo();
    volatile long references;
};
struct ObjectTypePtr {
    ObjectTypeInfo* ptr;
    ObjectTypePtr() : ptr(0) {}
    void release() {
        ObjectTypeInfo* object = ptr;
        if (object && !_InterlockedDecrement(&object->references)) delete object;
    }
};

struct NativeFunctionBase;
struct NativeDispatch;
extern const NativeDispatch DAT_142d98bd8, DAT_142d98b08;
extern void FUN_14270da50(NativeFunctionBase*, const char*, const char*, bool, unsigned) throw();
struct PapyrusVM;
struct VMDispatch {
    void (*precedingMethods[9])();
    bool (*getType)(PapyrusVM*, unsigned, ObjectTypePtr&);
    void (*otherMethods[17])();
    void (*bindNativeMethod)(PapyrusVM*, NativeFunctionBase*);
    void (*nextMethod)();
    void (*setCallableFromTasklets)(PapyrusVM*, const char*, const char*, bool);
};
struct PapyrusVM {
    const VMDispatch* methods;
};

struct ParameterType {
    union TypeData {
        uintptr_t value;
        unsigned rawType;
    } data;

    ParameterType& operator=(const ParameterType& other) {
        data = other.data;
        return *this;
    }
    ParameterType() {}
    ParameterType(unsigned type) {
        data.value = 0;
        data.rawType = type;
    }
};
struct NativeParameter {
    const char* name;
    ParameterType type;
};

struct ParameterList {
    NativeParameter* entries;
    unsigned short parameterCount;
    unsigned short totalCount;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern __declspec(thread) int DAT_146a8c9c0;
extern void FUN_141b0f450(MemoryManager*, int*) throw();
extern void* FUN_141b0efd0(MemoryManager*, size_t, size_t, bool) throw();

extern TESQuest* FUN_1413a5b60(PapyrusVM*, unsigned, BGSBaseAlias*);
extern void FUN_1413a56a0(PapyrusVM*, unsigned, BGSBaseAlias*);
extern void FUN_1413a5770(PapyrusVM*, unsigned, BGSBaseAlias*);
extern ParameterType FUN_1426fcb40(const ObjectTypePtr&, bool) throw();
template <class T> struct ScriptType;
template <> struct ScriptType<void> { static ParameterType get(PapyrusVM**) { return ParameterType(0); } };

template <> struct ScriptType<TESQuest*> {
    static ParameterType get(PapyrusVM* vm) {
        ParameterType resolved;
        ObjectTypePtr handle;
        resolved.data = (vm->methods->getType(vm, 80, handle) ?
            FUN_1426fcb40(handle, false) : ParameterType(1)).data;
        handle.release();
        return resolved;
    }
};
enum MemoryCategory { ScriptTypes = 18, NativeRegistration = 23 };

class MemoryContext {
    int previous;
public:
    MemoryContext(int category) : previous(DAT_146a8c9c0) {
        DAT_146a8c9c0 = category;
    }
    void restore() const { DAT_146a8c9c0 = previous; }
};

struct NativeFunctionBase {
    const NativeDispatch* dispatch;
    unsigned references;
    const char* functionName;
    const char* objectName;
    const char* stateName;
    ParameterType result;
    ParameterList parameters;
    bool isStatic;
    unsigned char executionFlags[2];
    unsigned userFlags;
    const char* documentation;
    static void* operator new(size_t size) throw() {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void*);
    NativeFunctionBase(const char* name, const char* object, bool isStatic, unsigned arity) throw() {
        FUN_14270da50(this, name, object, isStatic, arity);
    }
};
namespace BSScript {
template <class Base, class Result>
class NativeFunction0 : public NativeFunctionBase {
    typedef Result (*Callback)(PapyrusVM*, unsigned, Base*);
private:
    Callback callback;
public:
    NativeFunction0(const char* name, const char* object, Callback cb, const NativeDispatch& table) throw()
        : NativeFunctionBase(name, object, false, 0) {
        dispatch = &table;
        callback = cb;
    }
    NativeFunction0(const char* name, const char* object, Callback cb, const NativeDispatch& table, PapyrusVM** vm) throw()
        : NativeFunctionBase(name, object, false, 0) {
        dispatch = &table;
        callback = cb;
        MemoryContext context(ScriptTypes);
        result = ScriptType<Result>::get(vm);
        context.restore();
    }
};
}

void FUN_1413a5860(PapyrusVM** machine)
{
    typedef BSScript::NativeFunction0<BGSBaseAlias, TESQuest*> QuestGetter;
    typedef BSScript::NativeFunction0<BGSBaseAlias, void> Command;
    const char* object = "Alias";
    MemoryContext registration(NativeRegistration);
    QuestGetter* getter;
    void* storage = NativeFunctionBase::operator new(sizeof(QuestGetter));
    if (storage) {
        getter = ::new (storage) QuestGetter("GetOwningQuest", object, FUN_1413a5b60, DAT_142d98b08);
        MemoryContext context(ScriptTypes);
        getter->result = ScriptType<TESQuest*>::get(*machine);
        context.restore();
    } else {
        getter = 0;
    }
    (*machine)->methods->bindNativeMethod(*machine, getter);
    (*machine)->methods->setCallableFromTasklets(*machine, object, "GetOwningQuest", true);
    (*machine)->methods->bindNativeMethod(*machine, new Command("StartObjectProfiling", object, FUN_1413a56a0, DAT_142d98bd8, machine));
    (*machine)->methods->setCallableFromTasklets(*machine, object, "StartObjectProfiling", true);
    (*machine)->methods->bindNativeMethod(*machine, new Command("StopObjectProfiling", object, FUN_1413a5770, DAT_142d98bd8, machine));
    (*machine)->methods->setCallableFromTasklets(*machine, object, "StopObjectProfiling", true);
    registration.restore();
}
}   // namespace f4m_1413a5860

// @f4 0x1413a5b60
namespace f4m_1413a5b60 {
namespace BSScript {
class IVirtualMachine;
}

class TESQuest;
class BGSBaseAlias
{
public:
    uint64_t unk00, unk08;
    TESQuest* pOwningQuest;   // 0x10
};

namespace GameScript {

// src: STRING "GetOwningQuest" (native function of the script class Alias)
TESQuest* GetOwningQuest(BSScript::IVirtualMachine*, unsigned int, BGSBaseAlias* apAlias)
{
    return apAlias->pOwningQuest;
}

}
}   // namespace f4m_1413a5b60

// @f4 0x1413a5b70
namespace f4m_1413a5b70 {
// A pooled string handle.
struct BSFixedString
{
    const char* data;                // 0x00
};

// Returns the handle's text.
const char* FUN_141b41fe0(const BSFixedString* string);

// A script class description, shared by reference count.
struct ObjectTypeInfo
{
    virtual ~ObjectTypeInfo();

    long refCount;                   // 0x08
    BSFixedString name;              // 0x10
};

// Holds a reference to a script class description.
struct ObjectTypeInfoPointer
{
    void Release()
    {
        ObjectTypeInfo* typeInfo = pointer;
        if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
            delete typeInfo;
    }

    ObjectTypeInfo* pointer;
};

// A script variable's type: a raw type code, or a class pointer tagged in bit 0
// when it is an array.
struct TypeInfo
{
    enum RawType
    {
        kNone = 0,
        kObject = 1
    };

    void Reset()
    {
        data = 0;
        rawType = kNone;
    }

    union
    {
        RawType rawType;
        uint64_t data;
    };
};

TypeInfo* FUN_1426fcb40(TypeInfo* type, const ObjectTypeInfoPointer* typeInfo, bool isArray);
TypeInfo* FUN_1426fcb80(TypeInfo* type, ObjectTypeInfo* typeInfo, bool isArray);
// Returns the class a type names, or null.
ObjectTypeInfo* FUN_1426fcc40(const TypeInfo* type);

// A bound script object.
struct Object;

// Drops one reference and returns how many are left.
uint32_t FUN_1426ed210(Object* object);
// Destroys the object's contents.
void FUN_1426ebfa0(Object* object);

// The pool script objects live in.
struct ObjectPool;
extern ObjectPool DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(ObjectPool* pool, int32_t* initState);
void FUN_141b0f2e0(ObjectPool* pool, void* block, uint32_t flags);

// Holds a reference to a bound script object.
struct ObjectPointer
{
    void Release()
    {
        Object* object = pointer;
        if (object && FUN_1426ed210(object) == 0)
        {
            FUN_1426ebfa0(object);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, object, 0);
        }
    }

    Object* pointer;
};

// A script value: its type and its data.
struct Variable
{
    void Clear()
    {
        type.Reset();
        value = 0;
    }

    TypeInfo type;                   // 0x00
    uint64_t value;                  // 0x08
};

// Releases what a variable holds.
void FUN_1426f0960(Variable* variable);
// Stores an object in the variable.
void FUN_1426ef120(Variable* variable, const ObjectPointer* object);

// Maps game objects to script handles.
struct IObjectHandlePolicy
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* object);
};

// The script virtual machine.
struct IVirtualMachine
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual bool GetScriptObjectType(uint32_t formType, ObjectTypeInfoPointer& typeInfo);
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual bool CreateObject(const BSFixedString& className, ObjectPointer& object);
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual bool FindBoundObject(uint64_t handle, const char* className, bool allowConstructed, ObjectPointer& object, bool exactMatch);
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

// Attaches a newly created script object to the game object.
void FUN_1413a5da0(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0x50: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable FUN_1413a5b70(const void* form, IVirtualMachine* vm)
{
    Variable result;
    result.Clear();
    if (form)
    {
        TypeInfo type;
        {
            ObjectTypeInfoPointer typeInfo;
            typeInfo.pointer = NULL;
            TypeInfo found;
            TypeInfo fallback;
            const TypeInfo* source;
            if (vm->GetScriptObjectType(0x50, typeInfo))
                source = FUN_1426fcb40(&found, &typeInfo, false);
            else
            {
                fallback.data = 0;
                fallback.rawType = TypeInfo::kObject;
                source = &fallback;
            }
            type = *source;
            typeInfo.Release();
        }

        ObjectTypeInfo* typeInfo = FUN_1426fcc40(&type);
        ObjectPointer object;
        object.pointer = NULL;
        uint64_t handle = vm->GetObjectHandlePolicy()->GetHandleForObject(0x50, form);
        const char* className = FUN_141b41fe0(&typeInfo->name);
        if (!vm->FindBoundObject(handle, className, false, object, false)
            && vm->CreateObject(typeInfo->name, object) && object.pointer)
        {
            FUN_1413a5da0(&object, form, vm->GetObjectHandlePolicy(), vm);
        }

        if (object.pointer)
        {
            TypeInfo objectType;
            const TypeInfo* newType = FUN_1426fcb80(&objectType, typeInfo, false);
            Variable previous;
            TypeInfo oldType = result.type;
            result.type = *newType;
            previous.type = oldType;
            previous.value = result.value;
            result.value = 0;
            FUN_1426f0960(&previous);
            FUN_1426ef120(&result, &object);
        }
        object.Release();
    }
    return result;
}
}   // namespace f4m_1413a5b70

// @f4 0x1413a5f50
namespace f4m_1413a5f50 {
struct BGSBaseAlias;
struct NativeAliasFunction;

typedef void (*AliasCallback)(BGSBaseAlias*);

extern void* DAT_142d98bd8;
extern __declspec(thread) int32_t DAT_146a8c9c0;

NativeAliasFunction* FUN_14270da50(NativeAliasFunction* function, const char* name,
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

struct NativeAliasFunction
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
    AliasCallback callback;

    NativeAliasFunction* FUN_1413a5f50(const char* name, const char* scriptClass, AliasCallback callback);
};

NativeAliasFunction* NativeAliasFunction::FUN_1413a5f50(const char* name, const char* scriptClass,
                                                          AliasCallback callback)
{
    FUN_14270da50(this, name, scriptClass, false, 0);
    this->callback = callback;
    dispatch = &DAT_142d98bd8;

    AllocationContextScope scope;
    scope.Enter();
    returnType = ScriptType(ScriptType::kNone);
    scope.Leave();
    return this;
}
}   // namespace f4m_1413a5f50

// @f4 0x1413a5ff0
namespace f4m_1413a5ff0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14270dc70(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

void* FUN_1413a5ff0(void* object, uint32_t flags)
{
    FUN_14270dc70(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1413a5ff0
