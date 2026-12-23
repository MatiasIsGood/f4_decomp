// src/f4staging/f4blk_141b90000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"
#include "BSReadWriteLock.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x141b96520
namespace f4m_141b96520 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* mgr, uint32_t* state);
extern void FUN_141b94ee0(void* obj);
extern void FUN_141b41ca0(void* str);

extern __declspec(thread) int32_t DAT_146a8c9c0;

struct AutoMemContext {
    int32_t prev;
    AutoMemContext(int32_t ctx) : prev(DAT_146a8c9c0) { DAT_146a8c9c0 = ctx; }
    ~AutoMemContext() { DAT_146a8c9c0 = prev; }
};

class BSFixedString {
public:
    const char* data;
    BSFixedString() { FUN_141b41ca0(this); }
};

class __declspec(novtable) NiObject {
public:
    NiObject() { FUN_141b94ee0(this); }
    virtual ~NiObject();
    uint32_t refCount;
};

class NiExtraData : public NiObject {
public:
    BSFixedString name;

    NiExtraData() {}

    static NiObject* CreateObject();  // src: RTTI
};

NiObject* NiExtraData::CreateObject() {
    AutoMemContext ctx(0x3c);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = DAT_1438cc980.Allocate(sizeof(NiExtraData), 0, false);
    if (mem) {
        return new (mem) NiExtraData();
    }
    return nullptr;
}
}   // namespace f4m_141b96520

// @f4 0x141b969f0
namespace f4m_141b969f0 {
// src: PC_PDB_2019 0x141b969f0

class BSFixedString
{
public:
    const char* QString() const;

    const char* m_pcString;
};

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
};

// Keeps the read lock for as long as the guard lives.
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : m_pkLock(apLock)
    {
        m_pkLock->LockForRead();
    }

    ~BSAutoReadLock()
    {
        if (m_pkLock)
        {
            m_pkLock->UnlockRead();
        }
    }

    BSReadWriteLock* m_pkLock;
};

class NiExtraData
{
public:
    uint8_t m_auUnknown00[0x10];
    BSFixedString m_kName;  // +0x10
};

class NiExtraDataContainer
{
protected:
    int FindIndex(const BSFixedString& arKey) const;

public:
    NiExtraData** m_ppkExtraData;     // +0x00
    uint32_t m_uiCapacity;            // +0x08
    uint32_t m_uiUnknown0C;           // +0x0C
    uint32_t m_uiSize;                // +0x10
    uint32_t m_uiUnknown14;           // +0x14
    mutable BSReadWriteLock m_kLock;  // +0x18
};

int NiExtraDataContainer::FindIndex(const BSFixedString& arKey) const
{
    BSAutoReadLock kLock(&m_kLock);
    const char* key = arKey.QString();
    int index = -1;
    for (uint32_t i = 0; i < m_uiSize; ++i)
    {
        NiExtraData* data;
        {
            BSAutoReadLock kArrayLock(&m_kLock);
            data = m_ppkExtraData[i];
        }
        if (data && data->m_kName.QString() == key)
        {
            index = static_cast<int>(i);
            break;
        }
    }
    return index;
}
}   // namespace f4m_141b969f0

// @f4 0x141b96b10
namespace f4m_141b96b10 {
// src: PC_PDB_2019 0x141b96b10

class NiExtraData : public NiRefObject
{
};

void FUN_141b109b0(BSReadWriteLock* apLock);
void FUN_141b10c00(BSReadWriteLock* apLock);

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* m_pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear()
    {
        T* pData = static_cast<T*>(this->data);
        if (pData) {
            uint32_t uiCount = size;
            if (uiCount) {
                unsigned __int64 uiLeft = uiCount;
                do {
                    pData->~T();
                    ++pData;
                } while (--uiLeft);
            }
            size = 0;
        }
    }
};

typedef BSTArray<NiPointer<NiExtraData>, BSTArrayHeapAllocator> ExtraArray;

void FUN_141b96ea0(ExtraArray* apThis, ExtraArray& arOther);

class BSAutoWriteLock
{
public:
    BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { FUN_141b109b0(pLock); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            FUN_141b10c00(pLock);
    }
    BSReadWriteLock* pLock;
};

class NiExtraDataContainer
{
public:
    void MoveExtras(NiExtraDataContainer& arFrom);

    ExtraArray ExtraA;
    BSReadWriteLock Lock;
};

void NiExtraDataContainer::MoveExtras(NiExtraDataContainer& arFrom)
{
    BSAutoWriteLock kLock(&Lock);
    BSAutoWriteLock kFromLock(&arFrom.Lock);
    FUN_141b96ea0(&ExtraA, arFrom.ExtraA);
    arFrom.ExtraA.Clear();
}
}   // namespace f4m_141b96b10

// @f4 0x141b96c80
namespace f4m_141b96c80 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141b96c80Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The engine's reader/writer lock.  src: PC_PDB_2019 BSReadWriteLock, f4decomp_symbols.json
struct BSReadWriteLock {
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;
    uint32_t uiLock;
};

// Locks a BSReadWriteLock for writing through the engine's scoped guard.
template <class T>
struct Unknown141b96c80WritePolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

// A reference-counted engine object.  src: PC_PDB_2019 NiRefObject (layout)
class NiObject {
public:
    virtual ~NiObject();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }

    uint32_t m_uiRefCount;
};

// Extra data attached to a scene graph object.  src: PC_PDB_2019 NiExtraData
class NiExtraData : public NiObject {
};

// Reads and writes scene graph files.  src: f4decomp_symbols.json (NiStream::GetObjectFromLinkID)
class NiStream {
public:
    NiObject* GetObjectFromLinkID();
};

// A NiPointer<NiExtraData>.  src: PC_PDB_2019 (field type)
class Unknown141b96c80Ptr {
public:
    explicit Unknown141b96c80Ptr(NiExtraData* object) : m_pObject(object)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }

    NiExtraData* m_pObject;
};

// A BSTArray<NiPointer<NiExtraData>> on the heap allocator.
struct Unknown141b96c80Array {
    void Add(NiExtraData* pData)
    {
        Unknown141b96c80Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown141b96c80Ptr));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Unknown141b96c80Ptr* slot = static_cast<Unknown141b96c80Ptr*>(allocator.data) + index;
            if (slot) {
                new (slot) Unknown141b96c80Ptr(pData);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The extra data of a scene graph object.  src: PC_PDB_2019 NiExtraDataContainer (layout)
class NiExtraDataContainer {
protected:
    void LinkObject(NiStream& arStream, unsigned int auiNumLinks);

public:
    Unknown141b96c80Array ExtraA;
    BSReadWriteLock Lock;
};

// Resolves the links of the loaded extra data and adds each object to the list.  src: PC_PDB_2019 0x141b96c80
void NiExtraDataContainer::LinkObject(NiStream& arStream, unsigned int auiNumLinks)
{
    BSAutoLock<BSReadWriteLock, Unknown141b96c80WritePolicy> guard(Lock);
    while (auiNumLinks--) {
        NiExtraData* pData = static_cast<NiExtraData*>(arStream.GetObjectFromLinkID());
        ExtraA.Add(pData);
    }
}
}   // namespace f4m_141b96c80

// @f4 0x141b96d70
namespace f4m_141b96d70 {
// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForRead() throw();
    void UnlockRead() throw();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

    private:
        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
};

// src: Gamebryo (NiObject: slot 42 tells whether the object is saved)
class NiObject
{
public:
    virtual ~NiObject();
    virtual void Unknown008();
    virtual void Unknown010();
    virtual void Unknown018();
    virtual void Unknown020();
    virtual void Unknown028();
    virtual void Unknown030();
    virtual void Unknown038();
    virtual void Unknown040();
    virtual void Unknown048();
    virtual void Unknown050();
    virtual void Unknown058();
    virtual void Unknown060();
    virtual void Unknown068();
    virtual void Unknown070();
    virtual void Unknown078();
    virtual void Unknown080();
    virtual void Unknown088();
    virtual void Unknown090();
    virtual void Unknown098();
    virtual void Unknown0a0();
    virtual void Unknown0a8();
    virtual void Unknown0b0();
    virtual void Unknown0b8();
    virtual void Unknown0c0();
    virtual void Unknown0c8();
    virtual void Unknown0d0();
    virtual void Unknown0d8();
    virtual void Unknown0e0();
    virtual void Unknown0e8();
    virtual void Unknown0f0();
    virtual void Unknown0f8();
    virtual void Unknown100();
    virtual void Unknown108();
    virtual void Unknown110();
    virtual void Unknown118();
    virtual void Unknown120();
    virtual void Unknown128();
    virtual void Unknown130();
    virtual void Unknown138();
    virtual void Unknown140();
    virtual void Unknown148();
    virtual bool IsStreamable() const throw();   // slot 42 (+0x150)
};

// src: Gamebryo (NiExtraData)
class NiExtraData : public NiObject
{
};

// src: Gamebryo (NiBinaryStream: the absolute position at 0x8; slot 6 writes)
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual unsigned __int64 Read(void* apBuffer, unsigned __int64 auiBytes);
    virtual unsigned __int64 Write(const void* apBuffer, unsigned __int64 auiBytes) throw();   // slot 6

    // Writes the bytes and advances the position by what was written.
    unsigned __int64 BinaryWrite(const void* apBuffer, unsigned __int64 auiBytes)
    {
        const unsigned __int64 uiWritten = Write(apBuffer, auiBytes);
        uiAbsoluteCurrentPos += uiWritten;
        return uiWritten;
    }

    unsigned __int64 uiAbsoluteCurrentPos;   // 0x08
};

// src: Gamebryo (NiStream: the output stream at 0x3a0; slot 11 saves an object's link id)
class NiStream
{
public:
    virtual ~NiStream();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
    virtual void Unknown48();
    virtual void Unknown50();
    virtual void SaveLinkID(const NiObject* apObject) throw();   // slot 11 (+0x58)

    char cStreamData[0x3a0 - 0x8];
    NiBinaryStream* pOStr;   // 0x3a0
};

// src: PC_PDB_2019 (NiExtraDataContainer: the extra data at 0x0, its lock at 0x18)
class NiExtraDataContainer
{
protected:
    void SaveBinary(NiStream& arStream);

    BSTArray<NiExtraData*> kExtraData;   // 0x00
    BSReadWriteLock kLock;               // 0x18
};

// Saves the links to the extra data that is saved: their count, then each link.
// src: PC_PDB_2019 0x141b96d70
void NiExtraDataContainer::SaveBinary(NiStream& arStream)
{
    BSAutoReadLock kLocker(&kLock);
    unsigned int uiCount = 0;
    for (BSTArray<NiExtraData*>::iterator it = kExtraData.begin(), itEnd = kExtraData.end(); it != itEnd; ++it)
    {
        if ((*it)->IsStreamable())
            ++uiCount;
    }
    arStream.pOStr->BinaryWrite(&uiCount, sizeof(uiCount));
    if (uiCount)
    {
        for (BSTArray<NiExtraData*>::iterator it = kExtraData.begin(), itEnd = kExtraData.end(); it != itEnd; ++it)
        {
            if (*it && (*it)->IsStreamable())
                arStream.SaveLinkID(*it);
        }
    }
}
}   // namespace f4m_141b96d70
