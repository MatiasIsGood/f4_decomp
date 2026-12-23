#include "f4_common.h"

enum ChunkID
{
    CHUNK_RDOB = 0x424F4452,
};

class TESFile
{
public:
    uint8_t FUN_1401312a0();                                      // form type of the current record
    ChunkID FUN_1401316e0();                                      // type of the current chunk
    bool NextChunk();
    void FUN_140131a50(char* buffer);                             // reads the chunk as a string
    bool FUN_1401317f0(void* buffer, uint32_t size);             // reads the current chunk

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);
};

void FUN_141b0f450(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                               // the memory manager singleton
extern uint32_t DAT_1438cce00;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: symbol map (the game's global array operator)
void* operator new[](size_t size);

class TESRegionObjectList;

// src: symbol map (TESRegionObject)
class TESRegionObject
{
public:
    // src: symbol map (TESRegionObject::REGION_OBJECT_FILE_DATA)
    struct REGION_OBJECT_FILE_DATA
    {
        uint32_t m_object;          // 00
        int16_t m_parentIndex;      // 04
        uint8_t pad06[0x34 - 0x06];
    };

    // src: symbol map (TESRegionObject::REGION_OBJECT_FILE_DATA_OLD)
    struct REGION_OBJECT_FILE_DATA_OLD
    {
        uint32_t m_object;          // 00
        int16_t m_parentIndex;      // 04
        uint8_t pad06[0x18 - 0x06];
    };

    virtual ~TESRegionObject();
    virtual void vf01();
    virtual void* vf02();                                         // the placed object, if valid

    TESRegionObject* FUN_140294a60(TESRegionObject* parent, REGION_OBJECT_FILE_DATA* data);   // constructor
    TESRegionObject* FUN_140294920(TESRegionObject* parent, REGION_OBJECT_FILE_DATA_OLD* data);   // constructor

    uint8_t pad08[0x40 - 0x08];
    TESRegionObjectList* m_children;    // 40
    uint8_t pad48[0x50 - 0x48];
};

// src: symbol map (TESRegionObjectList::Add)
class TESRegionObjectList
{
public:
    bool Add(TESRegionObject* object);
};

// src: reasoned name (the object behind DAT_1458cf080 + 0x1018 reports load progress)
class LoadProgressTarget
{
public:
    virtual void vf000();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void vf008();
    virtual void vf009();
    virtual void vf00a();
    virtual void vf00b();
    virtual void vf00c();
    virtual void vf00d();
    virtual void vf00e();
    virtual void vf00f();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf01a();
    virtual void vf01b();
    virtual void vf01c();
    virtual void vf01d();
    virtual void vf01e();
    virtual void vf01f();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf02a();
    virtual void vf02b();
    virtual void vf02c();
    virtual void vf02d();
    virtual void vf02e();
    virtual void vf02f();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf03a();
};

// src: reasoned name (the source object at +0x1018)
class LoadProgressSource
{
public:
    virtual void vf00();
    virtual LoadProgressTarget* vf01();
};

// src: reasoned name (the singleton behind DAT_1458cf080)
struct LoadProgressOwner
{
    uint8_t pad0000[0x1018];
    LoadProgressSource* m_source;   // 1018
};

extern LoadProgressOwner* DAT_1458cf080;

// src: RTTI (TESRegionDataObjects)
class TESRegionDataObjects
{
public:
    virtual ~TESRegionDataObjects();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual TESRegionObjectList* GetObjectList();                 // slot 10
    virtual bool LoadRegionDataObjectsOld(TESFile* file);
};

// src: symbol map (TESRegionDataObjects::LoadRegionDataObjectsOld)
bool TESRegionDataObjects::LoadRegionDataObjectsOld(TESFile* file)
{
    if (!file || file->FUN_1401316e0() != CHUNK_RDOB)
        return false;
    const uint32_t size = file->m_chunkSize;
    const uint32_t count = size / (uint32_t)sizeof(TESRegionObject::REGION_OBJECT_FILE_DATA_OLD);
    const uint32_t remainder = size % (uint32_t)sizeof(TESRegionObject::REGION_OBJECT_FILE_DATA_OLD);
    if (!count)
        return true;
    if (DAT_1458cf080 && DAT_1458cf080->m_source && DAT_1458cf080->m_source->vf01())
        DAT_1458cf080->m_source->vf01()->vf03a();
    if (remainder)
        return false;
    TESRegionObject::REGION_OBJECT_FILE_DATA_OLD* data = new TESRegionObject::REGION_OBJECT_FILE_DATA_OLD[count];
    file->FUN_1401317f0(data, size);
    TESRegionObject** objects = new TESRegionObject*[count];
    memset(objects, 0, count * 4);
    for (uint32_t i = 0; i < count; ++i) {
        TESRegionObject* parent;
        if (data[i].m_parentIndex >= 0) {
            parent = objects[data[i].m_parentIndex];
            if (!parent)
                continue;
        } else {
            parent = 0;
        }
        void* memory = GetMemoryManager().Allocate(sizeof(TESRegionObject), 0, false);
        TESRegionObject* object = memory ? static_cast<TESRegionObject*>(memory)->FUN_140294920(parent, &data[i]) : 0;
        objects[i] = object;
        if (object && object->vf02()) {
            if (parent)
                parent->m_children->Add(objects[i]);
            else {
                TESRegionObjectList* list = GetObjectList();
                list->Add(objects[i]);
            }
        } else {
            if (objects[i])
                delete objects[i];
            objects[i] = 0;
        }
    }
    GetMemoryManager().Deallocate(data, false);
    GetMemoryManager().Deallocate(objects, false);
    return true;
}
