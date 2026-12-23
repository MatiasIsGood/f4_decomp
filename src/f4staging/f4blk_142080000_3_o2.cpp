// src/f4staging/f4blk_142080000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142083000
namespace f4m_142083000 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void FUN_1420ee6d0(Container* object, void* context, uint64_t size);

void FUN_142083000(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        FUN_1420ee6d0(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    FUN_1420ee6d0(object, context, capacity * 2 + 2);
}
}   // namespace f4m_142083000

// @f4 0x142083050
namespace f4m_142083050 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void FUN_1420ee870(Container* object, void* context, uint64_t size);

void FUN_142083050(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        FUN_1420ee870(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    FUN_1420ee870(object, context, capacity * 2 + 2);
}
}   // namespace f4m_142083050

// @f4 0x1420830a0
namespace f4m_1420830a0 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void FUN_1420eea00(Container* object, void* context, uint64_t size);

void FUN_1420830a0(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        FUN_1420eea00(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    FUN_1420eea00(object, context, capacity * 2 + 2);
}
}   // namespace f4m_1420830a0

// @f4 0x1420830f0
namespace f4m_1420830f0 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void FUN_1420eeb30(Container* object, void* context, uint64_t size);

void FUN_1420830f0(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        FUN_1420eeb30(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    FUN_1420eeb30(object, context, capacity * 2 + 2);
}
}   // namespace f4m_1420830f0

// @f4 0x142083140
namespace f4m_142083140 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void FUN_1420eec80(Container* object, void* context, uint64_t size);

void FUN_142083140(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        FUN_1420eec80(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    FUN_1420eec80(object, context, capacity * 2 + 2);
}
}   // namespace f4m_142083140

// @f4 0x142083190
namespace f4m_142083190 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void FUN_1420eedd0(Container* object, void* context, uint64_t size);

void FUN_142083190(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        FUN_1420eedd0(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    FUN_1420eedd0(object, context, capacity * 2 + 2);
}
}   // namespace f4m_142083190

// @f4 0x1420831e0
namespace f4m_1420831e0 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void FUN_1420eef90(Container* object, void* context, uint64_t size);

void FUN_1420831e0(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        FUN_1420eef90(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    FUN_1420eef90(object, context, capacity * 2 + 2);
}
}   // namespace f4m_1420831e0

// @f4 0x142083230
namespace f4m_142083230 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void FUN_1420ef130(Container* object, void* context, uint64_t size);

void FUN_142083230(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        FUN_1420ef130(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    FUN_1420ef130(object, context, capacity * 2 + 2);
}
}   // namespace f4m_142083230

// @f4 0x142083280
namespace f4m_142083280 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void FUN_1420ef2d0(Container* object, void* context, uint64_t size);

void FUN_142083280(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        FUN_1420ef2d0(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    FUN_1420ef2d0(object, context, capacity * 2 + 2);
}
}   // namespace f4m_142083280

// @f4 0x1420832d0
namespace f4m_1420832d0 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void FUN_1420ef470(Container* object, void* context, uint64_t size);

void FUN_1420832d0(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        FUN_1420ef470(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    FUN_1420ef470(object, context, capacity * 2 + 2);
}
}   // namespace f4m_1420832d0

// @f4 0x142083320
namespace f4m_142083320 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void FUN_1420ef5c0(Container* object, void* context, uint64_t size);

void FUN_142083320(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        FUN_1420ef5c0(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    FUN_1420ef5c0(object, context, capacity * 2 + 2);
}
}   // namespace f4m_142083320

// @f4 0x142083370
namespace f4m_142083370 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void FUN_1420ef710(Container* object, void* context, uint64_t size);

void FUN_142083370(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        FUN_1420ef710(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    FUN_1420ef710(object, context, capacity * 2 + 2);
}
}   // namespace f4m_142083370

// @f4 0x1420833c0
namespace f4m_1420833c0 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void FUN_1420ef8c0(Container* object, void* context, uint64_t size);

void FUN_1420833c0(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        FUN_1420ef8c0(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    FUN_1420ef8c0(object, context, capacity * 2 + 2);
}
}   // namespace f4m_1420833c0

// @f4 0x142083410
namespace f4m_142083410 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void FUN_1420efa50(Container* object, void* context, uint64_t size);

void FUN_142083410(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        FUN_1420efa50(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    FUN_1420efa50(object, context, capacity * 2 + 2);
}
}   // namespace f4m_142083410

// @f4 0x142083460
namespace f4m_142083460 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void FUN_1420efba0(Container* object, void* context, uint64_t size);

void FUN_142083460(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        FUN_1420efba0(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    FUN_1420efba0(object, context, capacity * 2 + 2);
}
}   // namespace f4m_142083460

// @f4 0x1420834b0
namespace f4m_1420834b0 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void FUN_1420efd40(Container* object, void* context, uint64_t size);

void FUN_1420834b0(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        FUN_1420efd40(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    FUN_1420efd40(object, context, capacity * 2 + 2);
}
}   // namespace f4m_1420834b0

// @f4 0x142083500
namespace f4m_142083500 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void FUN_1420efee0(Container* object, void* context, uint64_t size);

void FUN_142083500(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        FUN_1420efee0(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    FUN_1420efee0(object, context, capacity * 2 + 2);
}
}   // namespace f4m_142083500

// @f4 0x142083550
namespace f4m_142083550 {
struct ASRefCountCollector
{
    char gap[0xd0];
    unsigned int generation;
    unsigned int runsToUpgradeGen;
    unsigned int runsToCollectYoung;
    unsigned int runsToCollectOld;
    unsigned int CheckGenerations(bool* upgradeGen);
};

// src: PC_PDB_2019 0x142083550
unsigned int ASRefCountCollector::CheckGenerations(bool* upgradeGen)
{
    unsigned int result = 0;
    *upgradeGen = false;
    unsigned int generation = this->generation;
    if (generation == 0) goto done;
    if (generation % runsToCollectOld == 0) result = 2;
    else if (generation % runsToCollectYoung == 0) result = 1;
    if (generation % runsToUpgradeGen == 0) *upgradeGen = true;
done:
    return result;
}
}   // namespace f4m_142083550

// @f4 0x1420835b0
namespace f4m_1420835b0 {
struct Context_1420835b0 {
    void* object;                        
};

struct Info_1420835b0 {
    uint32_t flags;                      
    uint32_t unk04;                      
    uint64_t unk08;                      
    uint64_t handle;                     
};

struct RefCounted_1420835b0 {
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint32_t refCount;                   
};

struct Scope_1420835b0 {
    uint64_t unk00;                      
    RefCounted_1420835b0* counter;       
};

extern "C" uint8_t DAT_142ebdf70;

extern "C" void* FUN_14205fb80(Scope_1420835b0* scope, int code, void* object);
extern "C" void FUN_1420d8400(void* object, void* value, void* data);
extern "C" void FUN_1421aca00(RefCounted_1420835b0* counter);

static inline bool specialKind_1420835b0(uint32_t kind, const Info_1420835b0* info)
{
    uint32_t delta = kind - 0xc;
    return (delta <= 3 || kind == 0xa) && info->handle == 0;
}

void FUN_1420835b0(Context_1420835b0* context, Info_1420835b0* info)
{
    uint32_t kind = info->flags & 0x1f;
    if (kind != 0 && !specialKind_1420835b0(kind, info))
        return;

    void* object = context->object;
    int code = specialKind_1420835b0(kind, info) ? 0x3f1 : 0x3f2;

    Scope_1420835b0 scope;
    void* value = FUN_14205fb80(&scope, code, object);
    FUN_1420d8400(object, value, &DAT_142ebdf70);

    RefCounted_1420835b0* counter = scope.counter;
    if (--counter->refCount == 0)
        FUN_1421aca00(counter);
}
}   // namespace f4m_1420835b0

// @f4 0x1420836f0
namespace f4m_1420836f0 {
class HandleManager_142068630;

struct MemoryManagerVtbl_1420836f0;

struct MemoryManager_1420836f0
{
    MemoryManagerVtbl_1420836f0* vtbl;   
};

struct MemoryManagerVtbl_1420836f0
{
    void* unk00;   
    void* unk08;   
    void* unk10;   
    void* unk18;   
    void* unk20;   
    void* unk28;   
    void* unk30;   
    void* unk38;   
    void* unk40;   
    void* unk48;   
    void* unk50;   
    void* unk58;   
    void (*unk60)(MemoryManager_1420836f0* self, void* block);   
};

struct RefCountedBlock_1420836f0
{
    int32_t refCount;   
};

struct SharedHandle_1420836f0
{
    uint32_t flags;                    
    uint32_t unk04;                    
    RefCountedBlock_1420836f0* block;  
    void* unk10;                       
    void* unk18;                       
};

extern HandleManager_142068630* DAT_146577eb0;

void FUN_1420c6890(SharedHandle_1420836f0* handle);

void FUN_1420836f0(SharedHandle_1420836f0* handle)
{
    uint32_t flags = handle->flags;
    if ((int)(flags & 0x1f) > 9)
    {
        if ((uint8_t)(flags >> 9) & 1)
        {
            RefCountedBlock_1420836f0* block = handle->block;
            if (--block->refCount == 0)
                (*reinterpret_cast<MemoryManager_1420836f0**>(&DAT_146577eb0))->vtbl->unk60((*reinterpret_cast<MemoryManager_1420836f0**>(&DAT_146577eb0)), block);
            handle->block = 0;
            handle->unk10 = 0;
            handle->unk18 = 0;
            handle->flags = 0;
            return;
        }
        FUN_1420c6890(handle);
    }
    handle->flags = 0;
}
}   // namespace f4m_1420836f0

// @f4 0x142083750
namespace f4m_142083750 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class PtrReleaseProxy328
{
public:
    uint8_t pad00[0x20];
    PtrReleaseProxy328* next;
};

class AmpStats;

class RefCountCollector328
{
public:
    uint8_t pad00[0x94];
    unsigned char flags;
    PtrReleaseProxy328* head;

    void CleanDelayedReleaseProxies(AmpStats* ampStats);
};

void FUN_14210ebf0(PtrReleaseProxy328* obj);
void FUN_14210ec90(PtrReleaseProxy328* obj);

// src: PC_PDB_2019 0x142083750
void RefCountCollector328::CleanDelayedReleaseProxies(AmpStats* ampStats)
{
    if (head != 0)
    {
        FUN_14210ebf0(head);
    }

    PtrReleaseProxy328* current = head;
    if (current != 0)
    {
        FUN_14210ec90(current);
    }

    PtrReleaseProxy328* nullPtr = 0;
    head = nullPtr;

    if (current != 0)
    {
        flags = (unsigned char)(flags | 0x10);
        do
        {
            if (current->next != 0)
            {
                FUN_14210ebf0(current->next);
            }

            PtrReleaseProxy328* next = current->next;
            if (next != 0)
            {
                FUN_14210ec90(next);
            }

            current->next = nullPtr;

            if (next != 0)
            {
                FUN_14210ebf0(next);
            }

            FUN_14210ec90(current);
            current = next;
            if (current != 0)
            {
                FUN_14210ec90(current);
            }
        } while (current != 0);
    }
}

}
}
}
}   // namespace f4m_142083750

// @f4 0x142083810
namespace f4m_142083810 {
void FUN_1420c7dc0(void* self, void* arg, uint64_t flags);

struct Container_142083810
{
    uint64_t unk00;   
    uint64_t count;   
    uint64_t unk10;   
};

void FUN_142083810(Container_142083810* self)
{
    if (self->count > 0 && (self->unk10 & ~(uint64_t)1) > 0)
        FUN_1420c7dc0(self, self, 0);
    self->count = 0;
}
}   // namespace f4m_142083810

// @f4 0x142083860
namespace f4m_142083860 {
struct Manager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

struct Object
{
    void* pointer;
    uint64_t unknown008;
    uint64_t unknown010;
};

extern Manager* DAT_146577eb0;

void FUN_142083860(Object* object)
{
    if (object->unknown008 <= 0ull || (object->unknown010 & ~1ull) <= 0ull)
    {
        object->unknown008 = 0ull;
        return;
    }
    if (object->pointer != NULL)
    {
        DAT_146577eb0->unknown060(object->pointer);
        object->pointer = NULL;
    }
    object->unknown010 = 0ull;
    object->unknown008 = 0ull;
}
}   // namespace f4m_142083860

// @f4 0x1420838c0
namespace f4m_1420838c0 {
struct Manager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

struct Object
{
    void* pointer;
    uint64_t unknown008;
    uint64_t unknown010;
};

extern Manager* DAT_146577eb0;

void FUN_1420838c0(Object* object)
{
    if (object->unknown008 <= 0ull || (object->unknown010 & ~1ull) <= 0ull)
    {
        object->unknown008 = 0ull;
        return;
    }
    if (object->pointer != NULL)
    {
        DAT_146577eb0->unknown060(object->pointer);
        object->pointer = NULL;
    }
    object->unknown010 = 0ull;
    object->unknown008 = 0ull;
}
}   // namespace f4m_1420838c0

// @f4 0x142083920
namespace f4m_142083920 {
struct Manager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

struct Object
{
    void* pointer;
    uint64_t unknown008;
    uint64_t unknown010;
};

extern Manager* DAT_146577eb0;

void FUN_142083920(Object* object)
{
    if (object->unknown008 <= 0ull || (object->unknown010 & ~1ull) <= 0ull)
    {
        object->unknown008 = 0ull;
        return;
    }
    if (object->pointer != NULL)
    {
        DAT_146577eb0->unknown060(object->pointer);
        object->pointer = NULL;
    }
    object->unknown010 = 0ull;
    object->unknown008 = 0ull;
}
}   // namespace f4m_142083920

// @f4 0x142083980
namespace f4m_142083980 {
struct Manager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

struct Object
{
    void* pointer;
    uint64_t unknown008;
    uint64_t unknown010;
};

extern Manager* DAT_146577eb0;

void FUN_142083980(Object* object)
{
    if (object->unknown008 <= 0ull || (object->unknown010 & ~1ull) <= 0ull)
    {
        object->unknown008 = 0ull;
        return;
    }
    if (object->pointer != NULL)
    {
        DAT_146577eb0->unknown060(object->pointer);
        object->pointer = NULL;
    }
    object->unknown010 = 0ull;
    object->unknown008 = 0ull;
}
}   // namespace f4m_142083980

// @f4 0x1420839e0
namespace f4m_1420839e0 {
struct Manager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

struct Object
{
    void* pointer;
    uint64_t unknown008;
    uint64_t unknown010;
};

extern Manager* DAT_146577eb0;

void FUN_1420839e0(Object* object)
{
    if (object->unknown008 <= 0ull || (object->unknown010 & ~1ull) <= 0ull)
    {
        object->unknown008 = 0ull;
        return;
    }
    if (object->pointer != NULL)
    {
        DAT_146577eb0->unknown060(object->pointer);
        object->pointer = NULL;
    }
    object->unknown010 = 0ull;
    object->unknown008 = 0ull;
}
}   // namespace f4m_1420839e0

// @f4 0x142083af0
namespace f4m_142083af0 {
struct Manager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

struct Object
{
    void* pointer;
    uint64_t unknown008;
    uint64_t unknown010;
};

extern Manager* DAT_146577eb0;

void FUN_142083af0(Object* object)
{
    if (object->unknown008 <= 0ull || (object->unknown010 & ~1ull) <= 0ull)
    {
        object->unknown008 = 0ull;
        return;
    }
    if (object->pointer != NULL)
    {
        DAT_146577eb0->unknown060(object->pointer);
        object->pointer = NULL;
    }
    object->unknown010 = 0ull;
    object->unknown008 = 0ull;
}
}   // namespace f4m_142083af0

// @f4 0x142083be0
namespace f4m_142083be0 {
class MemoryManager_142083be0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

struct Object_142083be0;

struct Slot_142083be0 {
    int64_t key;            // 0x00
    uint64_t unk08;         // 0x08
    Object_142083be0* obj;  // 0x10
    uint8_t owned;          // 0x18
    uint8_t unk19;
    uint16_t unk1a;
    uint32_t unk1c;
};

struct Table_142083be0 {
    uint64_t unk00;
    uint64_t lastIndex;     // 0x08
    Slot_142083be0 slots[1];    // 0x10
};

class HandleManager_142068630;

extern HandleManager_142068630* DAT_146577eb0;

void FUN_142067a20(Object_142083be0* obj);

void FUN_142083be0(Table_142083be0** self)
{
    Table_142083be0* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot_142083be0& slot = (*self)->slots[index];
            if (slot.key != -2) {
                Object_142083be0* obj = slot.obj;
                if (obj) {
                    if (slot.owned) {
                        slot.owned = 0;
                        FUN_142067a20(obj);
                        ((MemoryManager_142083be0*)DAT_146577eb0)->unk60(obj);
                    }
                    slot.obj = 0;
                }
                slot.owned = 0;
                slot.key = -2;
            }
        }
        ((MemoryManager_142083be0*)DAT_146577eb0)->unk60(*self);
        *self = 0;
    }
}
}   // namespace f4m_142083be0

// @f4 0x142083cb0
namespace f4m_142083cb0 {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};

extern "C" MemoryHeap* DAT_146577eb0;

extern "C" void FUN_1420c6790(const void* obj);

namespace GFx
{
namespace AS3
{
class RefCountBaseGC328
{
public:
    unsigned char m_pad[0x20];
    unsigned int m_refCount;
};

template <class T>
class SPtr
{
public:
    ~SPtr()
    {
        uintptr_t p = reinterpret_cast<uintptr_t>(m_ptr);
        if (p)
        {
            if (p & 1)
            {
                m_ptr = reinterpret_cast<T*>(p - 1);
            }
            else
            {
                RefCountBaseGC328* obj = reinterpret_cast<RefCountBaseGC328*>(p);
                if (obj->m_refCount & 0x3fffff)
                {
                    --obj->m_refCount;
                    FUN_1420c6790(obj);
                }
            }
        }
    }

private:
    T* m_ptr;
};

namespace InstanceTraits
{
class Function;
}
}
}

template <class T, int Stat>
struct AllocatorLH
{
    static void Free(void* address)
    {
        DAT_146577eb0->Free(address);
    }
};

template <class Key>
class FixedSizeHash;

template <class Key, class Value, class Hash>
struct HashNode
{
    struct NodeHashF;
    struct NodeAltHashF;

    Key First;
    Value Second;
};

template <class Node, class Hash>
class HashsetCachedNodeEntry
{
public:
    enum { Empty = -2 };

    void Clear()
    {
        if (NextInChain != Empty)
        {
            Value.~Node();
            NextInChain = Empty;
        }
    }

private:
    intptr_t NextInChain;
    size_t HashValue;
    Node Value;
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
public:
    void Clear();

private:
    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef GFx::AS3::SPtr<GFx::AS3::InstanceTraits::Function> FunctionPtr;
typedef HashNode<unsigned long, FunctionPtr, FixedSizeHash<unsigned long> > FunctionNode;
typedef HashsetCachedNodeEntry<FunctionNode, FunctionNode::NodeHashF> FunctionEntry;

// src: PC_PDB_2019 0x142083cb0
template <>
void HashSetBase<FunctionNode, FunctionNode::NodeHashF, FunctionNode::NodeAltHashF,
                 AllocatorLH<unsigned long, 340>, FunctionEntry>::Clear()
{
    if (pTable)
    {
        const size_t sizeMask = pTable->SizeMask;
        for (size_t index = 0; index <= sizeMask; ++index)
            pTable->Entries()[index].Clear();
        AllocatorLH<unsigned long, 340>::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace f4m_142083cb0

// @f4 0x142083d60
namespace f4m_142083d60 {
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* ptr);
};

extern MemoryHeap* DAT_146577eb0;

struct GlobalHeap
{
    static MemoryHeap& get() { return *DAT_146577eb0; }
};

struct Entry_142083d60
{
    int64_t nextInChain;            // 0x00
    void* key;                      // 0x08
    int64_t value;                  // 0x10
};

struct TableType_142083d60
{
    uint64_t entryCount;            // 0x00
    uint64_t sizeMask;              // 0x08
    Entry_142083d60 entries[1];     // 0x10
};

// Scaleform HashSetBase<HashNode<ASStringNode*, __int64, ...>, ...>::Clear
class Map_142083d60
{
public:
    void FUN_142083d60();

    TableType_142083d60* pTable;
};

// src: PC_PDB_2019 0x142083d60
void Map_142083d60::FUN_142083d60()
{
    if (pTable)
    {
        uint64_t mask = pTable->sizeMask;
        for (uint64_t i = 0; i <= mask; ++i)
        {
            Entry_142083d60& entry = pTable->entries[i];
            if (entry.nextInChain != -2)
                entry.nextInChain = -2;
        }
        GlobalHeap::get().Free(pTable);
        pTable = 0;
    }
}
}   // namespace f4m_142083d60

// @f4 0x142083dc0
namespace f4m_142083dc0 {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};

extern "C" MemoryHeap* DAT_146577eb0;

template <class T, int Stat>
struct AllocatorGH
{
    static void Free(void* address)
    {
        if (address)
            DAT_146577eb0->Free(address);
    }
};

namespace GFx
{
namespace AS3
{
class GASRefCountBase;
class WeakProxy;
}
}

template <class Key>
class FixedSizeHash;

template <class Key, class Value, class Hash>
struct HashNode
{
    struct NodeHashF;
    struct NodeAltHashF;

    Key First;
    Value Second;
};

template <class Node, class Hash>
struct HashsetCachedNodeEntry
{
    enum { Empty = -2 };

    void Clear()
    {
        if (NextInChain != Empty)
        {
            Value.~Node();
            NextInChain = Empty;
        }
    }

    intptr_t NextInChain;
    size_t HashValue;
    Node Value;
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
public:
    void Clear();

private:
    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef GFx::AS3::GASRefCountBase* RefKey;
typedef HashNode<RefKey, GFx::AS3::WeakProxy*, FixedSizeHash<RefKey> > WeakProxyNode;
typedef HashsetCachedNodeEntry<WeakProxyNode, WeakProxyNode::NodeHashF> WeakProxyEntry;

// src: PC_PDB_2019 0x142083dc0
template <>
void HashSetBase<WeakProxyNode, WeakProxyNode::NodeHashF, WeakProxyNode::NodeAltHashF,
                 AllocatorGH<RefKey, 2>, WeakProxyEntry>::Clear()
{
    if (pTable)
    {
        const size_t sizeMask = pTable->SizeMask;
        for (size_t index = 0; index <= sizeMask; ++index)
            pTable->Entries()[index].Clear();
        AllocatorGH<RefKey, 2>::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace f4m_142083dc0

// @f4 0x142083e20
namespace f4m_142083e20 {
class HandleManager_142068630;

class MemoryManager_142083e20 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

struct Object_142083e20;

struct Slot_142083e20 {
    int64_t key;                     
    uint64_t unk08;                  
    Object_142083e20* obj;           
    uint64_t unk18;                  
};

struct Table_142083e20 {
    uint64_t unk00;                  
    uint64_t lastIndex;              
    Slot_142083e20 slots[1];         
};

class HandleManager_142083e20;
extern HandleManager_142068630* DAT_146577eb0;

void FUN_142128e20(Object_142083e20* obj);

void FUN_142083e20(Table_142083e20** self)
{
    Table_142083e20* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot_142083e20& slot = (*self)->slots[index];
            if (slot.key != -2) {
                Object_142083e20* obj = slot.obj;
                if (obj)
                    FUN_142128e20(obj);
                slot.key = -2;
            }
        }
        ((MemoryManager_142083e20*)DAT_146577eb0)->unk60(*self);
        *self = 0;
    }
}
}   // namespace f4m_142083e20

// @f4 0x142083eb0
namespace f4m_142083eb0 {
// src: PC_PDB_2019 0x142083eb0
// Scaleform HashSetBase<HashNode<Object::DynAttrsKey, AS3::Value>>::Clear: destroys all used nodes, marks them empty, frees the
// table through the global heap and leaves the set without a table.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
// The dynamic-attribute node record (destructor at 0x142068ad0).
struct Record142068ad0
{
    ~Record142068ad0();

    uint8_t data[0x30];
};

class Value
{
};

class Object
{
public:
    struct DynAttrsKey
    {
        struct HashFunctor
        {
        };
    };
};
}
}

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    struct NodeAltHashF
    {
    };

    GFx::AS3::Record142068ad0 kRecord;
};

class MemoryHeap
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* ptr);
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

template <class T, int SID>
struct AllocatorLH
{
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    void Clear();

private:
    Entry& E(unsigned __int64 index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    TableType* pTable;
};

typedef HashNode<GFx::AS3::Object::DynAttrsKey, GFx::AS3::Value, GFx::AS3::Object::DynAttrsKey::HashFunctor> SetC;
typedef SetC::NodeHashF SetHashF;
typedef SetC::NodeAltHashF SetAltHashF;
typedef AllocatorLH<GFx::AS3::Object::DynAttrsKey, 2> SetAllocator;
typedef HashsetCachedNodeEntry<SetC, SetHashF> SetEntry;

template <>
void HashSetBase<SetC, SetHashF, SetAltHashF, SetAllocator, SetEntry>::Clear()
{
    if (pTable)
    {
        unsigned __int64 i, n = pTable->SizeMask;
        for (i = 0; i <= n; i++)
        {
            SetEntry* e = &E(i);
            if (!e->IsEmpty())
                e->Clear();
        }
        SetAllocator::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace f4m_142083eb0

// @f4 0x142083f40
namespace f4m_142083f40 {
struct RefCounted_142084670;
class HandleManager_142068630;

class MemoryManager_142083f40 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

extern HandleManager_142068630* DAT_146577eb0;
void FUN_1420c6790(RefCounted_142084670*);

struct Slot_142083f40 {
    int64_t key;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t ref;
};

struct Table_142083f40 {
    uint64_t unk00;
    uint64_t lastIndex;
    Slot_142083f40 slots[1];
};

void FUN_142083f40(Table_142083f40** self)
{
    Table_142083f40* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot_142083f40& slot = (*self)->slots[index];
            if (slot.key != -2) {
                uint64_t ref = slot.ref;
                if (ref) {
                    if (ref & 1) {
                        --ref;
                        slot.ref = ref;
                    } else {
                        uint32_t count = *(uint32_t*)(ref + 0x20);
                        if (count & 0x3fffff) {
                            --count;
                            *(uint32_t*)(ref + 0x20) = count;
                            FUN_1420c6790(reinterpret_cast<RefCounted_142084670*>((void*)ref));
                        }
                    }
                }
                slot.key = -2;
            }
        }
        (*reinterpret_cast<MemoryManager_142083f40**>(&DAT_146577eb0))->unk60(*self);
        *self = 0;
    }
}
}   // namespace f4m_142083f40
