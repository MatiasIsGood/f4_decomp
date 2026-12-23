// src/f4staging/f4blk_140f40000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"

// @f4 0x140f41740
namespace f4m_140f41740 {
// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted
{
public:
    long uiRefCount;   // 0x00 (volatile-qualified in the PDB)
};

// src: PC_PDB_2019 (BSPathingRequest : BSIntrusiveRefCounted, polymorphic; only the count and the destructor are used here)
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount<T>: static Acquire/Release)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr)
    {
        if (apPtr)
            _InterlockedIncrement(&apPtr->uiRefCount);
    }
    static void Release(T* apPtr)
    {
        if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
            delete apPtr;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>: one pointer)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arRHS) : pPtr(arRHS.pPtr)
    {
        if (pPtr)
            RefManager<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager<T>::Release(pPtr);
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)   // kept copy 0x14000d7d0 (BSPathingSolution)
    {
        // Q14: compare spelled right-hand side first, as the kept copy loads and compares it (cmp new, old)
        if (arRHS.pPtr != pPtr)
        {
            T* pOld = pPtr;
            T* pNew = arRHS.pPtr;
            if (pNew)
                RefManager<T>::Acquire(pNew);
            pPtr = pNew;
            if (pOld)
                RefManager<T>::Release(pOld);
        }
        return *this;
    }

    T* pPtr;
};

// src: PC_PDB_2019 (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
    template <class K, class V>
    unsigned int Add(K akKey, V aValue);   // 0x140f40430
};

// src: PC_PDB_2019 (BSPathingStreamRead: the pathing save-game reader)
class BSPathingStreamRead
{
public:
    virtual ~BSPathingStreamRead();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void ReadUInt32(unsigned int& auiValue);   // src: reasoned name (reads the 4-byte key)
};

template <class T, unsigned int N>
class BSTSmartPointerPathingFactoryManager;

template <class T, template <class> class RefManager, unsigned int N>
class BSTPathingFactoryManager
{
public:
    static bool Read(BSPathingStreamRead& arStream, BSTSmartPointer<T, RefManager>& aspObject);   // 0x140f41610
};

template <class T, class Factory, class Allocator>
class BSTPathingSmartPointerMap
{
public:
    bool Read(BSPathingStreamRead& arStream, BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>& aspRetObject);

private:
    bool GetAt(T* const& akKey, BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>& aspObject) const
    {
        unsigned int uiFound = 0xffffffff;
        for (unsigned int i = 0; i < PointerTupleArray.size && uiFound == 0xffffffff; ++i)
        {
            if (akKey == PointerTupleArray[i].first)
                uiFound = i;
        }
        bool bFound = uiFound != 0xffffffff;
        if (bFound)
            aspObject = PointerTupleArray[uiFound].second;
        return bFound;
    }
    void SetAt(T* const& akKey, const BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>& aspObject)
    {
        unsigned int uiFound = 0xffffffff;
        for (unsigned int i = 0; i < PointerTupleArray.size && uiFound == 0xffffffff; ++i)
        {
            if (akKey == PointerTupleArray[i].first)
                uiFound = i;
        }
        if (uiFound != 0xffffffff)
            PointerTupleArray[uiFound].second = aspObject;
        else
            PointerTupleArray.Add(akKey, aspObject);
    }

    BSTArray<BSTTuple<T*, BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> >, Allocator> PointerTupleArray;   // 0x00
};

// src: PC_PDB_2019 0x140f41740
template <>
bool BSTPathingSmartPointerMap<BSPathingRequest, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>, BSScrapArrayAllocator>::Read(BSPathingStreamRead& arStream, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRetObject)
{
    unsigned int uiptrAsInt;
    arStream.ReadUInt32(uiptrAsInt);
    BSPathingRequest* pptr = reinterpret_cast<BSPathingRequest*>(uiptrAsInt);
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spObject;
    // Q14: one exit through bResult; two returns give a different register choice in the inlined GetAt
    bool bResult = true;
    if (pptr && !GetAt(pptr, spObject))
    {
        bResult = BSTPathingFactoryManager<BSPathingRequest, BSTSmartPointerIntrusiveRefCount, 64>::Read(arStream, aspRetObject);
        SetAt(pptr, aspRetObject);
    }
    else
    {
        aspRetObject = spObject;
    }
    return bResult;
}
}   // namespace f4m_140f41740

// @f4 0x140f41850
namespace f4m_140f41850 {
// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted
{
public:
    long uiRefCount;   // 0x00 (volatile-qualified in the PDB)
};

// src: PC_PDB_2019 (BSPathingSolution : BSIntrusiveRefCounted; only the count is used here)
class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    ~BSPathingSolution();   // 0x14249c4f0
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount<T>: static Acquire/Release)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr)
    {
        if (apPtr)
            _InterlockedIncrement(&apPtr->uiRefCount);
    }
    static void Release(T* apPtr)
    {
        if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
            delete apPtr;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>: one pointer)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arRHS) : pPtr(arRHS.pPtr)
    {
        if (pPtr)
            RefManager<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager<T>::Release(pPtr);
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)   // kept copy 0x14000d7d0 (BSPathingSolution)
    {
        // Q14: compare spelled right-hand side first, as the kept copy loads and compares it (cmp new, old)
        if (arRHS.pPtr != pPtr)
        {
            T* pOld = pPtr;
            T* pNew = arRHS.pPtr;
            if (pNew)
                RefManager<T>::Acquire(pNew);
            pPtr = pNew;
            if (pOld)
                RefManager<T>::Release(pOld);
        }
        return *this;
    }

    T* pPtr;
};

// src: PC_PDB_2019 (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
    template <class K, class V>
    unsigned int Add(K akKey, V aValue);   // 0x140f40430
};

// src: PC_PDB_2019 (BSPathingStreamRead: the pathing save-game reader)
class BSPathingStreamRead
{
public:
    virtual ~BSPathingStreamRead();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void ReadUInt32(unsigned int& auiValue);   // src: reasoned name (reads the 4-byte key)
};

template <class T, unsigned int N>
class BSTSmartPointerPathingFactoryManager;

template <class T, template <class> class RefManager, unsigned int N>
class BSTPathingFactoryManager
{
public:
    static bool Read(BSPathingStreamRead& arStream, BSTSmartPointer<T, RefManager>& aspObject);   // 0x140f41610
};

template <class T, class Factory, class Allocator>
class BSTPathingSmartPointerMap
{
public:
    bool Read(BSPathingStreamRead& arStream, BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>& aspRetObject);

private:
    // src: reasoned name (the index of the key's tuple, or -1). Q14: GetAt and SetAt share this find; with the loop
    // written out in both, VS2012 does not inline SetAt into this Read as the game does. The same template body stays
    // byte-exact for the matched BSPathingRequest instance 0x140f41740.
    unsigned int FindIndex(T* const& akKey) const
    {
        unsigned int uiFound = 0xffffffff;
        for (unsigned int i = 0; i < PointerTupleArray.size && uiFound == 0xffffffff; ++i)
        {
            if (akKey == PointerTupleArray[i].first)
                uiFound = i;
        }
        return uiFound;
    }
    bool GetAt(T* const& akKey, BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>& aspObject) const
    {
        unsigned int uiFound = FindIndex(akKey);
        bool bFound = uiFound != 0xffffffff;
        if (bFound)
            aspObject = PointerTupleArray[uiFound].second;
        return bFound;
    }
    void SetAt(T* const& akKey, const BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>& aspObject)
    {
        unsigned int uiFound = FindIndex(akKey);
        if (uiFound != 0xffffffff)
            PointerTupleArray[uiFound].second = aspObject;
        else
            PointerTupleArray.Add(akKey, aspObject);
    }

    BSTArray<BSTTuple<T*, BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> >, Allocator> PointerTupleArray;   // 0x00
};

// src: PC_PDB_2019 0x140f41850
template <>
bool BSTPathingSmartPointerMap<BSPathingSolution, BSTSmartPointerPathingFactoryManager<BSPathingSolution, 64>, BSScrapArrayAllocator>::Read(BSPathingStreamRead& arStream, BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspRetObject)
{
    unsigned int uiptrAsInt;
    arStream.ReadUInt32(uiptrAsInt);
    BSPathingSolution* pptr = reinterpret_cast<BSPathingSolution*>(uiptrAsInt);
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spObject;
    // Q14: one exit through bResult; two returns give a different register choice in the inlined GetAt
    bool bResult = true;
    if (pptr && !GetAt(pptr, spObject))
    {
        bResult = BSTPathingFactoryManager<BSPathingSolution, BSTSmartPointerIntrusiveRefCount, 64>::Read(arStream, aspRetObject);
        SetAt(pptr, aspRetObject);
    }
    else
    {
        aspRetObject = spObject;
    }
    return bResult;
}
}   // namespace f4m_140f41850

// @f4 0x140f41a10
namespace f4m_140f41a10 {
// src: PC_PDB_2019 (IMovementPlayIdleResult, vtable 0x14302f208); reasoned: it counts its own references through virtuals
class IMovementPlayIdleResult
{
public:
    virtual ~IMovementPlayIdleResult();
    virtual void unk08();
    virtual void IncRef();             // src: reasoned name (vtable +0x10, called to acquire)
    virtual unsigned int DecRef();     // src: reasoned name (vtable +0x18, the count left after a release)
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount<T>: static Acquire/Release)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->IncRef();
    }
    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>: one pointer)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arRHS) : pPtr(arRHS.pPtr)
    {
        if (pPtr)
            RefManager<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager<T>::Release(pPtr);
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)   // kept copy 0x14000d7d0 (BSPathingSolution)
    {
        // Q14: compare spelled right-hand side first, as the kept copy loads and compares it (cmp new, old)
        if (arRHS.pPtr != pPtr)
        {
            T* pOld = pPtr;
            T* pNew = arRHS.pPtr;
            if (pNew)
                RefManager<T>::Acquire(pNew);
            pPtr = pNew;
            if (pOld)
                RefManager<T>::Release(pOld);
        }
        return *this;
    }

    T* pPtr;
};

// src: PC_PDB_2019 (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
    template <class K, class V>
    unsigned int Add(K akKey, V aValue);   // 0x140f40430
};

// src: PC_PDB_2019 (BSPathingStreamRead: the pathing save-game reader)
class BSPathingStreamRead
{
public:
    virtual ~BSPathingStreamRead();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void ReadUInt32(unsigned int& auiValue);   // src: reasoned name (reads the 4-byte key)
};

// src: reasoned (the play-idle results are not created by the stream: the dummy factory reads nothing)
struct IMovementPlayIdleResultDummyFactory
{
    static bool Read(BSPathingStreamRead& arStream, BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount>& aspObject)
    {
        return true;
    }
};

template <class T, class Factory, class Allocator>
class BSTPathingSmartPointerMap
{
public:
    bool Read(BSPathingStreamRead& arStream, BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>& aspRetObject);

private:
    bool GetAt(T* const& akKey, BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>& aspObject) const
    {
        unsigned int uiFound = 0xffffffff;
        for (unsigned int i = 0; i < PointerTupleArray.size && uiFound == 0xffffffff; ++i)
        {
            if (akKey == PointerTupleArray[i].first)
                uiFound = i;
        }
        bool bFound = uiFound != 0xffffffff;
        if (bFound)
            aspObject = PointerTupleArray[uiFound].second;
        return bFound;
    }
    void SetAt(T* const& akKey, const BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>& aspObject)
    {
        unsigned int uiFound = 0xffffffff;
        for (unsigned int i = 0; i < PointerTupleArray.size && uiFound == 0xffffffff; ++i)
        {
            if (akKey == PointerTupleArray[i].first)
                uiFound = i;
        }
        if (uiFound != 0xffffffff)
            PointerTupleArray[uiFound].second = aspObject;
        else
            PointerTupleArray.Add(akKey, aspObject);
    }

    BSTArray<BSTTuple<T*, BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> >, Allocator> PointerTupleArray;   // 0x00
};

// src: PC_PDB_2019 0x140f41a10
template <>
bool BSTPathingSmartPointerMap<IMovementPlayIdleResult, IMovementPlayIdleResultDummyFactory, BSScrapArrayAllocator>::Read(BSPathingStreamRead& arStream, BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount>& aspRetObject)
{
    unsigned int uiptrAsInt;
    arStream.ReadUInt32(uiptrAsInt);
    IMovementPlayIdleResult* pptr = reinterpret_cast<IMovementPlayIdleResult*>(uiptrAsInt);
    BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount> spObject;
    // Q14: one exit through bResult; two returns give a different register choice in the inlined GetAt
    bool bResult = true;
    if (pptr && !GetAt(pptr, spObject))
    {
        bResult = IMovementPlayIdleResultDummyFactory::Read(arStream, aspRetObject);
        SetAt(pptr, aspRetObject);
    }
    else
    {
        aspRetObject = spObject;
    }
    return bResult;
}
}   // namespace f4m_140f41a10

// @f4 0x140f41e20
namespace f4m_140f41e20 {
// src: PC_PDB_2019 (BSIntrusiveRefCounted: the count sits behind the vtable of a polymorphic derived class)
class BSIntrusiveRefCounted
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    long DecRefCount() { return _InterlockedDecrement(&uiRefCount); }

    volatile long uiRefCount;
};

// src: PC_PDB_2019 (BSPathingRequest : BSIntrusiveRefCounted, polymorphic; only the count and the destructor are used here)
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount<T>: static Acquire/Release)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->IncRefCount();
    }
    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRefCount() == 0)
            delete apPtr;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>: one pointer)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager<T>::Release(pPtr);
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)   // kept copy 0x140f40ca0
    {
        // Q14: compared right-hand side first, as the kept copy loads and tests it before the old pointer
        if (arRHS.pPtr != pPtr)
        {
            T* pOld = pPtr;
            T* pNew = arRHS.pPtr;
            if (pNew)
                RefManager<T>::Acquire(pNew);
            pPtr = pNew;
            if (pOld)
                RefManager<T>::Release(pOld);
        }
        return *this;
    }

    T* pPtr;
};

// src: PC_PDB_2019 (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

// src: PC_PDB_2019 (BSPathingStreamWrite: the pathing save-game writer; its own vtable holds pure calls, every member is overridden)
class BSPathingStreamWrite
{
public:
    virtual ~BSPathingStreamWrite();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void WriteUInt32(unsigned int auiValue);   // src: reasoned name (writes the 4-byte identifier of the object)
};

template <class T, unsigned int N>
class BSTSmartPointerPathingFactoryManager;

template <class T, template <class> class RefManager, unsigned int N>
class BSTPathingFactoryManager
{
public:
    static bool Write(BSPathingStreamWrite& arStream, const BSTSmartPointer<T, RefManager>& aspObject);   // 0x140f41d60
};

template <class T, class Factory, class Allocator>
class BSTPathingSmartPointerMap
{
public:
    bool Write(BSPathingStreamWrite& arStream, const BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>& aspObject);

private:
    bool GetAt(T* const& akKey, BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>& aspObject) const
    {
        unsigned int uiFound = 0xffffffff;
        // Q14: the element count read once into a local (declared after uiFound); reading the member in the loop condition
        // swaps the counter and the offset registers of the search loop
        unsigned int uiSize = PointerTupleArray.size;
        for (unsigned int i = 0; i < uiSize && uiFound == 0xffffffff; ++i)
        {
            if (akKey == PointerTupleArray[i].first)
                uiFound = i;
        }
        bool bFound = uiFound != 0xffffffff;
        if (bFound)
            aspObject = PointerTupleArray[uiFound].second;
        return bFound;
    }
    void SetAt(T* const& akKey, const BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>& aspObject);   // 0x140f41b40

    BSTArray<BSTTuple<T*, BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> >, Allocator> PointerTupleArray;   // 0x00
};

// src: PC_PDB_2019 0x140f41e20
template <>
bool BSTPathingSmartPointerMap<BSPathingRequest, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>, BSScrapArrayAllocator>::Write(BSPathingStreamWrite& arStream, const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspObject)
{
    // Q14: the object pointer is used from a register copy; only the second copy (the local the debug information
    // lists, its address goes to SetAt) lives in a stack slot
    BSPathingRequest* pObject = aspObject.pPtr;
    BSPathingRequest* pptr = pObject;
    arStream.WriteUInt32(static_cast<unsigned int>(reinterpret_cast<unsigned __int64>(pObject)));
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spObject;
    bool bResult = true;
    if (pObject && !GetAt(pObject, spObject))
    {
        bResult = BSTPathingFactoryManager<BSPathingRequest, BSTSmartPointerIntrusiveRefCount, 64>::Write(arStream, aspObject);
        SetAt(pptr, aspObject);
    }
    return bResult;
}
}   // namespace f4m_140f41e20

// @f4 0x140f41f00
namespace f4m_140f41f00 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

extern char DAT_1438cc980;        // MemoryManager cbuffer (the singleton's storage)
extern uint32_t DAT_1438cce00;    // MemoryManager uiInitFence (2 = ready)

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)&DAT_1438cc980;
    }
    void Deallocate(void* apMemory, bool abAligned);
protected:
    static void UpdateInitState(char* buffer, uint32_t* initFence);
};

class BSPathingSolution
{
public:
    ~BSPathingSolution();
    void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

    volatile long uiRefCount;       // 0x00 (BSIntrusiveRefCounted)
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& rhs) : pPtr(rhs.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && AtomicDecrement(&p->uiRefCount) == 0)
            delete p;
    }
    BSTSmartPointer() : pPtr(0) {}
    const BSTSmartPointer& operator=(const BSTSmartPointer& rhs)
    {
        T* pNew = rhs.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld)
        {
            if (pNew)
                _InterlockedIncrement(&pNew->uiRefCount);
            pPtr = pNew;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    T* get() const { return pPtr; }

    T* pPtr;
};

template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
};

class ScrapHeap;

class BSScrapArrayAllocator
{
public:
    ScrapHeap* pHeap;               // 0x00
    void* pData;                    // 0x08
    uint32_t uiCapacity;            // 0x10
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class A, class B>
    uint32_t Add(A a, B b);

    T& operator[](uint32_t i) { return ((T*)this->pData)[i]; }
    const T& operator[](uint32_t i) const { return ((const T*)this->pData)[i]; }
    uint32_t GetSize() const { return this->size; }
};

class BSPathingStreamWrite
{
public:
    virtual ~BSPathingStreamWrite();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void WriteUInt32(uint32_t auiValue);    // slot 0x20 (name guessed)
};

template <class T, class RefCount, int N>
class BSTPathingFactoryManager
{
public:
    static bool Write(BSPathingStreamWrite& arStream, const BSTSmartPointer<T, RefCount>& aspObject);
};

template <class T, int N>
class BSTSmartPointerPathingFactoryManager : public BSTPathingFactoryManager<T, BSTSmartPointerIntrusiveRefCount, N>
{
};

template <class T, class Factory, class Allocator>
class BSTPathingSmartPointerMap
{
public:
    typedef BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> SmartPointer;

    bool Find(T* const& arpObject, uint32_t& auiIndex)
    {
        uint32_t uiFound = 0xFFFFFFFF;
        for (uint32_t i = 0; i < PointerTupleArray.GetSize(); ++i)
        {
            if (uiFound != 0xFFFFFFFF)
                break;
            if (arpObject == PointerTupleArray[i].first)
                uiFound = i;
        }
        auiIndex = uiFound;
        bool bResult = uiFound != 0xFFFFFFFF;
        return bResult;
    }

    bool GetAt(T* const& arpPtr1, SmartPointer& aspPtr2) const
    {
        uint32_t uiFound = 0xFFFFFFFF;
        for (uint32_t i = 0; i < PointerTupleArray.GetSize(); ++i)
        {
            if (uiFound != 0xFFFFFFFF)
                break;
            if (arpPtr1 == PointerTupleArray[i].first)
                uiFound = i;
        }
        bool bResult = uiFound != 0xFFFFFFFF;
        if (bResult)
            aspPtr2 = PointerTupleArray[uiFound].second;
        return bResult;
    }

    // src: PC_PDB_2019 0x140f41f00
    bool Write(BSPathingStreamWrite& arStream, const SmartPointer& aspObject);

    BSTArray<BSTTuple<T*, SmartPointer>, Allocator> PointerTupleArray;
};

// src: PC_PDB_2019 0x140f41f00
template <>
bool BSTPathingSmartPointerMap<BSPathingSolution, BSTSmartPointerPathingFactoryManager<BSPathingSolution, 64>, BSScrapArrayAllocator>::Write(BSPathingStreamWrite& arStream, const SmartPointer& aspObject)
{
    BSPathingSolution* pObject = aspObject.get();
    arStream.WriteUInt32((uint32_t)(uintptr_t)pObject);
    bool bResult = true;
    if (pObject)
    {
        SmartPointer spExisting;
        if (!GetAt(pObject, spExisting))
        {
            bResult = BSTSmartPointerPathingFactoryManager<BSPathingSolution, 64>::Write(arStream, aspObject);
            uint32_t uiIndex;
            if (Find(pObject, uiIndex))
                PointerTupleArray[uiIndex].second = aspObject;
            else
                PointerTupleArray.Add(pObject, aspObject);
        }
    }
    return bResult;
}
}   // namespace f4m_140f41f00
