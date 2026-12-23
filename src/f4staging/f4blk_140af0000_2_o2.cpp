// src/f4staging/f4blk_140af0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include "BSTArray.h"
#include "BSTArray_inst.h"

// @f4 0x140af2080
namespace f4m_140af2080 {
// Scaleform-style value: object interface, type tag, payload.
struct GValue;

struct GObjectInterface
{
	void FUN_1420b9c80(GValue* a_value, void* a_data);
};

struct GValue
{
	GObjectInterface* m_objectInterface;
	unsigned int m_type;
	unsigned int m_pad0C;
	union
	{
		double m_number;
		void* m_data;
	};

	bool IsManaged() const { return (m_type >> 6) & 1; }
};

struct FixedString
{
	const char* m_data;

	FixedString* FUN_141b42740(const char* a_text);
	void FUN_141b427e0();
};


struct GameForm
{
	void* m_vtable;
	unsigned long long m_unk08;
	unsigned int m_unk10;
	unsigned short m_unk14;
	unsigned short m_unk16;
	unsigned short m_unk18;
	unsigned char m_formType;
};

const char* FUN_14069f7f0(GameForm* a_form);
void FUN_140af17c0(void* a_root, void* a_movie, FixedString* a_name, GValue* a_value, float a_a, float a_b, float a_c);

struct NumberSetter
{
	GValue* m_value;
	void* m_root;
	void* m_movie;

	int FUN_140af2080(GameForm* a_form, int a_number);
};

int NumberSetter::FUN_140af2080(GameForm* a_form, int a_number)
{
	if (a_form && a_form->m_formType == 0x62)
	{
		const char* name = FUN_14069f7f0(a_form);
		if (name && *name)
		{
			GValue* value = m_value;
			if (value->IsManaged())
			{
				value->m_objectInterface->FUN_1420b9c80(value, value->m_data);
				value->m_objectInterface = 0;
			}
			value->m_type = 5;
			value->m_number = a_number;
			FixedString str;
			FUN_140af17c0(m_root, m_movie, str.FUN_141b42740(FUN_14069f7f0(a_form)), m_value, 0.0f, FLT_MAX, FLT_MAX);
			str.FUN_141b427e0();
		}
	}
	return 1;
}
}   // namespace f4m_140af2080

// @f4 0x140af2190
namespace f4m_140af2190 {
namespace BSContainer
{
enum ForEachResult
{
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}

class EffectItem;

template <class T, class A>
T* begin(BSTArray<T, A>& arArray)
{
    return arArray.size == 0 ? 0 : (T*)arArray.data;
}

template <class T, class A>
T* end(BSTArray<T, A>& arArray)
{
    return arArray.size == 0 ? 0 : (T*)arArray.data + arArray.size;
}

class EnchantmentItem
{
public:
    unsigned char unk00[0x98];
    BSTArray<EffectItem*, BSTArrayHeapAllocator> listOfEffects;  // 0x98
};

// The per-effect visitor; it carries the outer visitor's captures.
struct EffectVisitor
{
    BSContainer::ForEachResult FUN_140af2a80(EffectItem* apEffect) const;

    void* pCapture0;  // 0x00
    void* pCapture1;  // 0x08
    void* pCapture2;  // 0x10
};

// Visits every effect of an enchantment with EffectVisitor.
struct EnchantmentVisitor
{
    BSContainer::ForEachResult FUN_140af2190(EnchantmentItem* apEnch) const;

    void* pCapture0;  // 0x00
    void* pCapture1;  // 0x08
    void* pCapture2;  // 0x10
};

// src: PC_PDB_2019 0x140af2190
BSContainer::ForEachResult EnchantmentVisitor::FUN_140af2190(EnchantmentItem* apEnch) const
{
    if (apEnch)
    {
        const EffectVisitor visitor = { pCapture0, pCapture1, pCapture2 };
        for (EffectItem* pEffect : apEnch->listOfEffects)
        {
            if (visitor.FUN_140af2a80(pEffect) != BSContainer::FER_CONTINUE)
                break;
        }
    }
    return BSContainer::FER_CONTINUE;
}
}   // namespace f4m_140af2190

// @f4 0x140af2240
namespace f4m_140af2240 {
// src: PC_PDB_2019 0x140af2240

struct ObjectInterface_140af2240;

union ValuePayload_140af2240
{
    void* object;
    uint32_t number;
    bool flag;
    uint64_t reserved[2];
};

struct Value_140af2240
{
    Value_140af2240() {}
    Value_140af2240(void* value) { payload.object = value; interface = 0; flags = 6; }
    Value_140af2240(uint32_t value) { interface = 0; flags = 4; payload.number = value; }
    Value_140af2240(bool value) { payload.flag = value; interface = 0; flags = 2; }

    ObjectInterface_140af2240* interface;   
    uint32_t flags;                          
    uint32_t unk0c;                          
    ValuePayload_140af2240 payload;          
};

struct Wrapper_140af2240
{
    ObjectInterface_140af2240* interface;   
    uint32_t unk08;                          
    uint32_t unk0c;                          
    void* object;                            
};

struct Context_140af2240
{
    Wrapper_140af2240* source;              
    Wrapper_140af2240* target;              
};

struct SubObject_140af2240
{
    virtual void unk00() {}                 
    virtual void unk08() {}                 
    virtual void unk10() {}                 
    virtual void unk18() {}                 
    virtual void unk20() {}                 
    virtual void unk28() {}                 
    virtual void unk30() {}                 
    virtual void unk38() {}                 
    virtual void* unk40() { return 0; }     
};

struct BoundObject_140af2240
{
    uint8_t unk00[0x1a];                    
    uint8_t kind;                           
    uint8_t unk1b[0x4d];                    
    SubObject_140af2240 sub;                
};

struct FavoriteManager_140af2240;

extern FavoriteManager_140af2240* DAT_145a5fc90;

void FUN_1420ff480(ObjectInterface_140af2240* iface, Value_140af2240* out, uint32_t a3, uint32_t a4, uint32_t a5);
bool FUN_1420d05e0(ObjectInterface_140af2240* iface, void* object, const char* name, const Value_140af2240& value, bool flag);
void FUN_1420b9c80(ObjectInterface_140af2240* iface, Value_140af2240* value, void* object);
bool FUN_141270710(FavoriteManager_140af2240* manager, const BoundObject_140af2240* object);
bool FUN_1420c2970(ObjectInterface_140af2240* iface, void* object, const Value_140af2240& value);

static inline bool IsObjectType_140af2240(const Value_140af2240& value)
{
    return (value.flags & 0x8f) == 0xa;
}

static inline void ReleaseValue_140af2240(Value_140af2240& value)
{
    if ((uint8_t)(value.flags >> 6) & 1)
        FUN_1420b9c80(value.interface, &value, value.payload.object);
}

int FUN_140af2240(Context_140af2240* context, BoundObject_140af2240* bound, uint32_t count)
{
    BoundObject_140af2240* object = (bound != 0 && bound->kind == 8) ? bound : 0;

    Value_140af2240 value;
    value.interface = 0;
    value.flags = 0;
    FUN_1420ff480(context->source->interface, &value, 0, 0, 0);

    {
        Value_140af2240 text(object->sub.unk40());
        FUN_1420d05e0(value.interface, value.payload.object, "text", text, IsObjectType_140af2240(value));
        ReleaseValue_140af2240(text);
    }
    {
        Value_140af2240 number(count);
        FUN_1420d05e0(value.interface, value.payload.object, "count", number, IsObjectType_140af2240(value));
        ReleaseValue_140af2240(number);
    }
    {
        Value_140af2240 tagged(FUN_141270710(DAT_145a5fc90, object));
        FUN_1420d05e0(value.interface, value.payload.object, "taggedForSearch", tagged, IsObjectType_140af2240(value));
        ReleaseValue_140af2240(tagged);
    }

    FUN_1420c2970(context->target->interface, context->target->object, value);
    ReleaseValue_140af2240(value);
    return 1;
}
}   // namespace f4m_140af2240

// @f4 0x140af2430
namespace f4m_140af2430 {
struct FixedString_140af2430
{
    const char* data;                     
};

struct BStringT_140af2430
{
    char* data;                           
    uint16_t length;                      
    uint16_t unk0a;                       
    uint32_t unk0c;                       
};

union PropertyData_140af2430
{
    uint64_t integer;
    double floating;
    void* pointer;
    uint8_t byte;
    struct PropertyDataPair_140af2430 { uint64_t low; uint64_t high; } pair;
};

struct PropertyValue_140af2430
{
    void* unk00;                          
    uint32_t type;                        
    uint32_t unk0c;                       
    PropertyData_140af2430 data;          
};

struct Source_140af2430
{
    void* unk00;                          
    uint32_t flags;                       
    uint32_t unk0c;                       
    void* unk10;                          
};

struct Context_140af2430
{
    uint8_t* flag;                        
    Source_140af2430* source08;           
    Source_140af2430* source10;           
    void** item18;                        
    Source_140af2430* source20;           
};

struct TESCondition_140af2430
{
    uint8_t unk00;                        
};

struct EffectSetting_140af2430
{
    uint64_t unk00;                       
    uint64_t unk08;                       
    uint64_t unk10;                       
    uint64_t unk18;                       
    uint64_t unk20;                       
    uint64_t unk28;                       
    uint64_t unk30;                       
    uint64_t unk38;                       
    uint64_t unk40;                       
    uint64_t unk48;                       
    uint64_t unk50;                       
    uint64_t unk58;                       
    uint64_t unk60;                       
    uint64_t unk68;                       
    uint32_t flags;                       
    uint64_t unk74;                       
    uint64_t unk7c;                       
    uint64_t unk84;                       
    uint64_t unk8c;                       
    uint64_t unk94;                       
    uint64_t unk9c;                       
    uint64_t unka4;                       
    uint64_t unkac;                       
    uint64_t unkb4;                       
    uint64_t unkbc;                       
    uint64_t unkc4;                       
    uint32_t unkD0;                       
    uint32_t unkD4;                       
    void* actorValue;                     
};

struct EffectItem_140af2430
{
    void* unk00;                          
    void* unk08;                          
    EffectSetting_140af2430* setting;     
    void* unk18;                          
    TESCondition_140af2430 condition;     
};

struct ActorValue_140af2430
{
    uint64_t unk00;                       
    uint64_t unk08;                       
    uint64_t unk10;                       
    uint64_t unk18;                       
    uint64_t unk20;                       
    uint64_t unk28;                       
    uint64_t unk30;                       
    uint64_t unk38;                       
    uint64_t unk40;                       
    uint64_t unk48;                       
    uint64_t unk50;                       
    uint64_t unk58;                       
    uint64_t unk60;                       
    uint64_t unk68;                       
    uint64_t unk70;                       
    uint64_t unk78;                       
    uint64_t unk80;                       
    uint64_t unk88;                       
    uint64_t unk90;                       
    uint64_t unk98;                       
    uint64_t unka0;                       
    uint64_t unka8;                       
    uint64_t unkb0;                       
    uint64_t unkb8;                       
    uint64_t unkc0;                       
    uint64_t unkc8;                       
    void* unkD0;                          
};

extern void* DAT_145aa4388;
extern char DAT_142c4bb83[];
extern uint32_t DAT_1458d0688;
extern FixedString_140af2430 DAT_1458d0680;
extern uint8_t DAT_142b543f0;
extern FixedString_140af2430 DAT_145a69478;
extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

bool FUN_14072af80(const TESCondition_140af2430* condition, void* a, void* b);
bool FUN_140070090(EffectSetting_140af2430* setting, void* a, void* b);
void FUN_1420ff480(void* obj, Source_140af2430* source, int a, int b, int c);
void FUN_140bc4c60(void* item, EffectItem_140af2430* effect, float& value, float& duration);
FixedString_140af2430* FUN_141b426a0(FixedString_140af2430* str);
void FUN_140c0ce10(const EffectItem_140af2430* effect, BStringT_140af2430& out);
FixedString_140af2430* FUN_141b42740(FixedString_140af2430* str, const char* text);
void FUN_141b428c0(FixedString_140af2430* dest, const FixedString_140af2430* src);
void FUN_141b427e0(FixedString_140af2430* str);
ActorValue_140af2430* FUN_14006b1f0();
void** FUN_1400b3a20();
void FUN_14006d480(EffectItem_140af2430* effect, BStringT_140af2430& out, const char* a, const char* b, float value, float duration);
uint64_t FUN_141b42900(FixedString_140af2430* str);
const char* FUN_141b41fe0(const FixedString_140af2430* str);
void FUN_1420d05e0(void* obj, void* data, const char* key, PropertyValue_140af2430* value, bool flag);
void FUN_1420b9c80(void* ptr, PropertyValue_140af2430* value, uint64_t data);
void FUN_142936bcc(void* callback);
void FUN_1420c2970(void* obj, void* data, Source_140af2430* source);
void FUN_141b0f450(uint64_t* allocator, int* state);
void FUN_141b0f2e0(uint64_t* allocator, void* ptr, int freeFlag);

static inline void ClearBString_140af2430(BStringT_140af2430& str)
{
    str.data = 0;
    str.length = 0;
    str.unk0a = 0;
}

static inline void ReplaceString_140af2430(FixedString_140af2430* dest, const char* text)
{
    FixedString_140af2430 storage;
    FixedString_140af2430* temp = FUN_141b42740(&storage, text);
    FUN_141b428c0(dest, temp);
    FUN_141b427e0(&storage);
}

static inline void EmitProperty_140af2430(Source_140af2430* source, PropertyValue_140af2430* value, const char* key)
{
    FUN_1420d05e0(source->unk00, source->unk10, key, value, (source->flags & 0x8f) == 0xa);
    const uint8_t propertyFlags = static_cast<uint8_t>(value->type >> 6);
    if ((propertyFlags & 1) != 0)
        FUN_1420b9c80(value->unk00, value, value->data.integer);
}

static inline void ReleaseBString_140af2430(BStringT_140af2430& str)
{
    char* data = str.data;
    if (data != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, data, 0);
        str.data = 0;
    }
}

int FUN_140af2430(Context_140af2430* context, EffectItem_140af2430* effect)
{
    if ((static_cast<uint8_t>(effect->setting->flags >> 15) & 1) != 0)
        return true;

    if (*context->flag == 0)
    {
        if (!FUN_14072af80(&effect->condition, DAT_145aa4388, DAT_145aa4388))
            return true;
        if (!FUN_140070090(effect->setting, DAT_145aa4388, DAT_145aa4388))
            return true;
    }

    FUN_1420ff480(context->source08->unk00, context->source10, 0, 0, 0);

    float value = 0.0f;
    float duration = 0.0f;
    FUN_140bc4c60(*context->item18, effect, value, duration);

    FixedString_140af2430 name;
    FUN_141b426a0(&name);

    BStringT_140af2430 abbrev;
    ClearBString_140af2430(abbrev);

    BStringT_140af2430 display;
    ClearBString_140af2430(display);


    bool showAsPercent;
    bool isSpecial = true;
    bool percentFlag = false;

    if (effect->setting->unkD0 == 0 &&
        duration > 0.0f &&
        (static_cast<uint8_t>(effect->setting->flags >> 1) & 1) == 0)
        showAsPercent = isSpecial;
    else
        showAsPercent = false;

    FUN_140c0ce10(effect, abbrev);
    const char* fallback = DAT_142c4bb83;
    if (abbrev.length != 0)
        ReplaceString_140af2430(&name, abbrev.data != 0 ? abbrev.data : fallback);

    if (effect->setting->unkD0 == 0x1f)
    {
        isSpecial = false;
        percentFlag = true;
        showAsPercent = false;
    }
    else
    {
        void* actorValue = effect->setting->actorValue;
        ActorValue_140af2430* instance = FUN_14006b1f0();
        if (instance->unkD0 == actorValue)
        {
            percentFlag = true;
        }
        else
        {
            void** holder = FUN_1400b3a20();
            if (name.data == *holder)
            {
                FUN_14006d480(effect, display, fallback, fallback, value, duration);
                if (display.data != 0)
                {
                    const char first = display.data[0];
                    if ((unsigned char)first == '$' || first == '%')
                    {
                        percentFlag = first == '%';
                        ReplaceString_140af2430(&name, display.data + 1);
                    }
                }
            }
        }
    }

    if ((DAT_1458d0688 & 1) == 0)
    {
        DAT_1458d0688 |= 1;
        FUN_141b42740(&DAT_1458d0680, fallback);
        FUN_142936bcc(&DAT_142b543f0);
    }

    if (name.data != DAT_1458d0680.data)
    {
        PropertyValue_140af2430 prop;

        const uint64_t nameId = FUN_141b42900(&name);
        prop.unk00 = 0;
        prop.type = 6;
        prop.data.integer = nameId;
        EmitProperty_140af2430(context->source10, &prop, "text");

        prop.unk00 = 0;
        prop.type = 5;
        prop.data.floating = (double)value;
        EmitProperty_140af2430(context->source10, &prop, "value");

        if (isSpecial)
        {
            prop.unk00 = 0;
            prop.type = 5;
            prop.data.floating = (double)duration;
            EmitProperty_140af2430(context->source10, &prop, "duration");

            prop.unk00 = 0;
            prop.type = 2;
            prop.data.byte = showAsPercent;
            const char* key = FUN_141b41fe0(&DAT_145a69478);
            EmitProperty_140af2430(context->source10, &prop, key);
        }

        prop.unk00 = 0;
        prop.type = 2;
        prop.data.byte = percentFlag;
        EmitProperty_140af2430(context->source10, &prop, "showAsPercent");

        FUN_1420c2970(context->source20->unk00, context->source20->unk10, context->source10);
    }
    else
    {
        uint32_t length;
        if (display.length == 0xffff)
        {
            length = (uint32_t)strlen(display.data);
        }
        else
            length = display.length;

        if (length != 0)
        {
            if (display.data != 0)
                fallback = display.data;

            PropertyValue_140af2430 prop;

            prop.unk00 = 0;
            prop.type = 6;
            prop.data.pointer = (void*)fallback;
            EmitProperty_140af2430(context->source10, &prop, "text");

            prop.unk00 = 0;
            prop.type = 2;
            prop.data.byte = 1;
            EmitProperty_140af2430(context->source10, &prop, "showAsDescription");

            FUN_1420c2970(context->source20->unk00, context->source20->unk10, context->source10);
        }
    }

    ReleaseBString_140af2430(display);
    ReleaseBString_140af2430(abbrev);
    FUN_141b427e0(&name);
    return true;
}
}   // namespace f4m_140af2430

// @f4 0x140af29e0
namespace f4m_140af29e0 {
struct Entry;

struct EntryArray {
    Entry** data;
    uint32_t capacity;
    uint32_t pad0c;
    BSTArrayBase base;
};

struct EntryArrayRef {
    EntryArray* array;
};

uint32_t FUN_140af29e0(EntryArrayRef* ref, Entry* entry)
{
    EntryArray* array = ref->array;
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(reinterpret_cast<BSTArrayHeapAllocator*>(array));
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(Entry*));
    if (index != 0xFFFFFFFF) {
        Entry** slot = &array->data[index];
        if (slot)
            *slot = entry;
    }
    return 1;
}
}   // namespace f4m_140af29e0

// @f4 0x140af2a80
namespace f4m_140af2a80 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10;
    uint8_t pad18[0x8];
    unsigned char m20;
};

struct Object2
{
    uint8_t pad0[0x70];
    unsigned int m70;
    uint8_t pad74[0x64];
    void* md8;
};

struct Object3
{
    unsigned char m0;
};

struct Object4
{
    Object5* m0;
    void* m8;
    void* m10;
};

struct Object5
{
    void* m0;
    unsigned int m8;
    uint8_t padc[0x4];
    void* m10;
};

extern "C" {
extern float DAT_142c48d68;
extern void* DAT_145aa4388;
float FUN_14006d1d0(Object*);
unsigned char FUN_140070090(void*, void*, void*);
Object3* FUN_14069f7f0(void*);
unsigned char FUN_14072af80(void*, void*, void*);
void* FUN_140af17c0(void*, void*, void*, void*, float, float, float);
void* FUN_141b42740(void*, Object3*);
void* FUN_141b427e0(void*);
void* FUN_1420b9c80(void*, void*, void*);
}

int FUN_140af2a80(Object4* apArg1, Object* apArg2)
{
    unsigned int tmp;
    void* value19 = apArg2;
    if (apArg2->m10 != 0)
    {
        void* value18 = apArg2;
        if ((((uint8_t)(apArg2->m10->m70 >> 15) & 1)) == 0)
        {
            unsigned char result = FUN_14072af80(&apArg2->m20, DAT_145aa4388, DAT_145aa4388);
            void* value17 = apArg2;
            if (result != 0)
            {
                unsigned char result2 = FUN_140070090(apArg2->m10, DAT_145aa4388, DAT_145aa4388);
                void* value16 = apArg2;
                if (result2 != 0)
                {
                    void* value3 = apArg2->m10;
                    if (apArg2->m10 != 0)
                    {
                        value3 = apArg2->m10->md8;
                    }
                    float magnitude = FUN_14006d1d0(apArg2);
                    void* value15 = apArg2;
                    if (value3 != 0)
                    {
                        void* value14 = apArg2;
                        if (magnitude > 0.0f)
                        {
                            Object3* result4 = (Object3*)FUN_14069f7f0(value3);
                            void* value13 = apArg2;
                            if (result4 != 0 && result4->m0 != 0)
                            {
                                Object5* value8 = apArg1->m0;
                                if ((((uint8_t)(apArg1->m0->m8 >> 6) & 1)) != 0)
                                {
                                    Object5* value6 = apArg1->m0;
                                    FUN_1420b9c80(apArg1->m0->m0, apArg1->m0, apArg1->m0->m10);
                                    value6->m0 = 0;
                                    value8 = value6;
                                }
                                value8->m8 = 5;
                                (*(double*)&value8->m10) = (double)magnitude;
                                Object3* result6 = (Object3*)FUN_14069f7f0(value3);
                                void* result7 = FUN_141b42740(&tmp, result6);
                                FUN_140af17c0(apArg1->m8, apArg1->m10, result7, apArg1->m0, 0.0f, DAT_142c48d68, DAT_142c48d68);
                                FUN_141b427e0(&tmp);
                                value13 = value8;
                            }
                            value14 = value13;
                        }
                        value15 = value14;
                    }
                    value16 = value15;
                }
                value17 = value16;
            }
            value18 = value17;
        }
        value19 = value18;
    }
    return 1;
}
}   // namespace f4m_140af2a80

// @f4 0x140af2c00
namespace f4m_140af2c00 {
struct Type_140af2c00
{
    uint8_t unk00[0x1A];
    uint8_t formType; // 0x1A
};

struct Item_140af2c00
{
    uint32_t FUN_1401a6cd0();
    void*    FUN_1401a7c70(uint32_t index);
    void     FUN_140c0ac70(void* entry, void* context);

    Type_140af2c00* type; // 0x00
};

struct Visitor_140af2c00
{
    uint32_t FUN_140af2c00(Item_140af2c00* item);

    void* context; // 0x00
};

// Handles items of form type 0x2B; always asks to continue.
uint32_t Visitor_140af2c00::FUN_140af2c00(Item_140af2c00* item)
{
    if (item->type->formType == 0x2B)
    {
        item->FUN_140c0ac70(item->FUN_1401a7c70(item->FUN_1401a6cd0()), context);
    }
    return 1;
}
}   // namespace f4m_140af2c00

// @f4 0x140af2c70
namespace f4m_140af2c70 {
extern float DAT_142c48d60;

struct Header_140af2c70 {
    uint8_t unk00[0x1a];       
    uint8_t kind;              
};

struct Object_140af2c70 {
    Header_140af2c70* header;  
};

struct Object2_140af2c70 {
    uint8_t unk00[0x20];       
};

struct Source_140af2c70 {
    void* unk00;               
    Object2_140af2c70* entries;  
};

void* FUN_140c0b0d0(void* first, void* second, void* third, float scale);
bool FUN_140c0a7d0(void* header, uint32_t index);
uint32_t FUN_1401a6cd0(void* object);
void* FUN_1401a7c70(void* object, uint32_t value);

int FUN_140af2c70(Source_140af2c70* source, Object_140af2c70* object)
{
    if (object->header->kind != 0x1d)
        return 1;

    uint32_t value = FUN_1401a6cd0(object);
    void* result = FUN_1401a7c70(object, value);

    float scale = DAT_142c48d60;
    FUN_140c0b0d0(object, result, source->unk00, scale);

    for (uint32_t i = 0; i < 9; ++i) {
        if (FUN_140c0a7d0(object->header, i)) {
            FUN_140c0b0d0(object, result, &source->entries[i], scale);
        }
    }

    return 1;
}
}   // namespace f4m_140af2c70

// @f4 0x140af2d50
namespace f4m_140af2d50 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10;
};

struct Object2
{
    uint8_t pad0[0x70];
    unsigned int m70;
    uint8_t pad74[0x5c];
    int md0;
};

struct Object3
{
    Object4* m0;
    Object5* m8;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    float m0;
};
void FUN_140bc4c60(void*, Object*, float*, float*);

int FUN_140af2d50(Object3* apArg1, Object* apArg2)
{
    float duration;
    float magnitude;
    if ((((uint8_t)(apArg2->m10->m70 >> 15) & 1)) == 0 && apArg2->m10->md0 == 0x1f)
    {
        Object4* value3 = apArg1->m0;
        duration = 0.0f;
        magnitude = 0.0f;
        FUN_140bc4c60(value3->m0, apArg2, &duration, &magnitude);
        apArg1->m8->m0 = (duration * 0.01f) + apArg1->m8->m0;
    }
    return 1;
}
}   // namespace f4m_140af2d50

// @f4 0x140af2f80
namespace f4m_140af2f80 {
// src: PC_PDB_2019 0x140af2f80 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142d1a4b0[];
bool FUN_1420a5b50(uint8_t*, uint8_t*, uint32_t, uint8_t*);
bool FUN_1420d05e0(uint8_t*, uint8_t*, uint8_t*, uint8_t*, bool);
void FUN_1420b9c80(uint8_t*, uint8_t*, uint8_t*);

uint32_t FUN_140af2f80(uint8_t* a0, uint64_t a1)
{
    uint64_t l48[4];
    uint64_t l28[4];
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    uint64_t t3;
    uint64_t t4;
    uint32_t t5;
    bool r6;
    uint64_t t7;
    uint64_t t8;
    uint64_t t9;
    uint64_t t10;
    uint64_t t11;
    uint32_t t12;
    bool r13;
    uint64_t t14;
    uint64_t t15;
    uint64_t t16;
    uint64_t t17;
    uint64_t t18;
    uint32_t t19;
    bool r20;
    uint64_t t21;
    uint64_t t22;
    uint64_t t23;
    uint64_t t24;
    uint64_t t25;
    uint32_t t26;
    bool r27;
    uint64_t t28;
    uint64_t t29;
    uint64_t t30;
    uint64_t t31;
    uint64_t t32;
    uint32_t t33;
    bool r34;
    uint32_t t35;
    uint64_t t36;
    uint64_t t37;
    t0 = *(uint64_t*)(a0);
    *(uint64_t*)((uint8_t*)l48) = (uint64_t)0;
    *(uint32_t*)((uint8_t*)l48 + 0x8) = 0;
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x98) == a1)) {
        t1 = *(uint64_t*)(a0 + 0x8);
        t2 = *(uint64_t*)(a0 + 0x10);
        t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x10);
        t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t1);
        t5 = *(uint32_t*)((uint8_t*)(uint8_t*)t2);
        r6 = FUN_1420a5b50((uint8_t*)t4, (uint8_t*)t3, t5, ((uint8_t*)l48));
        v0 = (uint64_t)r6;
    } else {
        v0 = t0;
    }
    t7 = *(uint64_t*)(a0);
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)t7 + 0xa0) == a1)) {
        t8 = *(uint64_t*)(a0 + 0x8);
        t9 = *(uint64_t*)(a0 + 0x10);
        t10 = *(uint64_t*)((uint8_t*)(uint8_t*)t8 + 0x10);
        t11 = *(uint64_t*)((uint8_t*)(uint8_t*)t8);
        t12 = *(uint32_t*)((uint8_t*)(uint8_t*)t9);
        r13 = FUN_1420a5b50((uint8_t*)t11, (uint8_t*)t10, t12, ((uint8_t*)l48));
        v1 = (uint64_t)r13;
    } else {
        v1 = t7;
    }
    t14 = *(uint64_t*)(a0);
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)t14 + 0xa8) == a1)) {
        t15 = *(uint64_t*)(a0 + 0x8);
        t16 = *(uint64_t*)(a0 + 0x10);
        t17 = *(uint64_t*)((uint8_t*)(uint8_t*)t15 + 0x10);
        t18 = *(uint64_t*)((uint8_t*)(uint8_t*)t15);
        t19 = *(uint32_t*)((uint8_t*)(uint8_t*)t16);
        r20 = FUN_1420a5b50((uint8_t*)t18, (uint8_t*)t17, t19, ((uint8_t*)l48));
        v2 = (uint64_t)r20;
    } else {
        v2 = t14;
    }
    t21 = *(uint64_t*)(a0);
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)t21 + 0x1b0) == a1)) {
        t22 = *(uint64_t*)(a0 + 0x8);
        t23 = *(uint64_t*)(a0 + 0x10);
        t24 = *(uint64_t*)((uint8_t*)(uint8_t*)t22 + 0x10);
        t25 = *(uint64_t*)((uint8_t*)(uint8_t*)t22);
        t26 = *(uint32_t*)((uint8_t*)(uint8_t*)t23);
        r27 = FUN_1420a5b50((uint8_t*)t25, (uint8_t*)t24, t26, ((uint8_t*)l48));
        v3 = (uint64_t)r27;
    } else {
        v3 = t21;
    }
    v4 = (uint64_t)0xb0;
    do {
        t28 = *(uint64_t*)(a0);
        if ((*(uint64_t*)(((uint8_t*)(uint8_t*)v4 + t28)) == a1)) {
            t29 = *(uint64_t*)(a0 + 0x8);
            t30 = *(uint64_t*)(a0 + 0x10);
            t31 = *(uint64_t*)((uint8_t*)(uint8_t*)t29 + 0x10);
            t32 = *(uint64_t*)((uint8_t*)(uint8_t*)t29);
            t33 = *(uint32_t*)((uint8_t*)(uint8_t*)t30);
            r34 = FUN_1420a5b50((uint8_t*)t32, (uint8_t*)t31, t33, ((uint8_t*)l48));
            v5 = (uint64_t)r34;
        } else {
            v5 = t28;
        }
        v4 = (v4 + (uint64_t)8);
    } while (((int64_t)v4 < (int64_t)0x1b0));
    t35 = *(uint32_t*)((uint8_t*)l48 + 0x8);
    if (((t35 & 0x8f) != 0)) {
        t36 = *(uint64_t*)((uint8_t*)l48 + 0x10);
        t37 = *(uint64_t*)((uint8_t*)l48);
        *(uint64_t*)((uint8_t*)l28) = (uint64_t)0;
        *(uint32_t*)((uint8_t*)l28 + 0x8) = 2;
        *(uint8_t*)((uint8_t*)l28 + 0x10) = (uint8_t)0x1;
        FUN_1420d05e0((uint8_t*)t37, (uint8_t*)t36, DAT_142d1a4b0, ((uint8_t*)l28), (((t35 & 0x8f) == 0xa) != 0));
        if (((uint8_t)((uint8_t)(*(uint32_t*)((uint8_t*)l28 + 0x8) >> (uint8_t)0x6) & (uint8_t)0x1) != (uint8_t)0x0)) {
            FUN_1420b9c80((uint8_t*)*(uint64_t*)((uint8_t*)l28), ((uint8_t*)l28), (uint8_t*)*(uint64_t*)((uint8_t*)l28 + 0x10));
        }
    }
    *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a0 + 0x10)) = (*(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a0 + 0x10)) + 1);
    if (((uint8_t)((uint8_t)(*(uint32_t*)((uint8_t*)l48 + 0x8) >> (uint8_t)0x6) & (uint8_t)0x1) != (uint8_t)0x0)) {
        FUN_1420b9c80((uint8_t*)*(uint64_t*)((uint8_t*)l48), ((uint8_t*)l48), (uint8_t*)*(uint64_t*)((uint8_t*)l48 + 0x10));
    }
    return 1;
}
}   // namespace f4m_140af2f80
