// src/f4staging/f4blk_141c50000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <float.h>

// @f4 0x141c5c390
namespace f4m_141c5c390 {
// The base of Gamebryo's reference-counted objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class BSTriShape : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer(T* p = 0) : object(p)
    {
        if (object) {
            object->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }
    bool operator!=(const NiPointer& other) const { return object != other.object; }

    NiPointer& operator=(const NiPointer& other)
    {
        T* old = object;
        T* newObject = other.object;
        if (old != newObject) {
            if (newObject) {
                newObject->IncRefCount();
            }
            object = newObject;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }
    NiPointer& operator=(T* other)
    {
        T* old = object;
        if (old != other) {
            if (other) {
                other->IncRefCount();
            }
            object = other;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* object;
};

// Gamebryo's array allocator that uses new and delete.  src: PC_PDB_2019 (class name)
template <class T>
class NiTNewInterface {
public:
    static T* Allocate(unsigned int count);
    static void Deallocate(T* block);
};

// Gamebryo's growable array.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4 NiTArray)
template <class T, class Allocator>
class NiTArray {
public:
    virtual ~NiTArray();

    void SetSize(unsigned int maxSize);

    T* base;               // +08
    uint16_t maxSize;      // +10
    uint16_t size;         // +12 (one past the last used slot)
    uint16_t emptyCount;   // +14 (used slots)
    uint16_t growBy;       // +16
};

// Changes the capacity: items past the new size are released, the rest are moved to a new block.
// src: PC_PDB_2019 0x141c5c390
template <>
void NiTArray<NiPointer<BSTriShape>, NiTNewInterface<NiPointer<BSTriShape> > >::SetSize(unsigned int newSize)
{
    uint16_t newMax = static_cast<uint16_t>(newSize);
    if (newMax == maxSize) {
        return;
    }
    if (newMax < size) {
        for (uint16_t i = newMax; i < size; i++) {
            if (base[i] != NiPointer<BSTriShape>(0)) {
                base[i] = NiPointer<BSTriShape>(0);
                emptyCount--;
            }
        }
        size = newMax;
    }
    NiPointer<BSTriShape>* saved = base;
    maxSize = newMax;
    if (newMax) {
        base = NiTNewInterface<NiPointer<BSTriShape> >::Allocate(maxSize);
        for (uint16_t i = 0; i < size; i++) {
            base[i] = saved[i];
        }
        for (uint16_t i = size; i < maxSize; i++) {
            base[i] = NiPointer<BSTriShape>(0);
        }
    } else {
        base = 0;
    }
    NiTNewInterface<NiPointer<BSTriShape> >::Deallocate(saved);
}
}   // namespace f4m_141c5c390

// @f4 0x141c5c4e0
namespace f4m_141c5c4e0 {
// The base of Gamebryo's reference-counted objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class NiGeometry : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer(T* p = 0) : object(p)
    {
        if (object) {
            object->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }
    bool operator!=(const NiPointer& other) const { return object != other.object; }

    NiPointer& operator=(const NiPointer& other)
    {
        T* old = object;
        T* newObject = other.object;
        if (old != newObject) {
            if (newObject) {
                newObject->IncRefCount();
            }
            object = newObject;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }
    NiPointer& operator=(T* other)
    {
        T* old = object;
        if (old != other) {
            if (other) {
                other->IncRefCount();
            }
            object = other;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* object;
};

// Gamebryo's array allocator that uses new and delete.  src: PC_PDB_2019 (class name)
template <class T>
class NiTNewInterface {
public:
    static T* Allocate(unsigned int count);
    static void Deallocate(T* block);
};

// Gamebryo's growable array.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4 NiTArray)
template <class T, class Allocator>
class NiTArray {
public:
    virtual ~NiTArray();

    void SetSize(unsigned int maxSize);

    T* base;               // +08
    uint16_t maxSize;      // +10
    uint16_t size;         // +12 (one past the last used slot)
    uint16_t emptyCount;   // +14 (used slots)
    uint16_t growBy;       // +16
};

// Changes the capacity: items past the new size are released, the rest are moved to a new block.
// src: PC_PDB_2019 0x141c5c4e0
template <>
void NiTArray<NiPointer<NiGeometry>, NiTNewInterface<NiPointer<NiGeometry> > >::SetSize(unsigned int newSize)
{
    uint16_t newMax = static_cast<uint16_t>(newSize);
    if (newMax == maxSize) {
        return;
    }
    if (newMax < size) {
        for (uint16_t i = newMax; i < size; i++) {
            if (base[i] != NiPointer<NiGeometry>(0)) {
                base[i] = NiPointer<NiGeometry>(0);
                emptyCount--;
            }
        }
        size = newMax;
    }
    NiPointer<NiGeometry>* saved = base;
    maxSize = newMax;
    if (newMax) {
        base = NiTNewInterface<NiPointer<NiGeometry> >::Allocate(maxSize);
        for (uint16_t i = 0; i < size; i++) {
            base[i] = saved[i];
        }
        for (uint16_t i = size; i < maxSize; i++) {
            base[i] = NiPointer<NiGeometry>(0);
        }
    } else {
        base = 0;
    }
    NiTNewInterface<NiPointer<NiGeometry> >::Deallocate(saved);
}
}   // namespace f4m_141c5c4e0

// @f4 0x141c5c6a0
namespace f4m_141c5c6a0 {
extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;
class MemoryManager {
public:
    void* Allocate(size_t bytes, unsigned int alignment, bool alignmentRequired);

    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
protected:
    static void UpdateInitState(char*, unsigned int*);
};


extern __declspec(thread) unsigned int DAT_146a8c9c0;
class NiCloningProcess;
class MemoryContext {
public:
    explicit MemoryContext(unsigned int current) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = current; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
private:
    unsigned int previous;
};

class NiObject {
public:
    virtual ~NiObject();
    unsigned int refCount;
};
class NiPSysModifier : public NiObject {
public:
    void CopyMembers(NiPSysModifier* clone, NiCloningProcess& process);
    unsigned char modifierState[32];
};
class NiAVObject;
class BSPSysInheritVelocityModifier : public NiPSysModifier {
public:
    BSPSysInheritVelocityModifier();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    static void* operator new(size_t n) { return MemoryManager::GetSingleton()->Allocate(n,0,false); }
    NiAVObject* pEmitter;
    NiPoint3 PreviousPosition;
    NiPoint3 CurrentVelocity;
    float fPreviousUpdateTime;
    float fChanceToInherit;
    float fVelocityMultiplier;
    float fVelocityVariation;
};
static_assert(sizeof(BSPSysInheritVelocityModifier)==96,"modifier layout");
// src: PC_PDB_2019 0x141c5c6a0
NiObject* BSPSysInheritVelocityModifier::CreateClone(NiCloningProcess& kCloning)
{
    MemoryContext context(0x3e);
    BSPSysInheritVelocityModifier* clone = new BSPSysInheritVelocityModifier;
    CopyMembers(clone, kCloning);
    clone->fChanceToInherit = fChanceToInherit;
    clone->fVelocityMultiplier = fVelocityMultiplier;
    clone->fVelocityVariation = fVelocityVariation;
    return clone;
}
}   // namespace f4m_141c5c6a0

// @f4 0x141c5ca10
namespace f4m_141c5ca10 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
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

// The base of Gamebryo's streamable objects.  src: RTTI
class NiObject {
};

// src: RTTI
class BSPSysInheritVelocityModifier : public NiObject {
public:
    // BSPSysInheritVelocityModifier::BSPSysInheritVelocityModifier  // src: modding community (Buffout 4 PDB)
    BSPSysInheritVelocityModifier* FUN_141c5caa0();

    static NiObject* CreateObject();
};

// Makes an empty object for the stream loader.  src: modding community (Buffout 4 PDB)
NiObject* BSPSysInheritVelocityModifier::CreateObject()
{
    MemoryContextScope context(62);
    void* memory = GetMemoryManager().FUN_141b0efd0(0x60, 0, false);  // sizeof(BSPSysInheritVelocityModifier)
    if (memory) {
        return static_cast<BSPSysInheritVelocityModifier*>(memory)->FUN_141c5caa0();
    }
    return 0;
}
}   // namespace f4m_141c5ca10

// @f4 0x141c5cf60
namespace f4m_141c5cf60 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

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
    kParticle = 0x3e
};

extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context)
        : previousContext(DAT_146a8c9c0)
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
class NiInterpolator;

class NiPSysModifierCtlr : public NiObject
{
protected:
    __declspec(nothrow) NiPSysModifierCtlr();

    unsigned char m_padding00_60[0x60 - 0x10];
};

class NiPSysEmitterCtlr : public NiPSysModifierCtlr
{
public:
    __declspec(nothrow) NiPSysEmitterCtlr()
        : NiPSysModifierCtlr()
        , m_spEmitterActiveInterpolator(nullptr)
        , m_pkLastBirthRateInterpolator(nullptr)
        , m_fLastScaledTime(-FLT_MAX)
        , fFracParticle(0.0f)
        , m_bLastActive(false)
    {
    }

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    void CopyMembers(NiPSysEmitterCtlr* clone, NiCloningProcess& kCloning);

    NiInterpolator* m_spEmitterActiveInterpolator;
    NiInterpolator* m_pkLastBirthRateInterpolator;
    volatile float m_fLastScaledTime;
    float fFracParticle;
    bool m_bLastActive;
};

// src: PC_PDB_2019 0x141c5cf60
NiObject* NiPSysEmitterCtlr::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kParticle);
    NiPSysEmitterCtlr* clone = new NiPSysEmitterCtlr;
    CopyMembers(clone, kCloning);
    return clone;
}
}   // namespace f4m_141c5cf60
