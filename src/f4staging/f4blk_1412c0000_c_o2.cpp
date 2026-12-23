// src/f4staging/f4blk_1412c0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <stdint.h>
#include <stddef.h>

// @f4 0x1412cc130
namespace f4m_1412cc130 {
extern "C" void FUN_141b114b0(void* self);
extern "C" void* FUN_140152c90(uint32_t id);
extern "C" void FUN_1412ce440(void* self, void* arg);

struct Cls_1412cc130 {
    uint8_t unk00[8];
    void* unk08;
    uint8_t unk10[8];
    uint32_t unk18;
};

extern "C" void FUN_1412cc130(uint32_t id, Cls_1412cc130* self)
{
    if (self->unk08 != nullptr) {
        FUN_141b114b0(self);
        self->unk18 = 0;
    }
    void* obj = FUN_140152c90(id);
    if (obj != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(obj);
        void* r = reinterpret_cast<void*(*)(void*)>(vtbl[0x198 / 8])(obj);
        if (r != nullptr) {
            FUN_1412ce440(obj, self);
        }
    }
}
}   // namespace f4m_1412cc130

// @f4 0x1412cc1a0
namespace f4m_1412cc1a0 {
void FUN_1412c8e20(void* ptr);

int32_t FUN_1412cc1a0(void* unused, const void** value)
{
    if (*value != nullptr)
        FUN_1412c8e20(const_cast<void*>(*value));
    return 1;
}
}   // namespace f4m_1412cc1a0

// @f4 0x1412cc1d0
namespace f4m_1412cc1d0 {
void FUN_1412c8f90(void* ptr);

int32_t FUN_1412cc1d0(void* unused, const void** value)
{
    if (*value != nullptr)
        FUN_1412c8f90(const_cast<void*>(*value));
    return 1;
}
}   // namespace f4m_1412cc1d0

// @f4 0x1412cc220
namespace f4m_1412cc220 {
// src: PC_PDB_2019 0x1412cc220
// <lambda>::operator()(BSFixedString& arMessage) from Game/Script/EventHandlers/BGSGameScriptAnimCallbackMgr.cpp:
// builds the "is registered for animation event" debug line for one script registration.

extern const char DAT_142c4bb83[];   // ""
extern const char DAT_142d8e0a0[];   // "%s%s is registered for animation event %s coming from %s (%08X)"

class BSFixedString
{
public:
    BSFixedString& operator=(const char* apString);
    const char* QString() const;

    const char* pData;
};

namespace BSScript
{
class Object
{
public:
    void CastToString(char* apBuffer, unsigned int auiBufferSize, bool abQuoteStrings) const;
};
}

// src: PC_PDB_2019 (TESForm vtable slot 58 is GetFormEditorID). Only the slot this function calls is named;
// the earlier slots keep the layout.
class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual const char* GetFormEditorID() const;
};

// src: PC_PDB_2019 (FixedLengthMemoryManagementPol, the in-place buffer allocation policy)
class FixedLengthMemoryManagementPol
{
};

// src: PC_PDB_2019 (BSStringT<char,1024,FixedLengthMemoryManagementPol>): fixed buffer, then the string fields
template <class T, int N, class Pol>
class BSStringT : public Pol
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}

    int SPrintF(const T* apFormat, ...);
    const T* c_str() const { return pString ? pString : DAT_142c4bb83; }

    T Buffer[N];        // 000
    T* pString;         // 400
    uint16_t sLen;      // 408
    uint16_t sMaxLen;   // 40a
};

// The script object registered for an animation event of a form.
struct AnimEventRegistration
{
    void* pOwner;                       // 00
    BSScript::Object* pObject;          // 08
    unsigned int uiFormID;              // 10
    BSFixedString strEventName;         // 18
};

// The lambda's captures: the line prefix by value, the registration by reference.
struct AnimEventRegistrationPrinter
{
    const char* pPrefix;                        // 00
    const AnimEventRegistration* pRegistration; // 08

    void operator()(BSFixedString& arMessage) const;
};

// src: PC_PDB_2019 0x1412cc220
void AnimEventRegistrationPrinter::operator()(BSFixedString& arMessage) const
{
    char buffer[1024];
    pRegistration->pObject->CastToString(buffer, 1024, false);
    TESForm* pForm = TESForm::GetFormByNumericID(pRegistration->uiFormID);
    BSStringT<char, 1024, FixedLengthMemoryManagementPol> message;
    const char* pobjName = pForm ? pForm->GetFormEditorID() : "<null form>";
    const char* pEventName = pRegistration->strEventName.QString();
    message.SPrintF(DAT_142d8e0a0, pPrefix, buffer, pEventName,
                    pobjName, pRegistration->uiFormID);
    arMessage = message.c_str();
}
}   // namespace f4m_1412cc220

// @f4 0x1412cc340
namespace f4m_1412cc340 {
void FUN_1412c92d0(char*, char*, char*, char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_1412cc340(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg2);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>((arg0 + 0x18));
        char* value3 = *reinterpret_cast<char**>((arg0 + 0x10));
        char* value4 = *reinterpret_cast<char**>((arg0 + 0x8));
        char* value5 = *reinterpret_cast<char**>(arg0);
        FUN_1412c92d0(value1, value5, value4, value3, value2);
    }
    return 1;
}
}   // namespace f4m_1412cc340

// @f4 0x1412cc390
namespace f4m_1412cc390 {
void FUN_1404338f0(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_1412cc390(char* arg0, char* arg1)
{
    if (arg1 != 0) {
        char* value1 = *reinterpret_cast<char**>(arg0);
        FUN_1404338f0(arg1, value1);
    }
    return 1;
}
}   // namespace f4m_1412cc390

// @f4 0x1412cc3d0
namespace f4m_1412cc3d0 {
void FUN_140433d30(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_1412cc3d0(char* arg0, char* arg1)
{
    if (arg1 != 0) {
        char* value1 = *reinterpret_cast<char**>(arg0);
        FUN_140433d30(arg1, value1);
    }
    return 1;
}
}   // namespace f4m_1412cc3d0

// @f4 0x1412cc420
namespace f4m_1412cc420 {
// Applies the operation to the argument.  src: reasoned name
extern "C" void FUN_1404338f0(void* a1, void* a2);

// The operation's arguments.  src: reasoned name
struct Args
{
    unsigned char* m_p0;  // 0x00
    void* m_p8;           // 0x08
};

// Runs the operation when an argument is present.
// src: reasoned name
int FUN_1412cc420(Args* a1, void* a2)
{
    if (a2 != NULL)
    {
        *a1->m_p0 = 1;
        FUN_1404338f0(a2, a1->m_p8);
    }
    return 1;
}
}   // namespace f4m_1412cc420

// @f4 0x1412cc480
namespace f4m_1412cc480 {
void FUN_1412cdf10(char*, void*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_1412cc480(char* arg0, char* arg1, char* arg2)
{
    struct Local20 {
        char* f0;
        char* f8;
        char* f10;
        char* f18;
    };
    Local20 out1;
    char* value1 = *reinterpret_cast<char**>(arg2);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        out1.f0 = value2;
        char* value3 = *reinterpret_cast<char**>((arg0 + 0x8));
        out1.f8 = value3;
        char* value4 = *reinterpret_cast<char**>((arg0 + 0x10));
        out1.f10 = value4;
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x18));
        out1.f18 = value5;
        FUN_1412cdf10((value1 + 0x30), &out1);
    }
    return 1;
}
}   // namespace f4m_1412cc480

// @f4 0x1412cc4e0
namespace f4m_1412cc4e0 {
char* FUN_1412d3950(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_1412cc4e0(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* result2 = FUN_1412d3950(value1);
    if (result2 != 0) {
        char* value3 = *reinterpret_cast<char**>(arg2);
        *reinterpret_cast<char**>(result2) = value3;
        char* value4 = *reinterpret_cast<char**>(arg2);
        if (value4 != 0) {
            long value5 = _InterlockedIncrement(reinterpret_cast<long*>((value4 + 0x8)));
        }
    }
    return 1;
}
}   // namespace f4m_1412cc4e0

// @f4 0x1412cc530
namespace f4m_1412cc530 {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* a_string);
};

// Fixed 1 KB text buffer filled by a printf-style formatter.
struct FormatBuffer
{
    char        text[0x400];
    const char* result;
    int         length;

    FormatBuffer() : result(0), length(0) {}
};

void FUN_140550b00(FormatBuffer* a_buffer, const char* a_format, ...);

// Builds the "Animation Events:" header line, prefixed by the owner's indent string.
void FUN_1412cc530(const char** a_prefix, BSFixedString* a_out)
{
    FormatBuffer buffer;
    FUN_140550b00(&buffer, "%sAnimation Events:", *a_prefix);
    *a_out = buffer.result ? buffer.result : "";
}
}   // namespace f4m_1412cc530

// @f4 0x1412cc5c0
namespace f4m_1412cc5c0 {
void FUN_1412cdb50(char*, void*, char*, char*);
extern char DAT_142c4bb83[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_1412cc5c0(char* arg0, char* arg1, char* arg2)
{
    struct Local20 {
        char* f0;
        char* f8;
        char* f10;
        char* f18;
    };
    Local20 out1;
    char* value1 = *reinterpret_cast<char**>(arg2);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        char* value3 = *reinterpret_cast<char**>((value2 + 0x40));
        char* value4 = value3 != 0 ? value3 : DAT_142c4bb83;
        out1.f0 = value4;
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x8));
        out1.f8 = value5;
        char* value6 = *reinterpret_cast<char**>((arg0 + 0x10));
        out1.f10 = value6;
        char* value7 = *reinterpret_cast<char**>((arg0 + 0x18));
        out1.f18 = value7;
        FUN_1412cdb50((value1 + 0x18), &out1, arg2, value1);
    }
    return 1;
}
}   // namespace f4m_1412cc5c0

// @f4 0x1412cc660
namespace f4m_1412cc660 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412cc660(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412cc660

// @f4 0x1412cc6e0
namespace f4m_1412cc6e0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412cc6e0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412cc6e0

// @f4 0x1412cc9a0
namespace f4m_1412cc9a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1412cc9a0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1412cc9a0

// @f4 0x1412cc9f0
namespace f4m_1412cc9f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1412cc9f0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1412cc9f0

// @f4 0x1412cca70
namespace f4m_1412cca70 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1412cca70(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1412cca70

// @f4 0x1412cca90
namespace f4m_1412cca90 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_1412cca90(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_1412cca90

// @f4 0x1412ccac0
namespace f4m_1412ccac0 {
struct Shared
{
    virtual void* destroy(uint32_t flags);
    uint32_t refCount;
    uint32_t field_0c;
    uint8_t field_10;
};

struct Node
{
    void* field_00;
    Shared* shared;
};

struct Wrapper
{
    Node* node;
};

struct Allocator
{
    virtual void slot_00();
    virtual bool slot_08(uint32_t value, void* item);
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void* slot_30();
    virtual void* slot_38(uint32_t size, void* owner);
};

struct Registry;
extern void FUN_1426e3bc0(Registry* registry, void* owner, void* item);

struct Query
{
    virtual void slot_00();
    virtual void slot_08();
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void slot_30();
    virtual void slot_38();
    virtual void slot_40();
    virtual void slot_48();
    virtual void slot_50();
    virtual void slot_58();
    virtual bool slot_60(void* key, uint32_t* result);
    virtual void slot_68();
    virtual void slot_70();
    virtual void slot_78();
    virtual void slot_80();
    virtual void slot_88();
    virtual void slot_90();
    virtual void slot_98();
    virtual void slot_a0();
    virtual void slot_a8();
    virtual void slot_b0();
    virtual void slot_b8();
    virtual void slot_c0();
    virtual void slot_c8();
    virtual void slot_d0();
    virtual void slot_d8();
    virtual void slot_e0();
    virtual void slot_e8();
    virtual void slot_f0();
    virtual void slot_f8();
    virtual void slot_100();
    virtual void slot_108();
    virtual void slot_110();
    virtual void slot_118();
    virtual void slot_120();
    virtual void slot_128();
    virtual void slot_130();
    virtual void slot_138();
    virtual void slot_140();
    virtual void slot_148();
    virtual void slot_150();
    virtual void slot_158();
    virtual void slot_160();
    virtual void slot_168();
    virtual void slot_170();
    virtual void slot_178();
    virtual void slot_180();
    virtual void slot_188();
    virtual void slot_190();
    virtual void slot_198();
    virtual void slot_1a0();
    virtual Registry* slot_1a8();
};

// Looks up a value through a shared object and, if it is accepted, forwards it to a registry.
void FUN_1412ccac0(Wrapper* wrapper, void* owner, Allocator* allocator, Query* query)
{
    Shared* shared = 0;
    uint32_t value = 0;
    if (wrapper->node->shared) {
        shared = wrapper->node->shared;
        _InterlockedIncrement(reinterpret_cast<long*>(&shared->refCount));
    }
    if (query->slot_60(&shared->field_10, &value)) {
        void* item = allocator->slot_38(0x40, owner);
        if (allocator->slot_08(value, item) || item == allocator->slot_30()) {
            FUN_1426e3bc0(query->slot_1a8(), wrapper, item);
        }
    }
    if (shared) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&shared->refCount)) == 0) {
            shared->destroy(1);
        }
    }
}
}   // namespace f4m_1412ccac0

// @f4 0x1412ccb90
namespace f4m_1412ccb90 {
void FUN_141b41d70(char*, char*);
extern char DAT_142d8e138[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_1412ccb90(char* p0, char* p1)
{
    *reinterpret_cast<char**>(p0) = DAT_142d8e138;
    char* v1 = *reinterpret_cast<char**>(p1);
    *reinterpret_cast<char**>(((p0 + 0x10) - 0x8)) = v1;
    FUN_141b41d70((p0 + 0x10), (p1 + 0x8));
    char* v3 = *reinterpret_cast<char**>((p1 + 0x10));
    *reinterpret_cast<char**>((p0 + 0x18)) = v3;
    return p0;
}
}   // namespace f4m_1412ccb90

// @f4 0x1412ccbe0
namespace f4m_1412ccbe0 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

void FUN_141b41d70(uint64_t* destination, uint64_t* source);

Object* FUN_1412ccbe0(Object* object, Object* source)
{
    object->unknown000 = source->unknown000;
    FUN_141b41d70(&object->unknown008, &source->unknown008);
    object->unknown010 = source->unknown010;
    return object;
}
}   // namespace f4m_1412ccbe0

// @f4 0x1412ccc20
namespace f4m_1412ccc20 {
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};

struct FUN_1412ccc20
{
	void* pA;
	BSFixedString kName;
	void* pC;
	FUN_1412ccc20(const FUN_1412ccc20& aOther);
};

FUN_1412ccc20::FUN_1412ccc20(const FUN_1412ccc20& aOther) :
	pA(aOther.pA),
	kName(aOther.kName),
	pC(aOther.pC)
{
}
}   // namespace f4m_1412ccc20

// @f4 0x1412ccc60
namespace f4m_1412ccc60 {
void FUN_141b41d70(char*, char*);
extern char DAT_142d8e138[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_1412ccc60(char* p0, char* p1)
{
    *reinterpret_cast<char**>(p0) = DAT_142d8e138;
    char* v1 = *reinterpret_cast<char**>(p1);
    *reinterpret_cast<char**>(((p0 + 0x10) - 0x8)) = v1;
    FUN_141b41d70((p0 + 0x10), (p1 + 0x8));
    char* v3 = *reinterpret_cast<char**>((p1 + 0x10));
    *reinterpret_cast<char**>((p0 + 0x18)) = v3;
    return p0;
}
}   // namespace f4m_1412ccc60

// @f4 0x1412cccb0
namespace f4m_1412cccb0 {
void FUN_141b41d70(char*, char*);
extern char DAT_142d8e138[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_1412cccb0(char* p0, char* p1)
{
    *reinterpret_cast<char**>(p0) = DAT_142d8e138;
    char* v1 = *reinterpret_cast<char**>(p1);
    *reinterpret_cast<char**>(((p0 + 0x10) - 0x8)) = v1;
    FUN_141b41d70((p0 + 0x10), (p1 + 0x8));
    char* v3 = *reinterpret_cast<char**>((p1 + 0x10));
    *reinterpret_cast<char**>((p0 + 0x18)) = v3;
    return p0;
}
}   // namespace f4m_1412cccb0

// @f4 0x1412ccd00
namespace f4m_1412ccd00 {
void FUN_1412cd6f0(void* apThis);

void* FUN_1412ccd00(void* apThis)
{
	FUN_1412cd6f0(apThis);
	return apThis;
}
}   // namespace f4m_1412ccd00

// @f4 0x1412ccd20
namespace f4m_1412ccd20 {
// Copy constructor of a 24-byte record: a pointer, a fixed string and a second pointer.
// src: reasoned name unknown; kept as the placeholder.

struct FixedString1412ccd20 {
    const char* data;
};

struct Record1412ccd20 {
    void* unk00;
    FixedString1412ccd20 name;
    void* unk10;
};

void FUN_141b41d70(FixedString1412ccd20* string, const FixedString1412ccd20* other);   // fixed-string copy

Record1412ccd20* FUN_1412ccd20(Record1412ccd20* record, const Record1412ccd20* other)
{
    record->unk00 = other->unk00;
    FUN_141b41d70(&record->name, &other->name);
    record->unk10 = other->unk10;
    return record;
}
}   // namespace f4m_1412ccd20

// @f4 0x1412ccd60
namespace f4m_1412ccd60 {
void FUN_1412cf0f0(char*, char*, uint64_t*);
void FUN_141b41e60(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_1412ccd60(char* arg0, char* arg1, char* arg2, char* arg3)
{
    uint64_t out1;
    FUN_1412cf0f0(arg0, arg3, &out1);
    FUN_141b41e60((arg3 + 0x8));
    return arg0;
}
}   // namespace f4m_1412ccd60

// @f4 0x1412ccdc0
namespace f4m_1412ccdc0 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_1412ccdc0: hash a 64-bit value with the supplied seed.
uint32_t FUN_1412ccdc0(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1412ccdc0

// @f4 0x1412ccde0
namespace f4m_1412ccde0 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

uint32_t FUN_1412ccde0(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_1412ccde0

// @f4 0x1412cce20
namespace f4m_1412cce20 {
struct RefObj_1412cce20 {
    virtual ~RefObj_1412cce20();
    volatile long refCount;
};

struct SmartPtr_1412cce20 {
    RefObj_1412cce20* ptr;
    __forceinline ~SmartPtr_1412cce20() {
        RefObj_1412cce20* p = ptr;
        if (p && (_InterlockedExchangeAdd(&p->refCount, -1) - 1) == 0) {
            delete p;
        }
    }
};

struct ScatterEntry_1412cce20 {
    uint32_t key;
    SmartPtr_1412cce20 value;
    ScatterEntry_1412cce20* next;
    __forceinline ~ScatterEntry_1412cce20() { next = 0; }
};

struct AlwaysMatch_1412cce20 {};

struct ScatterTable_1412cce20 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1412cce20* sentinel;
    bool ConditionalRemoveAt(ScatterEntry_1412cce20* entries, uint32_t hash, const uint32_t* key, AlwaysMatch_1412cce20* pred);
};

// src: PC_PDB_2019 0x1412cce20
bool ScatterTable_1412cce20::ConditionalRemoveAt(ScatterEntry_1412cce20* entries, uint32_t hash, const uint32_t* key, AlwaysMatch_1412cce20* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_1412cce20* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_1412cce20* prev = 0;
            do {
                if (cur->key == *key) {
                    ScatterEntry_1412cce20* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) prev->next = sentinel;
                        cur->~ScatterEntry_1412cce20();
                    } else {
                        cur->~ScatterEntry_1412cce20();
                        memcpy_s(cur, sizeof(ScatterEntry_1412cce20), next, sizeof(ScatterEntry_1412cce20));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1412cce20

// @f4 0x1412ccf40
namespace f4m_1412ccf40 {
extern "C" {
void* __fastcall FUN_1412d0f40(void*, uint32_t);
}

struct RmEntry {
    uint64_t key;
    uint8_t val[8];
    RmEntry* next;
    __forceinline void DestroyEntry() {
        FUN_1412d0f40(this, 0);
    }
};

struct RmScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    RmEntry* sentinel;

    // src: PC_PDB_2019 0x1412ccf40
    bool ConditionalRemoveAt(RmEntry* entries, uint32_t hash, const uint64_t& key, void* matchFn);
};

bool RmScatterTable::ConditionalRemoveAt(RmEntry* entries, uint32_t hash, const uint64_t& key, void* matchFn) {
    (void)matchFn;
    bool removed = false;
    if (entries) {
        RmEntry* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            uint64_t k = key;
            RmEntry* prev = 0;
            do {
                if (cur->key == k) {
                    removed = true;
                    RmEntry* next = cur->next;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->DestroyEntry();
                    } else {
                        cur->DestroyEntry();
                        memcpy_s(cur, sizeof(RmEntry), next, sizeof(RmEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1412ccf40
