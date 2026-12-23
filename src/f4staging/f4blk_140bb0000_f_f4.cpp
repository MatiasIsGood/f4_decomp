// src/f4staging/f4blk_140bb0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x140bbf8e0
namespace f4m_140bbf8e0 {
// Saves the remapped controls from the start menu's settings page and tells the menu movie about it.

// src: PC_PDB_2019 (class name)
class ControlMap {
public:
    // src: PC_PDB_2019 0x141b27e60
    void SaveRemappings();
};

// src: PC_PDB_2019 (class name)
class UI {
public:
    // src: PC_PDB_2019 0x142043f00
    void UpdateControllerType();
};

extern ControlMap* DAT_1459da210;
extern UI* DAT_1458d0898;

// Sent when the control mappings change.  src: PC_PDB_2019 (class name)
class ControlsRemappedEvent {
public:
    explicit ControlsRemappedEvent(bool remapped) : unk00(remapped), unk01(remapped) {}

    bool unk00;
    bool unk01;
};

// src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSource {
public:
    // src: PC_PDB_2019 0x140bc08f0
    void Notify(const Event& event);
};

// Owner of the global event sources.  src: PC_PDB_2019 (class name)
class BSTGlobalEvent {
public:
    // Tells the global event sources to shut down.  src: PC_PDB_2019 (class name)
    class KillSDMEventSource {
    public:
        uint64_t unk00;
    };

    // A global event source.  src: PC_PDB_2019 (class name)
    template <class Event>
    class EventSource {
    public:
        // src: PC_PDB_2019 0x140a8c400
        EventSource(KillSDMEventSource* killSource);

        void* unk00;
        void* unk08;
        BSTEventSource<Event> source;
    };

    uint64_t unk00;
    uint64_t unk08;
    KillSDMEventSource killSDMEventSource;
};

extern BSTGlobalEvent* DAT_1458cec18;
extern BSTGlobalEvent::EventSource<ControlsRemappedEvent>* DAT_145a65870;
extern char DAT_145a65960[];

namespace Scaleform {
namespace GFx {
    // src: Scaleform GFx SDK (class name)
    class Value {
    public:
        // src: Scaleform GFx SDK (class name)
        class ObjectInterface {
        public:
            // src: PC_PDB_2019 0x1420b1d20
            bool Invoke(void* data, Value* result, const char* name, const Value* args, size_t numArgs, bool isDisplayObject);
        };

        bool Invoke(const char* name, Value* result = 0)
        {
            return objectInterface->Invoke(data, result, name, 0, 0, (type & 0x8F) == 0x0A);
        }

        ObjectInterface* objectInterface;
        uint32_t type;
        void* data;
        uint64_t unk18;
    };
}
}

// src: PC_PDB_2019 (class name)
class StartMenuBase {
protected:
    void SaveControls();

public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    // The menu's movie clip object.  src: reasoned name
    Scaleform::GFx::Value menuObj;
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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint8_t unk220;
    bool unk221;
};

// src: PC_PDB_2019 0x140bbf8e0
void StartMenuBase::SaveControls()
{
    DAT_1459da210->SaveRemappings();
    DAT_1458d0898->UpdateControllerType();
    ControlsRemappedEvent event(true);
    if (!DAT_145a65870) {
        DAT_145a65870 = new (DAT_145a65960) BSTGlobalEvent::EventSource<ControlsRemappedEvent>(&DAT_1458cec18->killSDMEventSource);
    }
    DAT_145a65870->source.Notify(event);
    menuObj.Invoke("onSettingsSaved");
    unk221 = false;
}
}   // namespace f4m_140bbf8e0
