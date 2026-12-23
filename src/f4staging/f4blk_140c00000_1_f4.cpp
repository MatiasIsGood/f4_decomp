// src/f4staging/f4blk_140c00000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "BSScript_IVirtualMachine.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "NiPointer.h"
#include <memory>
#include <intrin.h>

// @f4 0x140c011c0
namespace f4m_140c011c0 {
class GFxObjectInterface;

class GFxValue {
public:
    GFxValue() throw() {}
    ~GFxValue() throw();
    GFxValue& Storage() throw() { return *this; }

private:
    GFxObjectInterface* interface;
    uint32_t type;
    bool IsManaged() const { return (type >> 6) & 1; }
    void* object;
};

void FUN_1420b9c80(GFxObjectInterface*, GFxValue*, void*) throw();

inline GFxValue::~GFxValue() throw() {
    if (IsManaged())
        FUN_1420b9c80(interface, this, object);
}

GFxValue* FUN_1420f0dc0(GFxValue*, GFxValue&, const char*) throw();

class __declspec(novtable) BSGFxDisplayObject {
public:
    virtual void UpdateDisplay() = 0;
protected:
    GFxValue value;
    unsigned char displayState[0x30];
};

struct ApplyColorUpdateEvent;

template <class Event>
class __declspec(novtable) BSTEventSink {
public:
    virtual void ProcessEvent() = 0;
};

class BSGFxShaderFXTarget_FUN_1420f1770;

struct DisplayChildren {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;

    void Add(BSGFxShaderFXTarget_FUN_1420f1770* display) {
        const uint32_t capacity = allocator.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocate(&allocator);
        const uint32_t index = entries.AddUninitialized(allocate, capacity, sizeof(display));
        BSGFxShaderFXTarget_FUN_1420f1770** data =
            static_cast<BSGFxShaderFXTarget_FUN_1420f1770**>(allocator.data);
        BSGFxShaderFXTarget_FUN_1420f1770** slot = data + index;
        if (slot)
            *slot = display;
    }
};

class __declspec(novtable) BSGFxShaderFXTarget_FUN_1420f1770
    : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    BSGFxShaderFXTarget_FUN_1420f1770(const GFxValue&) throw();

    virtual void UpdateDisplay();
    virtual void ProcessEvent();

protected:
    unsigned char effects[0x38];
    DisplayChildren children;
    void* effectOwner;
};


void FUN_1420f1c20(BSGFxShaderFXTarget_FUN_1420f1770*, unsigned, float);
extern const float DAT_142c48d60;

extern const char DAT_142d29f50[], DAT_142d29f68[], DAT_142d29f78[], DAT_142d29f90[];

namespace Workshop_CaravanMenu {
class FXWorkshopCaravanMenu : public BSGFxShaderFXTarget_FUN_1420f1770 { // src: named vtables
public:
    FXWorkshopCaravanMenu(const GFxValue& parent);
    virtual void UpdateDisplay();
    virtual void ProcessEvent();

private:
    BSGFxShaderFXTarget_FUN_1420f1770 firstDisplay;
    BSGFxShaderFXTarget_FUN_1420f1770 secondDisplay;
    BSGFxShaderFXTarget_FUN_1420f1770 thirdDisplay;
    BSGFxShaderFXTarget_FUN_1420f1770 fourthDisplay;
};

FXWorkshopCaravanMenu::FXWorkshopCaravanMenu(const GFxValue& parent)
    : BSGFxShaderFXTarget_FUN_1420f1770(parent),
      firstDisplay(*FUN_1420f0dc0(&value, GFxValue().Storage(), DAT_142d29f50)),
      secondDisplay(*FUN_1420f0dc0(&value, GFxValue().Storage(), DAT_142d29f68)),
      thirdDisplay(*FUN_1420f0dc0(&value, GFxValue().Storage(), DAT_142d29f78)),
      fourthDisplay(*FUN_1420f0dc0(&value, GFxValue().Storage(), DAT_142d29f90)) {
    FUN_1420f1c20(&firstDisplay, 1, DAT_142c48d60);
    children.Add(&firstDisplay);
    children.Add(&secondDisplay);
    children.Add(&thirdDisplay);
    children.Add(&fourthDisplay);
}
}
}   // namespace f4m_140c011c0

// @f4 0x140c01480
namespace f4m_140c01480 {
class BGSKeyword;
class BGSLocation;
class BGSListForm;
class TESObjectREFR;

enum UI_MESSAGE_TYPE
{
	UI_MESSAGE_SHOW = 1,
};

template <class T, int N>
class DynamicMemoryManagementPol
{
};

extern const char DAT_142c4bb83[];   // the empty string

template <class T, int N, template <class, int> class P>
class BSStringT : public P<T, N>
{
public:
	BSStringT() : pString(0), sLen(0), sMaxLen(0) {}

	bool Set(const char* apString, uint64_t auiLength);
	const char* c_str() const { return pString ? pString : DAT_142c4bb83; }
	BSStringT& operator=(const BSStringT& arOther)
	{
		Set(arOther.c_str(), 0);
		return *this;
	}

	char* pString;
	unsigned short sLen;
	unsigned short sMaxLen;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, template <class> class TRefCount>
class BSTSmartPointer
{
public:
	BSTSmartPointer() : pObject(0) {}
	const BSTSmartPointer& operator=(T* apObject);

	T* pObject;
};

// The message every menu receives; the queue owns it once it has been added.
class UIMessage
{
public:
	virtual ~UIMessage();

	static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
	static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

	void SetMenuAndType(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType);

	uint64_t uiMenuName;       // 0x08: the menu's BSFixedString, written by SetMenuAndType only
	UI_MESSAGE_TYPE eType;     // 0x10

protected:
	UIMessage();
};

class IUIMessageData : public UIMessage
{
};

namespace nsWS_Caravan
{
	class MessageData : public IUIMessageData
	{
	public:
		MessageData() { Clear(); }
		void Clear();

		BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;            // 0x18
		const BGSKeyword* pResultKeyword;                                                // 0x20
		const BGSListForm* pIncludeList;                                                 // 0x28
		const BGSListForm* pExcludeList;                                                 // 0x30
		const BGSLocation* pHighlightLoc;                                                // 0x38
		BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> spVM; // 0x40
		unsigned int uiScriptStackID;                                                    // 0x48
		BSStringT<char, -1, DynamicMemoryManagementPol> strConfirmMessage;               // 0x50
		bool bExcludeZeroPopulation;                                                     // 0x60
		bool bOnlyOwnedWorkshops;                                                        // 0x61
		bool bTurnOffHeader;                                                             // 0x62
		bool bOnlyPotentialVassalSettlements;                                            // 0x63
		bool bDisableReservedByQuests;                                                   // 0x64
	};

	bool ShowMenu(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahRef, const BGSKeyword* apResultKeyword,
		const BSStringT<char, -1, DynamicMemoryManagementPol>& astrConfirmMessage, const BGSLocation* apHighlightLoc,
		const BGSListForm* apIncludeList, const BGSListForm* apExcludeList, bool abExcludeZeroPopulation,
		bool abOnlyOwnedWorkshops, bool abTurnOffHeader, bool abOnlyPotentialVassalSettlements,
		bool abDisableReservedByQuests, BSScript::IVirtualMachine* apVM, unsigned int auiScriptStackID);
}

class UI
{
public:
	bool GetMenuOpen(const BSFixedString& arMenuName);
};

// Room for N bytes of items in the array itself, on the heap once they no longer fit.
template <int N>
class BSTSmallArrayHeapAllocator
{
public:
	void* QBuffer() { return uiLocal ? static_cast<void*>(Buffer.cLocal) : Buffer.pHeap; }

	uint32_t uiCapacity : 31;
	uint32_t uiLocal : 1;
	union
	{
		void* pHeap;
		char cLocal[N];
	} Buffer;
};

template <class T, int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<N * sizeof(T)>, public BSTArrayBase
{
	typedef BSTSmallArrayHeapAllocator<N * sizeof(T)> Allocator;

public:
	void Add(T&& arItem)
	{
		BSTArrayAllocatorFunctor<Allocator> functor(this);
		const uint32_t uiIndex = AddUninitialized(functor, this->uiCapacity, sizeof(T));
		::new (static_cast<T*>(this->QBuffer()) + uiIndex) T(std::move(arItem));
	}
};

class UIMessageQueue
{
public:
	// src: PC_PDB_2019 0x140c032a0
	template <class T>
	void AddMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, std::unique_ptr<T>& arpData)
	{
		BSAutoLock<BSSpinLock> lock(MessageLock);
		arpData->SetMenuAndType(arMenuName, aeType);
		MessagesA.Add(std::unique_ptr<UIMessage>(std::move(arpData)));
	}

	uint64_t uiUnknown0;                                   // 0x000
	BSTSmallArray<std::unique_ptr<UIMessage>, 64> MessagesA;  // 0x008
	BSSpinLock MessageLock;                                // 0x218
};

class UIMessageDataFactory
{
public:
	// src: PC_PDB_2019 0x140c03390
	template <class T>
	static std::unique_ptr<T> CreateT()
	{
		return std::unique_ptr<T>(new T);
	}
};

namespace InterfaceStrings
{
	const BSFixedString& QWorkshop_CaravanMenu();
}

extern NiPointer<Actor> DAT_145aa4388;   // the player
extern UI* DAT_1458d0898;
extern UIMessageQueue* DAT_1458d0ac8;
extern __declspec(thread) int DAT_146a8c9c0;   // this thread's memory context

enum { MC_UI_MESSAGE = 0x42 };

// Switches the memory context until the end of the scope.
struct AutoMemContext
{
	explicit AutoMemContext(int aiContext) : iOldContext(DAT_146a8c9c0) { DAT_146a8c9c0 = aiContext; }
	~AutoMemContext() { DAT_146a8c9c0 = iOldContext; }

	int iOldContext;
};

static inline bool IsPlayerDead()
{
	return DAT_145aa4388 && (DAT_145aa4388->nLifeState == 1 || DAT_145aa4388->nLifeState == 2);
}

// src: PC_PDB_2019 0x140c01480
bool nsWS_Caravan::ShowMenu(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahRef, const BGSKeyword* apResultKeyword,
	const BSStringT<char, -1, DynamicMemoryManagementPol>& astrConfirmMessage, const BGSLocation* apHighlightLoc,
	const BGSListForm* apIncludeList, const BGSListForm* apExcludeList, bool abExcludeZeroPopulation,
	bool abOnlyOwnedWorkshops, bool abTurnOffHeader, bool abOnlyPotentialVassalSettlements,
	bool abDisableReservedByQuests, BSScript::IVirtualMachine* apVM, unsigned int auiScriptStackID)
{
	AutoMemContext context(MC_UI_MESSAGE);
	bool bShown = false;
	if (!IsPlayerDead() && DAT_1458d0ac8)
	{
		UI* pUI = DAT_1458d0898;
		if (pUI && !pUI->GetMenuOpen(InterfaceStrings::QWorkshop_CaravanMenu()))
		{
			std::unique_ptr<MessageData> pdata = UIMessageDataFactory::CreateT<MessageData>();
			pdata->hRef = ahRef;
			pdata->pResultKeyword = apResultKeyword;
			pdata->pIncludeList = apIncludeList;
			pdata->pExcludeList = apExcludeList;
			pdata->strConfirmMessage = astrConfirmMessage;
			pdata->spVM = apVM;
			pdata->uiScriptStackID = auiScriptStackID;
			pdata->pHighlightLoc = apHighlightLoc;
			pdata->bExcludeZeroPopulation = abExcludeZeroPopulation;
			pdata->bOnlyOwnedWorkshops = abOnlyOwnedWorkshops;
			pdata->bTurnOffHeader = abTurnOffHeader;
			pdata->bOnlyPotentialVassalSettlements = abOnlyPotentialVassalSettlements;
			pdata->bDisableReservedByQuests = abDisableReservedByQuests;

			UIMessageQueue* pQueue = DAT_1458d0ac8;
			pQueue->AddMessage(InterfaceStrings::QWorkshop_CaravanMenu(), UI_MESSAGE_SHOW, pdata);
			bShown = true;
		}
	}
	return bShown;
}
}   // namespace f4m_140c01480

// @f4 0x140c01630
namespace f4m_140c01630 {
class BSFixedString;
class TESObjectREFR;
class BGSKeyword;
class BGSLocation;
class BGSListForm;

// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted
{
public:
	volatile unsigned int uiRefCount;
};

namespace BSScript
{
	// src: PC_PDB_2019 (IVirtualMachine : BSIntrusiveRefCounted at +8)
	class IVirtualMachine : public BSIntrusiveRefCounted
	{
	public:
		virtual ~IVirtualMachine();
	};
}

extern uint32_t DAT_1438cce04;   // invalid handle

template <int A, int B>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle() : iHandle(DAT_1438cce04) {}
	BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arOther) { iHandle = arOther.iHandle; return *this; }

	uint32_t iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
};

extern const char DAT_142c4bb83[];   // ""

extern char DAT_1438cc980[];          // MemoryManager buffer
extern unsigned int DAT_1438cce00;    // MemoryManager init fence

// MemoryManager::UpdateInitState(char*, unsigned int*), protected static in the game.
void FUN_141b0f450(char* apBuffer, unsigned int* apFence);

inline MemoryManager& GetMemoryManager_140c01630()
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
	return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

template <class T, int N>
class DynamicMemoryManagementPol
{
};

template <class T, int N, template <class, int> class P>
class BSStringT : public P<T, N>
{
public:
	BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
	~BSStringT()
	{
		char* p = pString;
		if (p)
		{
			GetMemoryManager_140c01630().Deallocate(p, false);
			pString = 0;
		}
	}
	bool Set(const char* apString, unsigned __int64 auiLength);
	const char* c_str() const { return pString ? pString : DAT_142c4bb83; }
	BSStringT& operator=(const BSStringT& arOther) { Set(arOther.c_str(), 0); return *this; }
	BSStringT& operator=(const char* apString) { Set(apString, 0); return *this; }

	char* pString;
	unsigned short sLen;
	unsigned short sMaxLen;
};


struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	BSTSmartPointer() : pObject(0) {}
	~BSTSmartPointer()
	{
		T* p = pObject;
		if (p && _InterlockedDecrement((long*)&p->uiRefCount) == 0)
			delete p;
	}
	void Release()
	{
		T* p = pObject;
		if (p)
		{
			pObject = 0;
			if (_InterlockedDecrement((long*)&p->uiRefCount) == 0)
				delete p;
		}
	}
	const BSTSmartPointer& operator=(T* apObject)
	{
		if (apObject != pObject)
		{
			T* pOld = pObject;
			if (apObject)
				_InterlockedIncrement((long*)&apObject->uiRefCount);
			pObject = apObject;
			if (pOld && _InterlockedDecrement((long*)&pOld->uiRefCount) == 0)
				delete pOld;
		}
		return *this;
	}

	T* pObject;
};

// src: PC_PDB_2019 (class UIMessage)
class UIMessage
{
public:
	virtual ~UIMessage();
protected:
	UIMessage();
public:
	char pad08[0x10];
};

// src: PC_PDB_2019 (class IUIMessageData : UIMessage)
class IUIMessageData : public UIMessage
{
public:
	virtual ~IUIMessageData() {}
};

namespace nsWS_Caravan
{
	// src: PC_PDB_2019 (nsWS_Caravan::MessageData)
	class MessageData : public IUIMessageData
	{
	public:
		MessageData() : pResultKeyword(0), pIncludeList(0)
		{
			pExcludeList = 0;
			Clear();
		}
		void Clear()
		{
			strConfirmMessage = DAT_142c4bb83;
			spVM.Release();
			uiScriptStackID = 0;
			pHighlightLoc = 0;
			bExcludeZeroPopulation = false;
			bOnlyOwnedWorkshops = true;
			bTurnOffHeader = false;
			bOnlyPotentialVassalSettlements = false;
		}

		BSPointerHandle<TESObjectREFR> hRef;                     // 18
		const BGSKeyword* pResultKeyword;                        // 20
		const BGSListForm* pIncludeList;                         // 28
		const BGSListForm* pExcludeList;                         // 30
		const BGSLocation* pHighlightLoc;                        // 38
		BSTSmartPointer<BSScript::IVirtualMachine> spVM;         // 40
		unsigned int uiScriptStackID;                            // 48
		BSStringT<char, -1, DynamicMemoryManagementPol> strConfirmMessage; // 50
		bool bExcludeZeroPopulation;                             // 60
		bool bOnlyOwnedWorkshops;                                // 61
		bool bTurnOffHeader;                                     // 62
		bool bOnlyPotentialVassalSettlements;                    // 63
		bool bDisableReservedByQuests;                           // 64
	};

	unsigned int CanShowMenu(const BSPointerHandle<TESObjectREFR>& ahRef, const BGSKeyword* apResultKeyword, const BSStringT<char, -1, DynamicMemoryManagementPol>& astrConfirmMessage, const BGSLocation* apHighlightLoc, const BGSListForm* apIncludeList, const BGSListForm* apExcludeList, bool abExcludeZeroPopulation, bool abOnlyOwnedWorkshops, bool abTurnOffHeader, bool abOnlyPotentialVassalSettlements, bool abDisableReservedByQuests, BSScript::IVirtualMachine* apVM, unsigned int auiScriptStackID);
}

// The game passes a lambda that captures count by reference (closure type
// <lambda_68481d895b0608c25fd6435dd0ff3933>, a unit-specific name), so the callee
// nsWS_Caravan::ForEachValidWorkshop<lambda> goes by its placeholder name.
struct CountWorkshops_140c01630
{
	unsigned int& count;
};
void FUN_140c03710(const nsWS_Caravan::MessageData& arData, CountWorkshops_140c01630 aFunc);

// src: PC_PDB_2019 0x140c01630
unsigned int nsWS_Caravan::CanShowMenu(const BSPointerHandle<TESObjectREFR>& ahRef, const BGSKeyword* apResultKeyword, const BSStringT<char, -1, DynamicMemoryManagementPol>& astrConfirmMessage, const BGSLocation* apHighlightLoc, const BGSListForm* apIncludeList, const BGSListForm* apExcludeList, bool abExcludeZeroPopulation, bool abOnlyOwnedWorkshops, bool abTurnOffHeader, bool abOnlyPotentialVassalSettlements, bool abDisableReservedByQuests, BSScript::IVirtualMachine* apVM, unsigned int auiScriptStackID)
{
	MessageData data;
	data.hRef = ahRef;
	data.pResultKeyword = apResultKeyword;
	data.pIncludeList = apIncludeList;
	data.pExcludeList = apExcludeList;
	data.strConfirmMessage = astrConfirmMessage;
	data.spVM = apVM;
	data.uiScriptStackID = auiScriptStackID;
	data.pHighlightLoc = apHighlightLoc;
	data.bExcludeZeroPopulation = abExcludeZeroPopulation;
	data.bOnlyOwnedWorkshops = abOnlyOwnedWorkshops;
	data.bTurnOffHeader = abTurnOffHeader;
	data.bOnlyPotentialVassalSettlements = abOnlyPotentialVassalSettlements;
	data.bDisableReservedByQuests = abDisableReservedByQuests;
	unsigned int count = 0;
	CountWorkshops_140c01630 kCounter = { count };
	FUN_140c03710(data, kCounter);
	return count;
}
}   // namespace f4m_140c01630
