// src/f4staging/f4blk_141410000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x14141f000
namespace f4m_14141f000 {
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
void FUN_14141f000(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace f4m_14141f000

// @f4 0x14141f090
namespace f4m_14141f090 {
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
void FUN_14141f090(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace f4m_14141f090

// @f4 0x14141f120
namespace f4m_14141f120 {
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

extern char DAT_142db0e08;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &DAT_142db0e08;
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
void FUN_14141f120(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace f4m_14141f120

// @f4 0x14141f410
namespace f4m_14141f410 {
// src: PC_PDB_2019 0x14141f410
// GameScript::(anonymous)::ReadExtraData<lambda>: runs a functor on the extra data of a script object, either the
// reference's own list or, for an item inside a container, the list of the matching inventory stack.

// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;            // 00
    volatile uint32_t uiLockValue;      // 04
};

// src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;     // 00
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    bool HasQuestObjectAlias() const;
};

// src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem
{
public:
    static BGSInventoryItem& GetScratchItem();
};

// src: PC_PDB_2019 (BGSInventoryList)
class BGSInventoryList
{
public:
    char unk00[0x58];
    char data[0x20];            // 58 BSTArray<BGSInventoryItem>
    BSReadWriteLock rwLock;     // 78
};

class TESContainer;

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR
{
public:
    char unk00[0xf8];
    BGSInventoryList* pInventoryList;   // f8
    ExtraDataList* spExtraList;         // 100 BSTSmartPointer<ExtraDataList>
};

namespace GameScript {

    // src: PC_PDB_2019 (GameScript::RefrOrInventoryObj)
    class RefrOrInventoryObj
    {
    public:
        TESObjectREFR* pRef;            // 00
        TESObjectREFR* pContainer;      // 08
        unsigned short usUniqueID;      // 10
    };

    // The caller's functor: records whether the extra data marks a quest object.
    struct HasQuestObjectAliasFunctor
    {
        void operator()(const ExtraDataList* apList) const { rbResult = apList->HasQuestObjectAlias(); }

        bool& rbResult;
    };

    // Finds the inventory stack with the object's unique id and runs the functor on its extra data.
    struct UniqueIDFinder
    {
        unsigned short usUniqueID;
        const HasQuestObjectAliasFunctor* const& rpFunctor;
    };

    // Walks a container's base objects with the scratch inventory item.
    struct ContainerFinder
    {
        BGSInventoryItem& rScratch;
        const UniqueIDFinder& rFinder;
    };
}

// TESObjectREFR::HasContainer (not in the shared symbol map yet)
TESContainer* FUN_1404011f0(const TESObjectREFR* apRef);
void FUN_14141cbb0(void* apItems, const GameScript::UniqueIDFinder& arFinder);
void FUN_14141d320(TESContainer* apContainer, const GameScript::ContainerFinder& arFinder);

namespace GameScript {

template <class Functor>
void ReadExtraData(const RefrOrInventoryObj& aObj, const Functor& aFunctor)
{
    const Functor* pFunctor;
    if (aObj.pRef)
    {
        aFunctor(aObj.pRef->spExtraList);
    }
    else
    {
        pFunctor = &aFunctor;
        TESObjectREFR* pContainerRef = aObj.pContainer;
        BGSInventoryList* pList = pContainerRef->pInventoryList;
        UniqueIDFinder finder = { aObj.usUniqueID, pFunctor };
        if (pList)
        {
            BSAutoReadLock lock(&pList->rwLock);
            FUN_14141cbb0(pList->data, finder);
        }
        else
        {
            TESContainer* pContainer = FUN_1404011f0(pContainerRef);
            if (pContainer)
            {
                ContainerFinder containerFinder = { BGSInventoryItem::GetScratchItem(), finder };
                FUN_14141d320(pContainer, containerFinder);
            }
        }
    }
}

// Defined in an anonymous namespace inside GameScript in the original; the functor is a lambda there.
template void ReadExtraData<HasQuestObjectAliasFunctor>(const RefrOrInventoryObj&, const HasQuestObjectAliasFunctor&);

}
}   // namespace f4m_14141f410

// @f4 0x14141f5a0
namespace f4m_14141f5a0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

class TESBoundObject;

class TESContainer;

class TESBoundObject
{
};

class TESForm
{
public:
    enum
    {
        FORM_TYPE_FACT = 0xe,
    };

    char cTESForm[0x1a];
    unsigned char eFormType;
};

class TESFaction : public TESForm
{
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void GetUniqueID(unsigned short& arusUniqueID, unsigned int& aruiOwnerFormID) const;
    TESForm* GetOwner() const;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's next stack at 0x10, its extra data list at 0x18)
class BGSInventoryItem
{
public:
    struct Stack
    {
        void* pVTable;
        unsigned int iRefCount;
        unsigned int uiPad0C;
        Stack* pNextStack;
        ExtraDataList* spExtra;
    };

    static BGSInventoryItem& GetScratchItem();

    // Visits the stacks until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEachStack(const F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (Stack* pStack = pStackData; eResult == BSContainer::Continue && pStack; pStack = pStack->pNextStack)
            eResult = arFunctor(*pStack);
        return eResult;
    }

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: its items at 0x58, its lock at 0x78)
class BGSInventoryList
{
public:
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    unsigned int uiPad70;
    float fCachedWeight;
    BSReadWriteLock rwLock;
};

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes: pInventoryList at 0xf8)
class TESObjectREFR
{
public:
    char cTESForm[0xf8];
    BGSInventoryList* pInventoryList;
};

TESContainer* FUN_1404011f0(const TESObjectREFR* apRef);   // TESObjectREFR::HasContainer

namespace GameScript
{
    // The lambda in BGSTESObjectREFRBindings.cpp that records the faction owning the stack.
    class lambda_3586aa961474f98f3f8894abbd087a14
    {
    public:
        void operator()(const BGSInventoryItem&, const BGSInventoryItem::Stack& arStack) const
        {
            TESFaction**& rppResult = rppFaction;
            TESForm* pOwner = arStack.spExtra->GetOwner();
            if (pOwner && pOwner->eFormType == TESForm::FORM_TYPE_FACT)
                *rppResult = static_cast<TESFaction*>(pOwner);
        }

        TESFaction**& rppFaction;
    };

    // Checks one stack of an item against the unique ID.
    template <class F>
    struct ReadInventoryObjStackVisitor
    {
        BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
        {
            unsigned short usStackID = 0;
            unsigned int uiOwnerFormID = 0;
            arStack.spExtra->GetUniqueID(usStackID, uiOwnerFormID);
            BSContainer::ForEachResult eResult = BSContainer::Continue;
            if (usStackID == usUniqueID)
            {
                eResult = BSContainer::Stop;
                rFunctor(rItem, arStack);
            }
            return eResult;
        }

        unsigned short usUniqueID;
        const F& rFunctor;
        const BGSInventoryItem& rItem;
    };

    // Finds the stack with the unique ID and hands it to the functor.
    template <class F>
    struct ReadInventoryObjVisitor
    {
        BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
        {
            ReadInventoryObjStackVisitor<F> kStackVisitor = { usUniqueID, rFunctor, arItem };
            return arItem.ForEachStack(kStackVisitor);
        }

        unsigned short usUniqueID;
        const F& rFunctor;
    };

    // The container lambda: visits the base container's objects through the scratch item.
    struct ContainerObjectVisitor
    {
        BGSInventoryItem& rScratchItem;
        ReadInventoryObjVisitor<lambda_3586aa961474f98f3f8894abbd087a14>& rFunctor;
    };

    void FUN_14141d3b0(TESContainer* apContainer, const ContainerObjectVisitor& arFunctor);   // TESContainer::ForEachContainerObject<lambda>

    namespace
    {
        // Hands the stack of the container's inventory with the unique ID to the functor.
        // src: PC_PDB_2019 0x14141f5a0
        template <class F>
        void ReadInventoryObj(const TESObjectREFR& arContainer, unsigned short usUniqueID, const F& aFunctor)
        {
            ReadInventoryObjVisitor<F> kVisitor = { usUniqueID, aFunctor };
            BGSInventoryList* pList = arContainer.pInventoryList;
            if (pList)
            {
                BSAutoReadLock kLock(pList->rwLock);
                for (BSTArray<BGSInventoryItem>::const_iterator it = pList->data.begin(), itEnd = pList->data.end(); it != itEnd; ++it)
                {
                    if (kVisitor(*it) != BSContainer::Continue)
                        break;
                }
            }
            else
            {
                TESContainer* pContainer = FUN_1404011f0(&arContainer);
                if (pContainer)
                {
                    ContainerObjectVisitor kContainerVisitor = { BGSInventoryItem::GetScratchItem(), kVisitor };
                    FUN_14141d3b0(pContainer, kContainerVisitor);
                }
            }
        }

        template void ReadInventoryObj<lambda_3586aa961474f98f3f8894abbd087a14>(const TESObjectREFR& arContainer, unsigned short usUniqueID,
                                                                             const lambda_3586aa961474f98f3f8894abbd087a14& aFunctor);
    }
}
}   // namespace f4m_14141f5a0

// @f4 0x14141f7b0
namespace f4m_14141f7b0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

class TESBoundObject;

class TESContainer;
class TESForm;

class TESBoundObject
{
};

class TESActorBase : public TESBoundObject
{
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void GetUniqueID(unsigned short& arusUniqueID, unsigned int& aruiOwnerFormID) const;
    TESActorBase* GetLevCreaOriginalBase() const;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's next stack at 0x10, its extra data list at 0x18)
class BGSInventoryItem
{
public:
    struct Stack
    {
        void* pVTable;
        unsigned int iRefCount;
        unsigned int uiPad0C;
        Stack* pNextStack;
        ExtraDataList* spExtra;
    };

    static BGSInventoryItem& GetScratchItem();

    // Visits the stacks until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEachStack(const F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (Stack* pStack = pStackData; eResult == BSContainer::Continue && pStack; pStack = pStack->pNextStack)
            eResult = arFunctor(*pStack);
        return eResult;
    }

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: its items at 0x58, its lock at 0x78)
class BGSInventoryList
{
public:
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    unsigned int uiPad70;
    float fCachedWeight;
    BSReadWriteLock rwLock;
};

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes: pInventoryList at 0xf8)
class TESObjectREFR
{
public:
    char cTESForm[0xf8];
    BGSInventoryList* pInventoryList;
};

TESContainer* FUN_1404011f0(const TESObjectREFR* apRef);   // TESObjectREFR::HasContainer

namespace GameScript
{
    // The lambda in BGSTESObjectREFRBindings.cpp that records the original base of a leveled creature.
    class lambda_1bf5c43def2d71d584d9c19dcd21ac8d
    {
    public:
        void operator()(const BGSInventoryItem& arItem, const BGSInventoryItem::Stack& arStack) const
        {
            rpBaseObject = arStack.spExtra->GetLevCreaOriginalBase();
            if (!rpBaseObject)
                rpBaseObject = arItem.pObject;
        }

        TESBoundObject*& rpBaseObject;
    };

    // Checks one stack of an item against the unique ID.
    template <class F>
    struct ReadInventoryObjStackVisitor
    {
        BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
        {
            unsigned short usStackID = 0;
            unsigned int uiOwnerFormID = 0;
            arStack.spExtra->GetUniqueID(usStackID, uiOwnerFormID);
            BSContainer::ForEachResult eResult = BSContainer::Continue;
            if (usStackID == usUniqueID)
            {
                eResult = BSContainer::Stop;
                rFunctor(rItem, arStack);
            }
            return eResult;
        }

        unsigned short usUniqueID;
        const F& rFunctor;
        const BGSInventoryItem& rItem;
    };

    // Finds the stack with the unique ID and hands it to the functor.
    template <class F>
    struct ReadInventoryObjVisitor
    {
        BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
        {
            ReadInventoryObjStackVisitor<F> kStackVisitor = { usUniqueID, rFunctor, arItem };
            return arItem.ForEachStack(kStackVisitor);
        }

        unsigned short usUniqueID;
        const F& rFunctor;
    };

    // The container lambda: visits the base container's objects through the scratch item.
    struct ContainerObjectVisitor
    {
        BGSInventoryItem& rScratchItem;
        ReadInventoryObjVisitor<lambda_1bf5c43def2d71d584d9c19dcd21ac8d>& rFunctor;
    };

    void FUN_14141d200(TESContainer* apContainer, const ContainerObjectVisitor& arFunctor);   // TESContainer::ForEachContainerObject<lambda>

    namespace
    {
        // Hands the stack of the container's inventory with the unique ID to the functor.
        // src: PC_PDB_2019 0x14141f7b0
        template <class F>
        void ReadInventoryObj(const TESObjectREFR& arContainer, unsigned short usUniqueID, const F& aFunctor)
        {
            ReadInventoryObjVisitor<F> kVisitor = { usUniqueID, aFunctor };
            BGSInventoryList* pList = arContainer.pInventoryList;
            if (pList)
            {
                BSAutoReadLock kLock(pList->rwLock);
                for (BSTArray<BGSInventoryItem>::const_iterator it = pList->data.begin(), itEnd = pList->data.end(); it != itEnd; ++it)
                {
                    if (kVisitor(*it) != BSContainer::Continue)
                        break;
                }
            }
            else
            {
                TESContainer* pContainer = FUN_1404011f0(&arContainer);
                if (pContainer)
                {
                    ContainerObjectVisitor kContainerVisitor = { BGSInventoryItem::GetScratchItem(), kVisitor };
                    FUN_14141d200(pContainer, kContainerVisitor);
                }
            }
        }

        template void ReadInventoryObj<lambda_1bf5c43def2d71d584d9c19dcd21ac8d>(const TESObjectREFR& arContainer, unsigned short usUniqueID,
                                                                             const lambda_1bf5c43def2d71d584d9c19dcd21ac8d& aFunctor);
    }
}
}   // namespace f4m_14141f7b0

// @f4 0x14141fa50
namespace f4m_14141fa50 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

class TESBoundObject;

class TESContainer;

class TESBoundObject
{
};

class TESForm
{
public:
    enum
    {
        FORM_TYPE_NPC_ = 0x2d,
    };

    char cTESForm[0x1a];
    unsigned char eFormType;
};

class TESNPC : public TESForm
{
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void GetUniqueID(unsigned short& arusUniqueID, unsigned int& aruiOwnerFormID) const;
    TESForm* GetOwner() const;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's next stack at 0x10, its extra data list at 0x18)
class BGSInventoryItem
{
public:
    struct Stack
    {
        void* pVTable;
        unsigned int iRefCount;
        unsigned int uiPad0C;
        Stack* pNextStack;
        ExtraDataList* spExtra;
    };

    static BGSInventoryItem& GetScratchItem();

    // Visits the stacks until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEachStack(const F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (Stack* pStack = pStackData; eResult == BSContainer::Continue && pStack; pStack = pStack->pNextStack)
            eResult = arFunctor(*pStack);
        return eResult;
    }

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: its items at 0x58, its lock at 0x78)
class BGSInventoryList
{
public:
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    unsigned int uiPad70;
    float fCachedWeight;
    BSReadWriteLock rwLock;
};

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes: pInventoryList at 0xf8)
class TESObjectREFR
{
public:
    char cTESForm[0xf8];
    BGSInventoryList* pInventoryList;
};

TESContainer* FUN_1404011f0(const TESObjectREFR* apRef);   // TESObjectREFR::HasContainer

namespace GameScript
{
    // The lambda in BGSTESObjectREFRBindings.cpp that records the actor owning the stack.
    class lambda_c071646b39dda7eea8102cf55cfa3ce9
    {
    public:
        void operator()(const BGSInventoryItem&, const BGSInventoryItem::Stack& arStack) const
        {
            TESNPC**& rppResult = rppOwnerNPC;
            TESForm* pOwner = arStack.spExtra->GetOwner();
            if (pOwner && pOwner->eFormType == TESForm::FORM_TYPE_NPC_)
                *rppResult = static_cast<TESNPC*>(pOwner);
        }

        TESNPC**& rppOwnerNPC;
    };

    // Checks one stack of an item against the unique ID.
    template <class F>
    struct ReadInventoryObjStackVisitor
    {
        BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
        {
            unsigned short usStackID = 0;
            unsigned int uiOwnerFormID = 0;
            arStack.spExtra->GetUniqueID(usStackID, uiOwnerFormID);
            BSContainer::ForEachResult eResult = BSContainer::Continue;
            if (usStackID == usUniqueID)
            {
                eResult = BSContainer::Stop;
                rFunctor(rItem, arStack);
            }
            return eResult;
        }

        unsigned short usUniqueID;
        const F& rFunctor;
        const BGSInventoryItem& rItem;
    };

    // Finds the stack with the unique ID and hands it to the functor.
    template <class F>
    struct ReadInventoryObjVisitor
    {
        BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
        {
            ReadInventoryObjStackVisitor<F> kStackVisitor = { usUniqueID, rFunctor, arItem };
            return arItem.ForEachStack(kStackVisitor);
        }

        unsigned short usUniqueID;
        const F& rFunctor;
    };

    // The container lambda: visits the base container's objects through the scratch item.
    struct ContainerObjectVisitor
    {
        BGSInventoryItem& rScratchItem;
        ReadInventoryObjVisitor<lambda_c071646b39dda7eea8102cf55cfa3ce9>& rFunctor;
    };

    void FUN_14141d170(TESContainer* apContainer, const ContainerObjectVisitor& arFunctor);   // TESContainer::ForEachContainerObject<lambda>

    namespace
    {
        // Hands the stack of the container's inventory with the unique ID to the functor.
        // src: PC_PDB_2019 0x14141fa50
        template <class F>
        void ReadInventoryObj(const TESObjectREFR& arContainer, unsigned short usUniqueID, const F& aFunctor)
        {
            ReadInventoryObjVisitor<F> kVisitor = { usUniqueID, aFunctor };
            BGSInventoryList* pList = arContainer.pInventoryList;
            if (pList)
            {
                BSAutoReadLock kLock(pList->rwLock);
                for (BSTArray<BGSInventoryItem>::const_iterator it = pList->data.begin(), itEnd = pList->data.end(); it != itEnd; ++it)
                {
                    if (kVisitor(*it) != BSContainer::Continue)
                        break;
                }
            }
            else
            {
                TESContainer* pContainer = FUN_1404011f0(&arContainer);
                if (pContainer)
                {
                    ContainerObjectVisitor kContainerVisitor = { BGSInventoryItem::GetScratchItem(), kVisitor };
                    FUN_14141d170(pContainer, kContainerVisitor);
                }
            }
        }

        template void ReadInventoryObj<lambda_c071646b39dda7eea8102cf55cfa3ce9>(const TESObjectREFR& arContainer, unsigned short usUniqueID,
                                                                             const lambda_c071646b39dda7eea8102cf55cfa3ce9& aFunctor);
    }
}
}   // namespace f4m_14141fa50

// @f4 0x14141fc60
namespace f4m_14141fc60 {
// src: PC_PDB_2019 0x14141fc60

class ScrapHeap;
class BGSLocation;
class BGSLocationRefType;
class TESObjectREFR;

class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* data;
    uint32_t uiAllocSize;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex)
    {
        return static_cast<T*>(this->data)[auiIndex];
    }
    const T& operator[](uint32_t auiIndex) const
    {
        return static_cast<const T*>(this->data)[auiIndex];
    }
};

class MemoryManager {
protected:
    static void UpdateInitState(char* apBuf, unsigned int* apState);
public:
    char mgrStorage[0x480];

    void Deallocate(void* apMem, bool abAligned);
    static MemoryManager& GetSingleton();
};

extern "C" {
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
}

__forceinline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p)
    {
        if (p)
            _InterlockedIncrement(&p->uiRefCount);
    }
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

namespace BSScript {

class ObjectTypeInfo;
class IVirtualMachine;

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5,
        kVar = 6,
        kFloatArray = 14,
        kVarArray = 16
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType aType)
    {
        uData.pComplexType = 0;
        uData.eRawType = aType;
    }
    TypeInfo(RawType aType, bool abIsArray)
    {
        TypeInfo base(aType);
        uData = base.uData;
        if (abIsArray)
            uData.eRawType = static_cast<RawType>(aType + 10);
    }
};

class Array;

class Variable {
public:
    TypeInfo varType;
    union ValueUnion {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        uint64_t raw;
        void* p;
    } value;

    Variable()
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
    }

    explicit Variable(TypeInfo aType) : varType(aType)
    {
        value.raw = 0;
    }

    Variable(const Variable& arRhs)
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
        Assign(arRhs);
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(Variable&& arRhs)
    {
        TypeInfo rhsType = arRhs.varType;
        arRhs.varType = varType;
        varType = rhsType;
        uint64_t oldVal = value.raw;
        uint64_t rhsVal = arRhs.value.raw;
        arRhs.value.raw = oldVal;
        value.raw = rhsVal;
        return *this;
    }

    void SetFloat_Fast(float afVal)
    {
        union { float f; uint32_t u; } conv;
        conv.f = afVal;
        value.raw = conv.u;
    }

    void FromArray(const BSTSmartPointer<Array>& aspArray);

private:
    void Assign(const Variable& arRhs);
    void Cleanup();
};

class Array : public BSIntrusiveRefCounted {
public:
    ~Array();

    static void operator delete(void* apPtr)
    {
        MemoryManager::GetSingleton().Deallocate(apPtr, false);
    }

    TypeInfo ElementType;
    BSSpinLock ElementsLock;
    BSTArray<Variable, BSTArrayHeapAllocator> ElementsA;
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual bool CreateArray(const TypeInfo& arType, uint32_t auiSize, BSTSmartPointer<Array>& aspOutArray) = 0;
};

} // namespace BSScript

BSScript::Variable FUN_1413ab840(BGSLocation*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141419710(BGSLocationRefType*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141416aa0(TESObjectREFR*, BSScript::IVirtualMachine&);

namespace BSScript {

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<Variable> {
    static Variable CreateVarFromValue(Variable aVal, IVirtualMachine& arVM);
};

template <>
struct TypeTraits<float> {
    static __forceinline Variable CreateVarFromValue(float aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kFloat);
        Variable v(ti);
        v.SetFloat_Fast(aVal);
        return v;
    }
};

template <>
struct TypeTraits<BGSLocation*> {
    static __forceinline Variable CreateVarFromValue(BGSLocation* apVal, IVirtualMachine& arVM) { return FUN_1413ab840(apVal, arVM); }
};

template <>
struct TypeTraits<BGSLocationRefType*> {
    static __forceinline Variable CreateVarFromValue(BGSLocationRefType* apVal, IVirtualMachine& arVM) { return FUN_141419710(apVal, arVM); }
};

template <>
struct TypeTraits<TESObjectREFR*> {
    static __forceinline Variable CreateVarFromValue(TESObjectREFR* apVal, IVirtualMachine& arVM) { return FUN_141416aa0(apVal, arVM); }
};

template <class T>
struct ArrayTypeHelper;

template <>
struct ArrayTypeHelper<Variable> {
    static __forceinline TypeInfo GetArrayType(IVirtualMachine&)
    {
        return TypeInfo(TypeInfo::kVar, true);
    }
};

template <>
struct ArrayTypeHelper<float> {
    static __forceinline TypeInfo GetArrayType(IVirtualMachine&)
    {
        return TypeInfo(TypeInfo::kFloat, true);
    }
};

template <class T>
class ArrayWrapper {
public:
    Variable kArrayVar;

    

    template <class Allocator>
    void ReplaceArray(const BSTArray<T, Allocator>& arArray, IVirtualMachine& arVM)
    {
        kArrayVar = Variable(ArrayTypeHelper<float>::GetArrayType(arVM));
        uint32_t uiCount = arArray.size;
        if (uiCount != 0) {
            BSTSmartPointer<Array> spArray;
            if (arVM.CreateArray(ArrayTypeHelper<float>::GetArrayType(arVM), uiCount, spArray) && spArray.get()) {
                for (uint32_t i = 0; i < arArray.size; ++i) {
                    spArray->ElementsA[i] = TypeTraits<T>::CreateVarFromValue(arArray[i], arVM);
                }
                kArrayVar.FromArray(spArray);
            }
        }
    }
};

template void ArrayWrapper<float>::ReplaceArray<BSScrapArrayAllocator>(const BSTArray<float, BSScrapArrayAllocator>&, IVirtualMachine&);

} // namespace BSScript
}   // namespace f4m_14141fc60

// @f4 0x14141fdf0
namespace f4m_14141fdf0 {
// src: PC_PDB_2019 0x14141fdf0

class ScrapHeap;
class BGSLocation;
class BGSLocationRefType;
class TESObjectREFR;

class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* data;
    uint32_t uiAllocSize;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex)
    {
        return static_cast<T*>(this->data)[auiIndex];
    }
    const T& operator[](uint32_t auiIndex) const
    {
        return static_cast<const T*>(this->data)[auiIndex];
    }
};

class MemoryManager {
protected:
    static void UpdateInitState(char* apBuf, unsigned int* apState);
public:
    char mgrStorage[0x480];

    void Deallocate(void* apMem, bool abAligned);
    static MemoryManager& GetSingleton();
};

extern "C" {
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
}

__forceinline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p)
    {
        if (p)
            _InterlockedIncrement(&p->uiRefCount);
    }
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

namespace BSScript {

class ObjectTypeInfo;
class IVirtualMachine;

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5,
        kVar = 6,
        kFloatArray = 14,
        kVarArray = 16
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType aType)
    {
        uData.pComplexType = 0;
        uData.eRawType = aType;
    }
    TypeInfo(RawType aType, bool abIsArray)
    {
        TypeInfo base(aType);
        uData = base.uData;
        if (abIsArray)
            uData.eRawType = static_cast<RawType>(aType + 10);
    }
};

class Array;

class Variable {
public:
    TypeInfo varType;
    union ValueUnion {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        uint64_t raw;
        void* p;
    } value;

    Variable()
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
    }

    explicit Variable(TypeInfo aType) : varType(aType)
    {
        value.raw = 0;
    }

    Variable(const Variable& arRhs)
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
        Assign(arRhs);
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(Variable&& arRhs)
    {
        TypeInfo rhsType = arRhs.varType;
        arRhs.varType = varType;
        varType = rhsType;
        uint64_t oldVal = value.raw;
        uint64_t rhsVal = arRhs.value.raw;
        arRhs.value.raw = oldVal;
        value.raw = rhsVal;
        return *this;
    }

    void SetFloat_Fast(float afVal)
    {
        union { float f; uint32_t u; } conv;
        conv.f = afVal;
        value.raw = conv.u;
    }

    void FromArray(const BSTSmartPointer<Array>& aspArray);

private:
    void Assign(const Variable& arRhs);
    void Cleanup();
};

class Array : public BSIntrusiveRefCounted {
public:
    ~Array();

    static void operator delete(void* apPtr)
    {
        MemoryManager::GetSingleton().Deallocate(apPtr, false);
    }

    TypeInfo ElementType;
    BSSpinLock ElementsLock;
    BSTArray<Variable, BSTArrayHeapAllocator> ElementsA;
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual bool CreateArray(const TypeInfo& arType, uint32_t auiSize, BSTSmartPointer<Array>& aspOutArray) = 0;
};

} // namespace BSScript

BSScript::Variable FUN_1413ab840(BGSLocation*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141419710(BGSLocationRefType*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141416aa0(TESObjectREFR*, BSScript::IVirtualMachine&);

namespace BSScript {

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<Variable> {
    static Variable CreateVarFromValue(Variable aVal, IVirtualMachine& arVM);
};

template <>
struct TypeTraits<float> {
    static __forceinline Variable CreateVarFromValue(float aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kFloat);
        Variable v(ti);
        v.SetFloat_Fast(aVal);
        return v;
    }
};

template <>
struct TypeTraits<BGSLocation*> {
    static __forceinline Variable CreateVarFromValue(BGSLocation* apVal, IVirtualMachine& arVM) { return FUN_1413ab840(apVal, arVM); }
};

template <>
struct TypeTraits<BGSLocationRefType*> {
    static __forceinline Variable CreateVarFromValue(BGSLocationRefType* apVal, IVirtualMachine& arVM) { return FUN_141419710(apVal, arVM); }
};

template <>
struct TypeTraits<TESObjectREFR*> {
    static __forceinline Variable CreateVarFromValue(TESObjectREFR* apVal, IVirtualMachine& arVM) { return FUN_141416aa0(apVal, arVM); }
};

template <class T>
struct ArrayTypeHelper;

template <>
struct ArrayTypeHelper<Variable> {
    static __forceinline TypeInfo GetArrayType(IVirtualMachine&)
    {
        return TypeInfo(TypeInfo::kVar, true);
    }
};

template <>
struct ArrayTypeHelper<float> {
    static __forceinline TypeInfo GetArrayType(IVirtualMachine&)
    {
        return TypeInfo(TypeInfo::kFloat, true);
    }
};

template <class T>
class ArrayWrapper {
public:
    Variable kArrayVar;

    static TypeInfo QTypeInfo(IVirtualMachine& arVM);

    template <class Allocator>
    void ReplaceArray(const BSTArray<T, Allocator>& arArray, IVirtualMachine& arVM)
    {
        kArrayVar = Variable(QTypeInfo(arVM));
        uint32_t uiCount = arArray.size;
        if (uiCount != 0) {
            BSTSmartPointer<Array> spArray;
            if (arVM.CreateArray(QTypeInfo(arVM), uiCount, spArray) && spArray.get()) {
                for (uint32_t i = 0; i < arArray.size; ++i) {
                    spArray->ElementsA[i] = TypeTraits<T>::CreateVarFromValue(arArray[i], arVM);
                }
                kArrayVar.FromArray(spArray);
            }
        }
    }
};

template void ArrayWrapper<BGSLocationRefType*>::ReplaceArray<BSScrapArrayAllocator>(const BSTArray<BGSLocationRefType*, BSScrapArrayAllocator>&, IVirtualMachine&);

} // namespace BSScript
}   // namespace f4m_14141fdf0

// @f4 0x14141ff50
namespace f4m_14141ff50 {
// src: PC_PDB_2019 0x14141ff50

class ScrapHeap;
class BGSLocation;
class BGSLocationRefType;
class TESObjectREFR;

class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* data;
    uint32_t uiAllocSize;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex)
    {
        return static_cast<T*>(this->data)[auiIndex];
    }
    const T& operator[](uint32_t auiIndex) const
    {
        return static_cast<const T*>(this->data)[auiIndex];
    }
};

class MemoryManager {
protected:
    static void UpdateInitState(char* apBuf, unsigned int* apState);
public:
    char mgrStorage[0x480];

    void Deallocate(void* apMem, bool abAligned);
    static MemoryManager& GetSingleton();
};

extern "C" {
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
}

__forceinline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p)
    {
        if (p)
            _InterlockedIncrement(&p->uiRefCount);
    }
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

namespace BSScript {

class ObjectTypeInfo;
class IVirtualMachine;

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5,
        kVar = 6,
        kFloatArray = 14,
        kVarArray = 16
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType aType)
    {
        uData.pComplexType = 0;
        uData.eRawType = aType;
    }
    TypeInfo(RawType aType, bool abIsArray)
    {
        TypeInfo base(aType);
        uData = base.uData;
        if (abIsArray)
            uData.eRawType = static_cast<RawType>(aType + 10);
    }
};

class Array;

class Variable {
public:
    TypeInfo varType;
    union ValueUnion {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        uint64_t raw;
        void* p;
    } value;

    Variable()
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
    }

    explicit Variable(TypeInfo aType) : varType(aType)
    {
        value.raw = 0;
    }

    Variable(const Variable& arRhs)
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
        Assign(arRhs);
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(Variable&& arRhs)
    {
        TypeInfo rhsType = arRhs.varType;
        arRhs.varType = varType;
        varType = rhsType;
        uint64_t oldVal = value.raw;
        uint64_t rhsVal = arRhs.value.raw;
        arRhs.value.raw = oldVal;
        value.raw = rhsVal;
        return *this;
    }

    void SetFloat_Fast(float afVal)
    {
        union { float f; uint32_t u; } conv;
        conv.f = afVal;
        value.raw = conv.u;
    }

    void FromArray(const BSTSmartPointer<Array>& aspArray);

private:
    void Assign(const Variable& arRhs);
    void Cleanup();
};

class Array : public BSIntrusiveRefCounted {
public:
    ~Array();

    static void operator delete(void* apPtr)
    {
        MemoryManager::GetSingleton().Deallocate(apPtr, false);
    }

    TypeInfo ElementType;
    BSSpinLock ElementsLock;
    BSTArray<Variable, BSTArrayHeapAllocator> ElementsA;
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual bool CreateArray(const TypeInfo& arType, uint32_t auiSize, BSTSmartPointer<Array>& aspOutArray) = 0;
};

} // namespace BSScript

BSScript::Variable FUN_1413ab840(BGSLocation*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141419710(BGSLocationRefType*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141416aa0(TESObjectREFR*, BSScript::IVirtualMachine&);

namespace BSScript {

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<Variable> {
    static Variable CreateVarFromValue(Variable aVal, IVirtualMachine& arVM);
};

template <>
struct TypeTraits<float> {
    static __forceinline Variable CreateVarFromValue(float aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kFloat);
        Variable v(ti);
        v.SetFloat_Fast(aVal);
        return v;
    }
};

template <>
struct TypeTraits<BGSLocation*> {
    static __forceinline Variable CreateVarFromValue(BGSLocation* apVal, IVirtualMachine& arVM) { return FUN_1413ab840(apVal, arVM); }
};

template <>
struct TypeTraits<BGSLocationRefType*> {
    static __forceinline Variable CreateVarFromValue(BGSLocationRefType* apVal, IVirtualMachine& arVM) { return FUN_141419710(apVal, arVM); }
};

template <>
struct TypeTraits<TESObjectREFR*> {
    static __forceinline Variable CreateVarFromValue(TESObjectREFR* apVal, IVirtualMachine& arVM) { return FUN_141416aa0(apVal, arVM); }
};

template <class T>
struct ArrayTypeHelper;

template <>
struct ArrayTypeHelper<Variable> {
    static __forceinline TypeInfo GetArrayType(IVirtualMachine&)
    {
        return TypeInfo(TypeInfo::kVar, true);
    }
};

template <>
struct ArrayTypeHelper<float> {
    static __forceinline TypeInfo GetArrayType(IVirtualMachine&)
    {
        return TypeInfo(TypeInfo::kFloat, true);
    }
};

template <class T>
class ArrayWrapper {
public:
    Variable kArrayVar;

    static TypeInfo QTypeInfo(IVirtualMachine& arVM);

    template <class Allocator>
    void ReplaceArray(const BSTArray<T, Allocator>& arArray, IVirtualMachine& arVM)
    {
        kArrayVar = Variable(QTypeInfo(arVM));
        uint32_t uiCount = arArray.size;
        if (uiCount != 0) {
            BSTSmartPointer<Array> spArray;
            if (arVM.CreateArray(QTypeInfo(arVM), uiCount, spArray) && spArray.get()) {
                for (uint32_t i = 0; i < arArray.size; ++i) {
                    spArray->ElementsA[i] = TypeTraits<T>::CreateVarFromValue(arArray[i], arVM);
                }
                kArrayVar.FromArray(spArray);
            }
        }
    }
};

template void ArrayWrapper<TESObjectREFR*>::ReplaceArray<BSScrapArrayAllocator>(const BSTArray<TESObjectREFR*, BSScrapArrayAllocator>&, IVirtualMachine&);

} // namespace BSScript
}   // namespace f4m_14141ff50
