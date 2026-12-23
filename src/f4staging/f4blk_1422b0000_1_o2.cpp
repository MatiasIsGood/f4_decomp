// src/f4staging/f4blk_1422b0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422b1e70
namespace f4m_1422b1e70 {
// src: PC_PDB_2019 0x1422b1e70

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Object
{
};

// A by-value wrapper that hands a wrapped instance over to a value.
template <typename T>
class Pickable
{
public:
    T* pV;  // 0x00
};

class Value
{
public:
    template <typename T>
    void Pick(Pickable<T> v)
    {
        Pick(v.pV);
    }

    void Pick(Object* pObject);

    unsigned long Flags;  // 0x00
};

namespace Instances
{
namespace fl_vec
{

class Vector_int : public Object
{
};

}  // namespace fl_vec
}  // namespace Instances

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>(
    Scaleform::GFx::AS3::Pickable<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>);
}   // namespace f4m_1422b1e70

// @f4 0x1422b1e80
namespace f4m_1422b1e80 {
namespace Scaleform
{

template <class T>
class Pickable
{
public:
    T* GetPtr() const
    {
        return pV;
    }

private:
    T* pV;
};

namespace GFx
{
namespace AS3
{

class Object
{
};

namespace Instances
{
namespace fl_vec
{
class Vector_double : public Object
{
};
}
}

class Value
{
public:
    void Pick(Object* v);

    template <class T>
    void Pick(Pickable<T> v);
};

// src: PC_PDB_2019 0x1422b1e80
template <class T>
void Value::Pick(Pickable<T> v)
{
    Pick(v.GetPtr());
}

template void Value::Pick<Instances::fl_vec::Vector_double>(Pickable<Instances::fl_vec::Vector_double>);

}
}
}
}   // namespace f4m_1422b1e80

// @f4 0x1422b1e90
namespace f4m_1422b1e90 {
namespace Scaleform
{
// Smart pointer the script values take by value.
template <class T>
class Pickable
{
public:
    T* pV;   // 0x00
};

namespace GFx
{
namespace AS3
{
class Object
{
};

class Value
{
public:
    void Pick(Object* p);

    template <class T>
    void Pick(Pickable<T> p);
};

namespace Instances
{
    namespace fl_vec
    {
        class Vector_uint : public Object
        {
        };
    }
}

template <class T>
void Value::Pick(Pickable<T> p)
{
    Pick(p.pV);
}

// src: PC_PDB_2019 0x1422b1e90
template void Value::Pick<Instances::fl_vec::Vector_uint>(Pickable<Instances::fl_vec::Vector_uint> p);
}
}
}
}   // namespace f4m_1422b1e90

// @f4 0x1422b1ea0
namespace f4m_1422b1ea0 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Object
{
};

class Value
{
public:
    void Pick(Object* apObject);
};

}
}
}

struct ScaleformPickable
{
    Scaleform::GFx::AS3::Object* pV;
};

// src: PC_PDB_2019 0x1422b1ea0
void FUN_1422b1ea0(Scaleform::GFx::AS3::Value* apThis, ScaleformPickable aValue)
{
    apThis->Pick(aValue.pV);
}
}   // namespace f4m_1422b1ea0

// @f4 0x1422b1eb0
namespace f4m_1422b1eb0 {
// src: PC_PDB_2019 0x1422b1eb0

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object;

template <typename T>
class Pickable
{
public:
    operator Object*() const
    {
        return m_object;
    }

private:
    Object* m_object;
};

class Value
{
public:
    void Pick(Object* obj);
};
}
}
}

void FUN_1422b1eb0(Scaleform::GFx::AS3::Value* self, Scaleform::GFx::AS3::Pickable<unsigned int> v)
{
    self->Pick(v);
}
}   // namespace f4m_1422b1eb0

// @f4 0x1422b1fe0
namespace f4m_1422b1fe0 {
struct Object_1422b21b0;
struct PtrArray_1422bb0b0;
struct RefCounted_1422b9bd0;
struct Variant_1422b21b0;

struct RefNode_1422b1fe0 {
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    uint32_t refCount;              
};

struct Scratch_1422b1fe0 {
    uint64_t unk00;                 
    RefNode_1422b1fe0* node;        
};

struct Source_1422b1fe0 {
    uint64_t unk00;                 
    uint8_t pending;                
    uint8_t unk09[7];               
    void* task;                     
    double* values;                 
    uint64_t count;                 
};
Object_1422b21b0* FUN_14205fb80(Variant_1422b21b0*,uint32_t,uint8_t*);
void FUN_1420d87c0(uint8_t*,Object_1422b21b0*);
void FUN_1421aca00(RefCounted_1422b9bd0*);
void FUN_1422cd7e0(PtrArray_1422bb0b0*,uint64_t);

void FUN_1422b1fe0(Source_1422b1fe0* source, double* out)
{
    if (source->pending)
    {
        void* task = source->task;
        Scratch_1422b1fe0 scratch;
        void* result = FUN_14205fb80((Variant_1422b21b0*)&scratch, 0x466, (uint8_t*)task);
        FUN_1420d87c0((uint8_t*)task, (Object_1422b21b0*)result);
        RefNode_1422b1fe0* node = scratch.node;
        if (--node->refCount == 0)
            FUN_1421aca00((RefCounted_1422b9bd0*)node);
    }

    if (!source->pending)
    {
        if ((uint32_t)source->count <= 0)
            return;
        uint64_t count = source->count;
        double last = source->values[count - 1];
        FUN_1422cd7e0((PtrArray_1422bb0b0*)&source->values, count - 1);
        *out = last;
    }
}
}   // namespace f4m_1422b1fe0
