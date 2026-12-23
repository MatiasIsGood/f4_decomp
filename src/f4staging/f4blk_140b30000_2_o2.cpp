// src/f4staging/f4blk_140b30000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "BSSpinLock.h"

// @f4 0x140b321e0
namespace f4m_140b321e0 {
void FUN_1420db0e0(char*, char*, void*, uint32_t, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140b321e0(char* p0, void* p1)
{
    char* v1 = *reinterpret_cast<char**>((p0 + 0x10));
    char* v2 = *reinterpret_cast<char**>(p0);
    FUN_1420db0e0(v2, v1, p1, 0, 0xFFFFFFFF);
}
}   // namespace f4m_140b321e0

// @f4 0x140b32210
namespace f4m_140b32210 {
void FUN_1420db0e0(char*, char*, void*, uint32_t, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140b32210(char* p0, void* p1, uint32_t p2, uint32_t p3)
{
    char* v1 = *reinterpret_cast<char**>((p0 + 0x10));
    char* v2 = *reinterpret_cast<char**>(p0);
    FUN_1420db0e0(v2, v1, p1, p2, p3);
}
}   // namespace f4m_140b32210

// @f4 0x140b325a0
namespace f4m_140b325a0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint8_t DAT_142d1ce98[];
extern uint8_t DAT_142d1cf48[];
extern void FUN_141b10fc0(uint64_t);
extern void FUN_141b111f0(uint64_t);
extern void FUN_141b11250(uint64_t);
extern void FUN_141b11720(uint64_t);
extern void FUN_141b11790(uint64_t);
extern void FUN_141b41e60(uint64_t);
extern void FUN_14210ed80(uint64_t);

void FUN_140b325a0(uint64_t *argument1)
{
  uint64_t *value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142d1ce98);
  argument1[2] = reinterpret_cast<uint64_t>(DAT_142d1cf48);
  if (*(char *)(argument1 + 0x1b) != '\0') {
    FUN_141b41e60((uint64_t)(argument1 + 0x1a));
    *(uint8_t *)(argument1 + 0x1b) = 0;
  }
  if (argument1[0x16] != 0) {
    FUN_141b11720((uint64_t)(argument1 + 0x16));
    *(uint32_t *)(argument1 + 0x18) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 0x18));
  FUN_141b11790((uint64_t)(argument1 + 0x16));
  if (argument1[0x13] != 0) {
    FUN_141b11720((uint64_t)(argument1 + 0x13));
    *(uint32_t *)(argument1 + 0x15) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 0x15));
  FUN_141b11790((uint64_t)(argument1 + 0x13));
  value1 = (uint64_t *)argument1[0x12];
  if (value1 != (uint64_t *)0x0) {
    ((Callback2V)(*(uint64_t *)*value1))((uint64_t)(value1), (uint64_t)(1));
  }
  value1 = (uint64_t *)argument1[0x11];
  if (value1 != (uint64_t *)0x0) {
    ((Callback2V)(*(uint64_t *)*value1))((uint64_t)(value1), (uint64_t)(1));
  }
  if (argument1[0xe] != 0) {
    FUN_141b111f0((uint64_t)(argument1 + 0xe));
    *(uint32_t *)(argument1 + 0x10) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 0x10));
  FUN_141b11250((uint64_t)(argument1 + 0xe));
  FUN_14210ed80((uint64_t)(argument1));
  return;
}
}   // namespace f4m_140b325a0

// @f4 0x140b326d0
namespace f4m_140b326d0 {
// addr: 0x140b326d0
// src: reasoned from disassembly; PC_PDB_2019 0x140b326d0 (GameMenuBase::SetUpButtonBar)

class BSGFxShaderFXTarget;
class ButtonHintBar;

// BSGFxObject::make_unique_ptr<ButtonHintBar, BSGFxShaderFXTarget, char const*>
void FUN_140b32c00(ButtonHintBar*& arResult, BSGFxShaderFXTarget& arParent, const char*& arPath);
// BSGFxShaderFXTarget::CreateAndSetFiltersToHUD
void FUN_1420f1d90(ButtonHintBar* apTarget, int aeColorType, float afScale);
// ButtonHintBar::SetIsTopButtonBar
void FUN_140a01510(ButtonHintBar* apBar, bool abTop);

extern float DAT_142c48d60;

struct ShaderFXArray_140b326d0 {
    BSGFxShaderFXTarget** data;
    uint32_t capacity;
    uint32_t pad0C;
    BSTArrayBase base;
};

struct GameMenuBase_140b326d0 {
    char pad00[0x58];
    uint32_t uiMenuFlags;
    char pad5C[0x14];
    ShaderFXArray_140b326d0 ShaderFXObjects;
    void* spFilterHolder;
    ButtonHintBar* spButtonBar;
};

// IMenu::IsMenuDisplayEnabled
bool FUN_14210f680(const GameMenuBase_140b326d0* apMenu);

void FUN_140b326d0(GameMenuBase_140b326d0* self, BSGFxShaderFXTarget& arParentObject, const char* apButtonBarPath, int aeColorType)
{
    self->uiMenuFlags |= 0x40000;
    FUN_140b32c00(self->spButtonBar, arParentObject, apButtonBarPath);
    if (aeColorType != 0) {
        FUN_1420f1d90(self->spButtonBar, aeColorType, DAT_142c48d60);
    }
    BSGFxShaderFXTarget* target = reinterpret_cast<BSGFxShaderFXTarget*>(self->spButtonBar);
    ShaderFXArray_140b326d0* arr = &self->ShaderFXObjects;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(reinterpret_cast<BSTArrayHeapAllocator*>(arr));
    uint32_t index = arr->base.AddUninitialized(functor, arr->capacity, 8);
    if (index != 0xffffffff) {
        BSGFxShaderFXTarget** slot = &arr->data[index];
        if (slot != NULL) {
            *slot = target;
        }
    }
    if (self->spButtonBar != NULL) {
        FUN_140a01510(self->spButtonBar, (self->uiMenuFlags & 0x80000) > 0 && (self->uiMenuFlags & 0x40) > 0 && FUN_14210f680(self));
    }
}
}   // namespace f4m_140b326d0

// @f4 0x140b327c0
namespace f4m_140b327c0 {
extern "C" void FUN_141b41ed0(void* self, void* other);
extern "C" void FUN_141b41d70(void* self);
extern "C" void FUN_140ae1ff0(void* self);

struct Cls_140b327c0 {
    uint8_t unk00[0x58];
    uint8_t flags58;
    uint8_t unk59[0x77];
    uint8_t unkD0[8];
    uint8_t initialized;
};

extern "C" void FUN_140b327c0(Cls_140b327c0* self, void* other)
{
    uint8_t* sub = self->unkD0;
    if (sub[8] != 0) {
        if (sub != other) {
            FUN_141b41ed0(sub, other);
        }
    } else {
        FUN_141b41d70(sub);
        sub[8] = 1;
    }
    if ((self->flags58 & 0x40) <= 0) {
        return;
    }
    FUN_140ae1ff0(sub);
}
}   // namespace f4m_140b327c0

// @f4 0x140b32820
namespace f4m_140b32820 {
uint64_t FUN_141b41e60(uint64_t);
uint64_t FUN_140ae2030(uint64_t);

void FUN_140b32820(uint64_t arg1)
{
    const uint8_t value61 = *reinterpret_cast<const uint8_t*>(arg1 + 0xd8);
    if (!(value61 == 0)) {
        const uint8_t value181 = *reinterpret_cast<const uint8_t*>(arg1 + 0x58);
        if (!((value181 & 0x40) <= 0)) {
            FUN_140ae2030((arg1 + 0xd0));
        }
    }
    const uint8_t value361 = *reinterpret_cast<const uint8_t*>(arg1 + 0xd8);
    if (!(value361 == 0)) {
        FUN_141b41e60(arg1 + 0xd0);
        *reinterpret_cast<uint8_t*>(arg1 + 0xd8) = 0;
    }
}
}   // namespace f4m_140b32820

// @f4 0x140b32900
namespace f4m_140b32900 {
// A lock taken and released through the two routines.
struct ItemLock {
    void FUN_141b10930() throw();
    void FUN_141b10bf0() throw();
};

// Holds a lock for the length of a scope.
struct ItemLockGuard {
    ItemLockGuard(ItemLock& target) throw() : lock(&target) { lock->FUN_141b10930(); }
    ~ItemLockGuard() throw()
    {
        if (lock) {
            lock->FUN_141b10bf0();
        }
    }

    ItemLock* lock;
};

struct ItemList;
struct ItemFilter;

struct Container {
    void FUN_140ae7120(ItemList* items, ItemFilter* filter) throw();
};

struct ContainerSource {
    Container* FUN_140ae5ca0() throw();
};

// The barter menu.  src: RTTI (the class owning this virtual function)
class BarterMenu {
public:
    void FUN_140b32900();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    ContainerSource source;
    uint8_t unk49;
    uint16_t unk4A;
    uint32_t unk4C;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t items;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t filter;
    uint64_t unkB8;
    uint64_t unkC0;
    ItemLock itemLock;
};

// Refreshes the menu's item list from its container, when there is one, while holding the item lock.
void BarterMenu::FUN_140b32900()
{
    Container* container = source.FUN_140ae5ca0();
    if (container) {
        ItemLockGuard guard(itemLock);
        container->FUN_140ae7120(reinterpret_cast<ItemList*>(&items), reinterpret_cast<ItemFilter*>(&filter));
    }
}
}   // namespace f4m_140b32900

// @f4 0x140b32970
namespace f4m_140b32970 {
class Movie;
template <class T> struct NiRect;

namespace Interface3D {
class Renderer;
}

Interface3D::Renderer* FUN_140ae5ca0(const BSFixedString* name);
void FUN_140ae6c80(Interface3D::Renderer* renderer, Movie* movie, const NiRect<float>& rect);

// The base of the game's menus: its movie at 0x40, its custom renderer's name at 0x48, flags at 0x58 (0x8000: custom rendering).  src: modding community (CommonLibF4 IMenu)
class GameMenuBase {
public:
    void SetViewportRect(const NiRect<float>& rect);

    char unk00[0x40];
    Movie* uiMovie;
    BSFixedString customRendererName;
    char unk50[0x8];
    uint32_t menuFlags;
};

// Passes the menu's viewport to its custom 3D renderer, for menus that render through one.  src: modding community (F4SE 0.6.23)
void GameMenuBase::SetViewportRect(const NiRect<float>& rect)
{
    if (uiMovie && (menuFlags & 0x8000) > 0) {
        Interface3D::Renderer* renderer = FUN_140ae5ca0(&customRendererName);
        if (renderer) {
            FUN_140ae6c80(renderer, uiMovie, rect);
        }
    }
}
}   // namespace f4m_140b32970

// @f4 0x140b329c0
namespace f4m_140b329c0 {
// src: PC_PDB_2019 0x140b329c0
// Game/Interface/Menus/GameMenuBase.cpp
//
// Walks the menu's shader FX objects and appends each one's colour and
// background FX info to the two given arrays.

struct UIShaderFXInfo;

template <uint32_t N>
struct BSTAlignedHeapArrayAllocator
{
    class Allocator
    {
    public:
        void* data;         // 0x00
        uint32_t capacity;  // 0x08
    };
};

class BSGFxShaderFXTarget;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool empty() const { return size == 0; }
    T* begin() const { return empty() ? 0 : (T*)data; }
    T* end() const { return empty() ? 0 : (T*)data + size; }
};

typedef BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator> ShaderFXInfoArray;

class BSGFxShaderFXTarget
{
public:
    virtual void Unk00();  // 0x00
    virtual void AppendShaderFXInfos(ShaderFXInfoArray* apColorFXInfos, ShaderFXInfoArray* apBackgroundFXInfos);  // 0x08
};

class IMenu
{
public:
    virtual void Unk00();

    uint8_t unk08[0x68];  // 0x08
};

class GameMenuBase : public IMenu
{
public:
    BSTArray<BSGFxShaderFXTarget*, BSTArrayHeapAllocator> ShaderFXObjectsA;  // 0x70

private:
    virtual void AppendShaderFXInfos(ShaderFXInfoArray& arColorFXInfosA, ShaderFXInfoArray& arBackgroundFXInfosA) const;
};

void GameMenuBase::AppendShaderFXInfos(ShaderFXInfoArray& arColorFXInfosA, ShaderFXInfoArray& arBackgroundFXInfosA) const
{
    if (ShaderFXObjectsA.size > 0)
    {
        BSGFxShaderFXTarget** pBegin = ShaderFXObjectsA.begin();
        BSGFxShaderFXTarget** pEnd = ShaderFXObjectsA.end();
        for (; pBegin != pEnd; ++pBegin)
            (*pBegin)->AppendShaderFXInfos(&arColorFXInfosA, &arBackgroundFXInfosA);
    }
}
}   // namespace f4m_140b329c0

// @f4 0x140b32a50
namespace f4m_140b32a50 {
extern "C" void FUN_14210f530(void* self, uint32_t flags, uint8_t arg);
extern "C" bool FUN_14210f680(void* self);
extern "C" void FUN_140a01510(void* self, bool flag);

struct Cls_140b32a50 {
    uint8_t unk00[0x58];
    uint32_t unk58;
    uint8_t unk5c[0x34];
    void* unk90;
};

extern "C" void FUN_140b32a50(Cls_140b32a50* self, uint8_t arg)
{
    FUN_14210f530(self, 0x80000U, arg);
    if (self->unk90 == nullptr) {
        return;
    }
    uint32_t eax = self->unk58;
    if ((eax & 0x80000U) > 0 && (eax & 0x40U) > 0 && FUN_14210f680(self)) {
        FUN_140a01510(self->unk90, true);
        return;
    }
    FUN_140a01510(self->unk90, false);
}
}   // namespace f4m_140b32a50

// @f4 0x140b32ac0
namespace f4m_140b32ac0 {
class ButtonHintBar;
class GameMenuBase;

bool FUN_14210f680(GameMenuBase* menu);
void FUN_140a01510(ButtonHintBar* bar, bool visible);

// The base of the game's menus: flags at 0x58, its button hint bar at 0x90.  src: modding community (F4SE GameMenuBase)
class GameMenuBase {
public:
    void OnMenuDisplayStateChanged();

    char unk00[0x58];
    uint32_t menuFlags;
    char unk5C[0x34];
    ButtonHintBar* buttonHintBar;
};

// Shows the button hint bar while the menu is shown with button hints, and hides it otherwise.  src: modding community (F4SE 0.6.23)
void GameMenuBase::OnMenuDisplayStateChanged()
{
    if (buttonHintBar) {
        FUN_140a01510(buttonHintBar, (menuFlags & 0x80000) > 0 && (menuFlags & 0x40) > 0 && FUN_14210f680(this));
    }
}
}   // namespace f4m_140b32ac0

// @f4 0x140b32b20
namespace f4m_140b32b20 {
struct Object {
    uint8_t unknown000[0x58];
    uint32_t flags;
    uint8_t unknown05c[0x34];
    void* target;
};

uint8_t FUN_14210f680();
void FUN_140a01510(void* target, uint8_t value);

void FUN_140b32b20(Object* object)
{
    if (object->target == NULL)
        return;

    uint32_t flags = object->flags;
    if ((flags & 0x80000) > 0 && (flags & 0x40) > 0 && FUN_14210f680())
        FUN_140a01510(object->target, 1);
    else
        FUN_140a01510(object->target, 0);
}
}   // namespace f4m_140b32b20

// @f4 0x140b32b80
namespace f4m_140b32b80 {
class GameMenuBase;

void FUN_14210f5b0(GameMenuBase* menu);
void FUN_140ae1ff0(BSFixedString* hudMode);

// An optional value: the value, then whether it is set.  src: modding community (F4SE BSTOptional)
template <class T>
struct BSTOptional {
    T value;
    bool hasValue;
};

// The base of the game's menus: the HUD mode it asks for at 0xd0.  src: modding community (F4SE GameMenuBase)
class GameMenuBase {
public:
    void OnAddedToMenuStack();

    char unk00[0xd0];
    BSTOptional<BSFixedString> menuHUDMode;
};

// Runs the menu's own handling, then switches the HUD to the menu's HUD mode if it has one.  src: modding community (F4SE 0.6.23)
void GameMenuBase::OnAddedToMenuStack()
{
    FUN_14210f5b0(this);
    if (menuHUDMode.hasValue) {
        FUN_140ae1ff0(&menuHUDMode.value);
    }
}
}   // namespace f4m_140b32b80

// @f4 0x140b32bc0
namespace f4m_140b32bc0 {
class GameMenuBase;

void FUN_14210f5d0(GameMenuBase* menu);
void FUN_140ae2030(BSFixedString* hudMode);

// An optional value: the value, then whether it is set.  src: modding community (F4SE BSTOptional)
template <class T>
struct BSTOptional {
    T value;
    bool hasValue;
};

// The base of the game's menus: the HUD mode it asks for at 0xd0.  src: modding community (F4SE GameMenuBase)
class GameMenuBase {
public:
    void OnRemovedFromMenuStack();

    char unk00[0xd0];
    BSTOptional<BSFixedString> menuHUDMode;
};

// Runs the menu's own handling, then takes the menu's HUD mode off the HUD if it has one.  src: modding community (F4SE 0.6.23)
void GameMenuBase::OnRemovedFromMenuStack()
{
    FUN_14210f5d0(this);
    if (menuHUDMode.hasValue) {
        FUN_140ae2030(&menuHUDMode.value);
    }
}
}   // namespace f4m_140b32bc0

// @f4 0x140b32cd0
namespace f4m_140b32cd0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140b32cd0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140b32cd0

// @f4 0x140b32d60
namespace f4m_140b32d60 {
struct BSGFxShaderFXTarget;  // BSGFxShaderFXTarget
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSGFxShaderFXTarget*, BSTArrayHeapAllocator>
struct BSGFxShaderFXTargetPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140b32d60();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSGFxShaderFXTargetPtrArray::FUN_140b32d60()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140b32d60

// @f4 0x140b32db0
namespace f4m_140b32db0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    uint8_t unk08;
};

void FUN_141b41e60(NiAVObject* object);

void FUN_140b32db0(NiAVObject* apArg1)
{
    if (apArg1->unk08 != 0) {
        FUN_141b41e60(apArg1);
        apArg1->unk08 = 0;
    }
}
}   // namespace f4m_140b32db0

// @f4 0x140b32df0
namespace f4m_140b32df0 {
struct _140b32df0_Base {
    virtual void* ScalarDtor(uint32_t flags) = 0;
};

struct _140b32df0_Ptr {
    _140b32df0_Base* p;

    // src: reasoned name
    _140b32df0_Ptr* __fastcall MoveAssign(_140b32df0_Ptr* rhs);
};

_140b32df0_Ptr* __fastcall _140b32df0_Ptr::MoveAssign(_140b32df0_Ptr* rhs) {
    if (this != rhs) {
        _140b32df0_Base* np = rhs->p;
        rhs->p = 0;
        _140b32df0_Base* cur = p;
        if (np != cur) {
            if (cur) {
                cur->ScalarDtor(1);
            }
            p = np;
        }
    }
    return this;
}
}   // namespace f4m_140b32df0

// @f4 0x140b32e40
namespace f4m_140b32e40 {
void FUN_141b41ed0(void*, void*);

void* FUN_140b32e40(void* apArg1, void* apArg2)
{
    if (apArg1 != apArg2)
    {
        FUN_141b41ed0(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_140b32e40

// @f4 0x140b32ec8
namespace f4m_140b32ec8 {
struct GameMenuBasePrimary_140b32ec8 {
    virtual ~GameMenuBasePrimary_140b32ec8();
    char pad[0x8];
};

struct GameMenuBaseSecondary_140b32ec8 {
    virtual ~GameMenuBaseSecondary_140b32ec8();
};

class GameMenuBase : public GameMenuBasePrimary_140b32ec8, public GameMenuBaseSecondary_140b32ec8 {
protected:
    // src: RTTI 0x140b32ec8
    virtual ~GameMenuBase();
public:
    static void Instantiate() { GameMenuBase* p = new GameMenuBase(); (void)p; }
};

template <class T> void InstantiateVtable_140b32ec8() { T* p = new T(); (void)p; }
template void InstantiateVtable_140b32ec8<GameMenuBase>();
}   // namespace f4m_140b32ec8

// @f4 0x140b32ee0
namespace f4m_140b32ee0 {
extern "C" void FUN_140b325a0(void *obj);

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
    void *FUN_140b32ee0(unsigned int flag);
};

void *ObjectStub::FUN_140b32ee0(unsigned int flag)
{
    FUN_140b325a0(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_140b32ee0

// @f4 0x140b32f20
namespace f4m_140b32f20 {
struct BSGFxShaderFXTarget;  // BSGFxShaderFXTarget

// BSTArray<BSGFxShaderFXTarget*, BSTArrayHeapAllocator>
struct BSGFxShaderFXTargetPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSGFxShaderFXTargetPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b32f20

// @f4 0x140b32f50
namespace f4m_140b32f50 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    uint8_t unk08;
};

void FUN_141b41e60(NiAVObject* object);

void FUN_140b32f50(NiAVObject* apArg1)
{
    if (apArg1->unk08 != 0) {
        FUN_141b41e60(apArg1);
        apArg1->unk08 = 0;
    }
}
}   // namespace f4m_140b32f50

// @f4 0x140b32f70
namespace f4m_140b32f70 {
extern "C" {
    void FUN_141b41d70(void* param);
}

void FUN_140b32f70(void* param) {
    if (param != nullptr) {
        FUN_141b41d70(param);
    }
    ((uint8_t*)param)[8] = 1;
}
}   // namespace f4m_140b32f70

// @f4 0x140b32fb0
namespace f4m_140b32fb0 {
// An object with a byte flag at +0x8.  src: reasoned name
struct Object {
    char unknown000[0x8];
    uint8_t flag;

    void FUN_140b32fb0();
};

void FUN_141b41e60(Object* object);

// Runs the shared step, then sets the flag to 0.
void Object::FUN_140b32fb0()
{
    FUN_141b41e60(this);
    flag = 0;
}
}   // namespace f4m_140b32fb0
