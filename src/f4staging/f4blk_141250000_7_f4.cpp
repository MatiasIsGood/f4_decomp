// src/f4staging/f4blk_141250000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <memory>

// @f4 0x141257720
namespace f4m_141257720 {
namespace Scaleform {
// A counted pointer of Scaleform objects.  src: PC_PDB_2019 (class name)
template <class T>
class Ptr {
public:
    T* pObject;
};
namespace GFx {
// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // How a movie fills its view.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
    enum ScaleModeType {
        kNoScale = 0,
        kShowAll = 1,
        kExactFit = 2,
    };
};
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    void* pObjectInterface;
    uint32_t Type;
    void* pData;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The engine's shared string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound name)
    BSFixedString& operator=(const BSFixedString& other);
    const char* data;
};

// The names of the game's menus.  src: PC_PDB_2019 (namespace name)
namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound names)
    const BSFixedString& QBookMenu();
    const BSFixedString& QVignetteMenu();
}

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

class UIMessage;
class IMenu;

// Loads the menus' movies.  src: PC_PDB_2019 (class name)
class BSScaleformManager {
public:
    // src: PC_PDB_2019 (bound name)
    bool LoadMovie(IMenu& menu, Scaleform::Ptr<Scaleform::GFx::Movie>& movie, const char* name, const char* rootPath,
        Scaleform::GFx::Movie::ScaleModeType scaleMode, float backgroundAlpha);
};
// The Scaleform manager singleton.  src: PC_PDB_2019 (BSScaleformManager* pinstanceS)
extern BSScaleformManager* DAT_1458de410;

// The light setups of the menus' 3D scenes.  src: PC_PDB_2019 (enum name); value src: reasoned
enum INTERFACE_LIGHT_SCHEME {
    kLightScheme_Book = 3,
};
// The 3D scenes of the menus.  src: PC_PDB_2019 (class name)
class UI3DSceneManager {
public:
    // src: PC_PDB_2019 (bound name)
    void PushLightScheme(INTERFACE_LIGHT_SCHEME scheme);
};
// The 3D scene manager singleton.  src: PC_PDB_2019 (UI3DSceneManager* pinstanceS)
extern UI3DSceneManager* DAT_145aa4730;

// What a message to a menu asks.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Update = 0,
    kMessage_Show = 1,
    kMessage_Reshow = 2,
    kMessage_Hide = 3,
};
// The queue of messages to the menus.  src: PC_PDB_2019 (class name)
class UIMessageQueue {
public:
    // src: PC_PDB_2019 (bound name)
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);
};
// The UI message queue.  src: PC_PDB_2019 (UIMessageQueue* pinstanceS)
extern UIMessageQueue* DAT_1458d0ac8;

// A mode of the HUD.  src: PC_PDB_2019 (class name)
class HUDModeType;
namespace HUDMode {
    // src: PC_PDB_2019 (bound name)
    const HUDModeType& QBookMode();
}
// SendHUDMessage::PopHudMode  // src: PC_PDB_2019 0x140ae1ff0 (the Buffout 4 PDB calls it PushHudMode)
void FUN_140ae1ff0(const HUDModeType& mode);

// Whether the HUD's book prompt shows.  src: reasoned
extern bool DAT_146732e56;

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
    BSFixedString menuName;                                // +48
    BSFixedString customRendererName;                      // +50
    unsigned int menuFlags;                                // +58
    uint8_t pad5C[8];
    uint8_t depthPriority;                                 // +64
    uint8_t pad65[3];
    unsigned int inputContext;                             // +68
    uint8_t pad6C[4];
};
// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
struct ShaderFXArray : BSTArrayHeapAllocator, BSTArrayBase {
};
// A menu with shader-effect objects and a button bar.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
protected:
    // src: PC_PDB_2019 (bound names)
    GameMenuBase();
    void SetUpButtonBar(BSGFxShaderFXTarget& buttonBar, const char* name, HUDColorTypes colorType);

public:
    ShaderFXArray shaderFXObjects;                         // +70
    std::unique_ptr<BSGFxShaderFXTarget> buttonHintBar;    // +88
    uint8_t pad90[0x50];
};

// An object that holds an animation graph.  src: PC_PDB_2019 (class name)
class SimpleAnimationGraphManagerHolder {
protected:
    // src: PC_PDB_2019 (bound name)
    SimpleAnimationGraphManagerHolder();
public:
    virtual ~SimpleAnimationGraphManagerHolder();
    uint8_t pad08[0x10];
};

// A receiver of one kind of event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};
struct BSAnimationGraphEvent;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

class BSScaleformExternalTexture;
// The book's page textures.  src: PC_PDB_2019 (field type BSTArray<BSScaleformExternalTexture>)
struct BookTextureArray {
    BookTextureArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A counted pointer of the engine's scene objects.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer(T* object = 0) : object(object) {}
    T* object;
};
class NiNode;
class BSGeometry;

class BookMenu;
// The open book menu.  src: PC_PDB_2019 (BookMenu* pBookMenu)
extern BookMenu* DAT_145adb180;

// The menu that shows a book or a note.  src: PC_PDB_2019 (class name, bases and field names)
class BookMenu : public GameMenuBase, public SimpleAnimationGraphManagerHolder, public BSTEventSink<BSAnimationGraphEvent> {
public:
    // src: PC_PDB_2019 (bound name)
    BookMenu(const UIMessage& arMessage);
    virtual ~BookMenu();

    BookTextureArray BookTextures;          // +100
    NiPointer<NiNode> spBookModel;          // +118
    NiPointer<BSGeometry> spTextSpecifierGeom;  // +120
    unsigned short uiStartAnimating;        // +128
    bool bCloseMenu;                        // +12A
    bool bNote;                             // +12B
    bool bBookInitialized;                  // +12C
    unsigned int uiOffsetX;                 // +130
    unsigned int uiOffsetY;                 // +134
};

// Builds the book menu: loads its movie and the book's light, sets up the button bar, switches the HUD to book mode,
// and asks for the vignette.
// src: PC_PDB_2019 0x141257720
BookMenu::BookMenu(const UIMessage&)
    : uiStartAnimating(0), bCloseMenu(false), bNote(true), bBookInitialized(false)
{
    DAT_145adb180 = this;
    menuName = InterfaceStrings::QBookMenu();
    menuFlags |= 0x8608129;
    depthPriority = 9;
    inputContext = 8;
    DAT_1458de410->LoadMovie(*this, uiMovie, "Book", "root1", Scaleform::GFx::Movie::kExactFit, 0.0f);
    DAT_145aa4730->PushLightScheme(kLightScheme_Book);
    BSGFxObject::make_unique_ptr(buttonHintBar, menuObj);
    SetUpButtonBar(*buttonHintBar, "ButtonHintBar_mc", kGameplayHUDColor);
    FUN_140ae1ff0(HUDMode::QBookMode());
    UIMessageQueue* queue = DAT_1458d0ac8;
    DAT_146732e56 = false;
    queue->AddMessage(InterfaceStrings::QVignetteMenu(), kMessage_Show);
}
}   // namespace f4m_141257720
