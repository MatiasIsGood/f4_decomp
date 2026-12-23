// src/f4staging/f4blk_141710000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "BSTArray.h"
#include <string.h>

// @f4 0x141711150
namespace f4m_141711150 {
extern "C" {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
}

struct AutoMemContext {
    uint32_t prev;
    AutoMemContext(uint32_t ctx) throw() { // Q14: target has no EH frame
        prev = DAT_146a8c9c0;
        DAT_146a8c9c0 = ctx;
    }
    ~AutoMemContext() throw() { // Q14: target has no EH frame
        DAT_146a8c9c0 = prev;
    }
};

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

class BSAnimationDBData;

namespace BShkbHkxDB {
struct DBTraits {};
}

namespace BSResource {
class IEntryDB {
public:
    class PostFlushNotify {
    public:
        virtual ~PostFlushNotify() throw(); // Q14: target has no EH frame
        virtual bool OnPostFlush() throw(); // Q14: target has no EH frame
    };
};

template <class T>
class EntryDB {};

template <class Traits, class DB>
class EntryDBTraits {
public:
    struct CArgs {};
};

template <class T, class Args>
class Entry {};

template <class EntryT, class DBT>
class RHandleType {
public:
    void* pEntry;
};
}

typedef BSResource::RHandleType<
    BSResource::Entry<
        BSAnimationDBData*,
        BSResource::EntryDBTraits<
            BShkbHkxDB::DBTraits,
            BSResource::EntryDB<BShkbHkxDB::DBTraits>
        >::CArgs
    >,
    BSResource::EntryDB<BShkbHkxDB::DBTraits>
> HkxDBHandle;

template <class T>
class NiPointer {
public:
    T* m_pObject;

    NiPointer(T* pObject = 0) throw() { // Q14: target has no EH frame
        m_pObject = pObject;
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }

    NiPointer(const NiPointer& ptr) throw() { // Q14: target has no EH frame
        T* p = ptr.m_pObject;
        m_pObject = p;
        if (p) {
            p->IncRefCount();
        }
    }

    ~NiPointer() throw() { // Q14: target has no EH frame
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* pObject) throw() { // Q14: target has no EH frame
        T* pTmp = m_pObject;
        if (pTmp != pObject) {
            if (pObject) {
                pObject->IncRefCount();
            }
            m_pObject = pObject;
            if (pTmp) {
                pTmp->DecRefCount();
            }
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& ptr) throw() { // Q14: target has no EH frame
        return operator=(ptr.m_pObject);
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

struct BSTSmartPointerGamebryoRefCount {
    template <class T>
    static void IncrementRef(T* p) throw() { // Q14: target has no EH frame
        _InterlockedIncrement(&p->refCount);
    }
    template <class T>
    static void DecrementRef(T* p) throw() { // Q14: target has no EH frame
        if (p) {
            p->DecRefCount();
        }
    }
};

template <class T, class RefCountPolicy = BSTSmartPointerGamebryoRefCount>
class BSTSmartPointer {
public:
    T* ptr;

    BSTSmartPointer() throw() : ptr(0) {} // Q14: target has no EH frame
    BSTSmartPointer(const BSTSmartPointer& other) throw() : ptr(other.ptr) { // Q14: target has no EH frame
        if (ptr) {
            RefCountPolicy::IncrementRef(ptr);
        }
    }
    ~BSTSmartPointer() throw() { // Q14: target has no EH frame
        RefCountPolicy::DecrementRef(ptr);
    }

    BSTSmartPointer& operator=(T* p) throw() { // Q14: target has no EH frame
        T* old = ptr;
        if (old != p) {
            if (p) {
                RefCountPolicy::IncrementRef(p);
            }
            ptr = p;
            RefCountPolicy::DecrementRef(old);
        }
        return *this;
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& other) throw() { // Q14: target has no EH frame
        return operator=(other.ptr);
    }

    T* operator->() const { return ptr; }
    operator bool() const { return ptr != 0; }
};

class BSSubBehaviorGraphSingletonData {
public:
    virtual ~BSSubBehaviorGraphSingletonData() throw(); // Q14: target has no EH frame
    char pad_0008[0x28];
    long refCount;

    void IncRefCount() {
        _InterlockedIncrement(&refCount);
    }
    unsigned int DecRefCount() throw() { // Q14: target has no EH frame
        unsigned int uiCount = _InterlockedDecrement(&refCount);
        if (!uiCount) {
            delete this;
        }
        return uiCount;
    }

    void OnLoadFinished() throw(); // Q14: target has no EH frame
};

class QueuedFile {
public:
    virtual ~QueuedFile() throw(); // Q14: target has no EH frame
    char pad_0008[0x07];
    uint8_t priority;
    char pad_0010[0x20];
    long refCount;
    char pad_0034[0x2C];

    unsigned int DecRefCount() throw() { // Q14: target has no EH frame
        unsigned int uiCount = _InterlockedDecrement(&refCount);
        if (!uiCount) {
            delete this;
        }
        return uiCount;
    }

    void QueueMe() throw(); // Q14: target has no EH frame
};

template <class T>
class BSAutoQueuedResourceCollection {
public:
    BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> spCollection;
    QueuedFile* pParent;
    uint32_t priority;

    BSAutoQueuedResourceCollection(QueuedFile* parent, uint8_t prio) throw() // Q14: target has no EH frame
        : spCollection() {
        pParent = parent;
        priority = prio;
    }

    virtual ~BSAutoQueuedResourceCollection() throw() { // Q14: target has no EH frame
        if (spCollection) {
            spCollection->QueueMe();
        }
    }

    const BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount>& operator->() throw(); // Q14: target has no EH frame
};

struct QueuedSubBehaviorEntry {
    HkxDBHandle handle;
    BSFixedString name;
    uint64_t extra;
};

template <class T, uint32_t N>
class SmallResourceArray {
public:
    uint32_t capacity;
    uint32_t pad_04;
    union {
        T* heap;
        char local[sizeof(T) * N];
    } data;
    uint32_t count;

    __forceinline const T* Data() const {
        return (capacity >> 31) ? reinterpret_cast<const T*>(data.local) : data.heap;
    }

    __forceinline const T& operator[](uint32_t idx) const {
        return Data()[idx];
    }
};

namespace BShkbHkxDB {

class QueuedHandles : public QueuedFile, public BSResource::IEntryDB::PostFlushNotify {
public:
    char pad_0068[0x20];
    SmallResourceArray<QueuedSubBehaviorEntry, 2> resources;
    char pad_00c8[0x18];

protected:
    template <class F>
    void ForEachLoadedHandle(F& arFunctor) const throw(); // Q14: target has no EH frame
};

template <class F>
void QueuedHandles::ForEachLoadedHandle(F& arFunctor) const throw() { // Q14: target has no EH frame
    BSContainer::ForEachResult res = BSContainer::kContinue;
    for (uint32_t i = 0; i < resources.count && res == BSContainer::kContinue; ++i) {
        res = arFunctor(resources[i].name, resources[i].handle);
    }
}

}

namespace {

class QueuedSubBehaviorHandles;

struct LoadAppropriateDataFunctor {
    BSSubBehaviorGraphSingletonData* pData;
    BSAutoQueuedResourceCollection<QueuedSubBehaviorHandles>* pCollection;
    bool bMore;

    LoadAppropriateDataFunctor(const NiPointer<BSSubBehaviorGraphSingletonData>& data,
                               BSAutoQueuedResourceCollection<QueuedSubBehaviorHandles>* coll) throw() { // Q14: target has no EH frame
        pData = data;
        pCollection = coll;
        bMore = false;
    }

    BSContainer::ForEachResult operator()(const BSFixedString& name, const HkxDBHandle& handle) throw(); // Q14: target has no EH frame
};

class QueuedSubBehaviorHandles : public BShkbHkxDB::QueuedHandles {
public:
    NiPointer<BSSubBehaviorGraphSingletonData> spData;

private:
    // Processes completed sub-behavior handle loads and queues follow-up loads or finalizes.
    // src: symbol index (?DoOnCollectionFinished@QueuedSubBehaviorHandles@?A0x011e4942@@EEAAXXZ)
    virtual void DoOnCollectionFinished();
};

void QueuedSubBehaviorHandles::DoOnCollectionFinished() {
    AutoMemContext memCtx(0x73);
    NiPointer<BSSubBehaviorGraphSingletonData> localData(spData);
    if (localData) {
        BSAutoQueuedResourceCollection<QueuedSubBehaviorHandles> nextCollection(this, priority);
        LoadAppropriateDataFunctor functor(localData, &nextCollection);
        ForEachLoadedHandle(functor);
        if (functor.bMore) {
            nextCollection->spData = localData;
        } else {
            localData->OnLoadFinished();
        }
    }
    spData = 0;
}

}
}   // namespace f4m_141711150

// @f4 0x141711330
namespace f4m_141711330 {
struct FixedString;
struct TextField;

// Menu with a text field and a pending-update flag.
struct TextMenu
{
    uint8_t headerData[0x158];
    TextField* field;        // 0x158
    uint8_t pad160[0x44];
    bool needsUpdate;        // 0x1a4
};

// Callback state: the menu it updates.
struct SetTextCallback
{
    TextMenu* menu;

    int FUN_141711330(const FixedString& text);
};

const char* FUN_141b41fe0(const FixedString& text);
void FUN_1414a7990(TextField* field, const char* text);

// Puts the text into the menu's field when it has one and marks the menu for update.
int SetTextCallback::FUN_141711330(const FixedString& text)
{
    if (menu->field)
        FUN_1414a7990(menu->field, FUN_141b41fe0(text));
    menu->needsUpdate = true;
    return 1;
}
}   // namespace f4m_141711330

// @f4 0x141711600
namespace f4m_141711600 {
// Real name: anonymous namespace::GetAnimationFilenameFromPath  // src: PC_PDB_2019 0x141711600
// Splits an animation file path into its extension and the extension-less filename.

// src: PDB 1.10.155 BSStaticStringT<260>
struct StaticString260
{
    char pMemberString[260];
    const char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

extern "C" {
extern const unsigned char DAT_142c4bb83[];

bool FUN_14003b0a0(StaticString260* self, const char* text, unsigned __int64 length);
bool FUN_141b457e0(const char* path, StaticString260* directory, StaticString260* filename);
bool FUN_141b458a0(const char* path, StaticString260* name, StaticString260* extension);
BSFixedString* FUN_141b41d40(BSFixedString* self, const char* text);
BSFixedString& FUN_141b41fc0(BSFixedString* self, BSFixedString&& other);
void FUN_141b41e60(BSFixedString* self);
}

void FUN_141711600(const char* apAnimationFilePath, StaticString260* arFilenameWithExtension,
                   BSFixedString* arFilenameSansExtension)
{
    StaticString260 tempString;
    StaticString260 animNameWithoutExtension;

    tempString.pString = nullptr;
    animNameWithoutExtension.pString = nullptr;
    animNameWithoutExtension.sLen = 0;
    animNameWithoutExtension.sMaxLen = 0;
    tempString.sLen = 0;
    tempString.sMaxLen = 0;

    FUN_14003b0a0(arFilenameWithExtension, apAnimationFilePath, 0);

    const char* animationName = reinterpret_cast<const char*>(DAT_142c4bb83);
    const char* pathForSplit =
        arFilenameWithExtension->pString ? arFilenameWithExtension->pString : animationName;
    FUN_141b457e0(pathForSplit, &tempString, arFilenameWithExtension);

    const char* pathForExtension =
        arFilenameWithExtension->pString ? arFilenameWithExtension->pString : animationName;
    FUN_141b458a0(pathForExtension, &animNameWithoutExtension, &tempString);

    if (animNameWithoutExtension.pString != nullptr)
        animationName = animNameWithoutExtension.pString;

    BSFixedString nameHolder;
    BSFixedString* constructed = FUN_141b41d40(&nameHolder, animationName);
    FUN_141b41fc0(arFilenameSansExtension, static_cast<BSFixedString&&>(*constructed));
    FUN_141b41e60(&nameHolder);
}
}   // namespace f4m_141711600

// @f4 0x1417116f0
namespace f4m_1417116f0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1417116f0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1417116f0

// @f4 0x141711780
namespace f4m_141711780 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141711780(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141711780

// @f4 0x1417117d0
namespace f4m_1417117d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1417117d0(ManagedObject* const& object)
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
}   // namespace f4m_1417117d0

// @f4 0x1417119b0
namespace f4m_1417119b0 {
extern "C" void* DAT_142c4a948;
extern "C" void* DAT_142c496c8;
extern "C" void FUN_141b41d70(void* dst, void* src);

struct Cls_140bd1e20 {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
};

extern "C" uint32_t FUN_1417119b0(Cls_140bd1e20* self, void* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(reinterpret_cast<BSTArrayHeapAllocator*>(self));
    functor.allocator = reinterpret_cast<BSTArrayHeapAllocator*>(self);
    *reinterpret_cast<void**>(&functor) = &DAT_142c4a948;
    uint32_t index = reinterpret_cast<BSTArrayBase*>(&self->size)->AddUninitialized(functor, self->capacity, 8);
    *reinterpret_cast<void**>(&functor) = &DAT_142c496c8;
    if (index != 0xFFFFFFFFU) {
        void* slot = reinterpret_cast<uint8_t*>(self->data) + static_cast<uint64_t>(index) * 8;
        if (slot != nullptr) {
            FUN_141b41d70(slot, item);
        }
    }
    return index;
}
}   // namespace f4m_1417119b0

// @f4 0x141711a30
namespace f4m_141711a30 {
struct Object;
struct Object2;

struct Object
{
    void** m0;
    int m8;
    uint8_t padc[0x4];
    unsigned char m10;
};

struct Object2
{
    void* m0;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern unsigned char DAT_142c496c8;
extern unsigned char DAT_142c4a948[];
Object2* FUN_1414b0180(void*, void*);
void FUN_1414b01c0(Object2*);
int FUN_141b10d80(void*, void*, int, int);
void FUN_141b41d40(void*, unsigned __int64);

int FUN_141711a30(Object* apArg1, void* apArg2)
{
    StackObj20 tmp;
    __int64 tmp2;
    int value = apArg1->m8;
    tmp.m8 = apArg1;
    tmp.m0 = DAT_142c4a948;
    unsigned int result = FUN_141b10d80(&apArg1->m10, &tmp, value, 8);
    tmp.m0 = &DAT_142c496c8;
    if (result != -1)
    {
        Object2* result2 = FUN_1414b0180(&tmp2, apArg2);
        void** dest = apArg1->m0 + result;
        Object2* result3 = result2;
        if (dest)
        {
            FUN_141b41d40(dest, ((unsigned __int64)result3->m0) & 0xfffffffffffffffe);
        }
        FUN_1414b01c0(result3);
    }
    FUN_1414b01c0((Object2*)apArg2);
    return result;
}
}   // namespace f4m_141711a30

// @f4 0x141711ae0
namespace f4m_141711ae0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_141711ae0
{
    explicit ScopedMemoryContext_141711ae0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141711ae0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class BSSubBehaviorGraphSingletonData
{
public:
    virtual ~BSSubBehaviorGraphSingletonData();
    char pad08[0x30 - 8];
    volatile long m_uiRefCount;     // 0x30
};

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

template <class T>
class NiPointer
{
public:
    NiPointer(const NiPointer& other) throw() : m_pObject(other.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement((long*)&m_pObject->m_uiRefCount);
    }
    ~NiPointer() throw()
    {
        if (m_pObject && AtomicDecrement((long*)&m_pObject->m_uiRefCount) == 0)
            delete m_pObject;
    }
    T* m_pObject;
};

template <class T, int N>
class QueueWithOverflow
{
public:
    void Push(const T& item) throw();
    char data[0xF00];
};

class IGCQueue_141711ae0
{
public:
    virtual bool IsEnabled();
};

class CleanupQueue_141711ae0 : public IGCQueue_141711ae0
{
public:
    char pad08[0x80 - 8];
    QueueWithOverflow<NiPointer<BSSubBehaviorGraphSingletonData>, 64> ItemQueue;   // 0x80
};

void FUN_141711ae0(IGCQueue_141711ae0* collection, const NiPointer<BSSubBehaviorGraphSingletonData>& aObject, CleanupQueue_141711ae0& aQueue)
{
    if (collection->IsEnabled())
    {
        ScopedMemoryContext_141711ae0 scope(0x73);
        aQueue.ItemQueue.Push(aObject);
    }
    else
    {
        ScopedMemoryContext_141711ae0 scope(0x73);
        NiPointer<BSSubBehaviorGraphSingletonData> discarded(aObject);
    }
}
}   // namespace f4m_141711ae0

// @f4 0x141711b80
namespace f4m_141711b80 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_141711b80: hash a 64-bit value with the supplied seed.
uint32_t FUN_141711b80(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_141711b80

// @f4 0x141711ba0
namespace f4m_141711ba0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_141711ba0(Key** key, int flags, Context* context)
{
    Handle handle;
    FUN_141b10830(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_141711ba0

// @f4 0x141711bc0
namespace f4m_141711bc0 {
struct RefObj_141711bc0 {
    virtual ~RefObj_141711bc0();
    uint8_t unk08[0x28];
    volatile long refCount;
};

struct NiPtr_141711bc0 {
    RefObj_141711bc0* ptr;

    __forceinline ~NiPtr_141711bc0() {
        RefObj_141711bc0* p = ptr;
        if (p) {
            long c = _InterlockedExchangeAdd(&p->refCount, -1) - 1;
            if (c == 0) {
                delete p;
            }
        }
    }

};

struct ScatterEntry_141711bc0 {
    uint64_t key;
    NiPtr_141711bc0 value;
    ScatterEntry_141711bc0* next;

    __forceinline ~ScatterEntry_141711bc0() {
        next = 0;
    }
};

struct AlwaysMatch_141711bc0 {};

struct ScatterTable_141711bc0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141711bc0* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_141711bc0* entries, uint32_t hash, const uint64_t* key, AlwaysMatch_141711bc0* pred);
};

// src: PC_PDB_2019 0x141711bc0
bool ScatterTable_141711bc0::ConditionalRemoveAt(ScatterEntry_141711bc0* entries, uint32_t hash, const uint64_t* key, AlwaysMatch_141711bc0* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_141711bc0* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_141711bc0* prev = 0;
            do {
                if (cur->key == *key) {
                    ScatterEntry_141711bc0* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry_141711bc0();
                    } else {
                        cur->~ScatterEntry_141711bc0();
                        memcpy_s(cur, sizeof(ScatterEntry_141711bc0), next, sizeof(ScatterEntry_141711bc0));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141711bc0

// @f4 0x141711d10
namespace f4m_141711d10 {
extern void FUN_1414b01c0(uint64_t);
extern void FUN_141b41d40(uint64_t, uint64_t);

void FUN_141711d10(int64_t *argument1,uint32_t argument2,uint32_t argument3,uint64_t *argument4)
{
  int64_t value1;
  uint64_t value2;

  value1 = *argument1 + (uint64_t)argument2 * 8;
  if (argument3 != 0) {
    value2 = (uint64_t)argument3;
    do {
      if (value1 != 0) {
        FUN_141b41d40((uint64_t)(value1), (uint64_t)(*argument4 & 0xfffffffffffffffe));
      }
      value1 = value1 + 8;
      value2 = value2 - 1;
    } while (value2 != 0);
  }
  FUN_1414b01c0((uint64_t)(argument4));
  return;
}
}   // namespace f4m_141711d10

// @f4 0x141711d70
namespace f4m_141711d70 {
extern "C" bool FUN_141b42020(void* a, uint64_t b);

struct Cls_141711d70 {
    void** data;
    uint8_t unk08[8];
    uint32_t count;
};

extern "C" uint32_t FUN_141711d70(Cls_141711d70* self, uint64_t* key, uint32_t start)
{
    uint32_t count = self->count;
    uint32_t idx = 0xFFFFFFFF;
    uint32_t i = start;
    while (i < count && idx == 0xFFFFFFFF) {
        void** data = self->data;
        uint64_t k = *key & 0xFFFFFFFFFFFFFFFEULL;
        if (FUN_141b42020(&data[i], k)) {
            idx = i;
        }
        ++i;
    }
    return idx;
}
}   // namespace f4m_141711d70

// @f4 0x141711df0
namespace f4m_141711df0 {
struct Target_141711df0
{
    char pad[0x158];
    void* field158;         // 0x158
    char pad160[0x1a4 - 0x160];
    uint8_t dirty;          // 0x1a4
};

struct Visitor_141711df0
{
    Target_141711df0* target;
};

struct Name_141711df0
{
    const char* value;
};

const char* FUN_141b41fe0(Name_141711df0* name);
void FUN_1414a7990(void* list, const char* value);

struct NameArray_141711df0
{
    Name_141711df0* data;       // 0x00
    char pad08[8];
    uint32_t size;              // 0x10

    Name_141711df0* begin() { return size == 0 ? 0 : data; }
    Name_141711df0* end() { return size == 0 ? 0 : data + size; }

    int FUN_141711df0(Visitor_141711df0* visitor);
};

int NameArray_141711df0::FUN_141711df0(Visitor_141711df0* visitor)
{
    Name_141711df0* it = begin();
    Name_141711df0* last = end();
    for (; it != last; ++it)
    {
        if (visitor->target->field158)
            FUN_1414a7990(visitor->target->field158, FUN_141b41fe0(it));
        visitor->target->dirty = 1;
    }
    return 1;
}
}   // namespace f4m_141711df0

// @f4 0x141711e70
namespace f4m_141711e70 {
// ForEachLoadedHandle: run a functor over the queued handles that have loaded.

struct QueuedHandle {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
};

// The functor is a separate function in the anonymous namespace; it is bound by
// its address.  It returns 1 to keep going.
extern int FUN_1417141d0(void* functor, void* next, void* current);

// Small array whose first two elements live in the object itself.
template <class T, int N>
class SmallArray {
public:
    uint32_t GetSize() const { return m_size; }

    T& operator[](uint32_t index) { return Data()[index]; }

    T* Data() { return (m_capacityAndFlags >> 31) != 0 ? m_inline : m_data; }

private:
    uint32_t m_capacityAndFlags;   // bit 31 says the storage is inline
    union {
        T* m_data;
        T m_inline[N];
    };
    uint32_t m_size;
};

// Stand-in for BShkbHkxDB::QueuedHandles while the shared header is built.
class QueuedHandles {
public:
    uint8_t m_unknown0[0x88];
    SmallArray<QueuedHandle, 2> m_handles;   // 0x88: flags, storage at 0x90, size at 0xc0
};

int FUN_141711e70(QueuedHandles* self, void* functor)
{
    int result = 1;
    for (uint32_t i = 0; i < self->m_handles.GetSize() && result == 1; ++i) {
        result = FUN_1417141d0(functor, &self->m_handles[i].field_08, &self->m_handles[i].field_00);
    }
    return result;
}
}   // namespace f4m_141711e70

// @f4 0x141711ef0
namespace f4m_141711ef0 {
// src: PC_PDB_2019 (BSSubBehaviorGraphSingletonData, reduced: virtual destructor, reference count at +0x30)
class BSSubBehaviorGraphSingletonData
{
public:
    virtual ~BSSubBehaviorGraphSingletonData();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            delete this;
    }

    char m_unk08[0x28];
    volatile long m_uiRefCount;   // 30
};

// src: PC_PDB_2019 (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& ptr)
    {
        T* pObject = ptr.m_pObject;
        T* pOld = m_pObject;
        if (pOld != pObject)
        {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

// src: PC_PDB_2019
struct SubgraphHandle
{
    unsigned __int64 ulHandle;

    bool operator==(const SubgraphHandle& rhs) const { return ulHandle == rhs.ulHandle; }
};

// src: PC_PDB_2019
template <class Key, class T>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    T value;
};

// src: PC_PDB_2019
template <class Key, class T, template <class, class> class Storage>
struct BSTScatterTableEntry : public Storage<Key, T>
{
    BSTScatterTableEntry* pNext;
};

// src: PC_PDB_2019
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PC_PDB_2019
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: PC_PDB_2019
template <class Key, class T, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef HashPolicy hasher;
    typedef Key key_type;
    typedef BSTScatterTableEntry<Key, T, Storage> entry_type;
};

// src: PC_PDB_2019
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hasher
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::entry_type entry_type;

    template <class V>
    bool GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& aKey, V& aValue) const
    {
        const entry_type* pResult = 0;
        if (apTable)
        {
            const entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == aKey)
                    {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        bool bFound = pResult != 0;
        if (bFound)
            aValue = pResult->value;
        return bFound;
    }

    unsigned int uiSize;          // 04
    unsigned int uiFree;          // 08
    unsigned int uiLastFree;      // 0c
    entry_type* pTerminator;      // 10
};

typedef BSTScatterTableTraits<SubgraphHandle, NiPointer<BSSubBehaviorGraphSingletonData>, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<SubgraphHandle>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<SubgraphHandle, NiPointer<BSSubBehaviorGraphSingletonData>, BSTScatterTableDefaultKVStorage> >,
    8> SubgraphSingletonTableTraits;

// src: PC_PDB_2019 0x141711ef0
template bool BSTScatterTableKernel<SubgraphSingletonTableTraits>::GetAt<NiPointer<BSSubBehaviorGraphSingletonData> >(
    const BSTScatterTableKernel<SubgraphSingletonTableTraits>::entry_type* apTable, unsigned int auiHashValue,
    const SubgraphHandle& aKey, NiPointer<BSSubBehaviorGraphSingletonData>& aValue) const;
}   // namespace f4m_141711ef0

// @f4 0x141711f90
namespace f4m_141711f90 {
struct Object
{
    void** entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

bool FUN_141b42020(void** entry, void* value);

bool FUN_141711f90(Object* object, void** target)
{
    uint32_t index = 0;
    uint32_t count = object->count;
    int found = -1;
    if (count)
    {
        do
        {
            if (found != -1)
                break;
            if (FUN_141b42020(&object->entries[index], (void*)((uintptr_t)*target & ~1)))
                found = (int)index;
            ++index;
        } while (index < count);
    }
    return found != -1;
}
}   // namespace f4m_141711f90
