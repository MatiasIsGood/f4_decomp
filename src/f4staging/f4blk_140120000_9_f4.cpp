// src/f4staging/f4blk_140120000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <new>
#include "BSSpinLock.h"

// @f4 0x1401293d0
namespace f4m_1401293d0 {
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980[];

class MemoryManager {
protected:
    static void UpdateInitState(char* mem, uint32_t* state);
public:
    void* Allocate(uint64_t size, uint32_t align, bool aligned);
    void Deallocate(void* ptr, bool aligned);
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
};

class BSFixedString {
public:
    const char* data;
    BSFixedString(const char* s);
    ~BSFixedString();
};

class BSEventFlag;

namespace BSJobs {
class JobList {
public:
    uint64_t unk00;
    JobList(const BSFixedString& name, uint8_t a, uint32_t b, uint32_t c, uint32_t d, bool e, BSEventFlag* f, bool g);
    ~JobList();
};
}

struct InitJobList : BSJobs::JobList {
    void* owner;
    __forceinline InitJobList(const BSFixedString& name, void* o)
        : BSJobs::JobList(name, 1, 4, 0x800, 8, false, nullptr, false)
        , owner(o) {}

    static void* operator new(size_t sz) {
        return MemoryManager::GetSingleton()->Allocate(sz, 0, false);
    }
    static void operator delete(void* p) {
        MemoryManager::GetSingleton()->Deallocate(p, false);
    }
};

struct UniqueInitJobList {
    InitJobList* ptr;
    __forceinline void operator=(InitJobList* p) {
        if (p != ptr) {
            delete ptr;
            ptr = p;
        }
    }
};

extern "C" UniqueInitJobList DAT_1458d31b0;

void FUN_1401293d0(void* owner) {
    DAT_1458d31b0 = new InitJobList(BSFixedString("TESInitJL"), owner);
}
}   // namespace f4m_1401293d0

// @f4 0x140129a20
namespace f4m_140129a20 {
class BSTArrayIteratorBase {
public:
    ~BSTArrayIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTArrayIteratorBase {
public:
    explicit BSTArrayIterator(T* a_ptr) : ptr(a_ptr) {}
    T& operator*() const { return *ptr; }
    BSTArrayIterator& operator++()
    {
        ++ptr;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& a_other) const { return ptr != a_other.ptr; }

    T* ptr;
};

template <class T>
struct PtrArray_140129a20 {
    BSTArrayIterator<T> begin()
    {
        T* first = 0;
        if (size) {
            first = data;
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (!size) {
            last = 0;
        } else {
            last = data + size;
        }
        return BSTArrayIterator<T>(last);
    }

    T* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

class BSLensFlareSpriteRenderData_140129a20 {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void LoadTexture();    // +0x10
};

class BSLensFlareRenderData {
public:
    void LoadTextures();


    uint64_t unk00;
    PtrArray_140129a20<BSLensFlareSpriteRenderData_140129a20*> sprites;   // +0x08
    BSSpinLock lock;                                     // +0x20
    uint32_t textureLoads;                               // +0x28
};

// src: PC_PDB_2019 0x140129a20
// Counts a texture user under the lock; the first one loads every sprite's texture.
void BSLensFlareRenderData::LoadTextures()
{
    BSAutoLock<BSSpinLock> guard(lock);
    if (textureLoads == 0) {
        for (BSLensFlareSpriteRenderData_140129a20* sprite : sprites) {
            sprite->LoadTexture();
        }
    }
    ++textureLoads;
}
}   // namespace f4m_140129a20
