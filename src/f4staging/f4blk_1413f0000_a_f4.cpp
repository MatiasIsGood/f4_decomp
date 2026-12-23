// src/f4staging/f4blk_1413f0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x1413fabb0
namespace f4m_1413fabb0 {
// src: PC_PDB_2019 0x1413fabb0

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};

namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

class BGSComponent : public TESForm
{
public:
    enum { kTypeID = 8 };
};

template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
};

namespace BGSTypedFormValuePair
{
    union SharedVal
    {
        uint32_t i;
        float f;
    };
}

template <class T>
class ComponentArray
{
public:
    struct const_iterator
    {
        const_iterator(const T* apEntry) : pEntry(apEntry) {}
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        const T& operator*() const { return *pEntry; }
        const T* pEntry;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : pData); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : pData + size); }

    template <class F>
    void ForEach(const F& arFunctor) const
    {
        for (const_iterator it = begin(), last = end(); it != last; ++it)
        {
            if (arFunctor(*it) == BSContainer::kStop)
                break;
        }
    }

    T* pData;
    uint64_t uiCapacity;
    uint32_t size;
};

class TESObjectMISC
{
public:
    template <class F>
    void ForEachComponent(F&& arFunctor) const
    {
        if (pComponentDataA)
        {
            pComponentDataA->ForEach(
                [&](const BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>& arEntry) -> BSContainer::ForEachResult
                {
                    if (arEntry.first->cFormType == BGSComponent::kTypeID)
                    {
                        return arFunctor(static_cast<BGSComponent*>(arEntry.first), arEntry.second.i);
                    }
                    return BSContainer::kContinue;
                });
        }
    }

    uint8_t pad00[0x158];
    ComponentArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> >* pComponentDataA;
};

namespace BSScript
{
    namespace ErrorLogger { enum Severity { kInfo = 0, kWarning = 1, kError = 2 }; }

    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual void GetErrorMsg(BSFixedString& arMsg) const = 0;
    };

    namespace Internal
    {
        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(T apMsg) : pMsg(apMsg) {}
            virtual void GetErrorMsg(BSFixedString& arMsg) const;
            T pMsg;
            BSFixedString kCached;
        };
    }

    class IVirtualMachine
    {
    public:
        virtual void v000(); virtual void v008(); virtual void v010(); virtual void v018();
        virtual void v020(); virtual void v028(); virtual void v030(); virtual void v038();
        virtual void v040(); virtual void v048(); virtual void v050(); virtual void v058();
        virtual void v060(); virtual void v068(); virtual void v070(); virtual void v078();
        virtual void v080(); virtual void v088(); virtual void v090(); virtual void v098();
        virtual void v0a0(); virtual void v0a8(); virtual void v0b0(); virtual void v0b8();
        virtual void v0c0(); virtual void v0c8(); virtual void v0d0(); virtual void v0d8();
        virtual void v0e0(); virtual void v0e8(); virtual void v0f0(); virtual void v0f8();
        virtual void v100(); virtual void v108(); virtual void v110(); virtual void v118();
        virtual void v120(); virtual void v128(); virtual void v130(); virtual void v138();
        virtual void v140(); virtual void v148(); virtual void v150(); virtual void v158();
        virtual void v160(); virtual void v168(); virtual void v170(); virtual void v178();
        virtual void v180(); virtual void v188(); virtual void v190(); virtual void v198();
        virtual void v1a0(); virtual void v1a8(); virtual void v1b0(); virtual void v1b8();
        virtual void v1c0(); virtual void v1c8(); virtual void v1d0(); virtual void v1d8();
        virtual void PostError(const ICachedErrorMessage& arMsg, uint32_t auiStackID, ErrorLogger::Severity aeSeverity);
    };
}

unsigned int FUN_1413fabb0(
    BSScript::IVirtualMachine* apVM,
    unsigned int auiStackID,
    TESObjectMISC* apSelf,
    BGSComponent* apComponent)
{
    unsigned int retVal = 0;
    if (apComponent)
    {
        apSelf->ForEachComponent(
            [&](BGSComponent* apEntryComponent, uint32_t auiCount) -> BSContainer::ForEachResult
            {
                if (apEntryComponent == apComponent)
                    retVal = auiCount;
                return BSContainer::kContinue;
            });
    }
    else
    {
        BSScript::Internal::CachedErrorMessageImpl<const char*> msg("Cannot check for a None component");
        apVM->PostError(msg, auiStackID, BSScript::ErrorLogger::kError);
    }
    return retVal;
}
}   // namespace f4m_1413fabb0

// @f4 0x1413fad00
namespace f4m_1413fad00 {
// src: the import's mangled name
class MemoryManager
{
public:
    void* Allocate(uint64_t size, uint32_t alignment, bool aligned) throw();
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void FUN_141b0f450(MemoryManager* manager, uint32_t* state) throw();

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

extern __declspec(thread) uint32_t DAT_146a8c9c0; // the calling thread's current memory context

// Switches the thread's memory context for the scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

extern const char DAT_142da6be0[]; // "GetObjectComponentCount"
extern const char DAT_142da6b08[]; // "MiscObject"

class VirtualMachine_1413fad00;
class NativeFunction_1413fad00;

void FUN_1413fabb0(); // the native: MiscObject.GetObjectComponentCount

// src: Papyrus native function (constructor out of line)
class NativeFunction_1413fad00
{
public:
    NativeFunction_1413fad00* FUN_1413faf40(const char* name, const char* className, void (*callback)(),
                                             VirtualMachine_1413fad00** vm) throw();
    uint8_t data[0x58];
};

// src: Papyrus virtual machine interface (RegisterFunction is virtual 0xd8)
class VirtualMachine_1413fad00
{
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03();
    virtual void Unk04(); virtual void Unk05(); virtual void Unk06(); virtual void Unk07();
    virtual void Unk08(); virtual void Unk09(); virtual void Unk0A(); virtual void Unk0B();
    virtual void Unk0C(); virtual void Unk0D(); virtual void Unk0E(); virtual void Unk0F();
    virtual void Unk10(); virtual void Unk11(); virtual void Unk12(); virtual void Unk13();
    virtual void Unk14(); virtual void Unk15(); virtual void Unk16(); virtual void Unk17();
    virtual void Unk18(); virtual void Unk19(); virtual void Unk1A();
    virtual void RegisterFunction(NativeFunction_1413fad00* function); // 0xd8
};

// Reasoned: registers MiscObject.GetObjectComponentCount with the virtual machine.
void FUN_1413fad00(VirtualMachine_1413fad00** vm)
{
    MemoryContextScope context(0x17);
    void* memory = MemoryManager::GetSingleton().Allocate(sizeof(NativeFunction_1413fad00), 0, false);
    NativeFunction_1413fad00* function =
        memory ? static_cast<NativeFunction_1413fad00*>(memory)->FUN_1413faf40(DAT_142da6be0, DAT_142da6b08, FUN_1413fabb0, vm) : NULL;
    (*vm)->RegisterFunction(function);
}
}   // namespace f4m_1413fad00

// @f4 0x1413faeb0
namespace f4m_1413faeb0 {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void FUN_14270a120(MessageBase* message);
void FUN_14270a140(MessageBase* message);
void FUN_141b41ca0(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { FUN_14270a120(this); }
    ~MessageBase() { FUN_14270a140(this); }
};

extern char DAT_142d8dce0;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &DAT_142d8dce0;
        text = messageText;
        FUN_141b41ca0(&name);
    }
};

struct MessageBase;

class Handler {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void FUN_1413faeb0(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace f4m_1413faeb0

// @f4 0x1413faf40
namespace f4m_1413faf40 {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int DAT_146a8c9c0;

struct ScriptStateScope_1413faf40
{
	int m_savedState;

	ScriptStateScope_1413faf40()
	{
		m_savedState = DAT_146a8c9c0;
		DAT_146a8c9c0 = 0x12;
	}
	void Restore() { DAT_146a8c9c0 = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_1413faf40
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_1413faf40() {}
	explicit ScriptTypeInfo_1413faf40(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}


};

ScriptTypeInfo_1413faf40 FUN_1426fcb40(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_1413faf40
{
	virtual ~ScriptObjectTypeInfo_1413faf40();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_1413faf40
{
	ScriptObjectTypeInfo_1413faf40* m_object;

	ScriptObjectTypePtr_1413faf40() : m_object(0) {}
	~ScriptObjectTypePtr_1413faf40()
	{
		ScriptObjectTypeInfo_1413faf40* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_1413faf40
{
	virtual void FUN_Unknown00();
	virtual void FUN_Unknown08();
	virtual void FUN_Unknown10();
	virtual void FUN_Unknown18();
	virtual void FUN_Unknown20();
	virtual void FUN_Unknown28();
	virtual void FUN_Unknown30();
	virtual void FUN_Unknown38();
	virtual void FUN_Unknown40();
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_1413faf40& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_1413faf40
{
	void* m_name;
	ScriptTypeInfo_1413faf40 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_1413faf40
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_1413faf40 m_returnType;
	ScriptParameter_1413faf40* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_1413faf40* FUN_14270da50(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142da6b28;

static ScriptTypeInfo_1413faf40 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_1413faf40(a_rawType + 10) : ScriptTypeInfo_1413faf40(a_rawType);
}

static ScriptTypeInfo_1413faf40 ObjectParameterType(ScriptVirtualMachine_1413faf40* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_1413faf40 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? FUN_1426fcb40(&objectType, false) : ScriptTypeInfo_1413faf40(1);
}

// A native function of one object parameter (BSScript::NativeFunction1, template arguments VTESObjectMISC@@IPEAVBGSComponent@@);
// returns raw type 3 (Int), the parameter is an object of form type 0x8.
struct ScriptNativeFunction1_1413faf40 : ScriptNativeFunctionBase_1413faf40
{
	void* m_callback;

	ScriptNativeFunction1_1413faf40* FUN_1413faf40(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413faf40** a_vm);
};

ScriptNativeFunction1_1413faf40* ScriptNativeFunction1_1413faf40::FUN_1413faf40(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413faf40** a_vm)
{
	FUN_14270da50(a_name, a_objectName, false, 1);
	m_callback = a_callback;
	m_vtable = &DAT_142da6b28;
	ScriptStateScope_1413faf40 stateScope;
	m_returnType = RawParameterType(3, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0x8);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_1413faf40
