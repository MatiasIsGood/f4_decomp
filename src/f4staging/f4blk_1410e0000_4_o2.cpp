// src/f4staging/f4blk_1410e0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1410e4d70
namespace f4m_1410e4d70 {
struct ByteBuffer_1410e4d70 {
    void* vtable;        
    char* data;          
    uint32_t size;       
    uint32_t position;   
};

struct Vec2Source_1410e4d70 {
    uint8_t unk00[0x8];
    float x;             
    float y;             
};

void FUN_140d0a110(ByteBuffer_1410e4d70* buffer, uint32_t newSize);

void FUN_1410e4d70(Vec2Source_1410e4d70* source, ByteBuffer_1410e4d70* buffer)
{
    float x = source->x;
    uint32_t newPosition = buffer->position + 4;
    if (newPosition > buffer->size)
        FUN_140d0a110(buffer, newPosition);
    *reinterpret_cast<float*>(buffer->data + buffer->position) = x;
    buffer->position = newPosition;

    float y = source->y;
    newPosition = buffer->position + 4;
    if (newPosition > buffer->size)
        FUN_140d0a110(buffer, newPosition);
    *reinterpret_cast<float*>(buffer->data + buffer->position) = y;
    buffer->position = newPosition;
}
}   // namespace f4m_1410e4d70

// @f4 0x1410e4e00
namespace f4m_1410e4e00 {
struct Object;

struct Member8_Object
{
	char data[0x4];
};

struct Memberc_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	Memberc_Object kc;
};

void FUN_140d06e20(unsigned __int64, void*, unsigned int, unsigned int);

void FUN_1410e4e00(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_140d06e20(auiArg1, &apThis->k8, 4, 4);
	FUN_140d06e20(auiArg1, &apThis->kc, 4, 4);
}
}   // namespace f4m_1410e4e00

// @f4 0x1410e4e60
namespace f4m_1410e4e60 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void FUN_140006840(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_1410e4e60(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1410e4e60

// @f4 0x1410e4ee0
namespace f4m_1410e4ee0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1410e4ee0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410e4ee0

// @f4 0x1410e4f70
namespace f4m_1410e4f70 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1410e4f70(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1410e4f70

// @f4 0x1410e4f90
namespace f4m_1410e4f90 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_1410e4f90(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_1410e4f90

// @f4 0x1410e4fe0
namespace f4m_1410e4fe0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1410e4fe0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1410e4fe0
