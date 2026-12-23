// src/f4staging/f4blk_140720000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140729020
namespace f4m_140729020 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

unsigned int FUN_140729020(UnkObject* self) {
    return self->unk04;
}
}   // namespace f4m_140729020

// @f4 0x140729030
namespace f4m_140729030 {
// Stores a 32-bit value at offset 8 of the object.
// src: reasoned name from the stored field offset
void FUN_140729030(int* object, int value)
{
    object[2] = value;
}
}   // namespace f4m_140729030

// @f4 0x140729040
namespace f4m_140729040 {
// Stores a byte at offset 2 of the object.
// src: reasoned name from the stored field offset
void FUN_140729040(unsigned char* object, unsigned char value)
{
    object[2] = value;
}
}   // namespace f4m_140729040

// @f4 0x140729050
namespace f4m_140729050 {
// Stores a byte at offset 1 of the object.
// src: reasoned name from the stored field offset
void FUN_140729050(unsigned char* object, unsigned char value)
{
    object[1] = value;
}
}   // namespace f4m_140729050

// @f4 0x140729060
namespace f4m_140729060 {
// Stores a byte at offset 3 of the object.
// src: reasoned name from the stored field offset
void FUN_140729060(unsigned char* object, unsigned char value)
{
    object[3] = value;
}
}   // namespace f4m_140729060

// @f4 0x140729070
namespace f4m_140729070 {
// Stores a byte at offset 4 of the object.
// src: reasoned name from the stored field offset
void FUN_140729070(unsigned char* object, unsigned char value)
{
    object[4] = value;
}
}   // namespace f4m_140729070

// @f4 0x140729080
namespace f4m_140729080 {
// Stand-in for the owner class until include/ defines it.
struct Owner_140729080 {
    bool flag;
};

// Stores the incoming flag into the object's leading byte.
void FUN_140729080(Owner_140729080* self, bool value)
{
    self->flag = value;
}
}   // namespace f4m_140729080

// @f4 0x140729090
namespace f4m_140729090 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140729090(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140729090

// @f4 0x1407290b0
namespace f4m_1407290b0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1407290b0(void **item);
};

bool HolderStub::FUN_1407290b0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1407290b0

// @f4 0x1407290f0
namespace f4m_1407290f0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1407290f0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1407290f0

// @f4 0x140729100
namespace f4m_140729100 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140729100(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140729100

// @f4 0x140729150
namespace f4m_140729150 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140729150(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140729150

// @f4 0x1407291b0
namespace f4m_1407291b0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1407291b0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1407291b0

// @f4 0x1407291e0
namespace f4m_1407291e0 {
void FUN_1400115b0(void *object);

int FUN_1407291e0(void *object) {
  FUN_1400115b0(*reinterpret_cast<void **>(object));
  return 1;
}
}   // namespace f4m_1407291e0

// @f4 0x140729200
namespace f4m_140729200 {
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And8And10(uint8_t* fields) {
    fields[0] = 0x2;
    *reinterpret_cast<uint32_t*>(fields + 8) = 0;
    *reinterpret_cast<uint32_t*>(fields + 16) = 0;
    return fields;
}
}   // namespace f4m_140729200

// @f4 0x140729220
namespace f4m_140729220 {
class TESForm;

// src: PC_PDB_2019 (PACK_TARG_TYPE)
enum PACK_TARG_TYPE
{
};

// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
};

// src: PC_PDB_2019 (PACK_INTERRUPT_TARGET)
enum PACK_INTERRUPT_TARGET
{
};

// src: PC_PDB_2019 (PACK_TARG_FILE)
struct PACK_TARG_FILE
{
    uint8_t eTargType;  // 00
    uint32_t iFormID;   // 04
    int32_t iValue;     // 08
    float fPadding;     // 0c
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    PackageTarget(PACK_TARG_FILE* apPTFile);

    void SetTargType(PACK_TARG_TYPE aeType)
    {
        if (eTargType == aeType)
            return;
        eTargType = (uint8_t)aeType;
        switch (aeType) {
        case 0:
            iRefHandle = 0;
            break;
        case 1:
            pObject = 0;
            break;
        case 2:
            eObjType = (PACKAGE_OBJECT_TYPE)0;
            break;
        case 4:
            uiAliasID = (uint32_t)-1;
            break;
        case 5:
            eInterruptTarg = (PACK_INTERRUPT_TARGET)-1;
            break;
        case 6:
            iRefHandle = 0;
            break;
        case 8:
            uiAliasID = 0;
            break;
        }
    }
    void SetTargValue(int32_t aiValue) { iValue = aiValue; }

    uint8_t eTargType;      // 00
    union {
        uint32_t iRefHandle;
        TESForm* pObject;
        TESForm* pRefOrObj;
        PACKAGE_OBJECT_TYPE eObjType;
        uint32_t uiAliasID;
        PACK_INTERRUPT_TARGET eInterruptTarg;
    };                      // 08
    int32_t iValue;         // 10
};

// src: PC_PDB_2019 0x140729220
PackageTarget::PackageTarget(PACK_TARG_FILE* apPTFile)
{
    SetTargType((PACK_TARG_TYPE)apPTFile->eTargType);
    SetTargValue(apPTFile->iValue);
    switch (eTargType) {
    case 0:
    case 1:
    case 3:
    case 7:
        pObject = (TESForm*)(uintptr_t)apPTFile->iFormID;
        break;
    case 2:
    case 4:
    case 5:
    case 8:
        uiAliasID = apPTFile->iFormID;
        break;
    case 6:
        pObject = 0;
        break;
    }
}
}   // namespace f4m_140729220

// @f4 0x140729300
namespace f4m_140729300 {
class TESForm;

// src: PC_PDB_2019 (PACK_TARG_TYPE)
enum PACK_TARG_TYPE
{
};

// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
};

// src: PC_PDB_2019 (PACK_INTERRUPT_TARGET)
enum PACK_INTERRUPT_TARGET
{
};

// src: PC_PDB_2019 (PACK_TARG_FILE_ALT)
struct PACK_TARG_FILE_ALT
{
    uint8_t eTargType;  // 00
    uint32_t iFormID;   // 04
    int32_t iValue;     // 08
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    PackageTarget(PACK_TARG_FILE_ALT* apPTFile);

    void SetTargType(PACK_TARG_TYPE aeType)
    {
        if (eTargType == aeType)
            return;
        eTargType = (uint8_t)aeType;
        switch (aeType) {
        case 0:
            iRefHandle = 0;
            break;
        case 1:
            pObject = 0;
            break;
        case 2:
            eObjType = (PACKAGE_OBJECT_TYPE)0;
            break;
        case 4:
            uiAliasID = (uint32_t)-1;
            break;
        case 5:
            eInterruptTarg = (PACK_INTERRUPT_TARGET)-1;
            break;
        case 6:
            iRefHandle = 0;
            break;
        case 8:
            uiAliasID = 0;
            break;
        }
    }
    void SetTargValue(int32_t aiValue) { iValue = aiValue; }

    uint8_t eTargType;      // 00
    union {
        uint32_t iRefHandle;
        TESForm* pObject;
        TESForm* pRefOrObj;
        PACKAGE_OBJECT_TYPE eObjType;
        uint32_t uiAliasID;
        PACK_INTERRUPT_TARGET eInterruptTarg;
    };                      // 08
    int32_t iValue;         // 10
};

// src: PC_PDB_2019 0x140729300
PackageTarget::PackageTarget(PACK_TARG_FILE_ALT* apPTFile)
{
    SetTargType((PACK_TARG_TYPE)apPTFile->eTargType);
    SetTargValue(apPTFile->iValue);
    switch (eTargType) {
    case 0:
    case 1:
    case 3:
    case 7:
        pObject = (TESForm*)(uintptr_t)apPTFile->iFormID;
        break;
    case 2:
    case 4:
    case 5:
    case 8:
        uiAliasID = apPTFile->iFormID;
        break;
    case 6:
        pObject = 0;
        break;
    }
}
}   // namespace f4m_140729300

// @f4 0x1407293e0
namespace f4m_1407293e0 {
// Does nothing (an empty override or callback).
void FUN_1407293e0()
{
}
}   // namespace f4m_1407293e0

// @f4 0x1407293f0
namespace f4m_1407293f0 {
// A reference handle.
struct T93F0Handle {
    uint32_t value;   // 00
};

// A form as this code reads it: flags at +0x28.
struct T93F0Form {
    char unk00[0x28];   // 00
    uint32_t flags;     // 28
};

// What a target is resolved against: the subject reference and the package data.
struct T93F0Context {
    void* subject;      // 00
    void* package;      // 08
};

extern uint32_t DAT_1438cce04;  // the invalid handle

T93F0Form* FUN_140481000(void* subject, void* form);                              // the subject's matching form
T93F0Handle* FUN_14000a8a0(T93F0Handle* handle, T93F0Form* form);                  // the handle of a form
T93F0Handle* FUN_1405dcf60(void* package, T93F0Handle* handle, uint32_t index);    // a package target's handle
T93F0Handle* FUN_1405dce70(void* package, T93F0Handle* handle, uint32_t index, uint32_t unk);  // a package target's handle
T93F0Handle* FUN_140411410(void* reference, T93F0Handle* handle);                 // a reference's handle

// src: reasoned name (a procedure target; the real name is not known yet).
// A target: its kind (0-8) and what it names.
class T93F0Target {
public:
    uint8_t kind;        // 00
    char unk01[0x07];    // 01
    void* data;          // 08
    uint32_t extra;      // 10

    T93F0Handle FUN_1407293f0(T93F0Context* context);
};

inline void* T93F0FormOf(const T93F0Target* target)
{
    return target->kind == 3 ? target->data : NULL;
}

// The reference handle the target names in the context: a stored handle (kind 0), the subject's matching form
// (kind 3, invalid when that form has none of the low ten flag bits set), a package target (kinds 4 and 8) or the
// subject (kinds 5 and 6); any other kind gives the invalid handle.
T93F0Handle T93F0Target::FUN_1407293f0(T93F0Context* context)
{
    T93F0Handle made;
    T93F0Handle found4;
    T93F0Handle found8;
    T93F0Handle subject5;
    T93F0Handle subject6;
    T93F0Handle handle;
    handle.value = DAT_1438cce04;
    switch (kind) {
    case 0:
        handle.value = *reinterpret_cast<uint32_t*>(&data);
        return handle;
    case 3: {
        T93F0Form* form = FUN_140481000(context->subject, T93F0FormOf(this));
        if (form && !(form->flags & 0x3FF)) {
            handle.value = DAT_1438cce04;
            return handle;
        }
        FUN_14000a8a0(&made, form);
        handle = made;
        return handle;
    }
    case 4:
        if (context->package) {
            handle = *FUN_1405dcf60(context->package, &found4, *reinterpret_cast<uint32_t*>(&data));
            return handle;
        }
        break;
    case 8:
        if (context->package) {
            handle = *FUN_1405dce70(context->package, &found8, *reinterpret_cast<uint32_t*>(&data), extra);
            return handle;
        }
        break;
    case 5:
        handle = *FUN_140411410(context->subject, &subject5);
        break;
    case 6:
        handle = *FUN_140411410(context->subject, &subject6);
        break;
    }
    return handle;
}
}   // namespace f4m_1407293f0

// @f4 0x140729520
namespace f4m_140729520 {
// Stand-in for the object whose byte field at 0x0 is read.
struct UnkObject_140729520 {
    uint8_t unk00;
};

uint8_t FUN_140729520(UnkObject_140729520* self)
{
    return self->unk00;
}
}   // namespace f4m_140729520

// @f4 0x140729530
namespace f4m_140729530 {
struct Obj {
    unsigned char m_type;
    char m_pad_0x1[0x7];
    void* m_value;
};

void* FUN_140729530(Obj* self) { return self->m_type == 1 ? self->m_value : 0; }
}   // namespace f4m_140729530

// @f4 0x140729550
namespace f4m_140729550 {
// Reasoned: a typed value; the 32-bit payload when the type is 2, else 0.
struct FUN_140729550_Value
{
    uint32_t FUN_140729550() const;

    uint8_t  type;  // 0x00
    uint8_t  unk01[7];
    uint32_t value; // 0x08
};

uint32_t FUN_140729550_Value::FUN_140729550() const
{
    return type == 2 ? value : 0;
}
}   // namespace f4m_140729550

// @f4 0x140729570
namespace f4m_140729570 {
// Reasoned: a typed value; the 32-bit payload when the type is 4, else -1.
struct FUN_140729570_Value
{
    int32_t FUN_140729570() const;

    uint8_t type;      // 0x00
    uint8_t unk01[7];
    int32_t value;     // 0x08
};

int32_t FUN_140729570_Value::FUN_140729570() const
{
    return type == 4 ? value : -1;
}
}   // namespace f4m_140729570

// @f4 0x140729590
namespace f4m_140729590 {
// Reasoned: a typed value; the 32-bit payload when the type is 8, else -1.
struct FUN_140729590_Value
{
    int32_t FUN_140729590() const;

    uint8_t type;      // 0x00
    uint8_t unk01[7];
    int32_t value;     // 0x08
};

int32_t FUN_140729590_Value::FUN_140729590() const
{
    return type == 8 ? value : -1;
}
}   // namespace f4m_140729590

// @f4 0x1407295b0
namespace f4m_1407295b0 {
// Reasoned: a typed value; the 32-bit payload when the type is 5, else -1.
struct FUN_1407295b0_Value
{
    int32_t FUN_1407295b0() const;

    uint8_t type;      // 0x00
    uint8_t unk01[7];
    int32_t value;     // 0x08
};

int32_t FUN_1407295b0_Value::FUN_1407295b0() const
{
    return type == 5 ? value : -1;
}
}   // namespace f4m_1407295b0

// @f4 0x1407295d0
namespace f4m_1407295d0 {
// The object whose value this accessor returns.
struct Holder_1407295d0
{
    uint64_t unk00; // 00
    uint64_t unk08; // 08
    uint32_t value; // 10
};

// Returns the object's value.
uint32_t FUN_1407295d0(Holder_1407295d0* self)
{
    return self->value;
}
}   // namespace f4m_1407295d0

// @f4 0x1407295e0
namespace f4m_1407295e0 {
struct Obj {
    unsigned char m_type;
    char m_pad_0x1[0x7];
    void* m_value;
};

void* FUN_1407295e0(Obj* self) { return self->m_type == 3 ? self->m_value : 0; }
}   // namespace f4m_1407295e0

// @f4 0x140729600
namespace f4m_140729600 {
struct Obj {
    unsigned char m_type;
    char m_pad_0x1[0x7];
    void* m_value;
};

void* FUN_140729600(Obj* self) { return self->m_type == 7 ? self->m_value : 0; }
}   // namespace f4m_140729600

// @f4 0x140729620
namespace f4m_140729620 {
class TESForm;

// src: PC_PDB_2019 (PACK_TARG_TYPE)
enum PACK_TARG_TYPE
{
};

// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
};

// src: PC_PDB_2019 (PACK_INTERRUPT_TARGET)
enum PACK_INTERRUPT_TARGET
{
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    void SetTargType(PACK_TARG_TYPE aeType);
    void SetTargValue(int32_t aiValue) { iValue = aiValue; }

    uint8_t eTargType;      // 00
    union {
        uint32_t iRefHandle;
        TESForm* pObject;
        TESForm* pRefOrObj;
        PACKAGE_OBJECT_TYPE eObjType;
        uint32_t uiAliasID;
        PACK_INTERRUPT_TARGET eInterruptTarg;
    };                      // 08
    int32_t iValue;         // 10
};

// src: PC_PDB_2019 0x140729620
void PackageTarget::SetTargType(PACK_TARG_TYPE aeType)
{
    if (eTargType == aeType)
        return;
    eTargType = (uint8_t)aeType;
    switch (eTargType) {
    case 0:
        iRefHandle = 0;
        break;
    case 1:
        pObject = 0;
        break;
    case 2:
        eObjType = (PACKAGE_OBJECT_TYPE)0;
        break;
    case 4:
        uiAliasID = (uint32_t)-1;
        break;
    case 5:
        eInterruptTarg = (PACK_INTERRUPT_TARGET)-1;
        break;
    case 6:
        iRefHandle = 0;
        break;
    case 8:
        uiAliasID = 0;
        break;
    }
}
}   // namespace f4m_140729620

// @f4 0x1407296a0
namespace f4m_1407296a0 {
extern "C" uint32_t DAT_1438cce04;
extern "C" void FUN_14000a8a0(uint32_t* out);

struct Param_1407296a0 {
    uint8_t unk00[0x28];
    uint32_t flags;
};

extern "C" void FUN_1407296a0(uint8_t* self, Param_1407296a0* param)
{
    uint32_t value;
    if (param != nullptr && (param->flags & 0x3FF) == 0) {
        value = DAT_1438cce04;
    } else {
        FUN_14000a8a0(&value);
    }
    if (*self == 0) {
        *(uint32_t*)(self + 8) = value;
    }
}
}   // namespace f4m_1407296a0

// @f4 0x1407296f0
namespace f4m_1407296f0 {
// Reasoned: a typed value; stores the 32-bit payload only for type 0.
struct FUN_1407296f0_Value
{
    void FUN_1407296f0(const uint32_t& v);

    uint8_t  type;  // 0x00
    uint8_t  unk01[7];
    uint32_t value; // 0x08
};

void FUN_1407296f0_Value::FUN_1407296f0(const uint32_t& v)
{
    if (type == 0)
        value = v;
}
}   // namespace f4m_1407296f0

// @f4 0x140729710
namespace f4m_140729710 {
// Reasoned: a typed value; the setter only stores when the type is 1.
struct FUN_140729710_Value
{
    void FUN_140729710(void* value);

    uint8_t type;  // 0x00
    void*   value; // 0x08
};

void FUN_140729710_Value::FUN_140729710(void* v)
{
    if (type == 1)
        value = v;
}
}   // namespace f4m_140729710

// @f4 0x140729730
namespace f4m_140729730 {
// A tagged value: an 8-bit kind at +0x0 and a 32-bit value at +0x8.
struct TaggedValue_140729730
{
	unsigned char m_kind;  // 00
	int unk04;             // 04
	int m_value;           // 08

	void FUN_140729730(int a_value);
};

// Stores the value only when the kind is 2.
void TaggedValue_140729730::FUN_140729730(int a_value)
{
	if (m_kind == 2)
		m_value = a_value;
}
}   // namespace f4m_140729730

// @f4 0x140729740
namespace f4m_140729740 {
// A tagged value: an 8-bit kind at +0x0 and a 32-bit value at +0x8.
struct TaggedValue_140729740
{
	unsigned char m_kind;  // 00
	int unk04;             // 04
	int m_value;           // 08

	void FUN_140729740(int a_value);
};

// Stores the value only when the kind is 4.
void TaggedValue_140729740::FUN_140729740(int a_value)
{
	if (m_kind == 4)
		m_value = a_value;
}
}   // namespace f4m_140729740

// @f4 0x140729750
namespace f4m_140729750 {
// Reasoned: a typed value; for type 8 stores two 32-bit parts.
struct FUN_140729750_Value
{
    void FUN_140729750(uint32_t first, uint32_t second);

    uint8_t  type;    // 0x00
    uint8_t  unk01[7];
    uint32_t first;   // 0x08
    uint32_t unk0C;
    uint32_t second;  // 0x10
};

void FUN_140729750_Value::FUN_140729750(uint32_t a, uint32_t b)
{
    if (type == 8)
    {
        first = a;
        second = b;
    }
}
}   // namespace f4m_140729750

// @f4 0x140729770
namespace f4m_140729770 {
// A tagged value: an 8-bit kind at +0x0 and a 32-bit value at +0x8.
struct TaggedValue_140729770
{
	unsigned char m_kind;  // 00
	int unk04;             // 04
	int m_value;           // 08

	void FUN_140729770(int a_value);
};

// Stores the value only when the kind is 5.
void TaggedValue_140729770::FUN_140729770(int a_value)
{
	if (m_kind == 5)
		m_value = a_value;
}
}   // namespace f4m_140729770

// @f4 0x140729780
namespace f4m_140729780 {
// Stand-in for the object whose int field at 0x10 is written.
struct UnkObject_140729780 {
    uint64_t unk00;
    uint64_t unk08;
    int unk10;
};

void FUN_140729780(UnkObject_140729780* self, int value)
{
    self->unk10 = value;
}
}   // namespace f4m_140729780

// @f4 0x140729790
namespace f4m_140729790 {
// Reasoned: a typed value; the setter only stores when the type is 3.
struct FUN_140729790_Value
{
    void FUN_140729790(void* value);

    uint8_t type;  // 0x00
    void*   value; // 0x08
};

void FUN_140729790_Value::FUN_140729790(void* v)
{
    if (type == 3)
        value = v;
}
}   // namespace f4m_140729790

// @f4 0x1407297b0
namespace f4m_1407297b0 {
// Reasoned: a typed value; the setter only stores when the type is 7.
struct FUN_1407297b0_Value
{
    void FUN_1407297b0(void* value);

    uint8_t type;  // 0x00
    void*   value; // 0x08
};

void FUN_1407297b0_Value::FUN_1407297b0(void* v)
{
    if (type == 7)
        value = v;
}
}   // namespace f4m_1407297b0

// @f4 0x1407297d0
namespace f4m_1407297d0 {
class TESForm;
class TESObjectREFR;

// src: reasoned name (the invalid handle value a default handle copies)
extern uint32_t DAT_1438cce04;

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() { m_handle.m_handle = DAT_1438cce04; }
    BSPointerHandle(const BSPointerHandle& other) : m_handle(other.m_handle) {}

    bool operator==(const BSPointerHandle& other) const { return m_handle.m_handle == other.m_handle.m_handle; }
    bool operator!=(const BSPointerHandle& other) const { return m_handle.m_handle != other.m_handle.m_handle; }

    Handle m_handle;
};

// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
};

// src: PC_PDB_2019 (PACK_INTERRUPT_TARGET)
enum PACK_INTERRUPT_TARGET
{
};

// src: PC_PDB_2019 (PACK_TARG_TYPE)
enum PACK_TARG_TYPE
{
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    void Copy(PackageTarget* apCopy);

    void SetTargType(PACK_TARG_TYPE aeType);
    void SetTargReference(BSPointerHandle<TESObjectREFR> ahRef)
    {
        if (eTargType == 0)
            iRefHandle = ahRef.m_handle.m_handle;
    }
    void SetTargObject(TESForm* apObject)
    {
        if (eTargType == 1)
            pObject = apObject;
    }
    void SetTargObjectType(PACKAGE_OBJECT_TYPE aeType)
    {
        if (eTargType == 2)
            eObjType = aeType;
    }
    void SetTargValue(int32_t aiValue) { iValue = aiValue; }
    int32_t GetTargValue() const { return iValue; }

    // src: reasoned name (alias target accessors, types 4 and 8)
    uint32_t GetTargAlias() const { return eTargType == 4 ? uiAliasID : (uint32_t)-1; }
    void SetTargAlias(uint32_t auiAliasID)
    {
        if (eTargType == 4)
            uiAliasID = auiAliasID;
    }
    // src: reasoned name (alias collection target with a count, type 8)
    uint32_t GetTargAliasCollection() const { return eTargType == 8 ? uiAliasID : (uint32_t)-1; }
    void SetTargAliasCollection(uint32_t auiAliasID, int32_t aiCount)
    {
        if (eTargType == 8) {
            uiAliasID = auiAliasID;
            iValue = aiCount;
        }
    }
    // src: reasoned name (interrupt target accessors, type 5)
    PACK_INTERRUPT_TARGET GetTargInterrupt() const { return eTargType == 5 ? eInterruptTarg : (PACK_INTERRUPT_TARGET)-1; }
    void SetTargInterrupt(PACK_INTERRUPT_TARGET aeTarget)
    {
        if (eTargType == 5)
            eInterruptTarg = aeTarget;
    }
    // src: reasoned name (reference-or-object target accessors, type 3)
    TESForm* GetTargRefOrObj() const { return eTargType == 3 ? pRefOrObj : 0; }
    void SetTargRefOrObj(TESForm* apForm)
    {
        if (eTargType == 3)
            pRefOrObj = apForm;
    }
    // src: reasoned name (keyword-style object target accessors, type 7)
    TESForm* GetTargKeywordObject() const { return eTargType == 7 ? pObject : 0; }
    void SetTargKeywordObject(TESForm* apForm)
    {
        if (eTargType == 7)
            pObject = apForm;
    }
    // src: reasoned name (object target accessor, type 1)
    TESForm* GetTargObject() const { return eTargType == 1 ? pObject : 0; }
    PACKAGE_OBJECT_TYPE GetTargObjectType() const { return eTargType == 2 ? eObjType : (PACKAGE_OBJECT_TYPE)0; }

private:
    BSPointerHandle<TESObjectREFR> GetTargReference() const
    {
        if (eTargType == 0) {
            BSPointerHandle<TESObjectREFR> handle;
            handle.m_handle.m_handle = iRefHandle;
            return handle;
        }
        return BSPointerHandle<TESObjectREFR>();
    }

public:
    uint8_t eTargType;      // 00
    union {
        uint32_t iRefHandle;
        TESForm* pObject;
        TESForm* pRefOrObj;
        PACKAGE_OBJECT_TYPE eObjType;
        uint32_t uiAliasID;
        PACK_INTERRUPT_TARGET eInterruptTarg;
    };                      // 08
    int32_t iValue;         // 10
};

// src: PC_PDB_2019 0x1407297d0
void PackageTarget::Copy(PackageTarget* apCopy)
{
    if (!apCopy)
        return;
    SetTargType((PACK_TARG_TYPE)apCopy->eTargType);
    SetTargReference(apCopy->GetTargReference());
    SetTargObject(apCopy->GetTargObject());
    SetTargObjectType(apCopy->GetTargObjectType());
    SetTargAlias(apCopy->GetTargAlias());
    SetTargAliasCollection(apCopy->GetTargAliasCollection(), apCopy->GetTargValue());
    SetTargValue(apCopy->GetTargValue());
    SetTargInterrupt(apCopy->GetTargInterrupt());
    SetTargRefOrObj(apCopy->GetTargRefOrObj());
    SetTargKeywordObject(apCopy->GetTargKeywordObject());
}
}   // namespace f4m_1407297d0

// @f4 0x1407298c0
namespace f4m_1407298c0 {
class TESForm;
class TESObjectREFR;

// src: reasoned name (the invalid handle value a default handle copies)
extern uint32_t DAT_1438cce04;

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() { m_handle.m_handle = DAT_1438cce04; }
    BSPointerHandle(const BSPointerHandle& other) : m_handle(other.m_handle) {}

    bool operator==(const BSPointerHandle& other) const { return m_handle.m_handle == other.m_handle.m_handle; }
    bool operator!=(const BSPointerHandle& other) const { return m_handle.m_handle != other.m_handle.m_handle; }

    Handle m_handle;
};

// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
};

// src: PC_PDB_2019 (PACK_INTERRUPT_TARGET)
enum PACK_INTERRUPT_TARGET
{
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    bool Compare(PackageTarget* apCompare);

    PACKAGE_OBJECT_TYPE GetTargObjectType() const { return eTargType == 2 ? eObjType : (PACKAGE_OBJECT_TYPE)0; }

private:
    BSPointerHandle<TESObjectREFR> GetTargReference() const
    {
        if (eTargType == 0) {
            BSPointerHandle<TESObjectREFR> handle;
            handle.m_handle.m_handle = iRefHandle;
            return handle;
        }
        return BSPointerHandle<TESObjectREFR>();
    }

public:

    uint8_t eTargType;      // 00
    union {
        uint32_t iRefHandle;
        TESForm* pObject;
        TESForm* pRefOrObj;
        PACKAGE_OBJECT_TYPE eObjType;
        uint32_t uiAliasID;
        PACK_INTERRUPT_TARGET eInterruptTarg;
    };                      // 08
    int32_t iValue;         // 10
};

// src: PC_PDB_2019 0x1407298c0
bool PackageTarget::Compare(PackageTarget* apCompare)
{
    if (!apCompare)
        return true;
    if (eTargType != apCompare->eTargType)
        return true;
    if (GetTargReference() != apCompare->GetTargReference())
        return true;
    if ((eTargType == 1 ? pObject : 0) != (apCompare->eTargType == 1 ? apCompare->pObject : 0))
        return true;
    if (GetTargObjectType() != apCompare->GetTargObjectType())
        return true;
    if ((eTargType == 4 ? uiAliasID : (uint32_t)-1) != (apCompare->eTargType == 4 ? apCompare->uiAliasID : (uint32_t)-1))
        return true;
    if ((eTargType == 8 ? uiAliasID : (uint32_t)-1) != (apCompare->eTargType == 8 ? apCompare->uiAliasID : (uint32_t)-1))
        return true;
    if (iValue != apCompare->iValue)
        return true;
    if ((eTargType == 3 ? pRefOrObj : 0) != (apCompare->eTargType == 3 ? apCompare->pRefOrObj : 0))
        return true;
    if ((eTargType == 7 ? pObject : 0) != (apCompare->eTargType == 7 ? apCompare->pObject : 0))
        return true;
    return false;
}
}   // namespace f4m_1407298c0

// @f4 0x140729a00
namespace f4m_140729a00 {
class TESFile;
class TESObjectREFR;

// src: reasoned name (the invalid handle value a default handle copies)
extern uint32_t DAT_1438cce04;

// src: symbol map (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    // src: reasoned name (slot 57, called on the owner when a target form is missing)
    virtual void MarkMissingForm();

    static TESForm* GetFormByNumericID(uint32_t formID);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);
    TESFile* GetFile(int32_t index);

    uint8_t pad08[0x1a - 0x08];
    uint8_t formType;       // 1a
    uint8_t pad1b[0x20 - 0x1b];
};



// src: symbol map (BSHandleRefObject)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();

    bool IsHandleValid() const { return (m_uiRefCount & 0x3ff) != 0; }

    uint32_t m_uiRefCount;      // 08
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() { m_handle.m_handle = DAT_1438cce04; }
    BSPointerHandle(const BSPointerHandle& other) : m_handle(other.m_handle) {}
    explicit BSPointerHandle(T* apPointer);

    Handle m_handle;
};

class HandleManager;

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apPointer);
};

template <class T, class Handle>
inline BSPointerHandle<T, Handle>::BSPointerHandle(T* apPointer)
{
    if (!apPointer || apPointer->IsHandleValid()) {
        BSPointerHandle<T, Handle> handle = BSPointerHandleManagerInterface<T, HandleManager>::CreateHandle(apPointer);
        m_handle = handle.m_handle;
    } else {
        m_handle.m_handle = DAT_1438cce04;
    }
}

// src: symbol map (TESPackage)
class TESPackage : public TESForm
{
public:
    // src: callee placeholder (TESPackage member at 0x140718fa0)
    void FUN_140718fa0();
};

// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
};

// src: PC_PDB_2019 (PACK_INTERRUPT_TARGET)
enum PACK_INTERRUPT_TARGET
{
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    void InitItem(TESForm* apOwner);

    uint8_t eTargType;      // 00
    union {
        uint32_t iRefHandle;
        TESForm* pObject;
        TESForm* pRefOrObj;
        PACKAGE_OBJECT_TYPE eObjType;
        uint32_t uiAliasID;
        PACK_INTERRUPT_TARGET eInterruptTarg;
    };                      // 08
    int32_t iValue;         // 10
};

// src: PC_PDB_2019 0x140729a00
void PackageTarget::InitItem(TESForm* apOwner)
{
    switch (eTargType) {
    case 0:
        {
            uint32_t uitempint = iRefHandle;
            TESForm::AddCompileIndex(uitempint, apOwner->GetFile(-1));
            TESObjectREFR* ref = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(uitempint));
            if (!ref) {
                if (apOwner)
                    apOwner->MarkMissingForm();
            } else {
                // the game creates the reference's handle once here as well; the result is not used
                BSPointerHandle<TESObjectREFR> check(ref);
            }
            BSPointerHandle<TESObjectREFR> handle(ref);
            iRefHandle = handle.m_handle.m_handle;
        }
        break;
    case 1:
        {
            uint32_t uitempint = iRefHandle;
            TESForm::AddCompileIndex(uitempint, apOwner->GetFile(-1));
            pObject = TESForm::GetFormByNumericID(uitempint);
            if (!pObject && apOwner)
                apOwner->MarkMissingForm();
        }
        break;
    case 3:
    case 7:
        if (iRefHandle) {
            uint32_t uitempint = iRefHandle;
            if (apOwner) {
                TESForm::AddCompileIndex(uitempint, apOwner->GetFile(-1));
                pObject = TESForm::GetFormByNumericID(uitempint);
            }
        }
        break;
    case 5:
        if (apOwner->formType == 0x52)
            static_cast<TESPackage*>(apOwner)->FUN_140718fa0();
        break;
    }
}
}   // namespace f4m_140729a00

// @f4 0x140729fe0
namespace f4m_140729fe0 {
class TESForm;
class TESObjectREFR;

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : m_handle(other.m_handle) {}

    Handle m_handle;
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    template <class T, class Handle>
    void SaveFormID(BSPointerHandle<T, Handle> handle, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};


// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t Header[0x10];   // 18
    TESForm* pForm;         // 28
};

// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
};

// src: PC_PDB_2019 (PACK_INTERRUPT_TARGET)
enum PACK_INTERRUPT_TARGET
{
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    uint8_t eTargType;      // 00
    union {
        uint32_t iRefHandle;
        TESForm* pObject;
        TESForm* pRefOrObj;
        PACKAGE_OBJECT_TYPE eObjType;
        uint32_t uiAliasID;
        PACK_INTERRUPT_TARGET eInterruptTarg;
    };                      // 08
    int32_t iValue;         // 10
};

// src: PC_PDB_2019 0x140729fe0
void PackageTarget::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->Write(eTargType);
    apSaveGameBuffer->Write(iValue);
    switch (eTargType) {
    case 0:
        {
            BSPointerHandle<TESObjectREFR> handle;
            handle.m_handle.m_handle = iRefHandle;
            apSaveGameBuffer->SaveFormID(handle, 0);
        }
        break;
    case 1:
    case 3:
    case 7:
        apSaveGameBuffer->SaveFormID(pObject, 0);
        break;
    case 4:
    case 8:
        apSaveGameBuffer->Write(uiAliasID);
        break;
    case 2:
    case 5:
        apSaveGameBuffer->SaveDataEndian(&eObjType, 4, 4, 0);
        break;
    }
}
}   // namespace f4m_140729fe0
