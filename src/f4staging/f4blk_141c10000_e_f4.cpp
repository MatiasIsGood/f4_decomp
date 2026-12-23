// src/f4staging/f4blk_141c10000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x141c1e750
namespace f4m_141c1e750 {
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
class NiColorData : public NiObject {
public:
    NiColorData() : field010(0), field018(0), field020(0), field024(0) {}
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

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141c1e750
NiObject* NiColorData::CreateObject()
{
    MemoryContextScope context(0x74);
    void* memory = GetMemoryManager().FUN_141b0efd0(sizeof(NiColorData), 0, false);
    if (memory) {
        return new (memory) NiColorData;
    }
    return 0;
}
}   // namespace f4m_141c1e750

// @f4 0x141c1e810
namespace f4m_141c1e810 {
extern volatile long DAT_145c08e70; // NiRefObject's count of live objects
// NiColorData's key delete functions, indexed by key type
typedef void (*NiKeyDeleteFunction)(void* keys) throw();
extern NiKeyDeleteFunction DAT_145c0b3f0[];

// src: RTTI (NiRefObject)
class NiRefObject {
public:
    // Counts the object out.
    virtual ~NiRefObject() { _InterlockedDecrement(&DAT_145c08e70); }

    uint32_t m_uiRefCount;
};

// src: RTTI (NiColorData): animation keys of one key type
class NiColorData : public NiRefObject {
public:
    virtual ~NiColorData();

    uint32_t m_uiNumKeys;
    void* m_pKeys;
    int32_t m_eType;
};

// src: RTTI (NiColorData vtable, then NiRefObject's)
NiColorData::~NiColorData()
{
    if (m_pKeys)
        DAT_145c0b3f0[m_eType](m_pKeys);
}
}   // namespace f4m_141c1e810

// @f4 0x141c1ebe0
namespace f4m_141c1ebe0 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern "C" long _InterlockedIncrement(volatile long* addend);
extern "C" long _InterlockedDecrement(volatile long* addend);

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kAnimationController = 0x74
};

extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext()
    {
        DAT_146a8c9c0 = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    bool DecRefCount()
    {
        long count = _InterlockedDecrement(&m_uiRefCount);
        return count != 0;
    }

private:
    volatile long m_uiRefCount;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory);
};

class NiCloningProcess;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_ptr(nullptr) {}

    NiPointer& operator=(const NiPointer& other)
    {
        T* old = m_ptr;
        T* fresh = other.m_ptr;
        if (old != fresh)
        {
            if (fresh)
                fresh->IncRefCount();
            m_ptr = fresh;
            if (old && !old->DecRefCount())
                old->DeleteThis();
        }
        return *this;
    }

private:
    T* m_ptr;
};

class NiKeyBasedInterpolator : public NiObject
{
protected:
    __declspec(nothrow) NiKeyBasedInterpolator();

private:
    unsigned char m_padding[24 - 16];
};

struct NiColorA
{
    float r, g, b, a;
};

extern const NiColorA DAT_14384aa70;

class NiColorData : public NiObject
{
};

// The clone call passes three arguments to this entry point.
extern "C" void FUN_141c2c970(NiKeyBasedInterpolator* source, NiKeyBasedInterpolator* clone,
    NiCloningProcess& kCloning);

class NiColorInterpolator : public NiKeyBasedInterpolator
{
public:
    __forceinline __declspec(nothrow) NiColorInterpolator()
        : m_kColorValue(DAT_14384aa70), m_spColorData(), m_uiLastIdx(0)
    {
    }

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

private:
    NiColorA m_kColorValue;
    NiPointer<NiColorData> m_spColorData;
    unsigned int m_uiLastIdx;
};

static_assert(sizeof(NiColorInterpolator) == 56, "layout");

// src: PC_PDB_2019 0x141c1ebe0
NiObject* NiColorInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kAnimationController);
    NiColorInterpolator* clone = new NiColorInterpolator;
    FUN_141c2c970(this, clone, kCloning);
    clone->m_kColorValue = m_kColorValue;
    clone->m_spColorData = m_spColorData;
    clone->m_uiLastIdx = m_uiLastIdx;
    return clone;
}
}   // namespace f4m_141c1ebe0
