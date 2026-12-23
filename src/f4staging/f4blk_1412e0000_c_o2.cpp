// src/f4staging/f4blk_1412e0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include "BSTArray.h"
#include <new>

// @f4 0x1412ec210
namespace f4m_1412ec210 {
typedef __int64 (*Callback)(__int64);
extern unsigned char DAT_142d8e0e0[];
extern unsigned char DAT_142d8ebd8[];
void FUN_1400244d0(__int64, int);
void FUN_140a18c60(__int64, __int64, __int64);
void FUN_1412f74b0(__int64, __int64);
void FUN_1412f7590(__int64, __int64);
void FUN_1412f7680(__int64, __int64);
void FUN_141b41ca0(__int64);
void FUN_141b41e60(__int64);
void FUN_14270a120(__int64);
void FUN_14270a140(__int64);
void FUN_14270a8f0(__int64, __int64, int);

void FUN_1412ec210(__int64 obj, __int64 value, __int64 value2, __int64 value3, __int64 obj2)
{
    struct Locals {
        __int64 first;
        __int64 second;
        __int64 third;
        __int64 fourth;
        __int64 fifth;
        __int64 sixth;
        __int64 seventh;
        __int64 eighth;
        __int64 ninth;
        __int64 tenth;
        __int64 eleventh;
        __int64 twelfth;
        __int64 item13;
        __int64 item14;
        __int64 item15;
        __int64 item16;
        __int64 item17;
        __int64 item18;
        __int64 item19;
        __int64 item20;
        __int64 item21;
        __int64 item22;
        __int64 item23;
        __int64 item24;
        __int64 item25;
        int item26;
        int item27;
    } locals;
    __int64 value4;
    __int64 ptr;
    __int64 value5;
    __int64 value6;
    __int64 value7;
    __int64 value8;
    __int64 value9;
    __int64 value10;
    __int64 ptr2;
    __int64 value11;
    __int64 value12;
    __int64 value13;
    unsigned int value14;
    __int64 ptr3;
    __int64 value15;
    __int64 value16;
    __int64 value17;
    unsigned int value18;
    __int64 ptr4;
    __int64 value19;
    __int64 value20;
    __int64 value21;
    unsigned int value22;
    value4 = (__int64)&locals.item17;
    locals.item25 = 0;
    locals.item26 = (unsigned int)0;
    FUN_140a18c60(value4, (__int64)DAT_142d8e0e0, value);
    ptr = *(__int64*)obj2;
    value5 = value;
    value6 = ((Callback)*(__int64*)((char*)ptr + 0x190))(obj2);
    value7 = (__int64)&locals;
    value8 = value6;
    FUN_14270a120(value7);
    locals.first = (__int64)DAT_142d8ebd8;
    value9 = (__int64)&value5;
    value10 = (__int64)&locals.third;
    locals.second = value9;
    FUN_141b41ca0(value10);
    FUN_14270a8f0(value8, (__int64)&locals, 0);
    FUN_141b41e60((__int64)&locals.third);
    FUN_14270a140((__int64)&locals);
    ptr2 = obj + 40;
    FUN_1400244d0(ptr2, 0);
    value11 = (__int64)&locals.item17;
    value12 = obj + 56;
    value13 = (__int64)&locals.twelfth;
    locals.twelfth = value11;
    locals.item13 = value2;
    locals.item14 = value3;
    locals.item15 = obj2;
    FUN_1412f74b0(value12, value13);
    if (ptr2 != 0) {
        value14 = *(int*)((char*)ptr2 + 4);
        if (value14 + -1 == 0) {
            *(int*)ptr2 = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)((char*)ptr2 + 4), (long)0, (long)(int)value14);
            goto done;
        }
        _InterlockedDecrement((long*)((char*)ptr2 + 4));
    }
    done:
    ptr3 = obj + 96;
    FUN_1400244d0(ptr3, 0);
    value15 = (__int64)&locals.item17;
    value16 = obj + 112;
    value17 = (__int64)&locals.fourth;
    locals.fourth = value15;
    locals.fifth = value2;
    locals.sixth = value3;
    locals.seventh = obj2;
    FUN_1412f7680(value16, value17);
    if (ptr3 != 0) {
        value18 = *(int*)((char*)ptr3 + 4);
        if (value18 + -1 == 0) {
            *(int*)ptr3 = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)((char*)ptr3 + 4), (long)0, (long)(int)value18);
            goto done2;
        }
        _InterlockedDecrement((long*)((char*)ptr3 + 4));
    }
    done2:
    ptr4 = obj + 152;
    FUN_1400244d0(ptr4, 0);
    value19 = (__int64)&locals.item17;
    value20 = obj + 168;
    value21 = (__int64)&locals.eighth;
    locals.eighth = value19;
    locals.ninth = value2;
    locals.tenth = value3;
    locals.eleventh = obj2;
    FUN_1412f7590(value20, value21);
    if (ptr4 != 0) {
        value22 = *(int*)((char*)ptr4 + 4);
        if (value22 + -1 == 0) {
            *(int*)ptr4 = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)((char*)ptr4 + 4), (long)0, (long)(int)value22);
            goto done3;
        }
        _InterlockedDecrement((long*)((char*)ptr4 + 4));
    }
    done3:
    return;
}
}   // namespace f4m_1412ec210

// @f4 0x1412ec3e0
namespace f4m_1412ec3e0 {
struct Form1412ec3e0;

// An interface whose second slot tests whether a form belongs to it.
struct Matcher1412ec3e0;
struct Matcher1412ec3e0Vtbl {
    void* unk00;
    bool (*Matches)(Matcher1412ec3e0* self, Form1412ec3e0* form, void* context);
};
struct Matcher1412ec3e0 {
    Matcher1412ec3e0Vtbl* vtbl;
};

struct MatcherOwner1412ec3e0 {
    uint8_t unk00[0x50];
    Matcher1412ec3e0 matcher;
};

struct ListOwner1412ec3e0 {
    uint8_t unk00[0x8];
    Matcher1412ec3e0 matcher;
};

struct Entry1412ec3e0 {
    uint8_t unk00[0x14];
    uint32_t formID;
};

struct Process1412ec3e0 {
    uint8_t unk000[0xe0];
    Entry1412ec3e0* current;
    uint8_t unk0e8[0x18];
    void* lookup;
};

struct Form1412ec3e0Vtbl {
    void* unk000[0x190 / 8];
    void* (*GetData190)(Form1412ec3e0* self);
    void* unk198[(0x850 - 0x198) / 8];
    bool (*Contains850)(Form1412ec3e0* self, Form1412ec3e0* form);
};

struct Form1412ec3e0 {
    Form1412ec3e0Vtbl* vtbl;
    uint8_t unk08[0xc];
    uint32_t formID;
    uint8_t unk18[2];
    uint8_t formType;
};

Entry1412ec3e0* FUN_14008f820(void* lookup);
ListOwner1412ec3e0* FUN_1401414e0(Form1412ec3e0* form);

// Tells whether the form is the given one or, depending on the given form's type, holds or uses it.
bool FUN_1412ec3e0(Form1412ec3e0* form, Form1412ec3e0* other)
{
    bool result = other != 0;
    if (result) {
        uint32_t id = other->formID;
        result = form->formID == id;
        if (!result) {
            int type = other->formType;
            switch (type) {
            case 4: {
                MatcherOwner1412ec3e0* owner = (MatcherOwner1412ec3e0*)form->vtbl->GetData190(form);
                if (owner) {
                    result = owner->matcher.vtbl->Matches(&owner->matcher, other, 0);
                    if (result)
                        break;
                }
                ListOwner1412ec3e0* list = FUN_1401414e0(form);
                if (list)
                    result = list->matcher.vtbl->Matches(&list->matcher, other, 0);
                break;
            }
            case 0xe: {
                Form1412ec3e0* typed = form->formType == 0x41 ? form : 0;
                if (typed)
                    result = typed->vtbl->Contains850(typed, other);
                break;
            }
            default: {
                Process1412ec3e0* process = (Process1412ec3e0*)form->vtbl->GetData190(form);
                if (process) {
                    Entry1412ec3e0* found = FUN_14008f820(process->lookup);
                    if ((found && found->formID == id) || (process->current && process->current->formID == id))
                        result = true;
                    else
                        result = false;
                }
                break;
            }
            }
        }
    }
    return result;
}
}   // namespace f4m_1412ec3e0

// @f4 0x1412ec4f0
namespace f4m_1412ec4f0 {
// The form fields the check reads: the form id and the form type.  src: reasoned name
struct Form {
    char pad14[0x14];
    uint32_t formID;  // +0x14
    char pad18[2];
    uint8_t type;     // +0x1A
};

// The visitor state the list walk fills in.  src: reasoned name
struct VisitContext {
    bool* flag;     // +0x00
    Form** source;  // +0x08

    VisitContext(bool* result, Form** form) : flag(result), source(form) {}
    VisitContext(const VisitContext& other) : flag(other.flag), source(other.source) {}
};

// Compares a form against one list entry.  src: reasoned name
extern "C" bool FUN_1412ec3e0(Form* source, Form* entry);

// Walks a form list with the visitor.  src: reasoned name
extern "C" void FUN_1412f71e0(Form* list, VisitContext context);

// Reports whether the source form matches the target form, following target
// lists when there are any.  src: reasoned name
bool FUN_1412ec4f0(Form* source, Form* target)
{
    bool ok = (target == NULL);

    if (!ok && source != NULL)
    {
        if (target->type == 0x5E)
            FUN_1412f71e0(target, VisitContext(&ok, &source));
        else
            return FUN_1412ec3e0(source, target);
    }

    return ok;
}
}   // namespace f4m_1412ec4f0

// @f4 0x1412ec570
namespace f4m_1412ec570 {
// Applies the update and reports whether it took.  src: reasoned name
extern "C" unsigned char FUN_1412ec3e0(void* a1, void* a2);

// The object being updated.  src: reasoned name
struct Self
{
    unsigned char* m_pOut;  // 0x00
    void* m_p8;             // 0x08
};

// Applies the update, stores the result and reports whether it was cleared.
// src: reasoned name
int FUN_1412ec570(Self* self, void* a2, void* a3)
{
    self->m_pOut[0] = FUN_1412ec3e0(*(void**)self->m_p8, a3);
    return self->m_pOut[0] == 0;
}
}   // namespace f4m_1412ec570

// @f4 0x1412ec760
namespace f4m_1412ec760 {
class FUN_1412ec760_Thing {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void* Get();
};

class FUN_1412ec760_Object {
public:
    virtual void* Destroy(uint32_t flags);
    volatile long refCount;
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual void Unknown29();
    virtual void Unknown30();
    virtual void Unknown31();
    virtual void Unknown32();
    virtual void Unknown33();
    virtual void Unknown34();
    virtual void Unknown35();
    virtual void Unknown36();
    virtual void Unknown37();
    virtual void Unknown38();
    virtual void Unknown39();
    virtual void Unknown40();
    virtual void Unknown41();
    virtual void Unknown42();
    virtual void Unknown43();
    virtual void Unknown44();
    virtual void Unknown45();
    virtual void Unknown46();
    virtual void Unknown47();
    virtual void Unknown48();
    virtual void Unknown49();
    virtual FUN_1412ec760_Thing* GetThing();
};

struct FUN_1412ec760_Global {
    uint8_t base[0xb0];
    FUN_1412ec760_Object* object;
};

struct FUN_1412ec760_Result {
    void* value;
    void* second;
    void* third;
    void* fourth;
    uint8_t flag;
};

extern FUN_1412ec760_Global* DAT_1458d3308;

// Constructor: clears the result and fills it from the global object's thing while holding a reference to the object.
FUN_1412ec760_Result* FUN_1412ec760(FUN_1412ec760_Result* result)
{
    result->flag = 1;
    result->second = 0;
    result->third = 0;
    result->fourth = 0;
    FUN_1412ec760_Object* object = 0;
    FUN_1412ec760_Object* source = DAT_1458d3308->object;
    if (source) {
        object = source;
        _InterlockedIncrement(&object->refCount);
    }
    result->value = object->GetThing()->Get();
    if (_InterlockedDecrement(&object->refCount) == 0) {
        object->Destroy(1);
    }
    return result;
}
}   // namespace f4m_1412ec760

// @f4 0x1412ec830
namespace f4m_1412ec830 {
struct Filter_1412ec830
{
    void* source;
    uint32_t primaryId;
    uint32_t secondaryId;
    uint32_t firstMode;
    uint32_t secondMode;
    uint32_t thirdMode;
    uint32_t fourthMode;
    uint8_t invertResult;
};

struct FormObject_1412ec830
{
    uint8_t unk00[0x1a];
    uint8_t formType;
};

struct FilterLambda_1412ec830
{
    bool* matched;
    void** target;
};

bool FUN_1412ec5b0(void* context, void* source, void* extra);
FormObject_1412ec830* FUN_140152c90(uint32_t formId);
bool FUN_1412ec3e0(void* target, void* form);
void FUN_1412f71e0(void* form, const FilterLambda_1412ec830& lambda);

static __forceinline bool ModeMatches_1412ec830(uint32_t mode, bool flag)
{
    if (mode == 0)
        return true;
    if (flag)
    {
        if (mode == 1)
            return true;
        return false;
    }
    if (mode == 2)
        return true;
    return false;
}

static __forceinline bool TargetMatches_1412ec830(uint32_t formId, void* target)
{
    FormObject_1412ec830* form = FUN_140152c90(formId);
    void* targetSlot = target;
    bool matched = (form == 0);
    if (matched)
        return true;
    if (target == 0)
        return false;
    if (form->formType == 0x5e)
    {
        FilterLambda_1412ec830 lambda;
        lambda.matched = &matched;
        lambda.target = &targetSlot;
        FUN_1412f71e0(form, lambda);
        return matched;
    }
    return FUN_1412ec3e0(target, form);
}

bool FUN_1412ec830(Filter_1412ec830* filter, void* context, void* firstTarget, void* secondTarget,
                   bool firstFlag, bool secondFlag, bool thirdFlag, bool fourthFlag, void* extra)
{
    bool matched = ModeMatches_1412ec830(filter->firstMode, firstFlag)
        && ModeMatches_1412ec830(filter->secondMode, secondFlag)
        && ModeMatches_1412ec830(filter->thirdMode, thirdFlag)
        && ModeMatches_1412ec830(filter->fourthMode, fourthFlag)
        && FUN_1412ec5b0(context, filter->source, extra)
        && TargetMatches_1412ec830(filter->primaryId, firstTarget)
        && TargetMatches_1412ec830(filter->secondaryId, secondTarget);
    return filter->invertResult ? matched : !matched;
}
}   // namespace f4m_1412ec830

// @f4 0x1412ec9e0
namespace f4m_1412ec9e0 {
struct StreamBuffer {
    char* begin;
    char* end;
    char* cursor;
};

struct BinaryOutput;
extern int FUN_140466520(BinaryOutput*, unsigned);

struct OutputMethods {
    void (*operations[5])();
    int (*write)(BinaryOutput*, unsigned, const void*);
};

struct BinaryOutput {
    OutputMethods* methods;
    void* source;
    StreamBuffer* buffer;
    bool buffered;

    template <class T>
    int put(T& value) {
        int error;
        if (buffered && buffer) {
            error = FUN_140466520(this, sizeof(T));
            if (!error) {
                StreamBuffer* active = buffer;
                *reinterpret_cast<T*>(active->cursor) = value;
                active->cursor += sizeof(T);
            }
        } else {
            error = methods->write(this, sizeof(T), &value);
        }
        return error;
    }
};

struct SaveContext {
    void (*reserved[2])();
    bool (*writeReference)(void*, BinaryOutput*, const void*);
};
struct SavedAction {
    void *reference;
    unsigned firstID, secondID;
    unsigned mode, direction, kind, state;
    bool enabled;
};
extern bool FUN_141359470(BinaryOutput*, unsigned);
bool FUN_1412ec9e0(const SavedAction* action, SaveContext** context, BinaryOutput* stream) {
    if (!(*context)->writeReference(context, stream, action->reference) ||
        !FUN_141359470(stream, action->firstID) || !FUN_141359470(stream, action->secondID))
        return false;
    unsigned char value = static_cast<unsigned char>(action->mode);
    if (stream->put(value)) return false;
    value = static_cast<unsigned char>(action->direction);
    if (stream->put(value)) return false;
    value = static_cast<unsigned char>(action->kind);
    if (stream->put(value)) return false;
    value = static_cast<unsigned char>(action->state);
    if (stream->put(value)) return false;
    value = action->enabled != 0;
    if (stream->put(value)) return false;
    return true;
}
}   // namespace f4m_1412ec9e0

// @f4 0x1412ecc20
namespace f4m_1412ecc20 {

namespace BSStorageDefs
{
enum ErrorCode : int;
}

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual BSStorageDefs::ErrorCode Read(uint64_t aSize, uint8_t* const apBuffer) const;
};

namespace BSScript
{
struct IHandleReaderWriter
{
    virtual ~IHandleReaderWriter();
    virtual void UnknownVirtual08();
    virtual bool WriteHandle(BSStorage& aStorage, uint64_t aHandle) const;
    virtual bool ReadHandle(const BSStorage& aStorage, uint64_t& aHandle) const;
};
}

namespace GameScript
{
bool ReadFormIDFromSave(const BSStorage& aStorage, uint32_t& aFormID);

namespace
{
class HitFilter
{
public:
    bool Load(const BSScript::IHandleReaderWriter& aHandleReaderWriter, const BSStorage& aStorage);

private:
    uint64_t targetHandle;
    uint32_t firstFormID;
    uint32_t secondFormID;
    uint32_t firstFilter;
    uint32_t secondFilter;
    uint32_t thirdFilter;
    uint32_t fourthFilter;
    bool flag;
};
}
}


// src: PC_PDB_2019 0x1412ecc20
bool GameScript::HitFilter::Load(const BSScript::IHandleReaderWriter& aHandleReaderWriter, const BSStorage& aStorage)
{
    bool bSuccess = aHandleReaderWriter.ReadHandle(aStorage, targetHandle)
        && ReadFormIDFromSave(aStorage, firstFormID)
        && ReadFormIDFromSave(aStorage, secondFormID);
    uint8_t ucRaw;
    uint8_t ucOK = bSuccess;
    {
        uint32_t uiValue = 0;
        if (ucOK)
        {
            uint8_t ucValue = 0;
            const BSStorageDefs::ErrorCode eReadError = aStorage.Read(1, &ucRaw);
            if (eReadError == 0)
                ucValue = ucRaw;
            const int iValid = eReadError == 0 && ucValue < 3;
            if ((iValid & 0xFF) != 0)
                uiValue = ucValue;
            ucOK = static_cast<uint8_t>(iValid);
        }
        firstFilter = uiValue;
    }

    {
        uint32_t uiValue = 0;
        if (ucOK)
        {
            uint8_t ucValue = 0;
            const BSStorageDefs::ErrorCode eReadError = aStorage.Read(1, &ucRaw);
            if (eReadError == 0)
                ucValue = ucRaw;
            const int iValid = eReadError == 0 && ucValue < 3;
            if ((iValid & 0xFF) != 0)
                uiValue = ucValue;
            ucOK = static_cast<uint8_t>(iValid);
        }
        secondFilter = uiValue;
    }

    {
        uint32_t uiValue = 0;
        if (ucOK)
        {
            uint8_t ucValue = 0;
            const BSStorageDefs::ErrorCode eReadError = aStorage.Read(1, &ucRaw);
            if (eReadError == 0)
                ucValue = ucRaw;
            const int iValid = eReadError == 0 && ucValue < 3;
            if ((iValid & 0xFF) != 0)
                uiValue = ucValue;
            ucOK = static_cast<uint8_t>(iValid);
        }
        thirdFilter = uiValue;
    }

    {
        uint32_t uiValue = 0;
        if (ucOK)
        {
            uint8_t ucValue = 0;
            const BSStorageDefs::ErrorCode eReadError = aStorage.Read(1, &ucRaw);
            if (eReadError == 0)
                ucValue = ucRaw;
            const int iValid = eReadError == 0 && ucValue < 3;
            if ((iValid & 0xFF) != 0)
                uiValue = ucValue;
            ucOK = static_cast<uint8_t>(iValid);
        }
        fourthFilter = uiValue;
    }

    uint8_t ucFlag = 0;
    const bool bLoaded = ucOK && aStorage.Read(1, &ucRaw) == 0;
    if (bLoaded)
        ucFlag = ucRaw;
    flag = ucFlag != 0;
    return bLoaded;
}
}   // namespace f4m_1412ecc20

// @f4 0x1412ecde0
namespace f4m_1412ecde0 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual int Unk_04(int, __int64);
};

int FUN_1412ecde0(__int64 obj)
{
    __int64 ptr;
    unsigned int value;
    __int64 value2;
    unsigned int value3;
    unsigned char flag;
    unsigned char flag2;
    if (*(unsigned char*)*(__int64*)obj != 0) {
        ptr = *(__int64*)((char*)obj + 8);
        value = 1;
        *(__int64*)ptr;
        value2 = (__int64)&flag2;
        value3 = value;
        flag = 0;
        if ((unsigned int)((VObject*)ptr)->Unk_04((int)value3, value2) == 0) {
            flag = (unsigned int)flag2;
            if (flag < 3) goto done;
        }
        value = 0;
        done:
        *(unsigned char*)*(__int64*)obj = (unsigned char)value;
        if (*(unsigned char*)*(__int64*)obj != 0) {
            return (unsigned char)(unsigned int)flag;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_1412ecde0

// @f4 0x1412ece70
namespace f4m_1412ece70 {
class TESForm
{
public:
    uint8_t formData[0x14];
    uint32_t formID;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t i) { return static_cast<T*>(Allocator::data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(Allocator::data)[i]; }

    uint32_t Find(const T& val) const
    {
        uint32_t found = 0xFFFFFFFFu;
        for (uint32_t i = 0; i < size && found == 0xFFFFFFFFu; ++i) {
            if ((*this)[i] == val)
                found = i;
        }
        return found;
    }

    uint32_t Add(const T& val)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t idx = AddUninitialized(functor, Allocator::capacity, sizeof(T));
        if (idx != 0xFFFFFFFFu)
            new (&(*this)[idx]) T(val);
        return idx;
    }
};

namespace GameScript
{
    namespace CombatEventHandler
    {
        enum BoolFilter
        {
            kFalse,
            kTrue,
            kAny
        };
    }

    // One registered hit filter: the cause handle, the source and projectile form IDs and the hit-kind filters.
    struct HitFilter
    {
        HitFilter(uint64_t ahCause, const TESForm* apSource, const TESForm* apProjectile,
                  CombatEventHandler::BoolFilter aePowerHit, CombatEventHandler::BoolFilter aeSneakHit,
                  CombatEventHandler::BoolFilter aeBashHit, CombatEventHandler::BoolFilter aeBlockHit,
                  bool abMatch)
        {
            hCause = ahCause;
            const uint32_t sourceID = apSource ? apSource->formID : 0;
            uiSourceID = sourceID;
            const uint32_t projectileID = apProjectile ? apProjectile->formID : 0;
            uiProjectileID = projectileID;
            ePowerHit = aePowerHit;
            eSneakHit = aeSneakHit;
            eBashHit = aeBashHit;
            eBlockHit = aeBlockHit;
            bMatch = abMatch;
        }

        bool operator==(const HitFilter& other) const
        {
            return hCause == other.hCause && uiSourceID == other.uiSourceID &&
                   uiProjectileID == other.uiProjectileID && ePowerHit == other.ePowerHit &&
                   eSneakHit == other.eSneakHit && eBashHit == other.eBashHit && eBlockHit == other.eBlockHit &&
                   bMatch == other.bMatch;
        }

        uint64_t hCause;
        uint32_t uiSourceID;
        uint32_t uiProjectileID;
        CombatEventHandler::BoolFilter ePowerHit;
        CombatEventHandler::BoolFilter eSneakHit;
        CombatEventHandler::BoolFilter eBashHit;
        CombatEventHandler::BoolFilter eBlockHit;
        bool bMatch;
    };

    class HitFilterSet
    {
    public:
        void AddFilter(uint64_t ahCauseFilter, const TESForm* apSourceFilter, const TESForm* apProjectileFilter,
                       CombatEventHandler::BoolFilter aePowerHitFilter, CombatEventHandler::BoolFilter aeSneakHitFilter,
                       CombatEventHandler::BoolFilter aeBashHitFilter, CombatEventHandler::BoolFilter aeBlockHitFilter,
                       bool abMatchFilter);

        void* vtable;
        BSTArray<HitFilter> filters;
    };

    // src: PC_PDB_2019 0x1412ece70
    // Registers a hit filter unless an identical one is already registered.
    void HitFilterSet::AddFilter(uint64_t ahCauseFilter, const TESForm* apSourceFilter,
                                 const TESForm* apProjectileFilter, CombatEventHandler::BoolFilter aePowerHitFilter,
                                 CombatEventHandler::BoolFilter aeSneakHitFilter,
                                 CombatEventHandler::BoolFilter aeBashHitFilter,
                                 CombatEventHandler::BoolFilter aeBlockHitFilter, bool abMatchFilter)
    {
        HitFilter newFilter(ahCauseFilter, apSourceFilter, apProjectileFilter, aePowerHitFilter, aeSneakHitFilter,
                            aeBashHitFilter, aeBlockHitFilter, abMatchFilter);
        if (filters.Find(newFilter) == 0xFFFFFFFFu)
            filters.Add(newFilter);
    }
}
}   // namespace f4m_1412ece70

// @f4 0x1412ecff0
namespace f4m_1412ecff0 {
// Builds an event from its arguments (the two forms become their form IDs, 0 when absent) and hands a pointer to
// it to the dispatcher at +8 (FUN_1412f46a0, flag true). Real names unknown.

struct Form1412ecff0
{
    char unk00[0x14];
    uint32_t formID;   // 14
};

// A form remembered by its form ID (0 for none).
struct FormID1412ecff0
{
    FormID1412ecff0() {}
    FormID1412ecff0(const Form1412ecff0* form) : id(form ? form->formID : 0) {}

    uint32_t id;
};

struct Event1412ecff0
{
    void* source;              // 00
    FormID1412ecff0 firstID;   // 08
    FormID1412ecff0 secondID;  // 0c
    int32_t value1;     // 10
    int32_t value2;     // 14
    int32_t value3;     // 18
    int32_t value4;     // 1c
    bool flag;          // 20
};

struct Dispatcher1412ecff0
{
    void FUN_1412f46a0(const Event1412ecff0** event, bool immediate);
};

struct Sender1412ecff0
{
    void Send(void* source, Form1412ecff0* first, Form1412ecff0* second, int32_t value1, int32_t value2,
              int32_t value3, int32_t value4, bool flag);

    void* vtable;                    // 00
    Dispatcher1412ecff0 dispatcher;  // 08
};

void Sender1412ecff0::Send(void* source, Form1412ecff0* first, Form1412ecff0* second, int32_t value1,
                           int32_t value2, int32_t value3, int32_t value4, bool flag)
{
    Event1412ecff0 event;
    event.source = source;
    event.firstID = first;
    event.secondID = second;
    event.value1 = value1;
    event.value2 = value2;
    event.value3 = value3;
    event.value4 = value4;
    event.flag = flag;
    const Event1412ecff0* eventPtr = &event;
    dispatcher.FUN_1412f46a0(&eventPtr, true);
}
}   // namespace f4m_1412ecff0
