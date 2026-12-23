// src/f4staging/f4blk_1404c0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <utility>

// @f4 0x1404c1040
namespace f4m_1404c1040 {
uint64_t FUN_140152c90(uint32_t);
uint64_t FUN_142936c62(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436e0588[];
extern unsigned char DAT_1436cb140[];

uint64_t FUN_1404c1040(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    const uint64_t callResult1 = FUN_140152c90(value1);
    const uint64_t callResult2 = FUN_142936c62(callResult1, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436e0588), 0);
    return callResult2;
}
}   // namespace f4m_1404c1040

// @f4 0x1404c1080
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1404c1080 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSSoundOutput;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<BGSSoundOutput, 135>* FUN_1404c1080(ConcreteFormFactory<BGSSoundOutput, 135>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSSoundOutput, 135>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404c1080
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404c10f0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1404c10f0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSSoundOutput;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<BGSSoundOutput, 135>* FUN_1404c10f0(ConcreteFormFactory<BGSSoundOutput, 135>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSSoundOutput, 135>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404c10f0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404c1160
namespace f4m_1404c1160 {
struct MemoryManager;
struct SoundModel;
struct BGSSoundOutput;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142c92618[];
extern const void* const DAT_142c92878[];

void FUN_1404c0120(BGSSoundOutput*);
void FUN_141aee090(SoundModel*);
void FUN_140152030(BGSSoundOutput*);
void FUN_141b0f450(MemoryManager*, int32_t* state);
void FUN_141b0f2e0(MemoryManager*, void* memory, bool aligned);

struct SoundModel {
    const void* const* dispatch;
};

struct BGSSoundOutput {
    const void* const* formDispatch;
    uint64_t formState[3];
    SoundModel model;

    BGSSoundOutput* FUN_1404c1160(uint32_t flags);
};

BGSSoundOutput* BGSSoundOutput::FUN_1404c1160(uint32_t flags)
{
    formDispatch = DAT_142c92618;
    model.dispatch = DAT_142c92878;
    FUN_1404c0120(this);
    FUN_141aee090(&model);
    FUN_140152030(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1404c1160

// @f4 0x1404c11f0
namespace f4m_1404c11f0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141aee0b0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1404c11f0(void* object, uint32_t flags)
{
    FUN_141aee0b0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1404c11f0

// @f4 0x1404c1250
namespace f4m_1404c1250 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141aee090(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1404c1250(void* object, uint32_t flags)
{
    FUN_141aee090(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1404c1250

// @f4 0x1404c12b0
namespace f4m_1404c12b0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141aee0b0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1404c12b0(void* object, uint32_t flags)
{
    FUN_141aee0b0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1404c12b0

// @f4 0x1404c1310
namespace f4m_1404c1310 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* FUN_1404c1310(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_1404c1310

// @f4 0x1404c1380
namespace f4m_1404c1380 {
struct Block {
    void* items[32];
    Block* next;
};

struct BlockList {
    uint64_t field_00;
    Block* head;
    Block** headSlot;
    Block* current;
    Block* freeList;
    void** field_28;
    void** cursor;
    uint32_t count;
};

void FUN_141b138c0(BlockList* list, Block* block);

inline void DiscardBlock(BlockList* list, Block* block, Block* next, bool release)
{
    if (block == list->current) {
        list->field_28 = 0;
        list->cursor = 0;
        list->headSlot = &list->head;
        list->current = 0;
    } else {
        list->cursor = reinterpret_cast<void**>(next);
    }
    if (release) {
        FUN_141b138c0(list, block);
    } else {
        block->next = list->freeList;
        list->freeList = list->head;
    }
    list->head = next;
}

// Releases the chained blocks of a list, optionally freeing them.
void FUN_1404c1380(BlockList* list, bool release)
{
    if (list->count != 0) {
        do {
            Block* block = list->head;
            list->cursor += 1;
            if (list->cursor >= block->items + 32)
                DiscardBlock(list, block, block->next, release);
            --list->count;
        } while (list->count != 0);
    }
    if (list->head != 0) {
        do {
            DiscardBlock(list, list->head, list->head->next, release);
        } while (list->head != 0);
    }
    list->current = 0;
    list->field_28 = 0;
    list->cursor = 0;
    list->headSlot = &list->head;
    if (release) {
        while (list->freeList != 0) {
            Block* next = list->freeList->next;
            FUN_141b138c0(list, list->freeList);
            list->freeList = next;
        }
    }
}
}   // namespace f4m_1404c1380

// @f4 0x1404c14d0
namespace f4m_1404c14d0 {
struct QueueBlock
{
    uint8_t payload[0x100];
    QueueBlock* next;
};

struct BlockQueue;
struct QueueBlockPool;
void FUN_141b138c0(BlockQueue* queue, QueueBlock* block);

struct BlockQueue
{
    QueueBlockPool* pool;
    QueueBlock* head;
    QueueBlock** tailLink;
    QueueBlock* tail;
    QueueBlock* recycled;
    uint8_t* writePosition;
    uint8_t* readPosition;
    uint32_t count;

    void FUN_1404c14d0(bool releaseBlock);
};

void BlockQueue::FUN_1404c14d0(bool releaseBlock)
{
    readPosition += 8;
    QueueBlock*& front = head;
    QueueBlock* block = front;
    if (readPosition >= block->payload + sizeof(block->payload))
    {
        QueueBlock* next = block->next;
        if (block == tail)
        {
            tailLink = &front;
            writePosition = 0;
            readPosition = 0;
            tail = 0;
        }
        else
        {
            readPosition = reinterpret_cast<uint8_t*>(next);
        }

        if (releaseBlock)
        {
            FUN_141b138c0(this, block);
        }
        else
        {
            block->next = recycled;
            recycled = front;
        }
        front = next;
    }
    --count;
}
}   // namespace f4m_1404c14d0

// @f4 0x1404c1560
namespace f4m_1404c1560 {

struct DataType {
    float fFadeInStart;
    float fFadeInEnd;
    float fFadeOutStart;
    float fFadeOutEnd;
    uint8_t ucFadeInCurveA[4];
    uint8_t ucFadeOutCurveA[4];
};
struct DynamicAttenuationCharacteristics {
    uint8_t pad_0[8];
    DataType Data;
    uint8_t pad_20[8];
};
struct OLD_ATTN_DATA {
    uint8_t pad_0[4];
    float fMin;
    float fMax;
    uint8_t bNew;
    uint8_t a;
    uint8_t b;
    uint8_t c;
    uint8_t d;
};
extern void FUN_1404c0ac0(DataType*, float, float, uint8_t, uint8_t);

// src: PC_PDB_2019 0x1404c1560
void FUN_1404c1560(OLD_ATTN_DATA* self, DynamicAttenuationCharacteristics& arNewData)
{
    if (self->bNew == 0) {
        FUN_1404c0ac0(&arNewData.Data, self->fMin, self->fMax, self->a, self->c);
        return;
    }

    uint8_t value10 = self->d;
    uint8_t value0f = self->c;
    uint8_t value0e = self->b;
    uint8_t value0d = self->a;
    float value08 = self->fMax;
    float value04 = self->fMin;

    arNewData.Data.fFadeInStart = 0;
    arNewData.Data.fFadeInEnd = 0;
    arNewData.Data.fFadeOutStart = value04;
    arNewData.Data.fFadeOutEnd = value08;
    arNewData.Data.ucFadeInCurveA[0] = 0;
    arNewData.Data.ucFadeInCurveA[1] = 0;
    arNewData.Data.ucFadeInCurveA[2] = 0;
    arNewData.Data.ucFadeInCurveA[3] = 0;
    arNewData.Data.ucFadeOutCurveA[0] = value0d;
    arNewData.Data.ucFadeOutCurveA[1] = value0e;
    arNewData.Data.ucFadeOutCurveA[2] = value0f;
    arNewData.Data.ucFadeOutCurveA[3] = value10;
}
}   // namespace f4m_1404c1560

// @f4 0x1404c15f0
namespace f4m_1404c15f0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

// src: RTTI vtable ??_7BGSSoundOutput@@6B@
extern const void* const DAT_142c92618[];
// src: RTTI vtable ??_7BGSSoundOutput@@6BBSISoundOutputModel@@@
extern const void* const DAT_142c92878[];

// BGSSoundOutput (src: RTTI), 0x50 bytes
struct BGSSoundOutput {
    const void* const* vtable;
    char unknown08[0x12];
    uint8_t field1a;
    char unknown1b[0x05];
    const void* const* vtableBSISoundOutputModel;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint16_t field48;
    char unknown4a[0x06];
};

// base class constructor
void FUN_140151e30(BGSSoundOutput* object);

// src: RTTI (allocates and constructs a BGSSoundOutput)
BGSSoundOutput* CreateBGSSoundOutput()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    BGSSoundOutput* object = static_cast<BGSSoundOutput*>(FUN_141b0efd0(DAT_1438cc980, sizeof(BGSSoundOutput), 0, false));
    if (object) {
        FUN_140151e30(object);
        object->field1a = 0x87;
        object->vtable = DAT_142c92618;
        object->vtableBSISoundOutputModel = DAT_142c92878;
        object->field28 = 0;
        object->field30 = 0;
        object->field38 = 0;
        object->field40 = 0;
        object->field48 = 0;
        return object;
    }
    return 0;
}
}   // namespace f4m_1404c15f0

// @f4 0x1404c16c0
namespace f4m_1404c16c0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSSoundOutput factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSSoundOutputFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x87);
}
}   // namespace f4m_1404c16c0

// @f4 0x1404c16d0
namespace f4m_1404c16d0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404c16d0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404c16d0

// @f4 0x1404c16e0
namespace f4m_1404c16e0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSSoundOutput factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSSoundOutputFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x8);
}
}   // namespace f4m_1404c16e0

// @f4 0x1404c16f0
namespace f4m_1404c16f0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404c16f0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404c16f0

// @f4 0x1404c1700
namespace f4m_1404c1700 {
class BGSSoundOutput;

template <class Form, unsigned FormType, unsigned ObjectType, unsigned ObjectCategory>
class ConcreteObjectFormFactory;

template <>
class ConcreteObjectFormFactory<BGSSoundOutput, 135, 98, 8> {
public:
    virtual unsigned FUN_1404c1700() const;
};

unsigned ConcreteObjectFormFactory<BGSSoundOutput, 135, 98, 8>::FUN_1404c1700() const
{
    return 98;
}
}   // namespace f4m_1404c1700

// @f4 0x1404c1710
namespace f4m_1404c1710 {
void* FUN_1404c1710(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_1404c1710

// @f4 0x1404c1720
namespace f4m_1404c1720 {
void* FUN_1404c1720(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_1404c1720

// @f4 0x1404c1730
namespace f4m_1404c1730 {
uint64_t* FUN_1404c1730(uint64_t* base, uint32_t type, int index)
{
    int slot = 0;
    if (type == 2)
        slot = index + 1;
    return base + slot;
}
}   // namespace f4m_1404c1730

// @f4 0x1404c1750
namespace f4m_1404c1750 {
// src: reasoned - returns the incremented value for selector two, otherwise zero.
unsigned int IncrementForSelectorTwo(const void*, unsigned int selector, unsigned int value)
{
    if (selector == 2)
        return value + 1;
    return 0;
}
}   // namespace f4m_1404c1750

// @f4 0x1404c1760
namespace f4m_1404c1760 {
struct Flags
{
	char pad00[0x40];
	unsigned int uiFlags;
};

unsigned int FUN_1404c1760(const Flags* apThis)
{
	return (apThis->uiFlags >> 1) & 0x1;
}
}   // namespace f4m_1404c1760

// @f4 0x1404c1770
namespace f4m_1404c1770 {
class NiAVObject {
public:
    bool FUN_1404c1770();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::FUN_1404c1770()
{
    return flags == 0;
}
}   // namespace f4m_1404c1770

// @f4 0x1404c1780
namespace f4m_1404c1780 {
struct Record_1404c1780
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned int unk40;
    unsigned int value;
};
bool FUN_1404c1780(const Record_1404c1780* record)
{
    return record->value == 0x1u;
}
}   // namespace f4m_1404c1780

// @f4 0x1404c1790
namespace f4m_1404c1790 {
struct Record_1404c1790
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned int flags;
};
unsigned char FUN_1404c1790(const Record_1404c1790* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 5);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_1404c1790

// @f4 0x1404c17a0
namespace f4m_1404c17a0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint16_t unk40;
    uint8_t unk42;
    uint8_t unk43;
};

unsigned int FUN_1404c17a0(UnkObject* self) {
    return self->unk43;
}
}   // namespace f4m_1404c17a0

// @f4 0x1404c17b0
namespace f4m_1404c17b0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1404c17b0 {
    uint8_t unknown0[56];
    int value;
};

// Reads the value through argument 1.
int FUN_1404c17b0(Owner_1404c17b0* p) { return p->value; }
}   // namespace f4m_1404c17b0

// @f4 0x1404c17c0
namespace f4m_1404c17c0 {
struct Flags
{
	char pad00[0x40];
	unsigned int uiFlags;
};

unsigned int FUN_1404c17c0(const Flags* apThis)
{
	return (apThis->uiFlags >> 2) & 0x1;
}
}   // namespace f4m_1404c17c0

// @f4 0x1404c17d0
namespace f4m_1404c17d0 {
struct Flags
{
	char pad00[0x40];
	unsigned int uiFlags;
};

unsigned int FUN_1404c17d0(const Flags* apThis)
{
	return (apThis->uiFlags >> 3) & 0x1;
}
}   // namespace f4m_1404c17d0

// @f4 0x1404c17f0
namespace f4m_1404c17f0 {
// FUN_1404c17f0: whether the 32-bit value at +0x44 is zero.
// src: reasoned (name unknown)
struct Object_1404c17f0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint32_t unk40;  // 40
    uint32_t value;  // 44

    bool FUN_1404c17f0();
};

bool Object_1404c17f0::FUN_1404c17f0()
{
    return value == 0;
}
}   // namespace f4m_1404c17f0

// @f4 0x1404c1800
namespace f4m_1404c1800 {
struct QueueBlock
{
    unsigned char payload[0x100];
    QueueBlock* next;
};
struct BlockQueue;
void FUN_141b138c0(BlockQueue* queue, QueueBlock* block);

struct BlockQueue
{
    void* allocator;
    QueueBlock* head;
    QueueBlock** tailLink;
    QueueBlock* last;
    QueueBlock* recycled;
    QueueBlock* writeBlock;
    QueueBlock* readBlock;

    void FUN_1404c1800(bool release);
};

void BlockQueue::FUN_1404c1800(bool release)
{
    QueueBlock* front = head;
    QueueBlock* next = front->next;
    if (front == last)
    {
        tailLink = &head;
        writeBlock = 0;
        readBlock = 0;
        last = 0;
    }
    else
        readBlock = next;

    if (release)
    {
        FUN_141b138c0(this, front);
        head = next;
    }
    else
    {
        front->next = recycled;
        std::swap(head, next);
        recycled = next;
    }
}
}   // namespace f4m_1404c1800

// @f4 0x1404c1880
namespace f4m_1404c1880 {
struct PoolBlock_1404c1880
{
    void* items[32];
    PoolBlock_1404c1880* next;
};

struct BlockPool_1404c1880
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_1404c1880** tailLink;
    PoolBlock_1404c1880* current;
    PoolBlock_1404c1880* freeList;
    void** cursor;
    PoolBlock_1404c1880* first;
    uint32_t count;
};

void* FUN_141b138a0(BlockPool_1404c1880* pool, size_t size);

void** FUN_1404c1880(BlockPool_1404c1880* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_1404c1880* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_1404c1880*)FUN_141b138a0(pool, sizeof(PoolBlock_1404c1880));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_1404c1880

// @f4 0x1404c19a0
namespace f4m_1404c19a0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1404c19a0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404c19a0

// @f4 0x1404c19f0
namespace f4m_1404c19f0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_1404c19f0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1404c19f0

// @f4 0x1404c1ac0
namespace f4m_1404c1ac0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    int m28; // +0x28
    uint8_t pad2c[0x4];
    void* m30; // +0x30
    uint8_t pad38[0x8];
    void* m40; // +0x40
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c92ae8[];
extern unsigned char DAT_142c92b58[];
extern unsigned char DAT_1438cc980[];
void FUN_1404be970(Object*);
void* FUN_14072aa20(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(void*);
void* FUN_141b11250(void*);

void FUN_1404c1ac0(Object* apArg1)
{
    void* value = apArg1->m40;
    apArg1->m0 = DAT_142c92b58;
    if (0 != value)
    {
        FUN_14072aa20(value);
        if (2 != DAT_1438cce00)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, value, 0);
    }
    apArg1->m40 = 0;
    apArg1->m30 = DAT_142c92ae8;
    if ((&apArg1->m18)[0])
    {
        FUN_141b111f0(&apArg1->m18);
        apArg1->m28 = 0;
    }
    FUN_141b10fc0(&apArg1->m28);
    FUN_141b11250(&apArg1->m18);
    FUN_1404be970(apArg1);
}
}   // namespace f4m_1404c1ac0

// @f4 0x1404c1b70
namespace f4m_1404c1b70 {
extern uint8_t DAT_1436cb140[];
extern uint8_t DAT_1436d14b0[];
extern uint64_t FUN_140152c90(uint32_t);
extern uint64_t FUN_140153690(uint64_t, uint32_t);
extern void FUN_1401549f0(uint64_t, uint64_t);
extern void FUN_1404be990(void);
extern void FUN_14072aae0(uint64_t, uint64_t);

void FUN_1404c1b70(int64_t argument1,int64_t argument2)
{
  uint64_t value1;
  int buffer8 [2];

  FUN_1404be990();
  buffer8[0] = 0;
  if (((*(int64_t *)(argument1 + 0x48) != 0) &&
      (buffer8[0] = *(int *)(argument1 + 0x48), buffer8[0] != 0)) && (argument2 != 0)) {
    value1 = FUN_140153690((uint64_t)(argument2), (uint32_t)(0xffffffff));
    FUN_1401549f0((uint64_t)(buffer8), (uint64_t)(value1));
    value1 = FUN_140152c90((uint32_t)(buffer8[0]));
    value1 = (uint64_t)__RTDynamicCast((void *)(value1), (int32_t)(0), (void *)(DAT_1436cb140), (void *)(DAT_1436d14b0), (int)(0));
    *(uint64_t *)(argument1 + 0x48) = value1;
  }
  if (*(int64_t *)(argument1 + 0x40) != 0) {
    FUN_14072aae0((uint64_t)(*(int64_t *)(argument1 + 0x40)), (uint64_t)(argument2));
  }
  return;
}
}   // namespace f4m_1404c1b70

// @f4 0x1404c1f00
namespace f4m_1404c1f00 {
extern int DAT_1459d9c30;
void FUN_141b10470(void*, const char*, int, int);

int FUN_1404c1f00()
{
    if (DAT_1459d9c30 == 0)
    {
        FUN_141b10470(&DAT_1459d9c30, "BGSStandardSoundDef", 0, 0);
    }
    return DAT_1459d9c30;
}
}   // namespace f4m_1404c1f00

// @f4 0x1404c1f40
namespace f4m_1404c1f40 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

unsigned int FUN_1404c1f40(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404c1f40

// @f4 0x1404c1f50
namespace f4m_1404c1f50 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
    uint8_t unk09;
};

unsigned int FUN_1404c1f50(UnkObject* self) {
    return self->unk09;
}
}   // namespace f4m_1404c1f50

// @f4 0x1404c1f60
namespace f4m_1404c1f60 {
struct UnkObject {
    uint64_t unk00;
    uint16_t unk08;
    uint8_t unk0A;
};

unsigned int FUN_1404c1f60(UnkObject* self) {
    return self->unk0A;
}
}   // namespace f4m_1404c1f60

// @f4 0x1404c1f70
namespace f4m_1404c1f70 {
struct UnkObject {
    uint64_t unk00;
    uint16_t unk08;
    uint8_t unk0A;
    uint8_t unk0B;
};

unsigned int FUN_1404c1f70(UnkObject* self) {
    return self->unk0B;
}
}   // namespace f4m_1404c1f70

// @f4 0x1404c1f80
namespace f4m_1404c1f80 {
struct UnkObject {
    uint64_t unk00;
    uint32_t unk08;
    uint16_t unk0C;
};

unsigned int FUN_1404c1f80(UnkObject* self) {
    return self->unk0C;
}
}   // namespace f4m_1404c1f80

// @f4 0x1404c1f90
namespace f4m_1404c1f90 {
extern float DAT_142c48d68;

struct VirtualObject
{
    virtual void unknown000();
    virtual float unknown008();
};

struct Inner
{
    uint8_t unknown000[0x28];
    VirtualObject* unknown028;
    uint8_t unknown030[0x10];
    uint8_t unknown040;
};

struct Outer
{
    uint8_t unknown000[0x48];
    Inner* unknown048;
};

float FUN_1404c1f90(Outer* outer)
{
    Inner* inner = outer->unknown048;
    float result = DAT_142c48d68;
    if (inner != NULL && (inner->unknown040 & 1) != 0)
    {
        VirtualObject* object = inner->unknown028;
        if (object != NULL)
            result = object->unknown008();
    }
    return result;
}
}   // namespace f4m_1404c1f90

// @f4 0x1404c1fc0
namespace f4m_1404c1fc0 {
struct ObjectState_1404c1fc0 {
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
    uint32_t flags;
};

bool FUN_1404c1fc0(const ObjectState_1404c1fc0* state) {
    return (state->flags & 0x3800) != 0;
}
}   // namespace f4m_1404c1fc0

// @f4 0x1404c1fe0
namespace f4m_1404c1fe0 {
extern int DAT_1459d9c30;
void FUN_141b10470(void*, const char*, int, int);

int FUN_1404c1fe0()
{
    if (DAT_1459d9c30 == 0)
    {
        FUN_141b10470(&DAT_1459d9c30, "BGSStandardSoundDef", 0, 0);
    }
    return DAT_1459d9c30;
}
}   // namespace f4m_1404c1fe0
