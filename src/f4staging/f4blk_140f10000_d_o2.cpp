// src/f4staging/f4blk_140f10000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "Actor.h"
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"

// @f4 0x140f1d210
namespace f4m_140f1d210 {
struct FUN_140f1d210_Object;
void FUN_140f1d8a0(FUN_140f1d210_Object* object, void* argument);

// Reasoned: calls FUN_140f1d8a0 on the held object with no argument.
struct FUN_140f1d210_Ref
{
    FUN_140f1d210_Object* object;
    void FUN_140f1d210();
};

void FUN_140f1d210_Ref::FUN_140f1d210()
{
    if (object)
        FUN_140f1d8a0(object, NULL);
}
}   // namespace f4m_140f1d210

// @f4 0x140f1d230
namespace f4m_140f1d230 {
struct Form;
struct ExtraData;
struct InventoryList;
struct LoadedReference;
struct EventSink;

template<class T>
struct GameArray
{
    T* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t size;

};

struct EventSource
{
    uint64_t sinkLock;
    GameArray<EventSink*> sinks;
    GameArray<EventSink*> pendingRegistrations;
    GameArray<EventSink*> pendingRemovals;
    uint8_t notifying;
};

struct ReadWriteLock
{
    uint32_t ownerThread;
    uint32_t state;
};

struct ExtraDataRecords
{
    ExtraData* head;
    ExtraData** tail;
    const uint8_t* presenceBits;
};

struct ExtraDataList
{
    uint32_t referenceCount;
    ExtraDataRecords records;
    ReadWriteLock lock;
};

struct ObjectReference
{
    void* formVtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t formRevision;
    uint8_t formType;
    void* referenceCountVtable;
    uint32_t referenceCount;
    void* graphInactiveSink;
    void* animationGraphSink;
    void* inventoryListSink;
    void* animationGraphHolder;
    void* keywordInterface;
    void* actorValueInterface;
    EventSource actorValueEvents;
    void* parentCell;
    float pitch, roll, yaw;
    uint32_t angleAlignment;
    float x, y, z;
    uint32_t locationAlignment;
    Form* baseForm;
    uint64_t transformAlignment;
    LoadedReference* loadedData;
    InventoryList* inventory;
    ExtraDataList* extraData;
};

bool FUN_140080710(const ExtraDataRecords* records, uint8_t type);
void FUN_141b10930(ReadWriteLock* lock);
void FUN_141b10bf0(ReadWriteLock* lock);

struct ExtraDataReadScope
{
    ReadWriteLock* lock;

    void Enter(ReadWriteLock& recordsLock)
    {
        lock = &recordsLock;
        FUN_141b10930(lock);
    }

    void Leave()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }
};

static_assert(offsetof(ObjectReference, extraData) == 0x100, "extra data offset");
static_assert(offsetof(ExtraDataList, lock) == 0x20, "extra data lock offset");


struct ReferenceAttachment;
typedef void (*DeleteAttachment)(ReferenceAttachment* attachment, uint32_t flags);
typedef void (*UpdateAttachment)(ReferenceAttachment* attachment);

struct ReferenceAttachment
{
    const void* const* vtable;
    long references;

    void Update()
    {
        reinterpret_cast<UpdateAttachment>(vtable[9])(this);
    }

    void Release()
    {
        if (_InterlockedDecrement(&references) == 0)
            reinterpret_cast<DeleteAttachment>(vtable[0])(this, 1);
    }
};

bool FUN_1403f74a0(ObjectReference* reference, ReferenceAttachment** attachment);

void FUN_140f1d230(ObjectReference* reference)
{
    ExtraDataList* extras = reference->extraData;
    ExtraDataReadScope scope;
    scope.Enter(extras->lock);
    const bool present = FUN_140080710(&extras->records, 0xa9);
    scope.Leave();

    if (present)
    {
        ReferenceAttachment* attachment = 0;
        if (FUN_1403f74a0(reference, &attachment))
            attachment->Update();
        if (attachment)
            attachment->Release();
    }
}
}   // namespace f4m_140f1d230

// @f4 0x140f1d2d0
namespace f4m_140f1d2d0 {
class BSReadWriteLock;
class BaseExtraList;
class RefrInteraction;
class TESObjectREFR;
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
};
class BaseExtraList {
public:
    bool HasExtra(unsigned char) const;
};
class RefrInteraction {
public:
    static void Desync(TESObjectREFR const & arRef, bool aDeleting);
};

bool FUN_1403f74a0(uint8_t *, uint8_t *);

inline void decref_21(int64_t * v1, int64_t * home_8)
{
    if (_InterlockedDecrement((long *)&*(int *)v1) == 0) {
        (*(void (**)(int64_t *, uint64_t))*home_8)(home_8,1);
    }
}

// src: PC_PDB_2019 0x140f1d2d0
void RefrInteraction::Desync(TESObjectREFR const & arRef, bool aDeleting)
{
    uint8_t * a1 = (uint8_t *)&arRef;
    struct { uint8_t *v; } w_self;
    int64_t *v1;
    int64_t v2;
    bool v3;
    int64_t *home_8;

    v2 = *(int64_t *)(a1 + 0x100);
    w_self.v = (uint8_t *)(v2 + 0x20);
    ((BSReadWriteLock *)(w_self.v))->LockForRead();
    v3 = ((BaseExtraList *)((uint8_t *)(v2 + 8)))->HasExtra(0xa9);
    if (w_self.v != (uint8_t *)0x0) {
        ((BSReadWriteLock *)(w_self.v))->UnlockRead();
    }
    if (v3) {
        home_8 = (int64_t *)0x0;
        v3 = FUN_1403f74a0(a1,(uint8_t *)&home_8);
        if (v3) {
            (*(void (**)(int64_t *, uint64_t, bool))(*home_8 + 0x50))(home_8,0,aDeleting);
        }
        if (home_8 != (int64_t *)0x0) {
            v1 = home_8 + 1;
            decref_21(v1, home_8);
        }
    }
    return;
}
}   // namespace f4m_140f1d2d0

// @f4 0x140f1d380
namespace f4m_140f1d380 {
extern BSSpinLock DAT_1458d0658;

extern "C" void* FUN_1403f74d0();
extern "C" void FUN_1400244d0(BSSpinLock* manager, uint32_t flags);
extern "C" void FUN_140f1e180(void* obj, void* arg);

void FUN_140f1d380(void* arg)
{
    void* saved = arg;
    void* obj = FUN_1403f74d0();
    if (obj != nullptr)
    {
        FUN_1400244d0(&DAT_1458d0658, 0);
        FUN_140f1e180((uint8_t*)obj + 0x18, &saved);

        long count = DAT_1458d0658.lockCount;
        long decremented = count - 1;
        if (decremented == 0)
        {
            DAT_1458d0658.owningThread = decremented;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&DAT_1458d0658.lockCount, decremented, count);
        }
        else
        {
            _InterlockedDecrement((long*)&DAT_1458d0658.lockCount);
        }
    }
}
}   // namespace f4m_140f1d380

// @f4 0x140f1d3f0
namespace f4m_140f1d3f0 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint32_t auiKey, uint32_t auiSeed);
}

extern __declspec(thread) uint32_t DAT_146a8c9c0;  // memory context (form type) of this thread

// Saves the thread's form type and sets a new one.  src: reasoned name
struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(DAT_146a8c9c0) { DAT_146a8c9c0 = type; }
    void Restore() { DAT_146a8c9c0 = m_saved; }
    uint32_t m_saved;
};

// src: reasoned name (the invalid handle value a default handle copies)
extern uint32_t DAT_1438cce04;

// src: PC_PDB_2019
class BGSLoadGameBuffer
{
public:
    bool LoadFormID(uint32_t& arFormID);
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
};

// src: PC_PDB_2019
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019 (BSHandleRefObject; vtable slots from the code)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    bool IsHandleValid() const { return (m_uiRefCount & 0x3ff) != 0; }
    uint32_t GetHandleIndex() const { return (uint32_t)m_uiRefCount >> 11; }
    void IncRefHandle() { _InterlockedIncrement(&m_uiRefCount); }

    // src: reasoned name (drops one reference; the low 10 bits count them)
    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;              // 08
};

class ExtraDataList;

// src: PC_PDB_2019
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint8_t pad30[0x100 - 0x30];
    ExtraDataList* m_extraList;     // 100
};

// src: PC_PDB_2019
class Actor : public TESObjectREFR
{
};

class HandleManager;

// src: reasoned name (an entry of the handle manager's table)
struct HandleEntry
{
    uint32_t m_flags;                   // 00: age in bits 21-25, bit 26 = in use
    BSHandleRefObject* m_pointer;       // 08
};

extern HandleEntry DAT_1438cd030[];     // the handle manager's table

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() { m_handle.m_handle = DAT_1438cce04; }
    BSPointerHandle(const BSPointerHandle& other) : m_handle(other.m_handle) {}

    BSPointerHandle& operator=(const BSPointerHandle& other) { m_handle = other.m_handle; return *this; }

    Handle m_handle;
};

// src: PC_PDB_2019 (NiPointer<T>; released explicitly here)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefHandle();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefHandle();
        }
        return *this;
    }

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<T, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apPointer);
    // src: symbol map (body reconstructed from its out-of-line copy)
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPointer)
    {
        const uint32_t handle = arHandle.m_handle.m_handle;
        if (handle) {
            const uint32_t index = handle & 0x1fffff;
            const uint32_t age = handle & 0x3e00000;
            HandleEntry& entry = DAT_1438cd030[index];
            arPointer = entry.m_pointer ? static_cast<T*>(entry.m_pointer) : 0;
            if (!(entry.m_flags & 0x4000000) || (entry.m_flags & 0x3e00000) != age
                || arPointer.m_pObject->GetHandleIndex() != index) {
                arHandle.m_handle.m_handle = 0;
                arPointer = 0;
            }
        } else {
            arPointer = 0;
        }
        return arPointer.m_pObject != 0;
    }

    // A handle to the object, or the invalid handle when it cannot have one.  src: reasoned name
    static BSPointerHandle<T> GetHandle(T* apPointer)
    {
        if (!apPointer || apPointer->IsHandleValid())
            return CreateHandle(apPointer);
        return BSPointerHandle<T>();
    }
};

typedef BSPointerHandle<Actor> ActorHandle;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

// Reads a form ID and returns a handle to that reference.  src: reasoned name
template <class T>
inline void LoadHandle(BGSLoadGameBuffer* apBuffer, BSPointerHandle<T>& arHandle)
{
    uint32_t uiformID = 0;
    apBuffer->LoadFormID(uiformID);
    T* pref = dynamic_cast<T*>(TESForm::GetFormByNumericID(uiformID));
    arHandle = BSPointerHandleManagerInterface<T, HandleManager>::GetHandle(pref);
}

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>; released explicitly here)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    explicit BSTSmartPointer(T* apPointer) : m_pointer(apPointer)
    {
        if (apPointer)
            _InterlockedIncrement(&apPointer->m_refCount);
    }

    // The release a destructor would do, written out.  src: reasoned name
    void Release()
    {
        T* ppointer = m_pointer;
        if (ppointer && _InterlockedDecrement(&ppointer->m_refCount) == 0)
            delete ppointer;
    }

    T* operator->() const { return m_pointer; }

    T* m_pointer;
};

class RefrInteraction;

// src: PC_PDB_2019
class ExtraDataList
{
public:
    void SetInteraction(const BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>& arInteraction);
};

// src: symbol map (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const;          // slot 1
};

// src: symbol map (BSTFactoryManager<Key, IBSTCreator<T>, N, BSTSingletonImplicit>)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    // src: reasoned name (an entry of the creator table)
    struct Entry
    {
        Key key;            // 00
        Creator* value;     // 08
        Entry* next;        // 10
    };

    // src: reasoned name (finds the entry of a key in the creator table)
    Entry* Find(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    // src: reasoned name (the creator registered for a key)
    Creator* GetCreator(const Key& key) const
    {
        Entry* entry = Find(key);
        return entry ? entry->value : 0;
    }

    uint8_t pad00[0x0c];
    uint32_t m_capacity;        // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;          // 18
    uint8_t m_storage[0xe0 - 0x20];
    Entry* m_entries;           // e0
};

// src: symbol map (BSTSingletonImplicit<T>::QInstance)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: PC_PDB_2019 (vtable slots from the code)
class SyncQueueObj
{
public:
    virtual ~SyncQueueObj();

    volatile long m_refCount;   // 08
};

// src: PC_PDB_2019 (vtable slots from the code)
class RefrInteraction : public SyncQueueObj
{
public:
    // src: PC_PDB_2019
    enum INTERACT_METHOD
    {
        INTERACT_METHOD_NONE = 0,
    };

    static void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    virtual void vr01();
    virtual void vr02();
    virtual void vr03();
    virtual void vr04();
    virtual void vr05();
    virtual void vr06();
    virtual void vr07();
    virtual void vr08();
    virtual void vr09();
    virtual void vr10();
    virtual void vr11();
    virtual bool LoadGameImpl(BGSLoadFormBuffer* apLoadGameBuffer);    // slot 12 (src: reasoned name)

    ActorHandle hActor;                 // 10
    ObjectRefHandle hTargetRefr;        // 14
    bool bSynced;                       // 18
};

typedef BSTFactoryManager<RefrInteraction::INTERACT_METHOD, IBSTCreator<RefrInteraction>, 2, BSTSingletonImplicit>
    InteractionFactory;

// src: PC_PDB_2019 0x140f1d3f0
void RefrInteraction::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    FormTypeScope scope(0x65);
    INTERACT_METHOD emethod;
    apLoadGameBuffer->LoadDataEndian(&emethod, sizeof(emethod), sizeof(emethod));
    RefrInteraction* pinteraction = 0;
    IBSTCreator<RefrInteraction>* pcreator = BSTSingletonImplicit<InteractionFactory>::QInstance().GetCreator(emethod);
    if (pcreator)
        pinteraction = pcreator->Create();
    BSTSmartPointer<RefrInteraction> spinteraction(pinteraction);
    ActorHandle hactor;
    LoadHandle(apLoadGameBuffer, hactor);
    ObjectRefHandle htarget;
    LoadHandle(apLoadGameBuffer, htarget);
    bool bsync = true;
    apLoadGameBuffer->LoadDataEndian(&bsync, sizeof(bsync), sizeof(bsync));
    if (spinteraction.m_pointer && spinteraction->LoadGameImpl(apLoadGameBuffer) && hactor.m_handle.m_handle
        && htarget.m_handle.m_handle) {
        spinteraction->bSynced = bsync;
        RefrInteraction& interaction = *spinteraction.m_pointer;
        interaction.hActor = hactor;
        interaction.hTargetRefr = htarget;
        NiPointer<Actor> spactor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hactor, spactor);
        Actor* pactor = spactor.m_pObject;
        if (pactor) {
            pactor->m_extraList->SetInteraction(spinteraction);
            pactor->DecRefHandle();
        }
    }
    spinteraction.Release();
    scope.Restore();
}
}   // namespace f4m_140f1d3f0

// @f4 0x140f1d660
namespace f4m_140f1d660 {
// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    explicit NiPointer(T* apObject, bool) : m_pObject(apObject) {}  // adopts a reference already taken
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool FUN_14000ac90(const unsigned int& arHandle, NiPointer<TESObjectREFR>& arSmartPointerOut) throw();
// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
bool FUN_140023870(const unsigned int& arHandle, Actor*& arpActorOut) throw();

// src: PC_PDB_2019 (RefrInteraction, reduced: SyncQueueObj base vtable, handles at +0x10/+0x14)
class RefrInteraction
{
public:
    virtual ~RefrInteraction();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual bool CanInitiatorInteract(Actor* apInitiator) const;  // 08: true unless a subclass says otherwise

    bool CanBeginInteraction(Actor* apInitiator) const throw();

    void* pSyncQueueData;      // 08
    unsigned int hActor;       // 10
    unsigned int hTargetRefr;  // 14
    bool bSynced;              // 18
};

// src: PC_PDB_2019 0x140f1d660
bool RefrInteraction::CanBeginInteraction(Actor* apInitiator) const throw()
{
    bool bResult = false;
    NiPointer<TESObjectREFR> sptarget;
    FUN_14000ac90(hTargetRefr, sptarget);
    Actor* pActor = 0;
    FUN_140023870(hActor, pActor);
    NiPointer<Actor> spactor(pActor, true);
    if (spactor && sptarget && spactor == apInitiator)
        bResult = CanInitiatorInteract(apInitiator);
    return bResult;
}
}   // namespace f4m_140f1d660

// @f4 0x140f1dad0
namespace f4m_140f1dad0 {
extern "C" void FUN_140f1d8a0(void* self, bool flag);

struct Cls_140f1dad0 {
    void** vtable;
};

extern "C" bool FUN_140f1dad0(Cls_140f1dad0* self, uint32_t unused, uint8_t flag)
{
    typedef uint32_t (__fastcall *Fn88)(Cls_140f1dad0*);
    typedef void (__fastcall *Fn70)(Cls_140f1dad0*);
    uint32_t result = reinterpret_cast<Fn88>(self->vtable[0x88 / 8])(self);
    if (result != 2) {
        FUN_140f1d8a0(self, true);
        if (flag != 0 && result == 0) {
            reinterpret_cast<Fn70>(self->vtable[0x70 / 8])(self);
        }
    }
    return result != 2;
}
}   // namespace f4m_140f1dad0

// @f4 0x140f1db60
namespace f4m_140f1db60 {
class RefrInteraction;

// src: RTTI (slot 7 of RefrInteraction's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140f1db60(RefrInteraction* object)
{
}
}   // namespace f4m_140f1db60

// @f4 0x140f1db70
namespace f4m_140f1db70 {
class RefrInteraction;

// src: RTTI (slot 8 of RefrInteraction's vtable); the function's name is not known. It returns true.
bool FUN_140f1db70(RefrInteraction* object)
{
    return true;
}
}   // namespace f4m_140f1db70

// @f4 0x140f1db80
namespace f4m_140f1db80 {
// src: reasoned name (marks an object as ready and reports success)
struct UnkObject_140f1db80
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint8_t ready;
};

int FUN_140f1db80(UnkObject_140f1db80* obj)
{
	obj->ready = 1;
	return 0;
}
}   // namespace f4m_140f1db80

// @f4 0x140f1db90
namespace f4m_140f1db90 {
struct Record_140f1db90
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    unsigned char unk12;
    unsigned char unk13;
    unsigned char unk14;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned char value;
};
bool FUN_140f1db90(Record_140f1db90* record)
{
    record->value = 0;
    return true;
}
}   // namespace f4m_140f1db90

// @f4 0x140f1dba0
namespace f4m_140f1dba0 {
class PassengerInteraction;

// src: RTTI (slot 11 of PassengerInteraction's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140f1dba0(PassengerInteraction* object)
{
}
}   // namespace f4m_140f1dba0

// @f4 0x140f1dbb0
namespace f4m_140f1dbb0 {
class PassengerInteraction;

// src: RTTI (slot 12 of PassengerInteraction's vtable, shared with 2 other vtables); the function's name is not known. It returns true.
bool FUN_140f1dbb0(PassengerInteraction* object)
{
    return true;
}
}   // namespace f4m_140f1dbb0

// @f4 0x140f1dbc0
namespace f4m_140f1dbc0 {
class RefrInteraction;

// src: RTTI (slot 13 of RefrInteraction's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140f1dbc0(RefrInteraction* object)
{
}
}   // namespace f4m_140f1dbc0

// @f4 0x140f1dbd0
namespace f4m_140f1dbd0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
};


void FUN_140f1dbd0(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s9();
    return;
}
}   // namespace f4m_140f1dbd0

// @f4 0x140f1dbe0
namespace f4m_140f1dbe0 {
class RefrInteraction;

// src: RTTI (slot 15 of RefrInteraction's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140f1dbe0(RefrInteraction* object)
{
}
}   // namespace f4m_140f1dbe0

// @f4 0x140f1dbf0
namespace f4m_140f1dbf0 {
// Reasoned: calls virtual 0x50 with both flags set; returns true.
class FUN_140f1dbf0_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();    virtual void Update(bool a, bool b); // 0x50

    bool FUN_140f1dbf0();
};

bool FUN_140f1dbf0_Object::FUN_140f1dbf0()
{
    bool flag = true;
    Update(flag, flag);
    return true;
}
}   // namespace f4m_140f1dbf0

// @f4 0x140f1dc20
namespace f4m_140f1dc20 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140f1dc20(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140f1dc20

// @f4 0x140f1dc50
namespace f4m_140f1dc50 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140f1dc50(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140f1dc50

// @f4 0x140f1de20
namespace f4m_140f1de20 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f1de20(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f1de20

// @f4 0x140f1dea0
namespace f4m_140f1dea0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f1dea0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f1dea0

// @f4 0x140f1df30
namespace f4m_140f1df30 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140f1df30(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f1df30

// @f4 0x140f1df50
namespace f4m_140f1df50 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_140f1df50(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f1df50

// @f4 0x140f1dfa0
namespace f4m_140f1dfa0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f1dfa0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140f1dfa0

// @f4 0x140f1dff0
namespace f4m_140f1dff0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f1dff0(ManagedObject* const& object)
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
}   // namespace f4m_140f1dff0
