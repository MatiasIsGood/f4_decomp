// src/f4staging/f4blk_1400b0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include "BSTArray.h"

// @f4 0x1400bc140
namespace f4m_1400bc140 {
// Stand-in for one entry of the linked list stored at object + 0x18: the 64-bit
// key compared by the removal helper and the link to the next entry.
struct ListEntry_1400bc140 {
    uint64_t key;                       // +0x00: key compared against the caller's value
    ListEntry_1400bc140* next;          // +0x08: next entry
};

// Stand-in for the object whose field at +0x18 starts the list.
struct Obj_1400bc140 {
    uint64_t unk00;                     // +0x00
    uint64_t unk08;                     // +0x08
    uint64_t unk10;                     // +0x10
    ListEntry_1400bc140 field18;        // +0x18: list head
};

// Per-thread guard: .tls + 0x9c0 (template VA 0x146a8c9c0).
extern __declspec(thread) int DAT_146a8c9c0[1];

// Removes the entry whose key equals *key from the list; a nonzero callback is
// invoked with the removed entry and the context instead of the default free.
extern void FUN_1400b4400(void* list, const void* key, void (*callback)(void*, void*), void* context);

// src: reasoned name (guard-wrapped list removal, no RTTI provenance)
void FUN_1400bc140(Obj_1400bc140* self, uint64_t key)
{
    int saved = DAT_146a8c9c0[0];
    DAT_146a8c9c0[0] = 0x5e;
    FUN_1400b4400(&self->field18, &key, 0, 0);
    DAT_146a8c9c0[0] = saved;
}
}   // namespace f4m_1400bc140

// @f4 0x1400bc1a0
namespace f4m_1400bc1a0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_1400bc1a0
{
    explicit ScopedMemoryContext_1400bc1a0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_1400bc1a0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct ListNode_1400bc1a0
{
    ListNode_1400bc1a0(void* i) throw() { next = 0; item = i; }
    void* item;
    ListNode_1400bc1a0* next;
};

struct ListOwner_1400bc1a0
{
    char pad00[0x18];
    ListNode_1400bc1a0 list;    // 0x18
};

void FUN_1400bc1a0(ListOwner_1400bc1a0* self, void* item)
{
    ScopedMemoryContext_1400bc1a0 scope(0x5e);
    ListNode_1400bc1a0* head = &self->list;
    for (ListNode_1400bc1a0* node = head; node; node = node->next)
    {
        if (node->item == item)
            return;
    }
    if (item)
    {
        if (head->item)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x10, 0, false);
            ListNode_1400bc1a0* node = memory ? new (memory) ListNode_1400bc1a0(head->item) : 0;
            node->next = head->next;
            head->next = node;
        }
        head->item = item;
    }
}
}   // namespace f4m_1400bc1a0

// @f4 0x1400bc290
namespace f4m_1400bc290 {
// One node of the reference list: the referenced object and the next link.
struct WaterRefNode {
    void* m_item;
    WaterRefNode* m_pkNext;
};

// ExtraLitWaterRefs  // src: PDB 1.10.155
struct ExtraLitWaterRefs {
    char pad0[0x18];
    WaterRefNode RefList;
};

// CompareImpl  // src: PDB 1.10.155
char FUN_1400bc290(ExtraLitWaterRefs* this_, const ExtraLitWaterRefs* arCompare) {
    WaterRefNode* pRefList = &this_->RefList;
    int otherCount = 0;
    int thisCount = 0;
    for (WaterRefNode* node = pRefList; node != nullptr; node = node->m_pkNext) {
        void* item = node->m_item;
        if (item != nullptr)
            ++thisCount;
    }

    const WaterRefNode* compareCursor = &arCompare->RefList;
    for (const WaterRefNode* node = compareCursor; node != nullptr; node = node->m_pkNext) {
        if (node->m_item != nullptr)
            ++otherCount;
    }

    if (thisCount != otherCount)
        return 1;

    const WaterRefNode* compareNode = compareCursor;
    if (compareNode != nullptr) {
        do {
            if (compareNode->m_pkNext == nullptr && compareNode->m_item == nullptr)
                break;
            WaterRefNode* refListHead = &this_->RefList;
            WaterRefNode* search = refListHead;
            if (refListHead == nullptr)
                return 1;
            void* targetItem = compareNode->m_item;
            while (search->m_item != targetItem && (search = search->m_pkNext) != nullptr)
                ;
            if (search == nullptr)
                return 1;
            compareNode = compareNode->m_pkNext;
        } while (compareNode != nullptr);
    }
    return 0;
}
}   // namespace f4m_1400bc290

// @f4 0x1400bc320
namespace f4m_1400bc320 {
// src: RTTI vtable ??_7ExtraLevCreaModifier@@6B@ = 0x142c53570 in f4decomp_symbols.json
extern "C" char DAT_142c53570[];

struct ExtraLevCreaModifier {
    void*            vtbl;  // 0x00
    unsigned __int64 f08;   // 0x08
    unsigned short   f10;   // 0x10
    unsigned char    f12;   // 0x12
    unsigned char    unk13; // 0x13
    unsigned char    unk14; // 0x14
    unsigned char    unk15; // 0x15
    unsigned char    unk16; // 0x16
    unsigned char    unk17; // 0x17
    int              f18;   // 0x18
};

ExtraLevCreaModifier* FUN_1400bc320(ExtraLevCreaModifier* self) {
    self->f12 = 0x1e;
    self->f18 = 4;
    self->f08 = 0;
    self->f10 = 0;
    self->vtbl = DAT_142c53570;
    return self;
}
}   // namespace f4m_1400bc320

// @f4 0x1400bc350
namespace f4m_1400bc350 {
// src: DAT_1436d2928 is the table of four value-type records; +8 holds the float
extern "C" char DAT_1436d2928[];
// src: DAT_142c48d60 is the default float returned for out-of-range indices
extern "C" float DAT_142c48d60;

struct Record350 {
    void* f00; // 0x00
    float f08; // 0x08
};

// src: value-type table lookup, with a default for out-of-range indices
float FUN_1400bc350(int idx) {
    Record350** table = (Record350**)DAT_1436d2928;
    if ((unsigned)idx <= 3) return table[idx]->f08;
    return DAT_142c48d60;
}
}   // namespace f4m_1400bc350

// @f4 0x1400bc380
namespace f4m_1400bc380 {
// src: DAT_1436d2928 is the table of four value-type records; +8 holds the float
extern "C" char DAT_1436d2928[];
// src: DAT_142c48d60 is the default float returned for out-of-range indices
extern "C" float DAT_142c48d60;

struct Record380 {
    void* f00; // 0x00
    float f08; // 0x08
};

// src: holder carries the table index at +0x18
struct Holder380 {
    unsigned char pad[0x18];
    int           idx; // 0x18
};

// src: value-type table lookup, with a default for out-of-range indices
float FUN_1400bc380(Holder380* self) {
    int idx = self->idx;
    Record380** table = (Record380**)DAT_1436d2928;
    if ((unsigned)idx <= 3) return table[idx]->f08;
    return DAT_142c48d60;
}
}   // namespace f4m_1400bc380

// @f4 0x1400bc3b0
namespace f4m_1400bc3b0 {
// src: holder carries the selector at +0x18
struct Holder3b0 {
    unsigned char pad[0x18];
    int           idx; // 0x18
};

// src: map the value-type selector to a compact code
int FUN_1400bc3b0(Holder3b0* self) {
    switch (self->idx) {
    case 0: return 1;
    case 3: return 2;
    case 4: return 0;
    default: return -1;
    }
}
}   // namespace f4m_1400bc3b0

// @f4 0x1400bc3e0
namespace f4m_1400bc3e0 {
bool FUN_1400bc3e0(char* apA, char* apB)
{
	return *reinterpret_cast<int*>(apB + 0x18) != *reinterpret_cast<int*>(apA + 0x18);
}
}   // namespace f4m_1400bc3e0

// @f4 0x1400bc3f0
namespace f4m_1400bc3f0 {
struct Global_1400bc3f0
{
    char pad00[0x360];
    uint32_t flags;         // 0x360
    bool IsBit1() const { return (flags >> 1) & 1; }
};

extern Global_1400bc3f0* DAT_145a73360;
extern void* DAT_1458d0788;

bool FUN_140153cc0(void* obj) throw();
void FUN_140d14c30(void* manager, void* obj) throw();

class BSExtraData
{
public:
    virtual ~BSExtraData() throw() {}

    BSExtraData* next;        // 0x08
};

class ExtraPoison : public BSExtraData
{
public:
    virtual ~ExtraPoison() throw();

    char pad10[0x10];
    void* poison;           // 0x20
};

ExtraPoison::~ExtraPoison() throw()
{
    if (poison)
    {
        if (FUN_140153cc0(poison))
        {
            Global_1400bc3f0* g = DAT_145a73360;
            if (!g || !g->IsBit1())
                FUN_140d14c30(DAT_1458d0788, poison);
        }
        poison = 0;
    }
}
}   // namespace f4m_1400bc3f0

// @f4 0x1400bc460
namespace f4m_1400bc460 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* FUN_1400bc460(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_1400bc460

// @f4 0x1400bc470
namespace f4m_1400bc470 {
struct Object;
struct Type_145a73360;

struct Object
{
	char pad00[0x20];
	unsigned __int64 u20;
};

struct Type_145a73360
{
	char pad00[0x360];
	unsigned int u360;
};

extern Type_145a73360* DAT_145a73360;
extern unsigned __int64 DAT_1458d0788;
unsigned char FUN_140153cc0(unsigned __int64);
void FUN_140d14c30(unsigned __int64, unsigned __int64);
void FUN_140d14a80(unsigned __int64, unsigned __int64);

void FUN_1400bc470(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 v0 = apThis->u20;
	if (auiArg1 != v0)
	{
	if (v0)
	{
	unsigned char r0 = FUN_140153cc0(v0);
	if ((unsigned char)r0)
	{
	Type_145a73360* v1 = DAT_145a73360;
	if (!v1 || !((unsigned char)(v1->u360 >> 1) & 1))
	{
	FUN_140d14c30(DAT_1458d0788, apThis->u20);
	}
	}
	}
	apThis->u20 = auiArg1;
	if (auiArg1)
	{
	unsigned char r2 = FUN_140153cc0(auiArg1);
	if ((unsigned char)r2)
	{
	Type_145a73360* v2 = DAT_145a73360;
	if (!v2 || !((unsigned char)(DAT_145a73360->u360 >> 1) & 1))
	{
	FUN_140d14a80(DAT_1458d0788, apThis->u20);
	}
	}
	}
	}
}
}   // namespace f4m_1400bc470

// @f4 0x1400bc510
namespace f4m_1400bc510 {
// src: layout of the ExtraData comparison pair (offsets from the game)
struct Pair510 {
    unsigned char  pad00[0x18]; // 0x00..0x17
    int            f18;         // 0x18
    unsigned char  pad1c[4];    // 0x1c..0x1f
    void*          f20;         // 0x20
};

// src: inequality test shared by the Extra* value types
bool FUN_1400bc510(Pair510* a, Pair510* b) {
    return b->f20 != a->f20 || b->f18 != a->f18;
}
}   // namespace f4m_1400bc510

// @f4 0x1400bc530
namespace f4m_1400bc530 {
// src: layout of the ExtraData comparison pair (offsets from the game)
struct Pair530 {
    unsigned char  pad00[0x18]; // 0x00..0x17
    unsigned short f18;         // 0x18
    unsigned char  f1a;         // 0x1a
    unsigned char  pad1b[5];    // 0x1b..0x1f
    void*          f20;         // 0x20
};

// src: inequality test shared by the Extra* value types
bool FUN_1400bc530(Pair530* a, Pair530* b) {
    return b->f20 != a->f20 || b->f18 != a->f18 || b->f1a != a->f1a;
}
}   // namespace f4m_1400bc530

// @f4 0x1400bc560
namespace f4m_1400bc560 {
uint64_t FUN_141b41d40(uint64_t);

extern unsigned char DAT_142c53590[];

uint64_t FUN_1400bc560(uint64_t arg1)
{
    *reinterpret_cast<uint8_t*>(arg1 + 0x12) = 0x40;
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint16_t*>(arg1 + 0x10) = static_cast<uint16_t>(0);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c53590);
    FUN_141b41d40((arg1 + 0x18));
    return arg1;
}
}   // namespace f4m_1400bc560

// @f4 0x1400bc5a0
namespace f4m_1400bc5a0 {
uint64_t FUN_141b41e60(uint64_t);

extern unsigned char DAT_142c53590[];
extern unsigned char DAT_142c4bdf0[];

uint64_t FUN_1400bc5a0(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 0x18) - 0x18) = reinterpret_cast<uintptr_t>(DAT_142c53590);
    FUN_141b41e60((arg1 + 0x18));
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c4bdf0);
    return reinterpret_cast<uintptr_t>(DAT_142c4bdf0);
}
}   // namespace f4m_1400bc5a0

// @f4 0x1400bc5e0
namespace f4m_1400bc5e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void FUN_141b41e70(void*);

void FUN_1400bc5e0(Object* apArg1)
{
    FUN_141b41e70(&apArg1->m18);
}
}   // namespace f4m_1400bc5e0

// @f4 0x1400bc5f0
namespace f4m_1400bc5f0 {
class BSExtraData
{
public:
    virtual ~BSExtraData();
private:
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool FUN_1400bc5f0(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::FUN_1400bc5f0(const BSExtraData& other) const
{
    return static_cast<const ExtraCellGodRays&>(other).godRays != godRays;
}
}   // namespace f4m_1400bc5f0

// @f4 0x1400bc610
namespace f4m_1400bc610 {
template<class T> struct Field
{
    T value;
    Field() : value(0) {}
    Field(T v) : value(v) {}
};

// src: RTTI
class BSExtraData
{
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;   // 08
    uint16_t flags;      // 10
    uint8_t type;        // 12
};

extern uint32_t DAT_1438cce04;

struct ObjectRefHandle
{
    uint32_t handle;
    ObjectRefHandle() : handle(0) {}
};

// src: RTTI
class ExtraSpawnContainer : public BSExtraData
{
public:
    ExtraSpawnContainer();
    virtual ~ExtraSpawnContainer();

    ObjectRefHandle container;   // 18
};

ExtraSpawnContainer::ExtraSpawnContainer() : BSExtraData(0x43)
{
    container.handle = DAT_1438cce04;
}
}   // namespace f4m_1400bc610

// @f4 0x1400bc640
namespace f4m_1400bc640 {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const DAT_142c4bdf0[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData_1400bc640(BSExtraData* object)
{
    object->vtable = DAT_142c4bdf0;
}
}   // namespace f4m_1400bc640

// @f4 0x1400bc660
namespace f4m_1400bc660 {
bool FUN_1400bc660(char* apA, char* apB)
{
	return *reinterpret_cast<int*>(apB + 0x18) != *reinterpret_cast<int*>(apA + 0x18);
}
}   // namespace f4m_1400bc660

// @f4 0x1400bc670
namespace f4m_1400bc670 {
// src: RTTI vtable ??_7ExtraAcousticParent@@6B@ = 0x142c535d0 in f4decomp_symbols.json
extern "C" char DAT_142c535d0[];
// src: global DAT_1438cce04 read by this constructor
extern "C" int DAT_1438cce04;
struct ExtraAcousticParent {
    void*            vtbl;  // 0x00
    unsigned __int64 f08;   // 0x08
    unsigned short   f10;   // 0x10
    unsigned char    f12;   // 0x12
    unsigned char    unk13; // 0x13
    unsigned char    unk14; // 0x14
    unsigned char    unk15; // 0x15
    unsigned char    unk16; // 0x16
    unsigned char    unk17; // 0x17
    int              f18;   // 0x18
    
};

ExtraAcousticParent* FUN_1400bc670(ExtraAcousticParent* self) {
    self->f12 = 0xbc;
    self->f08 = 0;
    self->f10 = 0;
    self->vtbl = DAT_142c535d0;
    self->f18 = DAT_1438cce04;
    return self;
}
}   // namespace f4m_1400bc670

// @f4 0x1400bc6a0
namespace f4m_1400bc6a0 {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const DAT_142c4bdf0[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData_1400bc6a0(BSExtraData* object)
{
    object->vtable = DAT_142c4bdf0;
}
}   // namespace f4m_1400bc6a0

// @f4 0x1400bc6c0
namespace f4m_1400bc6c0 {
bool FUN_1400bc6c0(char* apA, char* apB)
{
	return *reinterpret_cast<int*>(apB + 0x18) != *reinterpret_cast<int*>(apA + 0x18);
}
}   // namespace f4m_1400bc6c0

// @f4 0x1400bc6d0
namespace f4m_1400bc6d0 {
// src: RTTI vtable ??_7ExtraEmittanceSource@@6B@ = 0x142c535f0 in f4decomp_symbols.json
extern "C" char DAT_142c535f0[];

struct ExtraEmittanceSource {
    void*            vtbl;  // 0x00
    unsigned __int64 f08;   // 0x08
    unsigned short   f10;   // 0x10
    unsigned char    f12;   // 0x12
    unsigned char    unk13; // 0x13
    unsigned char    unk14; // 0x14
    unsigned char    unk15; // 0x15
    unsigned char    unk16; // 0x16
    unsigned char    unk17; // 0x17
    void*            f18;   // 0x18
    
};

ExtraEmittanceSource* FUN_1400bc6d0(ExtraEmittanceSource* self) {
    self->f12 = 0x63;
    self->f08 = 0;
    self->vtbl = DAT_142c535f0;
    self->f10 = 0;
    self->f18 = 0;
    return self;
}
}   // namespace f4m_1400bc6d0

// @f4 0x1400bc700
namespace f4m_1400bc700 {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const DAT_142c4bdf0[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData_1400bc700(BSExtraData* object)
{
    object->vtable = DAT_142c4bdf0;
}
}   // namespace f4m_1400bc700

// @f4 0x1400bc720
namespace f4m_1400bc720 {
class BSExtraData
{
public:
    virtual ~BSExtraData();
private:
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool FUN_1400bc720(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::FUN_1400bc720(const BSExtraData& other) const
{
    return static_cast<const ExtraCellGodRays&>(other).godRays != godRays;
}
}   // namespace f4m_1400bc720

// @f4 0x1400bc740
namespace f4m_1400bc740 {
// src: RTTI vtable ??_7ExtraMultiBoundData@@6B@ = 0x142c53610 in f4decomp_symbols.json
extern "C" char DAT_142c53610[];

struct ExtraMultiBoundData {
    void*            vtbl;  // 0x00
    unsigned __int64 f08;   // 0x08
    unsigned short   f10;   // 0x10
    unsigned char    f12;   // 0x12
    unsigned char    unk13; // 0x13
    unsigned char    unk14; // 0x14
    unsigned char    unk15; // 0x15
    unsigned char    unk16; // 0x16
    unsigned char    unk17; // 0x17
    void*            f18;   // 0x18
    
};

ExtraMultiBoundData* FUN_1400bc740(ExtraMultiBoundData* self) {
    self->f12 = 0x5f;
    self->f08 = 0;
    self->vtbl = DAT_142c53610;
    self->f10 = 0;
    self->f18 = 0;
    return self;
}
}   // namespace f4m_1400bc740

// @f4 0x1400bc770
namespace f4m_1400bc770 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142c53610[];
extern void* DAT_142c4bdf0[];
void FUN_141b0f450(void*, void*);

void FUN_1400bc770(Object* apThis)
{
	unsigned __int64 v0 = apThis->u18;
	apThis->pVtable = DAT_142c53610;
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	apThis->pVtable = DAT_142c4bdf0;
}
}   // namespace f4m_1400bc770

// @f4 0x1400bc7e0
namespace f4m_1400bc7e0 {
class BSExtraData
{
public:
    virtual ~BSExtraData();
private:
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

struct MapMarkerData;
extern bool FUN_1400dee20(const MapMarkerData* marker, const MapMarkerData* other);

class ExtraMapMarker : public BSExtraData
{
public:
    bool FUN_1400bc7e0(const BSExtraData& other) const;
private:
    MapMarkerData* mapMarkerData;
};

bool ExtraMapMarker::FUN_1400bc7e0(const BSExtraData& other) const
{
    return FUN_1400dee20(mapMarkerData, static_cast<const ExtraMapMarker&>(other).mapMarkerData);
}
}   // namespace f4m_1400bc7e0

// @f4 0x1400bc800
namespace f4m_1400bc800 {
// src: RTTI vtable ??_7ExtraMultiBoundRef@@6B@ = 0x142c53630 in f4decomp_symbols.json
extern "C" char DAT_142c53630[];

struct ExtraMultiBoundRef {
    void*            vtbl;  // 0x00
    unsigned __int64 f08;   // 0x08
    unsigned short   f10;   // 0x10
    unsigned char    f12;   // 0x12
    unsigned char    unk13; // 0x13
    unsigned char    unk14; // 0x14
    unsigned char    unk15; // 0x15
    unsigned char    unk16; // 0x16
    unsigned char    unk17; // 0x17
    void*            f18;   // 0x18
    
};

ExtraMultiBoundRef* FUN_1400bc800(ExtraMultiBoundRef* self) {
    self->f12 = 0x60;
    self->f08 = 0;
    self->vtbl = DAT_142c53630;
    self->f10 = 0;
    self->f18 = 0;
    return self;
}
}   // namespace f4m_1400bc800

// @f4 0x1400bc830
namespace f4m_1400bc830 {
class BSExtraData
{
public:
    virtual ~BSExtraData();
private:
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool FUN_1400bc830(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::FUN_1400bc830(const BSExtraData& other) const
{
    return static_cast<const ExtraCellGodRays&>(other).godRays != godRays;
}
}   // namespace f4m_1400bc830

// @f4 0x1400bc850
namespace f4m_1400bc850 {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraMultiBound : BSExtraData { W<void*> m18; ExtraMultiBound(); virtual ~ExtraMultiBound(); };
ExtraMultiBound::ExtraMultiBound() : BSExtraData(0x5e), m18(0) {}
}   // namespace f4m_1400bc850

// @f4 0x1400bc880
namespace f4m_1400bc880 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	void** pVtable;
	char pad08[0x10];
	NiRefObject* p18;
};
extern void* DAT_142c53650[];
extern void* DAT_142c4bdf0[];

void FUN_1400bc880(Object* apThis)
{
	apThis->pVtable = DAT_142c53650;
	if (NiRefObject* p18 = apThis->p18)
	{
		if (_InterlockedDecrement(&p18->m_uiRefCount) == 0)
			p18->DeleteThis();
	}
	apThis->pVtable = DAT_142c4bdf0;
}
}   // namespace f4m_1400bc880

// @f4 0x1400bc8c0
namespace f4m_1400bc8c0 {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraPortal : BSExtraData { W<void*> m18; ExtraPortal(); virtual ~ExtraPortal(); };
ExtraPortal::ExtraPortal() : BSExtraData(0x74), m18(0) {}
}   // namespace f4m_1400bc8c0

// @f4 0x1400bc8f0
namespace f4m_1400bc8f0 {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraRoom : BSExtraData { W<void*> m18; ExtraRoom(); virtual ~ExtraRoom(); };
ExtraRoom::ExtraRoom() : BSExtraData(0x75), m18(0) {}
}   // namespace f4m_1400bc8f0

// @f4 0x1400bc920
namespace f4m_1400bc920 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	void** pVtable;
	char pad08[0x10];
	NiRefObject* p18;
};
extern void* DAT_142c53690[];
extern void* DAT_142c4bdf0[];

void FUN_1400bc920(Object* apThis)
{
	apThis->pVtable = DAT_142c53690;
	if (NiRefObject* p18 = apThis->p18)
	{
		if (_InterlockedDecrement(&p18->m_uiRefCount) == 0)
			p18->DeleteThis();
	}
	apThis->pVtable = DAT_142c4bdf0;
}
}   // namespace f4m_1400bc920

// @f4 0x1400bc960
namespace f4m_1400bc960 {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraOcclusionShape : BSExtraData { W<void*> m18; ExtraOcclusionShape(); virtual ~ExtraOcclusionShape(); };
ExtraOcclusionShape::ExtraOcclusionShape() : BSExtraData(0x6d), m18(0) {}
}   // namespace f4m_1400bc960

// @f4 0x1400bc990
namespace f4m_1400bc990 {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraItemDropper : BSExtraData { W<unsigned int> m18; ExtraItemDropper(); virtual ~ExtraItemDropper(); };
ExtraItemDropper::ExtraItemDropper() : BSExtraData(0x38), m18(0) {}
}   // namespace f4m_1400bc990

// @f4 0x1400bc9c0
namespace f4m_1400bc9c0 {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraDroppedItemList : BSExtraData { unsigned int m18; char pad0[4]; W<void*> m20; ExtraDroppedItemList(); virtual ~ExtraDroppedItemList(); };
ExtraDroppedItemList::ExtraDroppedItemList() : BSExtraData(0x39), m18(0), m20(0) {}
}   // namespace f4m_1400bc9c0

// @f4 0x1400bc9f0
namespace f4m_1400bc9f0 {
class MemoryManager {
public:
    void Deallocate(void* p, bool aligned) throw();
};
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* heap, int* state) throw();

static inline void HeapFree(void* p) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(p, false);
}

class BSExtraData {
public:
    virtual ~BSExtraData() {}
    BSExtraData* next; // 08
    uint16_t flags;    // 10
    uint8_t type;      // 12
};

void FUN_1400aa980(void* p) throw();

class ExtraDroppedItemList : public BSExtraData {
public:
    virtual ~ExtraDroppedItemList();
    BSSimpleList<uint32_t> items; // 18
};

// src: RTTI (ExtraDroppedItemList destructor)
ExtraDroppedItemList::~ExtraDroppedItemList()
{
    BSSimpleList<uint32_t>* list = &items;
    while (list->m_pkNext) {
        BSSimpleList<uint32_t>* rest = list->m_pkNext->m_pkNext;
        list->m_pkNext->m_pkNext = 0;
        BSSimpleList<uint32_t>* node = list->m_pkNext;
        if (node) {
            FUN_1400aa980(node);
            HeapFree(node);
        }
        list->m_pkNext = rest;
    }
    list->m_item = 0;
    FUN_1400aa980(&list->m_item);
}
}   // namespace f4m_1400bc9f0

// @f4 0x1400bcab0
namespace f4m_1400bcab0 {
// Stand-in for the extra-data base (inline constructor taking the type byte).
class ExtraDataBase_1400bcab0
{
public:
    explicit ExtraDataBase_1400bcab0(uint8_t extraType) : next(0), flags(0), type(extraType) {}
    virtual ~ExtraDataBase_1400bcab0();

    ExtraDataBase_1400bcab0* next;   // 0x08
    uint16_t flags;                  // 0x10
    uint8_t type;                    // 0x12
};

struct AnimationPtr_1400bcab0
{
    void* pointer;

    AnimationPtr_1400bcab0() : pointer(0) {}
};

// src: RTTI (vtable ??_7ExtraSavedAnimation@@6B@); extra data type 0x41.
class ExtraSavedAnimation : public ExtraDataBase_1400bcab0
{
public:
    ExtraSavedAnimation();
    virtual ~ExtraSavedAnimation();

    AnimationPtr_1400bcab0 animation;   // 0x18
};

ExtraSavedAnimation::ExtraSavedAnimation() : ExtraDataBase_1400bcab0(0x41)
{
}
}   // namespace f4m_1400bcab0

// @f4 0x1400bcb50
namespace f4m_1400bcb50 {
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980[];
extern "C" void FUN_141b0f450(void*, void*);
extern "C" void FUN_141b0f2e0(void*, void*, void*);
struct S { char pad[0x18]; void* field18; };

void FUN_1400bcb50(S* self)
{
    void* p = self->field18;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, p, nullptr);
    self->field18 = nullptr;
}
}   // namespace f4m_1400bcb50

// @f4 0x1400bcbb0
namespace f4m_1400bcbb0 {
struct Ptr { void* p; Ptr() : p(0) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraSavedHavokData : BSExtraData { Ptr data; ExtraSavedHavokData(); virtual ~ExtraSavedHavokData(); };
ExtraSavedHavokData::ExtraSavedHavokData() : BSExtraData(0x3c) {  }
}   // namespace f4m_1400bcbb0

// @f4 0x1400bcc50
namespace f4m_1400bcc50 {
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980[];
extern "C" void FUN_141b0f450(void*, void*);
extern "C" void FUN_141b0f2e0(void*, void*, void*);
struct S { char pad[0x18]; void* field18; };

void FUN_1400bcc50(S* self)
{
    void* p = self->field18;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, p, nullptr);
    self->field18 = nullptr;
}
}   // namespace f4m_1400bcc50

// @f4 0x1400bcde0
namespace f4m_1400bcde0 {
struct Object;

struct Object
{
	char pad00[0x28];
	unsigned int u28;
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_1400bce40(Object*);

unsigned int FUN_1400bcde0(Object* apThis)
{
	unsigned int v0 = DAT_146a8c9c0;
	DAT_146a8c9c0 = 0x5e;
	FUN_1400bce40(apThis);
	unsigned int v1 = apThis->u28;
	DAT_146a8c9c0 = v0;
	return v1;
}
}   // namespace f4m_1400bcde0

// @f4 0x1400bce40
namespace f4m_1400bce40 {
// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.  src: reasoned name
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

// src: reasoned name (the AI clock AITimeStamp values are measured against)
extern float DAT_145ac7a08;
// src: reasoned name (how long a friendly hit is remembered)
extern float DAT_14371a868;

// src: PC_PDB_2019 (AITimeStamp)
class AITimeStamp
{
public:
    float GetElapsed() const { return DAT_145ac7a08 - fTime; }

    float fTime;
};

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>, reduced)
template <class T>
class BSTArray
{
public:
    T& operator[](uint32_t index) { return ((T*)allocator.data)[index]; }
    uint32_t GetSize() const { return base.size; }

    void RemoveFast(uint32_t index, uint32_t count = 1)
    {
        uint32_t moveCount = count;
        uint32_t tail = base.size - index - count;
        if (tail < count)
            moveCount = tail;
        base.MoveItems(allocator.data, index, base.size - moveCount, moveCount, sizeof(T));
        base.size -= count;
    }

    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};

// src: PC_PDB_2019 (BSExtraData, reduced)
class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;         // 08
    uint16_t usFlags;           // 10
    uint8_t eType;              // 12
};

// src: PC_PDB_2019 (ExtraFriendHits)
class ExtraFriendHits : public BSExtraData
{
public:
    void RemoveOldHits() throw();

    BSTArray<AITimeStamp> Hits;   // 18
};

// src: PC_PDB_2019 0x1400bce40
void ExtraFriendHits::RemoveOldHits()
{
    MemoryContextScope scope(0x5e);
    for (uint32_t i = 0; i < Hits.GetSize(); ++i)
    {
        AITimeStamp hit = Hits[i];
        if (hit.GetElapsed() > DAT_14371a868)
        {
            Hits.RemoveFast(i);
            --i;
        }
    }
}
}   // namespace f4m_1400bce40

// @f4 0x1400bcf20
namespace f4m_1400bcf20 {
class ExtraRefractionProperty  // src: RTTI ??_7ExtraRefractionProperty@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint8_t pad[5];
    float unk18;
    virtual ~ExtraRefractionProperty() {}
    ExtraRefractionProperty() {}
};

ExtraRefractionProperty* FUN_1400bcf20(ExtraRefractionProperty* self, float a)
{
    self->type = 0x47;
    self->unk18 = a;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraRefractionProperty::ExtraRefractionProperty();
    return self;
}
}   // namespace f4m_1400bcf20

// @f4 0x1400bcf50
namespace f4m_1400bcf50 {
// src: RTTI
class BSExtraData {
public:
    BSExtraData(uint8_t type) : next(nullptr), unk10(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t unk10;
    uint8_t type;
};

// The world space or cell an actor starts in.  src: RTTI
class ExtraStartingWorldOrCell : public BSExtraData {
public:
    ExtraStartingWorldOrCell();
    virtual ~ExtraStartingWorldOrCell();

    void* startingWorldOrCell;
};

ExtraStartingWorldOrCell::ExtraStartingWorldOrCell() : BSExtraData(0x48), startingWorldOrCell(nullptr)
{
}
}   // namespace f4m_1400bcf50

// @f4 0x1400bcf80
namespace f4m_1400bcf80 {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraEditorRef3DData : BSExtraData { void* m18; W<void*> m20; ExtraEditorRef3DData(); virtual ~ExtraEditorRef3DData(); };
ExtraEditorRef3DData::ExtraEditorRef3DData() : BSExtraData(0x4a), m18(0), m20(0) {}
}   // namespace f4m_1400bcf80

// @f4 0x1400bcfb0
namespace f4m_1400bcfb0 {
extern uint8_t DAT_142c4bdf0;
extern uint8_t DAT_142c537b0;

inline uint32_t decref_15(int64_t * v1, int64_t * v3)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v1);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v3 + 8))(v3);
    }
    return count;
}

void FUN_1400bcfb0(uint8_t *self)
{
    int64_t *v1;
    int64_t v2;
    int64_t *v3;

    v2 = *(int64_t *)(self + 0x18);
    *(uint8_t ***)self = (uint8_t **)(&DAT_142c537b0);
    if (v2 != 0) {
        v3 = *(int64_t **)(v2 + 0x28);
        if (v3 != (int64_t *)0x0) {
            (*(void (**)(int64_t *, int64_t))(*v3 + 0x1e8))(v3,v2);
        }
        v3 = *(int64_t **)(self + 0x18);
        if (v3 != (int64_t *)0x0) {
            *(uint64_t *)(self + 0x18) = 0;
            v1 = v3 + 1;
            decref_15(v1, v3);
        }
    }
    v2 = *(int64_t *)(self + 0x20);
    if (v2 != 0) {
        v3 = *(int64_t **)(v2 + 0x28);
        if (v3 != (int64_t *)0x0) {
            (*(void (**)(int64_t *, int64_t))(*v3 + 0x1e8))(v3,v2);
        }
        v3 = *(int64_t **)(self + 0x20);
        if (v3 != (int64_t *)0x0) {
            *(uint64_t *)(self + 0x20) = 0;
            v1 = v3 + 1;
            if (_InterlockedDecrement((long *)&*(int *)v1) == 0) {
                (*(void (**)(int64_t *))(*v3 + 8))(v3);
            }
        }
    }
    v3 = *(int64_t **)(self + 0x20);
    if (v3 != (int64_t *)0x0) {
        v1 = v3 + 1;
        if (_InterlockedDecrement((long *)&*(int *)v1) == 0) {
            (*(void (**)(int64_t *))(*v3 + 8))(v3);
        }
    }
    v3 = *(int64_t **)(self + 0x18);
    if (v3 != (int64_t *)0x0) {
        v1 = v3 + 1;
        if (_InterlockedDecrement((long *)&*(int *)v1) == 0) {
            (*(void (**)(int64_t *))(*v3 + 8))(v3);
        }
    }
    *(uint8_t ***)self = (uint8_t **)(&DAT_142c4bdf0);
    return;
}
}   // namespace f4m_1400bcfb0
