// src/f4staging/f4blk_140bc0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include <new>
#include <string.h>

// @f4 0x140bcb060
namespace f4m_140bcb060 {
namespace Scaleform {
// A counted pointer of Scaleform.  src: PC_PDB_2019 (class name)
template <class C>
class Ptr {
public:
    C* pObject;
};
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    void* pObjectInterface;
    uint32_t Type;
    void* pData;
    uint64_t DataAux;
};
// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // How a movie scales to the screen.  src: PC_PDB_2019 (enum name); value src: reasoned
    enum ScaleModeType {
        SM_NoScale = 0,
        SM_ShowAll = 1,
    };
};
}  // namespace GFx
}  // namespace Scaleform

// The colours of the HUD.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum HUDColorTypes {
    kNoColorMultiplier = 0,
    kMenuNoColorBackground = 1,
    kGameplayHUDColor = 2,
};

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name)
class BSGFxShaderFXTarget {
public:
    // src: PC_PDB_2019 (bound name)
    void CreateAndSetFiltersToHUD(HUDColorTypes type, float alpha);
};

// A movie object the game holds.  src: PC_PDB_2019 (class name)
class BSGFxObject {
public:
    // Makes a T from the argument and gives it to the pointer.  src: PC_PDB_2019 (bound name)
    template <class T, class A>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& argument);
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void push_back(T item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&static_cast<T*>(data)[index]) T(item);
    }
};

// What a menu does.  src: PC_PDB_2019 (enum name); value src: modding community (CommonLibF4)
enum UI_MENU_FLAGS : unsigned int {
    kMenuFlag_DontHideCursorWhenTopmost = 1 << 14,
};

class UIMessage;
class IMenu;

// The movie loader.  src: PC_PDB_2019 (class name)
class BSScaleformManager {
public:
    // src: PC_PDB_2019 (bound name)
    bool LoadMovie(IMenu& arMenu, Scaleform::Ptr<Scaleform::GFx::Movie>& arMovie, const char* apName, const char* apPath,
        Scaleform::GFx::Movie::ScaleModeType aeScaleMode, float afBackgroundAlpha);
};
// The movie loader singleton.  src: reasoned
extern BSScaleformManager* DAT_1458de410;

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    uint8_t pad08[8];
};
// An object that takes input events.  src: PC_PDB_2019 (class name)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    bool inputEventHandlingEnabled;
};
// A menu.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    Scaleform::GFx::Value menuObj;                         // +20
    Scaleform::Ptr<Scaleform::GFx::Movie> uiMovie;         // +40
    uint8_t pad48[0x10];
    unsigned int menuFlags;                                // +58
    uint8_t pad5C[0x14];
};
// A menu with shader-effect objects and a button bar.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
protected:
    // src: PC_PDB_2019 (bound names)
    GameMenuBase();
    void SetUpButtonBar(BSGFxShaderFXTarget& arBar, const char* apName, HUDColorTypes aeColor);

public:
    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;    // +70
    std::unique_ptr<BSGFxShaderFXTarget> buttonHintBar;    // +88
    uint8_t pad90[0x50];
};

// The terminal reference, if a terminal is shown.  src: reasoned
extern void* DAT_145a68e40;
// The alpha of the button bar.  src: reasoned
extern float DAT_142c48d60;

// The button bar of the terminal menu.  src: PC_PDB_2019 (class name)
class TerminalMenuButtons : public GameMenuBase {
public:
    // src: PC_PDB_2019 (bound name)
    TerminalMenuButtons(const UIMessage& arMessage);
    virtual ~TerminalMenuButtons();
};

// Loads the terminal's button movie and sets up its button bar, when a terminal is shown.
// src: PC_PDB_2019 0x140bcb060
TerminalMenuButtons::TerminalMenuButtons(const UIMessage&)
{
    if (DAT_145a68e40) {
        menuFlags |= kMenuFlag_DontHideCursorWhenTopmost;
        DAT_1458de410->LoadMovie(*this, uiMovie, "TerminalButtons", "root1.TerminalMenuButtons_mc",
            Scaleform::GFx::Movie::SM_ShowAll, 0.0f);
        BSGFxObject::make_unique_ptr(buttonHintBar, menuObj);
        buttonHintBar->CreateAndSetFiltersToHUD(kGameplayHUDColor, DAT_142c48d60);
        shaderFXObjects.push_back(buttonHintBar.get());
        SetUpButtonBar(*buttonHintBar, "ButtonHintBar_mc", kGameplayHUDColor);
    }
}
}   // namespace f4m_140bcb060

// @f4 0x140bcb610
namespace f4m_140bcb610 {
class DynamicMemoryManagementPol
{
};

template <class T, int N, class Policy>
class BSStringT
{
public:
    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;

    bool Set(const char* apString, size_t aLength);
};

namespace MemoryManager
{
class AutoScrapBuffer
{
public:
    char* pBuffer;

    AutoScrapBuffer(size_t aSize, size_t aAlignment);
    ~AutoScrapBuffer() throw();
};
}

extern const char DAT_142c4bb83[];

namespace TerminalMenuUtils
{
void StripCarriageReturns(BSStringT<char, -1, DynamicMemoryManagementPol>& arString);
}

// src: PC_PDB_2019 0x140bcb610
void TerminalMenuUtils::StripCarriageReturns(BSStringT<char, -1, DynamicMemoryManagementPol>& arString)
{
    unsigned int length = arString.sLen == 0xFFFF ? (unsigned int)strlen(arString.pString) : arString.sLen;
    MemoryManager::AutoScrapBuffer buf((size_t)length + 1, 8);
    const char* source = arString.pString ? arString.pString : DAT_142c4bb83;
    char* dest = buf.pBuffer;
    if (source)
    {
        const char* p = source;
        while (p && *p)
        {
            if (*p != '\r')
                *dest++ = *p;
            p++;
        }
    }
    *dest = '\0';
    arString.Set(buf.pBuffer, 0);
}
}   // namespace f4m_140bcb610

// @f4 0x140bcb820
namespace f4m_140bcb820 {
// A lock with readers and writers.  src: PC_PDB_2019 (class name)
class BSReadWriteLock {
public:
    // src: PC_PDB_2019 (bound names)
    void LockForRead();
    void UnlockRead();
    uint8_t pad00[8];
};
// Holds a read lock for its scope.  src: PC_PDB_2019 (class name)
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->UnlockRead();
        }
    }
    BSReadWriteLock* lock;
};

// The kinds of forms.  src: PC_PDB_2019 (enum name); value src: modding community (CommonLibF4)
enum ENUM_FORM_ID {
    kNOTE = 0x32,
};

// The engine's containers.  src: PC_PDB_2019 (namespace name)
namespace BSContainer {
    // Whether a visit goes on.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum ForEachResult {
        kStop = 0,
        kContinue = 1,
    };
}

// A record of the game's data.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class TESForm {
public:
    virtual ~TESForm();
    uint8_t pad08[0x12];
    uint8_t formType;         // +1A
};
class TESBoundObject : public TESForm {
};

// An item in an inventory.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
// The handle bits of a reference.  src: PC_PDB_2019 (class name)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned int iHandle;
};
// A handle to one kind of object.  src: PC_PDB_2019 (class name)
template <class T, class Untyped = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Untyped {
};
class TESObjectREFR;

// The extra data of a reference or a stack.  src: PC_PDB_2019 (class name)
class ExtraDataList {
public:
    // src: PC_PDB_2019 (bound names)
    void GetUniqueID(unsigned short& ausID, unsigned int& auiOwnerFormID) const;
    BSPointerHandle<TESObjectREFR> GetOriginalReference() const;
};
class BGSInventoryItem {
public:
    // One stack of the item.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
    class Stack {
    public:
        uint8_t pad00[0x10];
        Stack* nextStack;             // +10
        ExtraDataList* extra;         // +18
    };
    // src: PC_PDB_2019 (bound name)
    static BGSInventoryItem& GetScratchItem();

    // Visits each stack while the functor goes on.  src: PC_PDB_2019 (template name)
    template <class F>
    __forceinline BSContainer::ForEachResult ForEachStack(F& functor) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (Stack* stack = stackData; result == BSContainer::kContinue && stack; stack = stack->nextStack) {
            result = functor(*stack);
        }
        return result;
    }

    TESBoundObject* object;           // +00
    Stack* stackData;                 // +08
};

// The engine's array of the items of an inventory.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArray {
public:
    T* begin() const { return size == 0 ? 0 : data; }
    T* end() const { return size == 0 ? 0 : data + size; }

    // Visits each element while the functor goes on.  src: PC_PDB_2019 (template name)
    template <class F>
    __forceinline BSContainer::ForEachResult ForEach(F& functor) const
    {
        T* it = begin();
        T* last = end();
        for (; it != last; ++it) {
            BSContainer::ForEachResult result = functor(*it);
            if (result != BSContainer::kContinue) {
                return result;
            }
        }
        return BSContainer::kContinue;
    }

    T* data;
    uint32_t capacity;
    uint32_t pad0C;
    uint32_t size;
    uint32_t pad14;
};

// The items of a reference.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSInventoryList {
public:
    uint8_t pad00[0x58];
    BSTArray<BGSInventoryItem> data;  // +58
    uint8_t pad70[8];
    BSReadWriteLock rwLock;           // +78
};

struct _lambda_8ca1b96e2a1cb43473b02f641bed68ba_;

// The objects of a base form.  src: PC_PDB_2019 (class name)
class TESContainer {
public:
    // TESContainer::ForEachContainerObject<lambda>  // src: PC_PDB_2019 0x140bcffb0
    void FUN_140bcffb0(_lambda_8ca1b96e2a1cb43473b02f641bed68ba_& functor);
};

class BGSNote;

// A placed object.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4: the inventory at +F8)
class TESObjectREFR {
public:
    // TESObjectREFR::HasContainer  // src: PC_PDB_2019 0x1404011f0
    TESContainer* FUN_1404011f0();

    virtual ~TESObjectREFR();
    uint8_t pad08[0xf0];
    BGSInventoryList* inventoryList;  // +F8
    uint8_t pad100[0x940];
    BGSNote* currentHolotape;         // +A40  (on the player)  src: reasoned
};
// The player.  src: reasoned
extern TESObjectREFR* DAT_145aa4388;

// The terminal's reference, if a terminal is shown.  src: reasoned
extern TESObjectREFR* DAT_145a68e40;
// The player.  src: reasoned
extern TESObjectREFR* DAT_145aa4388;

// The lambda that takes the first item of the terminal's inventory when it is a holotape, written as a class
// (lambda types cannot be named).  src: reasoned
struct FindHolotapeFunctor {
    BGSNote*& pterminalHolotape;
    unsigned short& arusCurrentHolotapeRefID;
    unsigned int& aruiCurrentHolotapeBaseID;
    BSPointerHandle<TESObjectREFR>& arhHolotapeOriginalRef;
    __forceinline BSContainer::ForEachResult operator()(BGSInventoryItem& item) const
    {
        if (item.object && item.object->formType == kNOTE) {
            pterminalHolotape = reinterpret_cast<BGSNote*>(item.object);
            item.stackData->extra->GetUniqueID(arusCurrentHolotapeRefID, aruiCurrentHolotapeBaseID);
            ExtraDataList* extra = item.stackData->extra;
            arhHolotapeOriginalRef = extra->GetOriginalReference();
        }
        return BSContainer::kStop;
    }
};
// The lambda that checks each object of a base container, written as a class named after its type (lambda types
// cannot be named).  src: PC_PDB_2019 (class name)
struct _lambda_8ca1b96e2a1cb43473b02f641bed68ba_ {
    BGSInventoryItem& scratchItem;
    FindHolotapeFunctor& findHolotape;
};

// The menus' terminal helpers.  src: PC_PDB_2019 (namespace name)
namespace TerminalMenuUtils {
    // src: PC_PDB_2019 (bound name)
    BGSNote* GetCurrentHolotape(BSPointerHandle<TESObjectREFR>& arhHolotapeOriginalRef, unsigned int& aruiCurrentHolotapeBaseID,
        unsigned short& arusCurrentHolotapeRefID);
}

// Finds the holotape in the shown terminal (its first item, with the stack's unique ID and original reference), or
// else the player's current holotape.  src: PC_PDB_2019 0x140bcb820
BGSNote* TerminalMenuUtils::GetCurrentHolotape(BSPointerHandle<TESObjectREFR>& arhHolotapeOriginalRef, unsigned int& aruiCurrentHolotapeBaseID,
    unsigned short& arusCurrentHolotapeRefID)
{
    BGSNote* pterminalHolotape = 0;
    if (DAT_145a68e40) {
        FindHolotapeFunctor findHolotape = { pterminalHolotape, arusCurrentHolotapeRefID, aruiCurrentHolotapeBaseID, arhHolotapeOriginalRef };
        BGSInventoryList* inventory = DAT_145a68e40->inventoryList;
        if (inventory) {
            BSAutoReadLock lock(&inventory->rwLock);
            inventory->data.ForEach(findHolotape);
        } else {
            TESContainer* container = DAT_145a68e40->FUN_1404011f0();
            if (container) {
                _lambda_8ca1b96e2a1cb43473b02f641bed68ba_ lambda = { BGSInventoryItem::GetScratchItem(), findHolotape };
                container->FUN_140bcffb0(lambda);
            }
        }
    } else {
        pterminalHolotape = DAT_145aa4388->currentHolotape;
    }
    return pterminalHolotape;
}
}   // namespace f4m_140bcb820
