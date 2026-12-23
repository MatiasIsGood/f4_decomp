// src/f4staging/f4blk_141a90000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>

// @f4 0x141a99070
namespace f4m_141a99070 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a99070)

struct hkMemoryAllocator_141a99070 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141a99070 {
    uint32_t f;
};

template <typename T>
struct hkArray_141a99070 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a99070*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a99070<Elem_141a99070>;
}   // namespace f4m_141a99070

// @f4 0x141a99110
namespace f4m_141a99110 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141ab7d10(void* apThis);

void FUN_141a99110(void* apThis)
{
	if (apThis)
		FUN_141ab7d10(apThis);
}
}   // namespace f4m_141a99110

// @f4 0x141a99130
namespace f4m_141a99130 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141a99130(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141a99130

// @f4 0x141a99140
namespace f4m_141a99140 {
// src: PC_PDB_2019 0x141a99140

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hkIndexedTransformSet
{
public:
    hkIndexedTransformSet(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0x70];
};

void* getVtablehkIndexedTransformSet()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkIndexedTransformSet shape(flag);
    return *(void**)&shape;
}
}   // namespace f4m_141a99140

// @f4 0x141a99170
namespace f4m_141a99170 {
// Empty stub: returns immediately without touching any state.
void FUN_141a99170() {
}
}   // namespace f4m_141a99170

// @f4 0x141a99180
namespace f4m_141a99180 {
// src: PC_PDB_2019 0x141a99180
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;
extern hkContainerTempAllocator DAT_14382a4c8;

class Unnamed_141a99180;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141a99180
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x141a99180
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<Unnamed_141a99180, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_141a99180

// @f4 0x141a99350
namespace f4m_141a99350 {
struct MessageBuilder_141a99a30;

struct AttributeGroup_141a99350;

struct BoolAttribute_141a99350 {
    uint64_t unk00; 
    uint64_t unk08; 
    bool* value; 
};

struct IntegerAttribute_141a99350 {
    uint64_t unk00; 
    uint64_t unk08; 
    int* value; 
};

BoolAttribute_141a99350* FUN_141a99b30(AttributeGroup_141a99350* group, const char* name);
IntegerAttribute_141a99350* FUN_141a99b50(AttributeGroup_141a99350* group, const char* name);
void FUN_1416de070(MessageBuilder_141a99a30*, char*, uint32_t);
void* FUN_14174d030(void*, const char*);
MessageBuilder_141a99a30* FUN_14174d620(MessageBuilder_141a99a30*, void*);
void FUN_1416ddfb0(uint32_t, const char*, const char*, uint32_t);
void FUN_1416de130(MessageBuilder_141a99a30*);

int* FUN_141a99350(AttributeGroup_141a99350* group, int* status, const char* name, bool reportError, bool* result)
{
    BoolAttribute_141a99350* boolAttribute = FUN_141a99b30(group, name);
    if (boolAttribute != 0)
    {
        bool* boolValue = boolAttribute->value;
        *status = 0;
        *result = *boolValue;
        return status;
    }

    IntegerAttribute_141a99350* intAttribute = FUN_141a99b50(group, name);
    if (intAttribute != 0)
    {
        int* intValue = intAttribute->value;
        *status = 0;
        *result = *intValue != 0;
        return status;
    }

    if (reportError)
    {
        char message[0x20];
        char textBuffer[0x200];
        FUN_1416de070(reinterpret_cast<MessageBuilder_141a99a30*>(message), textBuffer, 0x200);
        char* text = reinterpret_cast<char*>(FUN_14174d030(message, "Bool attribute "));
        text = reinterpret_cast<char*>(FUN_14174d030(text, name));
        text = reinterpret_cast<char*>(FUN_14174d030(text, " not found in "));
        text = reinterpret_cast<char*>(FUN_14174d620(reinterpret_cast<MessageBuilder_141a99a30*>(text), group));
        text = reinterpret_cast<char*>(FUN_14174d030(text, " attribute group"));
        FUN_1416ddfb0(0xabbaab81, reinterpret_cast<const char*>(textBuffer), "Attributes\\hkxAttributeGroup.cpp", 47);
        FUN_1416de130(reinterpret_cast<MessageBuilder_141a99a30*>(message));
    }

    *status = 1;
    return status;
}
}   // namespace f4m_141a99350

// @f4 0x141a995c0
namespace f4m_141a995c0 {
struct hkResult {
  int m_enum;
};

// src: PC_PDB_2019 0x141a995c0
struct hkxAttributeGroup {
  void* unk00;
  void* unk08;
  void* unk10;
  hkResult getIntValue(char const* name, bool warnIfNotFound, unsigned int& intOut) const;
};

extern "C" hkResult FUN_141a99480(hkxAttributeGroup const* a_group, hkResult* a_result, char const* a_name, bool a_warn, unsigned int& a_out);

hkResult hkxAttributeGroup::getIntValue(char const* name, bool warnIfNotFound, unsigned int& intOut) const
{
  hkResult result;
  FUN_141a99480(this, &result, name, warnIfNotFound, intOut);
  return result;
}
}   // namespace f4m_141a995c0

// @f4 0x141a99a30
namespace f4m_141a99a30 {
struct FoundAttribute_141a99a30
{
    uint64_t unk00;                     
    uint64_t unk08;                     
    void* unk10;                        
};

struct MessageBuilder_141a99a30
{
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
    uint64_t unk18;                     
};

struct LocalFrame_141a99a30
{
    MessageBuilder_141a99a30 message;   
    char buffer[0x200];                 
};

extern const char DAT_142e04d80[];
extern const char DAT_142e04cd0[];
extern const char DAT_142e04ce0[];
extern const char DAT_142e04cf8[];

FoundAttribute_141a99a30* FUN_141a99c10(void* group, const char* name);
void FUN_14197da10(void* context, void* value);
void FUN_1416de070(MessageBuilder_141a99a30* builder, char* buffer, uint32_t size);
void* FUN_14174d030(void*, const char*);
MessageBuilder_141a99a30* FUN_14174d620(MessageBuilder_141a99a30* builder, void* group);
void FUN_1416ddfb0(uint32_t code, const char* message, const char* file, uint32_t line);
void FUN_1416de130(MessageBuilder_141a99a30* builder);

int* FUN_141a99a30(void* group, int* result, const char* name, bool warn, void* context)
{
    FoundAttribute_141a99a30* found = FUN_141a99c10(group, name);
    if (found != 0)
    {
        FUN_14197da10(context, found->unk10);
        *result = 0;
    }
    else
    {
        if (warn)
        {
            LocalFrame_141a99a30 frame;
            FUN_1416de070(&frame.message, frame.buffer, 0x200);

            MessageBuilder_141a99a30* builder = reinterpret_cast<MessageBuilder_141a99a30*>(FUN_14174d030(&frame.message, DAT_142e04d80));
            builder = reinterpret_cast<MessageBuilder_141a99a30*>(FUN_14174d030(builder, name));
            builder = reinterpret_cast<MessageBuilder_141a99a30*>(FUN_14174d030(builder, DAT_142e04cd0));
            builder = FUN_14174d620(builder, group);
            reinterpret_cast<MessageBuilder_141a99a30*>(FUN_14174d030(builder, DAT_142e04ce0));

            FUN_1416ddfb0(0xabbaab81, frame.buffer, DAT_142e04cf8, 0xc1);
            FUN_1416de130(&frame.message);
        }
        *result = 1;
    }
    return result;
}
}   // namespace f4m_141a99a30

// @f4 0x141a99b30
namespace f4m_141a99b30 {
extern unsigned char DAT_145b0c970[];
void FUN_141a99e40(void*, void*, void*);

void FUN_141a99b30(void* apArg1, void* apArg2)
{
    FUN_141a99e40(apArg1, apArg2, DAT_145b0c970);
}
}   // namespace f4m_141a99b30

// @f4 0x141a99b50
namespace f4m_141a99b50 {
extern unsigned char DAT_145b0c9f0[];
void FUN_141a99e40(void*, void*, void*);

void FUN_141a99b50(void* apArg1, void* apArg2)
{
    FUN_141a99e40(apArg1, apArg2, DAT_145b0c9f0);
}
}   // namespace f4m_141a99b50

// @f4 0x141a99b70
namespace f4m_141a99b70 {
extern unsigned char DAT_145b0cb40[];
void FUN_141a99e40(void*, void*, void*);

void FUN_141a99b70(void* apArg1, void* apArg2)
{
    FUN_141a99e40(apArg1, apArg2, DAT_145b0cb40);
}
}   // namespace f4m_141a99b70

// @f4 0x141a99b90
namespace f4m_141a99b90 {
extern unsigned char DAT_145b0cbc0[];
void FUN_141a99e40(void*, void*, void*);

void FUN_141a99b90(void* apArg1, void* apArg2)
{
    FUN_141a99e40(apArg1, apArg2, DAT_145b0cbc0);
}
}   // namespace f4m_141a99b90

// @f4 0x141a99bb0
namespace f4m_141a99bb0 {
extern unsigned char DAT_145b0cc40[];
void FUN_141a99e40(void*, void*, void*);

void FUN_141a99bb0(void* apArg1, void* apArg2)
{
    FUN_141a99e40(apArg1, apArg2, DAT_145b0cc40);
}
}   // namespace f4m_141a99bb0

// @f4 0x141a99bd0
namespace f4m_141a99bd0 {
extern unsigned char DAT_145b0ccc0[];
void FUN_141a99e40(void*, void*, void*);

void FUN_141a99bd0(void* apArg1, void* apArg2)
{
    FUN_141a99e40(apArg1, apArg2, DAT_145b0ccc0);
}
}   // namespace f4m_141a99bd0

// @f4 0x141a99bf0
namespace f4m_141a99bf0 {
extern unsigned char DAT_145b0cd40[];
void FUN_141a99e40(void*, void*, void*);

void FUN_141a99bf0(void* apArg1, void* apArg2)
{
    FUN_141a99e40(apArg1, apArg2, DAT_145b0cd40);
}
}   // namespace f4m_141a99bf0

// @f4 0x141a99c10
namespace f4m_141a99c10 {
extern unsigned char DAT_145b0cdc0[];
void FUN_141a99e40(void*, void*, void*);

void FUN_141a99c10(void* apArg1, void* apArg2)
{
    FUN_141a99e40(apArg1, apArg2, DAT_145b0cdc0);
}
}   // namespace f4m_141a99c10

// @f4 0x141a99c30
namespace f4m_141a99c30 {
extern uint64_t FUN_141654880(uint64_t, uint64_t);

int FUN_141a99c30(int64_t argument1,uint64_t argument2)
{
  int value1;
  int value2;
  int64_t value3;

  value2 = 0;
  if (0 < *(int *)(argument1 + 0x10)) {
    value3 = 0;
    do {
      value1 = (int)FUN_141654880((uint64_t)(*(uint64_t *)(value3 + *(int64_t *)(argument1 + 8)) & 0xfffffffffffffffe), (uint64_t)(argument2));
      if (value1 == 0) {
        return value2;
      }
      value2 = value2 + 1;
      value3 = value3 + 0x10;
    } while (value2 < *(int *)(argument1 + 0x10));
  }
  return -1;
}
}   // namespace f4m_141a99c30

// @f4 0x141a99ef0
namespace f4m_141a99ef0 {
struct Item16_141a99ef0
{
    uint8_t unk00[0x10];
};

void FUN_141ab8490(Item16_141a99ef0* item);

void FUN_141a99ef0(Item16_141a99ef0* items, int count)
{
    if (count <= 0)
        return;

    uint64_t remaining = (uint32_t)count;
    Item16_141a99ef0* current = items;
    do
    {
        if (current != 0)
            FUN_141ab8490(current);
        current = (Item16_141a99ef0*)((uint8_t*)current + 0x10);
        --remaining;
    } while (remaining != 0);
}
}   // namespace f4m_141a99ef0

// @f4 0x141a99fc0
namespace f4m_141a99fc0 {
struct RefTarget_141a99fc0
{
    uint32_t unk00;                 
    uint32_t unk04;                 
    union
    {
        uint32_t refCount;          
        struct
        {
            uint16_t unk08;         
            uint16_t flag;          
        };
    };
    uint16_t unk0c;                 
    uint16_t unk0e;                 
};

struct Source_141a99fc0
{
    uint64_t unk00;                 
    RefTarget_141a99fc0* target;    
};

struct Result_141a99fc0
{
    uint64_t unk00;                 
    RefTarget_141a99fc0* target;    
};

void FUN_1414b0180(Result_141a99fc0* result);

Result_141a99fc0* FUN_141a99fc0(Result_141a99fc0* result, Source_141a99fc0* source)
{
    FUN_1414b0180(result);

    RefTarget_141a99fc0* target = source->target;
    if (target != 0 && target->flag != 0)
    {
        for (;;)
        {
            uint32_t old = target->refCount;
            uint32_t next = old + 1;
            uint32_t delta = (next ^ old) & 0xffff;
            uint32_t desired = delta ^ old;
            if (_InterlockedCompareExchange((long*)&target->refCount, (long)desired, (long)old) == (long)old)
                break;
        }
    }

    result->target = source->target;
    return result;
}
}   // namespace f4m_141a99fc0
