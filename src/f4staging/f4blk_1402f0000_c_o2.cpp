// src/f4staging/f4blk_1402f0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include <stdint.h>

// @f4 0x1402fc160
namespace f4m_1402fc160 {
// A buffer a saved game is read from.  src: reasoned
struct LoadBuffer {
    uint64_t unknown00;
    uint64_t unknown08;
    const uint8_t* cursor;
    uint16_t version;

    // Reads a value one byte at a time.  src: reasoned
    template <class T>
    void Read(T& value)
    {
        uint8_t* bytes = (uint8_t*)&value;
        for (size_t i = 0; i < sizeof(T); ++i)
            bytes[i] = *cursor++;
    }
};

// src: reasoned
struct SavedState {
    uint32_t first;
    uint32_t second;
    uint32_t low : 11;
    uint32_t middle : 2;
    uint32_t high : 3;
    int16_t percent;
};

void FUN_1402fc160(SavedState* state, LoadBuffer* buffer)
{
    float fraction = 0.0f;
    uint32_t high;
    uint32_t middle;
    uint32_t low;
    uint32_t first;
    uint32_t second;
    buffer->Read(high);
    buffer->Read(middle);
    buffer->Read(low);
    buffer->Read(first);
    buffer->Read(second);
    if (buffer->version >= 0x58)
        buffer->Read(fraction);
    state->low = low;
    state->middle = middle;
    state->high = high;
    state->first = first;
    state->second = second;
    state->percent = (int16_t)(fraction * 100.0f);
}
}   // namespace f4m_1402fc160

// @f4 0x1402fc330
namespace f4m_1402fc330 {
class TESFile;

class TESForm
{
public:
    TESFile* GetFile(int aiIndex);
    static void AddCompileIndex(unsigned int& auiFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

namespace BGSMod
{
namespace Property
{
class Mod
{
public:
    enum TYPE
    {
        TYPE_INT = 0,
        TYPE_FLOAT = 1,
        TYPE_BOOL = 2,
        TYPE_STRING = 3,
        TYPE_FORM = 4,
        TYPE_ENUM = 5,
        TYPE_FORM_FLOAT = 6
    };

    union DATATYPE
    {
        TESForm* pForm;
        unsigned int uiFormID;
    };

    void Init(TESForm* apOwner);

    DATATYPE Data;
    unsigned int uiTarget : 11;
    unsigned int eOp : 2;
    unsigned int eType : 3;
    short sStep;
};
}
}

// src: PC_PDB_2019 0x1402fc330
void BGSMod::Property::Mod::Init(TESForm* apOwner)
{
    if (eType == TYPE_FORM)
    {
        // The loaded value is a file-local form ID; resolve it to the form.
        Data.pForm = (TESForm*)(uint64_t)Data.uiFormID;
        unsigned int uiID = Data.uiFormID;
        if (uiID && apOwner)
        {
            TESForm::AddCompileIndex(uiID, apOwner->GetFile(-1));
            Data.pForm = TESForm::GetFormByNumericID(uiID);
        }
    }
    else if (eType == TYPE_FORM_FLOAT)
    {
        TESForm::AddCompileIndex(Data.uiFormID, apOwner->GetFile(-1));
    }
}
}   // namespace f4m_1402fc330

// @f4 0x1402fc3c0
namespace f4m_1402fc3c0 {
// src: PC_PDB_2019 0x1402fc3c0
// Shared/TESForms/Objects/BGSMod_Property.cpp

class BSFixedString {
public:
    BSFixedString() throw();
    BSFixedString(char const* aText) throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(BSFixedString const& arOther) throw();
    char const* m_data;         // +0x00
};

extern "C" {
extern char DAT_1458d4170[];   // BSFixedString empty (function-local static storage)
extern char DAT_1458d4178[];   // its guard word
extern char DAT_142b57d10[];   // its atexit destructor
extern char DAT_142c4bb83[];   // ""
}

typedef void (__cdecl* atexit_fn)(void);

namespace BGSMod {
namespace Property {

class Mod {
public:
    BSFixedString Data;                 // +0x00
    unsigned int uiTarget : 11;         // +0x08, bits 0-10
    unsigned int eOp : 2;               // +0x08, bits 11-12
    unsigned int eType : 3;             // +0x08, bits 13-15
    short sStep;                        // +0x0c

    void ClearData();
};

// src: PC_PDB_2019 0x1402fc3c0
void Mod::ClearData()
{
    if (eType == 3)
    {
        unsigned int* pGuard = (unsigned int*)DAT_1458d4178;
        if ((*pGuard & 1) == 0)
        {
            *pGuard |= 1;
            ::new (DAT_1458d4170) BSFixedString(DAT_142c4bb83);
            atexit((atexit_fn)(void*)DAT_142b57d10);
        }
        Data = *(BSFixedString const*)DAT_1458d4170;
    }
    else
    {
        memset(&Data, 0, sizeof(Data));
    }
}

} // namespace Property
} // namespace BGSMod
}   // namespace f4m_1402fc3c0

// @f4 0x1402fc770
namespace f4m_1402fc770 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402fc770(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402fc770

// @f4 0x1402fc7c0
namespace f4m_1402fc7c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402fc7c0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1402fc7c0

// @f4 0x1402fc810
namespace f4m_1402fc810 {
uint64_t FUN_140324310();
uint64_t FUN_140052c50(uint64_t);

extern unsigned char DAT_142c72df8[];
extern unsigned char DAT_142c73138[];

uint64_t FUN_1402fc810(uint64_t arg1)
{
    FUN_140324310();
    FUN_140052c50(arg1 + 0x68);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c72df8);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1a) = 0x25;
    *reinterpret_cast<uint64_t*>(arg1 + 0x68) = reinterpret_cast<uintptr_t>(DAT_142c73138);
    *reinterpret_cast<uint64_t*>(arg1 + 0xa8) = 0;
    return arg1;
}
}   // namespace f4m_1402fc810

// @f4 0x1402fc870
namespace f4m_1402fc870 {
// The static-collection vtable and its BGSModelMaterialSwap sub-vtable.  src: RTTI
extern "C" char DAT_142c72df8[];
extern "C" char DAT_142c73138[];

// The engine's per-thread construction mode.  src: reasoned name
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;

// The static collection being constructed.  src: RTTI
struct StaticCollection {
    void* vtable;       // +0x00
    char pad08[0x08];
    uint32_t flags;     // +0x10
    char pad14[0x54];
    void* vtable68;     // +0x68
};

void FUN_1402fd430(StaticCollection* self, int mode);
void FUN_140152220(StaticCollection* self);
void FUN_140052c90(void* materialSwap);
void FUN_140324400(StaticCollection* self);

// Saves the thread construction mode and restores it when released.  src: reasoned name
struct ModeGuard {
    uint32_t saved;

    explicit ModeGuard(uint32_t mode)
    {
        saved = DAT_146a8c9c0;
        DAT_146a8c9c0 = mode;
    }

    void Release()
    {
        DAT_146a8c9c0 = saved;
    }
};

// Builds the collection's bases and resets the thread construction mode.  src: reasoned name
void FUN_1402fc870(StaticCollection* self)
{
    self->vtable = DAT_142c72df8;
    self->vtable68 = DAT_142c73138;

    ModeGuard guard(0x62);

    bool alreadyBuilt = ((self->flags >> 14) & 1) != 0;
    if (!alreadyBuilt)
        FUN_1402fd430(self, 0);

    FUN_140152220(self);

    guard.Release();

    FUN_140052c90((char*)self + 0x68);
    FUN_140324400(self);
}
}   // namespace f4m_1402fc870

// @f4 0x1402fc910
namespace f4m_1402fc910 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_1402fc910
{
    explicit ScopedMemoryContext_1402fc910(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_1402fc910() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct Form_1402fc910
{
    char pad00[0x10];
    uint32_t flags;         // 0x10

    bool IsLoaded() const { return (flags >> 14) & 1; }
};

void FUN_1402fd430(Form_1402fc910* form, uint32_t arg) throw();
void FUN_140152220(Form_1402fc910* form) throw();

void FUN_1402fc910(Form_1402fc910* form)
{
    ScopedMemoryContext_1402fc910 scope(0x62);
    if (!form->IsLoaded())
        FUN_1402fd430(form, 0);
    FUN_140152220(form);
}
}   // namespace f4m_1402fc910
