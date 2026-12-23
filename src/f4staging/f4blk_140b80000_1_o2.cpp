// src/f4staging/f4blk_140b80000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <windows.h>

// @f4 0x140b810b0
namespace f4m_140b810b0 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* FUN_1420f1890(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void FUN_140b810b0(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? FUN_1420f1890(memory, first, second) : 0));
}
}   // namespace f4m_140b810b0

// @f4 0x140b81180
namespace f4m_140b81180 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* FUN_1420419c0(UIPool* pool);
Menu* FUN_140b819c0(Argument* argument);
void FUN_142043cf0(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the PauseMenu creator with the UI, creating the UI on first use.  src: STRING "PauseMenu"
Registration* FUN_140b81180(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    FUN_142043cf0(DAT_1458d0898, "PauseMenu", FUN_140b819c0, argument);
    return registration;
}
}   // namespace f4m_140b81180

// @f4 0x140b81210
namespace f4m_140b81210 {
void FUN_141b41ca0(char*);
void FUN_1420502b0(char*);
extern char DAT_142d213b8[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_140b81210(char* arg0)
{
    FUN_1420502b0(arg0);
    *reinterpret_cast<char**>((arg0 + 0x18)) = 0;
    *reinterpret_cast<char**>(arg0) = DAT_142d213b8;
    FUN_141b41ca0((arg0 + 0x20));
    *reinterpret_cast<uint32_t*>((arg0 + 0x28)) = 0x0;
    return arg0;
}
}   // namespace f4m_140b81210

// @f4 0x140b81310
namespace f4m_140b81310 {
struct Object;
struct Type1_18;

class BSFixedString
{
public:
	~BSFixedString();

	void* data;
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Type1_18* p18;
	BSFixedString k20;
};

struct Type1_18
{
	unsigned __int64 u0;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142d213b8[];
extern void* DAT_142c9c110[];
void FUN_141b0f450(void*, void*);
void FUN_142050260(Object*);

void FUN_140b81310(Object* apThis)
{
	Type1_18* v0 = apThis->p18;
	apThis->pVtable = DAT_142d213b8;
	if (v0)
	{
	unsigned __int64 v1 = v0->u0;
	if (v1)
	{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v1, false);
	v0->u0 = 0;
	}
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate(v0, false);
	}
	apThis->k20.~BSFixedString();
	apThis->pVtable = DAT_142c9c110;
	FUN_142050260(apThis);
}
}   // namespace f4m_140b81310

// @f4 0x140b81450
namespace f4m_140b81450 {
// The game-side manager reached through a global.  src: reasoned name
struct Manager {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
    virtual void m9();
    virtual void m10();
    virtual void m11();
    virtual void m12();
    virtual void m13();
    virtual void m14();
    virtual void m15();
    virtual void m16();
    virtual void m17();
    virtual void m18();
    virtual void m19();
    virtual void m20();
    virtual void m21();
    virtual void m22();
    virtual void m23();
    virtual void m24();
    virtual void m25();
    virtual void m26();
    virtual void m27();
    virtual void m28();
    virtual void m29();
    virtual void m30();
    virtual void m31();
    virtual void m32();
    virtual void m33();
    virtual void m34();
    virtual void m35();
    virtual void m36();
    virtual void m37();
    virtual void m38();
    virtual void m39();
    virtual void m40();
    virtual void m41();
    virtual void m42();
    virtual void m43();
    virtual void m44();
    virtual void m45();
    virtual void m46();
    virtual void m47();
    virtual void m48();
    virtual void m49();
    virtual void m50();
    virtual void m51();
    virtual void m52();
    virtual void m53();
    virtual void m54();
    virtual void m55();
    virtual void m56();
    virtual void m57();
    virtual void m58();
    virtual void m59();
    virtual void m60();
    virtual void m61();
    virtual void m62();
    virtual void m63();
    virtual void m64();
    virtual void m65();
    virtual void m66();
    virtual void m67();
    virtual void m68();
    virtual void m69();
    virtual void m70();
    virtual void m71();
    virtual void m72();
    virtual void m73();
    virtual void m74();
    virtual void m75();
    virtual void m76();
    virtual void m77();
    virtual void m78();
    virtual void m79();
    virtual void m80();
    virtual void m81();
    virtual void m82();
    virtual void m83();
    virtual void m84();
    virtual void m85();
    virtual void m86();
    virtual void m87();
    virtual void m88();
    virtual void m89();
    virtual void m90();
    virtual void m91();
    virtual void m92();
    virtual void m93();
    virtual void m94();
    virtual void m95();
    virtual void m96();
    virtual void m97();
    virtual void m98();
    virtual void m99();
    virtual void m100();
    virtual void m101();
    virtual void m102();
    virtual void m103();
    virtual void m104();
    virtual void m105();
    virtual void m106();
    virtual void m107();
    virtual void m108();
    virtual void m109();
    virtual void m110();
    virtual void m111();
    virtual void m112();
    virtual void m113();
    virtual void m114();
    virtual void m115();
    virtual void m116();
    virtual void m117();
    virtual void m118();
    virtual void m119();
    virtual void m120();
    virtual void m121();
    virtual void m122();
    virtual void m123();
    virtual void m124();
    virtual void m125();
    virtual void m126();
    virtual void m127();
    virtual void m128();
    virtual void m129();
    virtual void m130();
    virtual void m131();
    virtual void m132();
    virtual void m133();
    virtual void m134();
    virtual void m135();
    virtual void m136();
    virtual void m137();
    virtual void m138();
    virtual void m139();
    virtual void m140();
    virtual void m141();
    virtual void m142();
    virtual void m143();
    virtual void m144();
    virtual void m145();
    virtual void m146();
    virtual void m147();
    virtual void m148();
    virtual void m149();
    virtual void m150();
    virtual void m151();
    virtual void m152();
    virtual void m153();
    virtual void m154();
    virtual void m155();
    virtual void m156();
    virtual void m157();
    virtual void m158();
    virtual void m159();
    virtual void m160();
    virtual void m161();
    virtual void m162();
    virtual void m163();
    virtual void m164();
    virtual void m165();
    virtual void m166();
    virtual void m167();
    virtual void m168();
    virtual void m169();
    virtual void m170();
    virtual void m171();
    virtual void m172();
    virtual void m173();
    virtual void m174();
    virtual void m175();
    virtual void m176();
    virtual void m177();
    virtual void m178();
    virtual void m179();
    virtual void m180();
    virtual void m181();
    virtual void m182();
    virtual void m183();
    virtual void m184();
    virtual void m185();
    virtual void m186();
    virtual void m187();
    virtual void m188();
    virtual void m189();
    virtual void m190();
    virtual void m191();
    virtual void m192();
    virtual void m193();
    virtual void m194();
    virtual void m195();
    virtual void m196();
    virtual void m197();
    virtual void m198();
    virtual void m199();
    virtual void m200();
    virtual void m201();
    virtual void m202();
    virtual void m203();
    virtual void m204();
    virtual void m205();
    virtual void m206();
    virtual void m207();
    virtual void m208();
    virtual void m209();
    virtual void m210();
    virtual void m211();
    virtual void m212();
    virtual void m213();
    virtual void m214();
    virtual void m215();
    virtual void m216();
    virtual void m217();
    virtual void m218();
    virtual void m219();
    virtual void m220();
    virtual void m221();
    virtual void m222();
    virtual void m223();
    virtual void m224();
    virtual void m225();
    virtual void m226();
    virtual void m227();
    virtual void m228();
    virtual void m229();
    virtual void m230();
    virtual void m231();
    virtual void m232();
    virtual void m233();
    virtual void m234();
    virtual void m235();
    virtual void m236();
    virtual void m237();
    virtual void m238();
    virtual void m239();
    virtual void m240();
    virtual void m241();
    virtual void m242();
    virtual void m243();
    virtual void m244();
    virtual void m245();
    virtual void m246();
    virtual void m247();
    virtual void m248();
    virtual void m249();
    virtual void m250();
    virtual void m251();
    virtual void m252();
    virtual void m253();
    virtual void m254();
    virtual void m255();
    virtual void m256();
    virtual void m257();
    virtual void m258();
    virtual void m259();
    virtual void m260();
    virtual void m261();
    virtual void m262();
    virtual void m263();
    virtual void m264();
    virtual void m265();
    virtual void m266();
    virtual void m267();
    virtual void m268();
    virtual void m269();
    virtual void m270();
    virtual void m271();
    virtual void m272();
    virtual void m273();
    virtual void m274();
    virtual void m275();
    virtual void m276();
    virtual void m277();
    virtual void m278();
    virtual void m279();
    virtual void m280();
    virtual void m281();
    virtual void m282();
    virtual void m283();
    virtual void m284();
    virtual void m285();
    virtual void m286();
    virtual void m287();
    virtual void m288();
    virtual void m289();
    virtual void m290();
    virtual void m291();
    virtual void m292();
    virtual void m293();
    virtual void m294();
    virtual void m295();
    virtual void m296();
    virtual void m297();
    virtual void m298();
    virtual void m299();
    virtual void Call(void* arg);   // +0x960
};

// A refcounted engine object with a releasing virtual slot.  src: reasoned name
struct RefCounted {
    virtual void Release(int arg);
};

// The 16-byte smart pointer built on the stack.  src: reasoned name
struct Local {
    void* field0;         // +0x00
    RefCounted* field8;   // +0x08
};

// The INI preference collection singleton.  src: RTTI
struct INIPrefSettingCollection {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual bool Check(bool flag);   // +0x28
    virtual void Commit();           // +0x30
    virtual void s7();
    virtual void Prepare();          // +0x40

    char m_name[0x104];              // +0x08
};

extern "C" Manager* DAT_145aa4388;
extern "C" char DAT_1458df410[];
extern "C" INIPrefSettingCollection* DAT_145b5be58;

extern "C" void* FUN_14010a0a0();
extern "C" void FUN_140eb06e0(void* manager, int id, int unk, bool flag);
extern "C" void FUN_1401e11e0(void* data, int value);
extern "C" void* FUN_14204c150();
extern "C" void* FUN_14204bc10();
extern "C" void FUN_14204f6a0(void* first, int second, void* third);
extern "C" void FUN_1402f7b50(void* out, void* a, void* b);

// Leaves survival mode: refreshes the menus, applies the INI name and commits.
// src: reasoned name
void FUN_140b81450(void* self, bool flag)
{
    if (flag == true) {
        FUN_140eb06e0(DAT_145aa4388, *((int*)((char*)self + 0x10)), 0, flag);
        FUN_1401e11e0(DAT_1458df410, 1);

        void* first = FUN_14204c150();
        void* second = FUN_14204bc10();
        FUN_14204f6a0(second, 0, first);

        Local local;
        FUN_1402f7b50(&local, 0, 0);
        DAT_145aa4388->Call(&local);

        RefCounted* ref = local.field8;
        if (ref != NULL) {
            if (_InterlockedDecrement((long*)((char*)ref + 8)) == 0)
                ref->Release(1);
        }
    }

    FUN_14010a0a0();
    INIPrefSettingCollection* a = DAT_145b5be58;
    FUN_14010a0a0();
    char* src = a->m_name;
    INIPrefSettingCollection* ini = DAT_145b5be58;
    if (src != NULL) {
        if (src != ini->m_name)
            strcpy_s(ini->m_name, 0x104, src);
    } else {
        ini->m_name[0] = 0;
    }

    if (ini->Check(true)) {
        ini->Prepare();
        ini->Commit();
    }
}
}   // namespace f4m_140b81450

// @f4 0x140b81550
namespace f4m_140b81550 {
uint64_t FUN_14204b970();
uint64_t FUN_14204bc10();
uint64_t FUN_14204f6a0(uint64_t, uint32_t, uint64_t);

extern uint8_t DAT_145a67da1;

void FUN_140b81550(uint64_t arg1, uint64_t arg2)
{
    if (!(static_cast<uint8_t>(arg2) != 0)) {
        DAT_145a67da1 = 1;
        const uint64_t callResult201 = FUN_14204b970();
        const uint64_t callResult281 = FUN_14204bc10();
        FUN_14204f6a0(callResult281, 6, callResult201);
    } else {
        const uint8_t value581 = DAT_145a67da1;
        DAT_145a67da1 = static_cast<uint8_t>((static_cast<uint8_t>(arg2) == 1) ? 0 : static_cast<uint32_t>(value581));
    }
}
}   // namespace f4m_140b81550

// @f4 0x140b815b0
namespace f4m_140b815b0 {
extern int DAT_145a67df8;
extern unsigned char DAT_145a67da1;
extern unsigned char DAT_145a67df0[];
void* FUN_141b41d40(void*, const char*);
void* FUN_14204bc10();
int FUN_14204f6a0(void*, int, void*);
void* FUN_142936bcc(void (*)());
void FUN_142bce490();

void FUN_140b815b0(void* apArg1, unsigned char apArg2)
{
    if (apArg2 == 0)
    {
        DAT_145a67da1 = 1;
        if ((DAT_145a67df8 & 1) == 0)
        {
            DAT_145a67df8 = DAT_145a67df8 | 1;
            FUN_141b41d40(DAT_145a67df0, "QuitToDesktop");
            FUN_142936bcc(FUN_142bce490);
        }
        void* result3 = FUN_14204bc10();
        FUN_14204f6a0(result3, 6, DAT_145a67df0); return;
    }
    DAT_145a67da1 = (apArg2 == 1 ? 0 : DAT_145a67da1);
}
}   // namespace f4m_140b815b0

// @f4 0x140b81630
namespace f4m_140b81630 {
namespace detail {
template <class Char, bool Flag>
class BSFixedString {
public:
    const Char* data;
};
}

struct MenuMovie;

struct MenuValue {
    void* objectInterface;
    uint32_t type;
    union {
        const char* stringValue;
        uint32_t uintValue;
        uint64_t data;
    };
    uint64_t field_18;

    bool IsManaged() const { return (type >> 6) & 1; }
    MenuValue() : objectInterface(0), type(0) {}
    explicit MenuValue(const char* text) : objectInterface(0), type(6) { stringValue = text; }
    explicit MenuValue(uint32_t number) : objectInterface(0), type(4) { uintValue = number; }
};
struct ValueArray {
    void* arrayInterface;
    uint64_t field_08;
    uint64_t arrayData;
};

struct ListEntry {
    uint8_t field_00[0x70];
    detail::BSFixedString<char, true> text;
};

struct ListBuilder {
    MenuMovie* movie;
    ValueArray* items;
    uint32_t nextIndex;
};

const char* GetTextAfterLocalizationId_1401b2e10(const detail::BSFixedString<char, true>& text);
void FUN_1420ff480(MenuMovie* movie, MenuValue* result, const char* className, const MenuValue* args, uint32_t argCount);
void FUN_1420d05e0(void* objectInterface, uint64_t data, const char* name, const MenuValue* value, bool isDisplayObject);
void FUN_1420b9c80(void* objectInterface, MenuValue* value, uint64_t data);
void FUN_1420c2970(void* arrayInterface, uint64_t arrayData, const MenuValue* value);

int FUN_140b81630(ListBuilder* builder, ListEntry* entry)
{
    MenuValue root;
    FUN_1420ff480(builder->movie, &root, 0, 0, 0);

    {
        MenuValue value(GetTextAfterLocalizationId_1401b2e10(entry->text));
        FUN_1420d05e0(root.objectInterface, root.data, "text", &value, (root.type & 0x8f) == 0xa);
        if (value.IsManaged()) {
            FUN_1420b9c80(value.objectInterface, &value, value.data);
        }
    }
    {
        MenuValue value(builder->nextIndex++);
        FUN_1420d05e0(root.objectInterface, root.data, "index", &value, (root.type & 0x8f) == 0xa);
        if (value.IsManaged()) {
            FUN_1420b9c80(value.objectInterface, &value, value.data);
        }
    }

    FUN_1420c2970(builder->items->arrayInterface, builder->items->arrayData, &root);
    if (root.IsManaged()) {
        FUN_1420b9c80(root.objectInterface, &root, root.data);
    }
    return 1;
}
}   // namespace f4m_140b81630

// @f4 0x140b81770
namespace f4m_140b81770 {
struct Result0;

struct Result0
{
	char pad00[0xe4];
	unsigned char ue4;
};

extern unsigned __int64 DAT_1458d0898;
Result0* FUN_1414813f0();
unsigned __int64 FUN_14204bc10();
unsigned char FUN_142042160(unsigned __int64, unsigned __int64);
void FUN_140b7f980();
unsigned __int64 FUN_14204b970();
void FUN_14204f6a0(unsigned __int64, unsigned int, unsigned __int64);

void FUN_140b81770()
{
	Result0* r0 = FUN_1414813f0();
	r0->ue4 = 0;
	Result0* v0 = r0;
	unsigned __int64 v1 = DAT_1458d0898;
	unsigned __int64 r1 = FUN_14204bc10();
	unsigned __int64 v2 = r1;
	unsigned __int64 v3 = v2;
	unsigned char r2 = FUN_142042160(v1, v3);
	if (!(unsigned char)r2)
	{
	FUN_140b7f980();
	}
	unsigned __int64 r4 = FUN_14204b970();
	unsigned __int64 v4 = r4;
	unsigned __int64 v5 = v4;
	unsigned __int64 r5 = FUN_14204bc10();
	FUN_14204f6a0(r5, 6, v4);
}
}   // namespace f4m_140b81770

// @f4 0x140b817d0
namespace f4m_140b817d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSUIMessageData;

void FUN_140b81310(BSUIMessageData* object);  // BSUIMessageData's destructor

// src: RTTI (slot 0 of BSUIMessageData's vtable, .?AVBSUIMessageData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSUIMessageData* object, unsigned int flags)
{
    FUN_140b81310(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b817d0

// @f4 0x140b81830
namespace f4m_140b81830 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AVExitSurvivalModeCallback@?A0x938425d2@@; in an anonymous namespace in the original)
class ExitSurvivalModeCallback : public IMessageBoxCallback {
public:
    virtual ~ExitSurvivalModeCallback() {}
};

// src: RTTI (slot 0 of ExitSurvivalModeCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ExitSurvivalModeCallback* object, unsigned int flags)
{
    object->ExitSurvivalModeCallback::~ExitSurvivalModeCallback();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b81830

// @f4 0x140b81880
namespace f4m_140b81880 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AVNoExitSaveQuitConfirmCallBack@?A0x938425d2@@; in an anonymous namespace in the original)
class NoExitSaveQuitConfirmCallBack : public IMessageBoxCallback {
public:
    virtual ~NoExitSaveQuitConfirmCallBack() {}
};

// src: RTTI (slot 0 of NoExitSaveQuitConfirmCallBack's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NoExitSaveQuitConfirmCallBack* object, unsigned int flags)
{
    object->NoExitSaveQuitConfirmCallBack::~NoExitSaveQuitConfirmCallBack();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b81880

// @f4 0x140b818d0
namespace f4m_140b818d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AVNoExitSaveQuitToDesktopConfirmCallBack@?A0x938425d2@@; in an anonymous namespace in the original)
class NoExitSaveQuitToDesktopConfirmCallBack : public IMessageBoxCallback {
public:
    virtual ~NoExitSaveQuitToDesktopConfirmCallBack() {}
};

// src: RTTI (slot 0 of NoExitSaveQuitToDesktopConfirmCallBack's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NoExitSaveQuitToDesktopConfirmCallBack* object, unsigned int flags)
{
    object->NoExitSaveQuitToDesktopConfirmCallBack::~NoExitSaveQuitToDesktopConfirmCallBack();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b818d0

// @f4 0x140b81920
namespace f4m_140b81920 {
extern "C" void FUN_140b7ec60(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_140b81920(unsigned int flag);
};

void *ObjectStub::FUN_140b81920(unsigned int flag)
{
    FUN_140b7ec60(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_140b81920

// @f4 0x140b81960
namespace f4m_140b81960 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AVUserDisengagedCallback@nsPauseMenu@@)
namespace nsPauseMenu {
    class UserDisengagedCallback : public IMessageBoxCallback {
    public:
        virtual ~UserDisengagedCallback() {}
    };
}

// src: RTTI (slot 0 of nsPauseMenu::UserDisengagedCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(nsPauseMenu::UserDisengagedCallback* object, unsigned int flags)
{
    object->nsPauseMenu::UserDisengagedCallback::~UserDisengagedCallback();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b81960

// @f4 0x140b81b10
namespace f4m_140b81b10 {
extern char DAT_145a67df0;
extern uint32_t DAT_145a67df8;
extern char DAT_142bce490;
extern void FUN_141b41d40(void*, const char*);
extern void FUN_142936bcc(void*);

void* FUN_140b81b10()
{
    uint32_t fl = DAT_145a67df8;
    if ((fl & 1) == 0) {
        fl |= 1;
        DAT_145a67df8 = fl;
        FUN_141b41d40(&DAT_145a67df0, "QuitToDesktop");
        FUN_142936bcc(&DAT_142bce490);
    }
    return &DAT_145a67df0;
}
}   // namespace f4m_140b81b10

// @f4 0x140b81bc0
namespace f4m_140b81bc0 {
void FUN_140b81bc0(uint64_t arg1, uint8_t arg2)
{
    const uint8_t value101 = *reinterpret_cast<const uint8_t*>(arg1 + 0xe02);
    if (!((value101 & 0x20) != 0)) {
        const uint64_t callResult251 = GetTickCount64();
        const uint64_t value311 = *reinterpret_cast<const uint64_t*>(arg1 + 0xc08);
        *reinterpret_cast<uint64_t*>(arg1 + 0xc10) = (*reinterpret_cast<const uint64_t*>(arg1 + 0xc10) + (callResult251 - value311));
    }
    const uint8_t value451 = *reinterpret_cast<const uint8_t*>(arg1 + 0xe02);
    if (!((value451 & 0x20) != 0)) {
        const uint64_t callResult541 = GetTickCount64();
        *reinterpret_cast<uint64_t*>(arg1 + 0xc08) = callResult541;
    }
    *reinterpret_cast<uint8_t*>(arg1 + 0xe02) = (*reinterpret_cast<const uint8_t*>(arg1 + 0xe02) & 0xdf);
    *reinterpret_cast<uint8_t*>(arg1 + 0xe02) = (*reinterpret_cast<const uint8_t*>(arg1 + 0xe02) | static_cast<uint8_t>(((((static_cast<uint64_t>(static_cast<uint32_t>(arg2)) & 0xffffffffffffff00ULL) | (static_cast<uint8_t>(static_cast<uint32_t>(arg2)) & 1)) & 0xffffffffffffff00ULL) | (static_cast<uint8_t>(((static_cast<uint64_t>(static_cast<uint32_t>(arg2)) & 0xffffffffffffff00ULL) | (static_cast<uint8_t>(static_cast<uint32_t>(arg2)) & 1))) << 5))));
    const uint8_t value891 = *reinterpret_cast<const uint8_t*>(arg1 + 0xe02);
    if (!((value891 & 0x20) != 0)) {
        const uint64_t callResult981 = GetTickCount64();
        *reinterpret_cast<uint64_t*>(arg1 + 0xc08) = callResult981;
    }
}
}   // namespace f4m_140b81bc0

// @f4 0x140b81d00
namespace f4m_140b81d00 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b81d00(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b81d00

// @f4 0x140b81d50
namespace f4m_140b81d50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b81d50(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140b81d50

// @f4 0x140b81da0
namespace f4m_140b81da0 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator) throw();
void FUN_141b10d00(BSTArrayBase* base) throw();

// The array's heap block, set up by the engine's constructor for it.
struct HeapBlock : BSTArrayHeapAllocator {
    HeapBlock() throw() { FUN_141b10fd0(this); }
};

// The array's element count, set up by the engine's constructor for it.
struct ElementCount : BSTArrayBase {
    ElementCount() throw() { FUN_141b10d00(this); }
};

// The engine's dynamic array, as far as its construction goes.
struct Array : HeapBlock, ElementCount {};

class HolotapeDataManager;

// The one instance of the manager.
extern HolotapeDataManager* DAT_145a67e60;

// Makes a class keep a pointer to its single instance.  src: modding community (BSTSingletonSDM)
template <class T>
struct BSTSingletonSDM {
    BSTSingletonSDM() throw() { DAT_145a67e60 = static_cast<T*>(this); }

    uint8_t unk00;
};

// Keeps the data of the holotapes.  src: RTTI
class HolotapeDataManager : public BSTSingletonSDM<HolotapeDataManager> {
public:
    HolotapeDataManager() throw();
    virtual void Unk00() throw();

    Array unk10;
};

// Registers itself as the single instance and starts out with an empty array.
HolotapeDataManager::HolotapeDataManager() throw()
{
}
}   // namespace f4m_140b81da0

// @f4 0x140b81e00
namespace f4m_140b81e00 {
void FUN_140b843a0(char*);
extern char DAT_142d21970[];
extern char* DAT_145a67e60;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140b81e00(char* p0)
{
    *reinterpret_cast<char**>(((p0 + 0x10) - 0x10)) = DAT_142d21970;
    FUN_140b843a0((p0 + 0x10));
    DAT_145a67e60 = 0;
}
}   // namespace f4m_140b81e00

// @f4 0x140b81e30
namespace f4m_140b81e30 {
struct Tag {};

struct HolotapeDataManager;
struct Object2;
struct Object3;
struct Object4;

struct HolotapeDataManager
{
    uint8_t pad0[0x10];
    Object4* m10;
    uint8_t pad18[0x8];
    int m20;
};

struct Object2
{
    void* m0;
};

struct Object3
{
    void* m0;
};

struct Object4
{
    uint8_t pad0[0x8];
    unsigned char m8;
};

extern "C" void FUN_141b41ed0(void*, void*);

bool FUN_140b81e30(HolotapeDataManager* apThis, Object2* astrKey, void* val, Tag)
{
    int value;
    Object4* value2;
    void* value3;
    int cur = 0;
    Object3* cur2;
    value = apThis->m20;
    if (value != 0)
    {
        value2 = apThis->m10;
        value3 = astrKey->m0;
        cur2 = (Object3*)value2;
        do
        {
            if ((void*)cur2->m0 == (void*)value3)
            {
                goto L_37;
            }
            cur = cur + 1;
            cur2 = (Object3*)((uint8_t*)cur2 + 0x10);
        } while (((unsigned int)(cur)) < (unsigned int)value);
    }
    return false;
    L_37: ;
    FUN_141b41ed0(val, (uint8_t*)&value2->m8 + (((unsigned __int64)(unsigned int)cur) << 4));
    return true;
}
}   // namespace f4m_140b81e30

// @f4 0x140b81fb0
namespace f4m_140b81fb0 {
// addr: 0x140b81fb0

class BSFixedString_140b81fb0
{
public:
    const char* FUN_141b41fe0() const;   // QString
    void* pData;
};

struct HolotapeSaveData_140b81fb0
{
    BSFixedString_140b81fb0 name;
    BSFixedString_140b81fb0 value;
};

class BGSSaveGameBuffer_140b81fb0
{
public:
    void* pUnk00;
    char* pBuffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
    void FUN_140d0a110(uint32_t auiSize);   // ExpandBuffer
    void FUN_140d09b30(const char* apString, uint32_t auiFlags);   // SaveString
    void FUN_140d09d10(const void* apData, uint32_t auiSize, uint32_t auiType, uint32_t auiMeta);   // SaveDataEndian
    template <class T>
    void Put(T aValue, uint32_t auiSize)
    {
        uint32_t uiNewPos = iBufferPosition + auiSize;
        if (uiNewPos > iBufferSize)
            FUN_140d0a110(uiNewPos);
        *reinterpret_cast<T*>(pBuffer + iBufferPosition) = aValue;
        iBufferPosition = uiNewPos;
    }
    void SaveData(const void* apData, uint32_t auiSize, uint32_t auiType, uint32_t auiMeta)
    {
        if (auiSize == 4)
            Put(*static_cast<const uint32_t*>(apData), auiSize);
        else
            FUN_140d09d10(apData, auiSize, auiType, auiMeta);
    }
};

class HolotapeDataManager_140b81fb0
{
public:
    uint8_t pad00[16];
    HolotapeSaveData_140b81fb0* pHolotapesData;
    uint32_t uiCapacity;
    uint32_t uiPad1c;
    uint32_t uiSize;
    void FUN_140b81fb0(BGSSaveGameBuffer_140b81fb0* apSaveGameBuffer);
};

// src: public symbol name, PC_PDB_2019 0x140b81fb0 HolotapeDataManager::SaveGame
void HolotapeDataManager_140b81fb0::FUN_140b81fb0(BGSSaveGameBuffer_140b81fb0* apSaveGameBuffer)
{
    uint32_t uiNum = uiSize;
    apSaveGameBuffer->SaveData(&uiNum, 4, 1, 0);
    for (uint32_t i = 0; i < uiNum; ++i)
    {
        apSaveGameBuffer->FUN_140d09b30(pHolotapesData[i].name.FUN_141b41fe0(), 0);
        apSaveGameBuffer->FUN_140d09b30(pHolotapesData[i].value.FUN_141b41fe0(), 0);
    }
}
}   // namespace f4m_140b81fb0
