// src/f4staging/f4blk_142210000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142218f20
namespace f4m_142218f20 {
// src: PC_PDB_2019 0x142218f20

namespace Scaleform { namespace GFx { namespace AS3 {

template <unsigned Size>
class RefCountBaseGC;

namespace ClassTraits { namespace fl_events { class ErrorEvent; } }

// Reference-counted base of every ActionScript object. The low 22 bits of RefCount hold the count,
// the upper bits the collector state.
template <unsigned Size>
class RefCountBaseGC
{
public:
    const void* vfptr;      // 0x00
    void*       unk08;      // 0x08
    void*       unk10;      // 0x10
    void*       unk18;      // 0x18
    unsigned    RefCount;   // 0x20
    unsigned    unk24;      // 0x24

private:
    void ReleaseInternal() const;
    friend class ClassTraits::fl_events::ErrorEvent;
};

class Global;

// Common base of the class-traits and instance-traits objects.
class Traits
{
public:
    virtual ~Traits();

    void*     unk08;
    void*     unk10;
    void*     unk18;
    void*     unk20;
    void*     unk28;
    void*     unk30;
    void*     unk38;
    void*     unk40;
    void*     unk48;
    void*     unk50;
    void*     unk58;
    void*     unk60;
    void*     unk68;
    void*     unk70;
    void*     unk78;
    Global*   pGlobal;      // 0x80
};

namespace ClassTraits { namespace fl
{
class Object : public Scaleform::GFx::AS3::Traits
{
};

class Event : public Object
{
};
}}

namespace ClassTraits { namespace fl_events
{
class TextEvent : public ClassTraits::fl::Event
{
};

// The class-traits object of a class is destroyed by its type's own destructor; its vfptr is set by
// the constructor that lives in its type's unit, so this unit never writes it.
class __declspec(novtable) ErrorEvent : public TextEvent
{
public:
    virtual ~ErrorEvent();

    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    RefCountBaseGC<328>* pInstanceTraits;   // 0xC8
};

// A static instance-traits reference is stored with its low bit set, so dropping it only takes the bit
// off the pointer. A counted reference decrements the count and releases the object at zero.
ErrorEvent::~ErrorEvent()
{
    RefCountBaseGC<328>* pobj = pInstanceTraits;
    if (pobj)
    {
        if ((uintptr_t)pobj & 1)
            pInstanceTraits = (RefCountBaseGC<328>*)((uintptr_t)pobj - 1);
        else if (pobj->RefCount & 0x3fffff)
        {
            pobj->RefCount = pobj->RefCount - 1;
            pobj->ReleaseInternal();
        }
    }
}

}}

} } }
}   // namespace f4m_142218f20
