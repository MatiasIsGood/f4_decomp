// src/f4staging/f4blk_140ac0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <new>
#include "BSTArray.h"
#include "BSIntrusiveRefCounted.h"
#include "MemoryManager.h"
#include <type_traits>
#include <intrin.h>

// @f4 0x140ac6640
namespace f4m_140ac6640 {
// src: PC_PDB_2019 0x140ac6640

template <class T>
struct BSTOptional_140ac6640 {
    BSTOptional_140ac6640() : m_hasValue(false) {}
    BSTOptional_140ac6640(const BSTOptional_140ac6640& rhs) : m_hasValue(false) {
        if (rhs.m_hasValue) {
            new (&m_value) T(rhs.m_value);
            m_hasValue = true;
        }
    }
    BSTOptional_140ac6640& operator=(const BSTOptional_140ac6640& rhs) {
        if (&rhs != this) {
            if (rhs.m_hasValue) {
                if (m_hasValue) {
                    m_value = rhs.m_value;
                } else {
                    new (&m_value) T(rhs.m_value);
                    m_hasValue = true;
                }
            } else if (m_hasValue) {
                m_hasValue = false;
            }
        }
        return *this;
    }

    T m_value;
    bool m_hasValue;
};

struct EventData_140ac6640 {
    EventData_140ac6640(const BSTOptional_140ac6640<uint32_t>& opt)
        : m_opt(opt) {}

    BSTOptional_140ac6640<uint32_t> m_opt;
    bool m_dirty;
};

struct EventSource_140ac6640 {
    char m_unk00[0x460];
    BSTOptional_140ac6640<uint32_t> m_opt;
    bool m_dirty;
    char m_pad[3];
    BSSpinLock m_lock;

    EventData_140ac6640 ReadAndClear() {
        BSAutoLock<BSSpinLock> guard(m_lock);
        EventData_140ac6640 out(m_opt);
        out.m_dirty = m_dirty;
        
        return out;
    }
};

class EventSink_140ac6640 {
public:
    const BSTOptional_140ac6640<EventData_140ac6640>& GetEventData_140ac6640();

    BSTOptional_140ac6640<EventData_140ac6640> m_data;
    EventSource_140ac6640* m_source;
};

const BSTOptional_140ac6640<EventData_140ac6640>& EventSink_140ac6640::GetEventData_140ac6640() {
    if (!m_data.m_hasValue) {
        EventData_140ac6640 tmp = m_source->ReadAndClear();
        if (m_data.m_hasValue) {
            m_data.m_value = tmp;
        } else {
            new (&m_data.m_value) EventData_140ac6640(tmp);
            m_data.m_hasValue = true;
        }
    }
    return m_data;
}
}   // namespace f4m_140ac6640

// @f4 0x140ac6a60
namespace f4m_140ac6a60 {
// src: PC_PDB_2019 0x140ac6a60

template <class T>
struct BSTOptional_140ac6a60 {
    BSTOptional_140ac6a60() : m_hasValue(false) {}
    BSTOptional_140ac6a60(const BSTOptional_140ac6a60& rhs) : m_hasValue(false) {
        if (rhs.m_hasValue) {
            new (&m_value) T(rhs.m_value);
            m_hasValue = true;
        }
    }
    BSTOptional_140ac6a60& operator=(const BSTOptional_140ac6a60& rhs) {
        if (&rhs != this) {
            if (rhs.m_hasValue) {
                if (m_hasValue) {
                    m_value = rhs.m_value;
                } else {
                    new (&m_value) T(rhs.m_value);
                    m_hasValue = true;
                }
            } else if (m_hasValue) {
                m_hasValue = false;
            }
        }
        return *this;
    }

    T m_value;
    bool m_hasValue;
};

struct EventData_140ac6a60 {
    EventData_140ac6a60(const BSTOptional_140ac6a60<uint8_t>& opt)
        : m_opt(opt) {}

    BSTOptional_140ac6a60<uint8_t> m_opt;
    bool m_dirty;
};

struct EventSource_140ac6a60 {
    char m_unk00[0x480];
    BSTOptional_140ac6a60<uint8_t> m_opt;
    bool m_dirty;
    char m_pad[1];
    BSSpinLock m_lock;

    EventData_140ac6a60 ReadAndClear() {
        BSAutoLock<BSSpinLock> guard(m_lock);
        EventData_140ac6a60 out(m_opt);
        out.m_dirty = m_dirty;
        
        return out;
    }
};

class EventSink_140ac6a60 {
public:
    const BSTOptional_140ac6a60<EventData_140ac6a60>& GetEventData_140ac6a60();

    BSTOptional_140ac6a60<EventData_140ac6a60> m_data;
    EventSource_140ac6a60* m_source;
};

const BSTOptional_140ac6a60<EventData_140ac6a60>& EventSink_140ac6a60::GetEventData_140ac6a60() {
    if (!m_data.m_hasValue) {
        EventData_140ac6a60 tmp = m_source->ReadAndClear();
        if (m_data.m_hasValue) {
            m_data.m_value = tmp;
        } else {
            new (&m_data.m_value) EventData_140ac6a60(tmp);
            m_data.m_hasValue = true;
        }
    }
    return m_data;
}
}   // namespace f4m_140ac6a60

// @f4 0x140ac6c10
namespace f4m_140ac6c10 {
// ported from the verified sibling 0x140a9e1a0 (f4decomp maintainers starting_draft)

// src: PC_PDB_2019 0x140ac6c10 (function name)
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

template <class TFunctor> class BSTCachedCalculation_140ac6c10;

// Closure for the lambda in HUDRolloverModel.cpp capturing multiActivateButtonsA. src: reasoned (capture name)
// src: PDB 1.10.155 (lambda capture and call operator)
class lambda_2b8d0fee93a8399f31f3f9c9db4a7a6b
{
public:
    MultiActivateManager::ButtonInfo operator()() const { return multiActivateButtonsA[MultiActivateManager::BTN_A]; }

    BSTSmallArray<MultiActivateManager::ButtonInfo, 4>& multiActivateButtonsA; // 00
};

// src: PC_PDB_2019 0x140ac6c10 (call operator); src: PDB 1.10.155 (template instance and functor member)
template <>
class BSTCachedCalculation_140ac6c10<lambda_2b8d0fee93a8399f31f3f9c9db4a7a6b> : protected BSTOptional<MultiActivateManager::ButtonInfo>
{
public:
    MultiActivateManager::ButtonInfo& operator()();

    lambda_2b8d0fee93a8399f31f3f9c9db4a7a6b Functor; // 28
};

// src: PC_PDB_2019 0x140ac6c10
MultiActivateManager::ButtonInfo& BSTCachedCalculation_140ac6c10<lambda_2b8d0fee93a8399f31f3f9c9db4a7a6b>::operator()()
{
    if (!QHasValue()) SetValue(Functor());
    return QValue();
}
}   // namespace f4m_140ac6c10
