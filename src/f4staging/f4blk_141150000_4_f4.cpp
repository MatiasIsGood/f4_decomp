// src/f4staging/f4blk_141150000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <new>
#include "Actor.h"

// @f4 0x141154d20
namespace f4m_141154d20 {
// src: PC_PDB_2019 0x141154d20

class Actor : public TESObjectREFR {};

// A counted reference.  src: PC_PDB_2019 (NiPointer<T> { T* m_pObject; })
template <class T>
class NiPointer {
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
    NiPointer(const NiPointer& arOther)
    {
        T* pObject = arOther.m_pObject;
        m_pObject = pObject;
        if (pObject)
            pObject->IncRefCount();
    }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

// A counted reference plus the raw pointer it was taken from.  src: PC_PDB_2019 (layout)
template <class T>
class CombatHandlePtr {
public:
    operator T*() const { return pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

// The small-buffer allocator: a 31-bit capacity, a flag for the in-place buffer, then the buffer.  src: PC_PDB_2019 (names)
class BSTSmallArrayHeapAllocatorCore {
public:
    void* QBuffer() { return uiUsingInternalBuffer ? &pBuffer : pBuffer; }

    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    void* pBuffer;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    uint32_t QAllocSize() const { return ExtendedBuffer.Core.uiAllocSize; }

    union {
        BSTSmallArrayHeapAllocatorCore Core;
        char cStorage[N + sizeof(uint64_t)];
    } ExtendedBuffer;
};

// The engine's dynamic array.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(Allocator::QBuffer()); }

    template <class P0>
    unsigned int Add(P0 aP0);

private:
    template <class P0>
    void ConstructItems(unsigned int uiStart, unsigned int uiCount, P0 aP0)
    {
        T* pItem = QData() + uiStart;
        for (unsigned int i = 0; i < uiCount; ++i, ++pItem) {
            new (pItem) T(aP0);
        }
    }
};

// Appends an element built in place from aP0; returns its index, or -1.  src: PC_PDB_2019 0x141154d20
template <>
template <>
unsigned int BSTArray<Actor*, BSTSmallArrayHeapAllocator<1024> >::Add<CombatHandlePtr<Actor> >(CombatHandlePtr<Actor> aP0)
{
    unsigned int uiCapacity = QAllocSize();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1024> > functor(this);
    unsigned int uiIndex = AddUninitialized(functor, uiCapacity, sizeof(Actor*));
    if (uiIndex != (unsigned int)-1) {
        ConstructItems<CombatHandlePtr<Actor> >(uiIndex, 1, aP0);
    }
    return uiIndex;
}
}   // namespace f4m_141154d20

// @f4 0x141154e00
namespace f4m_141154e00 {
// src: PC_PDB_2019 0x141154e00

class PlayerCharacter : public Actor {};

// A counted reference.  src: PC_PDB_2019 (NiPointer<T> { T* m_pObject; })
template <class T>
class NiPointer {
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
    NiPointer(const NiPointer& arOther)
    {
        T* pObject = arOther.m_pObject;
        m_pObject = pObject;
        if (pObject)
            pObject->IncRefCount();
    }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

// The small-buffer allocator: a 31-bit capacity, a flag for the in-place buffer, then the buffer.  src: PC_PDB_2019 (names)
class BSTSmallArrayHeapAllocatorCore {
public:
    void* QBuffer() { return uiUsingInternalBuffer ? &pBuffer : pBuffer; }

    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    void* pBuffer;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    uint32_t QAllocSize() const { return ExtendedBuffer.Core.uiAllocSize; }

    union {
        BSTSmallArrayHeapAllocatorCore Core;
        char cStorage[N + sizeof(uint64_t)];
    } ExtendedBuffer;
};

// The engine's dynamic array.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(Allocator::QBuffer()); }

    template <class P0>
    unsigned int Add(P0 aP0);

private:
    template <class P0>
    void ConstructItems(unsigned int uiStart, unsigned int uiCount, P0 aP0)
    {
        T* pItem = QData() + uiStart;
        for (unsigned int i = 0; i < uiCount; ++i, ++pItem) {
            new (pItem) T(aP0);
        }
    }
};

// Appends an element built in place from aP0; returns its index, or -1.  src: PC_PDB_2019 0x141154e00
template <>
template <>
unsigned int BSTArray<Actor*, BSTSmallArrayHeapAllocator<1024> >::Add<NiPointer<PlayerCharacter> >(NiPointer<PlayerCharacter> aP0)
{
    unsigned int uiCapacity = QAllocSize();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1024> > functor(this);
    unsigned int uiIndex = AddUninitialized(functor, uiCapacity, sizeof(Actor*));
    if (uiIndex != (unsigned int)-1) {
        ConstructItems<NiPointer<PlayerCharacter> >(uiIndex, 1, aP0);
    }
    return uiIndex;
}
}   // namespace f4m_141154e00

// @f4 0x141154f90
namespace f4m_141154f90 {
struct BSFixedString {
    const char* data;
    BSFixedString(const char* text);
    ~BSFixedString();
};

struct Node {
    char header[8];
    char name[8];
};

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
Node* FUN_141155cc0(void* owner, bool flag);
void FUN_141b41fc0(void* destination, const BSFixedString& source);
void FUN_1410cb9e0(Node* node, void* context);
void FUN_1410c95a0(void* result, void* name, void* context);

// Creates a named node, labels it and registers it.
void* FUN_141154f90(void* result, void* name, void* owner, void* context)
{
    Node* node = FUN_141155cc0(owner, true);
    char buffer[260];
    FormatTextBuffer(buffer, 260, "ConditionalNode - %s", name);
    FUN_141b41fc0(node->name, BSFixedString(buffer));
    FUN_1410cb9e0(node, context);
    FUN_1410c95a0(result, name, context);
    return result;
}
}   // namespace f4m_141154f90
