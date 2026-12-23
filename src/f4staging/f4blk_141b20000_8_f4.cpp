// src/f4staging/f4blk_141b20000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSSpinLock.h"

// @f4 0x141b282d0
namespace f4m_141b282d0 {
class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arString);
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    void* pData;   // 0x0
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;   // 0x0
    unsigned int uiLock;           // 0x4
};

inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty("");
    return empty;
}

extern BSReadWriteLock DAT_145b5be70;
extern BSFixedString DAT_145b5cd78;

enum INPUT_DEVICE { };

class InputEvent {
public:
    virtual ~InputEvent();
    virtual bool HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;

    INPUT_DEVICE eDevice;     // 0x8
    int _DeviceID;            // 0xc
    int eEventType;           // 0x10
    InputEvent* pNext;        // 0x18
    unsigned int uiTimeCode;  // 0x20
    int eHandled;             // 0x24
};

class DeviceConnectEvent : public InputEvent {
public:
    bool bConnected;          // 0x28
};

class IDEvent : public InputEvent {
public:
    BSFixedString strUserEvent;   // 0x28
    unsigned int uiIdCode;        // 0x30
    bool bDisabled;               // 0x34
};

template <class T>
class ArrayReverseIterator {
public:
    explicit ArrayReverseIterator(T* apCurrent) : pCurrent(apCurrent) {}
    ~ArrayReverseIterator() {}
    bool operator!=(const ArrayReverseIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    ArrayReverseIterator& operator++()
    {
        --pCurrent;
        return *this;
    }
    T& operator*() const { return *pCurrent; }

    T* pCurrent;
};

template <class T, class Allocator>
inline ArrayReverseIterator<T> ArrayRBegin(BSTArray<T, Allocator>& arArray)
{
    return ArrayReverseIterator<T>(!arArray.size ? 0 : static_cast<T*>(arArray.data) + (arArray.size - 1));
}

template <class T, class Allocator>
inline ArrayReverseIterator<T> ArrayREnd(BSTArray<T, Allocator>& arArray)
{
    return ArrayReverseIterator<T>(!arArray.size ? 0 : static_cast<T*>(arArray.data) - 1);
}

namespace UserEvents {
    enum INPUT_CONTEXT_ID { };
}

class ControlMap {
public:
    struct UserEventMapping {
        UserEventMapping() : byIndexInContext(0), bRemappable(0), bLinked(0), iLinkedMappingIndex(-1) {}

        BSFixedString strEventID;        // 0x0
        unsigned int uiInputKey;         // 0x8
        unsigned char byIndexInContext;  // 0xc
        bool bRemappable;                // 0xd
        bool bLinked;                    // 0xe
        int iLinkedMappingIndex;         // 0x10
    };

    struct InputContext {
        BSTArray<UserEventMapping, BSTArrayHeapAllocator> DeviceMappingsA[7];   // 0x0
    };

    void MapToUserEvent(InputEvent* apEvent);

protected:
    bool IsValidUserEvent(const UserEventMapping& arMapping, INPUT_DEVICE aeDevice) const;
    static int MappingsValueCompFunc(const UserEventMapping& arLeft, const UserEventMapping& arRight);

public:
    char cSingletonUnk00;                                                           // 0x0
    InputContext* pControlMapA[33];                                                 // 0x8
    BSTArray<void*, BSTArrayHeapAllocator> LinkedMappingsA;                         // 0x110
    BSTArray<UserEvents::INPUT_CONTEXT_ID, BSTArrayHeapAllocator> ContextPriorityStack;   // 0x128
    unsigned char byTextEntryCount;                                                 // 0x140
    bool bIgnoreKeyboardMouse;                                                      // 0x141
};

// BSTArray<T, Allocator>::operator[]
template <class T, class Allocator>
inline const T& ArrayAt(const BSTArray<T, Allocator>& arArray, uint32_t auiIndex)
{
    const T* pData = static_cast<const T*>(arArray.data);
    return pData[auiIndex];
}

template <class T, class Compare, class Allocator, class Key>
inline uint32_t FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Key& aKey, Compare& aCompare, bool& abFound)
{
    uint32_t uiIndex = 0xFFFFFFFF;
    abFound = false;
    if (!arArray.size)
        uiIndex = 0;
    else
    {
        int iLow = 0;
        int iHigh = arArray.size - 1;
        while (iLow <= iHigh && uiIndex == 0xFFFFFFFF)
        {
            const int iMid = iLow + ((iHigh - iLow) >> 1);
            const int iCompare = aCompare(aKey, ArrayAt(arArray, static_cast<uint32_t>(iMid)));
            if (iCompare > 0)
                iLow = iMid + 1;
            else if (iCompare < 0)
                iHigh = iMid - 1;
            else
            {
                uiIndex = iMid;
                abFound = true;
            }
        }
        if (uiIndex == 0xFFFFFFFF)
            uiIndex = iLow;
    }
    return uiIndex;
}

template <class T, class Compare, class Allocator, class Key>
inline uint32_t SortedFind(const BSTArray<T, Allocator>& arArray, const Key& aKey, Compare& aCompare)
{
    bool bFound;
    const uint32_t uiIndex = FindFirstGreaterEqualSorted(arArray, aKey, aCompare, bFound);
    return bFound ? uiIndex : 0xFFFFFFFF;
}

// src: PC_PDB_2019 0x141b282d0
void ControlMap::MapToUserEvent(InputEvent* apEvent)
{
    DAT_145b5be70.LockForRead();
    if (apEvent->eEventType == 5)
        bIgnoreKeyboardMouse = static_cast<DeviceConnectEvent*>(apEvent)->bConnected;
    if (apEvent->HasIDCode() && apEvent->QUserEvent() == BSShaderDataEmptyPath()) {
        IDEvent* pIDEvent = static_cast<IDEvent*>(apEvent);
        pIDEvent->strUserEvent = DAT_145b5cd78;
        for (ArrayReverseIterator<UserEvents::INPUT_CONTEXT_ID> it = ArrayRBegin(ContextPriorityStack);
             apEvent->QUserEvent() == DAT_145b5cd78 && it != ArrayREnd(ContextPriorityStack); ++it) {
            InputContext* pContext = pControlMapA[*it];
            if (pContext) {
                const BSTArray<UserEventMapping, BSTArrayHeapAllocator>& rMappings = pContext->DeviceMappingsA[apEvent->eDevice];
                UserEventMapping mappingMatch;
                mappingMatch.uiInputKey = pIDEvent->uiIdCode;
                const uint32_t uiIndex = SortedFind(rMappings, mappingMatch, MappingsValueCompFunc);
                if (uiIndex != 0xFFFFFFFF) {
                    mappingMatch = ArrayAt(rMappings, uiIndex);
                    pIDEvent->strUserEvent = mappingMatch.strEventID;
                    pIDEvent->bDisabled = !IsValidUserEvent(mappingMatch, apEvent->eDevice);
                }
            }
        }
    }
    DAT_145b5be70.UnlockRead();
}
}   // namespace f4m_141b282d0

// @f4 0x141b28690
namespace f4m_141b28690 {
namespace UserEvents {
enum INPUT_CONTEXT_ID : int;
}

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();
};

extern BSReadWriteLock DAT_145b5be70;

template <class T>
struct BSWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* entry) : entry(entry) {}
    BSTArrayIterator(const BSTArrayIterator& other) : entry(other.entry) {}
    ~BSTArrayIterator() {}

    bool operator!=(const BSTArrayIterator& other) const { return entry != other.entry; }
    const T& operator*() const { return *entry; }
    BSTArrayIterator& operator--()
    {
        --entry;
        return *this;
    }
    T* get() const { return entry; }

private:
    T* entry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    T* Data() const { return static_cast<T*>(this->data); }

public:
    typedef BSTArrayIterator<T> iterator;
    iterator rbegin() const
    {
        if (size == 0)
            return iterator(nullptr);
        return iterator(Data() + (size - 1));
    }

    iterator rend() const
    {
        if (size == 0)
            return iterator(nullptr);
        return iterator(Data() - 1);
    }

    void RemoveAt(iterator entry)
    {
        T* data = Data();
        const unsigned index = static_cast<unsigned>(entry.get() - data);
        if (size == 1) {
            if (data)
                size = 0;
        } else {
            MoveItems(data, index, index + 1, size - index - 1, sizeof(T));
            --size;
        }
    }
};

class ControlMap {
public:
    bool PopInputContext(UserEvents::INPUT_CONTEXT_ID context);

private:
    unsigned char controlState[0x128];
    BSTArray<UserEvents::INPUT_CONTEXT_ID, BSTArrayHeapAllocator> contextPriorityStack;
};

// src: PC_PDB_2019 0x141b28690
bool ControlMap::PopInputContext(UserEvents::INPUT_CONTEXT_ID context)
{
    BSAutoLock<BSReadWriteLock, BSWriteLockPolicy> guard(DAT_145b5be70);
    bool removed = false;
    for (BSTArrayIterator<UserEvents::INPUT_CONTEXT_ID> entry = contextPriorityStack.rbegin();
         !removed && entry != contextPriorityStack.rend(); --entry) {
        if (*entry == context) {
            contextPriorityStack.RemoveAt(entry);
            removed = true;
        }
    }
    return removed;
}
}   // namespace f4m_141b28690
