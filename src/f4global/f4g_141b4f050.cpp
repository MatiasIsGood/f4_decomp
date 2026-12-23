#include "f4_common.h"
#include "BSTArray.h"
#include "BSSimpleList.h"
#include <new>

// The engine heap.  src: modding community (MemoryManager)
class MemoryManager {
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

inline void* operator new(size_t size, MemoryManager& manager) throw()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&manager, &DAT_1438cce00);
    }
    return manager.Allocate(size, 0, false);
}

inline void operator delete(void*, MemoryManager&) throw() {}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141b4f050Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A pooled string.  src: PC_PDB_2019 BSFixedString
class BSFixedString {
public:
    BSFixedString(const char* apString);

    const char* pData;
};

// A fixed-size string.  src: PC_PDB_2019 BSStaticStringT<260>
template <int N>
class BSStaticStringT {
public:
    BSStaticStringT() : pString(nullptr), sLen(0), sMaxLen(0) {}

    const char* c_str() const { return pString ? pString : ""; }

    char cBuffer[N];
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

namespace FilePathUtilities {
bool SplitPath(const char* apPath, BSStaticStringT<260>& arDirectory, BSStaticStringT<260>& arFileName);
bool Join(const char* apFirst, const char* apSecond, BSStaticStringT<260>& arResult);
}

// BSTArrayBase::SetAllocSize  src: f4decomp_symbols.json
bool FUN_141b10f40(BSTArrayBase* base, const Unknown141b4f050Functor& functor, uint32_t allocSize, uint32_t newAllocSize, uint32_t itemSize);

// The engine's dynamic array.  src: PC_PDB_2019 (BSTArray layout)
template <class T, class Allocator>
class BSTArray;

// A BSTArray of strings on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
template <>
class BSTArray<BSFixedString, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Reserve(uint32_t count)
    {
        if (count > capacity) {
            Unknown141b4f050Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = this;
            FUN_141b10f40(this, functor, capacity, count, sizeof(BSFixedString));
        }
    }

    void Add(const char* apString)
    {
        Unknown141b4f050Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSFixedString));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            new (static_cast<BSFixedString*>(data) + index) BSFixedString(apString);
        }
    }

};


// Finds files on disk.  src: PC_PDB_2019 FileFinder
class FileFinder {
public:
    static bool BuildFileArray(const char* apSearchFilename, BSTArray<BSFixedString, BSTArrayHeapAllocator>& arFiles);
    static void DeleteFileNameList(BSSimpleList<const char*>*& arpList);

protected:
    static unsigned int PlatformBuildFileList(const char* apSearchFilename, const char* apDirectory, BSSimpleList<const char*>* apList);
};

// Adds the names of the files matching apSearchFilename to arFiles; false when there are none.
// src: PC_PDB_2019 0x141b4f050
bool FileFinder::BuildFileArray(const char* apSearchFilename, BSTArray<BSFixedString, BSTArrayHeapAllocator>& arFiles)
{
    BSStaticStringT<260> directory;
    BSStaticStringT<260> fileName;
    FilePathUtilities::SplitPath(apSearchFilename, directory, fileName);
    FilePathUtilities::Join(directory.c_str(), "", directory);
    BSSimpleList<const char*>* memory = new (DAT_1438cc980) BSSimpleList<const char*>;
    BSSimpleList<const char*>* list;
    if (memory) {
        memory->m_item = nullptr;
        memory->m_pkNext = nullptr;
        list = memory;
    } else {
        list = nullptr;
    }
    BSSimpleList<const char*>* node = list;
    unsigned int count = PlatformBuildFileList(apSearchFilename, directory.c_str(), list);
    bool result = count != 0;
    if (result) {
        arFiles.Reserve(arFiles.size + count);
        for (; node && node->m_item; node = node->m_pkNext) {
            arFiles.Add(node->m_item);
        }
    }
    DeleteFileNameList(list);
    return result;
}
