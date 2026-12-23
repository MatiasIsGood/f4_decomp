// src/f4staging/f4blk_1407b0000_0_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include <new>
#include <string.h>

// @f4 0x1407b0670
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1407b0670 {
// src: PC_PDB_2019 0x1407b0670
#define BSTARRAY_SPECIAL_MEMBERS

extern __declspec(thread) unsigned int DAT_146a8c9c0;

class AutoMemContext {
public:
    AutoMemContext(unsigned int context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

    unsigned int previous;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    // Q14: the game stores the pointer both before and after taking the reference
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        Assign(arOther.m_pObject);
    }
    void Assign(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        m_pObject = apObject;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            T* pPrevious = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pPrevious)
                pPrevious->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& back() { return static_cast<T*>(this->data)[size - 1]; }

    uint32_t Add(const T& arItem)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (uiIndex != 0xffffffff) {
            T* pItem = static_cast<T*>(this->data) + uiIndex;
            new (pItem) T(arItem);
        }
        return uiIndex;
    }

    void clear()
    {
        T* pItems = static_cast<T*>(this->data);
        if (pItems) {
            uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i)
                pItems[i].~T();
            this->Deallocate();
            size = 0;
        }
    }
};

class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual size_t DoRead(void* apBuffer, size_t auiBytes);

    size_t Read(void* apBuffer, size_t auiBytes)
    {
        size_t uiRead = DoRead(apBuffer, auiBytes);
        m_uiAbsoluteCurrentPos += uiRead;
        return uiRead;
    }

    uint64_t m_uiAbsoluteCurrentPos;
};

class BGSDistantTreeBlock {
public:
    struct TreeType {
        unsigned int unk00;
        float unk04;
        float unk08;
        float unk0C;
        float unk10;
        float unk14;
        float unk18;
        NiPointer<NiRefObject> spUnk20;
    };

    static void ReadTypes(NiBinaryStream& arInputFile);
    static void AddType(const TreeType& arType);

private:
    static void AllocateStaticDataForTreeType(TreeType& arType);
};

extern BSTArray<BGSDistantTreeBlock::TreeType, BSTArrayHeapAllocator> DAT_145a1cbf0;

inline void BGSDistantTreeBlock::AddType(const TreeType& arType)
{
    AutoMemContext kContext(0x53);
    DAT_145a1cbf0.Add(arType);
    AllocateStaticDataForTreeType(DAT_145a1cbf0.back());
}

void BGSDistantTreeBlock::ReadTypes(NiBinaryStream& arInputFile)
{
    AutoMemContext kContext(0x53);
    DAT_145a1cbf0.clear();

    unsigned int uiNumTypes = 0;
    arInputFile.Read(&uiNumTypes, sizeof(uiNumTypes));
    for (unsigned int i = 0; i < uiNumTypes; ++i) {
        TreeType kNewType;
        arInputFile.Read(&kNewType.unk00, sizeof(kNewType.unk00));
        arInputFile.Read(&kNewType.unk04, sizeof(float));
        arInputFile.Read(&kNewType.unk08, sizeof(float));
        arInputFile.Read(&kNewType.unk0C, sizeof(float));
        arInputFile.Read(&kNewType.unk10, sizeof(float));
        arInputFile.Read(&kNewType.unk14, sizeof(float));
        arInputFile.Read(&kNewType.unk18, sizeof(float));
        arInputFile.Read(&kNewType.spUnk20, sizeof(kNewType.spUnk20));
        // Q14: the pointer value stored in the file is meaningless; the bytes are zeroed, then the pointer reset
        memset(&kNewType.spUnk20, 0, sizeof(kNewType.spUnk20));
        kNewType.spUnk20 = 0;
        AddType(kNewType);
    }
}
}   // namespace f4m_1407b0670
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
