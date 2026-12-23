// src/f4staging/f4blk_141c40000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141c428b0
namespace f4m_141c428b0 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern float DAT_14384aa60;
extern float DAT_14384aa64;
extern float DAT_14384aa68;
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
    NiPointer() {}
    NiPointer(T* ptr) : m_ptr(ptr) {}

    void AssignFrom(const NiPointer& other)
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

struct NiPoint3
{
    NiPoint3() {}
    NiPoint3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}

    float x, y, z;
};

class NiPosData : public NiObject
{
};

// The clone call passes three arguments to this entry point.
extern "C" void FUN_141c2c970(NiKeyBasedInterpolator* source, NiKeyBasedInterpolator* clone,
    NiCloningProcess& kCloning);

class NiPoint3Interpolator : public NiKeyBasedInterpolator
{
public:
    __forceinline __declspec(nothrow) NiPoint3Interpolator() : NiKeyBasedInterpolator()
    {
        m_kPoint3Value.x = DAT_14384aa60;
        m_kPoint3Value.y = DAT_14384aa64;
        m_kPoint3Value.z = DAT_14384aa68;
        m_spPoint3Data = nullptr;
        (&m_uiLastIdx)[0] = 0;
    }

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

private:
    NiPoint3 m_kPoint3Value;
    NiPointer<NiPosData> m_spPoint3Data;
    unsigned int m_uiLastIdx;
};

static_assert(sizeof(NiPoint3Interpolator) == 56, "layout");

// src: PC_PDB_2019 0x141c428b0
NiObject* NiPoint3Interpolator::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kAnimationController);
    NiPoint3Interpolator* clone = new NiPoint3Interpolator;
    FUN_141c2c970(this, clone, kCloning);
    clone->m_kPoint3Value = m_kPoint3Value;
    clone->m_spPoint3Data.AssignFrom(m_spPoint3Data);
    clone->m_uiLastIdx = m_uiLastIdx;
    return clone;
}
}   // namespace f4m_141c428b0
