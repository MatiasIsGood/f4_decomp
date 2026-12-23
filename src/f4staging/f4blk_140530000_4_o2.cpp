// src/f4staging/f4blk_140530000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include <type_traits>
#include "BSFixedString.h"

// @f4 0x140534180
namespace f4m_140534180 {
class DispatchInterface140534180_19 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_141b41fe0(uint64_t);
uint64_t FUN_141262e90(uint64_t, uint64_t, uint64_t, uint32_t, uint64_t);

extern unsigned char DAT_142c9c408[];
extern uint64_t DAT_1458e0ae0;

uint64_t FUN_140534180(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface140534180_19*>(value2)->Invoke();
    const uint64_t callResult2 = FUN_141b41fe0(callResult1);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(value6);
    const uint64_t value8 = DAT_1458e0ae0;
    const uint64_t callResult3 = FUN_141262e90(value8, reinterpret_cast<uintptr_t>(DAT_142c9c408), callResult2, (value7 + 1), arg2);
    return callResult3;
}
}   // namespace f4m_140534180

// @f4 0x1405341f0
namespace f4m_1405341f0 {
// The object whose first pointer is handed to the helper.  src: reasoned name
struct Owner {
    void* target;  // +0x00
};

// The per-thread flag at TLS offset 0x9C0.  src: reasoned name
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;

// Runs the owner's target.  src: reasoned name
extern "C" void FUN_14053cef0(void* target, void* context);

// Raises the thread flag and runs the target.  src: reasoned name
bool FUN_1405341f0(Owner* self, void* context)
{
    uint32_t saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x12;

    FUN_14053cef0(self->target, context);

    DAT_146a8c9c0 = saved;
    return true;
}
}   // namespace f4m_1405341f0

// @f4 0x1405342b0
namespace f4m_1405342b0 {
class Element;

// src: reasoned name. The context the inner walk receives: a pointer to the element and the outer visitor's
// three values.
struct ElementRefContext {
    Element** element;  // 00
    void* first;        // 08
    void* second;       // 10
    void* third;        // 18
};

void FUN_140540610(Element*& element, ElementRefContext& context);  // walks the element with the context

// src: reasoned name. A visitor carrying three values that it hands, with each non-null element, to the inner
// walk.
class ElementRefVisitor {
public:
    uint32_t FUN_1405342b0(Element*& element);

    void* first;   // 00
    void* second;  // 08
    void* third;   // 10
};

// Walks the element when there is one; always asks for the next element.
uint32_t ElementRefVisitor::FUN_1405342b0(Element*& element)
{
    Element* item = element;
    if (item) {
        ElementRefContext context = {&item, first, second, third};
        FUN_140540610(element, context);
    }
    return 1;
}
}   // namespace f4m_1405342b0

// @f4 0x140534550
namespace f4m_140534550 {
// Closure body: the first time it runs, prints "<index> - <name> (<form id>)" for the captured form to the console,
// using the form's full name when it has one and its editor name otherwise.

class TESForm  // src: RTTI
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
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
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
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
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
	virtual void Unk2A();
	virtual void Unk2B();
	virtual void Unk2C();
	virtual void Unk2D();
	virtual void Unk2E();
	virtual void Unk2F();
	virtual void Unk30();
	virtual void Unk31();
	virtual void Unk32();
	virtual void Unk33();
	virtual void Unk34();
	virtual void Unk35();
	virtual void Unk36();
	virtual void Unk37();
	virtual void Unk38();
	virtual uint32_t GetFullNameLength();   // slot 57
	virtual const char* GetFullName();      // slot 58

	uint64_t unk08;   // 08
	uint32_t unk10;   // 10
	uint32_t formID;  // 14
};

const char* FUN_1401599b0(TESForm* a_form);  // editor name

struct ConsoleLog
{
	void FUN_141262e90(const char* a_format, ...);
};

extern ConsoleLog* DAT_1458e0ae0;

struct IndexSource
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint32_t index;  // 20
};

struct PrintFormOnce
{
	void FUN_140534550();

	bool* printed;         // 00
	IndexSource* source;   // 08
	TESForm** form;        // 10
};

void PrintFormOnce::FUN_140534550()
{
	if (*printed)
		return;
	*printed = true;
	const char* name;
	if ((*form)->GetFullNameLength())
		name = (*form)->GetFullName();
	else
		name = FUN_1401599b0(*form);
	DAT_1458e0ae0->FUN_141262e90("%u - %s (%08X)", source->index, name, (*form)->formID);
}
}   // namespace f4m_140534550

// @f4 0x1405345e0
namespace f4m_1405345e0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

extern unsigned __int64 DAT_1458e0ae0;
extern char DAT_142c9c490[];
void FUN_140534550(unsigned __int64);
void FUN_141262e90(unsigned __int64, void*);

void FUN_1405345e0(Object* apThis)
{
	FUN_140534550(apThis->u0);
	FUN_141262e90(DAT_1458e0ae0, DAT_142c9c490);
}
}   // namespace f4m_1405345e0

// @f4 0x140534610
namespace f4m_140534610 {
void FUN_141262e90(void*, const char*, ...);

extern void* DAT_1458e0ae0;

struct ObjectBase
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual const char* unknown1d0();
};

struct Object : ObjectBase
{
    uint8_t unknown008[0x28];
    float value;
};

int FUN_140534610(Object* object)
{
    if (object != nullptr)
    {
        void* logger = DAT_1458e0ae0;
        FUN_141262e90(logger, "%s = %0.4f", object->unknown1d0(), (double)object->value);
    }
    return 1;
}
}   // namespace f4m_140534610

// @f4 0x1405346c0
namespace f4m_1405346c0 {
extern const char DAT_142c9a4a0[];
extern const char DAT_142c9a4a4[];

class ConsoleLog { public: void PrintLine(const char* a_fmt, ...); };
extern ConsoleLog* DAT_1458e0ae0;

class TESForm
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
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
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
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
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
	virtual void Unk2A();
	virtual void Unk2B();
	virtual void Unk2C();
	virtual void Unk2D();
	virtual void Unk2E();
	virtual void Unk2F();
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
	virtual const char* GetFullName() const;  // 1D0
};

class TESQuest : public TESForm
{
public:
	uint32_t GetCurrentStage();
	uint8_t unk08[0xf4 - 0x08];
	uint16_t flags;  // F4
	uint8_t unkF6[0x2d0 - 0xf6];
	void* unk2D0;
	bool IsStarted() const { return (flags & 1) != 0; }
	bool IsStopping() const { return ((flags >> 7) & 1) != 0; }
	bool IsRunning() const { return IsStarted() && !IsStopping() && !unk2D0; }
};

namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

BSContainer::ForEachResult FUN_1405346c0(TESForm* apForm)
{
	TESQuest* quest = static_cast<TESQuest*>(apForm);
	if (quest)
	{
		uint32_t running = quest->IsRunning();
		ConsoleLog* log = DAT_1458e0ae0;
		log->PrintLine("%s (%s) -- Stage %u", quest->GetFullName(), running ? DAT_142c9a4a0 : DAT_142c9a4a4, quest->GetCurrentStage());
	}
	return BSContainer::kContinue;
}
}   // namespace f4m_1405346c0

// @f4 0x140534780
namespace f4m_140534780 {
struct BSShaderMaterial_140534780;
struct BSShaderProperty_140534780;
struct NiAVObject_140534780;
struct NiObjectNET_140534780;
struct BSFixedString_140534780;
struct ConsoleLog_140534780;

extern ConsoleLog_140534780* DAT_1458e0ae0;
extern BSShaderMaterial_140534780 DAT_1467218f8;
extern const char DAT_142c9c8d0[];

bool FUN_141b42020(const BSFixedString_140534780& name, const char* text);
const char* FUN_141b41fe0(const BSFixedString_140534780& name);
void FUN_141262e90(ConsoleLog_140534780* console, const char* format, const char* name);
void FUN_1427bc560(BSShaderProperty_140534780* property, BSShaderMaterial_140534780* material, bool update);
void FUN_1427bc3e0(BSShaderProperty_140534780* property, uint32_t flag, bool enable);
void FUN_1427bc4c0(BSShaderProperty_140534780* property);

struct BSFixedString_140534780 {
    const char* text;
};

struct RefCounted_140534780 {
    virtual void unk00_140534780();
    virtual void Release_140534780();

    long refCount;
};

struct BSShaderMaterial_140534780 {
    void* unk00;
    BSShaderMaterial_140534780* next;
    uint8_t unk10[0x58];
    RefCounted_140534780* map;
    uint8_t unk70[0x08];
    RefCounted_140534780* normals;
    uint8_t unk80[0x30];
    float scale;
};

struct BSShaderProperty_140534780 {
    virtual void unk00_140534780();
    virtual void unk08_140534780();
    virtual BSShaderMaterial_140534780* GetMaterial_140534780();

    uint8_t unk08data[0x50];
    BSShaderMaterial_140534780* material;
};

struct SubObjectList_140534780 {
    uint8_t unk00[0x128];
    BSShaderProperty_140534780** entries;
    uint8_t unk130[0x02];
    uint16_t count;
};

struct TESForm_140534780 {
    uint8_t unk00[0x10];
    BSFixedString_140534780 name;
    uint8_t unk18[0x120];
    BSShaderProperty_140534780* shader;
};

struct NiObjectNET_140534780 {
    virtual void unk00_140534780();
    virtual void unk08_140534780();
    virtual void unk10_140534780();
    virtual void unk18_140534780();
    virtual SubObjectList_140534780* GetSubObjectList_140534780();
    virtual void unk28_140534780();
    virtual void unk30_140534780();
    virtual void unk38_140534780();
    virtual void unk40_140534780();
    virtual void unk48_140534780();
    virtual TESForm_140534780* GetForm_140534780();

    uint64_t unk08data;
    BSFixedString_140534780 name;
};

struct NiAVObject_140534780 : NiObjectNET_140534780 {
};

// src: PC_PDB_2019 0x140534780
void FUN_140534780(NiAVObject_140534780* apObj, const char* apSubObjectName,
                   RefCounted_140534780* apMap, RefCounted_140534780* apNormals, float afScale)
{
    if (!apObj->GetForm_140534780())
        goto fallback_140534780;

    if (apSubObjectName && !FUN_141b42020(apObj->name, apSubObjectName))
        goto fallback_140534780;

    TESForm_140534780* form;
    form = apObj->GetForm_140534780();

    BSShaderProperty_140534780* shader;
    shader = form->shader;

    if (shader)
    {
        bool found;
        BSShaderMaterial_140534780* node;
        found = false;
        node = shader->GetMaterial_140534780();
        while (node)
        {
            if (node == &DAT_1467218f8)
            {
                found = true;
                break;
            }
            node = node->next;
        }

        BSShaderProperty_140534780* property;
        property = found ? shader : 0;

        if (!property)
            return;

        const char* formName;
        formName = FUN_141b41fe0(form->name);
        FUN_141262e90(DAT_1458e0ae0, DAT_142c9c8d0, formName);
        FUN_1427bc560(property, property->material, true);
        FUN_1427bc3e0(property, 7, true);

        BSShaderMaterial_140534780* material;
        material = property->material;
        RefCounted_140534780* previousMap;
        previousMap = material->map;
        if (previousMap != apMap)
        {
            if (apMap)
                _InterlockedIncrement(&apMap->refCount);
            material->map = apMap;
            if (previousMap)
            {
                long remaining;
                remaining = _InterlockedDecrement(&previousMap->refCount);
                if (remaining == 0)
                    previousMap->Release_140534780();
            }
        }

        material = property->material;
        RefCounted_140534780* previousNormals;
        previousNormals = material->normals;
        if (previousNormals != apNormals)
        {
            if (apNormals)
                _InterlockedIncrement(&apNormals->refCount);
            material->normals = apNormals;
            if (previousNormals)
            {
                long remaining;
                remaining = _InterlockedDecrement(&previousNormals->refCount);
                if (remaining == 0)
                    previousNormals->Release_140534780();
            }
        }

        property->material->scale = afScale;
        return FUN_1427bc4c0(property);
    }

    return;

fallback_140534780:
    SubObjectList_140534780* list;
    list = apObj->GetSubObjectList_140534780();
    if (!list)
        return;

    list = apObj->GetSubObjectList_140534780();
    for (uint32_t index = 0; index < list->count; ++index)
        FUN_140534780((NiAVObject_140534780 *)(list->entries[index]), apSubObjectName, apMap, apNormals, afScale);
}
}   // namespace f4m_140534780

// @f4 0x140534980
namespace f4m_140534980 {
extern uint64_t DAT_1459da1d8;
extern char DAT_142c49db8[];

struct Pad8 {
    uint64_t pad;
};

struct ArrayFull : public Pad8, public BSTArrayHeapAllocator, public BSTArrayBase {
};

struct Owner {
    ArrayFull* array;
};

struct Item {
    uint8_t pad0[0x10];
    uint64_t key;
};

struct RawFunctor {
    void* vtable;
    void* allocator;
};

uint64_t* FUN_140534980(Owner* owner, Item* item)
{
    uint64_t* result = 0;
    if (item->key == DAT_1459da1d8) {
        ArrayFull* arr = owner->array;
        uint32_t cap = arr->capacity;
        RawFunctor functor;
        functor.vtable = (void*)DAT_142c49db8;
        functor.allocator = (void*)arr;
        uint32_t index = arr->AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, cap, 8);
        if (index != 0xFFFFFFFF) {
            uint64_t* slot = (uint64_t*)((uint8_t*)arr->data + (uint64_t)index * 8);
            if (slot) {
                *slot = (uint64_t)item;
            }
        }
    }
    return result;
}
}   // namespace f4m_140534980

// @f4 0x140534a10
namespace f4m_140534a10 {
extern "C" {
extern const float DAT_142c48d60;
extern unsigned char DAT_1436d89f0[];
extern unsigned char DAT_1436f1260[];
extern unsigned char DAT_143848810[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern unsigned char DAT_1459da1d8[];
extern unsigned char DAT_145c08da0[];

__int64 FUN_142936c62(__int64, int, __int64, __int64, int);
void FUN_141b0f450(unsigned char*, unsigned*);
void* FUN_141b0efd0(unsigned char*, unsigned __int64, unsigned int, bool);
void* FUN_141b98920(void*, unsigned int);
void FUN_141b97810(void*, void*);
void FUN_141ce1f20(void*, void*);
void FUN_141ce2000(void*, float, const void*, const void*, const void*, unsigned int);
void FUN_141ce3de0(void*);
void FUN_141ce1f70(void*);
void FUN_141ba3be0(void*, void*);
void* FUN_1427d2570(void*);
bool FUN_1427d26b0(void*, unsigned int);
}

struct VisitorState
{
	void** vtbl;
	__int64 unk08;
	__int64 unk10;
	__int64 unk18;
	__int64 unk20;
	void* object;
};

struct PointLightData
{
	__int64 unk00;
	__int64 unk08;
	__int64 unk10;
	__int64 unk18;
	__int64 unk20;
	void* component;
	__int64 unk30;
	__int64 unk38;
	__int64 unk40;
	__int64 unk48;
	__int64 unk50;
	__int64 unk58;
	float translateX;
	float translateY;
	float translateZ;
	unsigned int unk6c;
	unsigned int unk70;
	unsigned int unk74;
	unsigned int unk78;
	unsigned int unk7c;
	unsigned int unk80;
	unsigned int unk84;
	unsigned int unk88;
	unsigned int unk8c;
	unsigned int unk90;
	unsigned int unk94;
	unsigned int unk98;
	unsigned int unk9c;
	unsigned int unka0;
	unsigned int unka4;
	unsigned int unka8;
	float brightness;
	unsigned int unkb0;
	unsigned int unkb4;
	unsigned int unkb8;
	unsigned int unkbc;
	unsigned int unkc0;
	unsigned int unkc4;
	unsigned int unkc8;
	unsigned int unkcc;
	unsigned int unkd0;
	unsigned int unkd4;
	unsigned int unkd8;
	unsigned int unkdc;
	unsigned int unke0;
	unsigned int unke4;
	unsigned int unke8;
	unsigned int unkec;
	unsigned int unkf0;
	unsigned int unkf4;
	unsigned int unkf8;
	unsigned int unkfc;
	unsigned int unk100;
	unsigned int unk104;
	unsigned int unk108;
	unsigned int unk10c;
	unsigned int unk110;
	unsigned int unk114;
	unsigned int unk118;
	unsigned int unk11c;
	unsigned int unk120;
	unsigned int unk124;
	unsigned int unk128;
	float colorRed;
	float colorGreen;
	float colorBlue;
	float intensity;
};

struct NiColorA
{
	float r;
	float g;
	float b;
	float a;
};

struct NiUpdateData
{
	float fTime;
	unsigned int pad04;
	void* pCamera;
	__int64 unk10;
	unsigned int unk18;
};

struct GeometryConstructor
{
	__int64 unk00;
	__int64 unk08;
	__int64 unk10;
	__int64 unk18;
	__int64 unk20;
	__int64 unk28;
	__int64 unk30;
	__int64 unk38;
	__int64 unk40;
	__int64 unk48;
	__int64 unk50;
	__int64 unk58;
};

struct NodeData
{
	__int64 unk00;
	__int64 unk08;
	__int64 unk10;
	__int64 unk18;
	__int64 unk20;
	__int64 unk28;
	__int64 unk30;
	__int64 unk38;
	__int64 unk40;
	__int64 unk48;
	__int64 unk50;
	__int64 unk58;
	float translateX;
	float translateY;
	float translateZ;
};

__int64 FUN_140534a10(void* apObj, VisitorState* state)
{
	if (((__int64 (__fastcall *)(VisitorState*))state->vtbl[0x14])(state) != 0)
	{
		__int64 zero = 0;
		PointLightData* light = (PointLightData*)FUN_142936c62((__int64)state, 0, (__int64)DAT_1436d89f0, (__int64)DAT_1436f1260, (int)zero);
		if (light != nullptr)
		{
			NiColorA color;
			NiUpdateData upd;
			GeometryConstructor constructor;

			color.r = light->colorRed;
			color.g = light->colorGreen;
			color.b = light->colorBlue;
			color.a = DAT_142c48d60;
			float radius = light->intensity * light->brightness;

			if (DAT_1438cce00 != 2)
				FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

			void* raw = FUN_141b0efd0(DAT_1438cc980, 0x140u, 0x10u, true);
			NodeData* node;
			if (raw != nullptr)
				node = (NodeData*)FUN_141b98920(raw, 0);
			else
				node = (NodeData*)zero;

			FUN_141b97810(node, DAT_1459da1d8);
			node->translateX = light->translateX;
			node->translateY = light->translateY;
			node->translateZ = light->translateZ;

			void* component = light->component;
			void** componentVtbl = *(void***)component;
			((void (__fastcall *)(void*, NodeData*, bool))componentVtbl[0x3a])(component, node, true);

			FUN_141ce1f20(&constructor, node);
			FUN_141ce2000(&constructor, radius, DAT_145c08da0, &color, DAT_143848810, (unsigned int)zero);
			FUN_141ce3de0(&constructor);
			upd.pCamera = (void*)zero;
			upd.unk10 = zero;
			upd.unk18 = (unsigned int)zero;
			upd.fTime = 0.0f;
			FUN_141ba3be0(node, &upd);
			FUN_141ce1f70(&constructor);
		}
	}

	void* object = state->object;
	if (object != nullptr)
	{
		for (;;)
		{
			void* fadeNode;
			do
			{
				fadeNode = FUN_1427d2570(object);
			} while (fadeNode == nullptr);
			FUN_1427d26b0(fadeNode, 0xFFFFFFFFu);
		}
	}
	return 0;
}
}   // namespace f4m_140534a10

// @f4 0x140534c30
namespace f4m_140534c30 {
struct Console;
struct InternedString;

struct DebugEntry
{
    std::aligned_storage<0x4c, 4>::type entryHeader;
    bool enabled;
    std::aligned_storage<0x1b8, 8>::type entryDetails;
    const InternedString* name;
};

extern Console* DAT_1458e0ae0;

const char* FUN_141b41fe0(const InternedString* const* string);
void FUN_141262e90(Console* console, const char* format, ...);

void FUN_140534c30(void* context, const DebugEntry* entry)
{
    const bool enabled = entry->enabled;
    const char* name = FUN_141b41fe0(&entry->name);
    return FUN_141262e90(DAT_1458e0ae0, "   %s %s", name, enabled ? ": ENABLED" : "");
}
}   // namespace f4m_140534c30

// @f4 0x140534c80
namespace f4m_140534c80 {
// The in-game console's message log.
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton

// src: modding community (BSFixedString: a pointer to a pooled string entry)
class BSFixedString {
public:
    const char* FUN_141b41fe0() const;  // c_str: the entry's text, or null when empty

    void* data;
};

// src: reasoned name. An entry with an enabled flag at +0x4c and a name at +0x208, listed on the console.
class NamedToggleEntry {
public:
    void FUN_140534c80() const;

    char unk00[0x4c];
    bool enabled;  // 4c
    char unk4d[0x208 - 0x4d];
    BSFixedString name;  // 208
};

// Prints the entry's name, marked when it is enabled.
void NamedToggleEntry::FUN_140534c80() const
{
    bool isEnabled = enabled;
    const char* text = name.FUN_141b41fe0();
    DAT_1458e0ae0->FUN_141262e90("   %s %s", text, isEnabled ? ": ENABLED" : "");
}
}   // namespace f4m_140534c80

// @f4 0x140534d00
namespace f4m_140534d00 {
extern "C" void* FUN_140053f30(void* self, void* a);
extern "C" void FUN_141262e90(void* self, const char* fmt, ...);
extern "C" void* DAT_1458e0ae0;

struct Cls_140534d00 {
    void* unk00;
    uint8_t* unk08;
};

extern "C" void FUN_140534d00(Cls_140534d00* self, void* a, void* b)
{
    if (a == nullptr) {
        return;
    }
    void* rbx = a;
    void* rsi = b;
    void* r = FUN_140053f30(rbx, self->unk00);
    if (r != nullptr) {
        if (*self->unk08 == 0) {
            FUN_141262e90(DAT_1458e0ae0, "----EXTERIOR CELLS--------------------");
            *self->unk08 = 1;
        }
        if (rsi != nullptr) {
            FUN_141262e90(DAT_1458e0ae0, "%s CELL: %s'", rsi, rbx);
            return;
        }
        FUN_141262e90(DAT_1458e0ae0, "CELL: %s'", rbx);
    }
}
}   // namespace f4m_140534d00

// @f4 0x140534dd0
namespace f4m_140534dd0 {
struct NamedObject_140534dd0 {
    void* vtable;
    uint64_t unk08;
    BSFixedString name;
};

struct NameSearchFunctor_140534dd0 {
    const char* text;
    NamedObject_140534dd0** result;

    // Returns true while no match has been recorded so iteration continues.
    bool operator()(NamedObject_140534dd0*& candidate);
};

const char* FUN_141b41fe0(const BSFixedString* str);
const char* FUN_140053f30(const char* text, const char* substring);

bool NameSearchFunctor_140534dd0::operator()(NamedObject_140534dd0*& candidate) // src: reasoned
{
    if (FUN_140053f30(FUN_141b41fe0(&candidate->name), this->text)) {
        *this->result = candidate;
    }
    return *this->result == nullptr;
}
}   // namespace f4m_140534dd0

// @f4 0x140534ee0
namespace f4m_140534ee0 {
extern uint8_t DAT_1438c5200;
extern uint8_t DAT_1459da132;
extern void* DAT_146721b70;
extern void* DAT_145aa4288;
extern void* DAT_145a544d0;
extern int DAT_146721c1c;

void* FUN_1400f7a80(void* object);
void* FUN_140493070(void* object, int index);

struct Object_140534ee0 {
    uint8_t unk00[0x226];
    uint8_t flag;
};

struct Vtbl_140534ee0 {
    uint8_t unk00[0x168];
    void (*unk168)(void* self, uint8_t flag);
};

void FUN_140534ee0(int value)
{
    uint8_t enabled = value != 0;
    DAT_1459da132 = enabled;

    if (DAT_1438c5200 != 0)
        DAT_1438c5200 = !enabled;

    if (DAT_146721b70 != 0)
        ((Object_140534ee0*)DAT_146721b70)->flag = enabled;

    if (FUN_1400f7a80(DAT_145aa4288) != 0)
    {
        void* found = FUN_140493070(FUN_1400f7a80(DAT_145aa4288), 0);
        if (found != 0 && DAT_145a544d0 != 0)
        {
            Vtbl_140534ee0* vtbl = *(Vtbl_140534ee0**)DAT_145a544d0;
            vtbl->unk168(DAT_145a544d0, DAT_1459da132);
        }
    }

    DAT_146721c1c = value;
}
}   // namespace f4m_140534ee0

// @f4 0x140534f90
#pragma push_macro("VPAD1")
#pragma push_macro("VPAD20")
#pragma push_macro("VPAD5")
namespace f4m_140534f90 {
#define VPAD1(n) virtual void vp##n()
#define VPAD5(n) VPAD1(n##_0); VPAD1(n##_1); VPAD1(n##_2); VPAD1(n##_3); VPAD1(n##_4)
#define VPAD20(n) VPAD5(n##a); VPAD5(n##b); VPAD5(n##c); VPAD5(n##d)

struct InnerV168 {
    VPAD20(0); VPAD20(1); VPAD5(2);
    virtual void v168(bool b); // 45 = 0x168 / 8
};

struct FormV460 {
    VPAD20(0); VPAD20(1); VPAD20(2); VPAD20(3); VPAD20(4); VPAD20(5); VPAD20(6);
    virtual InnerV168* v460(); // 140 = 0x460 / 8
    uint8_t unk08[0x1a - 0x08];
    uint8_t type1a;
};

struct FlagObj {
    uint8_t flag00;
};

uint32_t call_v460_v168(FlagObj* self, FormV460* a2) {
    if (a2) {
        FormV460* casted = (a2->type1a == 0x41) ? a2 : nullptr;
        if (casted && a2->v460()) {
            a2->v460()->v168(self->flag00 == 0);
        }
    }
    return 1;
}
}   // namespace f4m_140534f90
#pragma pop_macro("VPAD1")
#pragma pop_macro("VPAD20")
#pragma pop_macro("VPAD5")
