// src/f4staging/f4blk_142260000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422612a0
namespace f4m_1422612a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    uint8_t pad0[0x28];
    Object2* __restrict m28; // +0x28
    void FUN_1422612a0(Object3* apArg2);
};

struct Object2
{
    uint8_t pad0[0x80];
    Object6* m80; // +0x80
};

struct Object3
{
    Object5* m0; // +0x0
};

struct Object4
{
    void* m0; // +0x0
};

struct Object5
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object6
{
    uint8_t pad0[0x20];
    Object7* m20; // +0x20
};

struct Object7
{
    virtual void vf0();
    virtual void vf1(int, const char*);
};

Object4* FUN_1420b78a0(void*, void*);
void* FUN_1420c6790(void*);

void Object::FUN_1422612a0(Object3* apArg2)
{
    Object4* __restrict result;
    {
        __int64 tmp;
        auto t2 = this->m28->m80;
        result = (Object4*)(FUN_1420b78a0(t2, &tmp));
    }
    void* __restrict value10 = result->m0;
    if ((void*)result->m0 != (void*)apArg2->m0)
    {
        void* value9 = (&result->m0)[0];
        if (apArg2->m0)
        {
            void* value8;
            if ((((unsigned __int64)apArg2->m0) & 1) != 0)
            {
                void* value3 = result->m0;
                (&apArg2->m0)[0] = (Object5*)((uint8_t*)apArg2->m0 - 1);
                value8 = value3;
            }
            else
            {
                void* value7;
                value7 = result->m0;
                if (0 != (apArg2->m0->m20 & 0x3fffffu))
                {
                    void* __restrict value4 = apArg2->m0;
                    void* value5 = result->m0;
                    auto t1 = apArg2->m0->m20;
                    apArg2->m0->m20 = t1 - 1;
                    FUN_1420c6790(value4);
                    value7 = value5;
                }
                value8 = value7;
            }
            value9 = value8;
        }
        apArg2->m0 = (Object5*)value9;
        value10 = value9;
    }
    this->m28->m80->m20->vf1(2, "The method LoaderInfo::parametersGet() is not implemented\012");
}
}   // namespace f4m_1422612a0

// @f4 0x142261330
namespace f4m_142261330 {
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

class LoaderInfo
{
public:
    void parentAllowsChildGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method LoaderInfo::parentAllowsChildGet() is not implemented"
void LoaderInfo::parentAllowsChildGet(bool&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method LoaderInfo::parentAllowsChildGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142261330

// @f4 0x142261360
namespace f4m_142261360 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_142261380(void*, Object*);

void* FUN_142261360(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_142261380(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142261360

// @f4 0x142261380
namespace f4m_142261380 {
namespace Scaleform
{
template <typename T>
class Ptr
{
public:
    T* pObject;
};

namespace GFx
{
class DisplayObject;

class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase();
    virtual AvmDisplayObjBase* ToAvmDispObj();
};

class DisplayObjectBase
{
public:
    void* vftable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    DisplayObjectBase* pParent;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint32_t unk68;
    uint8_t unk6c;
    uint8_t AvmObjOffset;

    const AvmDisplayObjBase* GetAvmObjImpl() const
    {
        return reinterpret_cast<const AvmDisplayObjBase*>(
            reinterpret_cast<const char*>(this) + static_cast<size_t>(AvmObjOffset) * 4);
    }
};

class DisplayObject : public DisplayObjectBase
{
};

namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void* vftable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t RefCount;
    uint32_t unk24;

    void Release()
    {
        if (RefCount & 0x3fffff)
        {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;
};

template <typename T>
class SPtr
{
public:
    T* pObject;

    T* GetPtr() const
    {
        return ((uintptr_t)pObject & 1) ? (T*)((uintptr_t)pObject - 1) : pObject;
    }

    SPtr<T>& SetPtr(T* p);

    void Release()
    {
        if (pObject)
        {
            if ((uintptr_t)pObject & 1)
            {
                pObject = (T*)((uintptr_t)pObject - 1);
            }
            else
            {
                pObject->Release();
            }
            pObject = 0;
        }
    }
};

class PtrReleaseProxyBase
{
public:
    uint64_t unk00;
};

template <int Stat>
class PtrReleaseProxy : public PtrReleaseProxyBase
{
};

class Traits
{
public:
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
    int32_t TraitsType;
};

namespace Instances
{
namespace fl_events
{
class EventDispatcher : public RefCountBaseGC<328>
{
public:
    Traits* pTraits;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
};
}  // namespace fl_events

namespace fl_display
{
class LoaderInfo;
class DisplayObjectContainer;

class DisplayObject : public fl_events::EventDispatcher
{
public:
    SPtr<LoaderInfo> pLoaderInfo;
    Ptr<GFx::DisplayObject> pDispObj;
    Ptr<PtrReleaseProxy<328> > pReleaseProxy;

    void parentGet(SPtr<DisplayObjectContainer>& result);
};

class DisplayObjectContainer : public DisplayObject
{
};
}  // namespace fl_display
}  // namespace Instances

class AvmDisplayObjBasePad
{
public:
    virtual ~AvmDisplayObjBasePad();
    Instances::fl_display::DisplayObject* pAS3RawPtr;
    SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

class AvmDisplayObj : public AvmDisplayObjBasePad, public GFx::AvmDisplayObjBase
{
public:
    Instances::fl_display::DisplayObject* GetAS3Obj() const
    {
        if (pAS3CollectiblePtr.pObject)
        {
            return pAS3CollectiblePtr.GetPtr();
        }
        return ((uintptr_t)pAS3RawPtr & 1) ? (Instances::fl_display::DisplayObject*)((uintptr_t)pAS3RawPtr - 1) : pAS3RawPtr;
    }
};
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

// src: PC_PDB_2019 0x142261380
void Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::parentGet(
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer>& result)
{
    GFx::DisplayObjectBase* parent = pDispObj.pObject->pParent;
    if (parent)
    {
        AS3::AvmDisplayObj* avmParent = static_cast<AS3::AvmDisplayObj*>(
            const_cast<GFx::AvmDisplayObjBase*>(parent->GetAvmObjImpl())->ToAvmDispObj());
        Instances::fl_display::DisplayObject* as3Parent = avmParent->GetAS3Obj();
        if (as3Parent && as3Parent->pTraits->TraitsType >= 0x18)
        {
            result.SetPtr(static_cast<DisplayObjectContainer*>(as3Parent));
            return;
        }
    }
    result.Release();
}
}   // namespace f4m_142261380

// @f4 0x142261420
namespace f4m_142261420 {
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
namespace fl { class Object; }
namespace fl_display {

class LoaderInfo
{
public:
    void parentSandboxBridgeGet(SPtr<fl::Object>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method LoaderInfo::parentSandboxBridgeGet() is not implemented"
void LoaderInfo::parentSandboxBridgeGet(SPtr<fl::Object>&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method LoaderInfo::parentSandboxBridgeGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142261420

// @f4 0x142261450
namespace f4m_142261450 {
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

class LoaderInfo
{
public:
    void parentSandboxBridgeSet(const Value& result, const Value& value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method LoaderInfo::parentSandboxBridgeSet() is not implemented"
void LoaderInfo::parentSandboxBridgeSet(const Value&, const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method LoaderInfo::parentSandboxBridgeSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142261450

// @f4 0x142261b00
namespace f4m_142261b00 {
namespace Scaleform {
namespace GFx {

class ASString
{
public:
    void operator=(const char* text);

    void* pNode;
};

namespace AS3 {

namespace Instances {
namespace fl_display {

class Bitmap
{
public:
    enum { Snapping_Never, Snapping_Always, Snapping_Auto };

    void pixelSnappingGet(ASString& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70;
    uint32_t pixelSnapping;
};

// src: STRING "pixelSnapping" (property getter of the ActionScript class flash.display.Bitmap)
void Bitmap::pixelSnappingGet(ASString& result)
{
    switch (pixelSnapping)
    {
    case Snapping_Never:
        result = "never";
        break;
    case Snapping_Always:
        result = "always";
        break;
    case Snapping_Auto:
        result = "auto";
        break;
    }
}

}
}
}
}
}
}   // namespace f4m_142261b00

// @f4 0x142261b50
namespace f4m_142261b50 {
namespace Scaleform { namespace GFx
{
    class ASStringManager;

    class ASStringNode
    {
    public:
        void AddRef() { RefCount++; }
        void Release()
        {
            if (--RefCount == 0)
                ReleaseNode();
        }

        void ReleaseNode();

        const char*      pData;
        ASStringManager* pManager;
        ASStringNode*    pNextAlloc;
        uint32_t         RefCount;
        uint32_t         HashFlags;
        uint32_t         Size;
    };

    class ASConstString
    {
    protected:
        void AssignNode(ASStringNode* pnode) const
        {
            pnode->AddRef();
            pNode->Release();
            pNode = pnode;
        }

        mutable ASStringNode* pNode;
    };

    class ASString : public ASConstString
    {
    public:
        void operator=(const ASString& src) { AssignNode(src.pNode); }
        const char* ToCStr() const { return pNode->pData; }
    };
} }

namespace Scaleform
{
    template<class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }
        operator bool() const { return pObject != 0; }

        C* pObject;
    };

    namespace Render
    {
        class TreeNode;
    }

    namespace GFx
    {
        class DisplayObject
        {
        public:
            virtual ~DisplayObject();
        };

        namespace AS3
        {
            class Value;

            template<class T>
            class SPtr
            {
            public:
                T* pObject;
            };

            class AvmBitmap : public GFx::DisplayObject
            {
            public:
                Render::TreeNode* RecreateRenderNode() const;
            };

            namespace Instances { namespace fl_display
            {
                class BitmapData;

                class DisplayObject
                {
                public:
                    virtual ~DisplayObject();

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
                    Ptr<GFx::DisplayObject> pDispObj;
                    uint64_t                unk68;
                };

                class Bitmap : public DisplayObject
                {
                public:
                    enum PixelSnappingType
                    {
                        PixelSnapping_Never,
                        PixelSnapping_Always,
                        PixelSnapping_Auto
                    };

                    void pixelSnappingSet(const Value& result, const ASString& value);

                protected:
                    PixelSnappingType String2PixelSnapping(const char* str);

                    SPtr<BitmapData>  pBitmapData;
                    PixelSnappingType PixelSnapping;
                    bool              Smoothing;
                };

                // src: PC_PDB_2019 0x142261b50
                void Bitmap::pixelSnappingSet(const Value& result, const ASString& value)
                {
                    PixelSnapping = String2PixelSnapping(value.ToCStr());
                    if (pDispObj)
                    {
                        AvmBitmap* avmBmp = static_cast<AvmBitmap*>(pDispObj.GetPtr());
                        avmBmp->RecreateRenderNode();
                    }
                }
            } }
        }
    }
}
}   // namespace f4m_142261b50

// @f4 0x142261b80
namespace f4m_142261b80 {
struct Target_142261b80;
struct Operations_142261b80 { void* preceding[114]; void (*set)(Target_142261b80*, unsigned); };
struct Target_142261b80 { Operations_142261b80* operations; };
struct Binding_142261b80 { unsigned char unknown[0x60]; Target_142261b80* target; };

void FUN_142261b80(Binding_142261b80* self)
{
    self->target->operations->set(self->target, 0);
}
}   // namespace f4m_142261b80

// @f4 0x142261b90
namespace f4m_142261b90 {
struct SubObject_142261b90
{
    virtual void unk00() = 0;    
    virtual void unk08() = 0;    
    virtual void unk10() = 0;    
    virtual void unk18() = 0;    
    virtual void unk20() = 0;    
    virtual void unk28() = 0;    
    virtual void unk30() = 0;    
    virtual void unk38() = 0;    
    virtual void unk40() = 0;    
    virtual void unk48() = 0;    
    virtual void unk50() = 0;    
    virtual void unk58() = 0;    
    virtual void unk60() = 0;    
    virtual void unk68() = 0;    
    virtual void unk70() = 0;    
    virtual void unk78() = 0;    
    virtual void unk80() = 0;    
    virtual void unk88() = 0;    
    virtual void unk90() = 0;    
    virtual void unk98() = 0;    
    virtual void unka0() = 0;    
    virtual void unka8() = 0;    
    virtual void unkb0() = 0;    
    virtual void unkb8() = 0;    
    virtual void unkc0() = 0;    
    virtual void unkc8() = 0;    
    virtual void unkd0() = 0;    
    virtual void unkd8() = 0;    
    virtual void unke0() = 0;    
    virtual void unke8() = 0;    
    virtual void unkf0() = 0;    
    virtual void unkf8() = 0;    
    virtual void unk100() = 0;   
    virtual void unk108() = 0;   
    virtual void unk110() = 0;   
    virtual void unk118() = 0;   
    virtual void unk120() = 0;   
    virtual void unk128() = 0;   
    virtual void unk130() = 0;   
    virtual void unk138() = 0;   
    virtual void unk140() = 0;   
    virtual void unk148() = 0;   
    virtual void unk150() = 0;   
    virtual void unk158() = 0;   
    virtual void unk160() = 0;   
    virtual void unk168() = 0;   
    virtual void unk170() = 0;   
    virtual void unk178() = 0;   
    virtual void unk180() = 0;   
    virtual void unk188() = 0;   
    virtual void unk190() = 0;   
    virtual void unk198() = 0;   
    virtual void unk1a0() = 0;   
    virtual void unk1a8() = 0;   
    virtual void unk1b0() = 0;   
    virtual void unk1b8() = 0;   
    virtual void unk1c0() = 0;   
    virtual void unk1c8() = 0;   
    virtual void unk1d0() = 0;   
    virtual void unk1d8() = 0;   
    virtual void unk1e0() = 0;   
    virtual void unk1e8() = 0;   
    virtual void unk1f0() = 0;   
    virtual void unk1f8() = 0;   
    virtual void unk200() = 0;   
    virtual void unk208() = 0;   
    virtual void unk210() = 0;   
    virtual void unk218() = 0;   
    virtual void unk220() = 0;   
    virtual void unk228() = 0;   
    virtual void unk230() = 0;   
    virtual void unk238() = 0;   
    virtual void unk240() = 0;   
    virtual void unk248() = 0;   
    virtual void unk250() = 0;   
    virtual void unk258() = 0;   
    virtual void unk260() = 0;   
    virtual void unk268() = 0;   
    virtual void unk270() = 0;   
    virtual void unk278() = 0;   
    virtual void unk280() = 0;   
    virtual void unk288() = 0;   
    virtual void unk290() = 0;   
    virtual void unk298() = 0;   
    virtual void unk2a0() = 0;   
    virtual void unk2a8() = 0;   
    virtual void unk2b0() = 0;   
    virtual void unk2b8() = 0;   
    virtual void unk2c0() = 0;   
    virtual void unk2c8() = 0;   
    virtual void unk2d0() = 0;   
    virtual void unk2d8() = 0;   
    virtual void unk2e0() = 0;   
    virtual void unk2e8() = 0;   
    virtual void unk2f0() = 0;   
    virtual void unk2f8() = 0;   
    virtual void unk300() = 0;   
    virtual void unk308() = 0;   
    virtual void unk310() = 0;   
    virtual void unk318() = 0;   
    virtual void unk320() = 0;   
    virtual void unk328() = 0;   
    virtual void unk330() = 0;   
    virtual void unk338() = 0;   
    virtual void unk340() = 0;   
    virtual void unk348() = 0;   
    virtual void unk350() = 0;   
    virtual int unk358() = 0;    
    virtual void unk360() = 0;   
    virtual void unk368() = 0;   
    virtual void unk370(uint32_t index) = 0;  
    virtual void unk378() = 0;   
    virtual void unk380() = 0;   
    virtual void unk388() = 0;   
    virtual void unk390(uint32_t count) = 0;  
};

struct Outer_142261b90
{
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
    SubObject_142261b90* subObject;  
};

void FUN_142261b90(Outer_142261b90* self)
{
    SubObject_142261b90* sub = self->subObject;
    int count = sub->unk358();
    if (count > 0)
        sub->unk370((uint32_t)(count - 1));
    sub->unk390(1);
}
}   // namespace f4m_142261b90

// @f4 0x142261be0
namespace f4m_142261be0 {
namespace Scaleform {
typedef size_t UPInt;

// Scaleform's reference-counting smart pointer.  src: PC_PDB_2019 (class name)
template <class C>
class Ptr {
public:
    C* operator->() const { return pObject; }
    C* GetPtr() const { return pObject; }

    C* pObject;
};

namespace GFx {
    // A scene of a movie: name, then its first frame and frame count (0x38 bytes).  src: PC_PDB_2019 (class name)
    struct SceneInfo {
        uint8_t unk00[0x10];
        unsigned Offset;
        unsigned NumFrames;
        uint8_t unk18[0x38 - 0x18];
    };

    // src: PC_PDB_2019 (class and member names)
    class MovieDataDef {
    public:
        class LoadTaskData;
    };

    // MovieDataDef::LoadTaskData::GetScenes (bound in the shared symbol map)
    const SceneInfo* FUN_1421fb720(const MovieDataDef::LoadTaskData* data, UPInt* pcount);

    // The movie definition data chain a sprite reaches its scenes through.  Reasoned layout.
    struct MovieDataDefData {
        uint8_t unk00[0x40];
        Ptr<MovieDataDef::LoadTaskData> pData;
    };
    struct MovieDefImpl {
        MovieDataDefData* GetDataDef() const { return pDataDef.GetPtr(); }

        uint8_t unk00[0x18];
        Ptr<MovieDataDefData> pDataDef;
    };
    struct DefImpl {
        uint8_t unk00[0x38];
        MovieDefImpl* pDefImpl;
    };

    // The movie root's ActionScript side.  src: PC_PDB_2019 (class name)
    class ASMovieRootBase {
    public:
        virtual void vf000();
        virtual void vf008();
        virtual void vf010();
        virtual void vf018();
        virtual int GetAVMVersion() const;
    };

    // src: PC_PDB_2019 (class name).  Virtual slots this unit does not call are placeholders.
    class Sprite {
    public:
        virtual void vf000();
        virtual void vf008();
        virtual void vf010();
        virtual void vf018();
        virtual void vf020();
        virtual void vf028();
        virtual void vf030();
        virtual void vf038();
        virtual void vf040();
        virtual void vf048();
        virtual void vf050();
        virtual void vf058();
        virtual void vf060();
        virtual void vf068();
        virtual void vf070();
        virtual void vf078();
        virtual void vf080();
        virtual void vf088();
        virtual void vf090();
        virtual void vf098();
        virtual void vf0A0();
        virtual void vf0A8();
        virtual void vf0B0();
        virtual void vf0B8();
        virtual void vf0C0();
        virtual void vf0C8();
        virtual void vf0D0();
        virtual void vf0D8();
        virtual void vf0E0();
        virtual void vf0E8();
        virtual void vf0F0();
        virtual void vf0F8();
        virtual void vf100();
        virtual void vf108();
        virtual void vf110();
        virtual void vf118();
        virtual void vf120();
        virtual void vf128();
        virtual void vf130();
        virtual void vf138();
        virtual void vf140();
        virtual void vf148();
        virtual void vf150();
        virtual void vf158();
        virtual void vf160();
        virtual void vf168();
        virtual void vf170();
        virtual void vf178();
        virtual void vf180();
        virtual void vf188();
        virtual void vf190();
        virtual void vf198();
        virtual void vf1A0();
        virtual void vf1A8();
        virtual void vf1B0();
        virtual void vf1B8();
        virtual void vf1C0();
        virtual void vf1C8();
        virtual void vf1D0();
        virtual void vf1D8();
        virtual void vf1E0();
        virtual void vf1E8();
        virtual void vf1F0();
        virtual void vf1F8();
        virtual void vf200();
        virtual void vf208();
        virtual DefImpl* GetResourceMovieDef() const;
        virtual void vf218();
        virtual void vf220();
        virtual void vf228();
        virtual void vf230();
        virtual void vf238();
        virtual void vf240();
        virtual void vf248();
        virtual void vf250();
        virtual void vf258();
        virtual void vf260();
        virtual void vf268();
        virtual void vf270();
        virtual void vf278();
        virtual void vf280();
        virtual void vf288();
        virtual void vf290();
        virtual void vf298();
        virtual void vf2A0();
        virtual void vf2A8();
        virtual void vf2B0();
        virtual void vf2B8();
        virtual void vf2C0();
        virtual void vf2C8();
        virtual void vf2D0();
        virtual void vf2D8();
        virtual void vf2E0();
        virtual void vf2E8();
        virtual void vf2F0();
        virtual void vf2F8();
        virtual void vf300();
        virtual void vf308();
        virtual void vf310();
        virtual void vf318();
        virtual void vf320();
        virtual void vf328();
        virtual void vf330();
        virtual void vf338();
        virtual void vf340();
        virtual void vf348();
        virtual void vf350();
        virtual unsigned GetCurrentFrame() const;
        virtual void vf360();
        virtual void vf368();
        virtual void GotoFrame(unsigned targetFrameNumber);
        virtual void vf378();
        virtual void vf380();
        virtual void vf388();
        virtual void SetPlayState(int s);

        uint8_t unk008[0x110 - 0x08];
        ASMovieRootBase* pASRoot;
    };

    namespace AS3 {
        class Value;

        namespace Instances {
            namespace fl_display {
                // src: PC_PDB_2019 (class name and member)
                class MovieClip {
                public:
                    void prevScene(const Value& result);

                    uint8_t unk00[0x60];
                    Sprite* pDispObj;
                };
            }
        }
    }
}
}

// src: PC_PDB_2019 0x142261be0
void Scaleform::GFx::AS3::Instances::fl_display::MovieClip::prevScene(const Value& result)
{
    Sprite* sprite = pDispObj;
    if (sprite->pASRoot->GetAVMVersion() == 2) {
        UPInt cnt = 0;
        const SceneInfo* scenes = FUN_1421fb720(sprite->GetResourceMovieDef()->pDefImpl->GetDataDef()->pData.GetPtr(), &cnt);
        const unsigned curFrame = sprite->GetCurrentFrame();
        for (UPInt i = 0; i < cnt; ++i) {
            if (curFrame >= scenes[i].Offset && curFrame < scenes[i].Offset + scenes[i].NumFrames && i > 0) {
                sprite->GotoFrame(scenes[i - 1].Offset);
                sprite->SetPlayState(0);
            }
        }
    }
}
}   // namespace f4m_142261be0

// @f4 0x142261cb0
namespace f4m_142261cb0 {
namespace Scaleform {
namespace GFx {

class ASString;

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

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
    void qualityGet(ASString& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::qualityGet() is not implemented"
void Stage::qualityGet(ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::qualityGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142261cb0

// @f4 0x142261ce0
namespace f4m_142261ce0 {
namespace Scaleform {
namespace GFx {

class ASString;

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
    void qualitySet(const Value& result, const ASString& value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::qualitySet() is not implemented"
void Stage::qualitySet(const Value&, const ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::qualitySet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142261ce0

// @f4 0x142261d10
namespace f4m_142261d10 {
void FUN_1422a5ff0(void*, void*);

int FUN_142261d10(void* apArg1)
{
    int tmp;
    FUN_1422a5ff0(apArg1, &tmp);
    return tmp;
}
}   // namespace f4m_142261d10

// @f4 0x142261d30
namespace f4m_142261d30 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_142261d50(void*, Object*);

void* FUN_142261d30(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_142261d50(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142261d30

// @f4 0x142261fe0
namespace f4m_142261fe0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_142262000(void*, Object*);

void* FUN_142261fe0(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_142262000(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142261fe0
