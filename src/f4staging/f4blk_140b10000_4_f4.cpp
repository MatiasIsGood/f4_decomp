// src/f4staging/f4blk_140b10000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x140b14380
namespace f4m_140b14380 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ScopedMemoryContext_140b14380
{
    explicit ScopedMemoryContext_140b14380(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140b14380() throw() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

class Allocator_140b14380
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void* Allocate(size_t size, uint32_t alignment) throw();
};
extern Allocator_140b14380* DAT_146577eb0;

class __declspec(novtable) SWFToCodeFunctionHandler
{
public:
    virtual void Dummy0();
    uint64_t field08;
};

class __declspec(novtable) BSInputEventUser
{
public:
    virtual void Dummy1();
    uint64_t field18;
};

class GameMenuBase_FUN_140b178e0 : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    GameMenuBase_FUN_140b178e0(uint32_t flag) throw();
    uint8_t pad[0x810 - 0x20];
};

class BSTArrayHeapAllocator_FUN_141b10fd0
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
    void* data;
    uint32_t capacity;
};

class BSTArrayBase_FUN_141b10d00
{
public:
    BSTArrayBase_FUN_141b10d00() throw();
    uint32_t size;
};

template <class T>
class Array_140b10c70 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
};

class CookingMenu : public GameMenuBase_FUN_140b178e0
{
public:
    CookingMenu() throw() : GameMenuBase_FUN_140b178e0(1) { flags[0] = 0; flags[1] = 0; }
    static void* operator new(size_t size) throw() { return DAT_146577eb0->Allocate(size, 0); }
    virtual void Dummy2();

    Array_140b10c70<void*> items;   // 0x810
    uint8_t flags[2];               // 0x828
};

CookingMenu* FUN_140b14380()
{
    ScopedMemoryContext_140b14380 scope(0x42);
    return new CookingMenu();
}
}   // namespace f4m_140b14380

// @f4 0x140b14dc0
#pragma push_macro("BSInputEventUser_140b14dc0")
#pragma push_macro("BSScaleformManager_140b14dc0")
#pragma push_macro("ExamineConfirmMenu_140b14dc0")
#pragma push_macro("FUN_140b14dc0")
#pragma push_macro("GameMenuBase_140b14dc0")
#pragma push_macro("IMenu_140b14dc0")
#pragma push_macro("Movie_140b14dc0")
#pragma push_macro("Ptr_140b14dc0")
#pragma push_macro("SWFToCodeFunctionHandler_140b14dc0")
#pragma push_macro("ScaleModeType_140b14dc0")
#pragma push_macro("Value_140b14dc0")
namespace f4m_140b14dc0 {
// addr: 0x140b14dc0
// src: RTTI, PC_PDB_2019 0x140b14dc0

#define Value_140b14dc0 Value
#define Ptr_140b14dc0 Ptr
#define ScaleModeType_140b14dc0 ScaleModeType
#define Movie_140b14dc0 Movie
#define GameMenuBase_140b14dc0 GameMenuBase
#define IMenu_140b14dc0 IMenu
#define BSScaleformManager_140b14dc0 BSScaleformManager
#define SWFToCodeFunctionHandler_140b14dc0 SWFToCodeFunctionHandler
#define BSInputEventUser_140b14dc0 BSInputEventUser
#define ExamineConfirmMenu_140b14dc0 ExamineConfirmMenu
#define FUN_140b14dc0 ExamineConfirmMenu

// ExamineConfirmMenu constructor: runs the base constructor, clears the confirm value,
// sets the menu flags, loads the movie and plays the popup sound.

namespace Scaleform {
template <class T> class Ptr_140b14dc0 { public: T* pObject; };
namespace GFx {
class Movie_140b14dc0 {
public:
    enum ScaleModeType_140b14dc0 { SM_NoScale, SM_ShowAll, SM_ExactFit, SM_NoBorder };
};
class Value_140b14dc0 {
public:
    Value_140b14dc0() : pObjectInterface(0), Type(0) {}
    void* pObjectInterface;
    uint32_t Type;
    uint32_t pad;
    void* mValue;
};
} }

class SWFToCodeFunctionHandler_140b14dc0 {
public:
    virtual ~SWFToCodeFunctionHandler_140b14dc0();
    uint64_t refCount;
};

class BSInputEventUser_140b14dc0 {
public:
    virtual ~BSInputEventUser_140b14dc0();
    uint64_t inputEventHandlingEnabled;
};

class IMenu_140b14dc0 : public SWFToCodeFunctionHandler_140b14dc0, public BSInputEventUser_140b14dc0 {
public:
    uint8_t unk20[0x40 - 0x20];
    Scaleform::Ptr_140b14dc0<Scaleform::GFx::Movie_140b14dc0> uiMovie;
    uint8_t unk48[0x58 - 0x48];
    uint32_t menuFlags;
    uint8_t unk5c[0x64 - 0x5c];
    uint8_t depthPriority;
    uint8_t unk65[0x70 - 0x65];
};

class GameMenuBase_140b14dc0 : public IMenu_140b14dc0 {
public:
    uint8_t unk70[0xe0 - 0x70];
protected:
    GameMenuBase_140b14dc0();
};

class BSScaleformManager_140b14dc0 {
public:
    bool LoadMovie(IMenu_140b14dc0& arMenu, Scaleform::Ptr_140b14dc0<Scaleform::GFx::Movie_140b14dc0>& arMovie, const char* apFileName, const char* apPathToMenu, Scaleform::GFx::Movie_140b14dc0::ScaleModeType_140b14dc0 aScaleMode, float afBackgroundAlpha);
};

namespace UIUtils { void PlayMenuSound(const char* apSoundName); }

extern BSScaleformManager_140b14dc0* DAT_1458de410;
extern uint8_t DAT_145a67189;

class ExamineConfirmMenu_140b14dc0 : public GameMenuBase_140b14dc0 {
public:
    Scaleform::GFx::Value_140b14dc0 ConfirmObj;
    uint8_t unk100[0x20];
    FUN_140b14dc0();
    virtual ~ExamineConfirmMenu_140b14dc0();
};

ExamineConfirmMenu_140b14dc0::FUN_140b14dc0()
{
    menuFlags |= 0x8419;
    DAT_1458de410->LoadMovie(*this, uiMovie, "ExamineConfirmMenu", "root1.Menu_mc", Scaleform::GFx::Movie::SM_NoBorder, 0.0f);
    depthPriority = 0x11;
    DAT_145a67189 = 0;
    UIUtils::PlayMenuSound("UIMenuPopUpGeneric");
}
}   // namespace f4m_140b14dc0
#pragma pop_macro("BSInputEventUser_140b14dc0")
#pragma pop_macro("BSScaleformManager_140b14dc0")
#pragma pop_macro("ExamineConfirmMenu_140b14dc0")
#pragma pop_macro("FUN_140b14dc0")
#pragma pop_macro("GameMenuBase_140b14dc0")
#pragma pop_macro("IMenu_140b14dc0")
#pragma pop_macro("Movie_140b14dc0")
#pragma pop_macro("Ptr_140b14dc0")
#pragma pop_macro("SWFToCodeFunctionHandler_140b14dc0")
#pragma pop_macro("ScaleModeType_140b14dc0")
#pragma pop_macro("Value_140b14dc0")
