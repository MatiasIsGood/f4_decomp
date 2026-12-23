// src/f4staging/f4blk_141b30000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141b30200
namespace f4m_141b30200 {
enum INPUT_DEVICE : int;

class BSInputEventQueue {
public:
    void AddButtonEvent(INPUT_DEVICE device, int deviceIndex, int button, float value, float heldDownSecs);
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int previousCRC);
}

extern BSInputEventQueue* DAT_145a5fa60;

class BSInputDevice {
public:
    virtual ~BSInputDevice();

protected:
    void CreateButtonEvent(int button, float deltaSecs, float previousValue, float value);

private:
    struct InputButton {
        const void* name;
        float heldDownSecs;
    };

    struct ButtonEntry {
        unsigned int key;
        InputButton* value;
        ButtonEntry* next;
    };

    bool FindButton(int button, InputButton*& result) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, button, 0);

        ButtonEntry* entry = 0;
        if (entries) {
            ButtonEntry* bucket = entries + (hash & (capacity - 1));
            if (bucket && bucket->next) {
                do {
                    if (bucket->key == static_cast<unsigned int>(button)) {
                        entry = bucket;
                        break;
                    }
                    bucket = bucket->next;
                } while (bucket && bucket != endEntry);
            }
        }
        const bool found = entry != 0;
        if (found) {
            result = entry->value;
        }
        return found;
    }

    INPUT_DEVICE device;
    int deviceIndex;
    char buttonMapState[0xc];
    unsigned int capacity;
    char buttonMapCounts[8];
    ButtonEntry* endEntry;
    char buttonMapAllocator[8];
    ButtonEntry* entries;
};

// src: PC_PDB_2019 0x141b30200
void BSInputDevice::CreateButtonEvent(int button, float deltaSecs, float previousValue, float value)
{
    if (previousValue != 0.0f || value != 0.0f) {
        float heldDownSecs = 0.0f;
        InputButton* inputButton;
        if (FindButton(button, inputButton) && previousValue != 0.0f) {
            if (value != 0.0f) {
                heldDownSecs = deltaSecs + inputButton->heldDownSecs;
                inputButton->heldDownSecs = heldDownSecs;
            } else {
                heldDownSecs = inputButton->heldDownSecs;
                inputButton->heldDownSecs = 0.0f;
            }
        }
        DAT_145a5fa60->AddButtonEvent(device, deviceIndex, button, value, heldDownSecs);
    }
}
}   // namespace f4m_141b30200
