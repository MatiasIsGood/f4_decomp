// src/f4staging/f4blk_142210000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14221e820
namespace f4m_14221e820 {
// src: PC_PDB_2019 0x14221e820
namespace Scaleform { namespace GFx { namespace AS3 {

template <int Stat> class RefCountBaseGC
{
public:
    virtual ~RefCountBaseGC();
    char pad08[0x18];
    unsigned int RefCount; // +0x20
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
    void Release()
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
private:
    void ReleaseInternal() const;
};

template <class T> class SPtr
{
public:
    T* pObject;
    SPtr() : pObject(0) {}
    SPtr& operator=(const SPtr& other)
    {
        if (&other != this)
        {
            if (other.pObject)
                other.pObject->AddRef();
            if (pObject)
            {
                if ((unsigned __int64)pObject & 1)
                    pObject = (T*)((unsigned __int64)pObject - 1);
                else
                    pObject->Release();
            }
            pObject = other.pObject;
        }
        return *this;
    }
};

namespace Instances {
namespace fl_display { class InteractiveObject : public RefCountBaseGC<328> {}; }
namespace fl_events {

class Event : public RefCountBaseGC<328>
{
public:
    virtual SPtr<Event> Clone() const;
    char pad24[0x58 - 0x24];
};

class FocusEvent : public Event
{
public:
    virtual SPtr<Event> Clone() const;
    bool ShiftKey;
    unsigned long KeyCode;
    SPtr<fl_display::InteractiveObject> RelatedObj;
};

}}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events {

SPtr<Event> FocusEvent::Clone() const
{
    SPtr<Event> result = Event::Clone();
    FocusEvent* pe = (FocusEvent*)result.pObject;
    pe->RelatedObj = RelatedObj;
    pe->ShiftKey = ShiftKey;
    pe->KeyCode = KeyCode;
    return result;
}

}}}}}
}   // namespace f4m_14221e820

// @f4 0x14221e8d0
namespace f4m_14221e8d0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
    unsigned char m61; // +0x61
    unsigned char m62; // +0x62
    unsigned char m63; // +0x63
    unsigned char m64; // +0x64
    uint8_t pad65[0x3];
    void* m68; // +0x68
    void* m70; // +0x70
    void* m78; // +0x78
    void* m80; // +0x80
    int m88; // +0x88
    unsigned char m8c; // +0x8c
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
    unsigned char m61; // +0x61
    unsigned char m62; // +0x62
    unsigned char m63; // +0x63
    unsigned char m64; // +0x64
    uint8_t pad65[0x3];
    void* m68; // +0x68
    void* m70; // +0x70
    void* m78; // +0x78
    void* m80; // +0x80
    int m88; // +0x88
    unsigned char m8c; // +0x8c
};

void FUN_14221df10(void*, void*);

void* FUN_14221e8d0(Object* apArg1, Object2* apArg2)
{
    FUN_14221df10(apArg1, apArg2);
    Object3* value = apArg2->m0;
    apArg2->m0->m60 = apArg1->m60;
    value->m61 = apArg1->m61;
    value->m62 = apArg1->m62;
    value->m63 = apArg1->m63;
    value->m64 = apArg1->m64;
    value->m68 = apArg1->m68;
    value->m70 = apArg1->m70;
    value->m78 = apArg1->m78;
    value->m80 = apArg1->m80;
    value->m88 = apArg1->m88;
    value->m8c = apArg1->m8c;
    return apArg2;
}
}   // namespace f4m_14221e8d0

// @f4 0x14221e960
namespace f4m_14221e960 {
namespace Scaleform {
namespace GFx {

struct ASStringNode
{
    void ReleaseNode();
    char pad00[0x18];
    int32_t RefCount;       // 0x18
};

class ASString
{
public:
    ASString& operator=(const ASString& other)
    {
        ASStringNode* node = other.pNode;
        node->RefCount++;
        ASStringNode* old = pNode;
        if (--old->RefCount == 0)
            old->ReleaseNode();
        pNode = node;
        return *this;
    }

    ASStringNode* pNode;
};

namespace AS3 {

template <class T>
class SPtr
{
public:
    SPtr(const SPtr& other) throw() : pObject(other.pObject) {}
    T* pObject;
};

namespace Instances {
namespace fl_events {

class Event
{
public:
    virtual void Slot0();
    virtual SPtr<Event> Clone() const;
    char pad[0x60 - 8];
};

class ErrorEvent : public Event
{
public:
    char pad60[0x10];       // 0x60
};

class IOErrorEvent : public ErrorEvent
{
protected:
    virtual SPtr<Event> Clone() const;

public:
    ASString Text;          // 0x70
};

// src: PC_PDB_2019 0x14221e960
SPtr<Event> IOErrorEvent::Clone() const
{
    SPtr<Event> result = Event::Clone();
    IOErrorEvent* clone = static_cast<IOErrorEvent*>(result.pObject);
    clone->Text = Text;
    return result;
}

}
}
}
}
}
}   // namespace f4m_14221e960

// @f4 0x14221e9b0
namespace f4m_14221e9b0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x60];
    int m60; // +0x60
    int m64; // +0x64
    int m68; // +0x68
    unsigned char m6c; // +0x6c
    uint8_t pad6d[0x3];
    unsigned char m70; // +0x70
    unsigned char m71; // +0x71
    unsigned char m72; // +0x72
    unsigned char m73; // +0x73
    int m74; // +0x74
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x60];
    int m60; // +0x60
    int m64; // +0x64
    int m68; // +0x68
    unsigned char m6c; // +0x6c
    uint8_t pad6d[0x3];
    unsigned char m70; // +0x70
    unsigned char m71; // +0x71
    unsigned char m72; // +0x72
    unsigned char m73; // +0x73
    int m74; // +0x74
};

void FUN_14221df10(void*, void*);

void* FUN_14221e9b0(Object* apArg1, Object2* apArg2)
{
    FUN_14221df10(apArg1, apArg2);
    Object3* value = apArg2->m0;
    apArg2->m0->m60 = apArg1->m60;
    value->m64 = apArg1->m64;
    value->m68 = apArg1->m68;
    value->m6c = apArg1->m6c;
    value->m70 = apArg1->m70;
    value->m71 = apArg1->m71;
    value->m72 = apArg1->m72;
    value->m73 = apArg1->m73;
    value->m74 = apArg1->m74;
    return apArg2;
}
}   // namespace f4m_14221e9b0

// @f4 0x14221ea20
namespace f4m_14221ea20 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    uint8_t pad0[0x60];
    int m60; // +0x60
    uint8_t pad64[0x4];
    unsigned char m68; // +0x68
    uint8_t pad69[0x7];
    void* m70; // +0x70
    void* m78; // +0x78
    int m80; // +0x80
    unsigned char m84; // +0x84
    unsigned char m85; // +0x85
    unsigned char m86; // +0x86
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x60];
    int m60; // +0x60
    uint8_t pad64[0x4];
    unsigned char m68; // +0x68
    uint8_t pad69[0x7];
    void* m70; // +0x70
    void* m78; // +0x78
    int m80; // +0x80
    unsigned char m84; // +0x84
    unsigned char m85; // +0x85
    unsigned char m86; // +0x86
};

struct Object4
{
    Object5* m0; // +0x0
};

struct Object5
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object6
{
    Object7* m0; // +0x0
};

struct Object7
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void* FUN_1420c6790(void*);
void* FUN_14221df10(void*, void*);

void* FUN_14221ea20(Object* apArg1, Object2* apArg2)
{
    FUN_14221df10(apArg1, apArg2);
    Object3* value2 = apArg2->m0;
    apArg2->m0->m84 = apArg1->m84;
    value2->m85 = apArg1->m85;
    value2->m86 = apArg1->m86;
    value2->m60 = apArg1->m60;
    Object4* value9 = (Object4*)&apArg1->m68;
    Object6* value10 = (Object6*)&value2->m68;
    if ((void*)&apArg1->m68 != (void*)&value2->m68)
    {
        Object4* sub = (Object4*)&apArg1->m68;
        if (sub->m0 != 0)
        {
            sub->m0->m20 = (sub->m0->m20 + 1) & 0x8fbfffff;
        }
        Object6* sub2 = (Object6*)&value2->m68;
        if (sub2->m0 != 0)
        {
            if ((((unsigned __int64)sub2->m0) & 1) != 0)
            {
                sub2->m0 = (Object7*)((uint8_t*)sub2->m0 - 1);
            }
            else
            {
                if ((sub2->m0->m20 & 0x3fffff) != 0)
                {
                    void* value7 = sub2->m0;
                    sub2->m0->m20 = sub2->m0->m20 - 1;
                    FUN_1420c6790(value7);
                }
            }
        }
        sub2->m0 = (Object7*)sub->m0;
        value9 = sub;
        value10 = sub2;
    }
    value2->m70 = apArg1->m70;
    value2->m78 = apArg1->m78;
    value2->m80 = apArg1->m80;
    return apArg2;
}
}   // namespace f4m_14221ea20

// @f4 0x14221eb10
namespace f4m_14221eb10 {
struct RefCounted_14221eb10
{
    uint8_t unk00[0x18];
    int refCount;              
};

struct Holder_14221eb10
{
    uint8_t unk00[0x60];
    RefCounted_14221eb10* first;   
    RefCounted_14221eb10* second;  
};

void FUN_14221df10(Holder_14221eb10* dest, Holder_14221eb10* source);
void FUN_1421aca00(RefCounted_14221eb10* object);

Holder_14221eb10* FUN_14221eb10(Holder_14221eb10* dest, Holder_14221eb10* source)
{
    FUN_14221df10(dest, source);

    Holder_14221eb10* src = *(Holder_14221eb10**)source;

    RefCounted_14221eb10* first = dest->first;
    ++first->refCount;
    RefCounted_14221eb10* oldFirst = src->first;
    if (--oldFirst->refCount == 0)
        FUN_1421aca00(oldFirst);
    src->first = first;

    RefCounted_14221eb10* second = dest->second;
    ++second->refCount;
    RefCounted_14221eb10* oldSecond = src->second;
    if (--oldSecond->refCount == 0)
        FUN_1421aca00(oldSecond);
    src->second = second;

    return source;
}
}   // namespace f4m_14221eb10

// @f4 0x14221eb80
namespace f4m_14221eb80 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x90];
    void* m90; // +0x90
    void* m98; // +0x98
    void* ma0; // +0xa0
    void* ma8; // +0xa8
    unsigned char mb0; // +0xb0
    unsigned char mb1; // +0xb1
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x90];
    void* m90; // +0x90
    void* m98; // +0x98
    void* ma0; // +0xa0
    void* ma8; // +0xa8
    unsigned char mb0; // +0xb0
    unsigned char mb1; // +0xb1
};

void FUN_14221e8d0(void*, void*);

void* FUN_14221eb80(Object* apArg1, Object2* apArg2)
{
    FUN_14221e8d0(apArg1, apArg2);
    Object3* value = apArg2->m0;
    apArg2->m0->m90 = apArg1->m90;
    value->m98 = apArg1->m98;
    value->ma0 = apArg1->ma0;
    value->ma8 = apArg1->ma8;
    value->mb0 = apArg1->mb0;
    value->mb1 = apArg1->mb1;
    return apArg2;
}
}   // namespace f4m_14221eb80

// @f4 0x14221ec00
namespace f4m_14221ec00 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x60];
    void* m60; // +0x60
    void* m68; // +0x68
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x60];
    void* m60; // +0x60
    void* m68; // +0x68
};

void FUN_14221df10(void*, void*);

void* FUN_14221ec00(Object* apArg1, Object2* apArg2)
{
    FUN_14221df10(apArg1, apArg2);
    Object3* value = apArg2->m0;
    apArg2->m0->m60 = apArg1->m60;
    value->m68 = apArg1->m68;
    return apArg2;
}
}   // namespace f4m_14221ec00

// @f4 0x14221ec40
namespace f4m_14221ec40 {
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
    uint8_t pad61[0x1f];
    unsigned char m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
    uint8_t pad61[0x1f];
    unsigned char m80; // +0x80
};

void FUN_142080fd0(void*, void*);
void FUN_14221df10(void*, void*);

void* FUN_14221ec40(Object2* apArg1, Object* apArg2)
{
    FUN_14221df10(apArg1, apArg2);
    Object3* value = apArg2->m0;
    FUN_142080fd0(&apArg2->m0->m60, &apArg1->m60);
    FUN_142080fd0(&value->m80, &apArg1->m80);
    return apArg2;
}
}   // namespace f4m_14221ec40

// @f4 0x14221ec90
namespace f4m_14221ec90 {
namespace Scaleform {
namespace GFx {

struct ASStringNode
{
    void ReleaseNode();
    char pad00[0x18];
    int32_t RefCount;       // 0x18
};

class ASString
{
public:
    ASString& operator=(const ASString& other)
    {
        ASStringNode* node = other.pNode;
        node->RefCount++;
        ASStringNode* old = pNode;
        if (--old->RefCount == 0)
            old->ReleaseNode();
        pNode = node;
        return *this;
    }

    ASStringNode* pNode;
};

namespace AS3 {

template <class T>
class SPtr
{
public:
    SPtr(const SPtr& other) throw() : pObject(other.pObject) {}
    T* pObject;
};

namespace Instances {
namespace fl_events {

class Event
{
public:
    virtual void Slot0();
    virtual SPtr<Event> Clone() const;
    char pad[0x60 - 8];
};

class StatusEvent : public Event
{
public:
    virtual SPtr<Event> FUN_14221ec90() const;

    ASString Code;      // 0x60
    ASString Level;     // 0x68
};

// src: PC_PDB_2019 0x14221ec90
SPtr<Event> StatusEvent::FUN_14221ec90() const
{
    SPtr<Event> result = Event::Clone();
    StatusEvent* clone = static_cast<StatusEvent*>(result.pObject);
    clone->Code = Code;
    clone->Level = Level;
    return result;
}

}
}
}
}
}
}   // namespace f4m_14221ec90

// @f4 0x14221ed00
namespace f4m_14221ed00 {
namespace Scaleform { namespace GFx {

struct ASStringNode
{
    char unk00[0x18];
    int RefCount;
    void ReleaseNode();
};

class ASString
{
public:
    ASStringNode* pNode;
    ASString& operator=(const ASString& src)
    {
        ASStringNode* n = src.pNode;
        ++n->RefCount;
        ASStringNode* old = pNode;
        if (--old->RefCount == 0)
            old->ReleaseNode();
        pNode = n;
        return *this;
    }
};

namespace AS3 {

template <class T> class SPtr
{
public:
    T* pObject;
};

namespace Instances { namespace fl_events {

class Event
{
public:
    virtual void v0();
    char unk08[0x58];
    virtual SPtr<Event> Clone() const;
};

class TextEvent : public Event
{
public:
    ASString Text;
    virtual SPtr<Event> FUN_14221ed00() const;
};

SPtr<Event> TextEvent::FUN_14221ed00() const
{
    SPtr<Event> r = Event::Clone();
    static_cast<TextEvent*>(r.pObject)->Text = Text;
    return r;
}

}}}}}
}   // namespace f4m_14221ed00

// @f4 0x14221ed50
namespace f4m_14221ed50 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class SPtr_Event;
struct TouchEvent;
struct Object4_14221ed50;
struct Object5_14221ed50;
struct Object6_14221ed50;
struct Object7_14221ed50;


class SPtr_Event
{
public:
    SPtr_Event() {}
    TouchEvent* pObject; // +0x0
};

struct TouchEvent
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
    unsigned char m61; // +0x61
    unsigned char m62; // +0x62
    unsigned char m63; // +0x63
    unsigned char m64; // +0x64
    uint8_t pad65[0x3];
    unsigned char m68; // +0x68
    uint8_t pad69[0x7];
    void* m70; // +0x70
    void* m78; // +0x78
    void* m80; // +0x80
    void* m88; // +0x88
    void* m90; // +0x90
    void* m98; // +0x98
    void* ma0; // +0xa0
    int ma8; // +0xa8
    unsigned char mac; // +0xac
    unsigned char mad; // +0xad
    SPtr_Event FUN_14221df10() const;
    SPtr_Event Clone() const;
};

struct Object4_14221ed50
{
    Object5_14221ed50* m0; // +0x0
};

struct Object5_14221ed50
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object6_14221ed50
{
    Object7_14221ed50* m0; // +0x0
};

struct Object7_14221ed50
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void* FUN_1420c6790(void*);

// src: PC_PDB_2019 0x14221ed50 (the base Event::Clone call is still a placeholder)
SPtr_Event TouchEvent::Clone() const
{
    SPtr_Event result = FUN_14221df10();
    TouchEvent* value2 = result.pObject;
    result.pObject->m60 = this->m60;
    value2->m61 = this->m61;
    value2->m62 = this->m62;
    value2->m63 = this->m63;
    value2->m64 = this->m64;
    value2->ma0 = this->ma0;
    Object4_14221ed50* value9 = (Object4_14221ed50*)&this->m68;
    Object6_14221ed50* value10 = (Object6_14221ed50*)&value2->m68;
    if ((void*)&this->m68 != (void*)&value2->m68)
    {
        Object4_14221ed50* sub = (Object4_14221ed50*)&this->m68;
        if (sub->m0 != 0)
        {
            sub->m0->m20 = (sub->m0->m20 + 1) & 0x8fbfffff;
        }
        Object6_14221ed50* sub2 = (Object6_14221ed50*)&value2->m68;
        if (sub2->m0 != 0)
        {
            if ((((unsigned __int64)sub2->m0) & 1) != 0)
            {
                sub2->m0 = (Object7_14221ed50*)((uint8_t*)sub2->m0 - 1);
            }
            else
            {
                if ((sub2->m0->m20 & 0x3fffff) != 0)
                {
                    void* value7 = sub2->m0;
                    sub2->m0->m20 = sub2->m0->m20 - 1;
                    FUN_1420c6790(value7);
                }
            }
        }
        sub2->m0 = (Object7_14221ed50*)sub->m0;
        value9 = sub;
        value10 = sub2;
    }
    value2->m70 = this->m70;
    value2->m78 = this->m78;
    value2->m90 = this->m90;
    value2->m98 = this->m98;
    value2->m80 = this->m80;
    value2->m88 = this->m88;
    value2->ma8 = this->ma8;
    value2->mac = this->mac;
    value2->mad = this->mad;
    return result;
}
}   // namespace f4m_14221ed50

// @f4 0x14221ee90
namespace f4m_14221ee90 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x90];
    void* m90; // +0x90
    void* m98; // +0x98
    uint8_t pada0[0x10];
    void* mb0; // +0xb0
    void* mb8; // +0xb8
    void* mc0; // +0xc0
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x90];
    void* m90; // +0x90
    void* m98; // +0x98
    uint8_t pada0[0x10];
    void* mb0; // +0xb0
    void* mb8; // +0xb8
    void* mc0; // +0xc0
};

void FUN_14221e8d0(void*, void*);

void* FUN_14221ee90(Object* apArg1, Object2* apArg2)
{
    FUN_14221e8d0(apArg1, apArg2);
    Object3* value = apArg2->m0;
    apArg2->m0->m90 = apArg1->m90;
    value->m98 = apArg1->m98;
    value->mb0 = apArg1->mb0;
    value->mb8 = apArg1->mb8;
    value->mc0 = apArg1->mc0;
    return apArg2;
}
}   // namespace f4m_14221ee90

// @f4 0x14221efb0
namespace f4m_14221efb0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object5* m0;
};

struct Object2
{
    uint8_t pad0[0x28];
    Object3* m28;
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* m80;
};

struct Object4
{
    uint8_t pad0[0x380];
    void* m380;
};

struct Object5
{
    uint8_t pad0[0x50];
    unsigned char m50;
    uint8_t pad51[0xb];
    unsigned char m5c;
    uint8_t pad5d[0x3];
    void* m60;
    void* m68;
    void* m70;
    void* m78;
};

struct Object6
{
    uint8_t pad0[0x18];
    void* m18;
    void* m20;
    void* m28;
    void* m30;
};

extern "C" void FUN_142065bd0(void*, void*, void*, void*);
extern "C" void FUN_1420c6890(void*);
extern "C" void FUN_1420c6b30(void*);
extern "C" void FUN_1420d1b30(void*, void*);
extern "C" void FUN_1420dbef0(void*, void*, void*, int, void*);

void* FUN_14221efb0(Object2* apArg1, Object* apArg2, Object6* apArg3, void* apArg4, void* apArg5)
{
    struct { uint32_t m0; uint8_t pad[0x1c]; } tmp_o;
    uint32_t& tmp = tmp_o.m0;
    apArg2->m0 = 0;
    FUN_142065bd0(&tmp, apArg4, apArg3, apArg4);
    FUN_1420dbef0(apArg1->m28->m80, apArg2, apArg1->m28->m80->m380, 1, &tmp);
    FUN_1420d1b30(&apArg2->m0->m50, apArg5);
    apArg2->m0->m5c |= 1;
    apArg2->m0->m5c &= -3;
    apArg2->m0->m78 = apArg3->m18;
    apArg2->m0->m60 = apArg3->m20;
    apArg2->m0->m68 = apArg3->m28;
    apArg2->m0->m70 = apArg3->m30;
    uint32_t value = tmp;
    if ((int)(value & 0x1f) > 9)
    {
        if (((uint8_t)(value >> 9) & 1) != 0)
        {
            FUN_1420c6b30(&tmp);
            return apArg2;
        }
        FUN_1420c6890(&tmp);
    }
    return apArg2;
}
}   // namespace f4m_14221efb0
