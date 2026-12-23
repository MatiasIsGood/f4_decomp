// src/f4staging/f4blk_141ad0000_1_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "BSTArray_inst.h"
#include <intrin.h>

// @f4 0x141ad1380
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141ad1380 {
#define BSTARRAY_SPECIAL_MEMBERS

class BSSoundMessage;
class SoundMessageList {
public:
    BSSoundMessage *head;
    BSSoundMessage *tail;
    bool IsEmpty() const;
    BSSoundMessage *RemoveHead();
};
class BSGameSound {
public:
    char state[0x58];
    SoundMessageList QueuedMessages;
    char outputState[0x30];
    unsigned uiStateFlags;
};
class SoundReleaser {
public:
    virtual ~SoundReleaser();
    virtual void Init();
    virtual void Update();
    virtual void Shutdown();
    virtual void Release(BSGameSound *);
};
extern SoundReleaser *DAT_145b0d210;
class NiAVObject : public NiRefObject {};
template <class T> class NiPointer {
public:
    T *ptr;
    NiPointer() : ptr(0) {}
    NiPointer(T *p) : ptr(p) {
        if (p)
            p->IncRefCount();
    }
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }
    void reset() {
        T *old = ptr;
        if (old) {
            ptr = 0;
            old->DecRefCount();
        }
    }
};
class NiObjectGarbage {
public:
    static bool Add(const NiPointer<NiRefObject> &);
};
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct AudioContext {
    unsigned previous;
    AudioContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 46; }
    ~AudioContext() { DAT_146a8c9c0 = previous; }
};
extern void FUN_141b107a0(unsigned &, unsigned, unsigned);
static __forceinline unsigned Hash(unsigned key) {
    unsigned crc;
    FUN_141b107a0(crc, key, 0);
    return crc;
}
template <class T> struct Entry {
    unsigned key;
    T value;
    Entry *next;
};
template <class T> struct TableKernel {
    unsigned state, capacity, freeCount, freeIndex;
    Entry<T> *sentinel;
    void *allocator;
    Entry<T> *entries;
    __forceinline bool Remove(const unsigned &key, T *value) {
        unsigned crc = Hash(key);
        if (!entries)
            return false;
        Entry<T> *p = &entries[size_t(capacity - 1) & crc];
        if (!p->next)
            return false;
        Entry<T> *previous = 0;
        do {
            if (p->key == key) {
                if (value)
                    *value = p->value;
                Entry<T> *next = p->next;
                if (next == sentinel) {
                    if (previous)
                        previous->next = sentinel;
                    p->next = 0;
                } else {
                    p->next = 0;
                    memcpy_s(p, sizeof(*p), next, sizeof(*p));
                    next->next = 0;
                }
                ++freeCount;
                return true;
            }
            previous = p;
            p = p->next;
        } while (p != sentinel);
        return false;
    }
    __forceinline bool Find(unsigned key, Entry<T> *&result) {
        unsigned crc = Hash(key);
        result = 0;
        if (entries) {
            Entry<T> *p = &entries[size_t(capacity - 1) & crc];
            if (p && p->next) {
                do {
                    if (p->key == key) {
                        result = p;
                        return true;
                    }
                    p = p->next;
                } while (p && p != sentinel);
            }
        }
        return false;
    }
    bool Get(unsigned key, T &out) {
        Entry<T> *item;
        Find(key, item);
        bool found = item != 0;
        if (found)
            out = item->value;
        return found;
    }
};
template <class T> struct SoundMapTable {
    void *allocator;
    TableKernel<T> kernel;
};
struct Callback {
    void (*function)(void *, bool);
    void *context;
};
extern SoundMapTable<Callback> DAT_143841b80;
struct BSTArrayIteratorBase {
    ~BSTArrayIteratorBase() {}
};
struct KeyIterator : BSTArrayIteratorBase {
    unsigned *current;
    KeyIterator(unsigned *p) : current(p) {}
    KeyIterator(const KeyIterator &r) : current(r.current) {}
    unsigned &operator*() const { return *current; }
    KeyIterator &operator++() {
        ++current;
        return *this;
    }
};
struct SoundKeys : BSTArray<unsigned, BSTArrayHeapAllocator> {
    ~SoundKeys() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};
struct SyncedSeekInfo {
    long refCount;
    SoundKeys keys;
    static void operator delete(void *p) { MemoryManager::Instance().Deallocate(p, false); }
};
template <class T> struct ExtractValue {
    T &value;
    ExtractValue(T &v) : value(v) {}
};
struct SeekPtr {
    SyncedSeekInfo *ptr;
    SeekPtr() : ptr(0) {}
    ~SeekPtr() {
        SyncedSeekInfo *old = ptr;
        if (old && !_InterlockedDecrement(&old->refCount))
            delete old;
    }
};
extern TableKernel<SeekPtr> DAT_143841b58;
// Both removals pass the table, entries and extraction functor by address.
extern bool FUN_141ad5bd0(void *, void *, unsigned, const unsigned &, void *);
extern bool FUN_141ad5e80(void *, void *, unsigned, const unsigned &, void *);
// The receiver is the embedded playback manager at the start of SyncManager.
extern void FUN_141ac8f50(void *, BSGameSound &);
class BSAudioManager {
    char messageState[0x28];
    SoundMapTable<BSGameSound *> SoundMap;
    char SoundStateMap[48];
    SoundMapTable<NiPointer<NiAVObject>> MovingRefrMap;
    char outputMaps[192];
    char SyncManager[24];

public:
    void Release(unsigned, bool);

protected:
    void FreeMessage(BSSoundMessage *);
    void DeleteSound(unsigned);
};
// src: PC_PDB_2019 0x141ad1380
void BSAudioManager::DeleteSound(unsigned auiSoundKey) {
    AudioContext context;
    const size_t lookupKey = auiSoundKey;
    BSGameSound *plookup;
    if (!SoundMap.kernel.Remove(static_cast<unsigned>(lookupKey), &plookup))
        return;
    const unsigned soundID = static_cast<unsigned>(lookupKey);
    Callback finished;
    if (DAT_143841b80.kernel.Get(soundID, finished)) {
        if (finished.function)
            finished.function(finished.context, (plookup->uiStateFlags & 8) != 0);
        DAT_143841b80.kernel.Remove(soundID, 0);
    }
    FUN_141ac8f50(SyncManager, *plookup);
    SeekPtr info;
    unsigned hash = Hash(soundID);
    ExtractValue<SeekPtr> extract(info);
    if (FUN_141ad5bd0(&DAT_143841b58, DAT_143841b58.entries, hash, auiSoundKey, &extract)) {
        const SoundKeys &keys = info.ptr->keys;
        unsigned n = keys.size;
        unsigned *start = 0;
        if (n)
            start = static_cast<unsigned *>(keys.data);
        KeyIterator it(start);
        unsigned *end;
        if (!n)
            end = 0;
        else
            end = static_cast<unsigned *>(keys.data) + n;
        for (; it.current != end; ++it)
            Release(*it, true);
    }
    NiPointer<NiAVObject> spobj;
    TableKernel<NiPointer<NiAVObject>> &moving = MovingRefrMap.kernel;
    unsigned movingHash = Hash(soundID);
    ExtractValue<NiPointer<NiAVObject>> extractObject(spobj);
    if (FUN_141ad5e80(&moving, moving.entries, movingHash, auiSoundKey, &extractObject)) {
        NiObjectGarbage::Add(NiPointer<NiRefObject>(spobj.ptr));
        spobj.reset();
    }
    SoundMessageList &list = plookup->QueuedMessages;
    if (list.head || list.tail)
        while (!list.IsEmpty())
            FreeMessage(list.RemoveHead());
    DAT_145b0d210->Release(plookup);
}
}   // namespace f4m_141ad1380
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
