// src/f4staging/f4blk_141250000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x14125f560
namespace f4m_14125f560 {
enum COMPILER_NAME
{
    kDefaultCompiler = 0,
    kSystemWindowCompiler = 1
};

class ScriptCompiler;

class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};

struct ScriptVariableData
{
    unsigned int uiID;      // meaning reasoned
    float fValue;           // +0x04
};

struct ScriptVariable
{
    ScriptVariableData* pData;
};

class ScriptLocals
{
public:
    unsigned char pad00[0x18];
    ScriptVariable* pFirstVariable;   // +0x18
};

class Script
{
public:
    bool RunPartialScript(COMPILER_NAME aeCompiler, TESObjectREFR* apThisObj, ScriptLocals* apLocals);
    bool CompileAndRun(ScriptCompiler* apCompiler, COMPILER_NAME aeCompiler, TESObjectREFR* apThisObj);

    unsigned char pad00[0x38];
    const char* pText;      // +0x38
    unsigned char pad40[0x40];
};

struct ConsoleScripts
{
    Script kRunScript;          // +0x00
    Script kConditionScript;    // +0x80
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

extern TESObjectREFR* DAT_1459d6fd0;    // PlayerCharacter singleton reference
extern ConsoleLog* DAT_1458e0ae0;       // BSTSingletonSDM<ConsoleLog>::pinstanceS
extern ScriptCompiler* DAT_145adb420;   // the console's script compiler
extern const char DAT_142d85e80[];      // "%s (%08X): %s"

// <lambda_059ee31355b11eccdb860613ab8860e8>
struct RunOnReferenceLambda
{
    BSContainer::ForEachResult FUN_14125f560(TESObjectREFR* apRef) const;

    ConsoleScripts& kScripts;
    ScriptLocals*& pLocals;
    const char* pCommandText;
};

// <lambda_059ee31355b11eccdb860613ab8860e8>::operator()
BSContainer::ForEachResult RunOnReferenceLambda::FUN_14125f560(TESObjectREFR* apRef) const
{
    if (apRef != DAT_1459d6fd0)
    {
        Script& kCondition = kScripts.kConditionScript;
        if (kCondition.pText && (unsigned int)strlen(kCondition.pText))
        {
            if (!kCondition.RunPartialScript(kDefaultCompiler, apRef, pLocals))
                return BSContainer::kContinue;
            ScriptVariable* pVariable = pLocals->pFirstVariable;
            if (!pVariable || !pVariable->pData || pVariable->pData->fValue <= 0.0f)
                return BSContainer::kContinue;
        }
        unsigned int uiFormID = apRef->iFormID;
        ConsoleLog* pLog = DAT_1458e0ae0;
        pLog->PrintLine(DAT_142d85e80, apRef->GetFormEditorID(), uiFormID, pCommandText);
        kScripts.kRunScript.CompileAndRun(DAT_145adb420, kSystemWindowCompiler, apRef);
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_14125f560

// @f4 0x14125f680
namespace f4m_14125f680 {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

extern const char DAT_142c4bb83[];
extern const char DAT_142ca0300[];

class TESForm {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual const char* GetFullName();

    uint8_t unk08[0xc];
    uint32_t formID;
};

struct NameList;
void FUN_14006e150(NameList* list, const char* text);

struct FormNameCollector {
    uint32_t FUN_14125f680(TESForm* form);

    bool* first;
    NameList* names;
};

// Appends "name (id)" to the list, separating entries after the first.
uint32_t FormNameCollector::FUN_14125f680(TESForm* form) {
    if (form) {
        uint32_t formID = form->formID;
        const char* name = form->GetFullName();
        char buffer[0x104];
        FormatTextBuffer(buffer, sizeof(buffer), "%s%s (%08X)", *first ? DAT_142c4bb83 : DAT_142ca0300, name, formID);
        FUN_14006e150(names, buffer);
        *first = false;
    }
    return 1;
}
}   // namespace f4m_14125f680

// @f4 0x14125f710
namespace f4m_14125f710 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x1a];
    unsigned char m1a;
    uint8_t pad1b[0x5];
    unsigned char m20;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8;
};

extern "C" void FUN_14000ab60(void*, void*);

unsigned char FUN_14125f710(void* apArg1, void* apArg2, void* apArg3)
{
    Object* tmp;
    Object2* sub;
    long result2;
    tmp = 0;
    FUN_14000ab60(apArg2, &tmp);
    unsigned char value3;
    if (tmp != 0)
    {
        if ((tmp->m1a == 0x41 ? tmp : 0) == 0)
        {
            goto L_35;
        }
        value3 = 0;
    }
    else
    {
        L_35: ;
        value3 = 1;
    }
    if (tmp != 0)
    {
        sub = (Object2*)&tmp->m20;
        result2 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result2 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
    }
    return value3;
}
}   // namespace f4m_14125f710

// @f4 0x14125f780
namespace f4m_14125f780 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x1a];
    unsigned char m1a;
    uint8_t pad1b[0x5];
    unsigned char m20;
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

void FUN_14000ab60(void*, void*);

unsigned char FUN_14125f780(void* apArg1, void* apArg2)
{
    Object* tmp;
    Object2* sub;
    long result2;
    void* result3;
    tmp = 0;
    FUN_14000ab60(apArg1, &tmp);
    unsigned char value3;
    if (tmp != 0)
    {
        if ((tmp->m1a == 0x41 ? tmp : 0) == 0)
        {
            goto L_32;
        }
        value3 = 0;
    }
    else
    {
        L_32: ;
        value3 = 1;
    }
    if (tmp != 0)
    {
        sub = (Object2*)&tmp->m20;
        result2 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result2 - 1) & 0x3ff) == 0)
        {
            result3 = sub->vf1();
        }
    }
    return value3;
}
}   // namespace f4m_14125f780

// @f4 0x14125f810
namespace f4m_14125f810 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14125f810(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14125f810

// @f4 0x14125f890
namespace f4m_14125f890 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14125f890(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14125f890

// @f4 0x14125f920
namespace f4m_14125f920 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14125f920(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14125f920

// @f4 0x14125f970
namespace f4m_14125f970 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14125f970(ManagedObject* const& object)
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
}   // namespace f4m_14125f970

// @f4 0x14125f9f0
namespace f4m_14125f9f0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14125f9f0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14125f9f0

// @f4 0x14125fa10
namespace f4m_14125fa10 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_14125fa10(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14125fa10

// @f4 0x14125fac0
namespace f4m_14125fac0 {
struct EntryFilter14125fac0 { const uint8_t* acceptedType; void** receiver; };
void FUN_140011500(void* receiver, const void* const* entry);

int FUN_14125fac0(const EntryFilter14125fac0* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        FUN_140011500(*self->receiver, entry);
    }
    return 1;
}
}   // namespace f4m_14125fac0

// @f4 0x14125fb00
namespace f4m_14125fb00 {
void FUN_1400115b0(void* apArg1);

int FUN_14125fb00(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_14125fb00

// @f4 0x14125fb40
namespace f4m_14125fb40 {
struct Form_14125fb40
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_14125fb40
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_14125fb40** form);

struct Functor_14125fb40
{
    const uint8_t* formType;
    Collector_14125fb40** collector;

    uint32_t operator()(Form_14125fb40** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_14125fb40(Functor_14125fb40* self, Form_14125fb40** form)
{
    return (*self)(form);
}
}   // namespace f4m_14125fb40

// @f4 0x14125fb80
namespace f4m_14125fb80 {
// src: PC_PDB_2019 0x14125fe00

namespace {
	struct ConsoleMacro {
		const char* pcName;
		void* unk08;
		void* unk10;
		void* unk18;
		void* unk20;
		void* unk28;
	};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { T* pData = static_cast<T*>(Allocator::data); return pData[aiIndex]; }
};

namespace BSTArrayInternal {
	void SwapElements(void* apFirst, void* apSecond, void* apTemp, uint32_t aiSize);
}

struct MacroNameFunctor {
	static const char* GetName(const ConsoleMacro& arMacro)
	{
		const char* pcName = arMacro.pcName;
		if (!pcName)
			pcName = "";
		return pcName;
	}

	int operator()(const ConsoleMacro& arLeft, const ConsoleMacro& arRight) const
	{
		return _stricmp(GetName(arLeft), GetName(arRight));
	}
};

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T kTemp;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot) > 0)
			--uiHigh;
		while (uiLow < uiHigh && arFunctor(arArray[uiLow], kPivot) <= 0)
			++uiLow;
		if (uiLow < uiHigh)
			BSTArrayInternal::SwapElements(&arArray[uiLow], &arArray[uiHigh], &kTemp, sizeof(T));
	}
	BSTArrayInternal::SwapElements(&arArray[aiLowIndex], &arArray[uiHigh], &kTemp, sizeof(T));
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<ConsoleMacro, MacroNameFunctor, BSTArrayHeapAllocator>(BSTArray<ConsoleMacro, BSTArrayHeapAllocator>&, const MacroNameFunctor&, unsigned int, unsigned int);
}   // namespace f4m_14125fb80

// @f4 0x14125fcc0
namespace f4m_14125fcc0 {
// src: PC_PDB_2019 0x14125fe00

namespace {
	struct ConsoleMacro {
		const char* pcName;
		void* unk08;
		void* unk10;
		void* unk18;
		void* unk20;
		void* unk28;
	};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { T* pData = static_cast<T*>(Allocator::data); return pData[aiIndex]; }
};

namespace BSTArrayInternal {
	void SwapElements(void* apFirst, void* apSecond, void* apTemp, uint32_t aiSize);
}

struct MacroNameFunctor {
	static const char* GetName(const ConsoleMacro& arMacro)
	{
		const char* pcName = arMacro.pcName;
		if (!pcName)
			pcName = "";
		return pcName;
	}

	int operator()(const ConsoleMacro& arLeft, const ConsoleMacro& arRight) const
	{
		return _stricmp(GetName(arLeft), GetName(arRight));
	}
};

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T kTemp;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot) > 0)
			--uiHigh;
		while (uiLow < uiHigh && arFunctor(arArray[uiLow], kPivot) <= 0)
			++uiLow;
		if (uiLow < uiHigh)
			BSTArrayInternal::SwapElements(&arArray[uiLow], &arArray[uiHigh], &kTemp, sizeof(T));
	}
	BSTArrayInternal::SwapElements(&arArray[aiLowIndex], &arArray[uiHigh], &kTemp, sizeof(T));
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<ConsoleMacro, MacroNameFunctor, BSTArrayHeapAllocator>(BSTArray<ConsoleMacro, BSTArrayHeapAllocator>&, const MacroNameFunctor&, unsigned int, unsigned int);
}   // namespace f4m_14125fcc0

// @f4 0x14125fe00
namespace f4m_14125fe00 {
// src: PC_PDB_2019 0x14125fe00

namespace {
	struct ConsoleMacro {
		const char* pcName;
		void* unk08;
		void* unk10;
		void* unk18;
		void* unk20;
		void* unk28;
	};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { T* pData = static_cast<T*>(Allocator::data); return pData[aiIndex]; }
};

namespace BSTArrayInternal {
	void SwapElements(void* apFirst, void* apSecond, void* apTemp, uint32_t aiSize);
}

struct MacroNameFunctor {
	static const char* GetName(const ConsoleMacro& arMacro)
	{
		const char* pcName = arMacro.pcName;
		if (!pcName)
			pcName = "";
		return pcName;
	}

	int operator()(const ConsoleMacro& arLeft, const ConsoleMacro& arRight) const
	{
		return _stricmp(GetName(arLeft), GetName(arRight));
	}
};

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T kTemp;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot) > 0)
			--uiHigh;
		while (uiLow < uiHigh && arFunctor(arArray[uiLow], kPivot) <= 0)
			++uiLow;
		if (uiLow < uiHigh)
			BSTArrayInternal::SwapElements(&arArray[uiLow], &arArray[uiHigh], &kTemp, sizeof(T));
	}
	BSTArrayInternal::SwapElements(&arArray[aiLowIndex], &arArray[uiHigh], &kTemp, sizeof(T));
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<ConsoleMacro, MacroNameFunctor, BSTArrayHeapAllocator>(BSTArray<ConsoleMacro, BSTArrayHeapAllocator>&, const MacroNameFunctor&, unsigned int, unsigned int);
}   // namespace f4m_14125fe00

// @f4 0x14125ff40
namespace f4m_14125ff40 {
// src: PC_PDB_2019 0x14125ff40

namespace {
	struct ConsoleMacro {
		const char* pcName;
		void* unk08;
		void* unk10;
		void* unk18;
		void* unk20;
		void* unk28;
	};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { T* pData = static_cast<T*>(Allocator::data); return pData[aiIndex]; }
};

namespace BSTArrayInternal {
	void SwapElements(void* apFirst, void* apSecond, void* apTemp, uint32_t aiSize);
}

struct MacroNameFunctor {
	static const char* GetName(const ConsoleMacro& arMacro)
	{
		const char* pcName = arMacro.pcName;
		if (!pcName)
			pcName = "";
		return pcName;
	}

	int operator()(const ConsoleMacro& arLeft, const ConsoleMacro& arRight) const
	{
		return _stricmp(GetName(arLeft), GetName(arRight));
	}
};

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T kTemp;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot) > 0)
			--uiHigh;
		while (uiLow < uiHigh && arFunctor(arArray[uiLow], kPivot) <= 0)
			++uiLow;
		if (uiLow < uiHigh)
			BSTArrayInternal::SwapElements(&arArray[uiLow], &arArray[uiHigh], &kTemp, sizeof(T));
	}
	BSTArrayInternal::SwapElements(&arArray[aiLowIndex], &arArray[uiHigh], &kTemp, sizeof(T));
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<ConsoleMacro, MacroNameFunctor, BSTArrayHeapAllocator>(BSTArray<ConsoleMacro, BSTArrayHeapAllocator>&, const MacroNameFunctor&, unsigned int, unsigned int);
}   // namespace f4m_14125ff40
