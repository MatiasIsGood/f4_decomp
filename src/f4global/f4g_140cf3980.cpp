#include "f4_common.h"

class BSFixedString;
class BSUIMessageData;
class UI;
enum UI_MESSAGE_TYPE {};
namespace InterfaceStrings { ::BSFixedString const & QMainMenu(); }
namespace InterfaceStrings { ::BSFixedString const & QPauseMenu(); }
namespace InterfaceStrings { ::BSFixedString const & QPauseMenuBackOutFromLoadGame(); }
namespace InterfaceStrings { ::BSFixedString const & QRefreshMenu(); }
void FUN_140cf3980(void);
class BSUIMessageData {
public:
    static void SendUIStringBoolMessage(::BSFixedString const &, ::UI_MESSAGE_TYPE, ::BSFixedString const &, bool);
};
class UI {
public:
    bool GetMenuOpen(::BSFixedString const &);
};

extern uint8_t * DAT_1458d0898;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
void FUN_140cf3980(void)
{
    uint8_t *self;
    bool v2;
    uint8_t *v3;
    uint8_t *v4;

    MemoryContextScope ctx0(0x42);
    self = DAT_1458d0898;
    v3 = ((uint8_t *)&(::InterfaceStrings::QPauseMenu()));
    v2 = ((::UI *)(self))->GetMenuOpen(*(::BSFixedString const *)(v3));
    if (v2) {
        v3 = ((uint8_t *)&(::InterfaceStrings::QPauseMenuBackOutFromLoadGame()));
        v4 = ((uint8_t *)&(::InterfaceStrings::QPauseMenu()));
    }
    else {
        v3 = ((uint8_t *)&(::InterfaceStrings::QRefreshMenu()));
        v4 = ((uint8_t *)&(::InterfaceStrings::QMainMenu()));
    }
    ::BSUIMessageData::SendUIStringBoolMessage(*(::BSFixedString const *)(v4), (::UI_MESSAGE_TYPE)(0), *(::BSFixedString const *)(v3), true);
    return;
}
