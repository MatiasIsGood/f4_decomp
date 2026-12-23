// src/f4staging/f4blk_141c40000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x141c44840
namespace f4m_141c44840 {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: PC_PDB_2019 0x141b0efd0
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// The base of Gamebryo's streamable objects: a vtable and a reference count.  src: RTTI
class NiObject {
public:
    virtual ~NiObject();
protected:
    // NiObject::NiObject  // src: PC_PDB_2019 0x141b94ee0
    NiObject();
    uint32_t refCount;
};

// src: RTTI
class NiRotData : public NiObject {
public:
    NiRotData() : field010(0), field018(0), field020(0), field024(0) {}
    static NiObject* CreateObject();

    uint32_t field010;  // src: reasoned (+0x10)
    uint32_t unk014;  // src: reasoned (not set by the constructor)
    void* field018;  // src: reasoned (+0x18)
    uint32_t field020;  // src: reasoned (+0x20)
    uint8_t field024;  // src: reasoned (+0x24)
    uint8_t unk025;  // src: reasoned (not set by the constructor)
    uint8_t unk026;  // src: reasoned (not set by the constructor)
    uint8_t unk027;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141c44840
NiObject* NiRotData::CreateObject()
{
    MemoryContextScope context(0x74);
    void* memory = GetMemoryManager().FUN_141b0efd0(sizeof(NiRotData), 0, false);
    if (memory) {
        return new (memory) NiRotData;
    }
    return 0;
}
}   // namespace f4m_141c44840

// @f4 0x141c44fb0
namespace f4m_141c44fb0 {
void FUN_141b3d920(void* pvMemory);

extern volatile long DAT_145c08e70;

class NiRefObject
{
public:
    virtual ~NiRefObject() { _InterlockedDecrement(&DAT_145c08e70); }
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    void DecRefCount()
    {
        long lCount = _InterlockedDecrement(&m_uiRefCount);
        CheckDelete(lCount);
    }

    void CheckDelete(const long& lCount)
    {
        if (lCount == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;
};

class NiObject : public NiRefObject
{
public:
    virtual ~NiObject() {}
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* pObject = 0) : m_pObject(pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    static void IncRef(T*& rpObject)
    {
        if (rpObject)
            rpObject->IncRefCount();
    }

    NiPointer(const NiPointer& kPtr)
    {
        T* pObject = kPtr.m_pObject;
        IncRef(pObject);
        m_pObject = pObject;
    }

    static void DecRef(T*& rpObject)
    {
        if (rpObject)
            rpObject->DecRefCount();
    }

    ~NiPointer()
    {
        T* pObject = m_pObject;
        DecRef(pObject);
    }

    operator T*() const { return m_pObject; }

    NiPointer& operator=(const NiPointer& kPtr)
    {
        if (m_pObject != kPtr.m_pObject)
        {
            T* pOld = m_pObject;
            m_pObject = kPtr.m_pObject;
            if (m_pObject)
                m_pObject->IncRefCount();
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

template <class T>
class NiTMallocInterface
{
public:
    static void Deallocate(T* pArray) { FUN_141b3d920(pArray); }
};

template <class T>
class NiTNewInterface
{
public:
    static void Deallocate(T* pArray);
};

template <class T, class TAlloc>
class NiTArray
{
public:
    virtual ~NiTArray() { TAlloc::Deallocate(m_pBase); }

    unsigned short GetSize() const { return m_usSize; }

    __forceinline T RemoveAt(unsigned int uiIndex)
    {
        if (uiIndex >= m_usSize)
            return T(0);

        T element = m_pBase[uiIndex];
        m_pBase[uiIndex] = T(0);

        if (element != T(0))
            m_usESize--;

        if (uiIndex == (unsigned short)(m_usSize - 1))
            m_usSize--;

        return element;
    }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> >
{
};

template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
};

class NiTransformController : public NiObject
{
};

class NiTextKeyExtraData : public NiObject
{
};

class NiSequence : public NiObject
{
public:
    virtual ~NiSequence();

    char* m_pcName;
    NiTPrimitiveArray<char*> m_kObjectName;
    NiTObjectArray<NiPointer<NiTransformController> > m_kCtrl;
    NiPointer<NiTextKeyExtraData> m_spTextKeys;
    unsigned int m_uiTextKeyReference;
};

// src: PC_PDB_2019 0x141c44fb0
NiSequence::~NiSequence()
{
    FUN_141b3d920(m_pcName);

    for (unsigned int ui = 0; ui < m_kCtrl.GetSize(); ui++)
    {
        m_kCtrl.RemoveAt(ui);
        char* pcName = m_kObjectName.RemoveAt(ui);
        FUN_141b3d920(pcName);
    }
}
}   // namespace f4m_141c44fb0
