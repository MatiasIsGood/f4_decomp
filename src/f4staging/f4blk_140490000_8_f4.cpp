// src/f4staging/f4blk_140490000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <float.h>
#include <new>

// @f4 0x1404982b0
namespace f4m_1404982b0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

extern __declspec(thread) uint32_t DAT_146a8c9c0;

class TESFile;
TESFile* FUN_140132360(TESFile* file);

// Sets the thread's memory context for the lifetime of the scope.
struct MemoryContextScope {
    uint32_t saved;
    MemoryContextScope(uint32_t context) {
        saved = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
};

// TESWorldSpace::OFFSET_DATA: the cell offset table and coordinate bounds one file gives the worldspace.
struct NiPoint2 {
    float x;
    float y;

    NiPoint2(float x, float y) : x(x), y(y) {}
};

struct OffsetData {
    void* unk00;
    void* unk08;
    NiPoint2 minCoords;
    NiPoint2 maxCoords;
    uint32_t unk20;

    OffsetData() : unk00(0), unk08(0), minCoords(FLT_MAX, FLT_MAX), maxCoords(-FLT_MAX, -FLT_MAX), unk20(0) {}
};

struct OffsetDataMapItem {
    OffsetDataMapItem* next;
    TESFile* key;
    OffsetData* value;
};

// NiTPointerMap<TESFile*, OffsetData*>
struct OffsetDataMap {
    virtual ~OffsetDataMap();
    virtual uint32_t KeyToHashIndex(TESFile* key) const;
    virtual bool IsKeysEqual(TESFile* key1, TESFile* key2) const;

    void FUN_14049e420(TESFile* key, OffsetData* value);

    bool GetAt(TESFile* key, OffsetData*& value) const {
        uint32_t index = KeyToHashIndex(key);
        OffsetDataMapItem* item = table[index];
        while (item) {
            if (IsKeysEqual(key, item->key)) {
                value = item->value;
                return true;
            }
            item = item->next;
        }
        return false;
    }

    uint32_t hashSize;
    OffsetDataMapItem** table;
    uint32_t count;
};

// src: RTTI (TESWorldSpace vtable)
class TESWorldSpace {
public:
    OffsetData* FUN_1404982b0(TESFile* file);
};

OffsetData* TESWorldSpace::FUN_1404982b0(TESFile* file) {
    TESFile* root = file;
    MemoryContextScope scope(0x68);
    while (root && FUN_140132360(root))
        root = FUN_140132360(root);
    OffsetDataMap& offsetMap = *reinterpret_cast<OffsetDataMap*>(reinterpret_cast<uint8_t*>(this) + 0x1e8);
    OffsetData* result = 0;
    if (offsetMap.GetAt(root, result) && result)
        return result;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = DAT_1438cc980.Allocate(sizeof(OffsetData), 0, false);
    result = memory ? new (memory) OffsetData() : 0;
    offsetMap.FUN_14049e420(root, result);
    return result;
}
}   // namespace f4m_1404982b0

// @f4 0x140498410
namespace f4m_140498410 {
extern __declspec(thread) unsigned DAT_146a8c9c0;struct Tag{unsigned old;Tag(unsigned t):old(DAT_146a8c9c0){DAT_146a8c9c0=t;}~Tag(){DAT_146a8c9c0=old;}};extern int DAT_1438cce00;struct Allocator{void FUN_141b0f450(int*);void FUN_141b0f2e0(void*,bool);};extern Allocator DAT_1438cc980;void Free(void* p){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);DAT_1438cc980.FUN_141b0f2e0(p,false);}struct Value{void* first;void* second;};struct Item{Item* next;size_t key;Value* value;};struct Map{virtual void v0();virtual unsigned Hash(size_t)const;unsigned count;Item** buckets;void* First()const{for(unsigned i=0;i<count;++i)if(buckets[i])return buckets[i];return 0;}void Next(void*& pos,size_t& key,Value*& value)const{Item* item=(Item*)pos;key=item->key;value=item->value;if(item->next){pos=item->next;return;}unsigned i=Hash(item->key);for(++i;i<count;++i){item=buckets[i];if(item){pos=item;return;}}pos=0;}void FUN_14049dd30();};struct Owner{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;void* field130;void* field138;void* field140;void* field148;void* field150;void* field158;void* field160;void* field168;void* field170;void* field178;void* field180;void* field188;void* field190;void* field198;void* field1a0;void* field1a8;void* field1b0;void* field1b8;void* field1c0;void* field1c8;void* field1d0;void* field1d8;void* field1e0;Map map;void FUN_140498410();};void Owner::FUN_140498410(){Tag tag(0x68);void* pos=map.First();while(pos){size_t key=0;Value* value=0;map.Next(pos,key,value);if(value){Free(value->first);Free(value->second);Free(value);}}map.FUN_14049dd30();}
}   // namespace f4m_140498410
