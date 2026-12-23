#include "f4_common.h"
#include "BSTArray.h"
#include <new>

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;

class ScrapHeap;
class MemoryManager;

void FUN_141b0f450(void* buffer, uint32_t* initFence);
ScrapHeap* FUN_141b0e470(MemoryManager* mgr);
void* FUN_141b13f70(ScrapHeap* heap, size_t size, size_t align);
void FUN_141b10d00(BSTArrayBase* base) throw();

class ScrapHeap {
public:
    void* Allocate(size_t size, size_t align) {
        return FUN_141b13f70(this, size, align);
    }
};

class MemoryManager {
public:
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(&DAT_1438cc980);
    }

    ScrapHeap* GetThreadScrapHeap() {
        return FUN_141b0e470(this);
    }
};

class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() throw() : allocator(0), data(0), capacity(0) {}

    void* allocator;
    void* data;
    uint32_t capacity;
};

template <class T, class Allocator = BSScrapArrayAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() throw() : Allocator() {
        FUN_141b10d00(this);
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray() throw() : BSTArray<T, BSScrapArrayAllocator>() {}
};

void FUN_14137f470(void* deleter, void* ptr);

template <class T>
class SimpleUniquePtr {
public:
    void reset(T* ptr) {
        if (ptr != m_ptr) {
            if (m_ptr != 0) {
                FUN_14137f470(this, m_ptr);
            }
            m_ptr = ptr;
        }
    }

    T* m_ptr;
};

namespace BSScript {
    namespace Internal {
        class ReadableStringTable {
        public:
            class StringEntry;

        private:
            BSScrapArray<StringEntry>& GetEntryArray();

            void* spScrapPages;
            SimpleUniquePtr<BSScrapArray<StringEntry> > spEntries;
            uint32_t IndexSize;
        };
    }
}

inline void* operator new(size_t size, ScrapHeap* heap) {
    void* mem = heap->Allocate(size + 8, 8);
    if (mem != 0) {
        *reinterpret_cast<ScrapHeap**>(mem) = heap;
        mem = reinterpret_cast<uint8_t*>(mem) + 8;
    }
    return mem;
}

inline void operator delete(void*, ScrapHeap*) {}

// src: PC_PDB_2019 0x14270e620
BSScrapArray<BSScript::Internal::ReadableStringTable::StringEntry>&
BSScript::Internal::ReadableStringTable::GetEntryArray()
{
    if (spEntries.m_ptr == 0) {
        spEntries.reset(new (MemoryManager::GetSingleton()->GetThreadScrapHeap()) BSScrapArray<StringEntry>());
    }
    return *spEntries.m_ptr;
}
