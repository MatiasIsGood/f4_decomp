// src/f4staging/f4blk_141370000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include <functional>
#include <utility>

// @f4 0x141378650
namespace f4m_141378650 {
class TESObjectREFR;

// BSTArrayBase constructor and destructor (not declared in BSTArray.h yet; called as free functions on the base).
void FUN_141b10d00(BSTArrayBase* apBase);
void FUN_141b10fc0(BSTArrayBase* apBase);

namespace BSScript {
class IVirtualMachine;

// The type of a script value.
class TypeInfo {
public:
    uint64_t uiRawType;
};

class Variable {
public:
    Variable& operator=(const Variable& arRHS)
    {
        Assign(arRHS);
        return *this;
    }

    // Moves by swapping, so the temporary releases what this held.
    Variable& operator=(Variable&& arRHS)
    {
        std::swap(arRHS.kType, kType);
        std::swap(arRHS.kValue, kValue);
        return *this;
    }

    ~Variable() { Cleanup(); }

private:
    void Cleanup();
    void Assign(const Variable& arRHS);

    TypeInfo kType;
    uint64_t kValue;   // the value union
};

}

// BSScript::Internal::CreateVarFromValue<TESObjectREFR> (not bound in the symbol map).
BSScript::Variable FUN_141379180(TESObjectREFR* apValue, BSScript::IVirtualMachine& arVM);

// The scrap-heap block of a BSScrapArray.  src: symbol map (BSScrapArrayAllocator::Deallocate)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(0), data(0), capacity(0) {}
    void Deallocate();

    void* pScrapHeap;   // guessed name
    void* data;
    uint32_t capacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() { FUN_141b10d00(this); }
    ~BSTArray()
    {
        if (this->data) {
            DestructItems(0, size);
            this->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    bool SetSize(uint32_t auiSize);

    void DestructItems(uint32_t auiIndex, uint32_t auiCount)
    {
        T* pEntry = static_cast<T*>(this->data) + auiIndex;
        for (uint32_t i = 0; i < auiCount; ++i) {
            pEntry->~T();
            ++pEntry;
        }
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

// Sets the thread's memory context for its scope and restores the previous one (name is a guess).
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

typedef std::function<bool (BSScrapArray<BSScript::Variable>&)> ArgumentFunctor;

// What the closure refers to (layout from this function only; the first two members are not read here).
struct RefEventArguments {
    uint64_t uiUnknown00;               // meaning unknown
    uint64_t uiUnknown08;               // meaning unknown
    const ArgumentFunctor* pArgFunctor; // fills the event's own arguments
    TESObjectREFR* pRef;                // passed as the first argument
    BSScript::IVirtualMachine* pVM;
};

// The closure of a lambda in BGSGameVM.cpp: it puts the reference first, then the functor's arguments.
struct RefEventArgumentLambda {
    bool operator()(BSScrapArray<BSScript::Variable>& arArgs) const;

    const RefEventArguments& rArguments;
};

// src: PC_PDB_2019 0x141378650 (<lambda_070e0ad789e821c749ce9775d354103d>::operator(); closure type named here)
bool RefEventArgumentLambda::operator()(BSScrapArray<BSScript::Variable>& arArgs) const
{
    MemoryContextScope context(0x12);
    BSScrapArray<BSScript::Variable> eventArgsA;
    const bool bResult = (*rArguments.pArgFunctor)(eventArgsA);
    if (bResult) {
        arArgs.SetSize(eventArgsA.size + 1);
        {
            BSScript::Variable refVar = FUN_141379180(rArguments.pRef, *rArguments.pVM);
            arArgs[0] = std::move(refVar);
        }
        for (uint32_t i = 0; i < eventArgsA.size; ++i) {
            arArgs[i + 1] = eventArgsA[i];
        }
    }
    return bResult;
}
}   // namespace f4m_141378650

// @f4 0x1413789b0
namespace f4m_1413789b0 {
class BSFixedString
{
public:
	BSFixedString();
	~BSFixedString();
	BSFixedString& operator=(const char* apString);

	unsigned int QLength() const;
	const char* QString() const;

	const char* pData;
};

class FixedLengthMemoryManagementPol;

template <class CharT, int MAX_LENGTH, class MemoryPolicy>
class BSStringT
{
public:
	BSStringT() : pString(0), usLength(0), usMaxLength(0) {}
	~BSStringT() { pString = 0; }

	int SPrintF(const char* apFormat, ...);

	operator const CharT*() const { return pString ? pString : ""; }

	CharT Buffer[MAX_LENGTH];
	CharT* pString;
	unsigned short usLength;
	unsigned short usMaxLength;
};

namespace BSScript
{
	class IObjectHandlePolicy
	{
	public:
		virtual ~IObjectHandlePolicy();
		virtual void Unk08();
		virtual void Unk10();
		virtual void Unk18();
		virtual void Unk20();
		virtual void Unk28();
		virtual void Unk30();
		virtual void Unk38();
		virtual void Unk40();
		virtual void Unk48();
		virtual void Unk50();
		virtual void Unk58();
		virtual void Unk60();
		virtual void Unk68();
		virtual void Unk70();
		virtual void ConvertHandleToString(unsigned __int64 aHandle, BSFixedString& arString) const;
	};

	class VirtualMachine
	{
	public:
		unsigned char pad00[0x1e0];
		IObjectHandlePolicy HandlePolicy;
	};
}

// A closure that builds the heading for an event-registration dump: which object, and which script on it (all
// scripts when no name was given).
struct EventRegistrationHeadingLambda
{
	void FUN_1413789b0(BSFixedString& arHeading) const;

	unsigned __int64 hObject;
	BSFixedString sScriptName;
	BSScript::VirtualMachine* pVM;
};

void EventRegistrationHeadingLambda::FUN_1413789b0(BSFixedString& arHeading) const
{
	BSFixedString objectName;
	pVM->HandlePolicy.ConvertHandleToString(hObject, objectName);
	BSStringT<char, 1024, FixedLengthMemoryManagementPol> heading;
	if (sScriptName.QLength() == 0)
	{
		heading.SPrintF("Event registrations for all scripts on %s:", objectName.QString());
	}
	else
	{
		heading.SPrintF("Event registrations for [%s <%s>]:", sScriptName.QString(), objectName.QString());
	}
	arHeading = heading;
}
}   // namespace f4m_1413789b0
