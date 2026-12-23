// src/f4staging/f4blk_142250000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14225c020
namespace f4m_14225c020 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14225c040(void*, Object*);

void* FUN_14225c020(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_14225c040(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_14225c020

// @f4 0x14225c370
namespace f4m_14225c370 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14225c390(void*, Object*);

void* FUN_14225c370(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_14225c390(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_14225c370

// @f4 0x14225c390
namespace f4m_14225c390 {
// The display object's AVM view keeps its container object one level down:
// a virtual call on the view returns an interior pointer 0x48 bytes into it.
namespace Scaleform { namespace GFx {

struct ASStringNode;
struct RefCountedObject;
struct DisplayObjContainer;
struct HostObject;

extern "C" void FUN_1421aca00(ASStringNode* node);
extern "C" void FUN_1420c6790(RefCountedObject* object);
extern "C" void* FUN_14205fb80(void* error, int id, void* vm);
extern "C" void FUN_1420d87c0(void* vm, const void* error);

struct ASStringNode {
    unsigned char reserved[0x18];
    int refCount;
    void ReleaseNode() { FUN_1421aca00(this); }
};

struct VMError {
    unsigned char reserved[8];
    ASStringNode* node;
};

struct RefCountedObject {
    unsigned char reserved[0x20];
    uint32_t refCount;
};

struct ViewBase {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void* GetContainerObject();
};

struct DisplayObjContainer {
    uint32_t slots[0x1b];
    uint8_t reserved;
    uint8_t kind;
};

struct HostObject {
    unsigned char reserved[0x80];
    void* vm;
};

namespace AS3 {

template <class T> class SPtr {
public:
    T* pObject;
    SPtr& operator=(const SPtr& other) {
        if (&other != this) {
            RefCountedObject* incoming = (RefCountedObject*)other.pObject;
            incoming->refCount++;
            incoming->refCount &= 0x8fbfffffu;
            RefCountedObject* held = (RefCountedObject*)pObject;
            if (held) {
                if ((uintptr_t)held & 1)
                    pObject = (T*)((uintptr_t)held - 1);
                else if (held->refCount & 0x3fffffu) {
                    held->refCount--;
                    FUN_1420c6790(held);
                }
            }
            pObject = other.pObject;
        }
        return *this;
    }
};

namespace Instances { namespace fl_display {

class DisplayObject;
class InteractiveObject {};

class DisplayObjectContainer : public InteractiveObject {
public:
    void getChildAt(SPtr<DisplayObject>& result, long index);

private:
    unsigned char reserved0[0x28];
    HostObject* host;
    unsigned char reserved1[0x30];
    DisplayObjContainer* displayContainer;
};

}} // namespace Instances::fl_display

class AvmDisplayObjContainer {};
extern "C" void FUN_1420a0760(AvmDisplayObjContainer* self,
    SPtr<Instances::fl_display::DisplayObject>& result, uint32_t index);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

static Scaleform::GFx::AS3::AvmDisplayObjContainer* GetContainer(
    Scaleform::GFx::DisplayObjContainer* display)
{
    using namespace Scaleform::GFx;
    if (!display)
        return nullptr;
    ViewBase* view = (ViewBase*)(void*)&display->slots[display->kind];
    void* inner = view->GetContainerObject();
    return inner ? (AS3::AvmDisplayObjContainer*)((unsigned char*)inner - 0x48) : nullptr;
}

// src: PC_PDB_2019 0x14225c390
void Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer::getChildAt(
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>& result,
    long index)
{
    using namespace Scaleform::GFx;
    uint32_t childIndex = (uint32_t)index;
    AS3::SPtr<DisplayObject> child;
    VMError error;
    FUN_1420a0760(GetContainer(this->displayContainer), child, childIndex);

    RefCountedObject* incoming = (RefCountedObject*)child.pObject;
    if (!incoming) {
        HostObject* host = this->host;
        void* vm = host->vm;
        void* thrown = FUN_14205fb80(&error, 0x7d6, vm);
        FUN_1420d87c0(vm, thrown);
        ASStringNode* n = error.node;
        if (--n->refCount == 0)
            n->ReleaseNode();
    } else {
        result = child;
    }

    RefCountedObject* dying = (RefCountedObject*)child.pObject;
    if (dying && !((uintptr_t)dying & 1)) {
        if (dying->refCount & 0x3fffffu) {
            dying->refCount--;
            FUN_1420c6790(dying);
        }
    }
}
}   // namespace f4m_14225c390

// @f4 0x14225c4a0
namespace f4m_14225c4a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14225c4c0(void*, Object*);

void* FUN_14225c4a0(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_14225c4c0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_14225c4a0

// @f4 0x14225c5c0
namespace f4m_14225c5c0 {
namespace Scaleform {
namespace GFx {

class DisplayObjectBase;

class DisplayList {
public:
    intptr_t FindDisplayIndex(const DisplayObjectBase* ch) const throw();
};

class DisplayObject {
public:
    uint8_t pad0[0xd8];
    DisplayList mDisplayList;
};

class ASStringNode {
public:
    uint8_t pad0[0x18];
    uint32_t RefCount;

    void ReleaseNode() throw();
};

namespace AS3 {

class VM {
public:
    enum ErrorID {
        eNullPointerError = 2007,
        eParamMustBeChildError = 2025
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw() {
            ASStringNode* node = pNode;
            if (--node->RefCount == 0) {
                node->ReleaseNode();
            }
        }
        uint64_t pad0;
        ASStringNode* pNode;
    };

    void ThrowUninitializedError(const Error& e) throw();
};

struct Traits {
    uint8_t pad0[0x80];
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class DisplayObject {
public:
    uint8_t pad0[0x28];
    Traits* pTraits;
    uint8_t pad30[0x30];
    Scaleform::GFx::DisplayObject* pDispObj;
};

class DisplayObjectContainer : public DisplayObject {
public:
    void getChildIndex(long& result, DisplayObject* child);
};

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern "C" void FUN_1420d83e0(Scaleform::GFx::AS3::VM* vm, const Scaleform::GFx::AS3::VM::Error& e) throw();

// src: PC_PDB_2019 0x14225c5c0
void Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer::getChildIndex(
    long& result, DisplayObject* child) {
    if (!child) {
        VM* vm = pTraits->pVM;
        vm->ThrowUninitializedError(VM::Error(VM::eNullPointerError, *vm));
        return;
    }

    intptr_t idx = pDispObj->mDisplayList.FindDisplayIndex(
        reinterpret_cast<const Scaleform::GFx::DisplayObjectBase*>(child->pDispObj));
    if (idx < 0) {
        VM* vm = pTraits->pVM;
        FUN_1420d83e0(vm, VM::Error(VM::eParamMustBeChildError, *vm));
        return;
    }

    result = static_cast<long>(idx);
}
}   // namespace f4m_14225c5c0

// @f4 0x14225c670
namespace f4m_14225c670 {
// src: PC_PDB_2019 0x14225c670
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances {
namespace fl_geom {
class Rectangle {
public:
    float x;
    float y;
    float width;
    float height;
};
}
namespace fl {
class Object {};
}
}

template<class T>
class SPtr {
public:
    T* pObject;
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject) {}
    ~SPtr() {}
};

namespace Instances {
namespace fl_display {

class BitmapData : public fl::Object {
public:
    SPtr<fl_geom::Rectangle> getColorBoundsRect(unsigned long mask, unsigned long color, bool findColor);
    void getColorBoundsRect(SPtr<fl_geom::Rectangle>& result, unsigned long mask, unsigned long color, bool findColor);
};

SPtr<fl_geom::Rectangle> BitmapData::getColorBoundsRect(unsigned long mask, unsigned long color, bool findColor)
{
    SPtr<fl_geom::Rectangle> result;
    getColorBoundsRect(result, mask, color, findColor);
    return result;
}

}
}

}}}
}   // namespace f4m_14225c670

// @f4 0x14225c9a0
namespace f4m_14225c9a0 {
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
template <class T> class SPtr;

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
namespace fl_display { class LoaderInfo; }
}

namespace Classes {
namespace fl_display {

class LoaderInfo
{
public:
    void getLoaderInfoByDefinition(SPtr<Instances::fl_display::LoaderInfo>& result, const Value&);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method class_::LoaderInfo::getLoaderInfoByDefinition() is not implemented"
void LoaderInfo::getLoaderInfoByDefinition(SPtr<Instances::fl_display::LoaderInfo>&, const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method class_::LoaderInfo::getLoaderInfoByDefinition() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_14225c9a0

// @f4 0x14225c9d0
namespace f4m_14225c9d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14225c9f0(void*, Object*);

void* FUN_14225c9d0(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_14225c9f0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_14225c9d0

// @f4 0x14225cd70
namespace f4m_14225cd70 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28;
};

struct Object2
{
    uint8_t pad0[0x80];
    void* m80;
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18;
};

struct Object4
{
    int m0;
};

struct Object5
{
    int m0;
};

struct StackObj28
{
    uint8_t pad0[0x8];
    Object3* m8;
};

void* FUN_14205fb80(void*, int, void*);
void FUN_1420d83e0(void*, void*);
void FUN_1421aca00(void*);
void* FUN_14225c840(void*, void*);
Object4* FUN_1422d9d80(void*, void*, int, int);

void FUN_14225cd70(Object* apArg1, Object5* apArg2, int apArg3, int apArg4)
{
    StackObj28 tmp;
    unsigned char tmp2[8];
    void* result = FUN_14225c840(apArg1, apArg1);
    if (result == 0)
    {
        void* value2 = (&apArg1->m28->m80)[0];
        void* result2 = FUN_14205fb80(&tmp, 0x7df, value2);
        FUN_1420d83e0(value2, result2);
        Object3* node = tmp.m8;
        if (--node->m18 == 0)
        {
            FUN_1421aca00(node);
        }
    }
    else
    {
        Object4* result5 = (Object4*)(FUN_1422d9d80(result, tmp2, apArg3, apArg4));
        apArg2->m0 = result5->m0;
    }
}
}   // namespace f4m_14225cd70

// @f4 0x14225ceb0
namespace f4m_14225ceb0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14225ced0(void*, Object*);

void* FUN_14225ceb0(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_14225ced0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_14225ceb0
