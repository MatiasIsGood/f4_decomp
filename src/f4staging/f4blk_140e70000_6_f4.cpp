// src/f4staging/f4blk_140e70000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140e76980
namespace f4m_140e76980 {
// src: PDB 1.10.155

class BSLightingShaderProperty;

// Intrusive reference-counted base: the count sits just past the vtable pointer,
// and the virtual DeleteThis is the vtable slot at +0x08.
class NiRefObject
{
public:
    virtual ~NiRefObject() {}
    virtual void DeleteThis() {}
    void IncRefCount() { _InterlockedIncrement(&referenceCount); }
    void IncRefCountFast() { ++referenceCount; }
    void DecRefCount()
    {
        long r = _InterlockedDecrement(&referenceCount);
        if (r == 0) {
            DeleteThis();
        }
    }

protected:
    long referenceCount;   // +0x08
};

class BSLightingShaderProperty : public NiRefObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() : pointer(0) {}
    NiPointer(T* a_pointer)
    {
        if (a_pointer) {
            a_pointer->IncRefCount();
        }
        pointer = a_pointer;
    }
    NiPointer(const NiPointer& a_rhs) : pointer(a_rhs.pointer)
    {
        if (pointer) {
            pointer->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (pointer) {
            pointer->DecRefCount();
        }
    }
    operator T*() const { return Get(); }
    T* Get() const { return pointer; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

// Stand-in for the AI process's shader data; the lighting property lives at +0x218.
class BSShaderData
{
public:
    NiPointer<BSLightingShaderProperty> GetLightingShaderProperty() const
    {
        return lightingShaderProperty;
    }

    char unk000[0x218];
    BSLightingShaderProperty* lightingShaderProperty;   // +0x218
};

class AIProcess
{
public:
    char unk000[0x08u];
    BSShaderData* __restrict shaderData;   // +0x08

    BSLightingShaderProperty* GetLightingShaderProperty();
};

BSLightingShaderProperty* AIProcess::GetLightingShaderProperty()
{
    BSShaderData* sd = this->shaderData;
    return sd ? NiPointer<BSLightingShaderProperty>(sd->lightingShaderProperty) : NiPointer<BSLightingShaderProperty>();
}
}   // namespace f4m_140e76980
