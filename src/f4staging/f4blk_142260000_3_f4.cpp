// src/f4staging/f4blk_142260000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142263160
namespace f4m_142263160 {
// src: PC_PDB_2019 0x142263160 (Scaleform::GFx::AS3::Instances::fl_display::BitmapData::setPixel,
// Scaleform/GFx/AS3/Obj/Display/AS3_Obj_Display_All.cpp)
// BitmapData.setPixel(x, y, color): writes one pixel of the drawable image, or throws "invalid BitmapData".

namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int RefCount;
};

class ASString {
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

class Value;

class VM {
public:
    enum ErrorID {
        eInvalidBitmapData = 2015
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);

        int ID;
        ASString Message;
    };

    // VM::ThrowError (not bound to a name yet).
    void FUN_1420d83e0(const Error& e);
};

class Traits {
public:
    char unk00[0x80];
    VM* pVM;    // 80
};

namespace Instances {
namespace fl {
class Object {
public:
    VM& GetVM() const { return *pTraits->pVM; }

    void* vtable;     // 00
    char unk08[0x20];
    Traits* pTraits;  // 28
    char unk30[0x10];
};
}
}

} // namespace AS3
} // namespace GFx

namespace Render {
class Color {
public:
    Color(unsigned raw) : Raw(raw) {}
    Color(const Color& c) : Raw(c.Raw) {}

    unsigned Raw;
};

class DrawableImage {
public:
    void SetPixel(long x, long y, Color c);
};
}

namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_display {

class BitmapData : public fl::Object {
public:
    Render::DrawableImage* getDrawableImageFromBitmapData(BitmapData* data);
    void setPixel(const Value& result, long x, long y, unsigned long color);
};

void BitmapData::setPixel(const Value& result, long x, long y, unsigned long color)
{
    Render::DrawableImage* image = getDrawableImageFromBitmapData(this);
    if (!image) {
        VM& vm = GetVM();
        return vm.FUN_1420d83e0(VM::Error(VM::eInvalidBitmapData, vm));
    }
    image->SetPixel(x, y, Render::Color(color));
}

}
}
}
}
}
}   // namespace f4m_142263160

// @f4 0x142263d30
namespace f4m_142263d30 {
namespace Scaleform
{
class RefCountNTSImpl
{
public:
    void AddRef() const { ++RefCount; }
    void Release() const;
    void* vptr_pad;
    mutable int RefCount;
};

template <class C>
class Ptr
{
public:
    Ptr(const Ptr<C>& src) { if (src.pObject) src.pObject->AddRef(); pObject = src.pObject; }
    ~Ptr() { if (pObject) pObject->Release(); }
    C* GetPtr() const { return pObject; }
    C* pObject;
};

namespace GFx
{
class MovieDef
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual unsigned int GetVersion() const;
};

class DisplayObject
{
public:
    void AddRef() const { ++RefCount; }
    void Release() const { reinterpret_cast<const RefCountNTSImpl*>(this)->Release(); }
    virtual void v000();
    virtual void v008();
    virtual void v010();
    virtual void v018();
    virtual void v020();
    virtual void v028();
    virtual void v030();
    virtual void v038();
    virtual void v040();
    virtual void v048();
    virtual void v050();
    virtual void v058();
    virtual void v060();
    virtual void v068();
    virtual void v070();
    virtual void v078();
    virtual void v080();
    virtual void v088();
    virtual void v090();
    virtual void v098();
    virtual void v0a0();
    virtual void v0a8();
    virtual void v0b0();
    virtual void v0b8();
    virtual void v0c0();
    virtual void v0c8();
    virtual void v0d0();
    virtual void v0d8();
    virtual void v0e0();
    virtual void v0e8();
    virtual void v0f0();
    virtual void v0f8();
    virtual void v100();
    virtual void v108();
    virtual void v110();
    virtual void v118();
    virtual void v120();
    virtual void v128();
    virtual void v130();
    virtual void v138();
    virtual void v140();
    virtual void v148();
    virtual void v150();
    virtual void v158();
    virtual void v160();
    virtual void v168();
    virtual void v170();
    virtual void v178();
    virtual void v180();
    virtual void v188();
    virtual void v190();
    virtual void v198();
    virtual void v1a0();
    virtual void v1a8();
    virtual void v1b0();
    virtual void v1b8();
    virtual void v1c0();
    virtual void v1c8();
    virtual void v1d0();
    virtual void v1d8();
    virtual void v1e0();
    virtual void v1e8();
    virtual void v1f0();
    virtual void v1f8();
    virtual void v200();
    virtual void v208();
    virtual MovieDef* GetResourceMovieDef() const;
    mutable int RefCount;
};

namespace AS3
{
namespace Instances
{
namespace fl_display
{
class DisplayObject
{
public:
    Ptr<GFx::DisplayObject> GetDisplayObjectPtr() const { return pDispObj; }
    uint8_t pad00[0x60];
    Ptr<GFx::DisplayObject> pDispObj;
};

class LoaderInfo
{
public:
    void swfVersionGet(unsigned long& result);
    uint8_t pad00[0x60];
    DisplayObject* Content;
};

// src: PC_PDB_2019 0x142263d30
void LoaderInfo::swfVersionGet(unsigned long& result)
{
    if (Content)
    {
        GFx::DisplayObject* pObj = Content ? Content->GetDisplayObjectPtr().GetPtr() : 0;
        result = pObj->GetResourceMovieDef()->GetVersion();
    }
    else
        result = 0;
}
}
}
}
}
}
}   // namespace f4m_142263d30

// @f4 0x142263f00
namespace f4m_142263f00 {
namespace Scaleform {
namespace GFx {

struct ASStringNode;

extern "C" ASStringNode* FUN_1421abe60(void* manager, const char* text, uint64_t length, uint64_t flags);
extern "C" void FUN_1421aca00(ASStringNode* node);
extern "C" const char DAT_142ed1af0[];

struct ASStringNode
{
    inline void AddRef() { ++*(uint32_t*)((char*)this + 0x18); }
    inline void Release()
    {
        uint32_t* count = (uint32_t*)((char*)this + 0x18);
        if (--*count == 0)
            FUN_1421aca00(this);
    }
};

struct ASString
{
    ASStringNode* node;
    inline ASString(ASStringNode* n) : node(n) { node->AddRef(); }
    inline ~ASString() { node->Release(); }
};

namespace AS3 {

struct Value;

extern "C" void FUN_1420c6790(void* object);

namespace Instances {
namespace fl_events {

struct Event
{
    uint32_t refCount;
};

template <class T>
class SPtr
{
public:
    inline SPtr() : pObject(0) {}
    inline ~SPtr()
    {
        T* object = pObject;
        if (object && (((uint64_t)object) & 1) == 0)
        {
            uint32_t* count = (uint32_t*)((char*)object + 0x20);
            if ((*count & 0x3fffff) != 0)
            {
                --*count;
                FUN_1420c6790(object);
            }
        }
    }
    T* pObject;
};

} // namespace fl_events

namespace fl_display {

class InteractiveObject
{
public:
    fl_events::SPtr<fl_events::Event> FUN_14221f1a0(const ASString& type, bool bubbles, bool cancelable);
    bool FUN_142220b70(fl_events::Event* event, void* target);
    void tabEnabledSet(const AS3::Value& result, bool value);
};

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x142263f00
void Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject::tabEnabledSet(
    const Scaleform::GFx::AS3::Value& result, bool value)
{
    void* obj = *(void**)((char*)this + 0x60);
    if (value)
        *(uint32_t*)((char*)obj + 0xb8) |= 0x60;
    else
    {
        *(uint32_t*)((char*)obj + 0xb8) &= ~0x20u;
        *(uint32_t*)((char*)obj + 0xb8) |= 0x40;
    }

    void* outer = *(void**)((char*)this + 0x28);
    void* holder = *(void**)((char*)outer + 0x80);
    void* stringManager = *(void**)((char*)*(void**)((char*)holder + 0x10) + 0x208);
    Scaleform::GFx::ASStringNode* node =
        Scaleform::GFx::FUN_1421abe60(stringManager, Scaleform::GFx::DAT_142ed1af0, 16, 0);

    Scaleform::GFx::AS3::Instances::fl_events::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> e =
        this->FUN_14221f1a0(Scaleform::GFx::ASString(node), true, false);
    this->FUN_142220b70(e.pObject, *(void**)((char*)this + 0x60));
}
}   // namespace f4m_142263f00

// @f4 0x142263fd0
namespace f4m_142263fd0 {
namespace Scaleform {
namespace GFx {

class DisplayObject {
public:
    char pad00[0xBC];
    short TabIndex;
};

struct ASStringNode {
    char pad00[0x18];
    unsigned int RefCount;

    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, unsigned __int64 length, unsigned long flags);
};

class ASString {
public:
    ASStringNode* pNode;

    ASString(ASStringNode* p) : pNode(p) {
        pNode->AddRef();
    }
    ~ASString() {
        pNode->Release();
    }
};

namespace AS3 {

template <int Stat>
class RefCountBaseGC {
public:
    char pad00[0x20];
    mutable unsigned int RefCount;

private:
    void ReleaseInternal() const;

public:
    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

template <class T>
class SPtr {
public:
    T* pObject;

    ~SPtr() {
        if (pObject && !(reinterpret_cast<unsigned __int64>(pObject) & 1)) {
            pObject->Release();
        }
    }
};

struct VMSub {
    char pad00[0x208];
    ASStringManager* pStringManager;
};

struct VM {
    char pad00[0x10];
    VMSub* pSub;
};

struct Traits {
    char pad00[0x80];
    VM* pVM;
};

namespace Instances {
namespace fl_events {

class Event : public RefCountBaseGC<328> {};

class EventDispatcher {
public:
    char pad00[0x28];
    Traits* pTraits;
    char pad30[0x30];
    GFx::DisplayObject* pDispObj;

    SPtr<Event> CreateEventObject(const ASString& type, bool bubbles, bool cancelable);
    bool Dispatch(Event* evtObj, GFx::DisplayObject* dispObj);

    void tabIndexSet(void* unused, int val);
};

void EventDispatcher::tabIndexSet(void* unused, int val) {
    pDispObj->TabIndex = static_cast<short>(val);
    ASStringManager* sm = pTraits->pVM->pSub->pStringManager;
    SPtr<Event> e = CreateEventObject(
        ASString(sm->CreateConstStringNode("tabIndexChange", 14, 0)),
        true, false);
    Dispatch(e.pObject, pDispObj);
}

}
}
}
}
}
}   // namespace f4m_142263fd0
