// src/f4staging/f4blk_142240000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422411b0
namespace f4m_1422411b0 {
class AS3Value_1422411b0
{
public:
    AS3Value_1422411b0() throw() : flags(0), bonus(0) {}
    ~AS3Value_1422411b0() throw()
    {
        if (IsRefCounted())
            Release();
    }

    enum KindType
    {
        kNamespace = 9
    };

    KindType GetKind() const { return KindType(flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (flags >> 9) & 1; }

    void Release()
    {
        if (IsWeakRef())
            FUN_1420c6b30();
        else
            FUN_1420c6890();
    }

    void FUN_1420c6890() throw();   // ReleaseInternal
    void FUN_1420c6b30() throw();   // ReleaseWeakRef

    uint32_t flags;     // 0x00
    void* bonus;        // 0x08
    void* object;       // 0x10
    void* extra;        // 0x18
};

extern char DAT_142f08db8;   // target type info for the conversion

void FUN_1420852c0(void* vm, void* type, AS3Value_1422411b0* result, const AS3Value_1422411b0* source) throw();

struct Coerce_1422411b0
{
    Coerce_1422411b0(void* vm, void** to, const AS3Value_1422411b0& from);
};

Coerce_1422411b0::Coerce_1422411b0(void* vm, void** to, const AS3Value_1422411b0& from)
{
    AS3Value_1422411b0 r;
    FUN_1420852c0(vm, &DAT_142f08db8, &r, &from);
    *to = r.object;
}
}   // namespace f4m_1422411b0

// @f4 0x142241740
namespace f4m_142241740 {
// src: PC_PDB_2019 0x142241740

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Value;

namespace Instances
{
namespace fl_display
{

// The AS3 object the smart pointer owns. Only the reference count of its base
// is touched by the release path of this function; the words ahead of it
// belong to the bases (vtable and GC bookkeeping).
class Graphics
{
public:
    void*    pVTable;
    void*    pWeakRef;
    void*    pPrototype;
    void*    pGCState;
    unsigned RefCount;

    void FUN_1420c6790() const;
};

} // namespace fl_display
} // namespace Instances

void FUN_142081560(Value* to, Instances::fl_display::Graphics* pobject);

// Reference counted smart pointer to an AS3 object. A pointer with the lowest
// bit set refers to an immutable object and is released by clearing that bit.
template<class T>
class SPtr
{
public:
    T* pObject;

    SPtr(const SPtr& src) : pObject(src.pObject) {}

    void Release()
    {
        T* pObj = pObject;
        if (pObj)
        {
            if ((uintptr_t)pObj & 1)
                pObject = (T*)((uintptr_t)pObj - 1);
            else if (pObj->RefCount & 0x3fffffu)
            {
                pObj->RefCount = pObj->RefCount - 1;
                pObj->FUN_1420c6790();
            }
        }
    }
};

namespace Impl
{

template<class T, class U>
class ConvertUnsafe
{
public:
    ConvertUnsafe(U& to, T from)
    {
        FUN_142081560(&to, from.pObject);
        from.Release();
    }
};

} // namespace Impl

template class Impl::ConvertUnsafe<SPtr<Instances::fl_display::Graphics>, Value>;

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142241740

// @f4 0x142241890
namespace f4m_142241890 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
class RefCountBaseGC
{
    template <class T> friend class SPtr;
    void ReleaseInternal() const throw();
    char pad[0x20];
public:
    uint32_t RefCount;
};

namespace Instances {
namespace fl_geom {
class Point : public RefCountBaseGC<328>
{
};
}
}

template <class T>
class SPtr
{
public:
    SPtr(const SPtr& other) throw() : pObject(other.pObject) {}
    ~SPtr() throw()
    {
        T* object = pObject;
        if (object)
        {
            if ((uintptr_t)object & 1)
            {
                pObject = (T*)((uintptr_t)object - 1);
            }
            else if (object->RefCount & 0x3FFFFF)
            {
                object->RefCount = object->RefCount - 1;
                object->ReleaseInternal();
            }
        }
    }
    T* pObject;
};

class Value
{
public:
    void FUN_142081560(Instances::fl_geom::Point* apObj) throw();
    uint32_t Flags;
    char pad[4];
    void* Bonus;
    void* object;
    char pad2[8];
};

namespace Impl {

class ConvertUnsafe_142241890
{
public:
    ConvertUnsafe_142241890* FUN_142241890(Value& to, SPtr<Instances::fl_geom::Point> from);
};

// src: PC_PDB_2019 0x142241890
ConvertUnsafe_142241890* ConvertUnsafe_142241890::FUN_142241890(Value& to, SPtr<Instances::fl_geom::Point> from)
{
    to.FUN_142081560(from.pObject);
    return this;
}

}
}
}
}
}   // namespace f4m_142241890

// @f4 0x142241fb0
namespace f4m_142241fb0 {
struct Source_142241fb0
{
    uint32_t flags;          
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Dest_142241fb0
{
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

void FUN_14207db50(Source_142241fb0* source);
void FUN_14207dae0(Source_142241fb0* source);

Dest_142241fb0* FUN_142241fb0(Dest_142241fb0* dest, void* arg, uint32_t value, Source_142241fb0* source)
{
    dest->unk00 = arg;
    dest->unk08 = value;
    dest->unk10 = source->flags;
    dest->unk18 = source->unk08;
    dest->unk20 = source->unk10;
    dest->unk28 = source->unk18;

    uint32_t flags = source->flags;
    if ((int)(flags & 0x1f) > 9)
    {
        if ((uint8_t)((flags >> 9) & 1))
            FUN_14207db50(source);
        else
            FUN_14207dae0(source);
    }
    return dest;
}
}   // namespace f4m_142241fb0
