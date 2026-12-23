// src/f4staging/f4blk_1405b0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <float.h>

// @f4 0x1405b2990
namespace f4m_1405b2990 {
struct Object_1405b2990
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void* unk20();
};

struct Form_1405b2990
{
    uint8_t unk00[0x1a];
    uint8_t type;                 
    uint8_t unk1b[0x418 - 0x1b];
    void* unk418;                 
};

void FUN_140324280(void* a, void* b, void* c);
void FUN_1405c6450(void* target, void** handle);

void FUN_1405b2990(void* a, Object_1405b2990* obj, Form_1405b2990* form)
{
    FUN_140324280(a, obj, form);

    if (obj == 0)
        return;

    void* result = obj->unk20();
    if (result == 0)
        return;

    void* value = 0;
    if (form != 0)
    {
        Form_1405b2990* selected = (form->type == 0x41) ? form : 0;
        if (selected != 0)
            value = selected->unk418;
    }

    void* local = value;
    if (local == 0)
        return;

    void* handle = &local;
    FUN_1405c6450(result, &handle);
}
}   // namespace f4m_1405b2990

// @f4 0x1405b2a10
namespace f4m_1405b2a10 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* FUN_1405b2a10(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_1405b2a10

// @f4 0x1405b2a20
namespace f4m_1405b2a20 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0efd0(void* self, uint64_t size, uint32_t align, bool flag);
extern "C" void* FUN_140140f00(void* self);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_140331240_Struct {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

extern "C" void FUN_1405b2a20(FUN_140331240_Struct* self)
{
    void** vtbl = reinterpret_cast<void**>(self->vtable);
    typedef void (*VFunc)(void*);
    VFunc func = reinterpret_cast<VFunc>(vtbl[2]);
    func(self);

    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false);
    if (mem != nullptr) {
        self->unk28 = FUN_140140f00(mem);
    } else {
        self->unk28 = nullptr;
    }
}
}   // namespace f4m_1405b2a20

// @f4 0x1405b2a90
namespace f4m_1405b2a90 {
class NPCInstanceExtra {
public:
  virtual ~NPCInstanceExtra();
};
// src: RTTI for TESNPC::InstanceData, reasoned owned extra-data cleanup.
void ClearNPCInstanceExtra(void *instance) {
  NPCInstanceExtra **extra = reinterpret_cast<NPCInstanceExtra **>(
      static_cast<uint8_t *>(instance) + 0x28);
  if (*extra)
    delete *extra;
  *extra = 0;
}
}   // namespace f4m_1405b2a90

// @f4 0x1405b2ac0
namespace f4m_1405b2ac0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* FUN_1405b2ac0(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_1405b2ac0

// @f4 0x1405b2ad0
namespace f4m_1405b2ad0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0efd0(void* self, uint64_t size, uint32_t align, bool flag);
extern "C" void FUN_141b10fd0(void* self);
extern "C" void FUN_141b10d00(void* self);
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Cls_1405b2ad0 {
    uint8_t unk00[0x18];
    void* field18;
};

extern "C" void FUN_1405b2ad0(Cls_1405b2ad0* self)
{
    void** vtable = *reinterpret_cast<void***>(self);
    reinterpret_cast<void(*)(Cls_1405b2ad0*)>(vtable[8])(self);
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false);
    if (mem != nullptr) {
        FUN_141b10fd0(mem);
        FUN_141b10d00(static_cast<uint8_t*>(mem) + 0x10);
        self->field18 = mem;
    } else {
        self->field18 = nullptr;
    }
}
}   // namespace f4m_1405b2ad0

// @f4 0x1405b2b60
namespace f4m_1405b2b60 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// Stand-ins for destructors that have no shared declaration yet.
class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

class Array_1405b2b60 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~Array_1405b2b60() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class Holder_1405b2b60
{
public:
    void FUN_1405b2b60();

    char pad[0x18];
    Array_1405b2b60* items;     // 0x18
};

void Holder_1405b2b60::FUN_1405b2b60()
{
    Array_1405b2b60* array = items;
    if (array)
    {
        array->~Array_1405b2b60();
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, array, false);
    }
    items = 0;
}
}   // namespace f4m_1405b2b60

// @f4 0x1405b2c00
namespace f4m_1405b2c00 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* FUN_1405b2c00(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_1405b2c00

// @f4 0x1405b2c10
namespace f4m_1405b2c10 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0efd0(void* self, uint64_t size, uint32_t align, bool a);
extern "C" void FUN_141b10fd0(void* self);
extern "C" void FUN_141b10d00(void* self);

extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Cls_1405b2c10 {
    uint8_t unk00[0x20];
    void* unk20;
};

extern "C" void FUN_1405b2c10(Cls_1405b2c10* self)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    reinterpret_cast<void(*)(void*)>(vtbl[0xb])(self);
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false);
    if (mem != nullptr) {
        FUN_141b10fd0(mem);
        FUN_141b10d00(reinterpret_cast<uint8_t*>(mem) + 0x10);
        self->unk20 = mem;
        return;
    }
    self->unk20 = nullptr;
}
}   // namespace f4m_1405b2c10

// @f4 0x1405b2ca0
namespace f4m_1405b2ca0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b10fc0(void*);
void FUN_141b11250(void*);

class BSTPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
};

struct Holder {
    uint8_t pad0[0x20];
    BSTPointerArray* array;
};

void FUN_1405b2ca0(Holder* holder)
{
    BSTPointerArray* arr = holder->array;
    if (arr != nullptr)
    {
        if (arr->data != nullptr)
        {
            arr->Deallocate();
            arr->size = 0;
        }
        FUN_141b10fc0((uint8_t*)arr + 0x10);
        FUN_141b11250(arr);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, arr, 0);
        holder->array = nullptr;
    }
    else
    {
        holder->array = nullptr;
    }
}
}   // namespace f4m_1405b2ca0

// @f4 0x1405b2d40
namespace f4m_1405b2d40 {
// src: reasoned name - one instance's data block whose scale field this accessor returns.
class InstanceDataBlock
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    float unk30;
};

float FUN_1405b2d40(InstanceDataBlock* instance)
{
    return instance->unk30;
}
}   // namespace f4m_1405b2d40

// @f4 0x1405b2d50
namespace f4m_1405b2d50 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() throw() : uiRefCount(0) {}
    uint32_t uiRefCount;
};

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    TBO_InstanceData() throw() {}
    virtual ~TBO_InstanceData();
};

class TESNPC
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual TBO_InstanceData* CreateInstanceData(const TBO_InstanceData* apCopyFrom) const;

    char pad8[0x74 - 8];
    uint16_t wField74;

    class InstanceData : public TBO_InstanceData
    {
    public:
        InstanceData(const TESNPC* npc) throw() : p0(0), p1(0), p2(0), p3(0), fMax(FLT_MAX), wValue(npc->wField74) {}
        virtual ~InstanceData();
        const InstanceData& operator=(const InstanceData& other);

        static void* operator new(size_t size) throw()
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
        }

        void* p0;
        void* p1;
        void* p2;
        void* p3;
        float fMax;
        uint16_t wValue;
    };
};

// src: PC_PDB_2019 0x1405b2d50
TBO_InstanceData* TESNPC::CreateInstanceData(const TBO_InstanceData* apCopyFrom) const
{
    InstanceData* data = new InstanceData(this);
    if (apCopyFrom)
        *data = *(const InstanceData*)apCopyFrom;
    return data;
}
}   // namespace f4m_1405b2d50

// @f4 0x1405b2e00
namespace f4m_1405b2e00 {
// addr: 0x1405b2e00
// src: reasoned name -- TESNPC::HasKeyword, PC_PDB_2019 0x1405b2e00

extern "C" bool FUN_140141320(const void* self, const void* kw, const void* data);
extern "C" int FUN_1405a2560(void* npc);
extern "C" void* DAT_1459dad28;

struct TemplateData_1405b2e00 { char pad[0x1d8]; unsigned int flags; };
struct KeywordForm_1405b2e00 { char pad[0x58]; TemplateData_1405b2e00* tmpl; };

bool FUN_1405b2e00(KeywordForm_1405b2e00* self, const void* kw, const void* data)
{
    bool result = FUN_140141320(self, kw, data);
    if (!result) {
        char* b = (char*)self;
        bool usesTemplate = (bool)((*(unsigned int*)(b - 0x150) >> 3) & 1);
        if (!(usesTemplate && self->tmpl && (bool)((self->tmpl->flags >> 9) & 1))) {
            if (DAT_1459dad28 && DAT_1459dad28 == kw) {
                bool female = (bool)((*(unsigned int*)(b - 0xf0) >> 19) & 1);
                result = (FUN_1405a2560(b - 0x160) == 1) == !female;
            }
        }
    }
    return result;
}
}   // namespace f4m_1405b2e00

// @f4 0x1405b2e90
namespace f4m_1405b2e90 {
// Looks up an entry in the member container at +0x60 and returns it, or null.
// src: reasoned name
extern "C" void* FUN_140055050(void* container);

// Dispatches the argument to the object's handler.  src: reasoned name
extern "C" void FUN_1406029b0(void* object, void* argument);

// The host: an entry table at +0x60 and the handler object at +0x1b8.
// src: reasoned name
struct Host {
    uint8_t m_pad00[0x60];    // 0x000
    uint8_t m_table[0x158];   // 0x060
    void* m_object;           // 0x1b8
};

// Runs the handler stored on the host unless the table already has an entry.
// src: reasoned name
void Host_Dispatch(Host* self, void* argument)
{
    if (FUN_140055050(self->m_table) != 0)
        return;

    void* object = self->m_object;
    if (!object)
        return;

    FUN_1406029b0(object, argument);
}
}   // namespace f4m_1405b2e90

// @f4 0x1405b2ee0
namespace f4m_1405b2ee0 {
enum SEX {
    SEX_MALE = 0,
    SEX_FEMALE = 1
};

struct FaceData;
extern const char DAT_142c4bb83[];
const char* FUN_1405fe450(FaceData* data, SEX sex, bool full);

class TESNPC {
public:
    SEX GetSex();
    const char* FUN_1405b2ee0(bool full);

    uint8_t unk000[0x1b8];
    FaceData* faceData;
};

// The name from the NPC's face data for its sex, or an empty string.
const char* TESNPC::FUN_1405b2ee0(bool full) {
    FaceData* data = faceData;
    if (data) {
        return FUN_1405fe450(data, GetSex(), full);
    }
    return DAT_142c4bb83;
}
}   // namespace f4m_1405b2ee0

// @f4 0x1405b2f30
namespace f4m_1405b2f30 {
enum SEX { SEX_MALE, SEX_FEMALE };

class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(BSFixedString&& other) throw();

    const char* pData;
};

class TESModel
{
public:
    virtual ~TESModel();
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6();
    virtual const char* GetModel();         // slot 7

    char pad08[0x28];
};

class TESRace
{
public:
    char pad00[0x2e8];
    TESModel behaviorGraph[2];      // 0x2e8, stride 0x30
};

class TESNPC
{
public:
    SEX GetSex();
    void GetBehaviorGraphName(BSFixedString& aOutFileName) const;

    char pad00[0x1b8];
    TESRace* pRace;                 // 0x1b8
};

// src: PC_PDB_2019 0x1405b2f30
void TESNPC::GetBehaviorGraphName(BSFixedString& aOutFileName) const
{
    TESRace* race = pRace;
    if (race)
    {
        SEX sex = ((TESNPC*)this)->GetSex();
        aOutFileName = BSFixedString(race->behaviorGraph[sex].GetModel());
    }
}
}   // namespace f4m_1405b2f30

// @f4 0x1405b2fa0
namespace f4m_1405b2fa0 {
extern "C" uint32_t FUN_1405a2560(void* self);
extern "C" bool FUN_1405b3000(void* self, uint32_t a, void* b, uint32_t c);

struct Cls_1405b2fa0 {
    uint8_t unk00[0x1b8];
    void* ptr1b8;
};

extern "C" bool FUN_1405b2fa0(Cls_1405b2fa0* self, void* arg)
{
    void* p = self->ptr1b8;
    if (p != nullptr) {
        uint32_t v = FUN_1405a2560(self);
        if (FUN_1405b3000(p, v, arg, 0)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1405b2fa0
