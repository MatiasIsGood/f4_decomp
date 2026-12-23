#include "f4_common.h"
#include "BSTEventSink.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "BSReadWriteLock.h"
#include "Scaleform_GFx_Value.h"

// src: RTTI and modding community, menu layout
class SWFToCodeFunctionHandler
{
public:
    virtual ~SWFToCodeFunctionHandler();
    unsigned int refCount;
};

class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
    bool inputEventHandlingEnabled;
};

class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    virtual ~IMenu();
    Scaleform::GFx::Value menuObj;
    Scaleform::GFx::Movie* uiMovie;
    BSFixedString customRendererName;
    BSFixedString menuName;
    unsigned int menuFlags;
    unsigned int advanceWithoutRenderCount;
    unsigned int inputContext;
    unsigned int depthPriority;
    uint64_t lastAdvanceTime;
};

class BSGFxShaderFXTarget;
class BSGFxShaderFXTargetContainer;
struct UIShaderFXInfo;

class GameMenuBase : public IMenu
{
public:
    GameMenuBase();
    virtual ~GameMenuBase();
    BSTArray<BSGFxShaderFXTarget*, BSTArrayHeapAllocator> shaderFXObjects;
    BSGFxShaderFXTargetContainer* filterHolder;
    BSGFxShaderFXTarget* buttonHintBar;
    BSFixedString menuHUDMode;
    BSTArray<UIShaderFXInfo, BSTArrayHeapAllocator> cachedQuads;
    BSTArray<UIShaderFXInfo, BSTArrayHeapAllocator> cachedColorQuads;
    BSReadWriteLock shaderFXLock;
    bool hasHUDMode;
};

static_assert(sizeof(GameMenuBase) == 0xE0, "event sink follows the menu base");

// src: RTTI PlayBinkMenu and BSTEventSink<BinkMovieStoppedPlayingEvent>
struct BinkMovieStoppedPlayingEvent;
class PlayBinkMenu : public GameMenuBase, public BSTEventSink<BinkMovieStoppedPlayingEvent>
{
public:
    template <class Message> explicit PlayBinkMenu(Message&) {}
    virtual ~PlayBinkMenu();
};

class UIMessage;
template PlayBinkMenu::PlayBinkMenu(UIMessage&);
