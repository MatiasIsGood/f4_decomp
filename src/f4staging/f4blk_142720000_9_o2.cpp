// src/f4staging/f4blk_142720000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x142729000
namespace f4m_142729000 {
void FUN_141b41d70(void*, void*, void*);

void* FUN_142729000(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b41d70(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_142729000

// @f4 0x142729030
namespace f4m_142729030 {
void FUN_141b41d70(void*, void*, void*);

void* FUN_142729030(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b41d70(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_142729030

// @f4 0x142729060
namespace f4m_142729060 {
void FUN_141b41d70(void*, void*, void*);

void* FUN_142729060(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b41d70(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_142729060

// @f4 0x142729090
namespace f4m_142729090 {
// A BSFixedString holds a pool entry pointer; copying one goes through the engine's copy constructor.
class BSFixedString {
public:
    void* pData;
    BSFixedString(BSFixedString const& aOther);
};

namespace BSScript {
namespace UnlinkedTypes {

struct ObjVariable {
    BSFixedString sType;
    unsigned int uiUserFlags;
    bool bIsConst;
};

} // namespace UnlinkedTypes
} // namespace BSScript

template <class TKey, class TValue>
struct BSTScatterTableDefaultKVStorage {
    TKey Key;
    TValue Value;
    BSTScatterTableDefaultKVStorage(TKey const& aKey, TValue const& aValue);
};

// src: PC_PDB_2019 0x142729090
BSTScatterTableDefaultKVStorage<BSFixedString, BSScript::UnlinkedTypes::ObjVariable>::BSTScatterTableDefaultKVStorage(
    BSFixedString const& aKey,
    BSScript::UnlinkedTypes::ObjVariable const& aValue)
    : Key(aKey), Value(aValue)
{
}
}   // namespace f4m_142729090

// @f4 0x1427290e0
namespace f4m_1427290e0 {
struct Object_1427290e0 {
    char head[8];
    char value[1];  // 08
};
void FUN_141b41d70(Object_1427290e0* object);
void FUN_142729eb0(void* value, void* source);

// Constructs the object (FUN_141b41d70) with its value at +8 built from the source.
Object_1427290e0* FUN_1427290e0(Object_1427290e0* object, void* unused, void* source)
{
    FUN_141b41d70(object);
    FUN_142729eb0(object->value, source);
    return object;
}
}   // namespace f4m_1427290e0

// @f4 0x142729110
namespace f4m_142729110 {
struct BSFixedString
{
    uint8_t unknown000[0x8];
};

struct Object
{
    BSFixedString first;
    uint8_t flag;
    uint8_t unknown009[0x7];
    uint64_t value;
};

void FUN_141b41d70(BSFixedString* self, BSFixedString* source);

Object* FUN_142729110(Object* object, uint64_t value, BSFixedString* source, const bool& flag)
{
    FUN_141b41d70(&object->first, source);
    object->flag = flag;
    object->value = value;
    return object;
}
}   // namespace f4m_142729110

// @f4 0x142729150
namespace f4m_142729150 {
extern "C" {
void FUN_141b41d70(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* FUN_142729150(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::FUN_142729150(uint64_t a, const void* s, const uint64_t& v) {
    FUN_141b41d70(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_142729150

// @f4 0x142729190
namespace f4m_142729190 {
extern "C" {
void FUN_141b41d70(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* FUN_142729190(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::FUN_142729190(uint64_t a, const void* s, const uint64_t& v) {
    FUN_141b41d70(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_142729190

// @f4 0x1427291d0
namespace f4m_1427291d0 {
extern "C" {
void FUN_141b41d70(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* FUN_1427291d0(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::FUN_1427291d0(uint64_t a, const void* s, const uint64_t& v) {
    FUN_141b41d70(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_1427291d0

// @f4 0x142729210
namespace f4m_142729210 {
extern "C" {
void FUN_141b41d70(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* FUN_142729210(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::FUN_142729210(uint64_t a, const void* s, const uint64_t& v) {
    FUN_141b41d70(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_142729210

// @f4 0x142729250
namespace f4m_142729250 {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arRhs);
    const char* pData;
};

namespace BSScript { namespace UnlinkedTypes {
struct ObjVariable
{
    BSFixedString kName;
    uint32_t uiType;
    bool bFlag;
};
}}

struct BSTScatterTableDefaultKVStorage;

template <class K, class V, class S> class BSTScatterTableEntry
{
public:
    BSTScatterTableEntry(BSTScatterTableEntry* apNext, const K& aKey, const V& aValue);

    K kKey;
    V kValue;
    BSTScatterTableEntry* pNext;
};

// src: PC_PDB_2019 0x142729250
template <class K, class V, class S> BSTScatterTableEntry<K, V, S>::BSTScatterTableEntry(BSTScatterTableEntry* apNext, const K& aKey, const V& aValue)
    : kKey(aKey), kValue(aValue), pNext(apNext)
{
}

template BSTScatterTableEntry<BSFixedString, BSScript::UnlinkedTypes::ObjVariable, BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(
    BSTScatterTableEntry*, const BSFixedString&, const BSScript::UnlinkedTypes::ObjVariable&);
}   // namespace f4m_142729250

// @f4 0x1427292b0
namespace f4m_1427292b0 {
extern "C" void FUN_141b41d70(void *guard, void *lock);
extern "C" void FUN_142729eb0(void *payload, void *value);

struct GuardedStub
{
    void *lock;
    void *payload;
    void *unk10;
    void *value;

    // src: reasoned name - arms the guard, initialises the payload beside it and stores the value that belongs to it.
    GuardedStub *Initialise(void *value_, void *lock_, void *payload_);
};

GuardedStub *GuardedStub::Initialise(void *value_, void *lock_, void *payload_)
{
    FUN_141b41d70(this, lock_);
    FUN_142729eb0(&this->payload, payload_);
    this->value = value_;
    return this;
}
}   // namespace f4m_1427292b0

// @f4 0x1427294c0
namespace f4m_1427294c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_1427294c0(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_1427294c0

// @f4 0x142729500
namespace f4m_142729500 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_142729500(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_142729500

// @f4 0x142729540
namespace f4m_142729540 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_142729540(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_142729540

// @f4 0x142729580
namespace f4m_142729580 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_142729580(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_142729580

// @f4 0x1427295c0
namespace f4m_1427295c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_1427295c0(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_1427295c0

// @f4 0x142729600
namespace f4m_142729600 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_142729600(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_142729600

// @f4 0x142729640
namespace f4m_142729640 {
void FUN_142728a60(void*);

void* FUN_142729640(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_142728a60(ptr);
    return apArg1;
}
}   // namespace f4m_142729640

// @f4 0x142729660
namespace f4m_142729660 {
void FUN_142728b50(void*);

void* FUN_142729660(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_142728b50(ptr);
    return apArg1;
}
}   // namespace f4m_142729660

// @f4 0x142729680
namespace f4m_142729680 {
void FUN_142728c40(void*);

void* FUN_142729680(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_142728c40(ptr);
    return apArg1;
}
}   // namespace f4m_142729680

// @f4 0x1427296a0
namespace f4m_1427296a0 {
// The two handles the object takes from the database.
struct DatabaseHandles_1427296a0
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_1427296a0
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_1427296a0 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438be1b0;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject_1427296a0* FUN_1427296a0(InitObject_1427296a0* self)
{
    self->vtable = &DAT_1438be1b0;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_1427296a0 handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1427296a0

// @f4 0x142729700
namespace f4m_142729700 {
void FUN_142728d90(void*);

void* FUN_142729700(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_142728d90(ptr);
    return apArg1;
}
}   // namespace f4m_142729700

// @f4 0x142729720
namespace f4m_142729720 {
// The two handles the object takes from the database.
struct DatabaseHandles_142729720
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_142729720
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_142729720 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438be1a4;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject_142729720* FUN_142729720(InitObject_142729720* self)
{
    self->vtable = &DAT_1438be1a4;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_142729720 handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_142729720

// @f4 0x142729780
namespace f4m_142729780 {
// The two handles the object takes from the database.
struct DatabaseHandles_142729780
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_142729780
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_142729780 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_14382e0b0;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject_142729780* FUN_142729780(InitObject_142729780* self)
{
    self->vtable = &DAT_14382e0b0;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_142729780 handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_142729780

// @f4 0x1427297e0
namespace f4m_1427297e0 {
// The two handles the object takes from the database.
struct DatabaseHandles_1427297e0
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_1427297e0
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_1427297e0 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438be1a8;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject_1427297e0* FUN_1427297e0(InitObject_1427297e0* self)
{
    self->vtable = &DAT_1438be1a8;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_1427297e0 handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1427297e0

// @f4 0x142729840
namespace f4m_142729840 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void FUN_141b13830(BlockTree* tree);
TreeBlock* FUN_141b138a0(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* FUN_142729840(BlockTree* tree)
{
	FUN_141b13830(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = FUN_141b138a0(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_142729840

// @f4 0x1427298b0
namespace f4m_1427298b0 {
extern void* DAT_14307d2f0[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427298b0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307d2f0;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427298b0

// @f4 0x1427298f0
namespace f4m_1427298f0 {
extern void* DAT_14307d440[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427298f0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307d440;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427298f0

// @f4 0x142729930
namespace f4m_142729930 {
extern void* DAT_14307d380[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142729930(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307d380;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142729930

// @f4 0x142729970
namespace f4m_142729970 {
extern void* DAT_14307d4b8[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142729970(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307d4b8;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142729970

// @f4 0x1427299b0
namespace f4m_1427299b0 {
extern void* DAT_14307d2d8[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427299b0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307d2d8;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427299b0

// @f4 0x1427299f0
namespace f4m_1427299f0 {
extern void* DAT_14307d4d0[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427299f0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307d4d0;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427299f0

// @f4 0x142729a30
namespace f4m_142729a30 {
extern void* DAT_14307d4a0[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142729a30(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307d4a0;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142729a30

// @f4 0x142729a70
namespace f4m_142729a70 {
extern void* DAT_14307d3c8[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142729a70(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307d3c8;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142729a70

// @f4 0x142729ab0
namespace f4m_142729ab0 {
extern void* DAT_14307d428[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142729ab0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307d428;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142729ab0

// @f4 0x142729af0
namespace f4m_142729af0 {
extern void* DAT_14307d3e0[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142729af0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307d3e0;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142729af0

// @f4 0x142729b30
namespace f4m_142729b30 {
extern void* DAT_14307d3b0[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142729b30(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307d3b0;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142729b30

// @f4 0x142729b70
namespace f4m_142729b70 {
extern void* DAT_14307d488[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142729b70(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307d488;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142729b70

// @f4 0x142729bb0
namespace f4m_142729bb0 {
// Data and helpers bound by address in the executable.
extern "C" {
void FUN_14270a120(void* self);
void FUN_141b41ca0(void* self);
extern char DAT_14307d3f8;
}

// CachedErrorMessageImpl<lambda>:: layout.  src: RTTI
struct CachedErrorImpl {
    void* vfptr;
    void* context;
    void* message;
};

// Constructs the cached-error implementation chosen for this lambda.  // src: RTTI
void* CachedErrorMessageImpl_CachedErrorMessageImpl(CachedErrorImpl* self, void* context)
{
    CachedErrorImpl* p = self;
    void* ctx = context;
    FUN_14270a120(p);
    p->vfptr = &DAT_14307d3f8;
    p->context = ctx;
    FUN_141b41ca0(&p->message);
    return p;
}
}   // namespace f4m_142729bb0

// @f4 0x142729bf0
namespace f4m_142729bf0 {
extern void* DAT_14307d368[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142729bf0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307d368;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142729bf0

// @f4 0x142729c30
namespace f4m_142729c30 {
extern void* DAT_14307d398[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142729c30(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307d398;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142729c30

// @f4 0x142729c70
namespace f4m_142729c70 {
extern void* DAT_14307d308[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142729c70(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307d308;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142729c70

// @f4 0x142729cb0
namespace f4m_142729cb0 {
extern void* DAT_14307d338[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142729cb0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307d338;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142729cb0

// @f4 0x142729cf0
namespace f4m_142729cf0 {
extern void* DAT_14307d410[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142729cf0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307d410;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142729cf0

// @f4 0x142729d30
namespace f4m_142729d30 {
extern void* DAT_14307d320[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142729d30(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307d320;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142729d30

// @f4 0x142729d70
namespace f4m_142729d70 {
extern void* DAT_14307d458[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142729d70(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307d458;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142729d70

// @f4 0x142729db0
namespace f4m_142729db0 {
extern void* DAT_14307d2c0[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142729db0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307d2c0;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142729db0

// @f4 0x142729df0
namespace f4m_142729df0 {
extern void* DAT_14307d470[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142729df0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307d470;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142729df0

// @f4 0x142729e30
namespace f4m_142729e30 {
extern void* DAT_14307d4e8[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142729e30(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_14307d4e8;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142729e30

// @f4 0x142729e70
namespace f4m_142729e70 {
// The object constructed at 0x10 into the implementation object.  src: reasoned name
struct MessageMember {
    void* unknown00;  // 0x00
};

// The implementation object: its vtable, the context and the member.  src: reasoned name
struct MessageImpl {
    void* vtbl;             // 0x00
    void* field08;          // 0x08
    MessageMember member;   // 0x10
};

extern "C" void FUN_14270a120(MessageImpl* self);
extern "C" void* DAT_14307d350;  // ??_7CachedErrorMessageImpl<lambda_f393b1d3...>
extern "C" void FUN_141b41ca0(MessageMember* member);

// Builds the implementation object: base constructor, context, vtable and member.
// src: RTTI (CachedErrorMessageImpl)
MessageImpl* MakeCachedErrorMessageImpl(MessageImpl* self, void* context)
{
    FUN_14270a120(self);
    self->field08 = context;
    self->vtbl = &DAT_14307d350;
    FUN_141b41ca0(&self->member);
    return self;
}
}   // namespace f4m_142729e70

// @f4 0x142729eb0
namespace f4m_142729eb0 {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arOther) throw();
    const char* pData;
};

namespace BSScript { namespace ByteCode {

class Argument
{
public:
    enum Type { kNone = 0, kString = 1, kIdentifier = 2, kInt = 3, kFloat = 4, kBool = 5, kLocal = 6, kNull = 7, kVarName = 8 };

    Argument(const Argument& arOther);

    Type kType;                         // 0x00
    int& iVal() { return *(int*)cValBuffer; }
    int iVal() const { return *(const int*)cValBuffer; }
    char cValBuffer[8];
};

// src: PC_PDB_2019 0x142729eb0
Argument::Argument(const Argument& arOther)
{
    kType = arOther.kType;
    memset(cValBuffer, 0, sizeof(cValBuffer));
    switch (kType)
    {
    case kString:
    case kIdentifier:
    case kVarName:
        new (cValBuffer) BSFixedString(*(const BSFixedString*)arOther.cValBuffer);
        break;
    case kNone:
    case kInt:
    case kFloat:
    case kBool:
    case kLocal:
    case kNull:
        iVal() = arOther.iVal();
        break;
    }
}

}}
}   // namespace f4m_142729eb0

// @f4 0x142729f70
namespace f4m_142729f70 {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Member10_Object
{
	char data[0x8];
};

struct Member18_Object
{
	char data[0x8];
};

struct Member38_Object
{
	char data[0x8];
};

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	Member8_Object k8;
	Member10_Object k10;
	Member18_Object k18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned int u30;
	char pad34[0x4];
	Member38_Object k38;
};

void FUN_141b41ca0(void*);
void FUN_141b10d00(void*);

Object* FUN_142729f70(Object* apThis)
{
	apThis->u0 = 0;
	FUN_141b41ca0(&apThis->k8);
	FUN_141b41ca0(&apThis->k10);
	FUN_141b41ca0(&apThis->k18);
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	FUN_141b10d00(&apThis->k38);
	return apThis;
}
}   // namespace f4m_142729f70

// @f4 0x142729ff0
namespace f4m_142729ff0 {
class ScrapHeap;
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
class MemoryManager {
public:
    static MemoryManager& GetSingleton() { if(DAT_1438cce00!=2) UpdateInitState(DAT_1438cc980,&DAT_1438cce00);return *reinterpret_cast<MemoryManager*>(DAT_1438cc980); }
    ScrapHeap* GetThreadScrapHeap();
protected: static void UpdateInitState(char*,unsigned int*);
};
class BSFixedString;
namespace BSScript {namespace UnlinkedTypes {class ObjVariable;} namespace ByteCode {class Argument;}}
extern char DAT_1438be1a4[],DAT_1438be1a8[],DAT_14382e0b0[];
template<class K,class V> struct ScrapMapTerminator;
template<> struct ScrapMapTerminator<BSFixedString,BSScript::UnlinkedTypes::ObjVariable> {static const void* Get(){return DAT_1438be1a4;}};
template<> struct ScrapMapTerminator<BSFixedString,BSScript::ByteCode::Argument> {static const void* Get(){return DAT_1438be1a8;}};
template<> struct ScrapMapTerminator<BSFixedString,BSFixedString> {static const void* Get(){return DAT_14382e0b0;}};
class ScrapMapAllocator { public: ScrapMapAllocator():pHeap(MemoryManager::GetSingleton().GetThreadScrapHeap()){} ScrapHeap* pHeap; };
template<class K,class V> class BSTScrapHashMap {
public:
    BSTScrapHashMap():uiSize(0),uiFree(0),uiLastFree(0),pTerminator(ScrapMapTerminator<K,V>::Get()),pTable(0) {}
    unsigned char traits[12];
    unsigned int uiSize,uiFree,uiLastFree;
    const void* pTerminator;
    ScrapMapAllocator allocator;
    void* pTable;
};
namespace BSScript { namespace UnlinkedTypes {
struct ObjStruct {
    ObjStruct();
    BSTScrapHashMap<BSFixedString,ObjVariable> Variables;
    BSTScrapHashMap<BSFixedString,ByteCode::Argument> InitialValues;
    BSTScrapHashMap<BSFixedString,BSFixedString> DocStrings;
};
// src: PC_PDB_2019 0x142729ff0
ObjStruct::ObjStruct() {}
}}


}   // namespace f4m_142729ff0
