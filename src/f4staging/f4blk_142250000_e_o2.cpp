// src/f4staging/f4blk_142250000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14225e060
namespace f4m_14225e060 {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    virtual void unkSlot00(); virtual void unkSlot01(); virtual void unkSlot02(); virtual void unkSlot03();
    virtual void unkSlot04(); virtual void unkSlot05(); virtual void unkSlot06(); virtual void unkSlot07();
    virtual void unkSlot08(); virtual void unkSlot09(); virtual void unkSlot0A(); virtual void unkSlot0B();
    virtual void unkSlot0C(); virtual void unkSlot0D(); virtual void unkSlot0E(); virtual void unkSlot0F();
    virtual void unkSlot10(); virtual void unkSlot11(); virtual void unkSlot12(); virtual void unkSlot13();
    virtual void unkSlot14(); virtual void unkSlot15(); virtual void unkSlot16(); virtual void unkSlot17();
    virtual void unkSlot18(); virtual void unkSlot19(); virtual void unkSlot1A(); virtual void unkSlot1B();
    virtual void unkSlot1C(); virtual void unkSlot1D(); virtual void unkSlot1E(); virtual void unkSlot1F();
    virtual void unkSlot20(); virtual void unkSlot21(); virtual void unkSlot22(); virtual void unkSlot23();
    virtual void unkSlot24(); virtual void unkSlot25(); virtual void unkSlot26(); virtual void unkSlot27();
    virtual void unkSlot28(); virtual void unkSlot29(); virtual void unkSlot2A(); virtual void unkSlot2B();
    virtual void unkSlot2C(); virtual void unkSlot2D(); virtual void unkSlot2E();
    virtual void SetHeight(double value);
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_display {

class DisplayObject
{
public:
    void heightSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "height" (property setter of the ActionScript class flash.display.DisplayObject)
void DisplayObject::heightSet(const Value&, double value)
{
    pDispObj->SetHeight(value);
}

}
}
}
}
}
}   // namespace f4m_14225e060

// @f4 0x14225e080
namespace f4m_14225e080 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class Stage
{
public:
    void heightSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::heightSet() is not implemented"
void Stage::heightSet(const Value&, double)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::heightSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_14225e080

// @f4 0x14225e6d0
namespace f4m_14225e6d0 {
// src: PC_PDB_2019 0x14225e6d0
namespace Scaleform { namespace GFx {

namespace AS3 {
template <int Stat> class RefCountBaseGC
{
public:
    void Release() const
    {
        if ((RefCount & 0x3FFFFF) != 0)
        {
            --RefCount;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
public:
    char pad[0x20];
    mutable unsigned int RefCount; // 0x20
};

template <class T> class SPtr
{
public:
    SPtr& SetPtr(T* p);
    void SetNull()
    {
        if (pObject)
        {
            if ((unsigned __int64)pObject & 1)
                pObject = (T*)((unsigned __int64)pObject - 1);
            else
                pObject->Release();
            pObject = 0;
        }
    }
    T* pObject;
};

class Traits_14225e6d0 { public: char pad[0x78]; int TraitsType; };
namespace Instances { namespace fl_display {
class DisplayObject : public RefCountBaseGC<328>
{
public:
    char pad24[4];
    Traits_14225e6d0* pTraits; // +0x28
    int GetTraitsType() const { return pTraits->TraitsType; }
};
class Sprite;
} }

class AvmDisplayObj
{
public:
    void* vtbl;
    Instances::fl_display::DisplayObject* pAS3Obj;     // +0x08 (SPtr)
    Instances::fl_display::DisplayObject* pAS3RawPtr;  // +0x10
    Instances::fl_display::DisplayObject* GetAS3Obj() const
    {
        Instances::fl_display::DisplayObject* p = pAS3RawPtr;
        if (!p)
            p = pAS3Obj;
        if ((unsigned __int64)p & 1)
            p = (Instances::fl_display::DisplayObject*)((unsigned __int64)p - 1);
        return p;
    }
};
}

class DisplayObject
{
public:
    char pad[0x6d];
    unsigned char AvmObjOffset; // +0x6d
    AS3::AvmDisplayObj* GetAvmObj() { return (AS3::AvmDisplayObj*)((char*)this + (unsigned __int64)AvmObjOffset * 4); }
};

class Sprite
{
public:
    virtual void V0();
    DisplayObject* GetHitArea() const;
};

struct SpriteVT_14225e6d0 { void* slots[120]; DisplayObject* (*GetHitArea)(void* self); }; // +0x3c0

namespace AS3 { namespace Instances { namespace fl_display {

class Sprite : public DisplayObject
{
public:
    char pad30[0x30];
    void* pDispObj; // +0x60
    void hitAreaGet(SPtr<Sprite>& result);
};

void Sprite::hitAreaGet(SPtr<Sprite>& result)
{
    void* sprite = pDispObj;
    if (sprite)
    {
        GFx::DisplayObject* hitArea = (*(SpriteVT_14225e6d0**)sprite)->GetHitArea(sprite);
        if (hitArea)
        {
            DisplayObject* obj = hitArea->GetAvmObj()->GetAS3Obj();
            if (obj)
            {
                switch (obj->GetTraitsType())
                {
                case 25:
                case 26:
                    result.SetPtr((Sprite*)obj);
                    return;
                default:
                    break;
                }
            }
        }
    }
    result.SetNull();
}

} } }

} }
}   // namespace f4m_14225e6d0

// @f4 0x14225e770
namespace f4m_14225e770 {
struct Object_14225e770 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();

    uint8_t field08[0x58];
    void* field60;
};

void FUN_14226d710(void* a, void* b);

void FUN_14225e770(Object_14225e770* self, void* unused, Object_14225e770* other)
{
    if (other != 0)
    {
        if (other->field60 == 0)
            other->unka0();
        FUN_14226d710(self->field60, other->field60);
    }
    else
    {
        FUN_14226d710(self->field60, 0);
    }
}
}   // namespace f4m_14225e770
