// src/f4staging/f4blk_142190000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14219ffc0
namespace f4m_14219ffc0 {
typedef unsigned __int64 UPInt_14219ffc0;

namespace Scaleform {

// src: PC_PDB_2019
template <typename C>
class Pickable
{
public:
    C* GetPtr() const { return pV; }

private:
    C* pV;
};

namespace GFx {
namespace AS3 {

// src: PC_PDB_2019
template <int Stat>
class RefCountBaseGC
{
public:
    enum { Mask_RefCount = 0x3fffff };

    // src: PC_PDB_2019 0x1420c5aa0
    void Release() const
    {
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    // src: PC_PDB_2019 0x1420c6790
    void ReleaseInternal() const;

    char Pad00[0x20];
    mutable unsigned RefCount;
};

class Object_14219ffc0 : public RefCountBaseGC<328>
{
    char Pad24[0x1c];
};

// src: PC_PDB_2019 0x1420716a0
template <typename T>
class SPtr
{
public:
    // src: PC_PDB_2019 0x1420716a0
    SPtr& operator=(Pickable<T> other)
    {
        if (other.GetPtr() != pObject)
        {
            Release();
            pObject = other.GetPtr();
        }
        return *this;
    }

private:
    void Release()
    {
        if (pObject)
        {
            if ((UPInt_14219ffc0)pObject & 1)
                pObject = (T*)((UPInt_14219ffc0)pObject - 1);
            else
                pObject->Release();
        }
    }

    T* pObject;
};

class Class_14219ffc0 : public Object_14219ffc0
{
protected:
    void SetPrototype(Pickable<Object_14219ffc0> p);

    SPtr<Class_14219ffc0> ParentClass;
    SPtr<Object_14219ffc0> pPrototype;
};

// src: PC_PDB_2019 0x14219ffc0
void Class_14219ffc0::SetPrototype(Pickable<Object_14219ffc0> p)
{
    pPrototype = p;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14219ffc0
