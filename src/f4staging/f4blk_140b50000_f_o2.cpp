// src/f4staging/f4blk_140b50000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140b5f000
namespace f4m_140b5f000 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_140b5f000 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* FUN_140b5f000(Owner_140b5f000* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_140b5f000

// @f4 0x140b5f020
namespace f4m_140b5f020 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_140b5f020 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* FUN_140b5f020(Owner_140b5f020* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_140b5f020

// @f4 0x140b5f040
namespace f4m_140b5f040 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_140b5f040 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* FUN_140b5f040(Owner_140b5f040* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_140b5f040

// @f4 0x140b5f060
namespace f4m_140b5f060 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_140b5f060 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* FUN_140b5f060(Owner_140b5f060* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_140b5f060

// @f4 0x140b5f080
namespace f4m_140b5f080 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_140b5f080 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* FUN_140b5f080(Owner_140b5f080* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_140b5f080

// @f4 0x140b5f0a0
namespace f4m_140b5f0a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140b5f0a0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140b5f0a0

// @f4 0x140b5f0e0
namespace f4m_140b5f0e0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140b5f0e0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140b5f0e0

// @f4 0x140b5f120
namespace f4m_140b5f120 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140b5f120(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140b5f120

// @f4 0x140b5f160
namespace f4m_140b5f160 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140b5f160(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140b5f160

// @f4 0x140b5f1a0
namespace f4m_140b5f1a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140b5f1a0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140b5f1a0

// @f4 0x140b5f1e0
namespace f4m_140b5f1e0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140b5f1e0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140b5f1e0

// @f4 0x140b5f220
namespace f4m_140b5f220 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140b5f220(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140b5f220

// @f4 0x140b5f2f0
namespace f4m_140b5f2f0 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140b5f2f0(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t offset = static_cast<uint64_t>(count) << 4;
        *dest = self->unk_0x00 + offset;
    }

    return dest;
}
}   // namespace f4m_140b5f2f0

// @f4 0x140b5f310
namespace f4m_140b5f310 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140b5f310(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t offset = (uint64_t)count * 3;
        uint64_t base = self->unk_0x00;
        *dest = base + (offset * 8);
    }

    return dest;
}
}   // namespace f4m_140b5f310

// @f4 0x140b5f340
namespace f4m_140b5f340 {
struct SourceContainer
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
};

extern "C" uint64_t* FUN_140b5f340(SourceContainer* rcx, uint64_t* rdx)
{
    if (rcx->unk10 == 0)
    {
        *rdx = 0;
        return rdx;
    }

    uint64_t val = rcx->unk00 + (static_cast<uint64_t>(rcx->unk10) * 0x108);
    *rdx = val;
    return rdx;
}
}   // namespace f4m_140b5f340

// @f4 0x140b5f370
namespace f4m_140b5f370 {
struct SourceContainer
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
};

extern "C" uint64_t* FUN_140b5f370(SourceContainer* rcx, uint64_t* rdx)
{
    if (rcx->unk10 == 0)
    {
        *rdx = 0;
        return rdx;
    }

    uint64_t val = rcx->unk00 + (static_cast<uint64_t>(rcx->unk10) * 0x108);
    *rdx = val;
    return rdx;
}
}   // namespace f4m_140b5f370

// @f4 0x140b5f3a0
namespace f4m_140b5f3a0 {
struct ArrayEntry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

struct EntryIterator
{
    ArrayEntry* current;

    EntryIterator(ArrayEntry* entry) : current(entry) {}
};

struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
    EntryIterator FUN_140b5f3a0() const;
};

// Returns the iterator one past the last entry (null for an empty array).
EntryIterator EntryArray::FUN_140b5f3a0() const
{
    return EntryIterator(size == 0 ? 0 : static_cast<ArrayEntry*>(data) + size);
}
}   // namespace f4m_140b5f3a0

// @f4 0x140b5f3c0
namespace f4m_140b5f3c0 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140b5f3c0(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t base = self->unk_0x00;
        uint64_t offset = static_cast<uint64_t>(count) << 6;
        *dest = base + offset;
    }

    return dest;
}
}   // namespace f4m_140b5f3c0

// @f4 0x140b5f3e0
namespace f4m_140b5f3e0 {
__int64 FUN_140b5f3e0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_140b5f3e0

// @f4 0x140b5f3f0
namespace f4m_140b5f3f0 {
struct UnkObject_140b5e620;

// Returns the object it was called on.
UnkObject_140b5e620* FUN_140b5f3f0(UnkObject_140b5e620* self)
{
    return self;
}
}   // namespace f4m_140b5f3f0

// @f4 0x140b5f400
namespace f4m_140b5f400 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140b5f400(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140b5f400

// @f4 0x140b5f420
namespace f4m_140b5f420 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140b5f420(void **item);
};

bool HolderStub::FUN_140b5f420(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140b5f420

// @f4 0x140b5f460
namespace f4m_140b5f460 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_140b5f460(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140b5f460

// @f4 0x140b5f470
namespace f4m_140b5f470 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void FUN_14000eea0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_140b5f470(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14000eea0((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140b5f470

// @f4 0x140b5f4c0
namespace f4m_140b5f4c0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140b5f4c0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140b5f4c0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140b5f4c0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140b5f4c0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140b5f4c0(void* context, Entry140b5f4c0** item)
{
    EntryManager140b5f4c0* manager = DAT_1458cd0a0;
    Entry140b5f4c0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140b5f4c0

// @f4 0x140b5fae0
namespace f4m_140b5fae0 {
class SWFToCodeFunctionHandler {
public:
    void FUN_142110390(const char* name, unsigned id);
};

void FUN_140b5fae0(SWFToCodeFunctionHandler* handler)
{
    handler->FUN_142110390("InitModManager", 67);
    handler->FUN_142110390("FollowMod", 68);
    handler->FUN_142110390("UnfollowMod", 69);
    handler->FUN_142110390("RateMod", 70);
    handler->FUN_142110390("DownloadMod", 72);
    handler->FUN_142110390("UpdateMod", 73);
    handler->FUN_142110390("DeleteMod", 74);
    handler->FUN_142110390("DeleteModFromLibrary", 75);
    handler->FUN_142110390("onDisabledLibraryPress", 76);
    handler->FUN_142110390("onBlacklistLibraryPress", 77);
    handler->FUN_142110390("ReportMod", 71);
    handler->FUN_142110390("InstallMod", 78);
    handler->FUN_142110390("UninstallMod", 79);
    handler->FUN_142110390("InstallMod_NonBnet", 80);
    handler->FUN_142110390("UninstallMod_NonBnet", 81);
    handler->FUN_142110390("searchForMods", 82);
    handler->FUN_142110390("onInitEULAAccepted", 84);
    handler->FUN_142110390("StartCategoryRefresh", 85);
    handler->FUN_142110390("populateDetails", 86);
    handler->FUN_142110390("confirmCloseManager", 90);
    handler->FUN_142110390("attemptCloseManager", 91);
    handler->FUN_142110390("LoadThumbnail", 92);
    handler->FUN_142110390("UnregisterImage", 93);
    handler->FUN_142110390("onDisplayImage", 94);
    handler->FUN_142110390("DeleteAllMods", 87);
    handler->FUN_142110390("DisableAllMods", 88);
    handler->FUN_142110390("UnlinkFromThirdParty", 89);
    handler->FUN_142110390("onLibraryReorderComplete", 95);
}
}   // namespace f4m_140b5fae0

// @f4 0x140b5fd40
namespace f4m_140b5fd40 {
namespace Scaleform {
namespace GFx {
class ObjectInterface;
class Value;
bool FUN_140b078a0(const Value *self, const Value &other);
void FUN_1420b9c80(ObjectInterface *self, Value *value, void *data);

class Value {
public:
  enum ValueType {
    VT_Undefined = 0,
    VT_Boolean = 2,
    VT_String = 6,
    VTC_ManagedBit = 0x40,
    VTC_ConvertBit = 0x80,
    VTC_TypeMask = VTC_ConvertBit | 0x0f
  };
  union ValueUnion {
    bool BValue;
    int IValue;
    double NValue;
    const char *pString;
    const char **pStringManaged;
    void *pData;
  };

  Value() : pObjectInterface(0), Type(VT_Undefined) {}
  ~Value() {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = VT_Undefined;
  }
  bool IsManagedValue() const {
    return ((static_cast<uint32_t>(Type) >> 6) & 1) != 0;
  }
  bool IsBool() const { return (Type & VTC_TypeMask) == VT_Boolean; }
  bool IsString() const { return (Type & VTC_TypeMask) == VT_String; }
  bool GetBool() const { return mValue.BValue; }
  int GetInt() const { return mValue.IValue; }
  double GetNumber() const { return mValue.NValue; }
  const char *GetString() const {
    return IsManagedValue() ? *mValue.pStringManaged : mValue.pString;
  }
  void ReleaseManagedValue() {
    FUN_1420b9c80(pObjectInterface, this, mValue.pData);
    pObjectInterface = 0;
  }
  __forceinline void SetBoolean(bool b) {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = VT_Boolean;
    mValue.BValue = b;
  }
  bool operator==(const Value &other) const { return FUN_140b078a0(this, other); }

  ObjectInterface *pObjectInterface;
  ValueType Type;
  ValueUnion mValue;
  uint64_t DataAux;
};

class FunctionHandler {
public:
  struct Params {
    Value *retVal;
    void *movie;
    Value *self;
    Value *argsWithThisRef;
    Value *args;
    unsigned argCount;
    void *userData;
  };
};
} // namespace GFx
} // namespace Scaleform
using Scaleform::GFx::Value;

class BSInputDeviceManager;
class ControlMap;
class MessageMenuManager;
class IMessageBoxCallback;

struct VirtualKeyboardInfo {
  const char *text;
  void (*done)(void *, const char *);
  void *reserved0;
  void *reserved1;
  unsigned maxLength;
  unsigned type;
  bool flagA;
  bool flagB;
  VirtualKeyboardInfo()
      : text(0), done(0), reserved0(0), reserved1(0), maxLength(0x40), type(0),
        flagA(false), flagB(false) {}
};

class BSVirtualKeyboardDevice {
public:
  virtual void Unk00();
  virtual void Unk01();
  virtual void Unk02();
  virtual void Unk03();
  virtual void Unk04();
  virtual void Unk05();
  virtual void Open(VirtualKeyboardInfo &info);
};

extern void FUN_1412ada10(MessageMenuManager *self, const char *apHeaderText,
                          const char *apBodyText,
                          IMessageBoxCallback *apCallback, int aWarningContext,
                          bool aEnsureUnique);
extern void FUN_141b28970(ControlMap *self, bool abAllow);
extern BSVirtualKeyboardDevice *FUN_141b2c000(BSInputDeviceManager *self);
extern void FUN_140b65330(const char *astrText);
extern bool FUN_140b6dd10(Value &arMenuObj);
extern void FUN_140b74890(void *, const char *);

extern void FUN_140b64dc0(Value &, Value &, Value &);
extern void FUN_140b68e00(Value &);
extern void FUN_140b69020(Value &);
extern void FUN_140b69240(Value &, float);
extern void FUN_140b698d0(Value &);
extern void FUN_140b69d40(Value &);
extern void FUN_140b6a9d0(Value &);
extern void FUN_140b6ae80(Value &);
extern void FUN_140b69500(Value &);
extern void FUN_140b69ed0(Value &);
extern void FUN_140b6a380(Value &);
extern void FUN_140b6a5e0(Value &);
extern void FUN_140b6a680(Value &);
extern void FUN_140b6a720(const char *);
extern void FUN_140b65510(const char *, const char *, bool);
extern void FUN_140b6be60();
extern void FUN_140b6bf60(int);
extern void FUN_140b6c020(Value &, bool, bool);
extern void FUN_140b6c2c0(unsigned);
extern void FUN_140b678e0(Value &);
extern void FUN_140b748c0();
extern void FUN_140b6d0c0(Value &);
extern void FUN_140b6d750(Value &);
extern void FUN_140b6d900(Value &);
extern void FUN_140b6e190();
extern void FUN_140b6e220();
extern void FUN_140b6b870(bool);

extern bool DAT_1438ad930;
extern unsigned DAT_145a67a2c;
extern MessageMenuManager *DAT_1458d0ae8;
extern ControlMap *DAT_1459da210;
extern BSInputDeviceManager *DAT_145a5f668;
extern Value DAT_145a67a60;
extern Value DAT_145a67a40;
extern const char DAT_142c4bb83[];

class IMenu {
public:
  virtual void Unk00();
  char pad08[0x18];
  Value menuObj;
  char pad40[0x228 - 0x40];
};

class StartMenuBase : public IMenu {
protected:
  void ModManager_Call(const Scaleform::GFx::FunctionHandler::Params &params);
};

// src: PC_PDB_2019 0x140b5fd40
void StartMenuBase::ModManager_Call(
    const Scaleform::GFx::FunctionHandler::Params &params) {
  switch ((int)(uintptr_t)params.userData) {
  case 31: {
    bool flag = DAT_1438ad930;
    params.retVal->SetBoolean(flag);
    break;
  }
  case 67:
    FUN_140b64dc0(params.args[0], params.args[1], params.args[2]);
    break;
  case 68:
    FUN_140b68e00(params.args[0]);
    break;
  case 69:
    FUN_140b69020(params.args[0]);
    break;
  case 70:
    FUN_140b69240(params.args[0], (float)params.args[1].GetNumber());
    break;
  case 72:
    FUN_140b698d0(params.args[0]);
    break;
  case 73:
    FUN_140b69d40(params.args[0]);
    break;
  case 74:
    FUN_140b6a9d0(params.args[0]);
    break;
  case 75:
    FUN_140b6ae80(params.args[0]);
    break;
  case 76:
    FUN_1412ada10(DAT_1458d0ae8, DAT_142c4bb83, "$CantInstallMod_Dependency", 0,
                  0x14, false);
    break;
  case 77:
    FUN_1412ada10(DAT_1458d0ae8, DAT_142c4bb83, "$CantInstallMod_Invalid", 0,
                  0x14, false);
    break;
  case 71:
    FUN_140b69500(params.args[0]);
    break;
  case 78:
    FUN_140b69ed0(params.args[0]);
    break;
  case 79:
    FUN_140b6a380(params.args[0]);
    break;
  case 80:
    FUN_140b6a5e0(params.args[0]);
    break;
  case 81:
    FUN_140b6a680(params.args[0]);
    break;
  case 82:
    FUN_140b6a720(params.args[0].GetString());
    break;
  case 48:
    if (params.args[params.argCount - 1] == DAT_145a67a60 ||
        params.args[params.argCount - 1] == DAT_145a67a40) {
      FUN_141b28970(DAT_1459da210, true);
      VirtualKeyboardInfo info;
      if (params.argCount >= 1 && params.args[0].IsString())
        info.text = params.args[0].GetString();
      if (params.argCount >= 2 && params.args[1].IsBool())
        info.flagB = params.args[1].GetBool();
      info.maxLength = 0x40;
      info.done = FUN_140b74890;
      info.type = 0x15e;
      FUN_141b2c000(DAT_145a5f668)->Open(info);
    }
    break;
  case 49:
    if (params.args[0] == DAT_145a67a60)
      FUN_141b28970(DAT_1459da210, false);
    break;
  case 46:
    if (params.args[2] == DAT_145a67a60)
      FUN_140b65510(params.args[0].GetString(), params.args[1].GetString(), false);
    break;
  case 47:
    if (params.args[0] == DAT_145a67a60)
      FUN_140b6be60();
    break;
  case 84:
    FUN_140b65330("$Waiting for data...");
    DAT_145a67a2c |= 2;
    break;
  case 51:
    if (params.args[1] == DAT_145a67a60)
      FUN_140b6bf60(params.args[0].GetInt());
    break;
  case 50:
    if (params.args[3] == DAT_145a67a60)
      FUN_140b6c020(params.args[0], params.args[1].GetBool(), params.args[2].GetBool());
    break;
  case 85:
    FUN_140b6c2c0(params.args[0].GetInt());
    break;
  case 86:
    FUN_140b678e0(params.args[0]);
    break;
  case 90:
    FUN_140b748c0();
    break;
  case 91: {
    bool closed = FUN_140b6dd10(menuObj);
    params.retVal->SetBoolean(closed);
    break;
  }
  case 92:
    FUN_140b6d0c0(params.args[0]);
    break;
  case 93:
    FUN_140b6d750(params.args[0]);
    break;
  case 94:
    FUN_140b6d900(params.args[0]);
    break;
  case 87:
    FUN_140b6e190();
    break;
  case 88:
    FUN_140b6e220();
    break;
  case 95:
    FUN_140b6b870(false);
    break;
  case 42:
    params.retVal->SetBoolean(false);
    break;
  }
}
}   // namespace f4m_140b5fd40
