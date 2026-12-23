// src/f4staging/f4blk_142290000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <math.h>

// @f4 0x142291020
namespace f4m_142291020 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14210ead0(void*, int);

void* FUN_142291020(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142291020

// @f4 0x142291060
namespace f4m_142291060 {
namespace Scaleform
{
    // Only the slot this unit calls is named; Free is the thirteenth virtual function.
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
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
        virtual void Free(void* ptr);  // 60
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
    struct AtomicOpsRaw_4ByteImpl
    {
        typedef unsigned int T;
        typedef volatile long* InterlockTPtr;

        static T ExchangeAdd_NoSync(volatile T* p, T val) { return (T)_InterlockedExchangeAdd((InterlockTPtr)p, (long)val); }
    };

    template <class C>
    class AtomicOps
    {
        typedef AtomicOpsRaw_4ByteImpl Ops;
        typedef Ops::T T;
        typedef volatile T* PT;
        union C2T_union
        {
            C c;
            T t;
        };

    public:
        static C ExchangeAdd_NoSync(volatile C* p, C val)
        {
            C2T_union u;
            u.c = val;
            u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t);
            return u.c;
        }
    };
}

namespace Scaleform
{
    class Memory
    {
    public:
        static void Free(void* p) { DAT_146577eb0->Free(p); }
    };
}

namespace Scaleform
{
    class RefCountNTSImpl
    {
    public:
        void Release() const;
    };

    template <class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* pObject;
    };

    class String
    {
    public:
        struct DataDesc
        {
            size_t Size;              // 00
            volatile int RefCount;    // 08
            char Data[1];             // 0C

            void Release()
            {
                if ((AtomicOps<int>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                    Memory::Free(this);
            }
        };

        ~String() { GetData()->Release(); }

        typedef union
        {
            DataDesc* pData;
            size_t HeapTypeBits;
        } DataDescUnion;

        DataDesc* GetData() const
        {
            DataDescUnion u;
            u.pData = pData;
            u.HeapTypeBits = (u.HeapTypeBits & ~(size_t)3);
            return u.pData;
        }

        union
        {
            DataDesc* pData;
            size_t HeapTypeBits;
        };
    };

    class MemoryHeap;

    class StringDH : public String
    {
    public:
        MemoryHeap* pHeap;
    };

    namespace Render
    {
        namespace Text
        {
            class ImageDesc : public RefCountNTSImpl
            {
            };

            class StyledText
            {
            public:
                struct HTMLImageTagInfo
                {
                    Ptr<ImageDesc> pTextImageDesc;  // 00
                    StringDH Url;                   // 08
                    StringDH Id;                    // 18
                    unsigned int Width;             // 28
                    unsigned int Height;            // 2C
                    int VSpace;                     // 30
                    int HSpace;                     // 34
                    unsigned int ParaId;            // 38
                    unsigned char Alignment;        // 3C

                    void operator delete(void* p) { Memory::Free(p); }
                    void* FUN_142291060(unsigned int flags);
                };
            };

            // Q14: the compiler-generated scalar deleting destructor, written by hand.
            // src: PC_PDB_2019 0x142291060
            void* StyledText::HTMLImageTagInfo::FUN_142291060(unsigned int flags)
            {
                Id.~StringDH();
                Url.~StringDH();
                pTextImageDesc.~Ptr<ImageDesc>();
                if (flags & 1)
                    operator delete(this);
                return this;
            }
        }
    }
}
}   // namespace f4m_142291060

// @f4 0x1422910e0
namespace f4m_1422910e0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14210ead0(void*, int);

void* FUN_1422910e0(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422910e0

// @f4 0x142291120
namespace f4m_142291120 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct ShadowParams;
struct Object2;
struct Object3;

struct ShadowParams
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void* vf12(void*);
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    void* m10; // +0x10
    uint8_t pad18[0x10];
    void* m28; // +0x28
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

extern ShadowParams* DAT_146577eb0;
void* FUN_1421aca00(void*);

// src: PC_PDB_2019 0x142291120 (Scaleform::GFx::TextField::ShadowParams scalar deleting destructor)
void* ShadowParams_ScalarDeletingDestructor(Object2* self, int flags)
{
    DAT_146577eb0->vf12(self->m28);
    DAT_146577eb0->vf12(self->m10);
    void* value3 = self->m8;
    if (--self->m8->m18 == 0)
    {
        FUN_1421aca00(value3);
    }
    if ((flags & 1) != 0)
    {
        DAT_146577eb0->vf12(self);
    }
    return self;
}
}   // namespace f4m_142291120

// @f4 0x142291190
namespace f4m_142291190 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14210eae0(void*, int);

void* FUN_142291190(void* apArg1, int apArg2)
{
    FUN_14210eae0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142291190

// @f4 0x1422911d0
namespace f4m_1422911d0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_1422902f0(void*, int);

void* FUN_1422911d0(void* apArg1, int apArg2)
{
    FUN_1422902f0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422911d0

// @f4 0x142291210
namespace f4m_142291210 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x120];
    void* m120; // +0x120
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(Object5*);
    virtual void vf13();
    virtual Object3* vf14(Object*, int, void*);
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object5
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};


extern Object2* DAT_146577eb0;
void FUN_14210ecb0(void*);
void FUN_142122cc0(void*, void*);
void FUN_14228eb00(void*, void*, void*);

void FUN_142291210(Object* apArg1, void* apArg2, Object4* apArg3)
{
    int tmp;
    void* tmp2;
    void* tmp3;
    StackObj20 tmp4;
    if (apArg1->m120 == 0)
    {
        tmp = 2;
        Object3* result = (Object3*)(DAT_146577eb0->vf14(apArg1, 8, &tmp));
        if (result != 0)
        {
            result->m0 = 0;
        }
        apArg1->m120 = result;
    }
    if (apArg3 != 0)
    {
        ++apArg3->m8;
    }
    tmp3 = apArg3;
    FUN_142122cc0(&tmp2, apArg2);
    void* value3 = apArg1->m120;
    tmp4.m0 = &tmp2;
    tmp4.m8 = &tmp3;
    FUN_14228eb00(value3, value3, &tmp4);
    Object5* sub = (Object5*)(((unsigned __int64)tmp2) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        DAT_146577eb0->vf12(sub);
    }
    if (tmp3 != 0)
    {
        FUN_14210ecb0(tmp3);
    }
}
}   // namespace f4m_142291210

// @f4 0x1422912e0
namespace f4m_1422912e0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TextField.cpp, TextField::AdvanceFrame
// src: PC_PDB_2019 0x1422912e0

namespace Scaleform {

typedef unsigned char      UInt8;
typedef unsigned int       UInt32;
typedef unsigned long long UInt64;
typedef unsigned long long UPInt;
typedef double             Double;

namespace Render { class TreeNode {}; class TreeText : public TreeNode { public: void NotifyLayoutChanged(); }; }

namespace GFx {
namespace Text {

class StyleManager
{
public:
    enum { Loading = 1, LoadingFinished = 2, LoadingError = 3 };
    char         pad[0x28];
    mutable int  State;
    bool IsLoadingFinished() const { return State == LoadingFinished; }
    bool IsError() const           { return State == LoadingError; }
    void SetReady() const          { State = 0; }
};

class EditorKit
{
public:
    char  pad[0xa0];
    unsigned short Flags;
    bool IsMouseCaptured() const { return (Flags & 0x20) != 0; }
    void Advance(Double timer);
};

class DocView
{
public:
    char       pad0[0xd8];
    EditorKit* pEditorKit;
    char       pad1[0x14b - 0xe0];
    UInt8      Flags;
    bool       HasEditorKit() const    { return pEditorKit != 0; }
    EditorKit* GetEditorKit() const    { return pEditorKit; }
    void       SetCompleteReformatReq() { Flags |= 2; }
};

}

class InteractiveObject;
class TextField;

class MovieImpl
{
public:
    char   pad0[0x250];
    UInt64 TimeElapsed;
    char   pad1[0x2f84 - 0x258];
    UInt32 Flags;
    bool   AreRegisteredFontsChanged() const { return (Flags & 2) != 0; }
    bool   IsFocused(const InteractiveObject* ch) const;
    Double GetTimeElapsed() const { return Double(TimeElapsed) / 1000000.; }
};

class ASRootStandIn
{
public:
    char       pad[0x10];
    MovieImpl* pMovieImpl;
};

class AvmTextFieldBase;

class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase();
    virtual void v01(); virtual void v02(); virtual void v03();
    virtual AvmTextFieldBase* ToAvmTextFieldBase();
};

class AvmTextFieldBase : public AvmDisplayObjBase
{
public:
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10();
    virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual const Text::StyleManager* GetStyleSheet() const;
    virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
    virtual void v29(); virtual void v30();
    virtual bool UpdateTextFromVariable();
};

class DisplayObjectBase
{
public:
    virtual ~DisplayObjectBase();
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06();
    virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30();
    virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36();
    virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42();
    virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48();
    virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60();
    virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65(); virtual void v66();
    virtual void v67(); virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71(); virtual void v72();
    virtual void v73(); virtual void v74(); virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78();
    virtual void v79();
    virtual UInt8 GetStateChangeFlags() const;

    enum
    {
        StateChanged_FontLib      = 0x1,
        StateChanged_FontMap      = 0x2,
        StateChanged_FontProvider = 0x4,
        StateChanged_Translator   = 0x8
    };

    bool HasAvmObject() const { return AvmObjOffset != 0; }
    AvmDisplayObjBase* GetAvmObjImpl()
    {
        return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<UInt32*>(this) + AvmObjOffset);
    }
    MovieImpl* GetMovieImpl() const { return pASRoot->pMovieImpl; }
    Render::TreeNode* GetRenderNode() const;

    char           pad0[0x18];
    ASRootStandIn* pASRoot;
    char           pad1[0x6d - 0x28];
    UInt8          AvmObjOffset;
    char           pad2[0x90 - 0x6e];
};

class InteractiveObject : public DisplayObjectBase
{
public:
    enum
    {
        Mask_ReqPartialAdvance            = 0x100000,
        Mask_OptAdvList                   = 0x200000,
        Mask_MarkedToRemoveFromOptAdvList = 0x400000,
        Mask_ChangedFlags                 = 0xf0000,
        Shift_ChangedFlags                = 16
    };

    void ClearReqPartialAdvanceFlag() { Flags &= (~Mask_ReqPartialAdvance); }
    bool IsOptAdvListFlagSet() const { return (Flags & Mask_OptAdvList) != 0; }
    bool IsMarkedToRemoveFromOptimizedPlayList() const { return (Flags & Mask_MarkedToRemoveFromOptAdvList) != 0; }
    void MarkToRemoveFromOptimizedPlayList() { Flags |= Mask_MarkedToRemoveFromOptAdvList; }
    void AddToOptimizedPlayList();

    template <class T>
    void ModifyOptimizedPlayListLocal();

    virtual void SetStateChangeFlags(UInt8 flags)
    {
        Flags = (Flags & ~Mask_ChangedFlags) | ((flags << Shift_ChangedFlags) & Mask_ChangedFlags);
    }

    char   pad3[0xb8 - 0x90];
    UInt32 Flags;
    char   pad4[0xd8 - 0xbc];
};

class StringLH
{
public:
    struct DataDesc { UPInt Size; unsigned RefCount; char Data[1]; };
    UPInt HeapTypeBits;
    const char* ToCStr() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~(UPInt)3)->Data; }
};

class TextField : public InteractiveObject
{
public:
    enum
    {
        Flags_NextFrame           = 0x40,
        Flags_OriginalIsHtml      = 0x1000,
        Flags_ForceOneTimeAdvance = 0x4000,
        Flags_ForceAdvance        = 0x8000,
        Flags_NeedUpdateLayout    = 0x10000
    };

    class TextDocumentListener
    {
    public:
        void TranslatorChanged();
    };

    virtual void AdvanceFrame(bool nextFrame, float framePos);
    virtual int  CheckAdvanceStatus(bool playingNow);
    bool SetTextValue(const char* newText, bool html = false, bool notifyVariable = true);

    bool IsOriginalHtml() const         { return (Flags2 & Flags_OriginalIsHtml) != 0; }
    void ClearForceOneTimeAdvance()     { Flags2 &= (~Flags_ForceOneTimeAdvance); }
    bool IsForceOneTimeAdvance() const  { return (Flags2 & Flags_ForceOneTimeAdvance) != 0; }
    bool IsForceAdvance() const         { return (Flags2 & Flags_ForceAdvance) != 0; }
    void SetNeedUpdateLayoutFlag()      { Flags2 |= Flags_NeedUpdateLayout; }
    bool IsNeedUpdateLayoutFlag() const { return (Flags2 & Flags_NeedUpdateLayout) != 0; }
    void SetDirtyFlag()
    {
        static_cast<Render::TreeText*>(GetRenderNode())->NotifyLayoutChanged();
    }

    AvmTextFieldBase* GetAvmTextField()
    {
        return GetAvmObjImpl()->ToAvmTextFieldBase();
    }
    const Text::StyleManager* GetStyleSheet() const
    {
        if (HasAvmObject())
            return const_cast<TextField*>(this)->GetAvmTextField()->GetStyleSheet();
        return 0;
    }
    Text::EditorKit* GetEditorKit() const { return pDocument->GetEditorKit(); }

    char            pad5[0xe0 - 0xd8];
    Text::DocView*  pDocument;
    char            pad6[0xfc - 0xe8];
    UInt32          Flags2;
    StringLH        OriginalTextValue;
    char            pad7[0x130 - 0x108];
    TextDocumentListener TextDocListener;
};

template <class T>
void InteractiveObject::ModifyOptimizedPlayListLocal()
{
    switch (static_cast<T*>(this)->T::CheckAdvanceStatus(IsOptAdvListFlagSet() && !IsMarkedToRemoveFromOptimizedPlayList()))
    {
    case 1:  AddToOptimizedPlayList();            break;
    case -1: MarkToRemoveFromOptimizedPlayList(); break;
    }
}

void TextField::AdvanceFrame(bool nextFrame, float framePos)
{
    UInt8 stateFlags      = GetStateChangeFlags();
    const UInt8 stateMask = DisplayObjectBase::StateChanged_FontLib | DisplayObjectBase::StateChanged_FontMap |
                            DisplayObjectBase::StateChanged_FontProvider | DisplayObjectBase::StateChanged_Translator;
    bool textValueJustChanged = false;
    if (((stateFlags & stateMask) || GetMovieImpl()->AreRegisteredFontsChanged()) && pDocument)
    {
        ClearReqPartialAdvanceFlag();
        pDocument->SetCompleteReformatReq();
        SetNeedUpdateLayoutFlag();
        if (stateFlags & DisplayObjectBase::StateChanged_Translator)
        {
            TextDocListener.TranslatorChanged();
            SetTextValue(OriginalTextValue.ToCStr(), IsOriginalHtml());
            textValueJustChanged = true;
        }
    }

    InteractiveObject::SetStateChangeFlags(stateFlags & (~stateMask));

    if (IsForceOneTimeAdvance())
    {
        ClearForceOneTimeAdvance();
        ModifyOptimizedPlayListLocal<TextField>();
    }

    const Text::StyleManager* styleMgr = GetStyleSheet();
    if (styleMgr)
    {
        if (styleMgr->IsLoadingFinished())
        {
            styleMgr->SetReady();
            ModifyOptimizedPlayListLocal<TextField>();
            if (!textValueJustChanged)
            {
                SetNeedUpdateLayoutFlag();
                SetTextValue(OriginalTextValue.ToCStr(), IsOriginalHtml());
            }
        }
        else if (styleMgr->IsError())
        {
            styleMgr->SetReady();
            ModifyOptimizedPlayListLocal<TextField>();
        }
    }

    if (nextFrame)
    {
        if (IsForceAdvance() && HasAvmObject())
            GetAvmTextField()->UpdateTextFromVariable();
        Flags2 |= Flags_NextFrame;
    }
    else
    {
        Flags2 &= ~Flags_NextFrame;
    }

    if (pDocument->HasEditorKit())
    {
        MovieImpl* proot = GetMovieImpl();
        Text::EditorKit* peditorKit = GetEditorKit();
        if (proot->IsFocused(this) || peditorKit->IsMouseCaptured())
        {
            Double timer = proot->GetTimeElapsed();
            peditorKit->Advance(timer);
        }
    }
    if (IsNeedUpdateLayoutFlag())
        SetDirtyFlag();
}

}}
}   // namespace f4m_1422912e0

// @f4 0x142291560
namespace f4m_142291560 {
namespace Scaleform { namespace Render {
template <class T> struct Rect;
}}

namespace Scaleform { namespace GFx { namespace Text {
class EditorKit
{
public:
    bool CalcAbsCursorRectOnScreen(unsigned __int64 charIndex,
        Scaleform::Render::Rect<float>* pcursorRect, unsigned int* plineIndex, unsigned int* pglyphIndex);
    bool FUN_1423ed890(unsigned __int64 charIndex,
        Scaleform::Render::Rect<float>* pcursorRect, unsigned int* plineIndex,
        unsigned int* pglyphIndex, bool absolute, void* alignment);
};
}}}

// src: PC_PDB_2019 0x142291560
bool Scaleform::GFx::Text::EditorKit::CalcAbsCursorRectOnScreen(unsigned __int64 charIndex,
    Scaleform::Render::Rect<float>* pcursorRect, unsigned int* plineIndex, unsigned int* pglyphIndex)
{
    return FUN_1423ed890(charIndex, pcursorRect, plineIndex, pglyphIndex, false, nullptr);
}
}   // namespace f4m_142291560

// @f4 0x142291590
namespace f4m_142291590 {
struct Object_142291590
{
    float x;            
    float y;            
};

Object_142291590* FUN_142291590(Object_142291590* point, float angle, float radius)
{
    float cosAngle = cosf(angle);
    point->x = cosAngle * radius;
    float sinAngle = sinf(angle);
    point->y = sinAngle * radius;
    return point;
}
}   // namespace f4m_142291590

// @f4 0x1422915e0
namespace f4m_1422915e0 {
typedef uint64_t (*Callback0R)(void);

uint32_t FUN_1422915e0(int64_t *argument1)
{
  uint32_t value1;

  value1 = (uint32_t)(((Callback0R)(*(uint64_t *)(*argument1 + 8)))());
  return value1 & 1;
}
}   // namespace f4m_1422915e0

// @f4 0x142291bd0
namespace f4m_142291bd0 {
namespace Scaleform {
namespace GFx {
class InteractiveObject;
class MovieImpl
{
public:
    bool IsFocused(const InteractiveObject* object) const;
};

class MovieRoot
{
    unsigned char rootState[0x10];

public:
    MovieImpl* pMovieImpl;
};

namespace Text {
class EditorKit
{
public:
    virtual ~EditorKit();
    virtual void AddDrawCursorInfo();
    virtual bool IsReadOnly() const;

    bool IsMouseCaptured() const { return MouseCaptured; }

private:
    unsigned char editorState[0x98];
    unsigned short otherFlags : 5;
    unsigned short MouseCaptured : 1;
};

class StyleManager
{
public:
    enum LoadingState { NotLoading, Loading, LoadFinished, LoadError };
    LoadingState GetLoadingState() const { return State; }

private:
    unsigned char styleState[0x28];
    LoadingState State;
};
}
}

namespace Render {
namespace Text {
class DocView
{
    unsigned char documentState[0xd8];

public:
    GFx::Text::EditorKit* pEditorKit;
};
}
}

namespace GFx {
class AvmTextFieldBase
{
    struct Virtuals
    {
        void* beforeGetStyleSheet[22];
        const Text::StyleManager* (*GetStyleSheet)(const AvmTextFieldBase*);
    };
    const Virtuals* pVirtuals;

public:
    const Text::StyleManager* GetStyleSheet() const { return pVirtuals->GetStyleSheet(this); }
};

class AvmDisplayObjBase
{
    struct Virtuals
    {
        void* beforeToAvmTextFieldBase[4];
        AvmTextFieldBase* (*ToAvmTextFieldBase)(AvmDisplayObjBase*);
    };
    const Virtuals* pVirtuals;

public:
    AvmTextFieldBase* ToAvmTextFieldBase() { return pVirtuals->ToAvmTextFieldBase(this); }
};

class InteractiveObject
{
public:
    virtual int CheckAdvanceStatus(bool playingNow);

protected:
    unsigned char displayState[0x18];
    MovieRoot* pRoot;
    unsigned char characterState[0x42];
    union {
        unsigned short Flags;
        struct {
            unsigned short beforeUnloaded : 6;
            unsigned short Unloaded : 1;
            unsigned short beforeVisible : 7;
            unsigned short Visible : 1;
        };
    };
    unsigned char BlendMode;
    unsigned char AvmObjOffset;
    unsigned char interactiveState[0x4a];
    unsigned int Flags2;

    bool IsLoaded() const { return (~static_cast<unsigned char>(Flags >> 6) & 1) != 0; }
    AvmDisplayObjBase* GetAvmObj()
    {
        return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<char*>(this) + 4 * size_t(AvmObjOffset));
    }
};

class TextFieldDef
{
    unsigned char definitionState[0x80];
    unsigned short otherFlags : 12;
    unsigned short NoAdvance : 1;

public:
    bool IsAdvanceDisabled() const { return NoAdvance; }
};

class TextField : public InteractiveObject
{
public:
    virtual int CheckAdvanceStatus(bool playingNow);

private:
    unsigned char textFieldState[0x18];
    TextFieldDef* pDef;
    Render::Text::DocView* pDocument;
    unsigned char documentState[0x14];
    enum { ForceAdvanceBit = 14, HasVariableBit = 15 };
    unsigned int TextFlags;
};

// src: PC_PDB_2019 0x142291bd0
int TextField::CheckAdvanceStatus(bool playingNow)
{
    int result = 0;
    if ((Flags2 & 0xc) || !IsLoaded() || pDef->IsAdvanceDisabled()) {
        if (playingNow)
            result = -1;
    } else {
        bool needsAdvance = (static_cast<unsigned char>(TextFlags >> ForceAdvanceBit) & 1) ||
                            (static_cast<unsigned char>(TextFlags >> HasVariableBit) & 1);
        if (!needsAdvance) {
            MovieImpl* movie = pRoot->pMovieImpl;
            Text::EditorKit* editor = pDocument->pEditorKit;
            const bool visible = (static_cast<unsigned short>(Flags >> 14) & 1) != 0;
            needsAdvance = visible && editor &&
                           ((!editor->IsReadOnly() && movie->IsFocused(this)) || editor->IsMouseCaptured());
        }
        if (needsAdvance) {
            if (!playingNow)
                return 1;
        } else if (playingNow) {
            result = -1;
        }
    }

    if (AvmObjOffset) {
        const Text::StyleManager* styles = GetAvmObj()->ToAvmTextFieldBase()->GetStyleSheet();
        if (styles && (styles->GetLoadingState() == Text::StyleManager::Loading ||
                       styles->GetLoadingState() == Text::StyleManager::LoadFinished))
            result = 1;
    }
    return result;
}
}
}
}   // namespace f4m_142291bd0

// @f4 0x142291d10
namespace f4m_142291d10 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void FUN_14229b7d0(Container* object, void* context, uint64_t size);

void FUN_142291d10(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        FUN_14229b7d0(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    FUN_14229b7d0(object, context, capacity * 2 + 2);
}
}   // namespace f4m_142291d10

// @f4 0x142291d60
namespace f4m_142291d60 {
// Empty stub: returns immediately without touching any state.
void FUN_142291d60() {
}
}   // namespace f4m_142291d60

// @f4 0x142291d70
namespace f4m_142291d70 {
struct Manager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

struct Object
{
    void* pointer;
    uint64_t unknown008;
    uint64_t unknown010;
};

extern Manager* DAT_146577eb0;

void FUN_142291d70(Object* object)
{
    if (object->unknown008 <= 0ull || (object->unknown010 & ~1ull) <= 0ull)
    {
        object->unknown008 = 0ull;
        return;
    }
    if (object->pointer != NULL)
    {
        DAT_146577eb0->unknown060(object->pointer);
        object->pointer = NULL;
    }
    object->unknown010 = 0ull;
    object->unknown008 = 0ull;
}
}   // namespace f4m_142291d70

// @f4 0x142291de0
namespace f4m_142291de0 {
struct Manager_142290290;

class MemoryManager_142291de0 {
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
extern Manager_142290290* DAT_146577eb0;

struct RefBlock_142291de0 {
    uint32_t unk00;
    uint32_t unk04;
    long refCount;  
};

struct Slot_142291de0 {
    int64_t key;             
    uint64_t unk08;          
    uint64_t refPtr;         
    void* unk28;             
};

struct Table_142291de0 {
    uint64_t unk00;
    uint64_t lastIndex;      
    Slot_142291de0 slots[1];
};

void FUN_14210ecb0(void* ptr);

void FUN_142291de0(Table_142291de0** self)
{
    Table_142291de0* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot_142291de0& slot = (*self)->slots[index];
            if (slot.key != -2) {
                void* ptr = slot.unk28;
                if (ptr)
                    FUN_14210ecb0(ptr);

                RefBlock_142291de0* block = (RefBlock_142291de0*)(slot.refPtr & 0xfffffffffffffffc);
                if (_InterlockedDecrement(&block->refCount) == 0)
                    ((MemoryManager_142291de0*)DAT_146577eb0)->unk60(block);

                slot.key = -2;
            }
        }
        ((MemoryManager_142291de0*)DAT_146577eb0)->unk60(*self);
        *self = 0;
    }
}
}   // namespace f4m_142291de0

// @f4 0x142291e90
namespace f4m_142291e90 {
struct Manager_142290290;
struct Object_1421275e0;

struct MemoryManagerVtbl_142291e90;

struct MemoryManager_142291e90
{
    MemoryManagerVtbl_142291e90* vtbl;
};

struct MemoryManagerVtbl_142291e90
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void (*unk60)(MemoryManager_142291e90* self, void* block);
};

struct RefCountedBlock_142291e90
{
    uint64_t unk00;
    long refCount;
};

struct Handle_142291e90
{
    uint64_t marker;
    uint64_t unk08;
    RefCountedBlock_142291e90* block;
    void* child;
};

extern Manager_142290290* DAT_146577eb0;

void FUN_14210ecb0(void* ptr);

void FUN_142291e90(Handle_142291e90* handle)
{
    void* child = handle->child;
    if (child != 0)
        FUN_14210ecb0(child);

    RefCountedBlock_142291e90* block = (RefCountedBlock_142291e90*)((uintptr_t)handle->block & 0xfffffffffffffffc);
    if (_InterlockedDecrement(&block->refCount) == 0)
        (*reinterpret_cast<MemoryManager_142291e90**>(reinterpret_cast<Object_1421275e0**>(&DAT_146577eb0)))->vtbl->unk60((*reinterpret_cast<MemoryManager_142291e90**>(reinterpret_cast<Object_1421275e0**>(&DAT_146577eb0))), block);

    handle->marker = 0xfffffffffffffffe;
}
}   // namespace f4m_142291e90

// @f4 0x142291ed0
namespace f4m_142291ed0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xe0];
    Object2* me0; // +0xe0
};

struct Object2
{
    uint8_t pad0[0xd8];
    Object3* md8; // +0xd8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void* vf7();
};

extern unsigned char DAT_142e0f314[];
void FUN_14210ebf0(void*);
void FUN_14210ec90(void*);
void* FUN_1421e6400(Object*);
void FUN_1423f1450(void*, void*, __int64);
void FUN_1423f2a90(void*);

void FUN_142291ed0(Object* apArg1)
{
    if (apArg1->me0->md8 != 0)
    {
        void* result = apArg1->me0->md8->vf7();
        if (result != 0)
        {
            FUN_14210ebf0(result);
            FUN_1423f1450(result, DAT_142e0f314, -1);
        }
        void* result4 = FUN_1421e6400(apArg1);
        FUN_1423f2a90(result4);
        if (result != 0)
        {
            FUN_14210ec90(result);
        }
    }
}
}   // namespace f4m_142291ed0

// @f4 0x142291f70
namespace f4m_142291f70 {
struct Manager_142290290;

struct Owner_142291f70 {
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
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    void* target;
};

struct Manager_142291f70 {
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
    virtual void release(void* target);
};

extern Manager_142290290* DAT_146577eb0;

void FUN_142290040(void* target);

void FUN_142291f70(Owner_142291f70* owner)
{
    void* target = owner->target;
    if (target) {
        FUN_142290040(target);
        Manager_142291f70* manager = (*reinterpret_cast<Manager_142291f70**>(&DAT_146577eb0));
        manager->release(target);
        owner->target = 0;
    } else {
        owner->target = 0;
    }
}
}   // namespace f4m_142291f70
