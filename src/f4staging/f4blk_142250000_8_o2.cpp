// src/f4staging/f4blk_142250000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142258110
namespace f4m_142258110 {
struct RefCounted_142258110
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;  
};

struct Holder_142258110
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
    uint64_t unk60;
    uint64_t unk68;
    RefCounted_142258110* ptr;  
};

void FUN_1420c6790(RefCounted_142258110* object);

void FUN_142258110(Holder_142258110* holder, RefCounted_142258110** target)
{
    RefCounted_142258110* const* slot = &holder->ptr;
    if (slot == target)
        return;

    RefCounted_142258110* old = holder->ptr;
    if (old != 0)
        old->flags = (old->flags + 1) & 0x8fbfffff;

    RefCounted_142258110* incoming = *target;
    if (incoming != 0)
    {
        if ((uintptr_t)incoming & 1)
        {
            *target = (RefCounted_142258110*)((uintptr_t)incoming - 1);
        }
        else if ((incoming->flags & 0x3fffff) != 0)
        {
            incoming->flags = incoming->flags - 1;
            FUN_1420c6790(incoming);
        }
    }

    *target = holder->ptr;
}
}   // namespace f4m_142258110

// @f4 0x142258190
namespace f4m_142258190 {
namespace Scaleform {
namespace GFx {

struct ASStringNode
{
    void ReleaseNode() throw();
    char pad[0x18];
    int RefCount;       // 0x18
};

namespace AS3 {

class Traits
{
public:
    char pad[0x70];
    uint8_t TraitsFlags;        // 0x70
};

class Value
{
public:
    uint32_t Flags;             // 0x00
    char pad04[0x0c];
    void* pObject;              // 0x10
    char pad18[8];
    bool IsObject() const { uint32_t kind = Flags & 0x1f; return kind >= 12 && kind <= 15; }
};

template <class T>
class SPtr
{
public:
    SPtr& SetPtr(T* p) throw();
    T* pObject;
};

class VM
{
public:
    enum ErrorID { eNullPointerError = 0x40a };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw() { ASStringNode* node = Message; if (--node->RefCount == 0) node->ReleaseNode(); }
        ErrorID Id;                 // 0x00
        ASStringNode* Message;      // 0x08
    };

    Traits& GetValueTraits(const Value& value) const throw();
    void ThrowUninitializedError(const Error& err) throw();
};

struct VMHolder
{
    char pad[0x80];
    VM* vm;                         // 0x80
};

namespace Instances {
namespace fl {
class Object
{
public:
    char pad00[0x28];
    VMHolder* pTraits;              // 0x28
    VM& GetVM() { return *pTraits->vm; }
};
}

namespace fl_display {

class DisplayObject : public fl::Object
{
public:
    char pad30[0x70 - 0x30];
};

class InteractiveObject : public DisplayObject
{
public:
    void contextMenuSet(const Value& result, const Value& value);
    SPtr<fl::Object> pContextMenu;      // 0x70
};

// src: PC_PDB_2019 0x142258190
void InteractiveObject::contextMenuSet(const Value& result, const Value& value)
{
    if (value.IsObject())
    {
        Traits& traits = GetVM().GetValueTraits(value);
        if ((uint8_t)(~(traits.TraitsFlags >> 5) & 1))
        {
            pContextMenu.SetPtr((fl::Object*)value.pObject);
            return;
        }
    }
    VM& vm = GetVM();
    vm.ThrowUninitializedError(VM::Error(VM::eNullPointerError, vm));
}

}
}
}
}
}
}   // namespace f4m_142258190

// @f4 0x1422585e0
namespace f4m_1422585e0 {
// src: PC_PDB_2019 0x1422585e0 (function name, class names)
// src: PDB 1.10.155 (member names, parameter names, layouts, SPtr's member and operator->)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Value;

            namespace Instances
            {
                namespace fl_vec
                {
                    class Vector_double
                    {
                    public:
                        // src: PC_PDB_2019 0x142253fe0
                        void PushBack(double);
                    };

                    class Vector_int
                    {
                    public:
                        // src: PC_PDB_2019 0x142254070
                        void PushBack(long);
                    };
                }
            }

            template <class> class SPtr;

            template <>
            class SPtr<Instances::fl_vec::Vector_int>
            {
            public:
                Instances::fl_vec::Vector_int* operator->() const { return pObject; }

                Instances::fl_vec::Vector_int* pObject;
            };

            template <>
            class SPtr<Instances::fl_vec::Vector_double>
            {
            public:
                Instances::fl_vec::Vector_double* operator->() const { return pObject; }

                Instances::fl_vec::Vector_double* pObject;
            };

            namespace Instances
            {
                namespace fl_display
                {
                    class GraphicsPath
                    {
                    public:
                        void cubicCurveTo(const Value& result, double controlX1, double controlY1, double controlX2,
                                          double controlY2, double anchorX, double anchorY);

                        uint8_t unknown000[0x40];
                        SPtr<fl_vec::Vector_int> commands;
                        SPtr<fl_vec::Vector_double> data;
                    };

                    void GraphicsPath::cubicCurveTo(const Value& result, double controlX1, double controlY1,
                                                    double controlX2, double controlY2, double anchorX, double anchorY)
                    {
                        commands->PushBack(6);
                        data->PushBack(controlX1);
                        data->PushBack(controlX2);
                        data->PushBack(controlY1);
                        data->PushBack(controlY2);
                        data->PushBack(anchorX);
                        data->PushBack(anchorY);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1422585e0

// @f4 0x142258670
namespace f4m_142258670 {
struct CounterSource_142258670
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
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320();
    virtual void unk328();
    virtual void unk330();
    virtual void unk338();
    virtual void unk340();
    virtual void unk348();
    virtual void unk350();
    virtual int unk358();
};

struct Holder_142258670
{
    char unk00[0x60];
    CounterSource_142258670* source;
};

void FUN_142258670(Holder_142258670* holder, int* out)
{
    CounterSource_142258670* source = holder->source;
    if (source == 0)
    {
        *out = 0;
        return;
    }
    *out = source->unk358() + 1;
}
}   // namespace f4m_142258670

// @f4 0x1422586a0
namespace f4m_1422586a0 {
namespace Scaleform {
namespace GFx {

class ASStringManager;
class ASString;

// A reference-counted string node. The character data pointer carries flags in
// its low two bits; the text itself follows the string block header.
struct ASStringNode
{
    char* pData;                  // +0x00: character data (low 2 bits are flags)
    ASStringManager* pManager;    // +0x08: manager that owns this node
    uint8_t pad10[0x8];           // +0x10
    int RefCount;                 // +0x18

    void AddRef()
    {
        ++RefCount;
    }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* GetText() const
    {
        return (const char*)(((uintptr_t)pData & ~(uintptr_t)3) + 0xc);
    }
};

// The string manager keeps the shared empty string node inside itself.
class ASStringManager
{
public:
    uint8_t pad0[0x68];           // +0x00
    ASStringNode EmptyNode;       // +0x68: shared empty string node

    ASStringNode* CreateStringNode(const char* ptext);
};

// A counted string reference.
class ASString
{
public:
    ASStringNode* pNode;
};

// The AS3 instance's owner block; the AS3 state hangs off +0x80.
struct AS3OwnerBlock
{
    uint8_t pad0[0x80];
    void* pState;                 // +0x80
};

// AS3 state; the block holding the string manager is at +0x10.
struct AS3State
{
    uint8_t pad0[0x10];
    void* pStringBlock;           // +0x10
};

struct AS3StringBlock
{
    uint8_t pad0[0x208];
    ASStringManager* pStringManager;   // +0x208
};

// The display object whose current frame the label belongs to.
struct DisplayObject
{
    void** vtable;
    uint8_t pad8[0x108];
    void* pFrameState;            // +0x110
};

struct FrameState
{
    void** vtable;
};

namespace AS3 {
namespace Instances {
namespace fl_display {

class MovieClip
{
public:
    uint8_t pad0[0x28];
    AS3OwnerBlock* m28;           // +0x28
    uint8_t pad30[0x30];
    DisplayObject* m60;           // +0x60

    void currentFrameLabelGet(ASString& result);
};

// src: PC_PDB_2019 0x1422586a0
void MovieClip::currentFrameLabelGet(ASString& result)
{
    AS3OwnerBlock* pOwner = this->m28;
    DisplayObject* pDisplay = this->m60;
    void* pState = pOwner->pState;

    int frame = ((int (*)(DisplayObject*))pDisplay->vtable[0x358 / 8])(pDisplay);

    FrameState* pFrameState = (FrameState*)pDisplay->pFrameState;
    int exactFr;
    ASStringNode* pLabel = ((ASStringNode* (*)(FrameState*, int, int*))
        pFrameState->vtable[0x70 / 8])(pFrameState, frame, &exactFr);

    if (pLabel != 0 && frame == exactFr)
    {
        const char* pText = (const char*)(((uintptr_t)pLabel->pData & ~(uintptr_t)3) + 0xc);
        AS3State* pStateObj = (AS3State*)pState;
        void* pStringBlock = pStateObj->pStringBlock;
        ASStringManager* pManager = ((AS3StringBlock*)pStringBlock)->pStringManager;
        ASStringNode* pNew = pManager->CreateStringNode(pText);

        // References for the temporary string and for result; the temporary's
        // reference is dropped again below.
        pNew->RefCount += 2;

        ASStringNode* pOld = result.pNode;
        pOld->Release();

        result.pNode = pNew;

        pNew->Release();
    }
    else
    {
        ASStringNode* pOld = result.pNode;
        ASStringNode* pNew = (ASStringNode*)((char*)pOld->pManager + 0x68);
        pNew->AddRef();

        pOld = result.pNode;
        pOld->Release();

        result.pNode = pNew;
    }
}

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422586a0

// @f4 0x142258770
namespace f4m_142258770 {
struct ASStringNode {
    const char* pData;
    uint8_t* pBase;
    uint8_t pad10[0x8];
    int refCount;
};

struct ASString {
    ASStringNode* pNode;
};

struct ObjX {
    uint8_t pad0[0x10];
    void* m10;
};

struct ObjY {
    uint8_t pad0[0x208];
    void* m208;
};

struct Obj28 {
    uint8_t pad0[0x80];
    void* m80;
};

struct Obj60 {
    void** vtable;
    uint8_t pad8[0x108];
    void* m110;
};

struct Obj110 {
    void** vtable;
};

struct MovieClip {
    uint8_t pad0[0x28];
    Obj28* m28;
    uint8_t pad30[0x30];
    Obj60* m60;

    void currentLabelGet(ASString& result);
};

ASStringNode* FUN_1421abf60(void* manager, const char* text);
void FUN_1421aca00(ASStringNode* node);

// src: PC_PDB_2019 0x142258770
void MovieClip::currentLabelGet(ASString& result)
{
    Obj28* pdef = this->m28;
    Obj60* pmc = this->m60;
    void* pimpl = pdef->m80;

    int fr = ((int (*)(Obj60*))pmc->vtable[0x358 / 8])(pmc);

    Obj110* pframe = (Obj110*)pmc->m110;
    ASStringNode* pnode = ((ASStringNode* (*)(Obj110*, int, int*))pframe->vtable[0x70 / 8])(pframe, fr, &fr);

    if (pnode != nullptr)
    {
        const char* ptext = pnode->pData;
        ObjY* pholder = (ObjY*)((ObjX*)pimpl)->m10;
        void* mgr = pholder->m208;
        ASStringNode* pnew = FUN_1421abf60(mgr, (const char*)(((uintptr_t)ptext) & ~3ULL) + 0xc);
        pnew->refCount += 2;

        ASStringNode* pold = result.pNode;
        if (--pold->refCount == 0)
            FUN_1421aca00(pold);

        result.pNode = pnew;

        if (--pnew->refCount == 0)
            FUN_1421aca00(pnew);
    }
    else
    {
        ASStringNode* pempty = (ASStringNode*)((uint8_t*)result.pNode->pBase + 0x68);
        pempty->refCount++;

        ASStringNode* pold = result.pNode;
        if (--pold->refCount == 0)
            FUN_1421aca00(pold);

        result.pNode = pempty;
    }
}
}   // namespace f4m_142258770

// @f4 0x142258840
namespace f4m_142258840 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_142258860(void*, Object*);

void* FUN_142258840(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_142258860(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142258840

// @f4 0x142258860
namespace f4m_142258860 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0;
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20;
};

struct Object3
{
    uint8_t pad0[0x20];
    int m20;
};

extern "C" void FUN_1420c6790(void*);
extern "C" void FUN_142258920(void*, void*);
extern "C" void FUN_14225f300(void*, void*);

void FUN_142258860(void* apArg1, Object* apArg2)
{
    Object3* scene = 0;
    FUN_142258920(apArg1, &scene);
    if (scene != 0)
    {
        FUN_14225f300(scene, apArg2);
    }
    else
    {
        if (apArg2->m0 == 0)
        {
            return;
        }
        if ((((unsigned __int64)apArg2->m0) & 1) != 0)
        {
            apArg2->m0 = (Object2*)((uint8_t*)apArg2->m0 - 1);
        }
        else
        {
            if ((apArg2->m0->m20 & 0x3fffff) != 0)
            {
                void* value4 = apArg2->m0;
                auto t1 = apArg2->m0->m20;
                apArg2->m0->m20 = t1 - 1;
                FUN_1420c6790(value4);
            }
        }
        apArg2->m0 = 0;
    }
    if (scene != 0 && (((unsigned __int64)scene) & 1) == 0 && (scene->m20 & 0x3fffff) != 0)
    {
        void* value8 = scene;
        scene->m20 = scene->m20 - 1;
        FUN_1420c6790(value8);
    }
}
}   // namespace f4m_142258860

// @f4 0x142258900
namespace f4m_142258900 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_142258920(void*, Object*);

void* FUN_142258900(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_142258920(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142258900

// @f4 0x142258920
namespace f4m_142258920 {
struct SceneInfo;

extern const char DAT_142ede080[]; // "flash.display.Scene"
extern void* FUN_1420a2ef0(void* vm, const void* name, void* domain);
extern void FUN_1420c6790(void* object);
extern void FUN_1420dbef0(void* vm, void* result, void* cls, unsigned int flags, const void* args);
extern void FUN_14210ecb0(void* obj);
extern SceneInfo* FUN_1421fb720(void* loadData, unsigned __int64* cnt);

// src: PDB 1.10.155 Scaleform::GFx::AS3::SPtr
template <class T>
struct SPtr
{
    T* pObject;
};

struct DisplayObject;
struct ScrollRectInfo;

// src: PDB 1.10.155 Scaleform::GFx::DisplayObject vtable slots used here
struct DisplayObjectVtbl
{
    char pad00[0x210];
    DisplayObject* (__fastcall* GetMovie)(DisplayObject* self); // +0x210
    char pad218[0x140];
    unsigned int (__fastcall* GetFrame)(DisplayObject* self);   // +0x358
};

// src: PDB 1.10.155 Scaleform::GFx::DisplayObject::ScrollRectInfo
struct ScrollRectInfoVtbl
{
    char pad00[0x20];
    unsigned int (__fastcall* GetKind)(ScrollRectInfo* self); // +0x20
};
struct ScrollRectInfo
{
    ScrollRectInfoVtbl* vftable;
};

// src: PDB 1.10.155 Scaleform::GFx::DisplayObject
struct DisplayObject
{
    DisplayObjectVtbl* vftable; // +0x00
    unsigned int RefCount;      // +0x08
    char pad0c[0x104];
    ScrollRectInfo* pScrollRect; // +0x110
};

// src: PDB 1.10.155 Scaleform::GFx::MovieDataDef::SceneInfo
struct SceneInfo
{
    char pad00[0x10];
    unsigned int Offset;    // +0x10
    unsigned int NumFrames; // +0x14
    char pad18[0x20];
};

// src: PDB 1.10.155 Scaleform::GFx::AS3::Instances::fl_display::Scene
struct Scene
{
    char pad00[0x20];
    unsigned int RefCount;         // +0x20
    char pad24[0x1c];
    SceneInfo* pSceneInfo;         // +0x40
    DisplayObject* pDisplayObject; // +0x48
};

// src: PDB 1.10.155 Scaleform::GFx::AS3::Traits
struct Traits
{
    char pad00[0x80];
    void* pVM; // +0x80
};

// src: PDB 1.10.155 Scaleform::GFx::AS3::VM
struct VM
{
    char pad00[0x1a0];
    void* CurrentDomain; // +0x1a0
};

// src: PDB 1.10.155 Scaleform::GFx::MovieDataDef::LoadTaskData
struct LoadTaskData {};
struct LoadTaskHolder
{
    char pad00[0x40];
    LoadTaskData* pLoadTaskData; // +0x40
};
struct MovieDefHolder
{
    char pad00[0x18];
    LoadTaskHolder* pHolder; // +0x18
};
struct MovieRoot
{
    char pad00[0x38];
    MovieDefHolder* pDefHolder; // +0x38
};

// src: PDB 1.10.155 Scaleform::GFx::StringDataPtr
struct StringDataPtr
{
    const char* pStr;
    unsigned __int64 Size;
};

// src: PDB 1.10.155 Scaleform::GFx::AS3::Instances::fl_display::MovieClip
struct MovieClip
{
    char pad00[0x28];
    Traits* pTraits;      // +0x28
    char pad30[0x30];
    DisplayObject* pDispObj; // +0x60
};

// FUN_142258920: MovieClip::currentSceneGet, reads the scene at the current frame.
// src: PC_PDB_2019 0x142258920
void FUN_142258920(MovieClip* self, SPtr<Scene>& result)
{
    Scene* pObject = result.pObject;
    if (pObject != nullptr)
    {
        if ((reinterpret_cast<unsigned __int64>(pObject) & 1) != 0)
        {
            result.pObject = reinterpret_cast<Scene*>(reinterpret_cast<char*>(pObject) - 1);
        }
        else
        {
            unsigned int refCount = pObject->RefCount;
            if ((refCount & 0x3FFFFF) != 0)
            {
                pObject->RefCount = refCount - 1;
                FUN_1420c6790(pObject);
            }
        }
        result.pObject = nullptr;
    }

    unsigned __int64 cnt;
    DisplayObject* dispObj = self->pDispObj;
    Traits* traits = self->pTraits;
    VM* vm = (VM*)traits->pVM;
    ScrollRectInfo* scrollRect = dispObj->pScrollRect;

    if (scrollRect->vftable->GetKind(scrollRect) == 2)
    {
        unsigned int frame = dispObj->vftable->GetFrame(dispObj);
        DisplayObjectVtbl* movieVtbl = dispObj->vftable;
        cnt = 0;
        MovieRoot* movie = (MovieRoot*)movieVtbl->GetMovie(dispObj);
        void* loadData = movie->pDefHolder->pHolder->pLoadTaskData;
        SceneInfo* scenes = FUN_1421fb720(loadData, &cnt);
        unsigned __int64 index = 0;
        if (cnt != 0)
        {
            unsigned int* pOffset = &scenes->Offset;
            while (frame < pOffset[0] || frame >= pOffset[0] + pOffset[1])
            {
                ++index;
                pOffset += 14;
                if (index >= cnt)
                    goto after_search;
            }
            Traits* foundTraits = self->pTraits;
            StringDataPtr gname;
            gname.pStr = DAT_142ede080;
            gname.Size = 19;
            VM* vmForClass = (VM*)foundTraits->pVM;
            void* cls = FUN_1420a2ef0(vmForClass, &gname, vmForClass->CurrentDomain);
            FUN_1420dbef0(vm, &result, cls, 0, nullptr);
            result.pObject->pSceneInfo = &scenes[index];
        }
    }
after_search:

    if (result.pObject == nullptr)
    {
        StringDataPtr gname;
        gname.pStr = DAT_142ede080;
        gname.Size = 19;
        VM* vm2 = (VM*)self->pTraits->pVM;
        void* cls = FUN_1420a2ef0(vm2, &gname, vm2->CurrentDomain);
        SPtr<Scene>* tmp = reinterpret_cast<SPtr<Scene>*>(&cnt);
        tmp->pObject = nullptr;
        FUN_1420dbef0(vm2, tmp, cls, 0, nullptr);
        DisplayObject* newDisp = self->pDispObj;
        Scene* newScene = tmp->pObject;
        if (newDisp != nullptr)
            ++newDisp->RefCount;
        void* oldDisp = newScene->pDisplayObject;
        if (oldDisp != nullptr)
            FUN_14210ecb0(oldDisp);
        newScene->pDisplayObject = newDisp;

        Scene* v25 = tmp->pObject;
        if (tmp != &result)
        {
            if (v25 != nullptr)
            {
                ++v25->RefCount;
                v25->RefCount &= 0x8FBFFFFF;
            }
            Scene* oldResult = result.pObject;
            if (oldResult != nullptr)
            {
                if ((reinterpret_cast<unsigned __int64>(oldResult) & 1) != 0)
                {
                    result.pObject = reinterpret_cast<Scene*>(reinterpret_cast<char*>(oldResult) - 1);
                }
                else
                {
                    unsigned int refCount = oldResult->RefCount;
                    if ((refCount & 0x3FFFFF) != 0)
                    {
                        oldResult->RefCount = refCount - 1;
                        FUN_1420c6790(oldResult);
                    }
                }
            }
            v25 = tmp->pObject;
            result.pObject = v25;
        }
        Scene* finalScene = v25;
        if (finalScene != nullptr && (reinterpret_cast<unsigned __int64>(finalScene) & 1) == 0)
        {
            unsigned int refCount = finalScene->RefCount;
            if ((refCount & 0x3FFFFF) != 0)
            {
                finalScene->RefCount = refCount - 1;
                FUN_1420c6790(finalScene);
            }
        }
    }
}
}   // namespace f4m_142258920

// @f4 0x142258b70
namespace f4m_142258b70 {
// src: PC_PDB_2019 0x142258b70 (function name, class names)
// src: PDB 1.10.155 (member names, parameter names, layouts, base class, Ptr's member and operator->)
namespace Scaleform
{
    namespace GFx
    {
        class DisplayObjectBase
        {
        public:
            // src: PC_PDB_2019 0x1421e71b0
            void InvalidateHitResult() const;
        };

        class DisplayObject : public DisplayObjectBase
        {
        };

        class DrawingContext
        {
        public:
            // src: PC_PDB_2019 0x142266710
            void CurveTo(float, float, float, float);
        };
    }

    template <class> class Ptr;

    template <>
    class Ptr<GFx::DrawingContext>
    {
    public:
        GFx::DrawingContext* operator->() const { return pObject; }

        GFx::DrawingContext* pObject;
    };

    namespace GFx
    {
        namespace AS3
        {
            class Value;

            namespace Instances
            {
                namespace fl_display
                {
                    class Graphics
                    {
                    public:
                        void curveTo(const Value& result, double controlX, double controlY, double anchorX,
                                     double anchorY);

                        uint8_t unknown000[0x40];
                        Ptr<DrawingContext> pDrawing;
                        DisplayObject* pDispObj;
                    };

                    void Graphics::curveTo(const Value& result, double controlX, double controlY, double anchorX,
                                           double anchorY)
                    {
                        pDrawing->CurveTo((float)controlX * 20.0f, (float)controlY * 20.0f, (float)anchorX * 20.0f,
                                          (float)anchorY * 20.0f);
                        pDispObj->InvalidateHitResult();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142258b70

// @f4 0x142258be0
namespace f4m_142258be0 {
extern const float DAT_142c5b754;

void FUN_1420ae1d0(void* self);
void FUN_142266710(void* target, float x, float y, float z, float w);
void FUN_1421e71b0(void* target);

struct Object_142258be0 {
    uint8_t unk00[0x40];
    void* field40;
    void* field48;
};

void FUN_142258be0(Object_142258be0* self, double x, double y, double z, double w)
{
    FUN_1420ae1d0(self);

    float scale = DAT_142c5b754;
    float fx = (float)x * scale;
    float fy = (float)y * scale;
    float fz = (float)z * scale;
    float fw = (float)w * scale;

    FUN_142266710(self->field40, fx, fy, fz, fw);
    FUN_1421e71b0(self->field48);
}
}   // namespace f4m_142258be0

// @f4 0x142258c70
namespace f4m_142258c70 {
// src: PC_PDB_2019 0x142258c70 (function name, class names)
// src: PDB 1.10.155 (member names, parameter names, layouts, SPtr's member and operator->)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Value;

            namespace Instances
            {
                namespace fl_vec
                {
                    class Vector_double
                    {
                    public:
                        // src: PC_PDB_2019 0x142253fe0
                        void PushBack(double);
                    };

                    class Vector_int
                    {
                    public:
                        // src: PC_PDB_2019 0x142254070
                        void PushBack(long);
                    };
                }
            }

            template <class> class SPtr;

            template <>
            class SPtr<Instances::fl_vec::Vector_int>
            {
            public:
                Instances::fl_vec::Vector_int* operator->() const { return pObject; }

                Instances::fl_vec::Vector_int* pObject;
            };

            template <>
            class SPtr<Instances::fl_vec::Vector_double>
            {
            public:
                Instances::fl_vec::Vector_double* operator->() const { return pObject; }

                Instances::fl_vec::Vector_double* pObject;
            };

            namespace Instances
            {
                namespace fl_display
                {
                    class GraphicsPath
                    {
                    public:
                        void curveTo(const Value& result, double controlX, double controlY, double anchorX,
                                     double anchorY);

                        uint8_t unknown000[0x40];
                        SPtr<fl_vec::Vector_int> commands;
                        SPtr<fl_vec::Vector_double> data;
                    };

                    void GraphicsPath::curveTo(const Value& result, double controlX, double controlY, double anchorX,
                                               double anchorY)
                    {
                        commands->PushBack(3);
                        data->PushBack(controlX);
                        data->PushBack(controlY);
                        data->PushBack(anchorX);
                        data->PushBack(anchorY);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142258c70

// @f4 0x142258da0
namespace f4m_142258da0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_142226f30();

void FUN_142258da0(void)
{
    FUN_142226f30();
    return;
}
}   // namespace f4m_142258da0

// @f4 0x142258db0
namespace f4m_142258db0 {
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
    void displayStateGet(ASString& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::displayStateGet() is not implemented"
void Stage::displayStateGet(ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::displayStateGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142258db0

// @f4 0x142258de0
namespace f4m_142258de0 {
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
    void displayStateSet(const Value& result, const ASString& value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::displayStateSet() is not implemented"
void Stage::displayStateSet(const Value&, const ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::displayStateSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142258de0

// @f4 0x142258e10
namespace f4m_142258e10 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x48];
    Object2* m48; // +0x48
    uint8_t pad50[0x8];
    void* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};


int FUN_142258e10(Object* apArg1)
{
    if (apArg1->m48 != 0)
    {
        apArg1->m48->vf2();
    }
    apArg1->m48 = 0;
    apArg1->m58 = 0;
    return 0;
}
}   // namespace f4m_142258e10

// @f4 0x142258e40
namespace f4m_142258e40 {
namespace Scaleform { namespace GFx {
class AvmInteractiveObjBase;
class AvmDisplayObjBase {
public:
    virtual ~AvmDisplayObjBase();
    virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase();
};
class AvmInteractiveObjBase {
public:
    virtual ~AvmInteractiveObjBase();
};
class DisplayObject {
public:
    bool IsInteractiveObject() const {
        return (*reinterpret_cast<const uint16_t*>(reinterpret_cast<const char*>(this) + 0x6a) & 0x80) != 0;
    }
};
class InteractiveObject : public DisplayObject {
public:
    AvmInteractiveObjBase* GetAvmIntObj() {
        const size_t avmOffset = *(reinterpret_cast<const unsigned char*>(this) + 0x6d);
        return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<char*>(this) + avmOffset * 4)->ToAvmInteractiveObjBase();
    }
};
namespace AS3 {
class VMAppDomain;
namespace Instances { namespace fl_display { class DisplayObject; }}
template<class T> class SPtr {
public:
    T* pointer;
};
class AvmDisplayObj : public AvmDisplayObjBase {
protected:
    typedef Instances::fl_display::DisplayObject ASObject;
    SPtr<ASObject> collectible;
    ASObject* raw;
    GFx::DisplayObject* displayObject;
    char* className;
    VMAppDomain* appDomain;
    unsigned char flags;
};
class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase {
public:
    bool DoubleClickEnabled() const { return (*(reinterpret_cast<const unsigned char*>(this) + 0x41) & 2) != 0; }
};
namespace Instances { namespace fl_display {
class DisplayObject {
protected:
    GFx::DisplayObject* GetDisplayObject() const {
        return *reinterpret_cast<GFx::DisplayObject* const*>(reinterpret_cast<const char*>(this) + 0x60);
    }
};
class InteractiveObject : public DisplayObject {
public:
    void doubleClickEnabledGet(bool& result);
};

// src: PC_PDB_2019 0x142258e40
void InteractiveObject::doubleClickEnabledGet(bool& result)
{
    GFx::DisplayObject* display = GetDisplayObject();
    GFx::InteractiveObject* interactive = display->IsInteractiveObject() ? static_cast<GFx::InteractiveObject*>(display) : 0;
    AvmInteractiveObj* avm = interactive ? static_cast<AvmInteractiveObj*>(interactive->GetAvmIntObj()) : 0;
    result = avm->DoubleClickEnabled();
}
}}}}}
}   // namespace f4m_142258e40

// @f4 0x142258ea0
namespace f4m_142258ea0 {
// src: PC_PDB_2019 0x142258ea0 (declaration types; members are read and written at byte offsets)

struct Value142258ea0 { uint64_t Flags; void* Bonus; uint64_t v; };

struct AvmInteractiveObjBase142258ea0
{
    virtual void Unk0();
};

struct AvmDisplayObjBase142258ea0
{
    virtual void Unk0();
    virtual AvmInteractiveObjBase142258ea0* ToAvmInteractiveObjBase();
};

struct AvmDisplayObj142258ea0 : AvmDisplayObjBase142258ea0
{
    uint8_t pad08[0x30];
};

struct AvmInteractiveObj142258ea0 : AvmDisplayObj142258ea0, AvmInteractiveObjBase142258ea0
{
    uint8_t pad40;
    uint8_t Flags;
    void SetDoubleClickEnabled(bool v)
    {
        if (v) Flags |= 2;
        else Flags &= ~2;
    }
};

struct InteractiveObject142258ea0;

struct DisplayObjectBase142258ea0
{
    uint8_t pad00[0x6a];
    uint16_t Flags;
    uint8_t pad6c;
    uint8_t AvmObjOffset;

    bool IsInteractiveObject() const { return (Flags & 0x80) != 0; }
    InteractiveObject142258ea0* CharToInteractiveObject()
    {
        return IsInteractiveObject() ? (InteractiveObject142258ea0*)this : 0;
    }
    AvmDisplayObjBase142258ea0* GetAvmObjImpl() const
    {
        return (AvmDisplayObjBase142258ea0*)((size_t)this + (size_t)AvmObjOffset * 4);
    }
};

struct InteractiveObject142258ea0 : DisplayObjectBase142258ea0
{
    AvmInteractiveObjBase142258ea0* GetAvmIntObj() const
    {
        return GetAvmObjImpl()->ToAvmInteractiveObjBase();
    }
};

static inline AvmInteractiveObj142258ea0* ToAvmInteractiveObj(InteractiveObject142258ea0* po)
{
    return po ? static_cast<AvmInteractiveObj142258ea0*>(po->GetAvmIntObj()) : 0;
}

class AS3InteractiveObject142258ea0
{
public:
    uint8_t pad00[0x60];
    DisplayObjectBase142258ea0* pDispObj;

    InteractiveObject142258ea0* GetIntObj() const { return pDispObj->CharToInteractiveObject(); }
    AvmInteractiveObj142258ea0* GetAvmIntObj() const { return ToAvmInteractiveObj(GetIntObj()); }

    void FUN_142258ea0(const Value142258ea0& result, bool value);
};

void AS3InteractiveObject142258ea0::FUN_142258ea0(const Value142258ea0& result, bool value)
{
    (void)result;
    GetAvmIntObj()->SetDoubleClickEnabled(value);
}
}   // namespace f4m_142258ea0

// @f4 0x142258f10
namespace f4m_142258f10 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_142258f30(void*, Object*);

void* FUN_142258f10(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_142258f30(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142258f10

// @f4 0x142258f30
namespace f4m_142258f30 {
namespace Scaleform { namespace GFx { namespace AS3 {

template <unsigned N> class RefCountBaseGC
{
    void ReleaseInternal() const;
public:
    void AddRef()
    {
        RefCount = (RefCount + 1) & 0x8FBFFFFF;
    }
    void Release()
    {
        if (RefCount & 0x3FFFFF) {
            --RefCount;
            ReleaseInternal();
        }
    }
    char pad00[0x20];
    uint32_t RefCount;
};

namespace Instances { namespace fl_display {

class DisplayObject : public RefCountBaseGC<328> {};
class InteractiveObject { public: char pad00[0x78]; };

} }

template <class T> struct SPtr
{
    SPtr& operator=(const SPtr& other)
    {
        if (&other != this) {
            if (other.pObject)
                other.pObject->AddRef();
            if (pObject) {
                if ((uintptr_t)pObject & 1)
                    pObject = (T*)((uintptr_t)pObject - 1);
                else
                    pObject->Release();
            }
            pObject = other.pObject;
        }
        return *this;
    }
    T* pObject;
};

namespace Instances { namespace fl_display {

class SimpleButton : public InteractiveObject
{
public:
    void downStateGet(SPtr<DisplayObject>& result);

    SPtr<DisplayObject> OverStateObject;        // 0x78
    SPtr<DisplayObject> UpStateObject;          // 0x80
    SPtr<DisplayObject> DownStateObject;        // 0x88
    SPtr<DisplayObject> HitTestStateObject;     // 0x90
};

// src: PC_PDB_2019 0x142258f30
void SimpleButton::downStateGet(SPtr<DisplayObject>& result)
{
    result = DownStateObject;
}

} }

} } }
}   // namespace f4m_142258f30

// @f4 0x142258fb0
namespace f4m_142258fb0 {
// void Scaleform::GFx::AS3::Instances::fl_display::SimpleButton::downStateSet(const Value& result, DisplayObject* value)
// src: PC_PDB_2019 0x142258fb0
namespace Scaleform { namespace GFx {

class DisplayObject
{
public:
    char pad[0x6d];
    unsigned char AvmObjOffset;
};

namespace AS3 {

class Value;

class AvmButton
{
public:
    void SetDownStateObject(GFx::DisplayObject* ch);
};

namespace Instances { namespace fl_display { class DisplayObject; } }

template <class T> class SPtr
{
public:
    SPtr& SetPtr(T* p);
    T* pObject;
};

namespace Instances { namespace fl_display {

class DisplayObject
{
public:
    char pad[0x60];
    GFx::DisplayObject* pDispObj;
    char pad2[8];
};

class SimpleButton : public DisplayObject
{
public:
    char pad3[8];
    SPtr<DisplayObject> OverStateObject;
    SPtr<DisplayObject> UpStateObject;
    SPtr<DisplayObject> DownStateObject;
    SPtr<DisplayObject> HitTestStateObject;

    AvmButton* GetAvmButton() const
    {
        GFx::DisplayObject* d = pDispObj;
        if (d == 0)
            return 0;
        return (AvmButton*)((unsigned int*)d + d->AvmObjOffset);
    }
    void downStateSet(const Value& result, DisplayObject* value);
};

// src: PC_PDB_2019 0x142258fb0
void SimpleButton::downStateSet(const Value& result, DisplayObject* value)
{
    GFx::DisplayObject* ch = value->pDispObj;
    GetAvmButton()->SetDownStateObject(ch);
    DownStateObject.SetPtr(value);
}

}}}}}
}   // namespace f4m_142258fb0
