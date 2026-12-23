// src/f4staging/f4blk_142210000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14221d0a0
namespace f4m_14221d0a0 {
namespace Scaleform {
namespace GFx {

class ASString {
public:
    void* node;
};

namespace AS3 {

class CheckResult {
public:
    CheckResult(const CheckResult& other);
    bool result;
};

class Value {
public:
    class Extra {
    public:
        uint64_t bits;
    };

    class VU {
    public:
        uint64_t bits[2];
    };

    CheckResult Convert2String(ASString& out) const;

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

namespace Instances {
namespace fl_events {

class Event {
protected:
    virtual void AS3Constructor(unsigned int argc, Value const* argv);
};

class NetStatusEvent : public Event {
protected:
    virtual void AS3Constructor(unsigned int argc, Value const* argv);
};

// src: PC_PDB_2019 0x14221d0a0
void NetStatusEvent::AS3Constructor(unsigned int argc, Value const* argv)
{
    Event::AS3Constructor(argc, argv);
    if (argc >= 4) {
        argv[3].Convert2String(*reinterpret_cast<ASString*>(reinterpret_cast<char*>(this) + 0x60));
    }
    if (argc >= 5) {
        argv[4].Convert2String(*reinterpret_cast<ASString*>(reinterpret_cast<char*>(this) + 0x68));
    }
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14221d0a0

// @f4 0x14221d360
namespace f4m_14221d360 {
namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;
class VM;

class CheckResult
{
public:
    bool Result;
};

class Value
{
public:
    enum KindType
    {
        kString = 10,
        kObject = 12,
        kThunkClosure = 15
    };

    unsigned GetKind() const { return Flags & 0x1F; }
    bool IsObject() const { return static_cast<unsigned>(GetKind() - kObject) <= static_cast<unsigned>(kThunkClosure - kObject); }
    bool IsString() const { return GetKind() == kString; }
    bool IsNull() const { return (IsObject() || IsString()) && pObject == NULL; }

    void Assign(const Value& other);
    CheckResult ToStringValue(StringManager& sm);

    unsigned long Flags;
    void* Bonus;
    void* pObject;
    void* pObject2;
};

class VM
{
public:
    StringManager& GetStringManager() const { return *pStringManager; }

    void* pVTable;
    void* pMovieRoot;
    StringManager* pStringManager;
};

class Traits
{
public:
    VM& GetVM() const { return *pVM; }

    char unk00[0x80];
    VM* pVM;
};

namespace Instances { namespace fl_events {

class Event
{
public:
    virtual ~Event();
    VM& GetVM() const { return pTraits->GetVM(); }

protected:
    virtual void AS3Constructor(unsigned int argc, const Value* argv);

public:
    void* pRCC;
    void* pNext;
    void* pPrev;
    unsigned int RefCount;
    Traits* pTraits;
    char unk30[0x60 - 0x30];
};

// src: PC_PDB_2019 0x14221d360
class StageOrientationEvent : public Event
{
protected:
    virtual void AS3Constructor(unsigned int argc, const Value* argv);

public:
    Value BeforeOrientation;
    Value AfterOrientation;
};

} } // namespace Instances::fl_events
} } } // namespace Scaleform::GFx::AS3


namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

void StageOrientationEvent::AS3Constructor(unsigned int argc, const Value* argv)
{
    Event::AS3Constructor(argc, argv);

    VM& vm = GetVM();
    if (argc >= 4)
    {
        BeforeOrientation.Assign(argv[3]);
        if (!argv[3].IsNull())
            BeforeOrientation.ToStringValue(vm.GetStringManager());
    }
    if (argc >= 5)
    {
        AfterOrientation.Assign(argv[4]);
        if (!argv[3].IsNull())
            AfterOrientation.ToStringValue(vm.GetStringManager());
    }
}

} } } } }
}   // namespace f4m_14221d360

// @f4 0x14221d430
namespace f4m_14221d430 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x28];
    Object4* m28; // +0x28
    uint8_t pad30[0x30];
    unsigned char m60; // +0x60
    unsigned char m61; // +0x61
    unsigned char m62; // +0x62
    unsigned char m63; // +0x63
    unsigned char m64; // +0x64
    uint8_t pad65[0x3];
    Object3* m68; // +0x68
    double m70; // +0x70
    double m78; // +0x78
    double m80; // +0x80
    double m88; // +0x88
    uint8_t pad90[0x10];
    unsigned char ma0; // +0xa0
    uint8_t pada1[0x7];
    unsigned char ma8; // +0xa8
    uint8_t pada9[0x3];
    unsigned char mac; // +0xac
    unsigned char mad; // +0xad
};

struct Object2
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
    uint8_t pad61[0x1f];
    unsigned char m80; // +0x80
    uint8_t pad81[0x1f];
    unsigned char ma0; // +0xa0
    uint8_t pada1[0xf];
    void* mb0; // +0xb0
    uint8_t padb8[0x8];
    unsigned char mc0; // +0xc0
    uint8_t padc1[0x1f];
    unsigned char me0; // +0xe0
    uint8_t pade1[0x1f];
    unsigned char m100; // +0x100
    uint8_t pad101[0x1f];
    unsigned char m120; // +0x120
    uint8_t pad121[0x1f];
    unsigned char m140; // +0x140
    uint8_t pad141[0x1f];
    unsigned char m160; // +0x160
    uint8_t pad161[0x1f];
    unsigned char m180; // +0x180
    uint8_t pad181[0x1f];
    unsigned char m1a0; // +0x1a0
    uint8_t pad1a1[0x1f];
    unsigned char m1c0; // +0x1c0
    uint8_t pad1c1[0x1f];
    unsigned char m1e0; // +0x1e0
};

struct Object3
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object4
{
    uint8_t pad0[0x80];
    Object5* m80; // +0x80
};

struct Object5
{
    uint8_t pad0[0x1a0];
    void* m1a0; // +0x1a0
};

struct StackObj58
{
};

unsigned char FUN_142086f10(void*);
void* FUN_142087060(void*, void*, void*);
void* FUN_1420872e0(void*, void*, void*);
unsigned char FUN_1420b49a0(void*, void*, const char*, void*);
void* FUN_1420c6790(void*);
void* FUN_14221cb90(void*, int, void*);
void* FUN_142225450(void*, void*);

void FUN_14221d430(Object* apArg1, int apArg2, Object2* apArg3)
{
    StackObj58 tmp;
    double tmp2;
    FUN_14221cb90(apArg1, apArg2, apArg3);
    if ((unsigned int)apArg2 >= 4)
    {
        FUN_142087060(&apArg3->m60, &tmp, &apArg1->ma8);
    }
    if ((unsigned int)apArg2 >= 5)
    {
        unsigned char result3 = FUN_142086f10(&apArg3->m80);
        apArg1->mac = result3;
    }
    if ((unsigned int)apArg2 >= 6)
    {
        FUN_1420872e0(&apArg3->ma0, &tmp, &tmp2);
        apArg1->mad = 1;
        apArg1->m70 = tmp2 * 2e+01;
    }
    if ((unsigned int)apArg2 >= 7)
    {
        FUN_1420872e0(&apArg3->mc0, &tmp, &tmp2);
        apArg1->mad = 1;
        apArg1->m78 = tmp2 * 2e+01;
    }
    if ((unsigned int)apArg2 >= 8)
    {
        FUN_1420872e0(&apArg3->me0, &tmp, &tmp2);
        apArg1->mad = 1;
        apArg1->m80 = tmp2 * 2e+01;
    }
    if ((unsigned int)apArg2 >= 9)
    {
        FUN_1420872e0(&apArg3->m100, &tmp, &tmp2);
        apArg1->mad = 1;
        apArg1->m88 = tmp2 * 2e+01;
    }
    if ((unsigned int)apArg2 >= 0xa)
    {
        FUN_1420872e0(&apArg3->m120, &tmp, &apArg1->ma0);
    }
    if ((unsigned int)apArg2 >= 0xb)
    {
        if (apArg1->m68 != 0)
        {
            if ((((unsigned __int64)apArg1->m68) & 1) != 0)
            {
                apArg1->m68 = (Object3*)((uint8_t*)apArg1->m68 - 1);
            }
            else
            {
                if ((apArg1->m68->m20 & 0x3fffff) != 0)
                {
                    void* value10 = apArg1->m68;
                    apArg1->m68->m20 = apArg1->m68->m20 - 1;
                    FUN_1420c6790(value10);
                }
            }
            apArg1->m68 = 0;
        }
        void* value15 = apArg3->mb0;
        if (apArg3->mb0 != 0)
        {
            void* value12 = apArg3->mb0;
            unsigned char result10 = FUN_1420b49a0(apArg1->m28->m80, &apArg3->m140, "flash.display.InteractiveObject", apArg1->m28->m80->m1a0);
            if (result10 != 0)
            {
                FUN_142225450(&apArg1->m68, value12);
            }
            value15 = value12;
        }
    }
    if ((unsigned int)apArg2 >= 0xc)
    {
        unsigned char result12 = FUN_142086f10(&apArg3->m160);
        apArg1->m61 = result12;
    }
    if ((unsigned int)apArg2 >= 0xd)
    {
        unsigned char result13 = FUN_142086f10(&apArg3->m180);
        apArg1->m60 = result13;
    }
    if ((unsigned int)apArg2 >= 0xe)
    {
        unsigned char result14 = FUN_142086f10(&apArg3->m1a0);
        apArg1->m62 = result14;
    }
    if ((unsigned int)apArg2 >= 0xf)
    {
        unsigned char result15 = FUN_142086f10(&apArg3->m1c0);
        apArg1->m63 = result15;
    }
    if ((unsigned int)apArg2 >= 0x10)
    {
        unsigned char result16 = FUN_142086f10(&apArg3->m1e0);
        apArg1->m64 = result16;
    }
}
}   // namespace f4m_14221d430

// @f4 0x14221d8b0
namespace f4m_14221d8b0 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x1c];
    int m1c; // +0x1c
};

void FUN_1422158b0(void*, void*, void*, int);

void FUN_14221d8b0(void* apArg1, Object* apArg2, void* apArg3)
{
    StackObj20 tmp;
    Object2* value = apArg2->m0;
    tmp.m8 = apArg3;
    tmp.m0 = apArg2;
    FUN_1422158b0(apArg1, apArg1, &tmp, value->m1c);
}
}   // namespace f4m_14221d8b0

// @f4 0x14221dc90
namespace f4m_14221dc90 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void FUN_1422288d0(Container* object, void* context, uint64_t size);

void FUN_14221dc90(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        FUN_1422288d0(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    FUN_1422288d0(object, context, capacity * 2 + 2);
}
}   // namespace f4m_14221dc90

// @f4 0x14221dce0
namespace f4m_14221dce0 {
void FUN_142224f80(void*, void*, int);

void FUN_14221dce0(void* apArg1)
{
    FUN_142224f80(apArg1, apArg1, 0);
}
}   // namespace f4m_14221dce0

// @f4 0x14221dcf0
namespace f4m_14221dcf0 {
struct RefCounted_14221dcf0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refAndFlags;           
};

struct Allocator_14221dcf0
{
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
    virtual void Free(void* memory);
};

struct Container_14221dcf0
{
    uint64_t unk00;
    uint64_t count;                 
    uint64_t unk10;
    uint64_t inlineBuffer;          
    uint8_t unk20[0xf8];
    RefCounted_14221dcf0** items;   
};

extern Allocator_14221dcf0* DAT_146577eb0;

void FUN_1420c6790(RefCounted_14221dcf0* object);

void FUN_14221dcf0(Container_14221dcf0* container)
{
    RefCounted_14221dcf0** items = container->items;
    RefCounted_14221dcf0** inlineBuffer = (RefCounted_14221dcf0**)&container->inlineBuffer;

    if (items != inlineBuffer) {
        uint64_t remaining = container->count;
        if (remaining != 0) {
            do {
                RefCounted_14221dcf0* object = *items;
                if (object != 0) {
                    if ((uintptr_t)object & 1) {
                        *items = (RefCounted_14221dcf0*)((uintptr_t)object - 1);
                    } else {
                        uint32_t refAndFlags = object->refAndFlags;
                        if ((refAndFlags & 0x3fffff) != 0) {
                            object->refAndFlags = refAndFlags - 1;
                            FUN_1420c6790(object);
                        }
                    }
                }
                ++items;
                --remaining;
            } while (remaining != 0);
        }
        Allocator_14221dcf0* allocator = DAT_146577eb0;
        allocator->Free(container->items);
        container->items = inlineBuffer;
        container->count = 0;
    } else {
        container->items = inlineBuffer;
        container->count = 0;
    }
}
}   // namespace f4m_14221dcf0

// @f4 0x14221ddb0
namespace f4m_14221ddb0 {
struct Manager_14221b0b0;
struct RefCounted_14221eb10;

class MemoryManager_14221ddb0 {
public:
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
    virtual void unk60(void* block);
};

class HandleManager_14221ddb0;

extern Manager_14221b0b0* DAT_146577eb0;

struct RefObject_14221ddb0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

struct Slot_14221ddb0 {
    int64_t key;
    RefObject_14221ddb0* obj;
    uint64_t unk10;
};

struct Table_14221ddb0 {
    uint64_t unk00;
    uint64_t lastIndex;
    Slot_14221ddb0 slots[1];
};
void FUN_1421aca00(RefCounted_14221eb10*);

void FUN_14221ddb0(Table_14221ddb0** self)
{
    Table_14221ddb0* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot_14221ddb0& slot = (*self)->slots[index];
            if (slot.key != -2) {
                RefObject_14221ddb0* obj = slot.obj;
                if (--obj->refCount == 0)
                    FUN_1421aca00((RefCounted_14221eb10*)obj);
                slot.key = -2;
            }
        }
        ((MemoryManager_14221ddb0*)DAT_146577eb0)->unk60(*self);
        *self = 0;
    }
}
}   // namespace f4m_14221ddb0

// @f4 0x14221de40
namespace f4m_14221de40 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx {

struct ASStringNode
{
    uint8_t unknown000[0x18];
    uint32_t refCount;
    void ReleaseNode();
};

}}

struct Object
{
    int64_t NextInChain;
    Scaleform::GFx::ASStringNode* Value;
    uint8_t unknown010[0x8];
};

void FUN_14221de40(Object* object)
{
    Scaleform::GFx::ASStringNode* node = object->Value;
    if (--node->refCount == 0)
        node->ReleaseNode();
    object->NextInChain = -2;
}
}   // namespace f4m_14221de40

// @f4 0x14221de70
namespace f4m_14221de70 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
};

struct Object3
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
};

void FUN_142080fd0(void*, void*);
void FUN_14221df10(void*, void*);

void* FUN_14221de70(Object2* apArg1, Object* apArg2)
{
    FUN_14221df10(apArg1, apArg2);
    FUN_142080fd0(&apArg2->m0->m60, &apArg1->m60);
    return apArg2;
}
}   // namespace f4m_14221de70

// @f4 0x14221deb0
namespace f4m_14221deb0 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad0[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;

    ASString& operator=(const ASString& rhs) {
        ASStringNode* p = rhs.pNode;
        ++p->RefCount;
        ASStringNode* old = pNode;
        if (--old->RefCount == 0) {
            old->ReleaseNode();
        }
        pNode = p;
        return *this;
    }
};

namespace AS3 {

template <class T>
class SPtr {
public:
    T* pObject;

    SPtr(const SPtr& other);
};

namespace Instances {
namespace fl_events {

class Event {
public:
    uint8_t pad0[0x58];
    virtual SPtr<Event> Clone() const;
};

class TextEvent : public Event {
public:
    ASString Text;

    virtual SPtr<Event> Clone() const {
        SPtr<Event> p = Event::Clone();
        static_cast<TextEvent*>(p.pObject)->Text = Text;
        return p;
    }
};

class ErrorEvent : public TextEvent {
public:
    int errorID;

protected:
    virtual SPtr<Event> Clone() const;
};

SPtr<Event> ErrorEvent::Clone() const {
    SPtr<Event> p = TextEvent::Clone();
    static_cast<ErrorEvent*>(p.pObject)->errorID = errorID;
    return p;
}

}
}
}
}
}
}   // namespace f4m_14221deb0
