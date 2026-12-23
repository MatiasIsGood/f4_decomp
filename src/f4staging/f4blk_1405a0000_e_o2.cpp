// src/f4staging/f4blk_1405a0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include "BSSimpleList.h"

// @f4 0x1405ae060
namespace f4m_1405ae060 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator FUN_1405ae060(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::FUN_1405ae060(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_1405ae060

// @f4 0x1405ae100
namespace f4m_1405ae100 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator FUN_1405ae100(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::FUN_1405ae100(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_1405ae100

// @f4 0x1405ae190
namespace f4m_1405ae190 {
void FUN_1405ae190(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_1405ae190

// @f4 0x1405ae200
namespace f4m_1405ae200 {
extern int DAT_1438cce00;
struct Allocator{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Allocator DAT_1438cc980;
struct Node{Node* next;void* key;void* value;};
struct Map{virtual void slot0();virtual unsigned Hash(void*);virtual bool Equal(void*,void*);virtual void Set(Node*,void*,void*);unsigned bucketCount;Node** buckets;unsigned count;unsigned reserved;bool keepKey;void FUN_1405ae200(void*,void*);};
void Map::FUN_1405ae200(void* key,void* value){unsigned index=Hash(key);Node* item=buckets[index];while(item){if(Equal(key,item->key)){if(!keepKey)item->key=key;item->value=value;return;}item=item->next;}
 if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
 item=(Node*)DAT_1438cc980.FUN_141b0efd0(sizeof(Node),0,false);Set(item,key,value);item->next=buckets[index];buckets[index]=item;++count;
}
}   // namespace f4m_1405ae200

// @f4 0x1405ae310
namespace f4m_1405ae310 {
class TESFile;
class TESWorldSpace
{
public:
    struct OFFSET_DATA;
};

struct WorldOffsetMapItem
{
    WorldOffsetMapItem* next;
    TESFile* key;
    TESWorldSpace::OFFSET_DATA* value;
};

class WorldOffsetMap
{
public:
    void FUN_1405ae310(WorldOffsetMapItem* item, TESFile* file, TESWorldSpace::OFFSET_DATA* offsets);
};

void WorldOffsetMap::FUN_1405ae310(WorldOffsetMapItem* item, TESFile* file, TESWorldSpace::OFFSET_DATA* offsets)
{
    item->key = file;
    item->value = offsets;
}
}   // namespace f4m_1405ae310

// @f4 0x1405ae320
namespace f4m_1405ae320 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// src: RTTI (NiTStringTemplateMap<NiTPointerMap<const char*, NiObject*(*)()>, NiObject*(*)()>, slot 3);
// Gamebryo NiTStringTemplateMap::SetValue_1405ae320: copy the key when the map owns its strings.

void* FUN_141b3d6c0(size_t size);  // NiAlloc-style allocator

typedef void* (*CreateFunction)();

struct NiTMapItem
{
    NiTMapItem* m_pkNext;      // 00
    const char* m_key;         // 08
    CreateFunction m_val;      // 10
};

class NiTStringTemplateMap
{
public:
    virtual ~NiTStringTemplateMap();
    virtual unsigned int KeyToHashIndex(const char* key) const;
    virtual bool IsKeysEqual(const char* key1, const char* key2) const;
    virtual void SetValue_1405ae320(NiTMapItem* pkItem, const char* pcKey, CreateFunction val);

    unsigned int m_uiHashSize;         // 08
    NiTMapItem** m_ppkHashTable;       // 10
    struct AntiBloatAllocator
    {
        unsigned int m_uiCount;
        unsigned int m_uiReserved;     // layout only: the allocator spans 8 bytes in this build
    } m_kAllocator;                    // 18
    bool m_bCopy;                      // 20
};

// src: reasoned name (Gamebryo NiTStringTemplateMap::SetValue_1405ae320)
void NiTStringTemplateMap::SetValue_1405ae320(NiTMapItem* pkItem, const char* pcKey, CreateFunction val)
{
    if (m_bCopy)
    {
        size_t stLen = strlen(pcKey) + 1;
        pkItem->m_key = (const char*)FUN_141b3d6c0(stLen);
        strcpy_s((char*)pkItem->m_key, stLen, pcKey);
    }
    else
    {
        pkItem->m_key = pcKey;
    }
    pkItem->m_val = val;
}
}   // namespace f4m_1405ae320

// @f4 0x1405ae4c0
namespace f4m_1405ae4c0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1405ae4c0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1405ae4c0

// @f4 0x1405ae510
namespace f4m_1405ae510 {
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

bool FUN_1405ae510(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1405ae510

// @f4 0x1405ae580
namespace f4m_1405ae580 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_1405ae580(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_1405ae580

// @f4 0x1405ae5e0
namespace f4m_1405ae5e0 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int FUN_1405ae5e0(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_1405ae5e0

// @f4 0x1405ae620
namespace f4m_1405ae620 {
extern char* DAT_1459dad28;

char* FUN_1405ae620()
{
	char* pObject = DAT_1459dad28;
	if (pObject && pObject[0x1a] == 4)
		return pObject;
	return 0;
}
}   // namespace f4m_1405ae620

// @f4 0x1405ae640
namespace f4m_1405ae640 {
extern "C" uint32_t FUN_140043820(void* self);
extern "C" uint32_t FUN_141b9d8c0(void* self, uint32_t a, uint32_t b);
extern "C" void FUN_141b9d510(void* self, uint32_t a, uint32_t b, uint32_t c);
extern "C" void FUN_141b9d370(void* self, uint32_t a, uint32_t b, uint32_t c);

extern "C" void FUN_1405ae640(void* self, uint32_t index, uint8_t flag)
{
    if (self == nullptr) {
        return;
    }
    void** vtbl = *reinterpret_cast<void***>(self);
    void* r = reinterpret_cast<void*(*)(void*)>(vtbl[8])(self);
    if (r == nullptr) {
        return;
    }
    void** vtbl2 = *reinterpret_cast<void***>(self);
    void* obj = reinterpret_cast<void*(*)(void*)>(vtbl2[8])(self);
    void** objVtbl = *reinterpret_cast<void***>(obj);
    void* list = reinterpret_cast<void*(*)(void*)>(objVtbl[0x3b])(obj);
    bool found = false;
    if (list != nullptr) {
        uint32_t limit = index + 0x1e;
        uint32_t i = 0;
        if (FUN_140043820(list) != 0) {
            do {
                uint32_t v = FUN_141b9d8c0(list, i, limit);
                if (v != 0xFFU) {
                    found = true;
                    if (flag != 0) {
                        FUN_141b9d510(list, i, v, 0);
                    } else {
                        FUN_141b9d370(list, i, v, 0);
                    }
                }
                ++i;
            } while (i < FUN_140043820(list));
        }
    }
    if (!found) {
        void** vtbl3 = *reinterpret_cast<void***>(self);
        reinterpret_cast<void(*)(void*, uint32_t)>(vtbl3[0x2d])(self, flag);
    }
}
}   // namespace f4m_1405ae640

// @f4 0x1405ae730
namespace f4m_1405ae730 {
struct SceneObject;
struct MaterialNode;

struct FixedString
{
    const void* entry;
};

struct MaterialChildren
{
    MaterialNode** entries;
    uint32_t capacity;
};

struct MaterialChildArray
{
    MaterialChildren storage;
    uint32_t count;

    MaterialNode** GetIterator(uint32_t index) const
    {
        MaterialNode** entry = 0;
        if (count != 0)
            entry = storage.entries + index;
        return entry;
    }
};

struct MaterialNode
{
    const MaterialChildArray& Children() const
    {
        const size_t childrenOffset = 0x78;
        return *reinterpret_cast<const MaterialChildArray*>(
            reinterpret_cast<const uint8_t*>(this) + childrenOffset);
    }

    const FixedString& TargetName() const
    {
        const size_t targetNameOffset = 0x170;
        return *reinterpret_cast<const FixedString*>(
            reinterpret_cast<const uint8_t*>(this) + targetNameOffset);
    }
};

SceneObject* FUN_141c93980(SceneObject* root, const FixedString& name, bool allowFallback, bool searchRoot);
void FUN_1405ae640(SceneObject* target, uint32_t materialIndex, bool enable);

struct MaterialVisitor
{
    SceneObject* root;
    uint32_t materialIndex;
    bool enable;

    int FUN_1405ae730(MaterialNode* node);
};

int MaterialVisitor::FUN_1405ae730(MaterialNode* node)
{
    if (node)
    {
        SceneObject* target = FUN_141c93980(root, node->TargetName(), true, true);
        FUN_1405ae640(target, materialIndex, enable);

        MaterialVisitor visitor = { root, materialIndex, enable };
        MaterialNode** child = node->Children().GetIterator(0);
        MaterialNode** end = node->Children().GetIterator(node->Children().count);
        while (child != end)
        {
            if (visitor.FUN_1405ae730(*child) != 1)
                break;
            ++child;
        }
    }
    return 1;
}
}   // namespace f4m_1405ae730

// @f4 0x1405aea20
namespace f4m_1405aea20 {
struct TESNPC;
extern BSSimpleList<TESNPC*> DAT_1459daed0;
void FUN_1405d1df0(BSSimpleList<TESNPC*>*,bool,bool);
struct MemoryManager{void FUN_141b0f450(unsigned*);void FUN_141b0f2e0(void*,bool);};extern MemoryManager DAT_1438cc980;extern unsigned DAT_1438cce00;
inline void FreeNode(BSSimpleList<TESNPC*>* node){FUN_1405d1df0(node,false,false);if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);DAT_1438cc980.FUN_141b0f2e0(node,false);}
struct EventSource{void FUN_1405d3ad0(void*);};struct MenuManager{unsigned long long unk00,unk08,unk10;EventSource source;};extern MenuManager* DAT_1458d0898;
void FUN_141b427e0(void*);void FUN_140046df0(void*);void FUN_140145a50(void*);
extern void* DAT_142cb9de8[];
extern void* DAT_142cba148[];
extern void* DAT_142cba1a8[];
extern void* DAT_142cba1e8[];
extern void* DAT_142cba228[];
extern void* DAT_142cba268[];
extern void* DAT_142cba2b8[];
extern void* DAT_142cba318[];
extern void* DAT_142cba358[];
extern void* DAT_142cba398[];
extern void* DAT_142cba3e0[];
extern void* DAT_142cba408[];
extern void* DAT_142cba448[];
extern void* DAT_142cba488[];
extern void* DAT_142cba4c8[];
extern void* DAT_142cba518[];
extern void* DAT_142cba558[];
extern void* DAT_142cba598[];
extern void* DAT_142cba5d8[];
extern void* DAT_142cb9d28[];
extern void* DAT_142c4bf38[];
// src: PC_PDB_2019 0x1405aea20
struct TESNPC{
void** field0;
unsigned long long field8;
unsigned long long field10;
unsigned long long field18;
unsigned long long field20;
unsigned long long field28;
unsigned long long field30;
unsigned long long field38;
unsigned long long field40;
unsigned long long field48;
unsigned long long field50;
unsigned long long field58;
unsigned long long field60;
void** field68;
unsigned flags70,unk74;
unsigned long long field78;
unsigned long long field80;
unsigned long long field88;
unsigned long long field90;
unsigned long long field98;
unsigned long long fielda0;
unsigned long long fielda8;
unsigned long long fieldb0;
unsigned long long fieldb8;
unsigned long long fieldc0;
unsigned long long fieldc8;
void** fieldd0;
unsigned long long fieldd8;
unsigned long long fielde0;
void** fielde8;
unsigned long long fieldf0;
void** fieldf8;
unsigned long long field100;
unsigned long long field108;
unsigned long long field110;
unsigned long long field118;
void** field120;
unsigned long long field128;
void** field130;
void** field138;
unsigned long long field140;
void** field148;
unsigned long long field150;
void** field158;
void** field160;
unsigned long long field168;
unsigned long long field170;
void** field178;
unsigned long long field180;
void** field188;
unsigned long long field190;
unsigned long long field198;
void** field1a0;
unsigned long long field1a8;
void** field1b0;
unsigned long long field1b8;
void** field1c0;
unsigned long long field1c8;
unsigned long long field1d0;
unsigned long long field1d8;
unsigned long long field1e0;
unsigned long long field1e8;
unsigned long long field1f0;
void** field1f8;
unsigned long long field200;
void** field208;
unsigned long long field210;
void** field218;
unsigned long long field220;
unsigned long long field228;
unsigned long long field230;
unsigned long long field238;
unsigned long long field240;
unsigned long long field248;
unsigned long long field250;
unsigned long long field258;
unsigned long long field260;
unsigned long long field268;
unsigned long long field270;
unsigned long long field278;
unsigned long long field280;
unsigned long long field288;
unsigned long long field290;
unsigned long long field298;
bool IsListed()const{return (flags70>>2)&1;}void FUN_1405aef10();void FUN_1405cc8d0();void FUN_1405aea20();};
void TESNPC::FUN_1405aea20(){
field0=DAT_142cb9de8;
field68=DAT_142cba148;
fieldd0=DAT_142cba1a8;
fielde8=DAT_142cba1e8;
fieldf8=DAT_142cba228;
field120=DAT_142cba268;
field130=DAT_142cba2b8;
field138=DAT_142cba318;
field148=DAT_142cba358;
field158=DAT_142cba398;
field160=DAT_142cba3e0;
field178=DAT_142cba408;
field188=DAT_142cba448;
field1a0=DAT_142cba488;
field1b0=DAT_142cba4c8;
field1c0=DAT_142cba518;
field1f8=DAT_142cba558;
field208=DAT_142cba598;
field218=DAT_142cba5d8;
FUN_1405aef10();
if(IsListed()){BSSimpleList<TESNPC*>* next=DAT_1459daed0.m_pkNext;if(next||DAT_1459daed0.m_item){BSSimpleList<TESNPC*>* current=&DAT_1459daed0;BSSimpleList<TESNPC*>* previous=current;while(current){if(current->m_item==this)break;previous=current;current=current->m_pkNext;}if(current){if(current==&DAT_1459daed0){if(next){DAT_1459daed0.m_pkNext=next->m_pkNext;DAT_1459daed0.m_item=next->m_item;next->m_pkNext=0;FUN_1405d1df0(next,false,false);if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);DAT_1438cc980.FUN_141b0f2e0(next,false);}else DAT_1459daed0.m_item=0;}else{previous->m_pkNext=current->m_pkNext;current->m_pkNext=0;FUN_1405d1df0(current,false,false);if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);DAT_1438cc980.FUN_141b0f2e0(current,false);}}}}
if(DAT_1458d0898)DAT_1458d0898->source.FUN_1405d3ad0(&field218);
FUN_141b427e0(&field298);FUN_140046df0(&field220);field218=DAT_142cb9d28;field208=DAT_142c4bf38;field1f8=DAT_142c4bf38;FUN_140145a50(&field1c0);field1b0=DAT_142c4bf38;FUN_1405cc8d0();
}
}   // namespace f4m_1405aea20
