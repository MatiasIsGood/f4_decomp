// src/f4staging/f4blk_142070000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>

// @f4 0x142075150
namespace f4m_142075150 {
void FUN_14204f140();

void FUN_142075150(void)
{
    FUN_14204f140();
    return;
}
}   // namespace f4m_142075150

// @f4 0x142075160
namespace f4m_142075160 {
void FUN_1421abb80();

void FUN_142075160(void)
{
    FUN_1421abb80();
    return;
}
}   // namespace f4m_142075160

// @f4 0x142075170
namespace f4m_142075170 {
// Reasoned: appends a C string (its length from strlen).
struct FUN_142075170_String
{
    void FUN_1421abbe0(const char* text, uint64_t length);
    void FUN_142075170(const char* text);
};

void FUN_142075170_String::FUN_142075170(const char* text)
{
    FUN_1421abbe0(text, strlen(text));
}
}   // namespace f4m_142075170

// @f4 0x142075190
namespace f4m_142075190 {
void FUN_142075190(unsigned __int64* destination, unsigned __int64 value)
{
    *destination += value;
}
}   // namespace f4m_142075190

// @f4 0x1420751a0
namespace f4m_1420751a0 {
uint64_t FUN_142124340(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t FUN_1420751a0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(((value1 & 0xfffffffffffffffcULL) + 12) - 0xc);
    return FUN_142124340(arg1, ((value1 & 0xfffffffffffffffcULL) + 12), (value2 & 0x7fffffffffffffffULL), arg4);
}
}   // namespace f4m_1420751a0

// @f4 0x1420751d0
namespace f4m_1420751d0 {
extern void FUN_142124340(void* buffer, const char* text, unsigned __int64 length);

// src: reasoned - appends a null-terminated string using the helper's length sentinel.
void AppendNullTerminatedText(void* buffer, const char* text)
{
    FUN_142124340(buffer, text, ~0ULL);
}
}   // namespace f4m_1420751d0

// @f4 0x1420751dc
namespace f4m_1420751dc {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct AvmBitmapPrimaryBase_1420751dc {
    virtual ~AvmBitmapPrimaryBase_1420751dc();
    char pad[0x10];
};

struct AvmBitmapSecondaryBase_1420751dc {
    virtual ~AvmBitmapSecondaryBase_1420751dc();
};

class AvmBitmap : public AvmBitmapPrimaryBase_1420751dc, public AvmBitmapSecondaryBase_1420751dc {
public:
    // src: RTTI 0x1420751dc
    virtual ~AvmBitmap();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable_1420751dc() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420751dc<Scaleform::GFx::AS3::AvmBitmap>();
}   // namespace f4m_1420751dc

// @f4 0x1420751f4
namespace f4m_1420751f4 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct AvmButtonPrimaryBase_1420751f4 {
    virtual ~AvmButtonPrimaryBase_1420751f4();
    char pad[0x30];
};

struct AvmButtonSecondaryBase_1420751f4 {
    virtual ~AvmButtonSecondaryBase_1420751f4();
};

class AvmButton : public AvmButtonPrimaryBase_1420751f4, public AvmButtonSecondaryBase_1420751f4 {
public:
    // src: RTTI 0x1420751f4
    virtual ~AvmButton();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable_1420751f4() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420751f4<Scaleform::GFx::AS3::AvmButton>();
}   // namespace f4m_1420751f4

// @f4 0x142075200
namespace f4m_142075200 {
namespace Scaleform {
namespace GFx {
class InteractiveObject {};
class Button : public InteractiveObject {};

class AvmButtonBase
{
public:
    virtual ~AvmButtonBase();
};

namespace AS3 {
// src: reasoned from the interactive object's properties and secondary base position
class AvmInteractiveObj
{
public:
    explicit AvmInteractiveObj(InteractiveObject* object);
    virtual ~AvmInteractiveObj();

private:
    InteractiveObject* displayObject;
    class MovieRoot* movieRoot;
    class Object* scriptObject;
    class AppDomain* appDomain;
    class Class* scriptClass;
    class AvmInteractiveObj* parent;
    class AvmInteractiveObj* playListNext;
    unsigned int mouseOverCount;
    unsigned int flags;
};

// src: PC_PDB_2019 0x142076620
// The AvmButtonBase destructor entry adjusts back to the complete button.
class AvmButton : public AvmInteractiveObj, public AvmButtonBase
{
public:
    explicit AvmButton(Button* button);
    virtual ~AvmButton();
};

AvmButton::AvmButton(Button* button) : AvmInteractiveObj(button)
{
}
}
}
}
}   // namespace f4m_142075200

// @f4 0x14207520c
namespace f4m_14207520c {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct AvmDisplayObjContainerPrimaryBase_14207520c {
    virtual ~AvmDisplayObjContainerPrimaryBase_14207520c();
    char pad[0x30];
};

struct AvmDisplayObjContainerSecondaryBase_14207520c {
    virtual ~AvmDisplayObjContainerSecondaryBase_14207520c();
};

class AvmDisplayObjContainer : public AvmDisplayObjContainerPrimaryBase_14207520c, public AvmDisplayObjContainerSecondaryBase_14207520c {
public:
    // src: RTTI 0x14207520c
    virtual ~AvmDisplayObjContainer();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable_14207520c() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14207520c<Scaleform::GFx::AS3::AvmDisplayObjContainer>();
}   // namespace f4m_14207520c

// @f4 0x142075218
namespace f4m_142075218 {
namespace Scaleform {
namespace GFx {
class InteractiveObject;
class AvmDisplayObjContainerBase
{
public:
    virtual ~AvmDisplayObjContainerBase();
};

namespace AS3 {
// src: reasoned layout of the interactive object preceding the container interface.
class AvmInteractiveObj
{
public:
    explicit AvmInteractiveObj(InteractiveObject* object);
    virtual ~AvmInteractiveObj();
    InteractiveObject* pDispObj;
    class MovieRoot* pMovieRoot;
    class Object* pAS3Obj;
    class Traits* pTraits;
    class ApplicationDomain* pAppDomain;
    class EventHandlers* pHandlers;
    const char* pClassName;
    unsigned int Flags;
    unsigned int MouseState;
};

static_assert(sizeof(AvmInteractiveObj) == 0x48, "Container interface offset");

// src: PC_PDB_2019 0x1420766e0
class AvmDisplayObjContainer : public AvmInteractiveObj, public AvmDisplayObjContainerBase
{
public:
    template <class T>
    explicit AvmDisplayObjContainer(T* object) : AvmInteractiveObj(object) {}

    virtual ~AvmDisplayObjContainer();
};

// src: PC_PDB_2019 0x142075218
// The secondary interface shares the container's virtual destructor.
template AvmDisplayObjContainer::AvmDisplayObjContainer(InteractiveObject*);
}
}
}
}   // namespace f4m_142075218

// @f4 0x142075224
namespace f4m_142075224 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct AvmInteractiveObjPrimaryBase_142075224 {
    virtual ~AvmInteractiveObjPrimaryBase_142075224();
    char pad[0x30];
};

struct AvmInteractiveObjSecondaryBase_142075224 {
    virtual ~AvmInteractiveObjSecondaryBase_142075224();
};

class AvmInteractiveObj : public AvmInteractiveObjPrimaryBase_142075224, public AvmInteractiveObjSecondaryBase_142075224 {
public:
    // src: RTTI 0x142075224
    virtual ~AvmInteractiveObj();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable_142075224() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_142075224<Scaleform::GFx::AS3::AvmInteractiveObj>();
}   // namespace f4m_142075224

// @f4 0x142075254
namespace f4m_142075254 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct AvmLoaderPrimaryBase_142075254 {
    virtual ~AvmLoaderPrimaryBase_142075254();
    char pad[0x10];
};

struct AvmLoaderSecondaryBase_142075254 {
    virtual ~AvmLoaderSecondaryBase_142075254();
};

class AvmLoader : public AvmLoaderPrimaryBase_142075254, public AvmLoaderSecondaryBase_142075254 {
public:
    // src: RTTI 0x142075254
    virtual ~AvmLoader();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable_142075254() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_142075254<Scaleform::GFx::AS3::AvmLoader>();
}   // namespace f4m_142075254

// @f4 0x142075260
namespace f4m_142075260 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct AvmMovieClipPrimaryBase_142075260 {
    virtual ~AvmMovieClipPrimaryBase_142075260();
    char pad[0x30];
};

struct AvmMovieClipSecondaryBase_142075260 {
    virtual ~AvmMovieClipSecondaryBase_142075260();
};

class AvmMovieClip : public AvmMovieClipPrimaryBase_142075260, public AvmMovieClipSecondaryBase_142075260 {
public:
    // src: RTTI 0x142075260
    virtual ~AvmMovieClip();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable_142075260() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_142075260<Scaleform::GFx::AS3::AvmMovieClip>();
}   // namespace f4m_142075260

// @f4 0x14207526c
namespace f4m_14207526c {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct AvmMovieClipPrimaryBase_14207526c {
    virtual ~AvmMovieClipPrimaryBase_14207526c();
    char pad[0x40];
};

struct AvmMovieClipSecondaryBase_14207526c {
    virtual ~AvmMovieClipSecondaryBase_14207526c();
};

class AvmMovieClip : public AvmMovieClipPrimaryBase_14207526c, public AvmMovieClipSecondaryBase_14207526c {
public:
    // src: RTTI 0x14207526c
    virtual ~AvmMovieClip();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable_14207526c() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14207526c<Scaleform::GFx::AS3::AvmMovieClip>();
}   // namespace f4m_14207526c

// @f4 0x142075278
namespace f4m_142075278 {
namespace Scaleform {
namespace GFx {

class Sprite;
class DisplayObject;
class ASString;
class AvmSpriteBase
{
public:
    virtual ~AvmSpriteBase();
};

namespace AS3 {

class MovieRoot;
class VMAppDomain;
class Value;
namespace Instances {
namespace fl_display {
class DisplayObject;
}
}

// src: reasoned layout from the display object and sprite interfaces.
// Only the total size of the primary base is known.
class AvmSpritePrimary
{
public:
    virtual ~AvmSpritePrimary();

private:
    DisplayObject* displayObject;
    Instances::fl_display::DisplayObject* as3Object;
    MovieRoot* movieRoot;
    VMAppDomain* appDomain;
    ASString* className;
    unsigned int flags;
    unsigned int mouseOverCount;
    Value* frameScripts;
    size_t frameScriptCount;
    size_t frameScriptCapacity;
};

class AvmSprite : public AvmSpritePrimary, public AvmSpriteBase
{
public:
    explicit AvmSprite(Sprite* sprite);
    virtual ~AvmSprite();
};

// src: PC_PDB_2019 0x1420767f0
// The secondary interface shares AvmMovieClip's deleting destructor.
class AvmMovieClip : public AvmSprite
{
public:
    explicit AvmMovieClip(Sprite* sprite);
    virtual ~AvmMovieClip();
};

// src: PC_PDB_2019 0x1422ed9f0
AvmMovieClip::AvmMovieClip(Sprite* sprite) : AvmSprite(sprite)
{
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142075278

// @f4 0x142075284
namespace f4m_142075284 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct AvmSpritePrimaryBase_142075284 {
    virtual ~AvmSpritePrimaryBase_142075284();
    char pad[0x30];
};

struct AvmSpriteSecondaryBase_142075284 {
    virtual ~AvmSpriteSecondaryBase_142075284();
};

class AvmSprite : public AvmSpritePrimaryBase_142075284, public AvmSpriteSecondaryBase_142075284 {
public:
    // src: RTTI 0x142075284
    virtual ~AvmSprite();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable_142075284() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_142075284<Scaleform::GFx::AS3::AvmSprite>();
}   // namespace f4m_142075284

// @f4 0x142075290
namespace f4m_142075290 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct AvmSpritePrimaryBase_142075290 {
    virtual ~AvmSpritePrimaryBase_142075290();
    char pad[0x40];
};

struct AvmSpriteSecondaryBase_142075290 {
    virtual ~AvmSpriteSecondaryBase_142075290();
};

class AvmSprite : public AvmSpritePrimaryBase_142075290, public AvmSpriteSecondaryBase_142075290 {
public:
    // src: RTTI 0x142075290
    virtual ~AvmSprite();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable_142075290() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_142075290<Scaleform::GFx::AS3::AvmSprite>();
}   // namespace f4m_142075290

// @f4 0x14207529c
namespace f4m_14207529c {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct AvmSpritePrimaryBase_14207529c {
    virtual ~AvmSpritePrimaryBase_14207529c();
    char pad[0x48];
};

struct AvmSpriteSecondaryBase_14207529c {
    virtual ~AvmSpriteSecondaryBase_14207529c();
};

class AvmSprite : public AvmSpritePrimaryBase_14207529c, public AvmSpriteSecondaryBase_14207529c {
public:
    // src: RTTI 0x14207529c
    virtual ~AvmSprite();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable_14207529c() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14207529c<Scaleform::GFx::AS3::AvmSprite>();
}   // namespace f4m_14207529c

// @f4 0x1420752a8
namespace f4m_1420752a8 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct AvmStagePrimaryBase_1420752a8 {
    virtual ~AvmStagePrimaryBase_1420752a8();
    char pad[0x30];
};

struct AvmStageSecondaryBase_1420752a8 {
    virtual ~AvmStageSecondaryBase_1420752a8();
};

class AvmStage : public AvmStagePrimaryBase_1420752a8, public AvmStageSecondaryBase_1420752a8 {
public:
    // src: RTTI 0x1420752a8
    virtual ~AvmStage();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable_1420752a8() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420752a8<Scaleform::GFx::AS3::AvmStage>();
}   // namespace f4m_1420752a8

// @f4 0x1420752b4
namespace f4m_1420752b4 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct AvmStagePrimaryBase_1420752b4 {
    virtual ~AvmStagePrimaryBase_1420752b4();
    char pad[0x40];
};

struct AvmStageSecondaryBase_1420752b4 {
    virtual ~AvmStageSecondaryBase_1420752b4();
};

class AvmStage : public AvmStagePrimaryBase_1420752b4, public AvmStageSecondaryBase_1420752b4 {
public:
    // src: RTTI 0x1420752b4
    virtual ~AvmStage();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable_1420752b4() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420752b4<Scaleform::GFx::AS3::AvmStage>();
}   // namespace f4m_1420752b4

// @f4 0x1420752c0
namespace f4m_1420752c0 {
// src: PC_PDB_2019 0x1420752c0
// The destination identifies the AvmTextField deleting destructor.
// src: reasoned primary base layout from the secondary base position and accessors.
namespace Scaleform {
namespace GFx {
class InteractiveObject {};
class TextField : public InteractiveObject {};

class AvmTextFieldBase
{
public:
    virtual ~AvmTextFieldBase();
};

namespace AS3 {
class VMAppDomain;
class MovieRoot;
namespace Instances { namespace fl_display { class DisplayObject; } }

class AvmInteractiveObj
{
public:
    explicit AvmInteractiveObj(InteractiveObject* object);
    virtual ~AvmInteractiveObj();

private:
    InteractiveObject* pDispObj;
    Instances::fl_display::DisplayObject* pAS3Obj;
    VMAppDomain* pAppDomain;
    MovieRoot* pMovieRoot;
    const char* pClassName;
    unsigned int flags;
};

class AvmTextField : public AvmInteractiveObj, public AvmTextFieldBase
{
public:
    template <class T>
    explicit AvmTextField(T* field) : AvmInteractiveObj(field) {}
    virtual ~AvmTextField();
};

// Instantiate the constructor so both virtual destructor entries are emitted.
template AvmTextField::AvmTextField(TextField* field);
}
}
}
}   // namespace f4m_1420752c0

// @f4 0x1420752cc
namespace f4m_1420752cc {
namespace Scaleform {
namespace GFx {
    class TextField;

    class AvmTextFieldBase
    {
    public:
        virtual ~AvmTextFieldBase();
    };

    namespace AS3 {
        // src: reasoned primary base layout from the display object interfaces.
        class AvmInteractiveObj
        {
        public:
            explicit AvmInteractiveObj(TextField* field);
            virtual ~AvmInteractiveObj();

        private:
            void* displayObject;
            void* scriptObject;
            void* collectibleObject;
            void* appDomain;
            void* className;
            void* eventHandlers;
            void* parent;
            unsigned int flags;
            unsigned int focusGroup;
        };

        // src: PC_PDB_2019 0x142076900
        // The secondary interface shares the complete object's deleting destructor.
        class AvmTextField : public AvmInteractiveObj, public AvmTextFieldBase
        {
        public:
            explicit AvmTextField(TextField* field);
            virtual ~AvmTextField();
        };

        // src: PC_PDB_2019 0x14205ee90
        AvmTextField::AvmTextField(TextField* field) : AvmInteractiveObj(field)
        {
        }
    }
}
}
}   // namespace f4m_1420752cc

// @f4 0x1420752d8
namespace f4m_1420752d8 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct FrameCounterPrimaryBase_1420752d8 {
    virtual ~FrameCounterPrimaryBase_1420752d8();
    char pad[0x10];
};

struct FrameCounterSecondaryBase_1420752d8 {
    virtual ~FrameCounterSecondaryBase_1420752d8();
};

class FrameCounter : public FrameCounterPrimaryBase_1420752d8, public FrameCounterSecondaryBase_1420752d8 {
public:
    // src: RTTI 0x1420752d8
    virtual ~FrameCounter();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable_1420752d8() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420752d8<Scaleform::GFx::AS3::FrameCounter>();
}   // namespace f4m_1420752d8

// @f4 0x1420752e4
namespace f4m_1420752e4 {
namespace Scaleform {
namespace GFx {

class ASSupport;
class MovieImpl;

// src: PC_PDB_2019 0x14205dcc0
// src: reasoned layout of the primary base from the secondary interface offset.
class ASMovieRootBase {
public:
    explicit ASMovieRootBase(ASSupport* support);
    virtual ~ASMovieRootBase();

private:
    int refCount;
    ASSupport* support;
    MovieImpl* movie;
    unsigned __int64 flags;
};

namespace AS3 {

// src: reasoned from the second virtual destructor entry.
class MovieRootInterface {
public:
    virtual ~MovieRootInterface();
};

// src: PC_PDB_2019 0x142077310
// The secondary interface shares MovieRoot's deleting destructor.
class MovieRoot : public ASMovieRootBase, public MovieRootInterface {
public:
    template <class Support>
    explicit MovieRoot(Support* support) : ASMovieRootBase(support) {}

    virtual ~MovieRoot();
};

// src: reasoned MovieRoot destructor adjustment for the secondary interface.
// Q14: Instantiate the constructor to emit the secondary virtual table and its thunk.
template MovieRoot::MovieRoot(ASSupport* support);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420752e4

// @f4 0x1420752f0
namespace f4m_1420752f0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct MovieRootPrimaryBase_1420752f0 {
    virtual ~MovieRootPrimaryBase_1420752f0();
    char pad[0x30];
};

struct MovieRootSecondaryBase_1420752f0 {
    virtual ~MovieRootSecondaryBase_1420752f0();
};

class MovieRoot : public MovieRootPrimaryBase_1420752f0, public MovieRootSecondaryBase_1420752f0 {
public:
    // src: RTTI 0x1420752f0
    virtual ~MovieRoot();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable_1420752f0() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420752f0<Scaleform::GFx::AS3::MovieRoot>();
}   // namespace f4m_1420752f0

// @f4 0x1420752fc
namespace f4m_1420752fc {
struct ThunkPrimaryBase_1420752fc {
    virtual ~ThunkPrimaryBase_1420752fc();
    virtual void FUN_142077860();
    char pad[0x10];
};

struct ThunkSecondaryBase_1420752fc {
    virtual void FUN_142077860();
};

class ThunkOwner_1420752fc : public ThunkPrimaryBase_1420752fc, public ThunkSecondaryBase_1420752fc {
public:
    // src: REASONED 0x1420752fc
    virtual void FUN_142077860();
};

template <class T>
void InstantiateVtable_1420752fc() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420752fc<ThunkOwner_1420752fc>();
}   // namespace f4m_1420752fc

// @f4 0x142075314
namespace f4m_142075314 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: Reasoned from the secondary base adjustment in the Stage destructor.
struct StagePrimaryBase
{
    virtual ~StagePrimaryBase();
    void* displayObject;
    void* scriptObject;
};

struct StageSecondaryBase
{
    virtual ~StageSecondaryBase();
};

// src: PC_PDB_2019 0x142075314
// The secondary base shares the complete object's deleting destructor.
class Stage : public StagePrimaryBase, public StageSecondaryBase
{
public:
    virtual ~Stage();
    template<class T>
    explicit Stage(T* object)
    {
        displayObject = object;
        scriptObject = nullptr;
    }
};

class DisplayObject;
template Stage::Stage(DisplayObject*);

}
}
}
}   // namespace f4m_142075314

// @f4 0x142075320
namespace f4m_142075320 {
struct Obj {
    void* m_value;
};

void FUN_142075320(Obj* self) { self->m_value = 0; }
}   // namespace f4m_142075320

// @f4 0x142075330
namespace f4m_142075330 {
extern "C" void FUN_142069680(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_142075330(unsigned int flag);
};

void *ObjectStub::FUN_142075330(unsigned int flag)
{
    FUN_142069680(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_142075330

// @f4 0x142075370
namespace f4m_142075370 {
extern "C" void* DAT_146577eb0;

typedef void (*FUN_VTABLE_FUNC_142075370)(void*, void*);

struct FUN_142075370_Struct
{
    void* unk00;
};

extern "C" FUN_142075370_Struct* FUN_142075370(FUN_142075370_Struct* self, uint32_t flags)
{
    void* mgr = DAT_146577eb0;
    FUN_VTABLE_FUNC_142075370 func = reinterpret_cast<FUN_VTABLE_FUNC_142075370>(
        reinterpret_cast<void**>(*reinterpret_cast<void**>(mgr))[0xc]);
    func(mgr, self->unk00);

    if ((flags & 1) != 0) {
        void* mgr2 = DAT_146577eb0;
        FUN_VTABLE_FUNC_142075370 func2 = reinterpret_cast<FUN_VTABLE_FUNC_142075370>(
            reinterpret_cast<void**>(*reinterpret_cast<void**>(mgr2))[0xc]);
        func2(mgr2, self);
    }

    return self;
}
}   // namespace f4m_142075370

// @f4 0x1420753c0
namespace f4m_1420753c0 {
extern "C" void* DAT_146577eb0;

typedef void (*FUN_VTABLE_FUNC_142075370)(void*, void*);

struct FUN_142075370_Struct
{
    void* unk00;
};

extern "C" FUN_142075370_Struct* FUN_1420753c0(FUN_142075370_Struct* self, uint32_t flags)
{
    void* mgr = DAT_146577eb0;
    FUN_VTABLE_FUNC_142075370 func = reinterpret_cast<FUN_VTABLE_FUNC_142075370>(
        reinterpret_cast<void**>(*reinterpret_cast<void**>(mgr))[0xc]);
    func(mgr, self->unk00);

    if ((flags & 1) != 0) {
        void* mgr2 = DAT_146577eb0;
        FUN_VTABLE_FUNC_142075370 func2 = reinterpret_cast<FUN_VTABLE_FUNC_142075370>(
            reinterpret_cast<void**>(*reinterpret_cast<void**>(mgr2))[0xc]);
        func2(mgr2, self);
    }

    return self;
}
}   // namespace f4m_1420753c0

// @f4 0x142075410
namespace f4m_142075410 {
extern "C" void* DAT_146577eb0;

typedef void (*FUN_VTABLE_FUNC_142075370)(void*, void*);

struct FUN_142075370_Struct
{
    void* unk00;
};

extern "C" FUN_142075370_Struct* FUN_142075410(FUN_142075370_Struct* self, uint32_t flags)
{
    void* mgr = DAT_146577eb0;
    FUN_VTABLE_FUNC_142075370 func = reinterpret_cast<FUN_VTABLE_FUNC_142075370>(
        reinterpret_cast<void**>(*reinterpret_cast<void**>(mgr))[0xc]);
    func(mgr, self->unk00);

    if ((flags & 1) != 0) {
        void* mgr2 = DAT_146577eb0;
        FUN_VTABLE_FUNC_142075370 func2 = reinterpret_cast<FUN_VTABLE_FUNC_142075370>(
            reinterpret_cast<void**>(*reinterpret_cast<void**>(mgr2))[0xc]);
        func2(mgr2, self);
    }

    return self;
}
}   // namespace f4m_142075410

// @f4 0x142075460
namespace f4m_142075460 {
extern "C" void FUN_142067a20(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_142075460(unsigned int flag);
};

void *ObjectStub::FUN_142075460(unsigned int flag)
{
    FUN_142067a20(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_142075460

// @f4 0x1420754a0
namespace f4m_1420754a0 {
extern "C" void* DAT_146577eb0;

struct Cls_1420754a0 {
    void* ptr;
};

extern "C" Cls_1420754a0* FUN_1420754a0(Cls_1420754a0* self, uint32_t flags)
{
    void* p = self->ptr;
    if (p != nullptr) {
        void* obj = DAT_146577eb0;
        void** vtbl = *reinterpret_cast<void***>(obj);
        typedef void (*Fn)(void*, void*);
        Fn fn = reinterpret_cast<Fn>(vtbl[0x60 / 8]);
        fn(obj, p);
    }
    if (flags & 1) {
        void* obj = DAT_146577eb0;
        void** vtbl = *reinterpret_cast<void***>(obj);
        typedef void (*Fn)(void*, void*);
        Fn fn = reinterpret_cast<Fn>(vtbl[0x60 / 8]);
        fn(obj, self);
    }
    return self;
}
}   // namespace f4m_1420754a0

// @f4 0x1420754f0
namespace f4m_1420754f0 {
// State bag held by the render context data. // src: PDB 1.10.155
struct StateBag {
	size_t ArraySize;
};

// Render context data mix-in whose scalar deleting destructor this is. // src: PDB 1.10.155
// Name: ContextData_ImplMixin<TreeShape::NodeData,TreeNode::NodeData>::`scalar deleting destructor'. // src: PDB 1.10.155
struct ContextDataImpl {
	char reserved[0x40];
	StateBag States;
};

extern "C" void FUN_1421cc050(StateBag* states);
extern "C" void FUN_14213e730(ContextDataImpl* self);
extern "C" void FUN_140003110(void* ptr);

ContextDataImpl* FUN_1420754f0(ContextDataImpl* self, int flags)
{
	StateBag* states = &self->States;
	if (states->ArraySize != 0)
		FUN_1421cc050(states);
	FUN_14213e730(self);
	if ((flags & 1) != 0)
		FUN_140003110(self);
	return self;
}
}   // namespace f4m_1420754f0

// @f4 0x142075540
namespace f4m_142075540 {
void FreeDefaultAlignedAllocation(void* p);
void FUN_142067a20(void* object);

class Pool_142075540
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Release(void* object);     // 0x60
};

extern Pool_142075540* DAT_146577eb0;

class Holder_142075540
{
public:
    ~Holder_142075540()
    {
        void* p = object;
        if (p)
        {
            if (active)
            {
                active = false;
                FUN_142067a20(p);
                DAT_146577eb0->Release(p);
            }
            object = 0;
        }
        active = false;
    }

    static void operator delete(void* memory) throw()
    {
        FreeDefaultAlignedAllocation(memory);
    }

    void* FUN_142075540(uint32_t flags);

    void* unknown00;    // 0x00
    void* object;       // 0x08
    bool active;        // 0x10
};

void* Holder_142075540::FUN_142075540(uint32_t flags)
{
    this->Holder_142075540::~Holder_142075540();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142075540

// @f4 0x1420755b0
namespace f4m_1420755b0 {
extern "C" void FUN_1420c6790(void* self);
extern "C" void FUN_140003110(void* ptr);

struct Cls_1420755b0 {
    uint8_t unk00[8];
    void* ptr08;
};

extern "C" Cls_1420755b0* FUN_1420755b0(Cls_1420755b0* self, uint32_t flags)
{
    void* p = self->ptr08;
    if (p != nullptr) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptr08 = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else {
            uint32_t v = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x20);
            if ((v & 0x3FFFFF) != 0) {
                v = v - 1;
                *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x20) = v;
                FUN_1420c6790(p);
            }
        }
    }
    if (flags & 1) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_1420755b0

// @f4 0x142075610
namespace f4m_142075610 {
extern "C" void FUN_142128e20(void* ptr);
extern "C" void FUN_140003110(void* ptr);

struct Cls_142075610 {
    uint64_t unk00;
    void* unk08;
};

extern "C" Cls_142075610* FUN_142075610(Cls_142075610* self, uint32_t flags)
{
    void* ptr = self->unk08;
    if (ptr != nullptr) {
        FUN_142128e20(ptr);
    }
    if (flags & 1) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_142075610

// @f4 0x142075650
namespace f4m_142075650 {
void FUN_142068ad0(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142075650(void* apArg1, int apArg2)
{
    FUN_142068ad0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142075650

// @f4 0x142075680
namespace f4m_142075680 {
// FUN_142075680: deleting destructor: drops the tagged value reference (a tagged pointer loses
// its tag bit's extra count; an object loses one reference and is checked for release), then
// frees the object when asked.

struct TaggedTarget
{
    void FUN_1420c6790();

    unsigned char pad00[0x20];
    unsigned int refBits;
};

void FreeDefaultAlignedAllocation(void* a_block);

struct TaggedValueHolder
{
    TaggedValueHolder* FUN_142075680(unsigned int a_flags);

    unsigned char pad00[0x10];
    unsigned long long tagged;
};

TaggedValueHolder* TaggedValueHolder::FUN_142075680(unsigned int a_flags)
{
    unsigned long long value = tagged;
    if (value) {
        if (value & 1) {
            tagged = value - 1;
        } else {
            TaggedTarget* target = reinterpret_cast<TaggedTarget*>(value);
            unsigned int bits = target->refBits;
            if (bits & 0x3fffff) {
                target->refBits = bits - 1;
                target->FUN_1420c6790();
            }
        }
    }
    if (a_flags & 1) {
        FreeDefaultAlignedAllocation(this);
    }
    return this;
}
}   // namespace f4m_142075680

// @f4 0x1420756e0
namespace f4m_1420756e0 {
extern "C" void FUN_1420c6790(void* self);
extern "C" void FUN_1421aca00(void* self);
extern "C" void FUN_140003110(void* ptr);

struct Cls_1420756e0 {
    void* unk00;
    void* unk08;
};

extern "C" Cls_1420756e0* FUN_1420756e0(Cls_1420756e0* self, uint32_t flags)
{
    void* p = self->unk08;
    if (p != nullptr) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->unk08 = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else {
            uint32_t v = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x20);
            if ((v & 0x3FFFFF) != 0) {
                v = v - 1;
                *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x20) = v;
                FUN_1420c6790(p);
            }
        }
    }
    void* q = self->unk00;
    if (--*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(q) + 0x18) == 0) {
        FUN_1421aca00(q);
    }
    if (flags & 1) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_1420756e0

// @f4 0x142075750
namespace f4m_142075750 {
extern "C" void FUN_1420c6790(void* self);
extern "C" void FUN_1421aca00(void* self);
extern "C" void FUN_140003110(void* ptr);

struct Cls_1420756e0 {
    void* unk00;
    void* unk08;
};

extern "C" Cls_1420756e0* FUN_142075750(Cls_1420756e0* self, uint32_t flags)
{
    void* p = self->unk08;
    if (p != nullptr) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->unk08 = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else {
            uint32_t v = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x20);
            if ((v & 0x3FFFFF) != 0) {
                v = v - 1;
                *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x20) = v;
                FUN_1420c6790(p);
            }
        }
    }
    void* q = self->unk00;
    if (--*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(q) + 0x18) == 0) {
        FUN_1421aca00(q);
    }
    if (flags & 1) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_142075750

// @f4 0x1420757c0
namespace f4m_1420757c0 {
extern "C" void FUN_1421aca00(void* self);
extern "C" void FUN_140003110(void* ptr);

struct RefCounted_1420757c0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

struct Holder_1420757c0 {
    RefCounted_1420757c0* ptr;
};

extern "C" Holder_1420757c0* FUN_1420757c0(Holder_1420757c0* self, uint32_t flags)
{
    RefCounted_1420757c0* obj = self->ptr;
    if (obj != nullptr) {
        if (--obj->refCount == 0) {
            FUN_1421aca00(obj);
        }
    }
    if ((flags & 1) != 0) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_1420757c0

// @f4 0x142075800
namespace f4m_142075800 {
extern "C" void FUN_1421aca00(void* self);
extern "C" void FUN_140003110(void* ptr);

struct Cls_142075800 {
    void* unk00;
};

extern "C" Cls_142075800* FUN_142075800(Cls_142075800* self, uint32_t flags)
{
    uint8_t* inner = static_cast<uint8_t*>(self->unk00);
    if (--*reinterpret_cast<int32_t*>(inner + 0x18) == 0) {
        FUN_1421aca00(inner);
    }
    if (flags & 1) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_142075800

// @f4 0x142075840
namespace f4m_142075840 {
void FUN_142068c40(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142075840(void* apArg1, int apArg2)
{
    FUN_142068c40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142075840

// @f4 0x142075870
namespace f4m_142075870 {
// A heap object whose reference count lives in the word at +0x20.  src: RTTI
struct RefCounted {
    char reserved[0x20];
    uint32_t refCount;
};

// Releases one reference to a counted object.  src: shared symbol map
extern "C" void FUN_1420c6790(RefCounted* target);
// Frees a block obtained from the engine's default aligned allocator.  src: shared symbol map
void FreeDefaultAlignedAllocation(void* block);

// A holder of a tagged reference.  Bit 0 of the reference marks an untagged,
// non-counted reference; a clear bit marks a heap object with a packed count.
// src: reasoned name
class TaggedRefHolder {
public:
    void* unk00;
    RefCounted* reference;  // +0x08

    TaggedRefHolder* Release(uint32_t flags);
};

TaggedRefHolder* TaggedRefHolder::Release(uint32_t flags)
{
    RefCounted* target = this->reference;
    if (target != nullptr) {
        if (((uintptr_t)target & 1) != 0) {
            this->reference = (RefCounted*)((uintptr_t)target - 1);
        } else {
            uint32_t refs = target->refCount;
            if ((refs & 0x3fffff) != 0) {
                target->refCount = refs - 1;
                FUN_1420c6790(target);
            }
        }
    }
    if (flags & 1) {
        FreeDefaultAlignedAllocation(this);
    }
    return this;
}
}   // namespace f4m_142075870

// @f4 0x1420758d0
namespace f4m_1420758d0 {
extern "C" void FUN_1421aca00(void* self);
extern "C" void FUN_140003110(void* ptr);

struct RefCounted_1420757c0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

struct Holder_1420757c0 {
    RefCounted_1420757c0* ptr;
};

extern "C" Holder_1420757c0* FUN_1420758d0(Holder_1420757c0* self, uint32_t flags)
{
    RefCounted_1420757c0* obj = self->ptr;
    if (obj != nullptr) {
        if (--obj->refCount == 0) {
            FUN_1421aca00(obj);
        }
    }
    if ((flags & 1) != 0) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_1420758d0

// @f4 0x142075910
namespace f4m_142075910 {
extern "C" void FUN_14210ec90(void* ptr);
extern "C" void FUN_140003110(void* ptr);

struct Cls_142075910 {
    void* unk00;
};

extern "C" Cls_142075910* FUN_142075910(Cls_142075910* self, uint32_t flags)
{
    if (self->unk00 != nullptr) {
        FUN_14210ec90(self->unk00);
    }
    if ((flags & 1) != 0) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_142075910

// @f4 0x142075950
namespace f4m_142075950 {
extern "C" void FUN_14210ecb0(void* ptr);
extern "C" void FUN_140003110(void* ptr);

struct Cls_142075910 {
    void* unk00;
};

extern "C" Cls_142075910* FUN_142075950(Cls_142075910* self, uint32_t flags)
{
    if (self->unk00 != nullptr) {
        FUN_14210ecb0(self->unk00);
    }
    if ((flags & 1) != 0) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_142075950

// @f4 0x142075990
namespace f4m_142075990 {
extern "C" void FUN_14210ecb0(void* ptr);
extern "C" void FUN_140003110(void* ptr);

struct Cls_142075910 {
    void* unk00;
};

extern "C" Cls_142075910* FUN_142075990(Cls_142075910* self, uint32_t flags)
{
    if (self->unk00 != nullptr) {
        FUN_14210ecb0(self->unk00);
    }
    if ((flags & 1) != 0) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_142075990

// @f4 0x1420759d0
namespace f4m_1420759d0 {
extern "C" void FUN_14210ead0(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_1420759d0(unsigned int flag);
};

void *ObjectStub::FUN_1420759d0(unsigned int flag)
{
    FUN_14210ead0(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_1420759d0

// @f4 0x142075a10
namespace f4m_142075a10 {
extern "C" void FUN_14210ead0(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_142075a10(unsigned int flag);
};

void *ObjectStub::FUN_142075a10(unsigned int flag)
{
    FUN_14210ead0(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_142075a10

// @f4 0x142075a50
namespace f4m_142075a50 {
extern "C" void FUN_14210ead0(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_142075a50(unsigned int flag);
};

void *ObjectStub::FUN_142075a50(unsigned int flag)
{
    FUN_14210ead0(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_142075a50

// @f4 0x142075a90
namespace f4m_142075a90 {
extern "C" void FUN_14210ead0(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_142075a90(unsigned int flag);
};

void *ObjectStub::FUN_142075a90(unsigned int flag)
{
    FUN_14210ead0(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_142075a90

// @f4 0x142075ad0
namespace f4m_142075ad0 {
extern "C" void FUN_14210ead0(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_142075ad0(unsigned int flag);
};

void *ObjectStub::FUN_142075ad0(unsigned int flag)
{
    FUN_14210ead0(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_142075ad0

// @f4 0x142075b10
namespace f4m_142075b10 {
extern "C" void FUN_14210ead0(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_142075b10(unsigned int flag);
};

void *ObjectStub::FUN_142075b10(unsigned int flag)
{
    FUN_14210ead0(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_142075b10

// @f4 0x142075b50
namespace f4m_142075b50 {
extern "C" void FUN_14210ead0(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_142075b50(unsigned int flag);
};

void *ObjectStub::FUN_142075b50(unsigned int flag)
{
    FUN_14210ead0(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_142075b50

// @f4 0x142075b90
namespace f4m_142075b90 {
extern "C" void* DAT_142eaf388;
extern "C" void* DAT_146577eb0;

extern "C" void* FUN_142075b90(void* self, uint32_t flags)
{
    *reinterpret_cast<void**>(self) = &DAT_142eaf388;
    if (flags & 1) {
        void* mgr = DAT_146577eb0;
        void** vtable = *reinterpret_cast<void***>(mgr);
        reinterpret_cast<void(*)(void*, void*)>(vtable[0xC])(mgr, self);
    }
    return self;
}
}   // namespace f4m_142075b90

// @f4 0x142075bd0
namespace f4m_142075bd0 {
extern "C" void FUN_14210eae0(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_142075bd0(unsigned int flag);
};

void *ObjectStub::FUN_142075bd0(unsigned int flag)
{
    FUN_14210eae0(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_142075bd0

// @f4 0x142075c10
namespace f4m_142075c10 {
extern "C" void FUN_14210eae0(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_142075c10(unsigned int flag);
};

void *ObjectStub::FUN_142075c10(unsigned int flag)
{
    FUN_14210eae0(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_142075c10

// @f4 0x142075c50
namespace f4m_142075c50 {
extern "C" void FUN_14210ead0(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_142075c50(unsigned int flag);
};

void *ObjectStub::FUN_142075c50(unsigned int flag)
{
    FUN_14210ead0(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_142075c50

// @f4 0x142075c90
namespace f4m_142075c90 {
extern "C" void FUN_14210ead0(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_142075c90(unsigned int flag);
};

void *ObjectStub::FUN_142075c90(unsigned int flag)
{
    FUN_14210ead0(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_142075c90

// @f4 0x142075cd0
namespace f4m_142075cd0 {
extern "C" void FUN_14210ead0(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_142075cd0(unsigned int flag);
};

void *ObjectStub::FUN_142075cd0(unsigned int flag)
{
    FUN_14210ead0(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_142075cd0

// @f4 0x142075d10
namespace f4m_142075d10 {
extern "C" void FUN_14210ead0(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_142075d10(unsigned int flag);
};

void *ObjectStub::FUN_142075d10(unsigned int flag)
{
    FUN_14210ead0(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_142075d10

// @f4 0x142075d50
namespace f4m_142075d50 {
extern "C" void FUN_14210eae0(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_142075d50(unsigned int flag);
};

void *ObjectStub::FUN_142075d50(unsigned int flag)
{
    FUN_14210eae0(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_142075d50

// @f4 0x142075d90
namespace f4m_142075d90 {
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

void* FUN_142075d90(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142075d90

// @f4 0x142075dd0
namespace f4m_142075dd0 {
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

void* FUN_142075dd0(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142075dd0

// @f4 0x142075e10
namespace f4m_142075e10 {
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
void FUN_14206a070(void*, int);

void* FUN_142075e10(void* apArg1, int apArg2)
{
    FUN_14206a070(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142075e10

// @f4 0x142075e50
namespace f4m_142075e50 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void FUN_140003110(void*);
void FUN_1420c6790(void*, int);

void* FUN_142075e50(Object* apArg1, int apArg2)
{
    if (apArg1->m0 != 0)
    {
        if ((((unsigned __int64)apArg1->m0) & 1) != 0)
        {
            apArg1->m0 = (Object2*)((uint8_t*)apArg1->m0 - 1);
        }
        else
        {
            if ((apArg1->m0->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m0;
                apArg1->m0->m20 = apArg1->m0->m20 - 1;
                FUN_1420c6790(value2, apArg2);
            }
        }
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142075e50

// @f4 0x142075eb0
namespace f4m_142075eb0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct SPtr_ASStringNode;
struct Object2_142075eb0;

struct SPtr_ASStringNode
{
    Object2_142075eb0* m0; // +0x0
};

struct Object2_142075eb0
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

void FUN_140003110(void*);
void FUN_1421aca00(void*, int);

// src: PC_PDB_2019 0x142075eb0 (Scaleform::GFx::AS3::SPtr<Scaleform::GFx::ASStringNode> scalar deleting destructor)
void* SPtr_ASStringNode_ScalarDeletingDestructor(SPtr_ASStringNode* self, int flags)
{
    if (self->m0 != 0)
    {
        if ((((unsigned __int64)self->m0) & 1) != 0)
        {
            self->m0 = (Object2_142075eb0*)((uint8_t*)self->m0 - 1);
        }
        else
        {
            void* value2 = self->m0;
            if (--self->m0->m18 == 0)
            {
                FUN_1421aca00(value2, flags);
            }
        }
    }
    if ((flags & 1) != 0)
    {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_142075eb0

// @f4 0x142075f00
namespace f4m_142075f00 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void FUN_140003110(void*);
void FUN_1420c6790(void*, int);

void* FUN_142075f00(Object* apArg1, int apArg2)
{
    if (apArg1->m0 != 0)
    {
        if ((((unsigned __int64)apArg1->m0) & 1) != 0)
        {
            apArg1->m0 = (Object2*)((uint8_t*)apArg1->m0 - 1);
        }
        else
        {
            if ((apArg1->m0->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m0;
                apArg1->m0->m20 = apArg1->m0->m20 - 1;
                FUN_1420c6790(value2, apArg2);
            }
        }
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142075f00

// @f4 0x142075f60
namespace f4m_142075f60 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void FUN_140003110(void*);
void FUN_1420c6790(void*, int);

void* FUN_142075f60(Object* apArg1, int apArg2)
{
    if (apArg1->m0 != 0)
    {
        if ((((unsigned __int64)apArg1->m0) & 1) != 0)
        {
            apArg1->m0 = (Object2*)((uint8_t*)apArg1->m0 - 1);
        }
        else
        {
            if ((apArg1->m0->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m0;
                apArg1->m0->m20 = apArg1->m0->m20 - 1;
                FUN_1420c6790(value2, apArg2);
            }
        }
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142075f60

// @f4 0x142075fc0
namespace f4m_142075fc0 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void FUN_140003110(void*);
void FUN_1420c6790(void*, int);

void* FUN_142075fc0(Object* apArg1, int apArg2)
{
    if (apArg1->m0 != 0)
    {
        if ((((unsigned __int64)apArg1->m0) & 1) != 0)
        {
            apArg1->m0 = (Object2*)((uint8_t*)apArg1->m0 - 1);
        }
        else
        {
            if ((apArg1->m0->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m0;
                apArg1->m0->m20 = apArg1->m0->m20 - 1;
                FUN_1420c6790(value2, apArg2);
            }
        }
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142075fc0
