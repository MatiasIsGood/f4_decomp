// src/f4staging/f4blk_1420a0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420ae460
namespace f4m_1420ae460 {
namespace Scaleform {
class MemoryHeap {
public:
    virtual void VUnk000(); virtual void VUnk001(); virtual void VUnk002(); virtual void VUnk003(); virtual void VUnk004();
    virtual void VUnk005(); virtual void VUnk006(); virtual void VUnk007(); virtual void VUnk008(); virtual void VUnk009();
    virtual void* Alloc(size_t size, const void* info);   // 50
};
template <int Stat>
class NewOverrideBase {
public:
    static void* operator new(size_t sz, MemoryHeap* pheap) { return pheap->Alloc(sz, 0); }
    static void operator delete(void*, MemoryHeap*) {}
};
template <class C>
class AutoPtr {
public:
    AutoPtr& operator=(C* p);
    C* GetPtr() const { return pObject; }
    C& operator*() const { return *pObject; }
    C* pObject;
};
namespace GFx { namespace AS3 {
class Traits;
class VM {
public:
    MemoryHeap* GetMemoryHeap() const { return MHeap; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    MemoryHeap* MHeap;   // 30
};
template <class T>
class SPtr {
public:
    T* GetPtr() const { return pObject; }
    T* operator->() const { return pObject; }
    T* pObject;
};
class VTable : public NewOverrideBase<331> {
public:
    VTable(Traits& tr) : pTraits(&tr), Data(0), Size(0), Capacity(0) {}
    VTable(Traits& tr, const VTable& parent);
    Traits* pTraits;   // 00
    void* Data;        // 08  VTMethods
    uint64_t Size;     // 10
    uint64_t Capacity; // 18
};
class Traits {
public:
    VTable& GetVT() const;
    VM& GetVM() const { return *pVM; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    VM* pVM;                                // 80
    void* pConstructor;                     // 88
    SPtr<const Traits> pParent;             // 90
    mutable AutoPtr<VTable> pVTable;        // 98
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
};
}}}

using namespace Scaleform;
using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1420ae460
VTable& Traits::GetVT() const {
    if (pVTable.GetPtr() == 0) {
        if (pParent.GetPtr())
            pVTable = new (GetVM().GetMemoryHeap()) VTable(const_cast<Traits&>(*this), pParent->GetVT());
        else
            pVTable = new (GetVM().GetMemoryHeap()) VTable(const_cast<Traits&>(*this));
    }
    return *pVTable;
}
}   // namespace f4m_1420ae460

// @f4 0x1420ae9b0
namespace f4m_1420ae9b0 {
class Allocator_1420ae9b0
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void Free(void* block);     // 0x60
};
extern Allocator_1420ae9b0* DAT_146577eb0;
static inline Allocator_1420ae9b0& GetHeap() { return *DAT_146577eb0; }

namespace Scaleform { namespace GFx {

class Value
{
public:
    void* pObjectInterface;
    uint32_t Type;
    uint64_t mValue;
    uint64_t DataAux;
    Value() : pObjectInterface(0), Type(0), mValue(0) {}
protected:
    void ReleaseManagedValue();
public:
    bool IsManaged() const { return (Type >> 6) & 1; }
    void CleanUp() { if (IsManaged()) ReleaseManagedValue(); Type = 0; }
};

namespace AS3 {

struct RefCountedImpl { int RefCount; };

class Value
{
public:
    uint32_t Flags;
    RefCountedImpl* pShared;
    void* pSecond;
    void* pThird;
    Value() : Flags(0), pShared(0) {}
    bool IsOwned() const { return (Flags >> 9) & 1; }
    inline ~Value() throw();
};
}}}

void FUN_1420c6890(Scaleform::GFx::AS3::Value* v);

namespace Scaleform { namespace GFx { namespace AS3 {

inline Value::~Value() throw()
{
    if ((int)(Flags & 0x1f) > 9)
    {
        if (IsOwned())
        {
            RefCountedImpl* shared = pShared;
            if (--shared->RefCount == 0)
                GetHeap().Free(shared);
        }
        else
            f4m_1420ae9b0::FUN_1420c6890(this);
    }
}

class MovieRoot
{
public:
    virtual bool GetVariable(GFx::Value* pval, const char* ppathToVar) const;
    void ASValue2GFxValue(const Value& value, GFx::Value* pdest) const;
protected:
    bool GetASVariableAtPath(Value* pval, const char* ppathToVar) const;
};

// src: PC_PDB_2019 0x1420ae9b0
bool MovieRoot::GetVariable(GFx::Value* pval, const char* ppathToVar) const
{
    Value resolvedVal;
    pval->CleanUp();
    bool ok = GetASVariableAtPath(&resolvedVal, ppathToVar);
    if (ok)
    {
        ASValue2GFxValue(resolvedVal, pval);
        return true;
    }
    return false;
}

}}}
}   // namespace f4m_1420ae9b0
