// src/f4staging/f4blk_141260000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x141261210
namespace f4m_141261210 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141261210: construct the array allocator and base, then return it.
void* FUN_141261210(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141261210

// @f4 0x141261230
namespace f4m_141261230 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141261230: construct the array allocator and base, then return it.
void* FUN_141261230(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141261230

// @f4 0x141261250
namespace f4m_141261250 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141261250: construct the array allocator and base, then return it.
void* FUN_141261250(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141261250

// @f4 0x141261310
namespace f4m_141261310 {
extern unsigned char DAT_143805758[];
extern void* DAT_1458d0898;
extern unsigned char DAT_145a66dd0[];

void FUN_141262380();
void* FUN_1420419c0(void*);
void FUN_142043cf0(void*, void*, void (*)(), void*);

void* FUN_141261310(void* object, void* object2)
{
    if (DAT_1458d0898 == 0) {
        DAT_1458d0898 = FUN_1420419c0(DAT_145a66dd0);
    }
    FUN_142043cf0(DAT_1458d0898, DAT_143805758, FUN_141262380, object2);
    return object;
}
}   // namespace f4m_141261310

// @f4 0x141261370
namespace f4m_141261370 {
void FUN_140153f00(char*);
void FUN_1404e1670(char*);
extern char* DAT_145adb408;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_141261370(char* p0)
{
    FUN_1404e1670(p0);
    FUN_1404e1670((p0 + 0x80));
    FUN_140153f00(p0);
    FUN_140153f00((p0 + 0x80));
    char* v5 = DAT_145adb408;
    *reinterpret_cast<char**>((p0 + 0x58)) = v5;
    char* v6 = DAT_145adb408;
    *reinterpret_cast<char**>((p0 + 0xD8)) = v6;
    return p0;
}
}   // namespace f4m_141261370

// @f4 0x141261560
namespace f4m_141261560 {
// Engine string with its own buffer (BSString): the text and its length/capacity word.
struct OwnedString;
void FUN_140044040(OwnedString* string, const char* text, uint32_t length);

struct OwnedString
{
    char* data;
    uint32_t sizes;  // 0x08

    // Starts empty, then takes a copy of text.
    void Construct(const char* text)
    {
        data = 0;
        sizes = 0;
        FUN_140044040(this, text, 0);
    }
};

// A text command: its name and format, with the highest %N argument and the number of ';' separated parts.
struct TextCommand
{
    OwnedString name;    // 0x00
    OwnedString format;  // 0x10
    int highestArgument; // 0x20
    int partCount;       // 0x24
    bool hidden;         // 0x28
    bool enabled;        // 0x29

    TextCommand* FUN_141261560(const char* nameText, const char* formatText, bool isEnabled);
};

// Constructor body: copies the strings and scans the format for %N arguments (at most 9) and ';' parts.
TextCommand* TextCommand::FUN_141261560(const char* nameText, const char* formatText, bool isEnabled)
{
    name.Construct(nameText);
    format.Construct(formatText);
    highestArgument = 0;
    partCount = 1;
    enabled = isEnabled;

    for (const char* percent = strchr(formatText, '%'); percent; percent = strchr(percent + 1, '%'))
    {
        int argument = percent[1] - '0';
        highestArgument = highestArgument > argument ? highestArgument : argument;
    }
    highestArgument = highestArgument < 9 ? highestArgument : 9;

    for (const char* separator = strchr(formatText + 1, ';'); separator; separator = strchr(separator + 1, ';'))
        ++partCount;

    hidden = *nameText == '!';
    return this;
}
}   // namespace f4m_141261560

// @f4 0x141261690
namespace f4m_141261690 {
void FUN_1404e16f0(uint64_t);
void FUN_141b111f0(uint64_t);
void FUN_141b10fc0(uint64_t);
void FUN_141b11250(uint64_t);

void FUN_141261690(int64_t *argument1)

{
  int64_t value1;
  uint64_t value2;
  
  value1 = *argument1;
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        FUN_1404e16f0((uint64_t)(value1 + 0x80));
        FUN_1404e16f0((uint64_t)(value1));
        value1 = value1 + 0x100;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    FUN_141b111f0((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 2));
  FUN_141b11250((uint64_t)(argument1));
  return;
}
}   // namespace f4m_141261690

// @f4 0x141261710
namespace f4m_141261710 {
void FUN_141261860(uint64_t);
void FUN_141b111f0(uint64_t);
void FUN_141b10fc0(uint64_t);
void FUN_141b11250(uint64_t);

void FUN_141261710(int64_t *argument1)

{
  int64_t value1;
  uint64_t value2;
  
  value1 = *argument1;
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        FUN_141261860((uint64_t)(value1));
        value1 = value1 + 0x30;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    FUN_141b111f0((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 2));
  FUN_141b11250((uint64_t)(argument1));
  return;
}
}   // namespace f4m_141261710

// @f4 0x141261780
namespace f4m_141261780 {
void FUN_141261930(uint64_t);
void FUN_141b111f0(uint64_t);
void FUN_141b10fc0(uint64_t);
void FUN_141b11250(uint64_t);

void FUN_141261780(int64_t *argument1)

{
  int64_t value1;
  uint64_t value2;
  
  value1 = *argument1;
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        FUN_141261930((uint64_t)(value1));
        value1 = value1 + 0x30;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    FUN_141b111f0((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 2));
  FUN_141b11250((uint64_t)(argument1));
  return;
}
}   // namespace f4m_141261780

// @f4 0x141261840
namespace f4m_141261840 {
struct Object141261840 {
    char pad00[0x80];
    char member[8];  // 80

    void FUN_141261840();
};
// Destructor of the member at +0x80.
void FUN_1404e16f0(void* member);
// Base class destructor.
void FUN_1404e16f0(Object141261840* object);

// Destructor: destroy the member at +0x80, then the base.
void Object141261840::FUN_141261840()
{
    FUN_1404e16f0(member);
    FUN_1404e16f0(this);
}
}   // namespace f4m_141261840

// @f4 0x141261860
namespace f4m_141261860 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_141261860(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x10));
    if (value1 != 0) {
        int value2 = DAT_1438cce00;
        if (value2 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value1, false);
        *reinterpret_cast<char**>((arg0 + 0x10)) = 0;
    }
    char* value5 = *reinterpret_cast<char**>(arg0);
    if (value5 != 0) {
        int value6 = DAT_1438cce00;
        if (value6 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value5, false);
        *reinterpret_cast<char**>(arg0) = 0;
    }
}
}   // namespace f4m_141261860

// @f4 0x141261930
namespace f4m_141261930 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_141261930(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x10));
    if (value1 != 0) {
        int value2 = DAT_1438cce00;
        if (value2 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value1, false);
        *reinterpret_cast<char**>((arg0 + 0x10)) = 0;
    }
    char* value5 = *reinterpret_cast<char**>(arg0);
    if (value5 != 0) {
        int value6 = DAT_1438cce00;
        if (value6 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value5, false);
        *reinterpret_cast<char**>(arg0) = 0;
    }
}
}   // namespace f4m_141261930

// @f4 0x1412619e0
namespace f4m_1412619e0 {
extern void FUN_140044040(void*, char*, int);
extern char DAT_142c4bb83;          // default string target

// Source layout: nullable ptrs at 0/+0x10, dwords at 0x20..0x28, byte at 0x2c.
struct P2_142 {
    char* f00;              // +0x00
    char pad1[8];           // Q4 debt (0x08-0x0f)
    char* f10;              // +0x10
    char pad2[8];           // Q4 debt (0x18-0x1f)
    uint32_t f20;           // +0x20
    uint32_t f24;           // +0x24
    uint32_t f28;           // +0x28
    uint8_t f2c;            // +0x2c
};

// Stand-in (Q5 flagged until include/ has the class): two 0x10 string slots + fields.
class Cls1412619e0 {
public:
    char str1[0x10];        // +0x00 (address taken)
    char str2[0x10];        // +0x10 (address taken)
    uint32_t f20;           // +0x20
    uint32_t f24;           // +0x24
    uint32_t f28;           // +0x28
    uint8_t f2c;            // +0x2c

    Cls1412619e0* FUN_1412619e0(P2_142* p2);
};

Cls1412619e0* Cls1412619e0::FUN_1412619e0(P2_142* p2)
{
    char* def = &DAT_142c4bb83;
    FUN_140044040(this, p2->f00 ? p2->f00 : def, 0);
    FUN_140044040(str2, p2->f10 ? p2->f10 : def, 0);
    f20 = p2->f20;
    f24 = p2->f24;
    f28 = p2->f28;
    f2c = p2->f2c;
    return this;
}
}   // namespace f4m_1412619e0

// @f4 0x141261a60
namespace f4m_141261a60 {
// A counted string whose characters live on the heap while it is non-empty.  src: PDB 1.10.155
struct BSStringT
{
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

// One console macro (a named group of console commands).  src: PDB 1.10.155
struct ConsoleMacro
{
    BSStringT Macro;
    BSStringT Text;
    int iArgumentCount;
    int iLineCount;
    bool bCommand;
    bool bDefault;

    ConsoleMacro& operator=(const ConsoleMacro& that);
};

extern "C" const char DAT_142c4bb83[];
void FUN_140044040(BSStringT* dest, const char* source, bool aAppend);

// ConsoleMacro::operator=  // src: PDB 1.10.155
ConsoleMacro& ConsoleMacro::operator=(const ConsoleMacro& that)
{
    const char* macroText = that.Macro.pString != nullptr ? that.Macro.pString : DAT_142c4bb83;
    FUN_140044040(&this->Macro, macroText, 0);

    const char* commandText = that.Text.pString != nullptr ? that.Text.pString : DAT_142c4bb83;
    FUN_140044040(&this->Text, commandText, 0);

    this->iArgumentCount = that.iArgumentCount;
    this->iLineCount = that.iLineCount;
    this->bCommand = that.bCommand;
    this->bDefault = that.bDefault;
    return *this;
}
}   // namespace f4m_141261a60

// @f4 0x141261b90
namespace f4m_141261b90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b25e20(void*, int);

void* FUN_141261b90(void* apArg1, int apArg2)
{
    FUN_141b25e20(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141261b90

// @f4 0x141261bf0
namespace f4m_141261bf0 {
// Scaleform memory heap: only its Free slot (vtable +0x60) is used here
struct ScaleformMemoryHeapVtbl {
    void* unk00[12];
    void (*Free)(void* heap, void* memory);
};
struct ScaleformMemoryHeap {
    ScaleformMemoryHeapVtbl* vtbl;
};
// Scaleform::Memory::pGlobalHeap
extern ScaleformMemoryHeap* DAT_146577eb0;

// Console: a GameMenuBase (vtable at +0) that is also a BSInputEventUser (vtable at +0x10).  src: RTTI
struct Console {
    const void* const* vtable;
    void* unk08;
    const void* const* inputEventUserVtable;
};

// vtables of Console and of its BSInputEventUser subobject (src: RTTI)
extern const void* const DAT_142d85958[];
extern const void* const DAT_142d85a08[];
// GameMenuBase destructor
void FUN_140b325a0(Console* menu);

// src: RTTI: scalar deleting destructor of Console (vtable slot 0)
Console* Console_ScalarDeletingDestructor(Console* menu, uint32_t flags)
{
    menu->vtable = DAT_142d85958;
    menu->inputEventUserVtable = DAT_142d85a08;
    FUN_140b325a0(menu);
    if (flags & 1) {
        DAT_146577eb0->vtbl->Free(DAT_146577eb0, menu);
    }
    return menu;
}
}   // namespace f4m_141261bf0

// @f4 0x141261c40
namespace f4m_141261c40 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);

// Stand-in for the element type; its destructor is FUN_1404e16f0.
class Element_FUN_1404e16f0
{
public:
    ~Element_FUN_1404e16f0() throw();

    char data[0x80];
};

class Pair_141261c40
{
public:
    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(memory, false);
    }

    void* FUN_141261c40(uint32_t flags);

    Element_FUN_1404e16f0 first;
    Element_FUN_1404e16f0 second;
};

void* Pair_141261c40::FUN_141261c40(uint32_t flags)
{
    this->Pair_141261c40::~Pair_141261c40();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_141261c40

// @f4 0x141261cb0
namespace f4m_141261cb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141261860(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141261cb0(void* apArg1, int apArg2)
{
    FUN_141261860(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141261cb0

// @f4 0x141261d10
namespace f4m_141261d10 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

extern char DAT_142d85bf8[];
extern char* DAT_145adb510;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_141261d10(char* arg0, uint8_t arg1)
{
    *reinterpret_cast<char**>(arg0) = DAT_142d85bf8;
    DAT_145adb510 = 0;
    if ((arg1 & 1) != 0) {
        int value1 = DAT_1438cce00;
        if (value1 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(arg0, false);
    }
    return arg0;
}
}   // namespace f4m_141261d10

// @f4 0x141261d70
namespace f4m_141261d70 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// Receiver of forwarded text.  src: RTTI
class IStringForwarder
{
public:
    virtual ~IStringForwarder() {}
    virtual void ForwardString(const char* text) = 0;
};

// Prints forwarded text to the console log (ConsoleLogPrinter, RTTI).
class ConsoleLogPrinter : public IStringForwarder
{
public:
    void ForwardString(const char* text);

    ConsoleLogPrinter* FUN_141261d70(uint32_t flags);
};

// Deleting destructor: tears down to the forwarder interface and frees the object when asked to.
ConsoleLogPrinter* ConsoleLogPrinter::FUN_141261d70(uint32_t flags)
{
    this->IStringForwarder::~IStringForwarder();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_141261d70

// @f4 0x141261dc0
namespace f4m_141261dc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141261930(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141261dc0(void* apArg1, int apArg2)
{
    FUN_141261930(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141261dc0

// @f4 0x141261e20
namespace f4m_141261e20 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IStringForwarder, vtable slot 0 is its scalar deleting destructor)
class IStringForwarder
{
public:
	virtual ~IStringForwarder() {}

	void* FUN_141261e20(unsigned int flags);
};

void* IStringForwarder::FUN_141261e20(unsigned int flags)
{
	this->IStringForwarder::~IStringForwarder();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141261e20

// @f4 0x141261f30
namespace f4m_141261f30 {
// A key binding that starts unbound.  src: reasoned (-1 means no key)
struct HotkeyBinding {
    HotkeyBinding() : value(0xFFFFFFFFFFFFFFFFull) {}

    uint64_t value;
};

// `anonymous namespace'::ConsoleHotkey  src: modding community (Buffout 4 PDB, name); layout src: reasoned (from the default constructor)
struct ConsoleHotkey {
    ConsoleHotkey() : name(0), nameLength(0), text(0), textLength(0), modifiers(0) {}

    char* name;  // src: reasoned (cleared)
    uint32_t nameLength;  // src: reasoned (0)
    char* text;  // src: reasoned (cleared)
    uint32_t textLength;  // src: reasoned (0)
    HotkeyBinding key;  // src: reasoned
    uint32_t modifiers;  // src: reasoned (0)
};

// BSTArray<`anonymous namespace'::ConsoleHotkey, BSTArrayHeapAllocator>
struct ConsoleHotkeyArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add();  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a default item at the end; returns its index, or -1 when the block could not grow.
uint32_t ConsoleHotkeyArray::Add()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(ConsoleHotkey));
    if (index != (uint32_t)-1) {
        new (&static_cast<ConsoleHotkey*>(data)[index]) ConsoleHotkey;
    }
    return index;
}
}   // namespace f4m_141261f30

// @f4 0x141261fa0
namespace f4m_141261fa0 {
// `anonymous namespace'::ConsoleMacro  src: modding community (Buffout 4 PDB, name); layout src: reasoned (from the default constructor)
struct ConsoleMacro {
    ConsoleMacro() : name(0), nameLength(0), text(0), textLength(0), extra(0) {}

    char* name;  // src: reasoned (cleared)
    uint32_t nameLength;  // src: reasoned (0)
    char* text;  // src: reasoned (cleared)
    uint32_t textLength;  // src: reasoned (0)
    void* extra;  // src: reasoned (cleared)
    uint8_t unknown28[8];  // src: reasoned (left alone by the constructor)
};

// BSTArray<`anonymous namespace'::ConsoleMacro, BSTArrayHeapAllocator>
struct ConsoleMacroArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add();  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a default item at the end; returns its index, or -1 when the block could not grow.
uint32_t ConsoleMacroArray::Add()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(ConsoleMacro));
    if (index != (uint32_t)-1) {
        new (&static_cast<ConsoleMacro*>(data)[index]) ConsoleMacro;
    }
    return index;
}
}   // namespace f4m_141261fa0
