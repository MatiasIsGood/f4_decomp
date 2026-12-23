// src/f4staging/f4blk_140a90000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSIntrusiveRefCounted.h"
#include "MemoryManager.h"
#include <new>
#include <type_traits>
#include <intrin.h>

// @f4 0x140a9e1a0
namespace f4m_140a9e1a0 {
// src: PC_PDB_2019 0x140a9e1a0 (function name)
// src: PDB 1.10.155 (class, struct, member, method, enumerator and layout of the stand-in types)

// src: PDB 1.10.155 (class, virtual destructor): BSIntrusiveRefCounted base sits at 0x8 in this class
class IMultiActivateUser : public BSIntrusiveRefCounted
{
public:
    virtual ~IMultiActivateUser();
};

// src: PDB 1.10.155 (policy, Acquire and Release)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr)
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->uiRefCount));
    }

    static void Release(T* apPtr)
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->uiRefCount)) == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template, constructors, destructor and assignment)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr)
    {
        if (pPtr)
            RefCountPolicy<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefCountPolicy<T>::Release(pPtr);
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arspOther)
    {
        T* pOldPtr = pPtr;
        if (arspOther.pPtr != pOldPtr)
        {
            if (arspOther.pPtr)
                RefCountPolicy<T>::Acquire(arspOther.pPtr);
            pPtr = arspOther.pPtr;
            if (pOldPtr)
                RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* pPtr;
};

class DynamicMemoryManagementPol;

// src: PDB 1.10.155 (class template, members, constructors, destructor, QString and assignment;
// Set is bound in the shared symbol map at 0x140044040)
template <class TChar, int TLength, class TPolicy>
class BSStringT
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    BSStringT(const BSStringT& arString) : pString(0), sLen(0), sMaxLen(0) { Set(arString.QString(), 0); }
    ~BSStringT()
    {
        if (pString)
        {
            MemoryManager::Instance().Deallocate(pString, false);
            pString = 0;
        }
    }

    const TChar* QString() const { return pString ? pString : ""; }
    // Q14: in the original build BSStringT::Set's template body is visible and does not modify sibling locals
    __declspec(noalias) bool Set(const TChar* apString, unsigned __int64 auiLength);

    BSStringT& operator=(const BSStringT& arString)
    {
        Set(arString.QString(), 0);
        return *this;
    }

    TChar* pString;               // 00
    unsigned short sLen;          // 08
    unsigned short sMaxLen;       // 0a
};

// src: PDB 1.10.155 (small-array heap allocator core)
class BSTSmallArrayHeapAllocatorCore
{
public:
    unsigned int QAllocSize() const { return uiAllocSize; }
    void* QBuffer()
    {
        if (uiUsingInternalBuffer)
            return Buffer.InternalA;
        else
            return Buffer.pExternal;
    }
    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (buffer union and accessors)
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        unsigned char RawBuffer[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (class template over the allocator and BSTArrayBase)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
};

template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};

namespace MultiActivateManager
{
    // src: PDB 1.10.155 (enumeration and enumerators)
    enum BUTTON_INDEX
    {
        BTN_A = 0,
        BTN_B = 1,
        BTN_SECONDARYACTIVATE = 1,
        BTN_X = 2,
        BTN_Y = 3,
        BTN_COUNT = 4
    };

    // src: PDB 1.10.155 (struct and its members)
    struct ButtonInfo
    {
        BSStringT<char, -1, DynamicMemoryManagementPol> TextStr;                                  // 00
        BSTSmartPointer<IMultiActivateUser, BSTSmartPointerIntrusiveRefCount> spCallbackObj;     // 10
        BUTTON_INDEX eButtonIndex;                                                                // 18
        bool IsEnabled;                                                                           // 1c
    };
}

// src: PDB 1.10.155 (class template, buffer, flag and accessors)
template <class T>
class BSTOptional
{
public:
    bool QHasValue() const { return hasValue; }
    T& QValue() { return *reinterpret_cast<T*>(&AlignedBuffer); }
    const T& QValue() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }

    void SetValue(const T& arValue)
    {
        if (hasValue)
        {
            QValue() = arValue;
        }
        else
        {
            new (&AlignedBuffer) T(arValue);
            hasValue = true;
        }
    }

    std::_Align_type<double, sizeof(T)> AlignedBuffer; // 00
    bool hasValue;
};

template <class TFunctor> class BSTCachedCalculation;

// Closure for the lambda in HUDQuickContainerDataModel.cpp capturing multiActivateButtonsA.
// src: PDB 1.10.155 (lambda capture and call operator)
class lambda_02b2de47ee87a9e4f40fbd9985f7b425
{
public:
    MultiActivateManager::ButtonInfo operator()() const { return multiActivateButtonsA[MultiActivateManager::BTN_SECONDARYACTIVATE]; }

    BSTSmallArray<MultiActivateManager::ButtonInfo, 4>& multiActivateButtonsA; // 00
};

// src: PC_PDB_2019 0x140a9e1a0 (call operator); src: PDB 1.10.155 (template instance and functor member)
template <>
class BSTCachedCalculation<lambda_02b2de47ee87a9e4f40fbd9985f7b425> : protected BSTOptional<MultiActivateManager::ButtonInfo>
{
public:
    MultiActivateManager::ButtonInfo& operator()();

    lambda_02b2de47ee87a9e4f40fbd9985f7b425 Functor; // 28
};

// src: PC_PDB_2019 0x140a9e1a0
MultiActivateManager::ButtonInfo& BSTCachedCalculation<lambda_02b2de47ee87a9e4f40fbd9985f7b425>::operator()()
{
    if (!QHasValue()) SetValue(Functor());
    return QValue();
}
}   // namespace f4m_140a9e1a0
