// src/f4staging/f4blk_141330000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "Setting.h"

// @f4 0x141337010
namespace f4m_141337010 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct MemoryContextScope_141337010 {
    explicit MemoryContextScope_141337010(uint32_t a_context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
    ~MemoryContextScope_141337010() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

class BSFixedString;
namespace BSScript { class Object; }
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager> class BSTSmartPointer { public: T* ptr; };
typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr_141337010;

struct Table_141337010 {
    void FUN_14133b8a0(const BSFixedString& a_name, void* const& a_object);
};

namespace GameScript {
class MenuEventHandler {
public:
    void UnregisterForMenuOpenCloseEvent(const ObjectPtr_141337010& apObject, const BSFixedString& arMenuName);

    uint8_t unk00[0x28];
    BSSpinLock menuLock;   // +0x28
    Table_141337010 menuOpenCloseRegs;   // +0x30
};
}

// src: PC_PDB_2019 0x141337010
// When the object is set: removes its registration for that name, under the lock, with the memory context set to 0x12.
void GameScript::MenuEventHandler::UnregisterForMenuOpenCloseEvent(const ObjectPtr_141337010& apObject, const BSFixedString& arMenuName)
{
    if (apObject.ptr) {
        MemoryContextScope_141337010 context(0x12);
        BSAutoLock<BSSpinLock> guard(menuLock);
        void* object = const_cast<ObjectPtr_141337010*>(&apObject);
        menuOpenCloseRegs.FUN_14133b8a0(arMenuName, object);
    }
}
}   // namespace f4m_141337010

// @f4 0x1413371c0
namespace f4m_1413371c0 {
// src: PC_PDB_2019 0x1413371c0
// Adds a script object to the looks-menu listener array under the listener
// lock, with the thread's temporary heap selected for the allocation.

// The thread's current temporary-heap id (a thread-local word).
extern __declspec(thread) uint32_t DAT_146a8c9c0;

namespace BSScript
{
    class Object;
}

// Private stand-ins until include/ has these types (Q5).

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount): the pointer policy that
// keeps the pointee's own reference count.
struct BSTSmartPointerIntrusiveRefCount
{
    static void AddRef(BSScript::Object* apObject);
    static void Release(BSScript::Object* apObject);
};

// src: PC_PDB_2019 (BSTSmartPointer): a strong pointer to a reference-counted object.
template <class T, class TRefCountPolicy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

// src: PC_PDB_2019 (BSTArray): the engine's dynamic array of one element type.
template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t Add(const T& arItem);
};

namespace GameScript
{
    typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> MenuEventObjectPtr;

    // src: PC_PDB_2019 (GameScript::MenuEventHandler)
    class MenuEventHandler
    {
    public:
        void RegisterForLooksMenuEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject);

        uint8_t pad0[0x60];
        BSSpinLock LooksMenuEventLock;                                               // 0x60
        BSTArray<MenuEventObjectPtr, BSTArrayHeapAllocator> LooksMenuEventListeners; // 0x68
    };
}

// A spin-lock guard: locks the lock on construction and unlocks it on
// destruction.
class AutoLock
{
public:
    explicit AutoLock(BSSpinLock& arLock) : pLock(&arLock) { pLock->Lock(); }
    ~AutoLock()
    {
        if (pLock)
            pLock->Unlock();
    }

private:
    BSSpinLock* pLock;
};

// Selects the thread's temporary heap for the duration of a scope; the
// previous heap id is put back when the scope ends.
struct ScrapHeapScope
{
    explicit ScrapHeapScope(uint32_t aHeapID) : m_savedHeapID(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = aHeapID;
    }
    ~ScrapHeapScope() { DAT_146a8c9c0 = m_savedHeapID; }

    uint32_t m_savedHeapID;
};

void GameScript::MenuEventHandler::RegisterForLooksMenuEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject)
{
    if (!apObject.pPtr)
        return;

    ScrapHeapScope heapScope(0x12);
    AutoLock lock(LooksMenuEventLock);
    LooksMenuEventListeners.Add(apObject);
}
}   // namespace f4m_1413371c0

// @f4 0x141337420
namespace f4m_141337420 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct MemoryContextScope_141337420 {
    explicit MemoryContextScope_141337420(uint32_t a_context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
    ~MemoryContextScope_141337420() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

class BSFixedString;
namespace BSScript { class Object; }
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager> class BSTSmartPointer { public: T* ptr; };
typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr_141337420;

struct Table_141337420 {
    void FUN_14133b490(const BSFixedString& a_name, void* const& a_object);
};

namespace GameScript {
class MenuEventHandler {
public:
    void UnregisterForTutorialEvent(const ObjectPtr_141337420& apObject, const BSFixedString& arEventName);

    uint8_t unk00[0x80];
    BSSpinLock tutorialLock;   // +0x80
    Table_141337420 tutorialRegs;   // +0x88
};
}

// src: PC_PDB_2019 0x141337420
// When the object is set: removes its registration for that name, under the lock, with the memory context set to 0x12.
void GameScript::MenuEventHandler::UnregisterForTutorialEvent(const ObjectPtr_141337420& apObject, const BSFixedString& arEventName)
{
    if (apObject.ptr) {
        MemoryContextScope_141337420 context(0x12);
        BSAutoLock<BSSpinLock> guard(tutorialLock);
        void* object = const_cast<ObjectPtr_141337420*>(&apObject);
        tutorialRegs.FUN_14133b490(arEventName, object);
    }
}
}   // namespace f4m_141337420

// @f4 0x141337600
namespace f4m_141337600 {
// The thread's memory context.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Files the allocations of its scope under one memory context.
struct Unknown141337600ContextScope {
    explicit Unknown141337600ContextScope(uint32_t value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~Unknown141337600ContextScope() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};

template <class T>
class BSTEventSource;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

// Sent when a menu opens or closes.  src: PC_PDB_2019 (MenuOpenCloseEvent)
class MenuOpenCloseEvent {
public:
    BSFixedString MenuName;
    bool bOpening;
};

class LooksMenuEvent;
class TutorialEvent;

// The singleton bases.  src: RTTI (BSTSingletonSDM, BSTSingletonSDMBase, BSTSDMTraits, BSTSingletonSDMOpStaticBuffer)
template <class T>
struct BSTSingletonSDMOpStaticBuffer {
};

template <class T, class Op>
struct BSTSDMTraits {
};

template <class Traits, class Op>
struct BSTSingletonSDMBase : Traits, Op {
};

template <class T, template <class> class Op>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Op<T> >, Op<T> > {
};

namespace BSScript {
class IVirtualMachine;
}

// A BSTHashMap<BSFixedString, BSTSmartPointer<EventRegistrationObjectList> >.  src: PC_PDB_2019 (BSTScatterTable layout)
struct Unknown141337600RegistrationMap {
    void* unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    void* sentinel;
    void* unk20;
    void* entries;
};

// A BSTArray of script object pointers on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
class Unknown141337600ObjectArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

namespace GameScript {

class MenuEventHandler;

// What the lambda handed to GetFromMapCallAndClear captures: the handler, the menu's name and whether it opens.
struct Unknown141337600Captures {
    MenuEventHandler* pHandler;
    const BSFixedString* pMenuName;
    const bool* pOpening;
};

// GameScript::GetFromMapCallAndClear<BSFixedString, Internal::EventRegistrationObjectList, lambda>.
// src: PC_PDB_2019 0x14133b600
void FUN_14133b600(Unknown141337600RegistrationMap& arMap, const BSFixedString& arKeyToFind, const Unknown141337600Captures& aFunctor);

// Sends menu, looks menu and tutorial events to the scripts registered for them.  src: PC_PDB_2019 (GameScript::MenuEventHandler)
class MenuEventHandler : public BSTEventSink<MenuOpenCloseEvent>,
                         public BSTEventSink<LooksMenuEvent>,
                         public BSTEventSink<TutorialEvent>,
                         public BSTSingletonSDM<MenuEventHandler, BSTSingletonSDMOpStaticBuffer> {
public:
    virtual BSEventNotifyControl ProcessEvent(const MenuOpenCloseEvent& arEvt, BSTEventSource<MenuOpenCloseEvent>*);

    BSScript::IVirtualMachine* pVM;
    BSSpinLock MenuOpenCloseLock;
    Unknown141337600RegistrationMap MenuOpenCloseEvents;
    BSSpinLock LooksMenuEventLock;
    Unknown141337600ObjectArray LooksMenuEventListeners;
    BSSpinLock TutorialEventLock;
    Unknown141337600RegistrationMap TutorialEventListeners;
};

static_assert(sizeof(MenuEventHandler) == 184, "MenuEventHandler");

// Sends the menu event to the scripts registered for this menu.  src: PC_PDB_2019 0x141337600
BSEventNotifyControl MenuEventHandler::ProcessEvent(const MenuOpenCloseEvent& arEvt, BSTEventSource<MenuOpenCloseEvent>*)
{
    Unknown141337600ContextScope scope(0x12);
    bool bOpening = arEvt.bOpening;
    Unknown141337600Captures captures = { this, &arEvt.MenuName, &bOpening };
    BSAutoLock<BSSpinLock> lock(MenuOpenCloseLock);
    FUN_14133b600(MenuOpenCloseEvents, arEvt.MenuName, captures);
    return BSEventNotify_Continue;
}

}
}   // namespace f4m_141337600

// @f4 0x1413376c0
namespace f4m_1413376c0 {
// Visits every registered object under the owner's lock until the visitor asks to stop.

class Unknown1413376c0Object;
class Unknown1413376c0Arg;

void FUN_1426ed160(Unknown1413376c0Object* object);
int FUN_1426ed210(Unknown1413376c0Object* object);
void FUN_1426ebfa0(Unknown1413376c0Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413376c0Object.
class Unknown1413376c0Ref {
public:
    Unknown1413376c0Ref(const Unknown1413376c0Ref& other) : object(other.object)
    {
        if (object) {
            FUN_1426ed160(object);
        }
    }
    ~Unknown1413376c0Ref()
    {
        Unknown1413376c0Object* held = object;
        if (held && !FUN_1426ed210(held)) {
            FUN_1426ebfa0(held);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413376c0Object* object;
};

struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock& a_lock) :
        lock(&a_lock)
    {
        lock->Lock();
    }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A position in a BSTArray of object references.
struct Unknown1413376c0Iterator
{
    explicit Unknown1413376c0Iterator(Unknown1413376c0Ref* item) : item(item) {}
    Unknown1413376c0Iterator(const Unknown1413376c0Iterator& other) : item(other.item) {}
    ~Unknown1413376c0Iterator() {}

    bool operator!=(const Unknown1413376c0Iterator& other) const { return item != other.item; }
    Unknown1413376c0Iterator& operator++() { ++item; return *this; }
    Unknown1413376c0Ref& operator*() const { return *item; }

    Unknown1413376c0Ref* item;
};

// A BSTArray of object references.
struct Unknown1413376c0RefArray : BSTArrayHeapAllocator, BSTArrayBase
{
    Unknown1413376c0Ref* begin()
    {
        Unknown1413376c0Ref* first = 0;
        if (size) {
            first = static_cast<Unknown1413376c0Ref*>(data);
        }
        return first;
    }
    Unknown1413376c0Ref* end()
    {
        if (!size) {
            return 0;
        }
        return static_cast<Unknown1413376c0Ref*>(data) + size;
    }
};

class Unknown1413376c0Owner;

// The visitor applied to each object.
struct Unknown1413376c0Visitor
{
    int FUN_141338dd0(Unknown1413376c0Ref object);

    Unknown1413376c0Owner* owner;
    Unknown1413376c0Arg* argument;
};

// Applies the visitor to each object from first to the end of the array until it asks to stop.
inline void VisitObjects(Unknown1413376c0Iterator first, Unknown1413376c0RefArray& objects, Unknown1413376c0Visitor& visitor)
{
    Unknown1413376c0Ref* last = objects.end();
    for (; first != Unknown1413376c0Iterator(last); ++first) {
        if (visitor.FUN_141338dd0(*first) != 1) {
            break;
        }
    }
}

class Unknown1413376c0Base0
{
public:
    virtual ~Unknown1413376c0Base0();
};

class Unknown1413376c0Base1
{
public:
    virtual int FUN_1413376c0(Unknown1413376c0Arg* argument) = 0;
};

class Unknown1413376c0Owner : public Unknown1413376c0Base0, public Unknown1413376c0Base1
{
public:
    int FUN_1413376c0(Unknown1413376c0Arg* argument);

    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    BSSpinLock lock;
    Unknown1413376c0RefArray objects;
};

int Unknown1413376c0Owner::FUN_1413376c0(Unknown1413376c0Arg* argument)
{
    BSAutoLock guard(lock);
    Unknown1413376c0Visitor visitor = { this, argument };
    VisitObjects(Unknown1413376c0Iterator(objects.begin()), objects, visitor);
    return 0;
}
}   // namespace f4m_1413376c0

// @f4 0x141337860
namespace f4m_141337860 {
// GameScript::MenuEventHandler::DumpEventInformationToLog: builds the indented line prefix ("%s\t") and logs the
// handler line (kInfo), then under each lock dumps the menu open/close registrations, the looks-menu listeners whose
// handle is aObject (and whose type is aScriptName, if given), and the tutorial registrations.
// Port of LOSEventHandler::DumpEventInformationToLog 0x141330eb0 (same file family). No exception frame: no /EHsc.
// Q14: the two CachedErrorMessageImpl<lambda_...> vtables (0x142d90b70, 0x142d90b88) cannot bind by name (VC2012 lambda
// hashes depend on the source path), so a novtable stand-in installs extern DAT_<vtable> as the vptr (user OK 2026-12-03).
// The registration-map walks FUN_14133af40 / FUN_14133ae60 are lambda instantiations with no symbol: placeholders.

namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    unsigned int QLength() const;

    BSStringPool::Entry* pData;
};

class FixedLengthMemoryManagementPol;

// src: PC_PDB_2019 (BSStringT<char,64,FixedLengthMemoryManagementPol>: 64-byte buffer, pString +0x40, length/max +0x48)
template <class T, int SIZE, class Pol>
class BSStringT {
public:
    BSStringT() : pString(0), uiLength(0), uiMaxLength(0) {}
    int SPrintF(const char* apFormat, ...);
    const T* c_str() const { return pString ? pString : ""; }

    T Buffer[SIZE];
    T* pString;
    unsigned short uiLength;
    unsigned short uiMaxLength;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
    T* ptr;
public:
    T* operator->() const { return ptr; }
    T& operator*() const { return *ptr; }
    operator bool() const { return ptr != 0; }
};

template <class T>
class BSTArrayConstIterator {
    const T* current;
public:
    explicit BSTArrayConstIterator(const T* p) : current(p) {}
    bool operator!=(const BSTArrayConstIterator& rhs) const { return current != rhs.current; }
    const T& operator*() const { return *current; }
    BSTArrayConstIterator& operator++() { ++current; return *this; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayConstIterator<T> const_iterator;
    bool empty() const { return size == 0; }
    const_iterator begin() const {
        return const_iterator(empty() ? 0 : static_cast<const T*>(this->data));
    }
    const_iterator end() const {
        return const_iterator(empty() ? 0 : static_cast<const T*>(this->data) + size);
    }
};

namespace BSScript {
class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMessage(BSFixedString& arMessage) const = 0;
};

namespace Internal {
template <class T>
class __declspec(novtable) CachedErrorMessageVtable : public ICachedErrorMessage {
protected:
    // Q14: stand-in vptr store for the lambda-named vtable (see file header)
    CachedErrorMessageVtable() { *reinterpret_cast<const void* const**>(this) = T::Vtable(); }
};

template <class T>
class __declspec(novtable) CachedErrorMessageImpl : public CachedErrorMessageVtable<T> {
public:
    CachedErrorMessageImpl(const T& arFunctor) : rFunctor(arFunctor) {}
    virtual void GetErrorMessage(BSFixedString& arMessage) const;

    const T& rFunctor;                     // 08
    mutable BSFixedString sCachedMessage;  // 10
};
}

class ErrorLogger {
public:
    enum Severity { kInfo = 0, kWarning, kError, kFatal };

    template <class T>
    void PostError(const T& arFunctor, Severity aeSeverity) {
        PostCachedError(Internal::CachedErrorMessageImpl<T>(arFunctor), aeSeverity);
    }

private:
    void PostCachedError(const ICachedErrorMessage& arError, Severity aeSeverity);
};

class IVirtualMachine;

class Object {
public:
    unsigned __int64 GetHandle() const;
};

bool IsTypeOrParentType(const BSFixedString& aTypeName, const Object& aObject);
}

extern const void* const DAT_142d90b70[];   // vtable of CachedErrorMessageImpl<lambda_cf9010abb7164ecb03472e086f8f8daa>
extern const void* const DAT_142d90b88[];   // vtable of CachedErrorMessageImpl<lambda_911f8ecd3382cb7f1385e89dbf10f842>

class MenuOpenCloseEvent;
class LooksMenuEvent;
class TutorialEvent;
class BSTSingletonSDMOpStaticBuffer;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class T, class Buffer>
class BSTSingletonSDM {
    char cPad;
};

namespace GameScript {
class MenuEventHandler;

// the [aObject, &aScriptName, &arLogger, &indentedPrefix] closures of the two registration-map walks
struct RegistrationLogClosure_141337860 {
    unsigned __int64 aObject;
    const BSFixedString& aScriptName;
    BSScript::ErrorLogger& arLogger;
    const BSStringT<char, 64, FixedLengthMemoryManagementPol>& indentedPrefix;
};

namespace Internal {
class EventRegistrationObjectList;

// BSTHashMap<BSFixedString, BSTSmartPointer<EventRegistrationObjectList>>: an 8-byte head, then the scatter table
struct BSTScatterTableHead_141337860 {
    unsigned __int64 uiHead;
};

class RegistrationTable_141337860 {
public:
    void FUN_14133af40(const RegistrationLogClosure_141337860& arFunctor) const;   // ForEach with the menu open/close lambda
    void FUN_14133ae60(const RegistrationLogClosure_141337860& arFunctor) const;   // ForEach with the tutorial lambda
private:
    unsigned int uiPad08;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    const void* pSentinel;
    unsigned __int64 uiAllocPad;
    void* pEntries;
};

class RegistrationMap : public BSTScatterTableHead_141337860, public RegistrationTable_141337860 {
};
}

// the first log lambda's closure: [apLinePrefix]
struct DumpEventInformationClosure_141337860 {
    const char* apLinePrefix;
    static const void* const* Vtable() { return DAT_142d90b70; }
};

// the looks-menu listener lambda's closure: [&indentedPrefix, &spObject]
struct LooksMenuListenerClosure_141337860 {
    const BSStringT<char, 64, FixedLengthMemoryManagementPol>& indentedPrefix;
    const BSTSmartPointer<BSScript::Object>& spObject;
    static const void* const* Vtable() { return DAT_142d90b88; }
};

class MenuEventHandler : public BSTEventSink<MenuOpenCloseEvent>, public BSTEventSink<LooksMenuEvent>, public BSTEventSink<TutorialEvent>,
                         public BSTSingletonSDM<MenuEventHandler, BSTSingletonSDMOpStaticBuffer> {
public:
    void DumpEventInformationToLog(const char* apLinePrefix, unsigned __int64 aObject, const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const;
private:
    BSTSmartPointer<BSScript::IVirtualMachine> pVM;                    // 20
    mutable BSSpinLock MenuOpenCloseLock;                              // 28
    Internal::RegistrationMap MenuOpenCloseEvents;                     // 30
    mutable BSSpinLock LooksMenuEventLock;                             // 60
    BSTArray<BSTSmartPointer<BSScript::Object> > LooksMenuEventListeners;   // 68
    mutable BSSpinLock TutorialEventLock;                              // 80
    Internal::RegistrationMap TutorialEventListeners;                  // 88
};
}

// src: PC_PDB_2019 0x141337860
void GameScript::MenuEventHandler::DumpEventInformationToLog(const char* apLinePrefix, unsigned __int64 aObject, const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const {
    BSStringT<char, 64, FixedLengthMemoryManagementPol> indentedPrefix;
    indentedPrefix.SPrintF("%s\t", apLinePrefix);
    DumpEventInformationClosure_141337860 kFunctor = { apLinePrefix };
    arLogger.PostError(kFunctor, BSScript::ErrorLogger::kInfo);
    {
        BSAutoLock<BSSpinLock> kLocker(MenuOpenCloseLock);
        RegistrationLogClosure_141337860 kMenuFunctor = { aObject, aScriptName, arLogger, indentedPrefix };
        MenuOpenCloseEvents.FUN_14133af40(kMenuFunctor);
    }
    {
        BSAutoLock<BSSpinLock> kLocker(LooksMenuEventLock);
        for (auto& spObject : LooksMenuEventListeners) {
            if (spObject && spObject->GetHandle() == aObject && (aScriptName.QLength() == 0 || BSScript::IsTypeOrParentType(aScriptName, *spObject))) {
                LooksMenuListenerClosure_141337860 kListenerFunctor = { indentedPrefix, spObject };
                arLogger.PostError(kListenerFunctor, BSScript::ErrorLogger::kInfo);
            }
        }
    }
    {
        BSAutoLock<BSSpinLock> kLocker(TutorialEventLock);
        RegistrationLogClosure_141337860 kTutorialFunctor = { aObject, aScriptName, arLogger, indentedPrefix };
        TutorialEventListeners.FUN_14133ae60(kTutorialFunctor);
    }
}
}   // namespace f4m_141337860

// @f4 0x141337c20
namespace f4m_141337c20 {
// Visits every entry of a hash table with a callback, then empties the table.

// A reference-counted object; the class is not identified yet.
class Unknown141337c20Object;

int FUN_1426ed210(Unknown141337c20Object* object);
void FUN_1426ebfa0(Unknown141337c20Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

// Files the thread's allocations under another memory context while it lives.
struct ContextScope_141337c20 {
    ContextScope_141337c20(uint32_t value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~ContextScope_141337c20() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// One slot of the table; `next` is null while the slot is free.
struct Entry_141337c20 {
    Unknown141337c20Object* value;
    Entry_141337c20* next;
};

void FUN_1413033a0(Entry_141337c20* entry, Entry_141337c20* key);

// Walks the used slots of the table.
struct Iterator_141337c20 {
    Iterator_141337c20(Entry_141337c20* first, uint32_t count) : current(0), end(0)
    {
        if (first) {
            current = first;
            end = first + count;
            SkipFree();
        }
    }

    bool OnFreeSlot() const { return current < end && !current->next; }
    void SkipFree()
    {
        while (OnFreeSlot()) {
            ++current;
        }
    }
    Iterator_141337c20& operator++()
    {
        do {
            ++current;
        } while (OnFreeSlot());
        return *this;
    }

    Entry_141337c20* current;
    Entry_141337c20* end;
};

class Unknown141337c20Vm;
class Unknown141337c20Arg;
class Unknown141337c20Value;

// The state the callback reads.
struct Visitor_141337c20 {
    Unknown141337c20Vm* vm;
    Unknown141337c20Arg* argument;
    Unknown141337c20Value** value;
};

// Returns 1 to keep walking.
int FUN_141338250(Visitor_141337c20* visitor, Entry_141337c20* entry);

class Unknown141337c20Table {
public:
    Iterator_141337c20 begin()
    {
        return Iterator_141337c20(entries, capacity);
    }
    Entry_141337c20* end() { return entries ? entries + capacity : 0; }

    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint64_t unk20;
    uint64_t unk28;
    Entry_141337c20* entries;
};

void FUN_141337c20(Unknown141337c20Table* table, Unknown141337c20Vm* vm, Unknown141337c20Arg* argument, Unknown141337c20Value* value)
{
    ContextScope_141337c20 context(18);
    Visitor_141337c20 visitor = { vm, argument, &value };
    Iterator_141337c20 it = table->begin();
    Entry_141337c20* last = table->end();
    int result = 1;
    for (; it.current != last && result == 1; ++it) {
        result = FUN_141338250(&visitor, it.current);
    }
    Entry_141337c20* entry = table->entries;
    if (entry) {
        uint32_t i = table->capacity;
        while (i) {
            --i;
            if (entry->next) {
                FUN_1413033a0(entry, entry);
                Unknown141337c20Object* held = entry->value;
                entry->next = 0;
                if (held && !FUN_1426ed210(held)) {
                    FUN_1426ebfa0(held);
                    if (DAT_1438cce00 != 2) {
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    }
                    DAT_1438cc980.Deallocate(held, false);
                }
            }
            ++entry;
        }
    } else {
        table->capacity = 0;
    }
    table->free = table->capacity;
    table->lastFree = table->capacity;
}
}   // namespace f4m_141337c20
