#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSScrapArray.h"
#include "Actor.h"
#include "BSTArray_inst.h"
#include "ScriptLocals.h"
#include "SCRIPT_PARAMETER.h"

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > ActorHandle;
// GetActorHandle takes the actor followed by the address of its return object.
extern ActorHandle* FUN_140d89690(Actor*, ActorHandle*);
#include "NiPointer.h"
class QueuedFile {
public:
    virtual ~QueuedFile();
    unsigned __int64 iKey;
    QueuedFile* pLeft;
    QueuedFile* pRight;
    QueuedFile** ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile long iRefCount;
    void QueueMe();
};
class QueuedReference : public QueuedFile {
public:
    char queueState[0x318 - sizeof(QueuedFile)];
    Actor* reference;
};
struct IteratorBase { ~IteratorBase() {} };
template <class T> struct ArrayIterator : IteratorBase {
    T* ptr;
    ArrayIterator(T* p) : ptr(p) {}
    ArrayIterator& operator++() { ++ptr; return *this; }
    T& operator*() const { return *ptr; }
    bool operator!=(const ArrayIterator& rhs) const { return ptr != rhs.ptr; }
};

template<class T, class Allocator> class ActorArray : public BSTArray<T, Allocator> {
public:
    T* items() const { return static_cast<T*>(this->data); }
    T& operator[](unsigned i) { return items()[i]; }
    ArrayIterator<T> begin() const {
        T* first = 0;
        if (this->size) first = items();
        return first;
    }
    template<class F> void ForEach(F f) const {
        for (T& item : *this) {
            if (!f(item)) break;
        }
    }
    ArrayIterator<T> end() const {
        T* last;
        if (!this->size) last = 0;
        else last = items() + this->size;
        return ArrayIterator<T>(last);
    }
};
template<class T> class BSScrapArray : public ActorArray<T, BSScrapArrayAllocator> {
public:
    template<class F> void ForEach(F f) const {
        T* first = this->items();
        if (!this->size) first = 0;
        ArrayIterator<T> it(first);
        T* limit = 0;
        if (this->size) limit = this->items() + this->size;
        ArrayIterator<T> last(limit);
        for (; it != last; ++it) {
            if (!f(*it)) break;
        }
    }
    explicit BSScrapArray(unsigned reserve) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
        this->InitialReserve(allocator, reserve, sizeof(T));
    }
    void Add(const T& value) {
        unsigned count = this->capacity;
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
        unsigned i = this->AddUninitialized(allocator, count, sizeof(T));
        new (this->items() + i) T(value);
    }
    ~BSScrapArray() {
        if (this->data) {
            T* item = this->items();
            unsigned count = this->size;
            if (count) {
                size_t remaining = count;
                do { item->~T(); ++item; } while (--remaining);
            }
            this->Deallocate();
            this->size = 0;
        }
    }
};
class ProcessLists {
public:
    char actorLists[0xa0];
    ActorArray<ActorHandle, BSTArrayHeapAllocator>* processActors[2];
};
extern ProcessLists* DAT_1458cee98;
extern unsigned DAT_1436f1050;
extern Actor* DAT_145aa4388;
extern unsigned FUN_14053c7b0(BSTArray<ActorHandle, BSScrapArrayAllocator>&, const ActorHandle&);
class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();
    void* Buffer;
    unsigned iBufferSize, iBufferPosition;
};
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
    BGSSaveFormBuffer();
    unsigned iFormID, uiDataSize, uiUncompressedSize, iChangeFlags;
    TESForm* pForm;
};
class BGSLoadGameBuffer {
public:
    BGSLoadGameBuffer();
    virtual ~BGSLoadGameBuffer();
    struct ScrapBuffer {
        char* pBuffer;
        ScrapHeap* pScrapHeap;
        unsigned uiSize;
    } Buffer;

    unsigned iBufferSize, iBufferPosition;
};
class BGSLoadFormData {
public:
    BGSLoadFormData();
    unsigned iFormID, uiDataSize, uiUncompressedSize;
    TESForm* pForm;
    unsigned iChangeFlags, iOldChangeFlags;
    unsigned short usFlags;
    unsigned char FormInfo, cVersion;
};
class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData {};
class BGSLoadGameSubBuffer {
public:
    void CreateLoadFormData(BGSLoadFormBuffer&, TESForm*);
};
class ExtraDataList {
public:
    BGSLoadGameSubBuffer* GetSavedAnimation() const;
};
// The holder is a base of the live reference. The call adjusts it without a null test.
struct AnimationBases : TESForm, BSHandleRefObject, BSTEventSink<BSActiveGraphIfInactiveEvent>,
    BSTEventSink<BSAnimationGraphEvent>, BSTEventSink<BGSInventoryListEvent::Event> {
    IAnimationGraphManagerHolder holder;
};
class AnimationStreamLoadGame;
extern unsigned char FUN_140f8f910(const AnimationStreamLoadGame*);
extern const void* DAT_142c897f8[];
class IAnimationStreamRead {
public:
    const void* const* vtable;
    explicit IAnimationStreamRead(const void* const* table) : vtable(table) {}
};
class AnimationStreamLoadGame : public IAnimationStreamRead {
public:
    BGSLoadGameBuffer* apLoadGameBuffer;
    AnimationStreamLoadGame(BGSLoadGameBuffer& b) : IAnimationStreamRead(DAT_142c897f8), apLoadGameBuffer(&b) {}
    ~AnimationStreamLoadGame() { FUN_140f8f910(this); }
};
extern bool FUN_14081d120(IAnimationGraphManagerHolder*, IAnimationStreamRead&);
extern bool FUN_140095c80(ExtraDataList*);
extern bool FUN_140f925f0(Actor&, bool);
struct SaveGraphs {
    BGSSaveFormBuffer& buffer;
    BSScrapArray<QueuedReference*>& tasks;
    BSScrapArray<NiPointer<Actor> >& actors;
};
extern int FUN_140535cb0(SaveGraphs*, const ActorHandle&);
struct AnimationDatabase {
    char header[0x100];
    struct Cache { char entries[0x22600]; char lock; } cache;
};
extern AnimationDatabase* DAT_1438ccfd0;
extern void FUN_140545610(void*, AnimationDatabase::Cache*&);
extern void FUN_141b48090(bool);
namespace BSResource { class Location; }
extern void FUN_141b7da70(const char*, const char*, BSResource::Location*);
class IOManager;
extern IOManager* DAT_145fff088;
enum IO_TASK_PRIORITY { queuedAnimationPriority = 5 };
extern void FUN_141ca3a10(IOManager*, IO_TASK_PRIORITY);
class Script {
public:
    static bool ReloadAnimationGraphs(const SCRIPT_PARAMETER*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, float&, unsigned&);
};

// src: PC_PDB_2019 0x14052f0a0
bool Script::ReloadAnimationGraphs(const SCRIPT_PARAMETER*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, float&, unsigned&)
{
    BSScrapArray<ActorHandle> loadedActorA(DAT_1436f1050);
    ActorHandle playerHandle;
    loadedActorA.Add(*FUN_140d89690(DAT_145aa4388, &playerHandle));
    {
        const ActorArray<ActorHandle, BSTArrayHeapAllocator>& list = *DAT_1458cee98->processActors[0];
        list.ForEach([&](const ActorHandle& h) { FUN_14053c7b0(loadedActorA, h); return true; });
    }
    {
        const ActorArray<ActorHandle, BSTArrayHeapAllocator>& list = *DAT_1458cee98->processActors[1];
        list.ForEach([&](const ActorHandle& h) { FUN_14053c7b0(loadedActorA, h); return true; });
    }
    BGSSaveFormBuffer saveFormBuffer;
    BSScrapArray<QueuedReference*> loadingTaskA(loadedActorA.size);
    BSScrapArray<NiPointer<Actor> > actorsToEnsureStayA(loadedActorA.size);
    SaveGraphs visitor = {saveFormBuffer, loadingTaskA, actorsToEnsureStayA};
    {
        loadedActorA.ForEach([&](const ActorHandle& h) { return FUN_140535cb0(&visitor, h) == 1; });
    }
    AnimationDatabase* database = DAT_1438ccfd0;
    AnimationDatabase::Cache& cache = database->cache;
    AnimationDatabase::Cache* entry = &cache;
    for (unsigned i=0; i<32; ++i) FUN_140545610(&cache.lock, entry);
    FUN_141b48090(true);
    FUN_141b7da70("data\\", "data\\", 0);
    for (unsigned i=0; i<loadingTaskA.size; ++i) {
        QueuedReference* task = loadingTaskA[i];
        if (task) task->QueueMe();
    }
    FUN_141ca3a10(DAT_145fff088, queuedAnimationPriority);
    for (unsigned i=0; i<loadingTaskA.size; ++i) {
        if (!loadingTaskA[i]) continue;
        ExtraDataList* extraList = loadingTaskA[i]->reference->spExtraList.pPtr;
        BGSLoadGameSubBuffer* saved = extraList->GetSavedAnimation();
        if (saved) {
            BGSLoadFormBuffer loadFormBuffer;
            saved->CreateLoadFormData(loadFormBuffer, loadingTaskA[i]->reference);
            AnimationStreamLoadGame loadStream(loadFormBuffer);
            FUN_14081d120(&reinterpret_cast<AnimationBases*>(loadingTaskA[i]->reference)->holder, loadStream);
            FUN_140095c80(extraList);
        } else {
            FUN_140f925f0(*loadingTaskA[i]->reference, true);
        }
        QueuedReference* task = loadingTaskA[i];
        long refs = _InterlockedDecrement(&task->iRefCount);
        if (refs == 0) delete task;
    }
    return true;
}
