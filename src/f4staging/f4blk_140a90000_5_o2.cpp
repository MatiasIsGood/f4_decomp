// src/f4staging/f4blk_140a90000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>

// @f4 0x140a95020
namespace f4m_140a95020 {
struct Object;
struct Result0;
struct Type2_0;
struct Type3_e0;

struct Object
{
	unsigned __int64 u0;
};

struct Result0
{
	Type2_0* p0;
};

struct Type2_0
{
	char pad00[0xe0];
	Type3_e0* pe0;
};

struct Type3_e0
{
	char pad00[0x178];
	unsigned char u178;
};

Result0* FUN_140a9e8b0(unsigned __int64);
unsigned char FUN_1403151f0(Type3_e0*, unsigned int);

unsigned char FUN_140a95020(Object* apThis)
{
	Result0* r0 = FUN_140a9e8b0(apThis->u0);
	Type3_e0* v0 = r0->p0->pe0;
	unsigned char r1 = FUN_1403151f0(v0, 0);
	unsigned __int64 v1 = r1;
	if ((unsigned char)v1)
	{
	if (v0->u178 == 8)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140a95020

// @f4 0x140a95090
namespace f4m_140a95090 {
uint64_t FUN_140a9e8b0(uint64_t);
uint64_t FUN_14047c9a0(uint64_t);
uint64_t FUN_1403151f0(uint64_t, uint64_t);

uint8_t FUN_140a95090(uint64_t *argument1)

{
  char *destination1;
  int64_t value2;
  uint64_t *value3;
  int64_t *value4;
  char value5;
  
  destination1 = (char *)*argument1;
  if (destination1[1] == '\0') {
    value3 = (uint64_t *)FUN_140a9e8b0((uint64_t)(*(uint64_t *)(destination1 + 8)));
    value5 = (char)(FUN_14047c9a0((uint64_t)(*value3)));
    *destination1 = value5;
    if (destination1[1] == '\0') {
      destination1[1] = '\x01';
    }
  }
  if (*destination1 != '\0') {
    value4 = (int64_t *)FUN_140a9e8b0((uint64_t)(*(uint64_t *)argument1[1]));
    value2 = *(int64_t *)(*value4 + 0xe0);
    value5 = (char)(FUN_1403151f0((uint64_t)(value2),(uint64_t)(0)));
    if ((value5 != '\0') && (*(char *)(value2 + 0x178) == '\b')) {
      return 1;
    }
  }
  return 0;
}
}   // namespace f4m_140a95090

// @f4 0x140a95140
namespace f4m_140a95140 {
struct Object;
struct Result0;
struct Type2_8;

struct Object
{
	unsigned __int64 u0;
	Type2_8* p8;
};

struct Result0
{
	unsigned __int64 u0;
};

struct Member8_Type2_8
{
	char data[0x8];
};

struct Type2_8
{
	unsigned char u0;
	unsigned char u1;
	char pad02[0x6];
	Member8_Type2_8 k8;
};

Result0* FUN_140a9e8b0(unsigned __int64);
unsigned char FUN_14040c6d0(unsigned __int64);
unsigned char FUN_140a95090(void*);

unsigned char FUN_140a95140(Object* apThis)
{
	Result0* r0 = FUN_140a9e8b0(apThis->u0);
	unsigned char r1 = FUN_14040c6d0(r0->u0);
	if ((unsigned char)r1)
	{
	Type2_8* v0 = apThis->p8;
	if (!v0->u1)
	{
	unsigned char r2 = FUN_140a95090(&apThis->p8->k8);
	v0->u0 = (unsigned char)r2;
	if (!v0->u1)
	{
	v0->u1 = 1;
	}
	}
	if (!v0->u0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140a95140

// @f4 0x140a951b0
namespace f4m_140a951b0 {
// Block whose word at 0x10 carries the flag in bit 23.
struct FlagBlock
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t word;  // 0x10
};

FlagBlock** FUN_140a9e8b0(void* object);

// Tells whether the flag of the state found through the object's key is set.
bool FUN_140a951b0(void** object)
{
    FlagBlock* block = *FUN_140a9e8b0(*object);
    if ((block->word >> 0x17) & 1)
        return true;
    return false;
}
}   // namespace f4m_140a951b0

// @f4 0x140a951f0
namespace f4m_140a951f0 {
class LookupKey;
class LinkedObject;

// src: reasoned name. A record that points at a linked object at +0x100.
struct LinkRecord {
    char unk000[0x100];
    LinkedObject* linked;  // 100
};

// src: reasoned name. What the lookup returns: a pointer to the record.
struct LinkRecordRef {
    LinkRecord* record;
};

LinkRecordRef* FUN_140a9e8b0(LookupKey* key);  // finds the record for the key
void* FUN_14008ef30(LinkedObject* object);     // works on the linked object

// src: reasoned name. Holds a lookup key.
struct LookupHolder {
    LookupKey* key;  // 00
};

// src: reasoned name (one instance of a forwarding getter). Forwards the held key's linked object.
void* FUN_140a951f0(const LookupHolder* holder)
{
    return FUN_14008ef30(FUN_140a9e8b0(holder->key)->record->linked);
}
}   // namespace f4m_140a951f0

// @f4 0x140a95380
namespace f4m_140a95380 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct Object10;
struct Object11;
struct Object12;
struct Object13;
struct Object14;
struct Object15;
struct Object16;

struct Object
{
    Object2* m0; // +0x0
    Object4* m8; // +0x8
    Object5* m10; // +0x10
    Object7* m18; // +0x18
    Object8* m20; // +0x20
    void* m28; // +0x28
    Object11* m30; // +0x30
    Object13* m38; // +0x38
    Object14* m40; // +0x40
    Object15* m48; // +0x48
};

struct Object2
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
};

struct Object3
{
    uint8_t pad0[0x134];
    int m134; // +0x134
    uint8_t pad138[0xbb0];
    int mce8; // +0xce8
};

struct Object4
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
};

struct Object5
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    void* m8; // +0x8
};

struct Object6
{
    Object12* m0; // +0x0
};

struct Object7
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object8
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    Object9* m8; // +0x8
};

struct Object9
{
    uint8_t pad0[0x118];
    unsigned char m118; // +0x118
};

struct Object10
{
    unsigned char m0; // +0x0
};

struct Object11
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    void* m8; // +0x8
};

struct Object12
{
    uint8_t pad0[0x10];
    int m10; // +0x10
    uint8_t pad14[0xec];
    void* m100; // +0x100
};

struct Object13
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    void* m8; // +0x8
};

struct Object14
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    void* m8; // +0x8
};

struct Object15
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    Object16* m8; // +0x8
};

struct Object16
{
    uint8_t pad0[0x250];
    unsigned char m250; // +0x250
};

extern Object3* DAT_145aa4388;
extern void* DAT_1458d0ac8;
unsigned char FUN_14008ef30(void*);
unsigned char FUN_140a932e0(void*);
unsigned char FUN_140a94f20(void*);
Object6* FUN_140a9e8b0(void*);
Object10* FUN_140a9ea30(void*, void*);
void* FUN_140eb5ce0(void*);
unsigned char FUN_140eb71f0(void*, void*);
unsigned char FUN_14204cd20(void*, void*, int);

bool FUN_140a95380(Object* apArg1)
{
    Object2* value4;
    Object2* value;
    unsigned int value2;
    bool value3;
    void* value51;
    Object4* value7;
    Object4* value5;
    bool value6;
    void* value50;
    Object5* value13;
    Object5* value8;
    void* result;
    Object6* result2;
    unsigned char result3;
    void* value48;
    void* value49;
    Object7* value16;
    Object7* value14;
    unsigned char result4;
    void* value46;
    void* value47;
    Object8* value20;
    Object8* value17;
    void* value18;
    int value19;
    void* value44;
    void* value45;
    Object10* result5;
    void* value42;
    void* value43;
    Object11* value26;
    Object11* value22;
    Object6* result6;
    void* value24;
    unsigned int value25;
    void* value40;
    void* value41;
    Object13* value30;
    Object13* value27;
    Object6* result7;
    unsigned char result8;
    void* value38;
    void* value39;
    Object14* value33;
    Object14* value31;
    unsigned char result9;
    void* value37;
    Object15* value36;
    Object15* value34;
    unsigned char result10;
    value4 = apArg1->m0;
    if (apArg1->m0->m1 == 0)
    {
        value = apArg1->m0;
        value2 = (((unsigned int)DAT_145aa4388->m134 >> 0xe) & 0xf) - 6;
        apArg1->m0->m0 = ((((((unsigned int)DAT_145aa4388->m134 >> 0xe) & 0xf) - 6) & 0xfffffffd) == 0);
        value3 = ((((((unsigned int)DAT_145aa4388->m134 >> 0xe) & 0xf) - 6) & 0xfffffffd) == 0);
        value->m1 = 1;
        value4 = value;
    }
    value51 = apArg1;
    if (value4->m0 == 0)
    {
        value7 = apArg1->m8;
        if (apArg1->m8->m1 == 0)
        {
            value5 = apArg1->m8;
            apArg1->m8->m0 = (DAT_145aa4388->mce8 == 1);
            value6 = (DAT_145aa4388->mce8 == 1);
            value5->m1 = 1;
            value7 = value5;
        }
        value50 = apArg1;
        if (value7->m0 == 0)
        {
            value13 = apArg1->m10;
            if (apArg1->m10->m1 == 0)
            {
                value8 = apArg1->m10;
                result = FUN_140eb5ce0(DAT_145aa4388);
                unsigned char value12;
                if (result != 0)
                {
                    result2 = (Object6*)FUN_140a9e8b0(value8->m8);
                    result3 = FUN_140eb71f0(DAT_145aa4388, result2->m0);
                    if (result3 != 0)
                    {
                        goto L_aa;
                    }
                    value12 = 1;
                }
                else
                {
                    L_aa: ;
                    value12 = 0;
                }
                value8->m0 = value12;
                if (value8->m1 == 0)
                {
                    value8->m1 = 1;
                }
                value13 = value8;
            }
            value48 = apArg1;
            value49 = value13;
            if (value13->m0 == 0)
            {
                value16 = apArg1->m18;
                if (apArg1->m18->m1 == 0)
                {
                    value14 = apArg1->m18;
                    result4 = FUN_140a94f20(&apArg1->m18->m8);
                    value14->m0 = result4;
                    if (value14->m1 == 0)
                    {
                        value14->m1 = 1;
                    }
                    value16 = value14;
                }
                value46 = apArg1;
                value47 = value16;
                if (value16->m0 == 0)
                {
                    value20 = apArg1->m20;
                    if (apArg1->m20->m1 == 0)
                    {
                        value17 = apArg1->m20;
                        value18 = apArg1->m20->m8;
                        apArg1->m20->m0 = apArg1->m20->m8->m118;
                        value19 = apArg1->m20->m8->m118;
                        value17->m1 = 1;
                        value20 = value17;
                    }
                    value44 = apArg1;
                    value45 = value16;
                    if (value20->m0 == 0)
                    {
                        result5 = (Object10*)(FUN_140a9ea30(apArg1->m28, value20));
                        value42 = apArg1;
                        value43 = value16;
                        if (result5->m0 == 0)
                        {
                            value26 = apArg1->m30;
                            if (apArg1->m30->m1 == 0)
                            {
                                value22 = apArg1->m30;
                                result6 = (Object6*)FUN_140a9e8b0(apArg1->m30->m8);
                                value24 = result6->m0;
                                value22->m0 = ((unsigned int)result6->m0->m10 >> 0x17) & 1;
                                if (value22->m1 == 0)
                                {
                                    value25 = ((unsigned int)result6->m0->m10 >> 0x17) & 1;
                                    value22->m1 = 1;
                                }
                                value26 = value22;
                            }
                            value40 = apArg1;
                            value41 = value26;
                            if (value26->m0 == 0)
                            {
                                value30 = apArg1->m38;
                                if (apArg1->m38->m1 == 0)
                                {
                                    value27 = apArg1->m38;
                                    result7 = (Object6*)FUN_140a9e8b0(apArg1->m38->m8);
                                    result8 = FUN_14008ef30(result7->m0->m100);
                                    value27->m0 = result8;
                                    if (value27->m1 == 0)
                                    {
                                        value27->m1 = 1;
                                    }
                                    value30 = value27;
                                }
                                value38 = apArg1;
                                value39 = value30;
                                if (value30->m0 == 0)
                                {
                                    value33 = apArg1->m40;
                                    if (apArg1->m40->m1 == 0)
                                    {
                                        value31 = apArg1->m40;
                                        result9 = FUN_140a932e0(apArg1->m40->m8);
                                        value31->m0 = result9;
                                        if (value31->m1 == 0)
                                        {
                                            value31->m1 = 1;
                                        }
                                        value33 = value31;
                                    }
                                    value37 = apArg1;
                                    if (value33->m0 == 0)
                                    {
                                        value36 = apArg1->m48;
                                        if (apArg1->m48->m1 == 0)
                                        {
                                            value34 = apArg1->m48;
                                            result10 = FUN_14204cd20(DAT_1458d0ac8, &apArg1->m48->m8->m250, 1);
                                            value34->m0 = result10;
                                            if (value34->m1 == 0)
                                            {
                                                value34->m1 = 1;
                                            }
                                            value36 = value34;
                                        }
                                        if (value36->m0 == 0)
                                        {
                                            return false;
                                        }
                                        value37 = value36;
                                    }
                                    value38 = value37;
                                    value39 = value33;
                                }
                                value40 = value38;
                                value41 = value39;
                            }
                            value42 = value40;
                            value43 = value41;
                        }
                        value44 = value42;
                        value45 = value43;
                    }
                    value46 = value44;
                    value47 = value45;
                }
                value48 = value46;
                value49 = value47;
            }
            value50 = value48;
        }
        value51 = value50;
    }
    return true;
}
}   // namespace f4m_140a95380

// @f4 0x140a955a0
namespace f4m_140a955a0 {
class FormKey;

// src: modding community (TESForm: form type byte at +0x1a)
struct TESForm {
    char unk00[0x1a];
    uint8_t formType;  // 1a
};

// src: reasoned name. A record that points at its form at +0xe0.
struct FormRecord {
    char unk00[0xe0];
    TESForm* form;  // e0
};

// src: reasoned name. What the lookup returns: a pointer to the record.
struct FormRecordRef {
    FormRecord* record;
};

FormRecordRef* FUN_140a9e8b0(FormKey* key);  // finds the record for the key

// src: reasoned name. Holds a key.
struct FormHolder {
    FormKey* key;  // 00
};

// src: reasoned name. Returns the form type of the held key's record's form.
uint8_t FUN_140a955a0(const FormHolder* holder)
{
    return FUN_140a9e8b0(holder->key)->record->form->formType;
}
}   // namespace f4m_140a955a0

// @f4 0x140a957a0
namespace f4m_140a957a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct Object10;

struct Object
{
    void* m0;
    Object3* m8;
    Object5* m10;
    Object6* m18;
    Object7* m20;
    Object9* m28;
    Object10* m30;
};

struct Object2
{
    void* m0;
};

struct Object3
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    Object4* m8;
};

struct Object4
{
    uint8_t pad0[0x24c];
    unsigned char m24c;
};

struct Object5
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    void* m8;
};

struct Object6
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    unsigned char m8;
};

struct Object7
{
    unsigned char m0;
    unsigned char m1;
};

struct Object8
{
    uint8_t pad0[0xc0];
    int mc0;
    uint8_t padc4[0x1c];
    unsigned char me0;
};

struct Object9
{
    unsigned char m0;
    unsigned char m1;
};

struct Object10
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    void* m8;
};

extern Object8* DAT_145a65b00;
void* FUN_1404011f0(void*);
unsigned char FUN_140a95380(void*);
unsigned char FUN_140a955f0(void*, void*);
Object2* FUN_140a9e8b0(void*);

bool FUN_140a957a0(Object* apArg1)
{
    Object2* result = (Object2*)FUN_140a9e8b0(apArg1->m0);
    if (result->m0 != 0)
    {
        Object3* value5 = apArg1->m8;
        if (value5->m1 == 0)
        {
            (&value5->m0)[0] = value5->m8->m24c;
            value5->m1 = 1;
        }
        if (value5->m0 != 0)
        {
            Object5* value9 = apArg1->m10;
            if (apArg1->m10->m1 == 0)
            {
                Object5* value6 = apArg1->m10;
                Object2* result2 = (Object2*)FUN_140a9e8b0(apArg1->m10->m8);
                void* result3 = FUN_1404011f0(result2->m0);
                value6->m0 = (result3 != 0);
                if (value6->m1 == 0)
                {
                    value6->m1 = 1;
                }
                value9 = value6;
            }
            void* value23 = value9;
            if (value9->m0 != 0)
            {
                Object6* value12 = apArg1->m18;
                if (apArg1->m18->m1 == 0)
                {
                    Object6* value10 = apArg1->m18;
                    unsigned char result4 = FUN_140a95380(&apArg1->m18->m8);
                    value10->m0 = result4;
                    if (value10->m1 == 0)
                    {
                        value10->m1 = 1;
                    }
                    value12 = value10;
                }
                void* value22 = value12;
                if (value12->m0 == 0)
                {
                    Object7* value15 = apArg1->m20;
                    if (apArg1->m20->m1 == 0)
                    {
                        Object7* value13 = apArg1->m20;
                        apArg1->m20->m0 = DAT_145a65b00->me0;
                        value13->m1 = 1;
                        value15 = value13;
                    }
                    if (value15->m0 != 0)
                    {
                        Object9* value18 = apArg1->m28;
                        if (apArg1->m28->m1 == 0)
                        {
                            Object9* value16 = apArg1->m28;
                            apArg1->m28->m0 = (DAT_145a65b00->mc0 == 2);
                            value16->m1 = 1;
                            value18 = value16;
                        }
                        if (value18->m0 == 0)
                        {
                            return false;
                        }
                    }
                    Object10* value21 = apArg1->m30;
                    if (apArg1->m30->m1 == 0)
                    {
                        Object10* value19 = apArg1->m30;
                        unsigned char result5 = FUN_140a955f0(apArg1->m30->m8, value15);
                        value19->m0 = result5;
                        if (value19->m1 == 0)
                        {
                            value19->m1 = 1;
                        }
                        value21 = value19;
                    }
                    if (value21->m0 != 0)
                    {
                        return true;
                    }
                    value22 = value21;
                }
                value23 = value22;
            }
        }
    }
    return false;
}
}   // namespace f4m_140a957a0

// @f4 0x140a95920
namespace f4m_140a95920 {
// The accepting filter at +0x50 and the value at +0x100.  src: reasoned name
struct Target
{
    uint8_t pad000[0x50];
    struct
    {
        virtual void slot0();
        virtual bool slot1(void* argument, void* value);
    } filter;   // +0x50
    uint8_t pad058[0xa8];
    void*   field100;   // +0x100
};

// The holder whose pointers are dereferenced.  src: reasoned name
struct Holder
{
    Target** field0;   // +0x00
    void**   field8;   // +0x08
};

extern "C" void* FUN_14008a430(void* value);

// Reports whether the target's filter accepts the holder's argument.  src: reasoned name
bool FUN_140a95920(Holder* self)
{
    if (*self->field0 != NULL && *self->field8 != NULL)
    {
        void* value = FUN_14008a430((*self->field0)->field100);
        if ((*self->field0)->filter.slot1(*self->field8, value))
            return true;
    }
    return false;
}
}   // namespace f4m_140a95920

// @f4 0x140a959a0
namespace f4m_140a959a0 {
// Collector callback: adds the reported item's amount (+0x20) to the captured total and appends the reported
// 32-bit value to the captured BSTSmallArray (16 bytes inline); keeps going (returns 1). Real names unknown.

// The heap-or-inline block of a BSTSmallArray: the top bit of the capacity word marks the inline buffer.
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > vtable)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};

class ValueSmallArray140a959a0 : public BSTSmallArrayHeapAllocator<16>, public BSTArrayBase
{
public:
    void push_back(uint32_t value)
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > functor(this);
        uint32_t index = AddUninitialized(functor, capacity & 0x7FFFFFFF, sizeof(uint32_t));
        if (index != 0xFFFFFFFF) {
            uint32_t* items = (capacity & 0x80000000) ? (uint32_t*)local : (uint32_t*)heap;
            new (&items[index]) uint32_t(value);
        }
    }
};

struct Item140a959a0
{
    char unk00[0x20];
    int32_t amount;   // 20
};

struct Collector140a959a0
{
    int operator()(const Item140a959a0& item, uint32_t value) const;

    int32_t* total;                       // 00
    ValueSmallArray140a959a0* values;     // 08
};

int Collector140a959a0::operator()(const Item140a959a0& item, uint32_t value) const
{
    *total += item.amount;
    values->push_back(value);
    return 1;
}
}   // namespace f4m_140a959a0

// @f4 0x140a95a50
namespace f4m_140a95a50 {
// Collector callback: appends each reported 32-bit value to the captured BSTSmallArray (16 bytes inline) and
// keeps going (returns 1). Real names unknown.

// The heap-or-inline block of a BSTSmallArray: the top bit of the capacity word marks the inline buffer.
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > vtable)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};

class ValueSmallArray140a95a50 : public BSTSmallArrayHeapAllocator<16>, public BSTArrayBase
{
public:
    void push_back(uint32_t value)
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > functor(this);
        uint32_t index = AddUninitialized(functor, capacity & 0x7FFFFFFF, sizeof(uint32_t));
        if (index != 0xFFFFFFFF) {
            uint32_t* items = (capacity & 0x80000000) ? (uint32_t*)local : (uint32_t*)heap;
            new (&items[index]) uint32_t(value);
        }
    }
};

struct Collector140a95a50
{
    int operator()(void* source, uint32_t value) const;

    ValueSmallArray140a95a50* values;
};

int Collector140a95a50::operator()(void* source, uint32_t value) const
{
    values->push_back(value);
    return 1;
}
}   // namespace f4m_140a95a50

// @f4 0x140a95b10
namespace f4m_140a95b10 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140a95b10(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a95b10

// @f4 0x140a95b90
namespace f4m_140a95b90 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140a95b90(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a95b90

// @f4 0x140a95c10
namespace f4m_140a95c10 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140a95c10(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a95c10

// @f4 0x140a95c90
namespace f4m_140a95c90 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458d0800;
void FUN_14010d0b0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140a95c90(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14010d0b0(&DAT_1458d0800->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a95c90

// @f4 0x140a95d10
namespace f4m_140a95d10 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cf070;
void FUN_14010ced0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140a95d10(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14010ced0(&DAT_1458cf070->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a95d10

// @f4 0x140a95da0
namespace f4m_140a95da0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140a95da0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140a95da0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140a95da0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140a95da0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140a95da0(void* context, Entry140a95da0** item)
{
    EntryManager140a95da0* manager = DAT_1438ccfd0;
    Entry140a95da0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140a95da0

// @f4 0x140a95df0
namespace f4m_140a95df0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a95df0(ManagedObject* const& object)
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
}   // namespace f4m_140a95df0

// @f4 0x140a95e70
namespace f4m_140a95e70 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140a95e70(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a95e70

// @f4 0x140a95e90
namespace f4m_140a95e90 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140a95e90(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a95e90

// @f4 0x140a95ec0
namespace f4m_140a95ec0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140a95ec0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140a95ec0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140a95ec0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140a95ec0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140a95ec0(void* context, Entry140a95ec0** item)
{
    EntryManager140a95ec0* manager = DAT_1458cd0a0;
    Entry140a95ec0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140a95ec0

// @f4 0x140a95f10
namespace f4m_140a95f10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a95f10(ManagedObject* const& object)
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
}   // namespace f4m_140a95f10

// @f4 0x140a95f70
namespace f4m_140a95f70 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_140a95f70(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140a95f70

// @f4 0x140a95f90
namespace f4m_140a95f90 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140a95f90(void* object) {
    FUN_1400ee6d0(DAT_1458d0800, object);
    return true;
}
}   // namespace f4m_140a95f90

// @f4 0x140a95fc0
namespace f4m_140a95fc0 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_140a95fc0(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140a95fc0

// @f4 0x140a95fe0
namespace f4m_140a95fe0 {
extern void* DAT_1458cf070;
void FUN_140109b50(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140a95fe0(void* object) {
    FUN_140109b50(DAT_1458cf070, object);
    return true;
}
}   // namespace f4m_140a95fe0
