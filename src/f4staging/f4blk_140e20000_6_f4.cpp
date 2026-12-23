// src/f4staging/f4blk_140e20000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x140e261f0
namespace f4m_140e261f0 {
// src: PC_PDB_2019, actor value array element type
template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

// src: PC_PDB_2019, array iterator type
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* entry = nullptr) : entry(entry) {}

    bool operator!=(const BSTArrayIterator& other) const { return entry != other.entry; }
    T& operator*() const { return *entry; }
    BSTArrayIterator& operator++() {
        ++entry;
        return *this;
    }

private:
    // src: reasoned name for the current array element
    T* entry;
};

// src: PC_PDB_2019, actor value array type
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // src: reasoned name for the array's iterator bounds
    class Range {
    public:
        Range(T* first, T* last) : first(first), last(last) {}

        BSTArrayIterator<T> begin() const { return BSTArrayIterator<T>(first); }
        BSTArrayIterator<T> end() const { return BSTArrayIterator<T>(last); }

    private:
        T* first;
        T* last;
    };

    Range GetRange() {
        T* last = nullptr;
        T* first = last;
        if (this->size) {
            first = static_cast<T*>(this->data);
            last = first + this->size;
        }
        return Range(first, last);
    }

    Range GetBaseRange() {
        T* first = nullptr;
        T* last;
        if (this->size) {
            first = static_cast<T*>(this->data);
        }
        if (this->size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(this->data) + this->size;
        }
        return Range(first, last);
    }

};

// src: PC_PDB_2019, lock type and method names
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

private:
    // src: reasoned names for the lock's owner and state
    uint32_t writerThread;
    uint32_t lockState;
};

// src: PC_PDB_2019, read-lock policy
template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) {
        lock.LockForRead();
    }

    static void Unlock(T& lock) {
        lock.UnlockRead();
    }
};

// src: PC_PDB_2019, save buffer type and method names
class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();
    void SaveFormID(unsigned int formID, unsigned int offset);
    unsigned int StartVariableSizedValue();
    void SaveVariableSizedValue(unsigned int value, unsigned int offset);

    // src: reasoned name for the typed append operation
    void SaveFloat(const float& source) {
        const uint32_t currentPosition = position;
        const float value = source;
        const uint32_t nextPosition = currentPosition + static_cast<uint32_t>(sizeof(value));
        if (nextPosition > capacity) {
            ExpandBuffer(nextPosition);
        }
        *reinterpret_cast<float*>(buffer + position) = value;
        position = nextPosition;
    }

protected:
    void ExpandBuffer(unsigned int capacity);

    // src: reasoned names for the save buffer and its write cursor
    unsigned char* buffer;
    uint32_t capacity;
    uint32_t position;
};

// src: PC_PDB_2019, save buffer inheritance
class BGSSaveFormBuffer : public BGSSaveGameBuffer {};

// src: PC_PDB_2019, actor value modifier type
struct Modifiers {
    // src: reasoned name for the three modifier values
    float values[3];
};

// src: PC_PDB_2019, actor value storage layout
class ActorValueStorage {
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

private:
    BSTArray<BSTTuple<unsigned int, float>> BaseValuesA;
    BSTArray<BSTTuple<unsigned int, Modifiers>> ModifiersA;
    BSReadWriteLock AVLock;
};

// src: PC_PDB_2019 0x140e261f0
void ActorValueStorage::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(AVLock);

    const unsigned int baseValueOffset = apSaveGameBuffer->StartVariableSizedValue();
    for (const auto& entry : BaseValuesA.GetBaseRange()) {
        apSaveGameBuffer->SaveFormID(entry.first, 0);
        apSaveGameBuffer->SaveFloat(entry.second);
    }
    apSaveGameBuffer->SaveVariableSizedValue(BaseValuesA.size, baseValueOffset);

    const unsigned int modifierOffset = apSaveGameBuffer->StartVariableSizedValue();
    for (const auto& entry : ModifiersA.GetRange()) {
        apSaveGameBuffer->SaveFormID(entry.first, 0);
        for (size_t index = 0; index < 3; ++index) {
            apSaveGameBuffer->SaveFloat(entry.second.values[index]);
        }
    }
    apSaveGameBuffer->SaveVariableSizedValue(ModifiersA.size, modifierOffset);
}
}   // namespace f4m_140e261f0

// @f4 0x140e266b0
namespace f4m_140e266b0 {
struct BSReadWriteLock {
    void UnlockWrite();
    uint32_t threadId;
    volatile uint32_t lockCount;
};

extern "C" void FUN_141b109b0(BSReadWriteLock* lock);

struct AutoWriteLock {
    explicit AutoWriteLock(BSReadWriteLock* l) : target(l) {
        FUN_141b109b0(target);
    }
    ~AutoWriteLock() {
        if (target) {
            target->UnlockWrite();
        }
    }
    BSReadWriteLock* target;
};

extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;

struct AutoMemContext_140e266b0 {
    explicit AutoMemContext_140e266b0(uint32_t id) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = id;
    }
    ~AutoMemContext_140e266b0() {
        DAT_146a8c9c0 = prev;
    }
    uint32_t prev;
};

class Arr_140e266b0 : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void clear() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

extern "C" void FUN_140e25e30(void* self);

struct Target_140e266b0 {
    uint8_t unk00[0x18];
    Arr_140e266b0 arr;
    BSReadWriteLock lock;

    void Fn();
};

void Target_140e266b0::Fn() {
    AutoMemContext_140e266b0 ctx(0x65);
    AutoWriteLock guard(&lock);
    arr.clear();
    FUN_140e25e30(this);
}
}   // namespace f4m_140e266b0

// @f4 0x140e26990
namespace f4m_140e26990 {
struct Elem_140e26990 { uint32_t id; uint32_t pad[3]; };
struct Inner_140e26990 { uint8_t pad00[0x14]; uint32_t targetId; };
struct Ctx_140e26990 {
    Inner_140e26990* inner;
    int operator()(const Elem_140e26990& e, bool& remove) const {
        remove = (e.id == inner->targetId);
        return 1;
    }
};

struct Array_140e26990 : public BSTArrayHeapAllocator, public BSTArrayBase {
    Elem_140e26990* Data() const { return static_cast<Elem_140e26990*>(data); }

    struct Iter {
        Elem_140e26990* ptr;
        Iter(Elem_140e26990* p) : ptr(p) {}
        ~Iter() {}
        bool operator!=(const Iter& o) const { return ptr != o.ptr; }
    };

    Iter begin() const { return Iter(size == 0 ? 0 : Data()); }
    Iter end() const { return Iter(size == 0 ? 0 : Data() + size); }

    void ForEachRemovable(Ctx_140e26990& ctx, bool fastRemove);
};

// Iterates array entries and removes elements matching the context identifier.
// src: PC_PDB_2019 0x140e26990
void Array_140e26990::ForEachRemovable(Ctx_140e26990& ctx, bool fastRemove) {
    Iter it = begin();
    int res = 1;
    while (it != end() && res == 1) {
        bool remove = false;
        res = ctx(*it.ptr, remove);
        if (remove) {
            uint32_t idx = static_cast<uint32_t>(it.ptr - Data());
            if (fastRemove) {
                uint32_t count = 1;
                uint32_t remain = size - idx - 1;
                if (remain < count) {
                    count = remain;
                }
                MoveItems(data, idx, size - count, count, sizeof(Elem_140e26990));
                it.ptr = (--size == 0) ? 0 : (Data() + idx);
            } else {
                if (size == 1) {
                    if (data) {
                        size = 0;
                        it.ptr = 0;
                        continue;
                    }
                } else {
                    MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(Elem_140e26990));
                    --size;
                }
                it.ptr = (size == 0) ? 0 : (Data() + idx);
            }
        } else {
            ++it.ptr;
        }
    }
}
}   // namespace f4m_140e26990

// @f4 0x140e26ae0
namespace f4m_140e26ae0 {
struct Elem_140e26ae0 { uint32_t id; uint32_t pad; };
struct Inner_140e26ae0 { uint8_t pad00[0x14]; uint32_t targetId; };
struct Ctx_140e26ae0 {
    Inner_140e26ae0* inner;
    int operator()(const Elem_140e26ae0& e, bool& remove) const {
        remove = (e.id == inner->targetId);
        return 1;
    }
};

struct Array_140e26ae0 : public BSTArrayHeapAllocator, public BSTArrayBase {
    Elem_140e26ae0* Data() const { return static_cast<Elem_140e26ae0*>(data); }

    struct Iter {
        Elem_140e26ae0* ptr;
        Iter(Elem_140e26ae0* p) : ptr(p) {}
        ~Iter() {}
        bool operator!=(const Iter& o) const { return ptr != o.ptr; }
    };

    Iter begin() const { return Iter(size == 0 ? 0 : Data()); }
    Iter end() const { return Iter(size == 0 ? 0 : Data() + size); }

    void ForEachRemovable(Ctx_140e26ae0& ctx, bool fastRemove);
};

// Iterates array entries and removes elements matching the context identifier.
// src: PC_PDB_2019 0x140e26ae0
void Array_140e26ae0::ForEachRemovable(Ctx_140e26ae0& ctx, bool fastRemove) {
    Iter it = begin();
    int res = 1;
    while (it != end() && res == 1) {
        bool remove = false;
        res = ctx(*it.ptr, remove);
        if (remove) {
            uint32_t idx = static_cast<uint32_t>(it.ptr - Data());
            if (fastRemove) {
                uint32_t count = 1;
                uint32_t remain = size - idx - 1;
                if (remain < count) {
                    count = remain;
                }
                MoveItems(data, idx, size - count, count, sizeof(Elem_140e26ae0));
                it.ptr = (--size == 0) ? 0 : (Data() + idx);
            } else {
                if (size == 1) {
                    if (data) {
                        size = 0;
                        it.ptr = 0;
                        continue;
                    }
                } else {
                    MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(Elem_140e26ae0));
                    --size;
                }
                it.ptr = (size == 0) ? 0 : (Data() + idx);
            }
        } else {
            ++it.ptr;
        }
    }
}
}   // namespace f4m_140e26ae0
