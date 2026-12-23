// src/f4staging/f4blk_1413b0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSSimpleList.h"
#include "Setting.h"
#include <intrin.h>
#include <stddef.h>

// @f4 0x1413b1150
namespace f4m_1413b1150 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _1413b1150_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413b1150_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413b1150(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0x6c, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413b1150

// @f4 0x1413b11c0
namespace f4m_1413b11c0 {
// src: STRING "MovableStatic" (the script object type name it passes); reasoned name. It forwards the type id 0x26 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void FUN_1413b11c0(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x26, "MovableStatic");
}
}   // namespace f4m_1413b11c0

// @f4 0x1413b11e0
namespace f4m_1413b11e0 {
extern void* DAT_1459da110;
void FUN_140c8f020(void*, void*, void*);

void FUN_1413b11e0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140c8f020(DAT_1459da110, apArg3, apArg3);
}
}   // namespace f4m_1413b11e0

// @f4 0x1413b1200
namespace f4m_1413b1200 {
extern void* DAT_1459da110;
void FUN_140c8f0d0(void*, void*, void*);

void FUN_1413b1200(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140c8f0d0(DAT_1459da110, apArg3, apArg3);
}
}   // namespace f4m_1413b1200

// @f4 0x1413b1220
namespace f4m_1413b1220 {
// src: STRING "MusicType" (the script object type name it passes); reasoned name. It forwards the type id 0x71 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void FUN_1413b1220(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x71, "MusicType");
}
}   // namespace f4m_1413b1220

// @f4 0x1413b13d0
namespace f4m_1413b13d0 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9a7e8[];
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

NativeFunction* FUN_1413b13d0(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9a7e8;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace f4m_1413b13d0

// @f4 0x1413b1460
namespace f4m_1413b1460 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413b1460(void* apArg1, int apArg2)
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
}   // namespace f4m_1413b1460

// @f4 0x1413b14c0
namespace f4m_1413b14c0 {
struct PapyrusVariable
{
    union
    {
        uint64_t rawType;
        uint32_t type;
    };
    uint64_t value;

    PapyrusVariable()
    {
        rawType = 0;
        type = 0;
        value = 0;
    }
};

extern unsigned int DAT_145a69260;
extern PapyrusVariable DAT_145a69250;
extern "C" void FUN_142bd23c0();
extern "C" int FUN_142936bcc(void (*func)());
extern "C" void* FUN_1413b15a0(void* stack, void* vm);
extern "C" void FUN_1426f0fb0(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void FUN_1426f0960(PapyrusVariable* variable);

typedef void (*NativeFunction1413b14c0)(void* vm, uint32_t stackID, void* argument);

// src: reasoned name (unpacks one argument, calls the static native function pointer, then resets the result to none)
bool CallNativeFunction_1413b14c0(void* stack, NativeFunction1413b14c0 function, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* argument = FUN_1413b15a0(stack, vm);
    if (argument)
        function(vm, stackID, argument);
    else
        succeeded = false;
    if (!(DAT_145a69260 & 1)) {
        DAT_145a69260 |= 1;
        DAT_145a69250.rawType = 0;
        DAT_145a69250.type = 0;
        DAT_145a69250.value = 0;
        FUN_142936bcc(FUN_142bd23c0);
    }
    PapyrusVariable none;
    FUN_1426f0fb0(&none, &DAT_145a69250);
    uint64_t swapped = result->rawType;
    result->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = result->value;
    result->value = swapped;
    FUN_1426f0960(&none);
    return succeeded;
}
}   // namespace f4m_1413b14c0

// @f4 0x1413b15a0
namespace f4m_1413b15a0 {
class BGSMusicType;
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
	T* pPtr;
};

namespace BSScript {
	class Object {
	public:
		unsigned __int64 GetHandle() const;
	};

	class TypeInfo {
	public:
		enum RawType { RT_NONE, RT_OBJECT };
		RawType GetRawType() const;
		unsigned __int64 uData;
	};

	class Variable {
	public:
		const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& AsObjectReference() const;
		bool IsObject() const { return VarType.GetRawType() == TypeInfo::RT_OBJECT; }
		TypeInfo VarType;
		unsigned __int64 uiValue;
	};

	class IObjectHandlePolicy {
	public:
		virtual ~IObjectHandlePolicy();
		virtual bool HandleIsType(unsigned int auiType, unsigned __int64 aHandle) const;
		virtual bool IsHandleObjectAvailable(unsigned __int64 aHandle) const;   // slot 2? see below
		virtual bool IsHandleLoaded(unsigned __int64 aHandle) const;
		virtual void* Unused4();
		virtual void* Unused5();
		virtual void* Unused6();
		virtual void* Unused7();
		virtual void* Unused8();
		virtual void* Unused9();
		virtual void* Unused10();
		virtual void* Unused11();
		virtual void* GetObjectForHandle(unsigned int auiType, unsigned __int64 aHandle) const;
	};

	class IVirtualMachine;

	template <class T>
	struct TypeTraits;

	template <>
	struct TypeTraits<BGSMusicType*> {
		static BGSMusicType* ExtractFromVariable(const Variable& akVar, IVirtualMachine& arVM);
	};
}

extern BSScript::IObjectHandlePolicy* DAT_14671e578;

namespace BSScript {
	// src: PC_PDB_2019 0x1413b15a0
	BGSMusicType* TypeTraits<BGSMusicType*>::ExtractFromVariable(const Variable& akVar, IVirtualMachine& arVM)
	{
		BGSMusicType* result = 0;
		bool ok = akVar.IsObject();
		if (ok) {
			Object* obj = akVar.AsObjectReference().pPtr;
			ok = obj && DAT_14671e578->HandleIsType(0x71, obj->GetHandle());
		}
		if (ok) {
			Object* obj = akVar.AsObjectReference().pPtr;
			if (obj) {
				unsigned __int64 handle = obj->GetHandle();
				if (DAT_14671e578->IsHandleLoaded(handle))
					result = (BGSMusicType*)DAT_14671e578->GetObjectForHandle(0x71, handle);
			}
		}
		return result;
	}
}
}   // namespace f4m_1413b15a0

// @f4 0x1413b1660
namespace f4m_1413b1660 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413b1660(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413b1660

// @f4 0x1413b1670
namespace f4m_1413b1670 {
class NiObject {
public:
    bool FUN_1413b1670();

    void* vtable;
};

bool NiObject::FUN_1413b1670()
{
    return vtable != 0;
}
}   // namespace f4m_1413b1670

// @f4 0x1413b1680
namespace f4m_1413b1680 {
class BGSMusicType;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool FUN_1413b14c0(BSScript::Variable& baseValue, BSScript::NativeFunction0<BGSMusicType, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_1413b14c0(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<BGSMusicType, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413b1680

// @f4 0x1413b16e0
namespace f4m_1413b16e0 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _1413b16e0_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413b16e0_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413b16e0(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0x71, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413b16e0

// @f4 0x1413b1750
namespace f4m_1413b1750 {
// Item-category registry; slot 7 registers a form type under a display name.
class CategoryRegistry_1413b1750
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Register(uint32_t formType, const char* name);    // 0x38
};

struct RegistrarContext_1413b1750
{
    void FUN_1413b1750();

    CategoryRegistry_1413b1750* registry;   // 0x00
};

// Registers form type 0x32 as "Holotape".
void RegistrarContext_1413b1750::FUN_1413b1750()
{
    registry->Register(0x32, "Holotape");
}
}   // namespace f4m_1413b1750

// @f4 0x1413b1770
namespace f4m_1413b1770 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1413b1770(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1413b1770

// @f4 0x1413b1780
namespace f4m_1413b1780 {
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
bool FUN_1413b1780(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1413b1780

// @f4 0x1413b1810
namespace f4m_1413b1810 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1413b1810(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1413b1810

// @f4 0x1413b1830
namespace f4m_1413b1830 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_1413b1830(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_1413b1830

// @f4 0x1413b1860
namespace f4m_1413b1860 {
// src: STRING "Outfit" (the script object type name it passes); reasoned name. It forwards the type id 0x80 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void FUN_1413b1860(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x80, "Outfit");
}
}   // namespace f4m_1413b1860

// @f4 0x1413b1880
namespace f4m_1413b1880 {
// src: STRING "Perk" (the script object type name it passes); reasoned name. It forwards the type id 0x5F and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void FUN_1413b1880(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x5F, "Perk");
}
}   // namespace f4m_1413b1880

// @f4 0x1413b18a0
namespace f4m_1413b18a0 {
// Does nothing (an empty override or callback).
void FUN_1413b18a0()
{
}
}   // namespace f4m_1413b18a0

// @f4 0x1413b18b0
namespace f4m_1413b18b0 {
// src: STRING "Projectile" (the script object type name it passes); reasoned name. It forwards the type id 0x33 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void FUN_1413b18b0(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x33, "Projectile");
}
}   // namespace f4m_1413b18b0

// @f4 0x1413b18d0
namespace f4m_1413b18d0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1413b18d0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1413b18d0

// @f4 0x1413b18f0
namespace f4m_1413b18f0 {
void FUN_141b45660();

typedef void (*BoolType)();

static inline BoolType ToBool(void* const* handle)
{
    return *handle == 0 ? 0 : &FUN_141b45660;
}

bool FUN_1413b18f0(void*** self, void** other)
{
    if (ToBool(other) == ToBool(self[0])) {
        *self[1] = other;
    }
    return *self[1] == 0;
}
}   // namespace f4m_1413b18f0

// @f4 0x1413b1930
namespace f4m_1413b1930 {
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
int FUN_1413b1930(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1413b1930

// @f4 0x1413b1960
namespace f4m_1413b1960 {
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
int FUN_1413b1960(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1413b1960

// @f4 0x1413b1990
namespace f4m_1413b1990 {
// src: PC_PDB_2019 0x1413b1990 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142d8dce0[];
extern uint8_t DAT_142d9a8b0[];
extern uint8_t DAT_142d9a910[];
uint64_t FUN_140411410(uint64_t, uint8_t*);
void FUN_14057b100(uint8_t*, uint64_t, uint32_t);
void FUN_141359350(uint8_t*, uint8_t*, uint8_t*, uint32_t, int32_t);
void FUN_141b41ca0(uint8_t*);
void FUN_141b41e60(uint8_t*);
void FUN_14270a120(uint8_t*);
void FUN_14270a140(uint8_t*);

void FUN_1413b1990(uint64_t a0, uint32_t a1, uint8_t* a2, uint64_t a3)
{
    uint64_t l28[2];
    uint64_t l18[2];
    uint64_t h20[1];
    uint64_t r0;
    if ((a3 != (uint64_t)0)) {
        if (((uint8_t)((uint8_t)(*(uint32_t*)(a2 + 0x1c) >> (uint8_t)0x16) & (uint8_t)0x1) != (uint8_t)0x0)) {
            r0 = FUN_140411410(a3, ((uint8_t*)h20));
            FUN_14057b100(a2, r0, 0);
            return;
        } else {
            FUN_141359350(a2, DAT_142d9a8b0, (uint8_t*)a0, a1, 2);
            return;
        }
    } else {
        FUN_14270a120(((uint8_t*)l28));
        *(uint64_t*)((uint8_t*)l28) = (uint64_t)DAT_142d8dce0;
        *(uint64_t*)((uint8_t*)l28 + 0x8) = (uint64_t)DAT_142d9a910;
        FUN_141b41ca0(((uint8_t*)l18));
        ((void (*)(uint64_t, uint8_t*, uint32_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0) + 0x1e0))(a0, ((uint8_t*)l28), a1, 2);
        FUN_141b41e60(((uint8_t*)l18));
        FUN_14270a140(((uint8_t*)l28));
        return;
    }
}
}   // namespace f4m_1413b1990

// @f4 0x1413b1a80
namespace f4m_1413b1a80 {
namespace BSScript { class IVirtualMachine; }

namespace ErrorLogger { enum Severity : int { kError = 2 }; }

struct BGSRefAlias;

struct TESQuest {
    void FUN_1405daf40(const BGSRefAlias* alias);
};

// Stand-in layout for the parts of BGSRefAlias this binding reads.
struct BGSRefAlias {
    char pad0[0x10];
    TESQuest* quest;      // +0x10
    char pad18[0x4];
    volatile unsigned int flags;   // +0x1c
};

extern const char DAT_142d99308[];

void FUN_141359350(const BGSRefAlias* alias, const char* message,
                   BSScript::IVirtualMachine* vm, unsigned int stackID,
                   ErrorLogger::Severity severity);

void FUN_1413b1a80(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BGSRefAlias* apSelf)
{
    TESQuest* pQuest = apSelf->quest;
    if (!pQuest)
        return;

    unsigned int bits = apSelf->flags >> 1;
    if (bits & 1)
    {
        pQuest->FUN_1405daf40(apSelf);
    }
    else
    {
        FUN_141359350(apSelf, DAT_142d99308, apVM, auiStackID, ErrorLogger::kError);
    }
}
}   // namespace f4m_1413b1a80

// @f4 0x1413b1ad0
namespace f4m_1413b1ad0 {
struct HandleRefObject_1413b1ad0
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long count;
};

struct Refr_1413b1ad0
{
    char pad00[0x20];
    HandleRefObject_1413b1ad0 handleRefObject;
};

struct SmartPtr_14000ac90
{
    Refr_1413b1ad0* ptr;
};

struct Context_1413b1ad0
{
    char pad00[0x10];
    void* scene;
    uint32_t index;
};

bool ResolveHandle_14000ac90(const uint32_t* handle, SmartPtr_14000ac90& out);
const uint32_t* FUN_1405dcf60(void* scene, uint32_t* out, int32_t index) throw();

Refr_1413b1ad0* FUN_1413b1ad0(void* a, void* b, Context_1413b1ad0* context)
{
    Refr_1413b1ad0* result = 0;
    if (context->scene)
    {
        uint32_t tmp;
        SmartPtr_14000ac90 sp;
        const uint32_t* handle = FUN_1405dcf60(context->scene, &tmp, context->index);
        sp.ptr = 0;
        ResolveHandle_14000ac90(handle, sp);
        Refr_1413b1ad0* refr = sp.ptr;
        if (refr)
        {
            HandleRefObject_1413b1ad0* o = &refr->handleRefObject;
            if (((_InterlockedExchangeAdd(&o->count, -1) - 1) & 0x3ff) == 0)
                o->DeleteThis();
            result = refr;
        }
    }
    return result;
}
}   // namespace f4m_1413b1ad0

// @f4 0x1413b1b60
namespace f4m_1413b1b60 {
uint64_t FUN_141359350(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t FUN_1405db0b0(uint64_t, uint32_t, uint64_t);

extern unsigned char DAT_142d9a970[];
extern unsigned char DAT_142d9a938[];

uint64_t FUN_1413b1b60(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (!(arg4 == 0)) {
        const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg3 + 0x10);
        if (!(value1 == 0)) {
            const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0xf4);
            if (!((value2 & 1) == 0)) {
                const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg3 + 0x18);
                return FUN_1405db0b0(value1, value3, arg4);
            }
            const uint64_t callResult1 = FUN_141359350(arg3, reinterpret_cast<uintptr_t>(DAT_142d9a938), arg1, static_cast<uint32_t>(arg2), 2);
            return callResult1;
        }
        return arg3;
    }
    const uint64_t callResult1 = FUN_141359350(arg3, reinterpret_cast<uintptr_t>(DAT_142d9a970), arg1, static_cast<uint32_t>(arg2), 2);
    return callResult1;
}
}   // namespace f4m_1413b1b60

// @f4 0x1413b1d50
namespace f4m_1413b1d50 {
// src: STRING "ReferenceAlias" (the script object type name it passes); reasoned name. It forwards the type id 0xA1 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void FUN_1413b1d50(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0xA1, "ReferenceAlias");
}
}   // namespace f4m_1413b1d50

// @f4 0x1413b1d70
namespace f4m_1413b1d70 {
class BGSRefAlias;
struct NativeFunctionBase;
struct NativeDispatch;
extern const NativeDispatch DAT_142d9ab68;
extern void FUN_14270da50(NativeFunctionBase *, const char *, const char *,
                          bool, unsigned) throw();
struct PapyrusVM;
struct VMDispatch {
  void (*precedingMethods[27])();
  void (*bindNativeMethod)(PapyrusVM *, NativeFunctionBase *);
  void (*nextMethod)();
  void (*setCallableFromTasklets)(PapyrusVM *, const char *, const char *,
                                  bool);
};
struct PapyrusVM {
  const VMDispatch *methods;
};

struct ParameterType {
  union TypeData {
    uintptr_t value;
    unsigned rawType;
  } data;

  ParameterType &operator=(const ParameterType &other) {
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
  const char *name;
  ParameterType type;
};

struct ParameterList {
  NativeParameter *entries;
  unsigned short parameterCount;
  unsigned short totalCount;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern __declspec(thread) int DAT_146a8c9c0;
extern void FUN_141b0f450(MemoryManager *, int *) throw();
extern void *FUN_141b0efd0(MemoryManager *, size_t, size_t, bool) throw();

class TESObjectREFR;
typedef void (*RefCommand)(PapyrusVM *, unsigned, BGSRefAlias *,
                           TESObjectREFR *);
typedef TESObjectREFR *(*GetRef)(PapyrusVM *, unsigned, BGSRefAlias *);
extern void FUN_1413b1990(PapyrusVM *, unsigned, BGSRefAlias *, TESObjectREFR *);
extern void FUN_1413b1b60(PapyrusVM *, unsigned, BGSRefAlias *, TESObjectREFR *);
extern void FUN_1413b1bd0(PapyrusVM *, unsigned, BGSRefAlias *, TESObjectREFR *);
extern void FUN_1413b1a80(PapyrusVM *, unsigned, BGSRefAlias *);
extern TESObjectREFR *FUN_1413b1ad0(PapyrusVM *, unsigned, BGSRefAlias *);
extern NativeFunctionBase *FUN_1413b2710(void *, const char *, const char *, RefCommand, PapyrusVM **) throw();
extern NativeFunctionBase *FUN_1413b25b0(void *, const char *, const char *, GetRef, PapyrusVM **) throw();

template <class T> struct ScriptType;
template <> struct ScriptType<void> {
  enum { id = 0 };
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
  const NativeDispatch *dispatch;
  unsigned references;
  const char *functionName;
  const char *objectName;
  const char *stateName;
  ParameterType result;
  ParameterList parameters;
  bool isStatic;
  unsigned char executionFlags[2];
  unsigned userFlags;
  const char *documentation;
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
  }
  static void operator delete(void *);
  NativeFunctionBase(const char *name, const char *object, bool isStatic,
                     unsigned arity) throw() {
    FUN_14270da50(this, name, object, isStatic, arity);
  }
};
namespace BSScript {
template <class Base, class Result>
class NativeFunction0 : public NativeFunctionBase {
  typedef Result (*Callback)(PapyrusVM *, unsigned, Base *);
  Callback callback;

public:
  NativeFunction0(const char *name, const char *object, Callback cb,
                  const NativeDispatch &table) throw()
      : NativeFunctionBase(name, object, false, 0) {
    dispatch = &table;
    callback = cb;
    MemoryContext context(ScriptTypes);
    result = ParameterType(ScriptType<Result>::id);
    context.restore();
  }
};
} // namespace BSScript

void FUN_1413b1d70(PapyrusVM **machine) {
  using namespace BSScript;
  const char *object = "ReferenceAlias";
  MemoryContext registration(NativeRegistration);
  {
    void *memory = NativeFunctionBase::operator new(sizeof(NativeFunction0<BGSRefAlias, void>));
    NativeFunctionBase *function = memory
        ? FUN_1413b2710(memory, "ApplyToRef", object, FUN_1413b1990, machine)
        : 0;
    (*machine)->methods->bindNativeMethod(*machine, function);
  }
  (*machine)->methods->bindNativeMethod(*machine,
      new NativeFunction0<BGSRefAlias, void>("Clear", object, FUN_1413b1a80, DAT_142d9ab68));
  (*machine)->methods->setCallableFromTasklets(*machine, object, "Clear", true);
  {
    void *memory = NativeFunctionBase::operator new(sizeof(NativeFunction0<BGSRefAlias, void>));
    NativeFunctionBase *function = memory
        ? FUN_1413b25b0(memory, "GetReference", object, FUN_1413b1ad0, machine)
        : 0;
    (*machine)->methods->bindNativeMethod(*machine, function);
  }
  (*machine)->methods->setCallableFromTasklets(*machine, object, "GetReference", true);
  {
    void *memory = NativeFunctionBase::operator new(sizeof(NativeFunction0<BGSRefAlias, void>));
    NativeFunctionBase *function = memory
        ? FUN_1413b2710(memory, "ForceRefTo", object, FUN_1413b1b60, machine)
        : 0;
    (*machine)->methods->bindNativeMethod(*machine, function);
  }
  (*machine)->methods->setCallableFromTasklets(*machine, object, "ForceRefTo", true);
  {
    void *memory = NativeFunctionBase::operator new(sizeof(NativeFunction0<BGSRefAlias, void>));
    NativeFunctionBase *function = memory
        ? FUN_1413b2710(memory, "RemoveFromRef", object, FUN_1413b1bd0, machine)
        : 0;
    (*machine)->methods->bindNativeMethod(*machine, function);
  }
  registration.restore();
}
}   // namespace f4m_1413b1d70
