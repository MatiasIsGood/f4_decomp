// src/f4staging/f4blk_140d30000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x140d3a5a0
namespace f4m_140d3a5a0 {
class HandleManager;
class TESBoundObject;
class TESObjectREFR;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long refCount;
    void Release() {
        if (!(_InterlockedDecrement(&refCount) & 0x3ff))
            DeleteThis();
    }
};

template <class T>
class NiPointer {
public:
    T *ptr;
    NiPointer() : ptr(0) {}
    ~NiPointer() {
        if (ptr)
            ptr->Release();
    }
    void Set(T *value) {
        T *old = ptr;
        if (old != value) {
            if (value)
                _InterlockedIncrement(&value->refCount);
            ptr = value;
            if (old)
                old->Release();
        }
    }
};

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned value;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
    explicit BSPointerHandle(unsigned bits = 0) { this->value = bits; }
    BSPointerHandle(const BSPointerHandle &h) { this->value = h.value; }
};

struct HandleEntry {
    unsigned state;
    BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char pad30[0xd0 - 0x30];
    float fPosX;
    float fPosY;
    char padd8[0xe0 - 0xd8];
    TESBoundObject *pBaseObject;
    bool GetInterior() const;
};

class Actor;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class Actor : public TESObjectREFR {
public:
    ActorHandle GetActorHandle();
    bool IsRunning() const;
};

class TESBoundObject {
public:
    float GetBoundSize() const;
};

namespace PowerArmor {
bool QActorInPowerArmor(const Actor &arActor);
}

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &handle, NiPointer<T> &out) {
        if (handle.value) {
            unsigned index = handle.value & 0x1fffff;
            unsigned age = handle.value & 0x3e00000;
            HandleEntry &entry = DAT_1438cd030[index];
            out.Set(static_cast<T *>(entry.object));
            if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
                (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
                out.Set(0);
                handle.value = 0;
            }
        } else
            out.Set(0);
        return out.ptr != 0;
    }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;

struct BSTObjectArenaScrapAllocBase {
    void *allocator;
    BSTObjectArenaScrapAllocBase();
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
    void *Allocate(unsigned auiSize) const;
};

template <class T>
struct ArenaPage {
    T entries[32];
    ArenaPage *next;
};

struct VisibleActorEntry {
    float fDistance;
    ActorHandle hActor;
};

template <class T>
struct ActorArena : BSTObjectArenaScrapAlloc {
    typedef ArenaPage<T> Page;
    Page *head;
    Page **tailLink;
    Page *tail;
    Page *spare;
    T *write;
    T *read;
    unsigned count;
    struct Iterator {
        T *entry;
        Page *block;
        Iterator(T *p, Page *b) : entry(p), block(b) {}
        Iterator(const Iterator &other) : entry(other.entry), block(other.block) {}
        void advance() {
            if (++entry >= block->entries + 32) {
                block = block->next;
                if (block)
                    entry = block->entries;
            }
        }
    };
    __forceinline ActorArena() : head(0), tailLink(&head), tail(0), spare(0), write(0), read(0), count(0) {}
    __forceinline void Push(const T &value) {
        if (!tail || write == tail->entries + 32) {
            Page *page = spare;
            if (page)
                spare = page->next;
            else
                page = static_cast<Page *>(Allocate(sizeof(Page)));
            if (page) {
                page->next = 0;
                *tailLink = page;
                tailLink = &page->next;
                tail = page;
            } else {
                page = 0;
                tail = 0;
            }
            write = tail->entries;
            if (!read)
                read = tail->entries;


        }
        T *slot = write++;
        ++count;
        if (slot)
            new (slot) T(value);
    }
    __forceinline Iterator end() const {
        T *limit = write;
        if (tail && limit >= tail->entries + 32 && tail->next)
            limit = tail->next->entries;
        return Iterator(limit, 0);
    }
    __forceinline Iterator begin() const {
        return read == write ? end() : Iterator(head ? read : 0, head);
    }
};

extern void FUN_140d47070(void *self);

struct VegetationCollisionSlot {
    float fX;
    float fY;
    float fRadius;
    float fHeight;
};

class Main {
public:
    virtual ~Main();
    BSTArrayHeapAllocator sortedVisibleHighActorsAAlloc;
    BSTArrayBase sortedVisibleHighActorsABase;
    char pad1c[0x1d0 - 0x1c];
    bool bFlag1d0;
    void OnIdle_UpdateVegetationCollisions();
};

extern bool DAT_145aa425d;
extern Actor *DAT_145aa4388;
extern VegetationCollisionSlot DAT_146721a70[4];
extern float DAT_14378e528;
extern float DAT_14378e570;
extern float DAT_14378e540;
extern float DAT_14378e558;

// src: PC_PDB_2019 0x140d3a5a0
void Main::OnIdle_UpdateVegetationCollisions() {
    if (!DAT_145aa425d || bFlag1d0 || DAT_145aa4388->GetInterior()) {
        for (unsigned i = 0; i < 4; ++i) {
            DAT_146721a70[i].fRadius = 1.0f;
            DAT_146721a70[i].fHeight = -1.0f;
        }
        return;
    }
    ActorArena<ActorHandle> actorsA;
    actorsA.Push(DAT_145aa4388->GetActorHandle());
    float fMaxDistSq = DAT_14378e528 * DAT_14378e528;
    unsigned uiSize = sortedVisibleHighActorsABase.size;
    if (uiSize) {
        unsigned uiCount = uiSize < 4 ? uiSize : 4;
        for (unsigned i = 0; i < uiCount; ++i) {
            if (fMaxDistSq > static_cast<VisibleActorEntry *>(sortedVisibleHighActorsAAlloc.data)[i].fDistance)
                actorsA.Push(static_cast<VisibleActorEntry *>(sortedVisibleHighActorsAAlloc.data)[i].hActor);
        }
    }
    ActorArena<ActorHandle>::Iterator it = actorsA.begin();
    for (unsigned i = 0; i < 4; ++i) {
        VegetationCollisionSlot &slot = DAT_146721a70[i];
        if (i < actorsA.count) {
            NiPointer<Actor> spActor;
            ActorManager::GetSmartPointer(*it.entry, spActor);
            Actor *pActor = spActor.ptr;
            if (pActor) {
                slot.fX = pActor->fPosX;
                slot.fY = pActor->fPosY;
                slot.fRadius = DAT_14378e570;
                slot.fHeight = pActor->pBaseObject->GetBoundSize();
                if (pActor->IsRunning())
                    slot.fRadius -= DAT_14378e540;
                if (PowerArmor::QActorInPowerArmor(*pActor))
                    slot.fHeight *= DAT_14378e558;
            }
            it.advance();
        } else {
            slot.fRadius = 1.0f;
            slot.fHeight = -1.0f;
        }
    }
    FUN_140d47070(&actorsA);
}
}   // namespace f4m_140d3a5a0
