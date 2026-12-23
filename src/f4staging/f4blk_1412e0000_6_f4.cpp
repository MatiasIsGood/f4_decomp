// src/f4staging/f4blk_1412e0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x1412e6140
namespace f4m_1412e6140 {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

class HandleManager;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    Handle m_handle;

    BSPointerHandle() {
        m_handle.m_handle = 0;
    }
};

template <class T>
class NiPointer {
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject) {
        if (m_pObject != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

struct HandleEntry {
    uint32_t uiFlags;
    uint32_t uiPad;
    BSHandleRefObject* pObject;
};

extern HandleEntry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arspObject) {
        uint32_t uiHandle = arHandle.m_handle.m_handle;
        if (uiHandle != 0) {
            uint32_t uiIndex = uiHandle & 0x1FFFFF;
            uint32_t uiAge = uiHandle & 0x3E00000;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            BSHandleRefObject* pObj = rEntry.pObject;
            arspObject = pObj ? static_cast<T*>(pObj) : 0;
            uint32_t uiEntryFlags = rEntry.uiFlags;
            if ((uiEntryFlags & 0x04000000) && (uiEntryFlags & 0x3E00000) == uiAge) {
                if ((static_cast<uint32_t>(arspObject.m_pObject->m_uiRefCount) >> 11) == uiIndex) {
                    return arspObject != 0;
                }
            }
            arspObject = 0;
            return arspObject != 0;
        }
        arspObject = 0;
        return arspObject != 0;
    }
};

class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR> {
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR>& arHandle) {
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arHandle, *this);
    }
};

class ExtraDataList {
public:
    BSPointerHandle<TESObjectREFR> GetOriginalReferenceHandle() const;
    void GetUniqueID(uint16_t& arusUniqueID, uint32_t& aruiOwnerFormID) const;
};


namespace GameScript {
namespace {

struct FindUniqueIDVisitor {
    TESObjectREFR* pRefr;
    BSContainer::ForEachResult eResult;
    uint16_t usUniqueID;

    BSContainer::ForEachResult operator()(const ExtraDataList* apExtra) {
        BSPointerHandleSmartPointer spRef(apExtra->GetOriginalReferenceHandle());
        if (spRef && spRef->iFormID == pRefr->iFormID) {
            uint32_t uiOwnerFormID = 0;
            apExtra->GetUniqueID(usUniqueID, uiOwnerFormID);
            eResult = BSContainer::kStop;
        }
        return eResult;
    }
};

}
}

class BGSInventoryItem {
public:
    struct Stack {
        uint64_t m_field00;
        uint64_t m_field08;
        Stack* pNextStack;
        ExtraDataList* pExtra;
    };

    TESBoundObject* pObject;
    Stack* spStackData;

    template <class Functor>
    BSContainer::ForEachResult ForEachExtraList(Functor& arFunctor) const;
};

// src: PC_PDB_2019 0x1412e6140
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachExtraList<GameScript::FindUniqueIDVisitor>(GameScript::FindUniqueIDVisitor& arFunctor) const {
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    Stack* pStack = spStackData;
    while (eResult == BSContainer::kContinue && pStack) {
        eResult = arFunctor(pStack->pExtra);
        pStack = pStack->pNextStack;
    }
    return eResult;
}
}   // namespace f4m_1412e6140

// @f4 0x1412e6200
namespace f4m_1412e6200 {
struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void FUN_141b10930(Lock* lock);
void FUN_141b10bf0(Lock* lock);
void FUN_1412e5c10(Inner* target, void* value);
Manager* FUN_1404011f0();
void* FUN_1401a5f80();
void FUN_1412e5e50(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        FUN_141b10930(lock);
    }
    ~LockHold() {
        if (lock) FUN_141b10bf0(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void FUN_1412e6200(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        FUN_1412e5c10(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = FUN_1404011f0();
        if (manager) {
            Pair pair;
            pair.first = FUN_1401a5f80();
            pair.second = value;
            FUN_1412e5e50(manager, &pair);
        }
    }
}
}   // namespace f4m_1412e6200

// @f4 0x1412e6290
namespace f4m_1412e6290 {
struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void FUN_141b10930(Lock* lock);
void FUN_141b10bf0(Lock* lock);
void FUN_1412e5d40(Inner* target, void* value);
Manager* FUN_1404011f0();
void* FUN_1401a5f80();
void FUN_1412e5f60(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        FUN_141b10930(lock);
    }
    ~LockHold() {
        if (lock) FUN_141b10bf0(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void FUN_1412e6290(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        FUN_1412e5d40(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = FUN_1404011f0();
        if (manager) {
            Pair pair;
            pair.first = FUN_1401a5f80();
            pair.second = value;
            FUN_1412e5f60(manager, &pair);
        }
    }
}
}   // namespace f4m_1412e6290

// @f4 0x1412e6fb0
namespace f4m_1412e6fb0 {
namespace BSContainer
{
	enum ForEachResult
	{
		kStop = 0,
		kContinue = 1
	};
}

class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void DecRefCount()
	{
		if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
		{
			DeleteThis();
		}
	}

	volatile long m_uiRefCount;
};

class TESForm
{
public:
	virtual ~TESForm();

	unsigned char pad08[0x20 - 8];
};

class TESObjectREFR : public TESForm, public NiRefObject
{
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* apObject = 0) : m_pObject(apObject) {}
	~NiPointer()
	{
		if (m_pObject)
		{
			m_pObject->DecRefCount();
		}
	}
	operator T*() const { return m_pObject; }

	T* m_pObject;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	unsigned int iHandle;
};

template <class T, class HANDLE = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle() {}
	BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle.Handle) {}

	HANDLE Handle;
};

class HandleManager;

template <class T, class MANAGER>
class BSPointerHandleManagerInterface
{
public:
	static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// Looks up a reference handle into a smart pointer (empty if the handle is stale).
struct RefLookup
{
	explicit RefLookup(const BSPointerHandle<TESObjectREFR>& arHandle)
	{
		BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arHandle, spRef);
	}

	NiPointer<TESObjectREFR> spRef;
};

class ExtraDataList
{
public:
	void GetUniqueID(unsigned short& arusInventoryID, unsigned int& aruiContainerID) const;
	BSPointerHandle<TESObjectREFR> GetOriginalReferenceHandle() const;
};

namespace GameScript
{
	namespace
	{
		struct FindRefrObjVisitor
		{
			BSContainer::ForEachResult operator()(const ExtraDataList& arExtra);

			TESObjectREFR* pRef;
			BSContainer::ForEachResult eResult;
			unsigned short usInventoryID;
		};

		// src: PC_PDB_2019 0x1412e6fb0
		BSContainer::ForEachResult FindRefrObjVisitor::operator()(const ExtraDataList& arExtra)
		{
			unsigned short usinventoryID = 0;
			unsigned int uicontainerID = 0;
			arExtra.GetUniqueID(usinventoryID, uicontainerID);
			if (usinventoryID == usInventoryID)
			{
				RefLookup spref(arExtra.GetOriginalReferenceHandle());
				eResult = BSContainer::kStop;
				pRef = spref.spRef;
			}
			return eResult;
		}
	}

}
}   // namespace f4m_1412e6fb0
