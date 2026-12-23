// src/f4staging/f4blk_140600000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x1406030a0
namespace f4m_1406030a0 {
// src: reasoned (a list of pointers: data at 0x00, size at 0x10)
struct PointerList_1406030a0
{
    void FUN_140567790(uint32_t index, uint32_t count); // removes entries
    void FUN_1405cd830(uint32_t flags);                 // deleting destructor

    void**   data; // 0x00
    uint64_t unk08;
    uint32_t size; // 0x10
};

// src: reasoned
struct Slot_1406030a0
{
    uint8_t                unk00[0x30];
    PointerList_1406030a0* list; // 0x30
};

// src: reasoned
struct Owner_1406030a0
{
    void FUN_1406030a0(int32_t slot, void* item);

    uint8_t         unk000[0x698];
    Slot_1406030a0* slots[1]; // 0x698
};

// Removes the item from the slot's list, deleting the list once it is empty.
void Owner_1406030a0::FUN_1406030a0(int32_t slot, void* item)
{
    Slot_1406030a0* s = slots[slot];
    if (s && s->list)
    {
        PointerList_1406030a0* list = s->list;
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < list->size && index == 0xFFFFFFFF; ++i)
        {
            if (list->data[i] == item)
                index = i;
        }
        if (index < 0xFFFFFFFF)
            list->FUN_140567790(index, 1);
        if (slots[slot]->list->size == 0)
        {
            PointerList_1406030a0* empty = slots[slot]->list;
            if (empty)
                empty->FUN_1405cd830(1);
            slots[slot]->list = NULL;
        }
    }
}
}   // namespace f4m_1406030a0

// @f4 0x140603140
namespace f4m_140603140 {
struct Arr8 {
    void** data;
    uint8_t unk08[8];
    uint32_t size;
};

struct Holder {
    uint8_t unk00[0x30];
    Arr8* arr30;
};

struct TESRace {
    uint8_t unk00[0x698];
    Holder* holders698[1];
};

// src: PC_PDB_2019 0x140603140
bool target_140603140(TESRace* self, int32_t idx, void* target) {
    bool found = false;
    Holder* h = self->holders698[idx];
    if (h && h->arr30) {
        uint32_t n = h->arr30->size;
        uint32_t res = 0xffffffffu;
        for (uint32_t i = 0; i < n && res == 0xffffffffu; ++i) {
            if (h->arr30->data[i] == target) {
                res = i;
            }
        }
        if (res < 0xffffffffu) {
            found = true;
        }
    }
    return found;
}
}   // namespace f4m_140603140

// @f4 0x1406031c0
namespace f4m_1406031c0 {
class MemoryManager;

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // allocates from the heap

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_141b10fd0(void* allocator) throw();   // the heap allocator's constructor
void FUN_141b10d00(uint32_t* size) throw();    // the array base's constructor

// A list of item pointers (0x18 bytes).
struct L31C0List {
    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10

    L31C0List()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base.size);
    }
};

// A holder made per kind (0x68 bytes): its item list at +0x20.
struct L31C0Holder {
    char unk00[0x20];      // 00
    L31C0List* items;      // 20
    char unk28[0x40];      // 28
};

// The owner of the holders: one per kind at +0x698.
struct L31C0Owner {
    char unk000[0x698];        // 000
    L31C0Holder* holders[1];   // 698
};

L31C0Holder* FUN_14060c450(void* memory);  // constructs a holder

// Allocates from the heap through the manager singleton.
__forceinline void* L31C0Allocate(size_t size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

// src: reasoned name (adds an item to a kind's list; the real name is not known yet).
// Makes the kind's holder and its item list on first use, then appends the item.
void FUN_1406031c0(L31C0Owner* owner, int32_t kind, void* item)
{
    if (!item) {
        return;
    }
    L31C0Holder*& slot = owner->holders[kind];
    L31C0Holder* holder = slot;
    if (!holder) {
        void* memory = L31C0Allocate(sizeof(L31C0Holder));
        holder = memory ? FUN_14060c450(memory) : NULL;
        slot = holder;
    }
    if (!holder->items) {
        void* memory = L31C0Allocate(sizeof(L31C0List));
        holder->items = memory ? new (memory) L31C0List : NULL;
    }
    L31C0List* list = holder->items;
    const uint32_t index = list->base.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&list->allocator),
                                                       list->allocator.capacity, sizeof(void*));
    if (index != 0xFFFFFFFF) {
        new (&static_cast<void**>(list->allocator.data)[index]) void*(item);
    }
}
}   // namespace f4m_1406031c0

// @f4 0x1406032f0
namespace f4m_1406032f0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x698];
    Object2* m698;
};

struct Object2
{
    uint8_t pad0[0x18];
    Object4* m18;
};

struct Object3
{
    uint8_t pad0[0x10];
    unsigned char m10;
};

struct Object4
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    unsigned char m10;
};

struct Object5
{
    void* m0;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c4a948[];
extern unsigned char DAT_1438cc980[];
void* FUN_14060c450(Object3*);
Object3* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, void*);
void FUN_141b10d00(void*);
int FUN_141b10d80(void*, void*, int, int);
void FUN_141b10fd0(Object3*);

void FUN_1406032f0(void* apThis, int aeSex, void* apNPC)
{
    StackObj20 tmp;
    if (apNPC != 0)
    {
        Object* sub = (Object*)((uint8_t*)apThis + (__int64)aeSex * 8);
        Object2* value9 = sub->m698;
        if (sub->m698 == 0)
        {
            void* value4 = sub->m698;
            if (DAT_1438cce00 != 2)
            {
                void* value2 = sub->m698;
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                value4 = value2;
            }
            Object3* result2 = (Object3*)(FUN_141b0efd0(DAT_1438cc980, 0 + 0x68, 0, 0));
            void* value8;
            if (result2 != 0)
            {
                void* result3 = FUN_14060c450(result2);
                value8 = result3;
            }
            else
            {
                value8 = 0;
            }
            sub->m698 = (Object2*)value8;
            value9 = (Object2*)value8;
        }
        Object* value16 = sub;
        if (value9->m18 == 0)
        {
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            Object3* result5 = (Object3*)(FUN_141b0efd0(DAT_1438cc980, 0 + 0x18, 0, 0));
            Object3* value15;
            if (result5 != 0)
            {
                FUN_141b10fd0(result5);
                FUN_141b10d00(&result5->m10);
                value15 = result5;
            }
            else
            {
                value15 = 0;
            }
            value9->m18 = (Object4*)value15;
            value16 = (Object*)value15;
        }
        Object4* value17 = value9->m18;
        int value18 = value9->m18->m8;
        void* value19 = &value9->m18->m10;
        tmp.m0 = DAT_142c4a948;
        tmp.m8 = value17;
        unsigned int result8 = FUN_141b10d80(value19, &tmp, value18, 8);
        if (result8 != -1)
        {
            void* sub2 = (void*)((uint8_t*)value17->m0 + (__int64)result8 * 8);
            if (sub2 != 0)
            {
                *(void**)sub2 = apNPC;
            }
        }
    }
}
}   // namespace f4m_1406032f0

// @f4 0x140603420
namespace f4m_140603420 {
// TESRace::SetDefaultHairColor  // src: PDB 1.10.155

enum SEX : int  // src: PDB 1.10.155
{
    SEX_NONE = -1,
    SEX_MALE = 0,
    SEX_FEMALE = 1,
    SEX_COUNT = 2,
};

struct BGSColorForm;  // src: PDB 1.10.155

struct FaceRelatedData  // src: PDB 1.10.155
{
    char pad00[0x28];
    BGSColorForm* pDefaultHairColor;  // 0x28
    char pad30[0x38];
};
static_assert(sizeof(FaceRelatedData) == 0x68, "FaceRelatedData size");

struct TESRace  // src: PDB 1.10.155
{
    char pad00[0x698];
    FaceRelatedData* pFaceRelatedData[2];  // 0x698
};

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// TESRace::FaceRelatedData::FaceRelatedData  // src: PDB 1.10.155
extern "C" void* FUN_14060c450(void* aThis);

// MemoryManager::Allocate  // src: PDB 1.10.155
extern "C" void* FUN_141b0efd0(void* aPool, unsigned int aSize, unsigned int aAlign, bool aZeroed);

// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern "C" void FUN_141b0f450(void* aBuffer, void* aFence);

// FUN_140603420  // src: PDB 1.10.155
extern "C" void FUN_140603420(TESRace* this_ptr, SEX aeSex, BGSColorForm* apCol)
{
    if (apCol != nullptr)
    {
        if (this_ptr->pFaceRelatedData[aeSex] == nullptr)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FaceRelatedData* v7 = (FaceRelatedData*)FUN_141b0efd0(DAT_1438cc980, sizeof(FaceRelatedData), 0, false);
            if (v7 != nullptr)
                v7 = (FaceRelatedData*)FUN_14060c450(v7);
            this_ptr->pFaceRelatedData[aeSex] = v7;
        }
    }

    FaceRelatedData* faceData = this_ptr->pFaceRelatedData[aeSex];
    if (faceData != nullptr)
        faceData->pDefaultHairColor = apCol;
}
}   // namespace f4m_140603420

// @f4 0x1406034d0
namespace f4m_1406034d0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct HandlerSlot {
    uint8_t unk00[0x10];
    void* target;
};

HandlerSlot* FUN_14060c450(void* memory);

struct HandlerTable {
    void FUN_1406034d0(int32_t index, void* target);

    uint8_t unk000[0x698];
    HandlerSlot* slots[1];
};

// Points slot index at the target, creating the slot on first use.
void HandlerTable::FUN_1406034d0(int32_t index, void* target) {
    if (target && !slots[index]) {
        void* memory = GetMemoryManager()->Allocate(0x68, 0, false);
        slots[index] = memory ? FUN_14060c450(memory) : 0;
    }
    HandlerSlot* slot = slots[index];
    if (slot) {
        slot->target = target;
    }
}
}   // namespace f4m_1406034d0

// @f4 0x140603780
namespace f4m_140603780 {
// A path buffer (0x120 bytes): its storage, the text pointer and the length.
struct P3780Path {
    char storage[0x108];     // 000
    const char* text;        // 108
    uint32_t length;         // 110
    char unk114[0x0C];       // 114

    P3780Path() : text(NULL), length(0) {}

    const char* c_str() const
    {
        return text ? text : "";
    }
};

// A pooled string.
struct P3780Name {
    void* data;   // 00
};

// A model slot (0x30 bytes): slot 7 (vtable offset 0x38) gives the model's path.
class P3780Model {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual const char* GetModelPath();  // 7

    char unk08[0x28];        // 08
};

// The object whose two model names are rebuilt.
struct P3780Object {
    char unk000[0x1D8];          // 000
    uint32_t flags;              // 1D8 (bit 9: one model for both)
    char unk1DC[0x10C];          // 1DC
    P3780Model models[2];        // 2E8
    P3780Name names[2];          // 348
};

void FUN_141b457e0(const char* path, P3780Path* folder, P3780Path* file);          // splits a path
bool FUN_140802910(const char* folder, const char* file, P3780Path* result);        // builds the name
P3780Name* FUN_141b41d40(P3780Name* name, const char* text);                       // makes a pooled string
void FUN_141b41fc0(P3780Name* name, const P3780Name* other);                       // assigns a pooled string
void FUN_141b41e60(P3780Name* name);                                               // destroys the string

inline bool P3780Bit(uint32_t flags, int bit)
{
    return (flags >> bit) & 1;
}

// src: reasoned name (rebuilds the model names; the real name is not known yet).
// For each of the two models (the first for both when flag 9 is set): splits its path and stores the name built
// from the parts in the object's names at +0x348.
void FUN_140603780(P3780Object* object)
{
    for (uint32_t i = 0; i < 2; ++i) {
        P3780Path built;
        P3780Path folder;
        P3780Path file;
        const int32_t index = P3780Bit(object->flags, 9) ? 0 : static_cast<int32_t>(i);
        FUN_141b457e0(object->models[index].GetModelPath(), &folder, &file);
        if (FUN_140802910(folder.c_str(), file.c_str(), &built)) {
            P3780Name name;
            FUN_141b41fc0(&object->names[i], FUN_141b41d40(&name, built.c_str()));
            FUN_141b41e60(&name);
        }
    }
}
}   // namespace f4m_140603780

// @f4 0x1406038c0
namespace f4m_1406038c0 {
// Gamebryo scene-graph and facegen types; the shared headers do not carry them yet.

class NiRTTI;
class NiAVObject;
class BSShaderProperty;

// The face objects a facegen node owns.
class BSFaceGenData
{
public:
    uint8_t m_unused[0x128];      // 0x000
    NiAVObject** m_faceObjects;   // 0x128
    uint8_t m_unused130[2];       // 0x130
    uint16_t m_numFaceObjects;    // 0x132
};

// One texture of a facegen texture set.
class BSFaceGenTexture
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual const NiRTTI* GetRTTI();   // vtable slot 2

    uint8_t m_unused08[0x28];      // 0x08
    uint64_t m_flags;              // 0x30
    uint8_t m_unused38[0x20];      // 0x38
    BSShaderProperty* m_property;  // 0x58
};

// The texture set a facegen node carries.
class BSFaceGenTextureSet
{
public:
    uint8_t m_unused[0x138];       // 0x000
    BSFaceGenTexture* m_texture;   // 0x138
};

// The shader property whose textures are released.
class BSShaderProperty
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void ReleaseTextures();   // vtable slot 10
};

class NiAVObject
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual BSFaceGenData* GetFaceGenData();       // vtable slot 4
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual BSFaceGenTextureSet* GetTextureSet();  // vtable slot 8
};

class TESRace
{
public:
    void StripFacegenTextures(NiAVObject* apObj);
};

// The RTTI record of the texture class the facegen code recognises.
extern "C" const NiRTTI DAT_146721908;

// src: PC_PDB_2019 0x1406038c0
void TESRace::StripFacegenTextures(NiAVObject* apObj)
{
    if (!apObj)
        return;

    BSFaceGenData* pData = apObj->GetFaceGenData();
    BSFaceGenTexture* pTexture = 0;
    if (pData)
    {
        for (uint32_t i = 0; i < pData->m_numFaceObjects; ++i)
            this->StripFacegenTextures(pData->m_faceObjects[i]);
    }
    else if (apObj->GetTextureSet() != 0 &&
             (pTexture = apObj->GetTextureSet()->m_texture) != 0 &&
             pTexture->GetRTTI() == &DAT_146721908 &&
             ((pTexture->m_flags & 0x200000) > 0 || (pTexture->m_flags & 0x400) > 0))
    {
        pTexture->m_property->ReleaseTextures();
    }
}
}   // namespace f4m_1406038c0

// @f4 0x1406039a0
namespace f4m_1406039a0 {
extern "C" void* DAT_1459da300;
extern "C" void* FUN_14055f600(void* self, int32_t id);

struct Object_1406039a0 {
    uint8_t unk000[0x378];
    void* unk378;
    uint8_t unk380[0x28];
    void* unk3a8;
};

extern "C" void* FUN_1406039a0(Object_1406039a0* self, int32_t id)
{
    void* result = self->unk3a8;
    if (id != -1) {
        void* candidate = self->unk378;
        void* base = DAT_1459da300;
        if (candidate != nullptr) {
            base = candidate;
        }
        if (base != nullptr) {
            void* obj = FUN_14055f600(base, id);
            if (obj != nullptr) {
                void* value = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x130);
                if (value != nullptr) {
                    result = value;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1406039a0

// @f4 0x140603a00
namespace f4m_140603a00 {
extern "C" void* DAT_1459da300;
extern "C" void* FUN_14055f600(void* self, uint32_t index);

struct Cls_140603a00 {
    uint8_t unk00[0x378];
    void* p378;
    uint8_t unk380[0x30];
    void* p3b0;
};

extern "C" void* FUN_140603a00(Cls_140603a00* self, uint32_t index)
{
    void* result = self->p3b0;
    if (index != 0xFFFFFFFFU) {
        void* p = self->p378;
        void* base = DAT_1459da300;
        if (p != nullptr) {
            base = p;
        }
        if (base != nullptr) {
            void* obj = FUN_14055f600(base, index);
            if (obj != nullptr) {
                void* v = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x128);
                if (v != nullptr) {
                    result = v;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140603a00

// @f4 0x140603a60
namespace f4m_140603a60 {
struct Entry_140603a60
{
    char pad00[0x140];
    void* value;            // 0x140
};

struct Container_140603a60
{
    char pad00[0x378];
    void* source;           // 0x378
    char pad380[0x38];
    void* fallback;         // 0x3b8

    void* FUN_140603a60(int index);
};

extern void* DAT_1459da300;
Entry_140603a60* FUN_14055f600(void* source, int index);

void* Container_140603a60::FUN_140603a60(int index)
{
    void* result = fallback;
    if (index != -1)
    {
        void* src = source ? source : DAT_1459da300;
        if (src)
        {
            Entry_140603a60* entry = FUN_14055f600(src, index);
            if (entry && entry->value)
                result = entry->value;
        }
    }
    return result;
}
}   // namespace f4m_140603a60

// @f4 0x140603ad0
namespace f4m_140603ad0 {
extern "C" void* DAT_1459da300;
extern "C" void* FUN_14055f600(void* self, int index);

struct Cls_140603ad0 {
    uint8_t unk00[0x378];
    void* unk378;
    uint8_t unk380[0x40];
    void* unk3c0;
};

extern "C" void* FUN_140603ad0(Cls_140603ad0* self, int index)
{
    void* rbx = self->unk3c0;
    if (index != -1) {
        void* rax = self->unk378;
        void* rcx = DAT_1459da300;
        if (rax != nullptr) {
            rcx = rax;
        }
        if (rcx != nullptr) {
            void* result = FUN_14055f600(rcx, index);
            if (result != nullptr) {
                void* rax2 = *reinterpret_cast<void**>(static_cast<uint8_t*>(result) + 0x148);
                if (rax2 != nullptr) {
                    rbx = rax2;
                }
            }
        }
    }
    return rbx;
}
}   // namespace f4m_140603ad0

// @f4 0x140603b40
namespace f4m_140603b40 {
// src: RTTI (class key)
class BGSExplosion;

// One body part's data.  src: RTTI
class BGSBodyPart {
public:
    uint8_t pad000[0xC0];
    BGSExplosion* onCrippleExplosion;
};

// src: RTTI
class TESRace {
public:
    BGSExplosion* GetOnCrippleExplosion(BGSBodyPart* part);

    uint8_t pad000[0x208];
    BGSExplosion* onCrippleExplosion;
};

// The body part's on cripple explosion when it has one, else the race's.  src: modding community (Buffout 4 PDB)
BGSExplosion* TESRace::GetOnCrippleExplosion(BGSBodyPart* part)
{
    BGSExplosion* result = onCrippleExplosion;
    if (part && part->onCrippleExplosion) {
        result = part->onCrippleExplosion;
    }
    return result;
}
}   // namespace f4m_140603b40

// @f4 0x140603b70
namespace f4m_140603b70 {
// src: RTTI (class key)
class BGSDebris;

// One body part's data.  src: RTTI
class BGSBodyPart {
public:
    uint8_t pad000[0xB8];
    BGSDebris* onCrippleGenericDebris;
};

// src: RTTI
class TESRace {
public:
    BGSDebris* GetOnCrippleGenericDebris(BGSBodyPart* part);

    uint8_t pad000[0x210];
    BGSDebris* onCrippleGenericDebris;
};

// The body part's on cripple generic debris when it has one, else the race's.  src: modding community (Buffout 4 PDB)
BGSDebris* TESRace::GetOnCrippleGenericDebris(BGSBodyPart* part)
{
    BGSDebris* result = onCrippleGenericDebris;
    if (part && part->onCrippleGenericDebris) {
        result = part->onCrippleGenericDebris;
    }
    return result;
}
}   // namespace f4m_140603b70

// @f4 0x140603ba0
namespace f4m_140603ba0 {
// One body part's data.  src: RTTI
class BGSBodyPart {
public:
    uint8_t pad000[0x11B];
    uint8_t onCrippleGenericDebrisCount;
};

// src: RTTI
class TESRace {
public:
    uint8_t GetOnCrippleGenericDebrisCount(BGSBodyPart* part);

    uint8_t pad000[0x224];
    uint8_t onCrippleGenericDebrisCount;
};

// The body part's on cripple generic debris count when it is set, else the race's.  src: modding community (Buffout 4 PDB)
uint8_t TESRace::GetOnCrippleGenericDebrisCount(BGSBodyPart* part)
{
    uint8_t result = onCrippleGenericDebrisCount;
    if (part) {
        uint8_t partCount = part->onCrippleGenericDebrisCount;
        if (partCount) {
            result = partCount;
        }
    }
    return result;
}
}   // namespace f4m_140603ba0

// @f4 0x140603c00
namespace f4m_140603c00 {
// src: RTTI (class key)
class BGSImpactDataSet;

// One body part's data.  src: RTTI
class BGSBodyPart {
public:
    uint8_t pad000[0xF8];
    BGSImpactDataSet* onCrippleImpactDataSet;
};

// src: RTTI
class TESRace {
public:
    BGSImpactDataSet* GetOnCrippleImpactDataSet(BGSBodyPart* part);

    uint8_t pad000[0x218];
    BGSImpactDataSet* onCrippleImpactDataSet;
};

// The body part's on cripple impact data set when it has one, else the race's.  src: modding community (Buffout 4 PDB)
BGSImpactDataSet* TESRace::GetOnCrippleImpactDataSet(BGSBodyPart* part)
{
    BGSImpactDataSet* result = onCrippleImpactDataSet;
    if (part && part->onCrippleImpactDataSet) {
        result = part->onCrippleImpactDataSet;
    }
    return result;
}
}   // namespace f4m_140603c00

// @f4 0x140603c30
namespace f4m_140603c30 {
// One body part's data.  src: RTTI
class BGSBodyPart {
public:
    uint8_t pad000[0x11E];
    uint8_t onCrippleDecalCount;
};

// src: RTTI
class TESRace {
public:
    uint8_t GetOnCrippleDecalCount(BGSBodyPart* part);

    uint8_t pad000[0x225];
    uint8_t onCrippleDecalCount;
};

// The body part's on cripple decal count when it is set, else the race's.  src: modding community (Buffout 4 PDB)
uint8_t TESRace::GetOnCrippleDecalCount(BGSBodyPart* part)
{
    uint8_t result = onCrippleDecalCount;
    if (part) {
        uint8_t partCount = part->onCrippleDecalCount;
        if (partCount) {
            result = partCount;
        }
    }
    return result;
}
}   // namespace f4m_140603c30

// @f4 0x140603c60
namespace f4m_140603c60 {
// src: RTTI (class key)
class BGSExplosion;

// One body part's data.  src: RTTI
class BGSBodyPart {
public:
    uint8_t pad000[0xA8];
    BGSExplosion* dismemberExplosion;
};

// src: RTTI
class TESRace {
public:
    BGSExplosion* GetDismemberExplosion(BGSBodyPart* part);

    uint8_t pad000[0x228];
    BGSExplosion* dismemberExplosion;
};

// The body part's dismember explosion when it has one, else the race's.  src: modding community (Buffout 4 PDB)
BGSExplosion* TESRace::GetDismemberExplosion(BGSBodyPart* part)
{
    BGSExplosion* result = dismemberExplosion;
    if (part && part->dismemberExplosion) {
        result = part->dismemberExplosion;
    }
    return result;
}
}   // namespace f4m_140603c60

// @f4 0x140603c90
namespace f4m_140603c90 {
// src: RTTI (class key)
class BGSDebris;

// One body part's data.  src: RTTI
class BGSBodyPart {
public:
    uint8_t pad000[0xA0];
    BGSDebris* dismemberGenericDebris;
};

// src: RTTI
class TESRace {
public:
    BGSDebris* GetDismemberGenericDebris(BGSBodyPart* part);

    uint8_t pad000[0x230];
    BGSDebris* dismemberGenericDebris;
};

// The body part's dismember generic debris when it has one, else the race's.  src: modding community (Buffout 4 PDB)
BGSDebris* TESRace::GetDismemberGenericDebris(BGSBodyPart* part)
{
    BGSDebris* result = dismemberGenericDebris;
    if (part && part->dismemberGenericDebris) {
        result = part->dismemberGenericDebris;
    }
    return result;
}
}   // namespace f4m_140603c90

// @f4 0x140603cc0
namespace f4m_140603cc0 {
// One body part's data.  src: RTTI
class BGSBodyPart {
public:
    uint8_t pad000[0x11A];
    uint8_t dismemberGenericDebrisCount;
};

// src: RTTI
class TESRace {
public:
    uint8_t GetDismemberGenericDebrisCount(BGSBodyPart* part);

    uint8_t pad000[0x244];
    uint8_t dismemberGenericDebrisCount;
};

// The body part's dismember generic debris count when it is set, else the race's.  src: modding community (Buffout 4 PDB)
uint8_t TESRace::GetDismemberGenericDebrisCount(BGSBodyPart* part)
{
    uint8_t result = dismemberGenericDebrisCount;
    if (part) {
        uint8_t partCount = part->dismemberGenericDebrisCount;
        if (partCount) {
            result = partCount;
        }
    }
    return result;
}
}   // namespace f4m_140603cc0

// @f4 0x140603d20
namespace f4m_140603d20 {
// src: RTTI (class key)
class BGSImpactDataSet;

// One body part's data.  src: RTTI
class BGSBodyPart {
public:
    uint8_t pad000[0xE8];
    BGSImpactDataSet* dismemberImpactDataSet;
};

// src: RTTI
class TESRace {
public:
    BGSImpactDataSet* GetDismemberImpactDataSet(BGSBodyPart* part);

    uint8_t pad000[0x238];
    BGSImpactDataSet* dismemberImpactDataSet;
};

// The body part's dismember impact data set when it has one, else the race's.  src: modding community (Buffout 4 PDB)
BGSImpactDataSet* TESRace::GetDismemberImpactDataSet(BGSBodyPart* part)
{
    BGSImpactDataSet* result = dismemberImpactDataSet;
    if (part && part->dismemberImpactDataSet) {
        result = part->dismemberImpactDataSet;
    }
    return result;
}
}   // namespace f4m_140603d20

// @f4 0x140603d50
namespace f4m_140603d50 {
// One body part's data.  src: RTTI
class BGSBodyPart {
public:
    uint8_t pad000[0x11D];
    uint8_t dismemberDecalCount;
};

// src: RTTI
class TESRace {
public:
    uint8_t GetDismemberDecalCount(BGSBodyPart* part);

    uint8_t pad000[0x245];
    uint8_t dismemberDecalCount;
};

// The body part's dismember decal count when it is set, else the race's.  src: modding community (Buffout 4 PDB)
uint8_t TESRace::GetDismemberDecalCount(BGSBodyPart* part)
{
    uint8_t result = dismemberDecalCount;
    if (part) {
        uint8_t partCount = part->dismemberDecalCount;
        if (partCount) {
            result = partCount;
        }
    }
    return result;
}
}   // namespace f4m_140603d50

// @f4 0x140603d80
namespace f4m_140603d80 {
// src: RTTI (class key)
class BGSExplosion;

// One body part's data.  src: RTTI
class BGSBodyPart {
public:
    uint8_t pad000[0x90];
    BGSExplosion* explosion;
};

// src: RTTI
class TESRace {
public:
    BGSExplosion* GetExplosion(BGSBodyPart* part);

    uint8_t pad000[0x248];
    BGSExplosion* explosion;
};

// The body part's explosion when it has one, else the race's.  src: modding community (Buffout 4 PDB)
BGSExplosion* TESRace::GetExplosion(BGSBodyPart* part)
{
    BGSExplosion* result = explosion;
    if (part && part->explosion) {
        result = part->explosion;
    }
    return result;
}
}   // namespace f4m_140603d80

// @f4 0x140603db0
namespace f4m_140603db0 {
// src: RTTI (class key)
class BGSDebris;

// One body part's data.  src: RTTI
class BGSBodyPart {
public:
    uint8_t pad000[0x88];
    BGSDebris* explosionGenericDebris;
};

// src: RTTI
class TESRace {
public:
    BGSDebris* GetExplosionGenericDebris(BGSBodyPart* part);

    uint8_t pad000[0x250];
    BGSDebris* explosionGenericDebris;
};

// The body part's explosion generic debris when it has one, else the race's.  src: modding community (Buffout 4 PDB)
BGSDebris* TESRace::GetExplosionGenericDebris(BGSBodyPart* part)
{
    BGSDebris* result = explosionGenericDebris;
    if (part && part->explosionGenericDebris) {
        result = part->explosionGenericDebris;
    }
    return result;
}
}   // namespace f4m_140603db0

// @f4 0x140603de0
namespace f4m_140603de0 {
// One body part's data.  src: RTTI
class BGSBodyPart {
public:
    uint8_t pad000[0x11C];
    uint8_t explosionGenericDebrisCount;
};

// src: RTTI
class TESRace {
public:
    uint8_t GetExplosionGenericDebrisCount(BGSBodyPart* part);

    uint8_t pad000[0x264];
    uint8_t explosionGenericDebrisCount;
};

// The body part's explosion generic debris count when it is set, else the race's.  src: modding community (Buffout 4 PDB)
uint8_t TESRace::GetExplosionGenericDebrisCount(BGSBodyPart* part)
{
    uint8_t result = explosionGenericDebrisCount;
    if (part) {
        uint8_t partCount = part->explosionGenericDebrisCount;
        if (partCount) {
            result = partCount;
        }
    }
    return result;
}
}   // namespace f4m_140603de0

// @f4 0x140603e40
namespace f4m_140603e40 {
// src: RTTI (class key)
class BGSImpactDataSet;

// One body part's data.  src: RTTI
class BGSBodyPart {
public:
    uint8_t pad000[0xF0];
    BGSImpactDataSet* explosionImpactDataSet;
};

// src: RTTI
class TESRace {
public:
    BGSImpactDataSet* GetExplosionImpactDataSet(BGSBodyPart* part);

    uint8_t pad000[0x258];
    BGSImpactDataSet* explosionImpactDataSet;
};

// The body part's explosion impact data set when it has one, else the race's.  src: modding community (Buffout 4 PDB)
BGSImpactDataSet* TESRace::GetExplosionImpactDataSet(BGSBodyPart* part)
{
    BGSImpactDataSet* result = explosionImpactDataSet;
    if (part && part->explosionImpactDataSet) {
        result = part->explosionImpactDataSet;
    }
    return result;
}
}   // namespace f4m_140603e40

// @f4 0x140603e70
namespace f4m_140603e70 {
// One body part's data.  src: RTTI
class BGSBodyPart {
public:
    uint8_t pad000[0x11F];
    uint8_t explosionDecalCount;
};

// src: RTTI
class TESRace {
public:
    uint8_t GetExplosionDecalCount(BGSBodyPart* part);

    uint8_t pad000[0x265];
    uint8_t explosionDecalCount;
};

// The body part's explosion decal count when it is set, else the race's.  src: modding community (Buffout 4 PDB)
uint8_t TESRace::GetExplosionDecalCount(BGSBodyPart* part)
{
    uint8_t result = explosionDecalCount;
    if (part) {
        uint8_t partCount = part->explosionDecalCount;
        if (partCount) {
            result = partCount;
        }
    }
    return result;
}
}   // namespace f4m_140603e70

// @f4 0x140603ea0
namespace f4m_140603ea0 {
// An object with a pointer-sized member at offset 0x268.
struct Object140603ea0 {
    uint8_t unk000[0x268];
    void* unk268;

    void* FUN_140603ea0();
};

// Returns the member at 0x268.
void* Object140603ea0::FUN_140603ea0()
{
    return unk268;
}
}   // namespace f4m_140603ea0

// @f4 0x140603eb0
namespace f4m_140603eb0 {
class BGSEquipSlot;

struct EquipSlotData
{
    bool operator==(const BGSEquipSlot* slot) const { return equipSlot == slot; }

    BGSEquipSlot* equipSlot;  // 00
    void* node;               // 08
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class K>
    uint32_t Add(K item);

    template <class K>
    uint32_t GetItemIndex(const K& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < this->size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(this->data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
    uint32_t GetSize() const { return this->size; }
};

class TESRace
{
public:
    void AddEquipSlot(BGSEquipSlot* slot);

    char pad000[0x5D8];
    BSTArray<EquipSlotData, BSTArrayHeapAllocator> equipSlots;  // 5D8
};

// src: PC_PDB_2019 0x140603eb0
void TESRace::AddEquipSlot(BGSEquipSlot* slot)
{
    if (equipSlots.GetItemIndex(slot) == (uint32_t)-1 && equipSlots.GetSize() + 1 < 16) {
        equipSlots.Add(slot);
    }
}
}   // namespace f4m_140603eb0

// @f4 0x140603f90
namespace f4m_140603f90 {
struct FlagsHolder_140603f90 {
    uint8_t unk00[0x5f0];
    int flags;
};

bool FUN_140603f90(const FlagsHolder_140603f90* holder, int bit)
{
    return (holder->flags & (1 << bit)) != 0;
}
}   // namespace f4m_140603f90

// @f4 0x140603fb0
namespace f4m_140603fb0 {
// The object holding the flag word tested here.  src: reasoned name
struct FlagHolder {
    char pad00[0x5f0];
    uint32_t flags;     // +0x5f0
};

// Tells whether any of the low selection bits is set.  src: reasoned name
bool FUN_140603fb0(FlagHolder* self)
{
    return (self->flags & 0x1fe) > 0;
}
}   // namespace f4m_140603fb0

// @f4 0x140603fd0
namespace f4m_140603fd0 {
// src: RTTI
class TESRace {
public:
    bool QCanUseMeleeWeapons();

    uint8_t pad00[0x5F0];
    uint8_t flags;
};

// Whether flag 0x7E is set.  src: modding community (Buffout 4 PDB)
bool TESRace::QCanUseMeleeWeapons()
{
    return (flags & 0x7E) > 0;
}
}   // namespace f4m_140603fd0

// @f4 0x140603ff0
namespace f4m_140603ff0 {
extern "C" void FUN_140603ff0(void* rcx, uint32_t edx, uint8_t r8b)
{
    struct TargetStruct {
        uint8_t unk00[0x5f0];
        uint32_t value;
    };

    TargetStruct* target = (TargetStruct*)rcx;
    uint32_t mask = 1 << edx;

    if (r8b != 0)
    {
        target->value |= mask;
    }
    else
    {
        target->value &= ~mask;
    }
}
}   // namespace f4m_140603ff0
