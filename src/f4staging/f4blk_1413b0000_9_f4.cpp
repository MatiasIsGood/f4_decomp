// src/f4staging/f4blk_1413b0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1413b9130
namespace f4m_1413b9130 {
namespace BSStringPool
{
class Entry;
}

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    const char* QString() const;
    unsigned int QLength() const;

    BSStringPool::Entry* pData;
};

struct BSIntrusiveRefCounted
{
    volatile unsigned int uiRefCount;
};

class TESObjectCELL;

class PlayerCharacter
{
public:
    bool CenterOnCell(const char* apCellName, TESObjectCELL* apCell);
};

extern PlayerCharacter* DAT_145aa4388;

namespace BSScript
{
class ErrorLogger
{
public:
    enum Severity
    {
        kInfo = 0,
        kWarning = 1,
        kError = 2,
        kFatal = 3
    };
};

class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
};

namespace Internal
{
template <typename T>
class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(T aData) : m_data(aData) {}
    T m_data;
    BSFixedString m_cachedStr;
};
}

class IVirtualMachine : public BSIntrusiveRefCounted
{
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void VFunc35();
    virtual void VFunc36();
    virtual void VFunc37();
    virtual void VFunc38();
    virtual void VFunc39();
    virtual void VFunc40();
    virtual void VFunc41();
    virtual void VFunc42();
    virtual void VFunc43();
    virtual void VFunc44();
    virtual void VFunc45();
    virtual void VFunc46();
    virtual void VFunc47();
    virtual void VFunc48();
    virtual void VFunc49();
    virtual void VFunc50();
    virtual void VFunc51();
    virtual void VFunc52();
    virtual void VFunc53();
    virtual void VFunc54();
    virtual void VFunc55();
    virtual void VFunc56();
    virtual void VFunc57();
    virtual void VFunc58();
    virtual void VFunc59();
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& arMessage, unsigned int auiStackID, ErrorLogger::Severity aSeverity) const;
};
}

namespace GameScript
{
namespace
{
// src: PC_PDB_2019 0x1413b9130
void st_Debug_CenterOnCell(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, void*, const BSFixedString& arg1)
{
    if (arg1.QLength() != 0)
    {
        DAT_145aa4388->CenterOnCell(arg1.QString(), NULL);
    }
    else
    {
        BSScript::Internal::CachedErrorMessageImpl<const char*> errorMsg("Cannot center on a cell with no name");
        apVM->PostCachedErrorToLogger(errorMsg, auiStackID, BSScript::ErrorLogger::kError);
    }
}
}
}
}   // namespace f4m_1413b9130

// @f4 0x1413b9370
namespace f4m_1413b9370 {
// src: PC_PDB_2019 0x1413b9370
// GameScript::`anonymous namespace'::st_Debug_DumpAliasData (Game/Script/Bindings/BGSDebugBindings.cpp): the native
// behind Debug.DumpAliasData: writes the quest's header line and every alias to the AliasDump log (opened on first use).

// src: PC_PDB_2019 (MemoryManager, only what operator new uses)
class MemoryManager
{
public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);

    friend class BSLog;
};

extern unsigned int DAT_1438cce00;   // MemoryManager singleton init state
extern MemoryManager DAT_1438cc980;  // MemoryManager singleton

// src: PC_PDB_2019 (BSLog, reduced)
class BSLog
{
public:
    BSLog(const char* apName, const char* apPath, bool abTimestamp, unsigned int auiFlags, unsigned int auiBufferSize);
    bool WriteEntry(const char* apText, bool abFlush);

    static void* operator new(size_t auiSize)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        return DAT_1438cc980.Allocate(auiSize, 0, false);
    }
    static void operator delete(void* apBlock);

    char m_pad00[0x58];
};

int FormatTextBuffer(char* apBuffer, size_t auiSize, const char* apFormat, ...);

// src: modding community (BSFixedString)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    const char* pData;
};

namespace BSContainer
{
    // src: PC_PDB_2019
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace BSScript
{
    // src: RTTI (BSScript::ICachedErrorMessage)
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
    };

    namespace Internal
    {
        // src: RTTI (BSScript::Internal::CachedErrorMessageImpl<const char*>)
        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(T aMessage) : Message(aMessage) {}

            T Message;                  // 08
            BSFixedString kCache;       // 10
        };
    }

    // src: PC_PDB_2019 (BSScript::ErrorLogger::Severity)
    namespace ErrorLogger
    {
        enum Severity
        {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };
    }

    // src: PC_PDB_2019 (IVirtualMachine, reduced: slots 1-59 only keep the slot numbers)
    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void VirtualSlot10();
        virtual void VirtualSlot11();
        virtual void VirtualSlot12();
        virtual void VirtualSlot13();
        virtual void VirtualSlot14();
        virtual void VirtualSlot15();
        virtual void VirtualSlot16();
        virtual void VirtualSlot17();
        virtual void VirtualSlot18();
        virtual void VirtualSlot19();
        virtual void VirtualSlot20();
        virtual void VirtualSlot21();
        virtual void VirtualSlot22();
        virtual void VirtualSlot23();
        virtual void VirtualSlot24();
        virtual void VirtualSlot25();
        virtual void VirtualSlot26();
        virtual void VirtualSlot27();
        virtual void VirtualSlot28();
        virtual void VirtualSlot29();
        virtual void VirtualSlot30();
        virtual void VirtualSlot31();
        virtual void VirtualSlot32();
        virtual void VirtualSlot33();
        virtual void VirtualSlot34();
        virtual void VirtualSlot35();
        virtual void VirtualSlot36();
        virtual void VirtualSlot37();
        virtual void VirtualSlot38();
        virtual void VirtualSlot39();
        virtual void VirtualSlot40();
        virtual void VirtualSlot41();
        virtual void VirtualSlot42();
        virtual void VirtualSlot43();
        virtual void VirtualSlot44();
        virtual void VirtualSlot45();
        virtual void VirtualSlot46();
        virtual void VirtualSlot47();
        virtual void VirtualSlot48();
        virtual void VirtualSlot49();
        virtual void VirtualSlot50();
        virtual void VirtualSlot51();
        virtual void VirtualSlot52();
        virtual void VirtualSlot53();
        virtual void VirtualSlot54();
        virtual void VirtualSlot55();
        virtual void VirtualSlot56();
        virtual void VirtualSlot57();
        virtual void VirtualSlot58();
        virtual void VirtualSlot59();
        virtual void PostCachedErrorToLogger(const ICachedErrorMessage& arMessage, unsigned int auiStackID,
            ErrorLogger::Severity aeSeverity) const;   // 1e0

    };
}

class BGSBaseAlias;

// src: PC_PDB_2019 (TESForm, reduced: slots 1-57 only keep the slot numbers)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual const char* GetFormEditorID() const;   // 1d0

    unsigned int GetFormID() const { return uiFormID; }

    char m_pad08[0x14 - 0x08];
    unsigned int uiFormID;   // 14
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apItem) : pItem(apItem) {}
        iterator(const iterator& arOther) : pItem(arOther.pItem) {}
        T& operator*() const { return *pItem; }
        iterator& operator++() { ++pItem; return *this; }

        T* pItem;
    };

    iterator begin() const { return iterator(!this->size ? 0 : (T*)this->data); }
    iterator end() const { return iterator(!this->size ? 0 : (T*)this->data + this->size); }

    template <class F>
    __forceinline BSContainer::ForEachResult ForEachIn(iterator aIt, F& functor) const
    {
        T* aEnd = end().pItem;
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (; aIt.pItem != aEnd; ++aIt) {
            result = functor(*aIt);
            if (result != BSContainer::kContinue)
                break;
        }
        return result;
    }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const
    {
        return ForEachIn(begin(), functor);
    }
};

// src: PC_PDB_2019 (TESQuest, reduced)
class TESQuest : public TESForm
{
public:
    char m_pad18[0x70 - 0x18];
    BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator> pAliasesA;   // 70
};

extern BSLog* DAT_145ade4c0;        // pAliasDumpLog
extern BSSpinLock DAT_145ade518;    // kAliasDumpLogLock

namespace GameScript
{
    namespace
    {
        // src: PC_PDB_2019 (GameScript::`anonymous namespace'::AliasDumpFunctor)
        struct AliasDumpFunctor
        {
            BSContainer::ForEachResult operator()(BGSBaseAlias* apAlias) { return FUN_1413bce00(apAlias); }
            BSContainer::ForEachResult FUN_1413bce00(BGSBaseAlias* apAlias);

            TESQuest* pQuest;   // 00
            BSLog* pLog;        // 08
        };

        void st_Debug_DumpAliasData(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, void*, TESQuest* arg1)
        {
            if (arg1)
            {
                BSAutoLock<BSSpinLock> kLock(DAT_145ade518);
                if (!DAT_145ade4c0)
                    DAT_145ade4c0 = new BSLog("AliasDump", "Logs/Script/AliasDump", false, 4, 0x800);
                char acBuffer[0x400];
                FormatTextBuffer(acBuffer, sizeof(acBuffer), "QUEST '%s' (%08X)", arg1->GetFormEditorID(), arg1->GetFormID());
                DAT_145ade4c0->WriteEntry(acBuffer, false);
                AliasDumpFunctor kFunctor = { arg1, DAT_145ade4c0 };
                arg1->pAliasesA.ForEach(kFunctor);
            }
            else
            {
                apVM->PostCachedErrorToLogger(
                    BSScript::Internal::CachedErrorMessageImpl<const char*>("Cannot dump a None quest's aliases to the log"),
                    auiStackID, BSScript::ErrorLogger::kError);
            }
        }
    }
}
}   // namespace f4m_1413b9370

// @f4 0x1413b9570
namespace f4m_1413b9570 {
class StaticFunctionTag;
class EventRegistrationLog;

extern const void* DAT_142d8dce0[];  // CachedErrorMessageImpl<const char*> vtable

// Refcounted script type information.
class ObjectTypeInfo {
public:
    virtual void* DeleteThis(uint32_t flags);  // slot 0

    long refCount;     // +0x08
    uint32_t unk0C;
    void* name;        // +0x10
};

// Script object: its type information at +8.
struct ScriptObject {
    void* unk00;
    ObjectTypeInfo* type;  // +0x08
};

// Cached error message posted to the virtual machine.
struct CachedStringMessage {
    const void* const* vtable;
    const char* text;
    void* message;
};

class VirtualMachine {
public:
    void PostError(CachedStringMessage* error, uint32_t stackID, uint32_t severity) {
        PostErrorImpl(error, stackID, severity);
    }

private:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void PostErrorImpl(CachedStringMessage* error, uint32_t stackID, uint32_t severity);  // slot 60
};

extern EventRegistrationLog* DAT_1458d3308;

void* FUN_1426ec110(ScriptObject* object);
void FUN_14270a120(CachedStringMessage* message);
void FUN_14270a140(CachedStringMessage* message);
void FUN_141b41ca0(void** text);
void FUN_141b41e60(void** text);

class EventRegistrationLog {
public:
    void FUN_1413745c0(void* handle, void** typeName);
};

// Counted reference to script type information.
struct TypeInfoPtr {
    ObjectTypeInfo* object;
    explicit TypeInfoPtr(ObjectTypeInfo* source) : object(0) {
        if (source) {
            object = source;
            _InterlockedIncrement(&object->refCount);
        }
    }
    ~TypeInfoPtr() {
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis(1);
    }
};

namespace PapyrusDebug {
void DumpEventRegistrations(VirtualMachine* vm, uint32_t stackID, StaticFunctionTag* base, ScriptObject* script);
}

// Debug.DumpEventRegistrations: logs the event registrations of a script.
void PapyrusDebug::DumpEventRegistrations(VirtualMachine* vm, uint32_t stackID, StaticFunctionTag* base,
                                          ScriptObject* script)  // src: STRING "DumpEventRegistrations"
{
    if (script) {
        TypeInfoPtr type(script->type);
        EventRegistrationLog* log = DAT_1458d3308;
        log->FUN_1413745c0(FUN_1426ec110(script), &type.object->name);
    } else {
        CachedStringMessage error;
        FUN_14270a120(&error);
        error.vtable = DAT_142d8dce0;
        error.text = "Cannot dump a None script's event registrations to the log";
        FUN_141b41ca0(&error.message);
        vm->PostError(&error, stackID, 2);
        FUN_141b41e60(&error.message);
        FUN_14270a140(&error);
    }
}
}   // namespace f4m_1413b9570

// @f4 0x1413b9690
namespace f4m_1413b9690 {
namespace BSScript
{
class IVirtualMachine;
}

// A read/write lock.  src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;   // 0x0
    unsigned int uiLock;           // 0x4
};

// Holds a lock for reading for its scope.
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// Iterator bookkeeping shared by the engine's containers (it has a destructor of its own).
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    T* operator->() const { return pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
};

class ActorKnowledge
{
public:
    void ClearDetectionState();
};

// One known actor: its handle and the process's knowledge of it.  src: reasoned name (16-byte entry)
struct KnowledgeEntry
{
    unsigned int hActor;
    ActorKnowledge* pKnowledge;
};

// Clears the detection state of every knowledge entry it is handed.  src: PC_PDB_2019 (DetectionStateClearer)
struct DetectionStateClearer
{
    void operator()(KnowledgeEntry& arEntry) const { arEntry.pKnowledge->ClearDetectionState(); }
};

// src: PC_PDB_2019 (AIProcess; only the high-process data is read here)
class AIProcess
{
public:
    BSReadWriteLock* FUN_140e4ba40();              // QKnowledgeArray (the array's lock)
    BSTArray<KnowledgeEntry>& FUN_140e4ba60();     // QKnowledgeArray

    // src: PC_PDB_2019 (AIProcess::ForEachActorKnowledge<DetectionStateClearer>, kept copy 0x1413bc030)
    template <class T>
    void ForEachActorKnowledge(T& arFunctor)
    {
        if (pHigh)
        {
            BSAutoReadLock kLock(FUN_140e4ba40());
            BSTArray<KnowledgeEntry>& rKnowledge = FUN_140e4ba60();
            for (BSTArray<KnowledgeEntry>::iterator it = rKnowledge.begin(), itEnd = rKnowledge.end(); it != itEnd; ++it)
                arFunctor(*it);
        }
    }

    void* pMiddleLow;    // 0x00
    void* pMiddleHigh;   // 0x08
    void* pHigh;         // 0x10
};

// src: PC_PDB_2019 (Actor::currentProcess at 0x300)
class PlayerCharacter
{
public:
    char cPad000[0x300];
    AIProcess* currentProcess;   // 0x300
};

extern PlayerCharacter* DAT_145aa4388;

class Actor;

// The lambda in st_Debug_EnableDetection: clears what each high-process actor knows, with the caller's clearer
// (captured by reference).
struct lambda_92bab009aa1b143c341c5697f980fff6
{
    explicit lambda_92bab009aa1b143c341c5697f980fff6(DetectionStateClearer& arClearer) : clearDetectionState(arClearer) {}

    DetectionStateClearer& clearDetectionState;
};

class ProcessLists
{
public:
    void FUN_1413bc0c0(const lambda_92bab009aa1b143c341c5697f980fff6& arFunctor) const;   // ForHighProcessArray<lambda>

    char cPad00[0x30];
    bool bEnableDetection;   // 0x30  src: reasoned name
};

extern ProcessLists* DAT_1458cee98;   // ProcessLists::pinstanceS

namespace GameScript
{
namespace
{
// src: PC_PDB_2019 0x1413b9690
void st_Debug_EnableDetection(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, void*, bool arg1)
{
    // Q14: the singleton is read once into a local (a second read of the global reloads it after the store).
    ProcessLists* pProcessLists = DAT_1458cee98;
    pProcessLists->bEnableDetection = arg1;
    if (!arg1)
    {
        DetectionStateClearer clearDetectionState;
        pProcessLists->FUN_1413bc0c0(lambda_92bab009aa1b143c341c5697f980fff6(clearDetectionState));
        DAT_145aa4388->currentProcess->ForEachActorKnowledge(clearDetectionState);
    }
}
}
}
}   // namespace f4m_1413b9690

// @f4 0x1413b99b0
namespace f4m_1413b99b0 {
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    void* pData;
};

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T> class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && _InterlockedDecrement((long*)&pOld->uiRefCount) == 0)
            delete pOld;
    }
    T* operator->() const { return pObject; }
    operator bool() const { return pObject != 0; }

    T* pObject;
};

namespace BSScript
{
class ObjectTypeInfo;
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& aMessage) const = 0;
};

namespace Internal
{
template <class F> class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(const F& aErrorFunctor) : errorFunctor(aErrorFunctor) {}
    virtual void GetErrorMsg(BSFixedString& aMessage) const;

    F errorFunctor;
    BSFixedString cachedMessage;
};
} // namespace Internal

class ErrorLogger
{
public:
    enum Severity
    {
        kInfo,
        kWarning,
        kError,
        kFatal
    };
};

// src: PC_PDB_2019 (BSScript::ObjectTypeInfo)
class ObjectTypeInfo
{
public:
    virtual ~ObjectTypeInfo();

    unsigned int uiRefCount;
    char pad0C[0x34];
    unsigned int uiFlags;
};

class IVirtualMachine
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual bool GetScriptObjectType(const BSFixedString& arName, BSTSmartPointer<ObjectTypeInfo>& arspType);
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger::Severity aeSeverity);

    template <class T> void PostErrorToLogger(const T& arMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity) const;
};
} // namespace BSScript

namespace GameScript
{
// src: PC_PDB_2019 (GameScript::Profiler)
class Profiler
{
public:
    void RegisterScriptForProfile(const BSFixedString& arScriptName);
};
} // namespace GameScript

// src: PC_PDB_2019 (GameVM)
class GameVM
{
public:
    GameScript::Profiler* GetProfiler();
};

int FormatTextBuffer(char* apBuffer, unsigned __int64 auiBufferSize, const char* apFormat, ...);

extern GameVM* DAT_1458d3308;
extern const char DAT_142d9c028[];
extern const char DAT_142d9c060[];
extern const char DAT_142d93650[];

namespace GameScript
{
// src: PC_PDB_2019 0x1413b99b0
void st_Debug_StartScriptProfiling(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, void*, const BSFixedString& arg1)
{
    Profiler* pProfiler = DAT_1458d3308->GetProfiler();
    if (pProfiler)
    {
        BSTSmartPointer<BSScript::ObjectTypeInfo> pobjType;
        if (apVM->GetScriptObjectType(arg1, pobjType) && pobjType)
        {
            if ((pobjType->uiFlags & 3) == 3)
            {
                pProfiler->RegisterScriptForProfile(arg1);
            }
            else
            {
                char sbuffer[1024];
                FormatTextBuffer(sbuffer, 1024, DAT_142d9c028, arg1.QString());
                apVM->PostErrorToLogger(sbuffer, auiStackID, BSScript::ErrorLogger::kError);
            }
        }
        else
        {
            char sbuffer[1024];
            FormatTextBuffer(sbuffer, 1024, DAT_142d9c060, arg1.QString());
            apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<char*>(sbuffer), auiStackID, BSScript::ErrorLogger::kError);
        }
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>(DAT_142d93650), auiStackID, BSScript::ErrorLogger::kWarning);
    }
}
} // namespace GameScript
}   // namespace f4m_1413b99b0

// @f4 0x1413b9ee0
namespace f4m_1413b9ee0 {
class BSFixedString  // src: RTTI
{
public:
	~BSFixedString();

	BSFixedString* FUN_141b41ca0();  // construct empty

	const char* data;  // 00
};

namespace BSScript
{
	class __declspec(novtable) ICachedErrorMessage  // src: RTTI
	{
	public:
		ICachedErrorMessage() { FUN_14270a120(); }
		~ICachedErrorMessage() { FUN_14270a140(); }

		void FUN_14270a120();  // construct
		void FUN_14270a140();  // destroy

		virtual void Unk00();
	};

	namespace Internal
	{
		template <class T>
		class CachedErrorMessageImpl : public ICachedErrorMessage  // src: RTTI
		{
		public:
			explicit CachedErrorMessageImpl(T a_message) : message(a_message) { cache.FUN_141b41ca0(); }

			virtual void Unk00();

			T             message;  // 08
			BSFixedString cache;    // 10
		};
	}
}

class VirtualMachine
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
	virtual void Unk10();
	virtual void Unk11();
	virtual void Unk12();
	virtual void Unk13();
	virtual void Unk14();
	virtual void Unk15();
	virtual void Unk16();
	virtual void Unk17();
	virtual void Unk18();
	virtual void Unk19();
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
	virtual void Unk20();
	virtual void Unk21();
	virtual void Unk22();
	virtual void Unk23();
	virtual void Unk24();
	virtual void Unk25();
	virtual void Unk26();
	virtual void Unk27();
	virtual void Unk28();
	virtual void Unk29();
	virtual void Unk2A();
	virtual void Unk2B();
	virtual void Unk2C();
	virtual void Unk2D();
	virtual void Unk2E();
	virtual void Unk2F();
	virtual void Unk30();
	virtual void Unk31();
	virtual void Unk32();
	virtual void Unk33();
	virtual void Unk34();
	virtual void Unk35();
	virtual void Unk36();
	virtual void Unk37();
	virtual void Unk38();
	virtual void Unk39();
	virtual void Unk3A();
	virtual void Unk3B();
	virtual void PostError(const BSScript::ICachedErrorMessage& a_message, uint32_t a_stackID, uint32_t a_severity);  // 1E0
};

struct GameObject
{
	void FUN_1413431d0(void* a_argument);
};

struct ObjectManager;
extern ObjectManager* DAT_1458d3308;
GameObject* FUN_141374820(ObjectManager* a_manager);

extern const char DAT_142d93650[];  // error text

void FUN_1413b9ee0(VirtualMachine* a_vm, uint32_t a_stackID, void* a_unused, void* a_argument)
{
	GameObject* object = FUN_141374820(DAT_1458d3308);
	if (object) {
		object->FUN_1413431d0(a_argument);
	} else {
		BSScript::Internal::CachedErrorMessageImpl<const char*> message(DAT_142d93650);
		a_vm->PostError(message, a_stackID, 1);
	}
}
}   // namespace f4m_1413b9ee0
