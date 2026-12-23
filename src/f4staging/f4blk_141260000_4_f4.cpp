// src/f4staging/f4blk_141260000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141264f40
namespace f4m_141264f40 {
// The handle bits of a reference.  src: PC_PDB_2019 (class name)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned int handle;
};
// A handle to one kind of object.  src: PC_PDB_2019 (class name)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class Actor;

// The kinds of forms.  src: PC_PDB_2019 (enum name); value src: modding community (CommonLibF4)
enum ENUM_FORM_ID {
    kACHR = 0x41,
};

// The extra data of a reference or a stack.  src: PC_PDB_2019 (class name)
class ExtraDataList {
public:
    // src: PC_PDB_2019 (bound name)
    bool GetOwnedNoCrime() const;
};

// A placed object.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class TESObjectREFR {
public:
    // src: PC_PDB_2019 (bound names)
    BSPointerHandle<TESObjectREFR> GetHandle();
    bool IsAnOwner(const Actor* apActor, bool abUseFaction, bool abRequiresOwner) const;

    // The reference as an actor, or null.  src: reasoned
    Actor* AsActor() { return formType == kACHR ? reinterpret_cast<Actor*>(this) : 0; }

    virtual ~TESObjectREFR();
    uint8_t pad08[0x12];
    uint8_t formType;                        // +1A
    uint8_t pad1B[0xe5];
    ExtraDataList* spExtraList;              // +100  (a BSTSmartPointer)
};
// The player.  src: reasoned
extern Actor* DAT_145aa4388;

// How the container menu opens.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum ContainerMenuMode {
    kLoot = 0,
    kSteal = 1,
    kPickpocket = 2,
};

// Sent when the container menu opens.  src: PC_PDB_2019 (struct name); layout src: reasoned
struct OpenContainerMenuEventData {
    BSPointerHandle<TESObjectREFR> containerRef;   // +0
    ContainerMenuMode mode;                        // +4
    bool containerAnimatingOpen;                   // +8
};

// A source of one event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSource {
public:
    // src: PC_PDB_2019 (bound name)
    void Notify(const Event& event);
};

// The game's global event sources.  src: PC_PDB_2019 (class name); layout src: reasoned (the list of sources at +10)
class BSTGlobalEvent {
public:
    // One global event source.  src: PC_PDB_2019 (class name); layout src: reasoned (the source at +10)
    template <class Event>
    class EventSource {
    public:
        // src: PC_PDB_2019 (bound name)
        EventSource(void* sourceList);
        uint8_t pad00[0x10];
        BSTEventSource<Event> source;   // +10
    };

    uint8_t pad00[0x10];
    uint8_t eventSources[8];   // +10
};
// The global event singleton.  src: PC_PDB_2019 (BSTGlobalEvent* pinstanceS)
extern BSTGlobalEvent* DAT_1458cec18;
// The container event's source, made on first use, and its storage.  src: PC_PDB_2019 (pinstanceS and cBuffer of
// BSTGlobalEvent::EventSource<OpenContainerMenuEventData>)
extern BSTGlobalEvent::EventSource<OpenContainerMenuEventData>* DAT_145a65b08;
extern uint64_t DAT_145a65b50[];

// The container event's source.  src: reasoned (made in place on first use)
__forceinline BSTGlobalEvent::EventSource<OpenContainerMenuEventData>* GetOpenContainerMenuEventSource()
{
    if (!DAT_145a65b08) {
        DAT_145a65b08 = new (DAT_145a65b50) BSTGlobalEvent::EventSource<OpenContainerMenuEventData>(DAT_1458cec18->eventSources);
    }
    return DAT_145a65b08;
}

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
};

// The container menu.  src: PC_PDB_2019 (class name)
class ContainerMenu : public IMenu {
public:
    // src: PC_PDB_2019 (bound name)
    static void OpenContainerMenu(TESObjectREFR& arContainer, ContainerMenuMode aeMode, bool aContainerAnimatingOpen);
};

// Asks for the container menu on a reference: looting an unowned or allowed container, or stealing from one the
// player does not own; says whether the container plays its opening animation.  src: PC_PDB_2019 0x141264f40
void ContainerMenu::OpenContainerMenu(TESObjectREFR& arContainer, ContainerMenuMode aeMode, bool aContainerAnimatingOpen)
{
    OpenContainerMenuEventData data = { arContainer.GetHandle(), aeMode, aContainerAnimatingOpen };
    if (aeMode == kLoot && !arContainer.AsActor() && !arContainer.IsAnOwner(DAT_145aa4388, true, false) &&
        !arContainer.spExtraList->GetOwnedNoCrime()) {
        data.mode = kSteal;
    }
    GetOpenContainerMenuEventSource()->source.Notify(data);
}
}   // namespace f4m_141264f40
