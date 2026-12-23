// src/f4staging/f4blk_141350000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x14135c030
namespace f4m_14135c030 {
// src: PC_PDB_2019 0x14135c030
// GameScript::(anonymous)::GetPositionWithNode: the world position of a named node in a reference's 3D, or the
// reference's own position when the node name is empty or the node is not found.

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    unsigned int QLength() const;

    void* pData;    // 00
};

// src: modding community (NiPoint3A: 16-byte aligned point)
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(const NiPoint3A& kPt) { _mm_store_ps(&x, _mm_load_ps(&kPt.x)); }
    NiPoint3A& operator=(const NiPoint3& kPt)
    {
        x = kPt.x;
        y = kPt.y;
        z = kPt.z;
        return *this;
    }
};

// src: NetImmerse (NiTransform)
class NiTransform
{
public:
    float rotate[3][4];     // 00
    NiPoint3 translate;     // 30
    float scale;            // 3c
};

// src: NetImmerse (NiAVObject)
class NiAVObject
{
public:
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
    virtual NiAVObject* GetObjectByName(const BSFixedString& kName);    // 2e

    char unk08[0x68];
    NiTransform world;  // 70
};

// src: PC_PDB_2019 (OBJ_REFR)
class OBJ_REFR
{
public:
    NiPoint3A angle;        // 00
    NiPoint3A location;     // 10
    void* objectReference;  // 20
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR
{
public:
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
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual void VirtualSlot87();
    virtual void VirtualSlot88();
    virtual void VirtualSlot89();
    virtual void VirtualSlot90();
    virtual void VirtualSlot91();
    virtual void VirtualSlot92();
    virtual void VirtualSlot93();
    virtual void VirtualSlot94();
    virtual void VirtualSlot95();
    virtual void VirtualSlot96();
    virtual void VirtualSlot97();
    virtual void VirtualSlot98();
    virtual void VirtualSlot99();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual NiAVObject* Get3D(bool abFirstPerson) const;   // 8b

    char unk08[0xb8];
    OBJ_REFR data;  // c0
};

// Defined in an anonymous namespace inside GameScript in the original.
namespace GameScript {

    NiPoint3 GetPositionWithNode(const TESObjectREFR& aRefr, const BSFixedString& asNode)
    {
        NiPoint3A retVal = aRefr.data.location;
        if (asNode.QLength())
        {
            NiAVObject* p3D = aRefr.Get3D(false);
            if (p3D)
            {
                NiAVObject* pNode = p3D->GetObjectByName(asNode);
                if (pNode)
                    retVal = pNode->world.translate;
            }
        }
        return retVal;
    }

}
}   // namespace f4m_14135c030

// @f4 0x14135c1d0
namespace f4m_14135c1d0 {
struct Form_14135c1d0
{
    char pad00[0x14];
    uint32_t formID;            // 0x14
};

struct EventKey_14135c1d0
{
    Form_14135c1d0* form;       // 0x00
    uint16_t type;              // 0x08
};

class Sink_14135c1d0
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
    virtual void Unknown48();
    virtual void Unknown50();
    virtual void Unknown58();
    virtual void Unknown60();
    virtual void Unknown68();
    virtual void Unknown70();
    virtual void Send(void* event, void* argument);   // 0x78
};

struct Manager_14135c1d0
{
    char pad000[0x1e0];
    Sink_14135c1d0 sink;        // 0x1E0
};

extern Manager_14135c1d0* DAT_1458d3308;

void* FUN_1412e3760(uint16_t type, uint32_t formID);

// Builds the event for the key's type and form ID and sends it to the manager's sink with the argument.
void FUN_14135c1d0(EventKey_14135c1d0* key, void* argument)
{
    Sink_14135c1d0* sink = &DAT_1458d3308->sink;
    uint32_t formID = key->form ? key->form->formID : 0;
    void* event = FUN_1412e3760(key->type, formID);
    sink->Send(event, argument);
}
}   // namespace f4m_14135c1d0

// @f4 0x14135c320
namespace f4m_14135c320 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

struct Target_FUN_14135c320 {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void Apply(void* a, void* b);
};

struct Source_FUN_14135c320 {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44();
    virtual void V45(); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50();
    virtual Target_FUN_14135c320* GetTarget();
};

struct Owner_FUN_14135c320 {
    Source_FUN_14135c320* source;  // +0x00
    void* value;                   // +0x08
};

void FUN_14135c320(Owner_FUN_14135c320* owner, void* arg)
{
    ContextSave context(0x12);
    Target_FUN_14135c320* target = owner->source->GetTarget();
    target->Apply(owner->value, arg);
    context.Restore();
}
}   // namespace f4m_14135c320

// @f4 0x14135c3b0
namespace f4m_14135c3b0 {
// Describes a tracked quest for the debug display: formats "Quest <name> (<form id>) being tracked..." into a
// 1 KB stack string (FUN_140550b00) and stores it in the given BSFixedString. Real names unknown.

extern const char DAT_142c4bb83[];   // ""

// src: symbol map (BSFixedString assignment from a C string is bound)
class BSFixedString
{
public:
    BSFixedString& operator=(const char* text);

    const char* data;
};

// A string with a 1 KB inline buffer for formatted text (name unknown).
struct DebugString14135c3b0
{
    DebugString14135c3b0() : text(0), length(0) {}
    void FUN_140550b00(const char* format, ...);   // printf into the buffer
    const char* c_str() const { return text ? text : DAT_142c4bb83; }

    char buffer[0x400];   // 000
    char* text;           // 400
    uint32_t length;      // 408
};

class TESQuest14135c3b0
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual const char* GetName() const;   // slot 58

    char unk08[0x14 - 0x08];
    uint32_t formID;   // 14
};

struct QuestTracker14135c3b0
{
    void Describe(BSFixedString& description);

    TESQuest14135c3b0* quest;   // 00
};

void QuestTracker14135c3b0::Describe(BSFixedString& description)
{
    DebugString14135c3b0 text;
    TESQuest14135c3b0* trackedQuest = quest;
    uint32_t formID = trackedQuest->formID;
    text.FUN_140550b00("Quest %s (%08X) being tracked...", trackedQuest->GetName(), formID);
    description = text.c_str();
}
}   // namespace f4m_14135c3b0

// @f4 0x14135c440
namespace f4m_14135c440 {
extern const char DAT_142c4bb83[]; // ""
extern const char DAT_142d91920[]; // the "%s (%08X)"-style form format

class BSFixedString
{
public:
	BSFixedString& operator=(const char* apString);

	void* pData;
};

class FixedLengthMemoryManagementPol
{
public:
	char cBuffer[1024];
};

template <class T, unsigned int N, class Pol> class BSStringT : public Pol
{
public:
	BSStringT() : pString(0), uiLength(0) {}
	int SPrintF(const char* apFormat, ...);
	const T* c_str() const { return pString ? pString : DAT_142c4bb83; }

	T* pString;
	unsigned int uiLength;
};

class TESForm
{
public:
	virtual void V00();
	virtual void V01();
	virtual void V02();
	virtual void V03();
	virtual void V04();
	virtual void V05();
	virtual void V06();
	virtual void V07();
	virtual void V08();
	virtual void V09();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual const char* GetFormEditorID() const;

	char pad08[0x14 - 0x8];
	unsigned int uiFormID;
};

// The error carries the form it is about.
struct FormError
{
	TESForm* pForm;
};

// src: PC_PDB_2019 0x14135c440 (Game/Script/BGSGameScriptUtils.cpp); formats the form named in an error
void FUN_14135c440(const FormError& arError, BSFixedString& arText)
{
	BSStringT<char, 1024, FixedLengthMemoryManagementPol> buffer;
	TESForm* pForm = arError.pForm;
	const unsigned int uiFormID = pForm->uiFormID;
	buffer.SPrintF(DAT_142d91920, pForm->GetFormEditorID(), uiFormID);
	arText = buffer.c_str();
}
}   // namespace f4m_14135c440

// @f4 0x14135c4d0
namespace f4m_14135c4d0 {
struct Name;

// A fixed text buffer with the formatted result.  src: reasoned name
struct TextBuffer {
    char data[0x400];
    const char* text;
    uint32_t length;
};

// src: string "Cannot convert ..."
extern const char DAT_142d91960[];
// The empty string.  src: reasoned name
extern const char DAT_142c4bb83[];

void FUN_140550b00(TextBuffer* buffer, const char* format, const char* value);
void FUN_141b41e70(Name* name, const char* text);

// Sets the name to the "cannot convert" warning for the given text.
void FUN_14135c4d0(const char* const* value, Name* name)
{
    TextBuffer buffer;
    buffer.text = 0;
    buffer.length = 0;
    FUN_140550b00(&buffer, DAT_142d91960, *value);
    FUN_141b41e70(name, buffer.text ? buffer.text : DAT_142c4bb83);
}
}   // namespace f4m_14135c4d0

// @f4 0x14135c540
namespace f4m_14135c540 {
struct Manager14135c540 {
    char pad000[0x200];
    char handles[8];  // 200
};
extern Manager14135c540* DAT_1438ccfd8;
// Register (id, object) in the manager's handle table.
void FUN_140006840(void* handles, void* object, uint32_t id);

// Visitor: register each object under the visitor's id; always continue (returns 0 = keep going).
struct Visitor14135c540 {
    uint32_t id;

    bool FUN_14135c540(void* const* object);
};

bool Visitor14135c540::FUN_14135c540(void* const* object)
{
    if (*object != NULL)
    {
        FUN_140006840(DAT_1438ccfd8->handles, *object, id);
    }
    return false;
}
}   // namespace f4m_14135c540

// @f4 0x14135c5c0
namespace f4m_14135c5c0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14135c5c0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14135c5c0

// @f4 0x14135c630
namespace f4m_14135c630 {
// A pooled string handle.
struct BSFixedString
{
    const char* data;                // 0x00
};

// Returns the handle's text.
const char* FUN_141b41fe0(const BSFixedString* string);

// A script class description, shared by reference count.
struct ObjectTypeInfo
{
    virtual ~ObjectTypeInfo();

    long refCount;                   // 0x08
    BSFixedString name;              // 0x10
};

// Holds a reference to a script class description.
struct ObjectTypeInfoPointer
{
    void Release()
    {
        ObjectTypeInfo* typeInfo = pointer;
        if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
            delete typeInfo;
    }

    ObjectTypeInfo* pointer;
};

// A script variable's type: a raw type code, or a class pointer tagged in bit 0
// when it is an array.
struct TypeInfo
{
    enum RawType
    {
        kNone = 0,
        kObject = 1
    };

    void Reset()
    {
        data = 0;
        rawType = kNone;
    }

    union
    {
        RawType rawType;
        uint64_t data;
    };
};

TypeInfo* FUN_1426fcb40(TypeInfo* type, const ObjectTypeInfoPointer* typeInfo, bool isArray);
TypeInfo* FUN_1426fcb80(TypeInfo* type, ObjectTypeInfo* typeInfo, bool isArray);
// Returns the class a type names, or null.
ObjectTypeInfo* FUN_1426fcc40(const TypeInfo* type);

// A bound script object.
struct Object;

// Drops one reference and returns how many are left.
uint32_t FUN_1426ed210(Object* object);
// Destroys the object's contents.
void FUN_1426ebfa0(Object* object);

// The pool script objects live in.
struct ObjectPool;
extern ObjectPool DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(ObjectPool* pool, int32_t* initState);
void FUN_141b0f2e0(ObjectPool* pool, void* block, uint32_t flags);

// Holds a reference to a bound script object.
struct ObjectPointer
{
    void Release()
    {
        Object* object = pointer;
        if (object && FUN_1426ed210(object) == 0)
        {
            FUN_1426ebfa0(object);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, object, 0);
        }
    }

    Object* pointer;
};

// A script value: its type and its data.
struct Variable
{
    void Clear()
    {
        type.Reset();
        value = 0;
    }

    TypeInfo type;                   // 0x00
    uint64_t value;                  // 0x08
};

// Releases what a variable holds.
void FUN_1426f0960(Variable* variable);
// Stores an object in the variable.
void FUN_1426ef120(Variable* variable, const ObjectPointer* object);

// Maps game objects to script handles.
struct IObjectHandlePolicy
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* object);
};

// The script virtual machine.
struct IVirtualMachine
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual bool GetScriptObjectType(uint32_t formType, ObjectTypeInfoPointer& typeInfo);
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual bool CreateObject(const BSFixedString& className, ObjectPointer& object);
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual bool FindBoundObject(uint64_t handle, const char* className, bool allowConstructed, ObjectPointer& object, bool exactMatch);
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

// Attaches a newly created script object to the game object.
void FUN_14135d5b0(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0x40: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable FUN_14135c630(const void* form, IVirtualMachine* vm)
{
    Variable result;
    result.Clear();
    if (form)
    {
        TypeInfo type;
        {
            ObjectTypeInfoPointer typeInfo;
            typeInfo.pointer = NULL;
            TypeInfo found;
            TypeInfo fallback;
            const TypeInfo* source;
            if (vm->GetScriptObjectType(0x40, typeInfo))
                source = FUN_1426fcb40(&found, &typeInfo, false);
            else
            {
                fallback.data = 0;
                fallback.rawType = TypeInfo::kObject;
                source = &fallback;
            }
            type = *source;
            typeInfo.Release();
        }

        ObjectTypeInfo* typeInfo = FUN_1426fcc40(&type);
        ObjectPointer object;
        object.pointer = NULL;
        uint64_t handle = vm->GetObjectHandlePolicy()->GetHandleForObject(0x40, form);
        const char* className = FUN_141b41fe0(&typeInfo->name);
        if (!vm->FindBoundObject(handle, className, false, object, false)
            && vm->CreateObject(typeInfo->name, object) && object.pointer)
        {
            FUN_14135d5b0(&object, form, vm->GetObjectHandlePolicy(), vm);
        }

        if (object.pointer)
        {
            TypeInfo objectType;
            const TypeInfo* newType = FUN_1426fcb80(&objectType, typeInfo, false);
            Variable previous;
            TypeInfo oldType = result.type;
            result.type = *newType;
            previous.type = oldType;
            previous.value = result.value;
            result.value = 0;
            FUN_1426f0960(&previous);
            FUN_1426ef120(&result, &object);
        }
        object.Release();
    }
    return result;
}
}   // namespace f4m_14135c630

// @f4 0x14135ca90
namespace f4m_14135ca90 {
struct RefCounted {
    virtual void DeleteThis(uint32_t flag);

    long refCount;

    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis(1);
    }
};

// An eight byte type descriptor: the type code and a reserved word.
union TypeDesc {
    uint64_t raw;

    struct {
        uint32_t type;
        uint32_t reserved;
    } value;

    TypeDesc() {}

    explicit TypeDesc(uint32_t code) { Init(code); }

    void Init(uint32_t code) {
        raw = 0;
        value.type = code;
    }
};

// A script variable: type descriptor and an eight byte value.
struct Variable {
    TypeDesc type;
    uint64_t data;

    Variable() : type(0) { data = 0; }
};

struct VariableValue {
    TypeDesc type;
    uint64_t data;
};

struct Info {
    uint8_t field_00[0x10];
    uint8_t field_10[8];
};

struct Factory {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void* slot_07(uint32_t code, void* name);
};

struct Context {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual bool slot_09(uint32_t code, RefCounted** out);
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void slot_0c();
    virtual void slot_0d();
    virtual void slot_0e();
    virtual void slot_0f();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual bool slot_17(void* key, RefCounted** out);
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_1a();
    virtual void slot_1b();
    virtual void slot_1c();
    virtual void slot_1d();
    virtual void slot_1e();
    virtual bool slot_1f(void* handle, void* key, void* arg, RefCounted** out, bool flag);
    virtual void slot_20();
    virtual void slot_21();
    virtual void slot_22();
    virtual void slot_23();
    virtual void slot_24();
    virtual void slot_25();
    virtual void slot_26();
    virtual void slot_27();
    virtual void slot_28();
    virtual void slot_29();
    virtual void slot_2a();
    virtual void slot_2b();
    virtual void slot_2c();
    virtual void slot_2d();
    virtual void slot_2e();
    virtual void slot_2f();
    virtual void slot_30();
    virtual void slot_31();
    virtual void slot_32();
    virtual Factory* slot_33();
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;

TypeDesc* FUN_1426fcb40(TypeDesc* result, RefCounted** object, int flag);
Info* FUN_1426fcc40(TypeDesc* type);
void* FUN_141b41fe0(void* key);
void FUN_14135d750(RefCounted** object, void* name, Factory* factory, Context* context);
TypeDesc* FUN_1426fcb80(TypeDesc* result, Info* info, int flag);
void FUN_1426f0960(VariableValue* variable);
void FUN_1426ef120(Variable* variable, RefCounted** object);
int FUN_1426ed210(RefCounted* object);
void FUN_1426ebfa0(RefCounted* object);
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);

// Drops one reference and frees the object when it was the last.
inline void ReleaseObject(RefCounted* object)
{
    if (object != 0) {
        if (FUN_1426ed210(object) == 0) {
            FUN_1426ebfa0(object);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, object, false);
        }
    }
}
// Finds or builds an object for a name and stores it in a variable.
Variable FUN_14135ca90(void* name, Context* context)
{
    Variable result;
    if (name != 0) {
        RefCounted* owner = 0;
        TypeDesc buffer;
        TypeDesc one;
        TypeDesc* source;
        if (context->slot_09(0x6b, &owner)) {
            source = FUN_1426fcb40(&buffer, &owner, 0);
        } else {
            one.Init(1);
            source = &one;
        }
        TypeDesc type = *source;
        if (owner != 0)
            owner->DecRef();
        Info* info = FUN_1426fcc40(&type);
        RefCounted* found = 0;
        void* handle = context->slot_33()->slot_07(0x6b, name);
        void* key = FUN_141b41fe0(&info->field_10);
        if (!context->slot_1f(handle, key, 0, &found, false)) {
            if (context->slot_17(&info->field_10, &found)) {
                if (found != 0)
                    FUN_14135d750(&found, name, context->slot_33(), context);
            }
        }
        if (found != 0) {
            TypeDesc other;
            TypeDesc newType = *FUN_1426fcb80(&other, info, 0);
            VariableValue old;
            old.type = result.type;
            result.type = newType;
            old.data = result.data;
            result.data = 0;
            FUN_1426f0960(&old);
            FUN_1426ef120(&result, &found);
        }
        ReleaseObject(found);
    }
    return result;
}
}   // namespace f4m_14135ca90

// @f4 0x14135cf10
namespace f4m_14135cf10 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14135cf10(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14135cf10

// @f4 0x14135cf30
namespace f4m_14135cf30 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_14135cf30(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14135cf30

// @f4 0x14135cf80
namespace f4m_14135cf80 {
struct ScriptObjectEntry
{
    char unk00[0xc];
    volatile unsigned int uiFlags;  // 0C, state in bits 28-30
};

struct ScriptObjectManager;
extern ScriptObjectManager* DAT_1438ccfd0;
void FUN_1400041b0(void* pkList, ScriptObjectEntry* pkEntry);

bool FUN_14135cf80(void*, ScriptObjectEntry* const& pkEntry)
{
    ScriptObjectEntry* pkObj = pkEntry;
    char* pkMgr = (char*)DAT_1438ccfd0;
    unsigned int uiState = pkObj->uiFlags & 0x70000000;
    if (uiState == 0x10000000 || uiState == 0x20000000)
    {
        FUN_1400041b0(pkMgr + 0x100, pkObj);
        uiState = pkObj->uiFlags;  // the state is re-read after the call; the value goes unused
    }
    return true;
}
}   // namespace f4m_14135cf80

// @f4 0x14135cfd0
namespace f4m_14135cfd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14135cfd0(ManagedObject* const& object)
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
}   // namespace f4m_14135cfd0
