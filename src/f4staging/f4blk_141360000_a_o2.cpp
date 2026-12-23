// src/f4staging/f4blk_141360000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14136a080
namespace f4m_14136a080 {
// FUN_14136a080: under memory context 0x12, prepares the output, fills it from
// this object's data, then resets output slots 1 to 5 (those below this object's
// count) to the shared empty value. Always returns true.

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ContextSave_FUN_14136a080
{
    explicit ContextSave_FUN_14136a080(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

struct SlotValue
{
    union
    {
        uint64_t raw;            // 00
        uint32_t type;           // 00
    };
    void* data;                  // 08
};

struct SlotOutput
{
    uint8_t pad00[0x08];
    SlotValue* values;           // 08
};

struct SlotSource
{
    uint8_t pad00[0x10];
    void* first;                 // 10
    void* second;                // 18
    uint32_t count;              // 20
};

extern SlotValue DAT_145a69250;
extern uint32_t DAT_145a69260;
extern "C" void DAT_142bd23c0();
void FUN_142936bcc(void (*func)());
void FUN_140551440(SlotOutput* output, uint32_t count);
void FUN_14136bf10(SlotSource* source, void* first, void* second, SlotValue* values);
void FUN_1426f0fb0(SlotValue* slot, const SlotValue* value);

inline const SlotValue* EmptySlotValue()
{
    if (!(DAT_145a69260 & 1))
    {
        DAT_145a69260 |= 1;
        DAT_145a69250.raw = 0;
        DAT_145a69250.type = 0;
        DAT_145a69250.data = 0;
        FUN_142936bcc(DAT_142bd23c0);
    }
    return &DAT_145a69250;
}

bool FUN_14136a080(SlotSource* source, SlotOutput* output)
{
    ContextSave_FUN_14136a080 context(0x12);
    FUN_140551440(output, source->count);
    FUN_14136bf10(source, source->first, source->second, output->values);
    if (source->count > 1)
    {
        SlotValue* values = output->values;
        FUN_1426f0fb0(values + 1, EmptySlotValue());
    }
    if (source->count > 2)
    {
        SlotValue* values = output->values;
        FUN_1426f0fb0(values + 2, EmptySlotValue());
    }
    if (source->count > 3)
    {
        SlotValue* values = output->values;
        FUN_1426f0fb0(values + 3, EmptySlotValue());
    }
    if (source->count > 4)
    {
        SlotValue* values = output->values;
        FUN_1426f0fb0(values + 4, EmptySlotValue());
    }
    if (source->count > 5)
    {
        SlotValue* values = output->values;
        FUN_1426f0fb0(values + 5, EmptySlotValue());
    }
    context.Restore();
    return true;
}
}   // namespace f4m_14136a080

// @f4 0x14136a4a0
namespace f4m_14136a4a0 {
// Thread-local allocation tag (.tls + 0x9c0).  // src: PDB 1.10.155
extern unsigned DAT_1467347b4;                  // _tls_index  // src: PDB 1.10.155
extern __declspec(thread) int DAT_146a8c9c0;

class BGSStoryEvent;
class TESForm;
class BGSLocation;

namespace BSScript
{
	class IComplexType;
	class IVirtualMachine;

	class TypeInfo
	{
	public:
		enum RawType : unsigned int
		{
			kNone = 0
		};

		union UData
		{
			RawType eRawType;
			IComplexType* pComplexTypeInfo;
		};

		UData uData;  // 00
	};

	// One script value: its type tag and a 64-bit payload.  // src: PDB 1.10.155
	class Variable
	{
	public:
		TypeInfo VarType;           // 00
		unsigned __int64 uiValue;   // 08

		// Exchanges the type tag and payload with another variable.  // src: PDB 1.10.155
		void Swap(Variable& a_other)
		{
			TypeInfo savedType = VarType;
			VarType = a_other.VarType;
			unsigned __int64 savedValue = uiValue;
			a_other.VarType = savedType;
			unsigned __int64 otherValue = a_other.uiValue;
			a_other.uiValue = savedValue;
			uiValue = otherValue;
		}
	};
}

// BSScrapArray<BSScript::Variable>: the array of script call arguments.  // src: PDB 1.10.155
struct BSScrapArray
{
	void* pScrapHeap;                 // 00  BSScrapArrayAllocator::pScrapHeap
	BSScript::Variable* pBuffer;      // 08  BSScrapArrayAllocator::pBuffer
	unsigned int uiAllocSize;         // 10  BSScrapArrayAllocator::uiAllocSize
	unsigned int padSize;             // 14
	unsigned int iSize;               // 18  BSTArrayBase::iSize
};

extern "C"
{
	extern BSScript::Variable DAT_145a69250;  // QNoneValue's cached none value  // src: PDB 1.10.155
	extern unsigned int DAT_145a69260;        // its one-time init guard  // src: PDB 1.10.155
}

// BSTArray<BSScript::Variable,BSScrapArrayAllocator>::SetSize  // src: PDB 1.10.155
bool FUN_140551440(BSScrapArray* apArgs, unsigned int auiSize);

namespace GameScript
{
	// Converters that pull one argument out of the story event.  // src: PDB 1.10.155
	struct RefStoryEventArgConverter
	{
		unsigned int uiVarIndex;  // 00
	};

	struct FormStoryEventArgConverter
	{
		unsigned int uiVarIndex;  // 00
	};

	struct LocationStoryEventArgConverter
	{
		unsigned int uiVarIndex;  // 00
	};

	struct UIntStoryEventArgConverter
	{
		unsigned int uiVarIndex;  // 00
	};

	struct EmptyStoryEventArgConverter
	{
		unsigned int uiVarIndex;  // 00
	};
}

// BGSStoryEvent::QForm  // src: PDB 1.10.155
TESForm* FUN_1407ec6f0(const BGSStoryEvent* apEvent, unsigned int auiIndex);

// BGSStoryEvent::QLocation  // src: PDB 1.10.155
BGSLocation* FUN_1407ec700(const BGSStoryEvent* apEvent, unsigned int auiIndex);

// BSScript::Internal::CreateVarFromValue<TESForm>  // src: PDB 1.10.155
void FUN_14135c860(BSScript::Variable* apVar, TESForm* apObject, BSScript::IVirtualMachine* apVM);

// BSScript::Internal::CreateVarFromValue<BGSLocation>  // src: PDB 1.10.155
void FUN_14135ca90(BSScript::Variable* apVar, BGSLocation* apObject, BSScript::IVirtualMachine* apVM);

// RefStoryEventArgConverter::ConvertVariable  // src: PDB 1.10.155
void FUN_14136bf10(
	const GameScript::RefStoryEventArgConverter* apConverter,
	BGSStoryEvent* apEvent,
	BSScript::IVirtualMachine* apVM,
	BSScript::Variable* apDest);

// UIntStoryEventArgConverter::ConvertVariable  // src: PDB 1.10.155
void FUN_14136bfc0(
	const GameScript::UIntStoryEventArgConverter* apConverter,
	BGSStoryEvent* apEvent,
	BSScript::IVirtualMachine* apVM,
	BSScript::Variable* apDest);

// BSScript::Variable::Cleanup  // src: PDB 1.10.155
void FUN_1426f0960(BSScript::Variable* a_var);

// BSScript::Variable::Assign  // src: PDB 1.10.155
void FUN_1426f0fb0(BSScript::Variable* a_this, BSScript::Variable* a_rhs);

// atexit destructor of the cached none value  // src: PDB 1.10.155
void __cdecl FUN_142bd23c0(void);

// atexit  // src: PDB 1.10.155
int __cdecl FUN_142936bcc(void (__cdecl*)(void));

// Saves the thread-local allocation tag on construction.  // src: PDB 1.10.155
struct AllocationTagScope
{
	int saved;
	AllocationTagScope(int tag) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = tag; }
};

namespace GameScript
{
	// The story event plus one converter per script argument.  // src: PDB 1.10.155
	class StoryEventArguments
	{
	public:
		RefStoryEventArgConverter Arg1Converter;       // 00
		FormStoryEventArgConverter Arg2Converter;      // 04
		LocationStoryEventArgConverter Arg3Converter;  // 08
		UIntStoryEventArgConverter Arg4Converter;      // 0c
		EmptyStoryEventArgConverter Arg5Converter;     // 10
		EmptyStoryEventArgConverter Arg6Converter;     // 14
		BGSStoryEvent* TheEvent;                       // 18
		BSScript::IVirtualMachine* rVM;                // 20
		unsigned int uiArgCount;                       // 28

		bool operator()(BSScrapArray& arArgs) const;
	};
}

// GameScript::StoryEventArguments::operator()  // src: PC_PDB_2019 0x14136a4a0
bool GameScript::StoryEventArguments::operator()(BSScrapArray& arArgs) const
{
	BSScript::Variable varValue;
	AllocationTagScope scope(18);

	FUN_140551440(&arArgs, uiArgCount);

	FUN_14136bf10(&Arg1Converter, TheEvent, rVM, arArgs.pBuffer);

	if (uiArgCount > 1)
	{
		BSScript::Variable* pDest = arArgs.pBuffer + 1;
		BSScript::IVirtualMachine* pVM = rVM;
		FUN_14135c860(&varValue, FUN_1407ec6f0(TheEvent, Arg2Converter.uiVarIndex), pVM);
		varValue.Swap(*pDest);
		FUN_1426f0960(&varValue);
	}

	if (uiArgCount > 2)
	{
		BSScript::Variable* pDest = arArgs.pBuffer + 2;
		BSScript::IVirtualMachine* pVM = rVM;
		FUN_14135ca90(&varValue, FUN_1407ec700(TheEvent, Arg3Converter.uiVarIndex), pVM);
		varValue.Swap(*pDest);
		FUN_1426f0960(&varValue);
	}

	if (uiArgCount > 3)
		FUN_14136bfc0(&Arg4Converter, TheEvent, rVM, arArgs.pBuffer + 3);

	if (uiArgCount > 4)
	{
		BSScript::Variable* pArgs = arArgs.pBuffer;
		if ((DAT_145a69260 & 1) == 0)
		{
			DAT_145a69260 |= 1;
			DAT_145a69250.VarType.uData.pComplexTypeInfo = nullptr;
			DAT_145a69250.VarType.uData.eRawType = BSScript::TypeInfo::kNone;
			DAT_145a69250.uiValue = 0;
			FUN_142936bcc(FUN_142bd23c0);
		}
		FUN_1426f0fb0(pArgs + 4, &DAT_145a69250);
	}

	if (uiArgCount > 5)
	{
		BSScript::Variable* pArgs = arArgs.pBuffer;
		if ((DAT_145a69260 & 1) == 0)
		{
			DAT_145a69260 |= 1;
			DAT_145a69250.VarType.uData.pComplexTypeInfo = nullptr;
			DAT_145a69250.VarType.uData.eRawType = BSScript::TypeInfo::kNone;
			DAT_145a69250.uiValue = 0;
			FUN_142936bcc(FUN_142bd23c0);
		}
		FUN_1426f0fb0(pArgs + 5, &DAT_145a69250);
	}

	DAT_146a8c9c0 = scope.saved;
	return true;
}
}   // namespace f4m_14136a4a0

// @f4 0x14136ace0
namespace f4m_14136ace0 {
namespace BSScript
{
class Variable
{
public:
    void SetFrom(const Variable& other) throw() { Assign(other); }

    union
    {
        uint64_t raw;
        uint32_t id;
    } type;
    uint64_t data;

private:
    void Assign(const Variable& other) throw();
};
}

class BSScrapArrayAllocator;

template <class T, class Allocator>
class BSTArray
{
public:
    bool SetSize(unsigned int size) throw();

    void* allocator;
    T* data;
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{};

extern __declspec(thread) int DAT_146a8c9c0;

class StoryEventMemoryContext
{
public:
    explicit StoryEventMemoryContext(int context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    ~StoryEventMemoryContext() { DAT_146a8c9c0 = previous; }

private:
    int previous;
};

extern int DAT_145a69260;
extern BSScript::Variable DAT_145a69250;
void FUN_142bd23c0();
int atexit(void (__cdecl*)(void)) throw();
void* FUN_14136bf10(const uint32_t*, void*, void*, BSScript::Variable*) throw();
void* FUN_14136bfc0(const uint32_t*, void*, void*, BSScript::Variable*) throw();

struct RefUIntStoryEventArguments
{
    uint32_t reference;
    uint32_t unsignedValue;
    uint8_t unusedConverters[8];
    void* context;
    void* stringContext;
    unsigned int argumentCount;

    bool operator()(BSScrapArray<BSScript::Variable>& arArgs) const;
};

// src: PC_PDB_2019 0x14136ace0 (ref/unsigned specialization of StoryEventArguments::operator())
bool RefUIntStoryEventArguments::operator()(BSScrapArray<BSScript::Variable>& arArgs) const
{
    StoryEventMemoryContext memoryContext(0x12);
    arArgs.SetSize(argumentCount);
    FUN_14136bf10(&reference, context, stringContext, &arArgs.data[0]);
    if (argumentCount > 1)
    {
        FUN_14136bfc0(&unsignedValue, context, stringContext, &arArgs.data[1]);
    }
    if (argumentCount > 2)
    {
        const int guard = DAT_145a69260;
        BSScript::Variable* variables = arArgs.data;
        if ((guard & 1) == 0)
        {
            DAT_145a69250.type.raw = 0;
            DAT_145a69250.type.id = 0;
            DAT_145a69250.data = 0;
            DAT_145a69260 = guard | 1;
            atexit(FUN_142bd23c0);
        }
        variables[2].SetFrom(DAT_145a69250);
    }
    if (argumentCount > 3)
    {
        const int guard = DAT_145a69260;
        BSScript::Variable* variables = arArgs.data;
        if ((guard & 1) == 0)
        {
            DAT_145a69250.type.raw = 0;
            DAT_145a69250.type.id = 0;
            DAT_145a69250.data = 0;
            DAT_145a69260 = guard | 1;
            atexit(FUN_142bd23c0);
        }
        variables[3].SetFrom(DAT_145a69250);
    }
    if (argumentCount > 4)
    {
        const int guard = DAT_145a69260;
        BSScript::Variable* variables = arArgs.data;
        if ((guard & 1) == 0)
        {
            DAT_145a69250.type.raw = 0;
            DAT_145a69250.type.id = 0;
            DAT_145a69250.data = 0;
            DAT_145a69260 = guard | 1;
            atexit(FUN_142bd23c0);
        }
        variables[4].SetFrom(DAT_145a69250);
    }
    if (argumentCount > 5)
    {
        const int guard = DAT_145a69260;
        BSScript::Variable* variables = arArgs.data;
        if ((guard & 1) == 0)
        {
            DAT_145a69250.type.raw = 0;
            DAT_145a69250.type.id = 0;
            DAT_145a69250.data = 0;
            DAT_145a69260 = guard | 1;
            atexit(FUN_142bd23c0);
        }
        variables[5].SetFrom(DAT_145a69250);
    }
    return true;
}
}   // namespace f4m_14136ace0

// @f4 0x14136aec0
namespace f4m_14136aec0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ContextSave_FUN_14136aec0
{
	explicit ContextSave_FUN_14136aec0(uint32_t a_context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = old; }
	uint32_t old;
};

struct SlotValue
{
	union
	{
		void* data;
		uint32_t count;
	};
	void* extra;
};

struct SlotArray
{
	SlotValue slots[6];
};

struct SlotTarget
{
	void* unk00;
	SlotArray* slots;
};

struct SlotSource
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	uint32_t slotCount;
};

extern SlotValue DAT_145a69250;
extern uint32_t DAT_145a69260;
extern "C" void DAT_142bd23c0();

void FUN_142936bcc(void (*func)());
void FUN_140551440(SlotTarget* target, uint32_t count);
void FUN_14136bfc0(SlotSource* source, void* a, void* b, SlotArray* slots);
void FUN_1426f0fb0(SlotValue* dest, const SlotValue* src);

static const SlotValue& EmptySlot()
{
	if (!(DAT_145a69260 & 1))
	{
		DAT_145a69260 |= 1;
		DAT_145a69250.data = 0;
		DAT_145a69250.count = 0;
		DAT_145a69250.extra = 0;
		FUN_142936bcc(DAT_142bd23c0);
	}
	return DAT_145a69250;
}

bool FUN_14136aec0(SlotSource* source, SlotTarget* target)
{
	ContextSave_FUN_14136aec0 save(0x12);
	FUN_140551440(target, source->slotCount);
	FUN_14136bfc0(source, source->unk10, source->unk18, target->slots);
	if (source->slotCount > 1)
	{
		SlotArray* slots = target->slots;
		EmptySlot();
		SlotValue* dest = &slots->slots[1];
		FUN_1426f0fb0(dest, &DAT_145a69250);
	}
	if (source->slotCount > 2)
	{
		SlotArray* slots = target->slots;
		EmptySlot();
		SlotValue* dest = &slots->slots[2];
		FUN_1426f0fb0(dest, &DAT_145a69250);
	}
	if (source->slotCount > 3)
	{
		SlotArray* slots = target->slots;
		EmptySlot();
		SlotValue* dest = &slots->slots[3];
		FUN_1426f0fb0(dest, &DAT_145a69250);
	}
	if (source->slotCount > 4)
	{
		SlotArray* slots = target->slots;
		EmptySlot();
		SlotValue* dest = &slots->slots[4];
		FUN_1426f0fb0(dest, &DAT_145a69250);
	}
	if (source->slotCount > 5)
	{
		SlotArray* slots = target->slots;
		EmptySlot();
		SlotValue* dest = &slots->slots[5];
		FUN_1426f0fb0(dest, &DAT_145a69250);
	}
	save.Restore();
	return true;
}
}   // namespace f4m_14136aec0
