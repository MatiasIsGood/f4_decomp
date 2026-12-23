#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"
#include <new>

extern char DAT_1438cc980[];       // cbuffer
extern unsigned int DAT_1438cce00; // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t size, unsigned alignment, bool aligned);
protected:
    static void UpdateInitState(char* buffer, unsigned* fence);
};

inline void* operator new(size_t size)
{
    return MemoryManager::GetSingleton().Allocate(size, 0, false);
}

template<class T>
class BSStaticArray
{
protected:
    BSStaticArray(unsigned count) : elements(0), size(count)
    {
        if (size)
            elements = static_cast<T*>(::operator new(size * sizeof(T)));
        else
            elements = 0;
    }
    T* elements; // field name inferred
    unsigned size; // field name inferred
};

class TESFile;

class TESFileArray : public BSStaticArray<TESFile*>
{
    TESFileArray(TESFile* const* files, unsigned count) : BSStaticArray<TESFile*>(count)
    {
        for (unsigned i = 0; i < size; ++i)
            elements[i] = files[i];
    }

    static const TESFileArray* GetOrCreate(TESFile* const* appFileA, unsigned auiSize);
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned Add(const T& value)
    {
        unsigned index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), capacity, sizeof(T));
        if (index != ~0u)
            new (static_cast<T*>(data) + index) T(value);
        return index;
    }
};

extern BSTArray<const TESFileArray*, BSTArrayHeapAllocator> DAT_1458d36a0; // ArrayA

// src: PC_PDB_2019 0x140151180
const TESFileArray* TESFileArray::GetOrCreate(TESFile* const* appFileA, unsigned auiSize)
{
    const TESFileArray* result = 0;
    for (unsigned i = 0; !result && i < DAT_1458d36a0.size; ++i) {
        const TESFileArray* entry = static_cast<const TESFileArray**>(DAT_1458d36a0.data)[i];
        bool equal = entry->size == auiSize;
        for (unsigned j = 0; equal && j < auiSize; ++j)
            equal = entry->elements[j] == appFileA[j];
        if (equal)
            result = entry;
    }
    if (!result) {
        result = new TESFileArray(appFileA, auiSize);
        DAT_1458d36a0.Add(result);
    }
    return result;
}
