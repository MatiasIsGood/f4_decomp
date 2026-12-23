// src/f4staging/f4blk_141260000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"
#include <new>

// @f4 0x1412613d0
namespace f4m_1412613d0 {
// src: PC_PDB_2019 (DynamicMemoryManagementPol)
class DynamicMemoryManagementPol
{
};

// src: PC_PDB_2019 (BSStringT<char, -1, DynamicMemoryManagementPol>: the string and its lengths)
template <class T, int N, class MemoryPolicy>
class BSStringT : public MemoryPolicy
{
public:
    BSStringT() : pString(0), sLength(0), sMaxLength(0) {}
    BSStringT(const T* apString) : pString(0), sLength(0), sMaxLength(0) { Set(apString, 0); }

    bool Set(const T* apString, unsigned __int64 auiLength);

    T* pString;            // 0x00
    uint16_t sLength;      // 0x08
    uint16_t sMaxLength;   // 0x0a
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// src: PC_PDB_2019 (BSFixedStringCS: the case-sensitive interned string)
class BSFixedStringCS
{
public:
    BSFixedStringCS(const char* apString);
    ~BSFixedStringCS();

    void* pData;
};

// src: PC_PDB_2019 (INPUT_DEVICE)
enum INPUT_DEVICE
{
    INPUT_DEVICE_KEYBOARD = 0,
    INPUT_DEVICE_MOUSE = 1,
    INPUT_DEVICE_GAMEPAD = 2
};

// src: PC_PDB_2019 (BSInputDeviceManager)
class BSInputDeviceManager
{
public:
    unsigned int GetButtonIDFromName(INPUT_DEVICE aeDevice, const BSFixedStringCS& arName) const;
};

extern BSInputDeviceManager* DAT_145a5f668;   // the input device manager
extern const char* DAT_1438057a0[3];          // the modifier prefixes, one bit each

namespace
{
    // src: PC_PDB_2019 (ConsoleHotkey: a key with modifiers bound to a console command)
    class ConsoleHotkey
    {
    public:
        ConsoleHotkey(const char* apHotkey, const char* apCommand, bool abDefault);

        BSString strHotkey;              // 0x00
        BSString strCommand;          // 0x10
        int iDevice;                  // 0x20
        unsigned int uiButton;        // 0x24
        unsigned int uiModifiers;     // 0x28
        bool bDefault;                 // 0x2c
    };

    // Keeps the key text and the command, takes the modifier prefixes off the key and finds the button on the first
    // device that knows its name.
    // src: PC_PDB_2019 0x1412613d0
    ConsoleHotkey::ConsoleHotkey(const char* apHotkey, const char* apCommand, bool abDefault) :
        strHotkey(apHotkey),
        strCommand(apCommand)
    {
        bDefault = abDefault;
        uiButton = static_cast<unsigned int>(-1);
        uiModifiers = 0;
        for (unsigned int i = 0; i < 3; ++i)
        {
            if (_strnicmp(apHotkey, DAT_1438057a0[i], strlen(DAT_1438057a0[i])) == 0)
            {
                uiModifiers |= 1 << i;
                apHotkey += strlen(DAT_1438057a0[i]);
            }
        }
        for (unsigned int i = 0; i < 3 && uiButton == static_cast<unsigned int>(-1); ++i)
        {
            const BSInputDeviceManager* pManager = DAT_145a5f668;
            uiButton = pManager->GetButtonIDFromName(static_cast<INPUT_DEVICE>(i), BSFixedStringCS(apHotkey));
            iDevice = uiButton != static_cast<unsigned int>(-1) ? static_cast<int>(i) : -1;
        }
    }
}
}   // namespace f4m_1412613d0

// @f4 0x141261e70
namespace f4m_141261e70 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141261e70Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class Unknown141261e70Value;

// The value a new console script starts with.
extern Unknown141261e70Value* DAT_145adb408;

// The base of every form.  src: PC_PDB_2019 TESForm
class TESForm {
public:
    void SetTemporary();

    void* vtable;
    void* unk08;
    uint32_t iFormFlags;
    uint32_t iFormID;
    void* unk18;
};

// A compiled script.  src: PC_PDB_2019 Script
class Script : public TESForm {
public:
    Script();

    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    Unknown141261e70Value* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
};

// A command typed into the console and the command run for each selected reference.  src: PC_PDB_2019 ConsoleCommand
class ConsoleCommand {
public:
    Script Command;
    Script ForEachCommand;
};

static_assert(sizeof(Script) == 128, "Script");
static_assert(sizeof(ConsoleCommand) == 256, "ConsoleCommand");

// A BSTArray<ConsoleCommand> on the heap allocator.  src: PC_PDB_2019 (BSTArray<ConsoleCommand,BSTArrayHeapAllocator>)
class Unknown141261e70Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Appends a new command and returns its index, or -1 when the array could not grow.
    // src: PC_PDB_2019 0x141261e70 (BSTArray<ConsoleCommand,BSTArrayHeapAllocator>::Add)
    uint32_t FUN_141261e70();
};

uint32_t Unknown141261e70Array::FUN_141261e70()
{
    Unknown141261e70Functor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(ConsoleCommand));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        ConsoleCommand* pCommand = static_cast<ConsoleCommand*>(data) + index;
        if (pCommand) {
            new (pCommand) ConsoleCommand;
            pCommand->Command.SetTemporary();
            pCommand->ForEachCommand.SetTemporary();
            pCommand->Command.unk58 = DAT_145adb408;
            pCommand->ForEachCommand.unk58 = DAT_145adb408;
        }
    }
    return index;
}
}   // namespace f4m_141261e70
