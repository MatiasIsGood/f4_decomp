// src/f4staging/f4blk_142450000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x142454020
namespace f4m_142454020 {
// src: reasoned
struct Source_142454020
{
    uint32_t id;      // 0x00
    uint32_t unk04;
    uint8_t  name[8]; // 0x08
    uint64_t data;    // 0x10
};

// src: reasoned (the two parts the entry is built from)
struct Parts_142454020
{
    Source_142454020* source; // 0x00
    uint64_t*         extra;  // 0x08
};

void FUN_142124880(void* dest, const void* source); // copies the name

// src: reasoned
struct Entry_142454020
{
    Entry_142454020(const Parts_142454020& parts);

    uint32_t id;      // 0x00
    uint32_t unk04;
    uint8_t  name[8]; // 0x08
    uint64_t data;    // 0x10
    uint64_t extra;   // 0x18
};

// Builds the entry from its source record and the extra value.
Entry_142454020::Entry_142454020(const Parts_142454020& parts)
{
    Source_142454020* source = parts.source;
    id = source->id;
    FUN_142124880(name, source->name);
    data = source->data;
    extra = *parts.extra;
}
}   // namespace f4m_142454020

// @f4 0x142454070
namespace f4m_142454070 {
extern "C" void FUN_142124880(void* self, void* src);

struct Src_142454070 {
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Dst_142454070 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

extern "C" Dst_142454070* FUN_142454070(Dst_142454070* self, Src_142454070* src, uint64_t value)
{
    self->unk00 = value;
    self->unk08 = src->unk00;
    FUN_142124880(reinterpret_cast<uint8_t*>(self) + 0x10, reinterpret_cast<uint8_t*>(src) + 8);
    self->unk18 = src->unk10;
    self->unk20 = src->unk18;
    return self;
}
}   // namespace f4m_142454070

// @f4 0x1424540c0
namespace f4m_1424540c0 {
extern "C" void FUN_142124880(void* self, void* src);

struct Cls_1424540c0 {
    void* f00;
    uint32_t f08;
    uint32_t unk0c;
    uint8_t unk10[8];
    void* f18;
    void* f20;
};

extern "C" Cls_1424540c0* FUN_1424540c0(Cls_1424540c0* self, void** a2, void* a3)
{
    self->f00 = a3;
    void* rbx = *a2;
    uint32_t eax = *reinterpret_cast<uint32_t*>(rbx);
    self->f08 = eax;
    FUN_142124880(&self->unk10[0], reinterpret_cast<uint8_t*>(rbx) + 8);
    self->f18 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 0x10);
    void* rax = a2[1];
    self->f20 = *reinterpret_cast<void**>(rax);
    return self;
}
}   // namespace f4m_1424540c0

// @f4 0x142454120
namespace f4m_142454120 {
extern "C" void FUN_142124880(void* self, void* src);

struct Src_142454120 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct Dst_142454120 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

extern "C" Dst_142454120* FUN_142454120(Dst_142454120* self, Src_142454120* src)
{
    self->unk00 = src->unk00;
    self->unk08 = src->unk08;
    FUN_142124880(&self->unk10, &src->unk10);
    self->unk18 = src->unk18;
    self->unk20 = src->unk20;
    return self;
}
}   // namespace f4m_142454120

// @f4 0x1424541a0
namespace f4m_1424541a0 {
struct Object
{
	char pad00[0x50];
	unsigned __int64 u50;
	unsigned int u58;
	char pad5c[0x4];
	unsigned __int64 u60;
	unsigned __int64 u68;
	unsigned int u70;
};
void FUN_14226e920(Object* apThis);

Object* FUN_1424541a0(Object* apThis)
{
	FUN_14226e920(apThis);
	apThis->u50 = 0;
	apThis->u60 = 0;
	apThis->u68 = 0;
	apThis->u70 = 0;
	apThis->u58 = 1;
	return apThis;
}
}   // namespace f4m_1424541a0

// @f4 0x1424541d0
namespace f4m_1424541d0 {
void FUN_142124880(uint32_t*, uint32_t*);

void* FUN_1424541d0(void* apArg1, void* apArg2)
{
    uint32_t value = *(uint32_t*)(apArg2);
    *(uint32_t*)(apArg1) = value;
    FUN_142124880((uint32_t*)((uint8_t*)apArg1 + 8), (uint32_t*)((uint8_t*)apArg2 + 8));
    *(void**)((uint8_t*)apArg1 + 0x10) = *(void**)((uint8_t*)apArg2 + 0x10);
    return apArg1;
}
}   // namespace f4m_1424541d0

// @f4 0x142454360
namespace f4m_142454360 {
extern "C" {
    void FUN_14226e9b0(void* param);
    void FUN_14226ea00(void* param);
}

void FUN_142454360(void* self) {
    FUN_14226e9b0((uint8_t*)self + 0x50);
    FUN_14226ea00(self);
}
}   // namespace f4m_142454360

// @f4 0x142454380
namespace f4m_142454380 {
extern "C" void* DAT_142f044a0;
extern "C" void* DAT_142f04480;
extern "C" void* DAT_146577eb0;
extern "C" void FUN_142454a10(void* self);
extern "C" void FUN_1423ac1f0(void* self);

struct RefCount_142454380 {
    uint32_t unk00;
    uint32_t unk04;
    volatile long refCount;
};

struct Cls_142454380 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

extern "C" void FUN_142454380(Cls_142454380* self)
{
    self->vtable = &DAT_142f044a0;
    FUN_142454a10(self);
    RefCount_142454380* ref = reinterpret_cast<RefCount_142454380*>(
        reinterpret_cast<uintptr_t>(self->unk18) & 0xFFFFFFFFFFFFFFFCULL);
    if (_InterlockedDecrement(&ref->refCount) == 0) {
        void** vtbl = *reinterpret_cast<void***>(DAT_146577eb0);
        reinterpret_cast<void(*)(void*)>(vtbl[0xC])(DAT_146577eb0);
    }
    FUN_1423ac1f0(reinterpret_cast<uint8_t*>(self) + 8);
    self->vtable = &DAT_142f04480;
}
}   // namespace f4m_142454380

// @f4 0x1424543d0
namespace f4m_1424543d0 {
struct Part_1424543d0
{
    uint64_t data;
};

void FUN_142123730(Part_1424543d0* dst, const Part_1424543d0* src);

struct Record_1424543d0
{
    uint32_t id;            // 0x00
    Part_1424543d0 part;    // 0x08
    uint64_t a;             // 0x10
    uint64_t b;             // 0x18
};

Record_1424543d0* FUN_1424543d0(Record_1424543d0* self, const Record_1424543d0* other)
{
    self->id = other->id;
    FUN_142123730(&self->part, &other->part);
    self->a = other->a;
    self->b = other->b;
    return self;
}
}   // namespace f4m_1424543d0

// @f4 0x142454410
namespace f4m_142454410 {
extern "C" void FUN_142123730(void* destination, void* source);

// The copied subobject.  src: reasoned name
struct CopyObject
{
    uint8_t m_auData[8];
};

// The source structure.  src: reasoned name
struct SourceObject
{
    uint32_t m_uField00;   // 0x00
    uint32_t m_uPad04;     // 0x04
    CopyObject m_kField08; // 0x08
    void* m_pField10;      // 0x10
};

// The pair of sources.  src: reasoned name
struct SourcePair
{
    SourceObject* m_pSource;  // 0x00
    void** m_pSecond;         // 0x08
};

// The destination structure.  src: reasoned name
struct DestObject
{
    uint32_t m_uField00;   // 0x00
    uint32_t m_uPad04;     // 0x04
    CopyObject m_kField08; // 0x08
    void* m_pField10;      // 0x10
    void* m_pField18;      // 0x18
};

// src: reasoned name — copies the fields out of the source pair.
void FUN_142454410(DestObject* self, SourcePair* pair)
{
    SourceObject* source = pair->m_pSource;
    self->m_uField00 = source->m_uField00;
    FUN_142123730(&self->m_kField08, &source->m_kField08);
    self->m_pField10 = source->m_pField10;
    self->m_pField18 = *pair->m_pSecond;
}
}   // namespace f4m_142454410

// @f4 0x142454460
namespace f4m_142454460 {
void FUN_142123730(uint32_t*, uint32_t*);

void* FUN_142454460(void* apArg1, void* apArg2)
{
    uint32_t value = *(uint32_t*)(apArg2);
    *(uint32_t*)(apArg1) = value;
    FUN_142123730((uint32_t*)((uint8_t*)apArg1 + 8), (uint32_t*)((uint8_t*)apArg2 + 8));
    *(void**)((uint8_t*)apArg1 + 0x10) = *(void**)((uint8_t*)apArg2 + 0x10);
    return apArg1;
}
}   // namespace f4m_142454460

// @f4 0x142454570
namespace f4m_142454570 {
void FUN_140003110(void *object);

extern void *DAT_143029e80;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *FUN_142454570(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_143029e80;
    if (flags & 1)
        FUN_140003110(object);
    return object;
}
}   // namespace f4m_142454570

// @f4 0x1424545a0
namespace f4m_1424545a0 {
extern void* DAT_143029e80[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_1424545a0(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_143029e80;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_1424545a0

// @f4 0x1424545d0
namespace f4m_1424545d0 {
extern "C" void FUN_14226e9b0(void* self);
extern "C" void FUN_14226ea00(void* self);
extern "C" void* DAT_146577eb0;

struct Cls_1424545d0 {
    uint8_t unk00[0x50];
    uint8_t unk50[0x10];
};

extern "C" Cls_1424545d0* FUN_1424545d0(Cls_1424545d0* self, uint32_t flags)
{
    FUN_14226e9b0(reinterpret_cast<uint8_t*>(self) + 0x50);
    FUN_14226ea00(self);
    if (flags & 1) {
        void* mgr = DAT_146577eb0;
        void** vtable = *reinterpret_cast<void***>(mgr);
        typedef void (*FreeFunc)(void*, void*);
        FreeFunc func = reinterpret_cast<FreeFunc>(vtable[0x60 / 8]);
        func(mgr, self);
    }
    return self;
}
}   // namespace f4m_1424545d0

// @f4 0x142454620
namespace f4m_142454620 {
uint64_t FUN_142453b60(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t FUN_142454620(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    localState1.value2 = arg3;
    localState1.value1 = arg2;
    const uint64_t callResult1 = FUN_142453b60(arg1, arg1, reinterpret_cast<uintptr_t>(&localState1), value1);
    return callResult1;
}
}   // namespace f4m_142454620

// @f4 0x142454650
namespace f4m_142454650 {
struct CallbackTable;
struct CallbackRegistry
{
    void* allocator;
    CallbackTable* table;
};

struct CallbackKey
{
    uint32_t flags;
    const char* name;
    size_t hash;
};

struct CallbackEntry;

struct CallbackInsertion
{
    const CallbackKey* key;
    CallbackEntry** entry;
};

void FUN_142453b60(CallbackTable** table, const void* allocationContext,
    const CallbackInsertion* insertion, size_t hash);

void FUN_142454650(CallbackRegistry* registry, const CallbackKey* key, CallbackEntry* entry)
{
    CallbackInsertion insertion = { key, &entry };
    FUN_142453b60(&registry->table, &registry->table, &insertion, key->hash);
}
}   // namespace f4m_142454650

// @f4 0x142454690
namespace f4m_142454690 {
struct Request_142454690
{
    uint8_t unk00[0x10];
    void*   key; // 0x10
};

// What the inner call receives: the request and the extra value's address.
struct Arguments_142454690
{
    Request_142454690* request;
    void**             extra;
};

struct Table_142454690
{
    void*   unk00;
    uint8_t entries[8]; // 0x08
};

void FUN_142453b60(void* entries, void* where, Arguments_142454690* arguments, void* key);

struct Object_142454690
{
    void FUN_142454690(Request_142454690* request, void* extra);

    Table_142454690* table; // 0x00
};

void Object_142454690::FUN_142454690(Request_142454690* request, void* extra)
{
    Arguments_142454690 arguments = { request, &extra };
    void* entries = table->entries;
    FUN_142453b60(entries, entries, &arguments, request->key);
}
}   // namespace f4m_142454690

// @f4 0x1424546d0
namespace f4m_1424546d0 {
struct Allocator_1424546d0
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void unk0C();
    virtual void unk0D();
    virtual void* Allocate(void* a, void* b, const int& tag); // slot 14
};

extern Allocator_1424546d0* DAT_146577eb0;

// Allocates through the global allocator with tag 0x145.
void* FUN_1424546d0(void* a, void* b, void* c, void* d)
{
    int tag = 0x145;
    return DAT_146577eb0->Allocate(a, b, tag);
}
}   // namespace f4m_1424546d0

// @f4 0x142454740
namespace f4m_142454740 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void FUN_1424571f0(Container* object, void* context, uint64_t size);

void FUN_142454740(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        FUN_1424571f0(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    FUN_1424571f0(object, context, capacity * 2 + 2);
}
}   // namespace f4m_142454740

// @f4 0x142454790
namespace f4m_142454790 {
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

void FUN_142454790(Object* object)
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
}   // namespace f4m_142454790

// @f4 0x142454810
namespace f4m_142454810 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
    class String
    {
    public:
        struct DataDesc
        {
            void Release()
            {
                const long old = _InterlockedExchangeAdd(reinterpret_cast<long*>(&RefCount), -1);
                if (old - 1 == 0)
                    DAT_146577eb0->Free(this);
            }

            UPInt Size;
            int RefCount;
            char Data[1];
        };

        struct NoCaseHashFunctor
        {
        };

        ~String() { GetData()->Release(); }
        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)3); }

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    class StringLH : public String
    {
    };

    template <class C, class HashF>
    struct StringLH_HashNode
    {
        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };

        StringLH First;
        C Second;
    };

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
        void Free()
        {
            Value.~C();
            NextInChain = -2;
        }

        SPInt NextInChain;
        UPInt HashValue;
        C Value;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        ~HashSetBase();
        void Clear();

        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        Entry& E(UPInt index)
        {
            return *(((Entry*)(pTable + 1)) + index);
        }

        TableType* pTable;
    };

    namespace Render
    {
        namespace Text
        {
            struct Style;
        }
    }

    namespace GFx
    {
        namespace Text
        {
            struct StyleKey
            {
                int Type;
                StringLH Value;
                UPInt HashValue;
            };

            template <class C>
            class StyleHashFunc
            {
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

        C First;
        U Second;
    };

    template <class C, class HashF>
    class HashsetNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        void Free()
        {
            Value.~C();
            NextInChain = -2;
        }

        SPInt NextInChain;
        C Value;
    };

    typedef HashNode<GFx::Text::StyleKey, Render::Text::Style*, GFx::Text::StyleHashFunc<GFx::Text::StyleKey> > NodeT;
    typedef HashSetBase<NodeT, NodeT::NodeHashF, NodeT::NodeAltHashF, AllocatorLH<GFx::Text::StyleKey, 325>, HashsetNodeEntry<NodeT, NodeT::NodeHashF> > HashT;

    // src: PC_PDB_2019 0x142454810
    template <>
    void HashT::Clear()
    {
        if (pTable)
        {
            UPInt i, n = pTable->SizeMask;
            for (i = 0; i <= n; i++)
            {
                HashsetNodeEntry<NodeT, NodeT::NodeHashF>* e = &E(i);
                if (!e->IsEmpty())
                    e->Free();
            }
            AllocatorLH<GFx::Text::StyleKey, 325>::Free(pTable);
            pTable = 0;
        }
    }
}
}   // namespace f4m_142454810

// @f4 0x1424548b0
namespace f4m_1424548b0 {
struct ReleaseManager_1424552f0;

struct String_1424548b0
{
    const char* data;                  
};

struct StyleKey_1424548b0
{
    int type;                          
    int unk04;                         
    String_1424548b0 name;             
    int64_t hash;                      
};

struct Style_1424548b0
{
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
    uint64_t paragraphFormat;          
};

struct Object_1424548b0
{
    StyleKey_1424548b0 key;            
    Style_1424548b0* value;            
    void* next;                        
};

struct HashTable_1424548b0
{
    void* unk00;                       
    uint64_t mask;                     
    uint64_t unk10;                    
    Object_1424548b0 nodes[1];       
};

struct Object2_1424548b0
{
    HashTable_1424548b0* table;        
};

struct StyleManager_1424548b0
{
    void* unk00;                       
    Object2_1424548b0 styles;          
    StyleKey_1424548b0 tempKey;        
    uint64_t unk28;                    
};

struct Allocator_1424548b0
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60(void* object) = 0;
};

extern ReleaseManager_1424552f0* DAT_146577eb0;

void FUN_142123730(void* dest, const void* src);
uint64_t FUN_142124600(const void* data, uint64_t length, uint64_t seed);
int64_t FUN_142453d40(Object2_1424548b0* set, const StyleKey_1424548b0* key, uint64_t hash);
void FUN_14226e9b0(void* paragraphFormat);
void FUN_14226ea00(void* textFormat);
void FUN_1424538a0(Object2_1424548b0* set, const StyleKey_1424548b0* key);

// src: PC_PDB_2019 0x1424548b0
void FUN_1424548b0(StyleManager_1424548b0* manager, int type, const String_1424548b0* name)
{
    manager->tempKey.type = type;

    FUN_142123730(&manager->tempKey.name, name);

    uintptr_t stringBlock = (uintptr_t)name->data & ~(uintptr_t)3;
    uint64_t rawLength = *(const uint64_t*)stringBlock;
    const char* stringChars = (const char*)(stringBlock + 0xc);
    uint64_t length = rawLength & 0x7fffffffffffffffULL;
    uint64_t nameHash = FUN_142124600(stringChars, length, 0x1505);

    int64_t combinedHash = (int64_t)manager->tempKey.type + (int64_t)nameHash;
    (&manager->tempKey.hash)[0] = combinedHash;

    HashTable_1424548b0* table = manager->styles.table;
    if (table == nullptr)
        return;

    uint64_t mask = table->mask;
    int64_t index = FUN_142453d40(&manager->styles, &manager->tempKey, mask & (uint64_t)combinedHash);
    if (index < 0)
        return;

    Object_1424548b0* node = &table->nodes[index];
    if (node == nullptr)
        return;

    Style_1424548b0** slot = &node->value;
    if (slot == nullptr)
        return;

    Style_1424548b0* style = *slot;
    if (style != nullptr) {
        FUN_14226e9b0(&style->paragraphFormat);
        FUN_14226ea00(style);
        (*reinterpret_cast<Allocator_1424548b0**>(&DAT_146577eb0))->unk60(style);
    }

    FUN_1424538a0(&manager->styles, &manager->tempKey);
}
}   // namespace f4m_1424548b0

// @f4 0x142454b00
namespace f4m_142454b00 {
extern "C" void* DAT_146577eb0;

struct Cls_142454b00 {
    void* ptr;
    uint64_t count;
    uint64_t capacity;
};

extern "C" void FUN_142454b00(Cls_142454b00* self, Cls_142454b00* arg)
{
    if (arg->count > 0 && (arg->capacity & ~1ULL) > 0) {
        void* p = arg->ptr;
        if (p != nullptr) {
            void* obj = DAT_146577eb0;
            void** vtbl = *reinterpret_cast<void***>(obj);
            reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(obj, p);
            arg->ptr = nullptr;
        }
        arg->capacity = 0;
        arg->count = 0;
    } else {
        arg->count = 0;
    }
}
}   // namespace f4m_142454b00

// @f4 0x142454c50
namespace f4m_142454c50 {
struct EntryKey {
    uint32_t type;
    const void* object;
    uint64_t hash;
};

struct EntryValue {
    void* object;
};

struct MapEntry {
    uint32_t type;
    const void* key;
    uint64_t hash;
    EntryValue value;
    intptr_t nextIndex;
};

struct MapStorage {
    uint64_t capacity;
    uint64_t bucketMask;
    intptr_t firstFree;
    MapEntry entries[1];
};

struct EntryMap {
    MapStorage* storage;

    intptr_t FUN_142453d40(const EntryKey& key, uint64_t bucket) const;
    EntryValue* FUN_142454c50(const EntryKey& key) const;
};

EntryValue* EntryMap::FUN_142454c50(const EntryKey& key) const {
    MapStorage* table = storage;
    if (table) {
        const intptr_t index = FUN_142453d40(key, table->bucketMask & key.hash);
        if (index >= 0) {
            MapEntry* entry = table->entries + index;
            if (entry)
                return &entry->value;
        }
    }
    return 0;
}
}   // namespace f4m_142454c50

// @f4 0x142454ca0
namespace f4m_142454ca0 {
// A 40-byte entry with its value at 0x18.
struct Entry_142454ca0
{
    uint8_t unk00[0x18];
    uint8_t value[0x10]; // 0x18
};

// The table: a hash mask, then the entries at 0x18.
struct Table_142454ca0
{
    uint64_t        unk00;
    uint64_t        mask;       // 0x08
    uint64_t        unk10;
    Entry_142454ca0 entries[1]; // 0x18
};

struct Key_142454ca0
{
    uint8_t  unk00[0x10];
    uint64_t hash; // 0x10
};

struct Map_142454ca0;
int64_t FUN_142453d40(Map_142454ca0* map, const Key_142454ca0* key, uint64_t bucket);

struct Map_142454ca0
{
    void* FUN_142454ca0(const Key_142454ca0* key); // find value

    Table_142454ca0* table; // 0x00
};

void* Map_142454ca0::FUN_142454ca0(const Key_142454ca0* key)
{
    Table_142454ca0* t = table;
    if (t)
    {
        int64_t index = FUN_142453d40(this, key, t->mask & key->hash);
        if (index >= 0)
        {
            Entry_142454ca0* entry = &t->entries[index];
            if (entry)
            {
                return entry->value;
            }
        }
    }
    return NULL;
}
}   // namespace f4m_142454ca0

// @f4 0x142454d60
#pragma push_macro("DAT_142eb4d00")
#pragma push_macro("DAT_142eb5e00")
namespace f4m_142454d60 {
// src: Scaleform GFx 4.3.28, Src/GFx/Text/Text_StyleSheet.cpp, CSSTokenizer<T>::GetNextToken
// src: PC_PDB_2019 0x142454d60

typedef size_t UPInt;
extern const char DAT_140000000[];
#define DAT_142eb5e00 ((const unsigned short*)(DAT_140000000 + 0x2eb5e00))
#define DAT_142eb4d00 ((const unsigned short*)(DAT_140000000 + 0x2eb4d00))
extern const unsigned short DAT_142eb53a0[];
extern const unsigned short DAT_142eb5a40[];
extern const unsigned short DAT_142eb60a0[];

inline int UnicodeCharIs(const unsigned short* table, wchar_t charCode)
{
    unsigned offset = table[charCode >> 8];
    if (offset == 0) return 0;
    if (offset == 1) return 1;
    return (table[offset + ((charCode >> 4) & 15)] & (1 << (charCode & 15))) != 0;
}

namespace Scaleform { namespace GFx { namespace Text {

template <typename T>
struct CSSToken
{
    enum TokenType
    {
        TT_Name, TT_QString, TT_WhiteSpace, TT_Number, TT_HexNumber, TT_Comma,
        TT_OpenBrace, TT_CloseBrace, TT_SemiColon, TT_Colon, TT_EOF, TT_Unknown,
    };
    TokenType       Type;
    const T*        pBase;
    UPInt           Length;

    CSSToken() : Type(TT_Unknown), pBase(0), Length(0) {}
    CSSToken(TokenType type) : Type(type), pBase(0), Length(0) {}
    bool operator== (TokenType type) { return Type == type; }
};

template <typename T>
class CSSTokenizer
{
public:
    CSSToken<T>     FUN_142454d60();
private:
    const T*        pCurr;
    const T*        pEnd;
    CSSToken<T>     CurrentToken;
    UPInt           LineNo;
    UPInt           ColNo;
    UPInt           LineDev;
    UPInt           ColDev;

    int FUN_142456270(T c) { return UnicodeCharIs(DAT_142eb53a0, c); }
    int FUN_1424562c0(T c) { return UnicodeCharIs(DAT_142eb5a40, c); }
    int FUN_142456390(T c) { return UnicodeCharIs(DAT_142eb60a0, c); }
    int IsSpace(T c) { return UnicodeCharIs(DAT_142eb5e00, c); }
    int IsAlNum(T c) { return UnicodeCharIs(DAT_142eb4d00, c); }
    int IsAlpha(T c) { return FUN_142456270(c); }
    int IsDigit(T c) { return FUN_1424562c0(c); }
    int IsXDigit(T c) { return FUN_142456390(c); }
};

template <typename T>
CSSToken<T>    CSSTokenizer<T>::FUN_142454d60()
{
    const T*     pstr        = NULL;

    if (CurrentToken == CSSToken<T>::TT_EOF)
        return CSSToken<T>::TT_EOF;
    pCurr += CurrentToken.Length;
    CurrentToken.pBase = pCurr;
    CurrentToken.Length = 1;
    LineNo += LineDev;
    ColNo += ColDev;
    LineDev = 0;
    ColDev = 0;
    pstr = pCurr;

    if (pstr == pEnd)
        CurrentToken = CSSToken<T>::TT_EOF;
    else
    {
    T ch = *pstr;
    if ( IsSpace(ch) )
    {
        while (1)
        {
            if (*pstr == '\n') { LineDev++; ColDev=0; }
            pstr++; ColDev++;
            if ( pstr == pEnd || !IsSpace(*pstr) )
            {
                CurrentToken.Type = CSSToken<T>::TT_WhiteSpace;
                break;
            }
            CurrentToken.Length++;
        }
    }
    else if (ch == '/')
    {
        CurrentToken.Type = CSSToken<T>::TT_WhiteSpace;
        pstr++; ColDev++;
        if (*pstr != '*')
        {
            pCurr = pEnd;
            CurrentToken.Type = CSSToken<T>::TT_EOF;
        }
        else
        {
            CurrentToken.Length++;
            CurrentToken.Type = CSSToken<T>::TT_WhiteSpace;
            bool closingComment = false;
            while (1)
            {
                if (*pstr == '\n') { LineDev++; ColDev=0; }
                pstr++; ColDev++;
                if ( pstr == pEnd )
                    break;
                else if (*pstr == '*')
                    closingComment = true;
                else if (closingComment && *pstr == '/')
                {
                    pstr++; ColDev++;
                    CurrentToken.Length++;
                    break;
                }
                else
                    closingComment = false;
                CurrentToken.Length++;
            }
        }
    }
    else if (IsAlpha(ch) || (ch == '_') || (ch == '.') || (ch == '$'))
    {
        while (1)
        {
            pstr++; ColDev++;
            if ( pstr == pEnd || !(IsAlNum(*pstr) || *pstr == '-' || *pstr == '_') )
            {
                CurrentToken.Type = CSSToken<T>::TT_Name;
                break;
            }
            CurrentToken.Length++;
        }
    }
    else if (ch == '"')
    {
        while (1)
        {
            pstr++; ColDev++;
            if ( pstr == pEnd || *pstr == '"' )
            {
                CurrentToken.Type = CSSToken<T>::TT_QString;
                ColDev++;
                CurrentToken.Length++;
                break;
            }
            CurrentToken.Length++;
        }
    }
    else if (IsDigit(ch) || (ch == '-'))
    {
        while (1)
        {
            pstr++; ColDev++;
            if ( pstr == pEnd || !(IsDigit(*pstr) || *pstr == '.') )
            {
                CurrentToken.Type = CSSToken<T>::TT_Number;
                break;
            }
            CurrentToken.Length++;
        }
        if (*pstr == '.')
        {
            CurrentToken.Length++;
            pstr++; ColDev++;
            while (1)
            {
                pstr++; ColDev++;
                if ( pstr == pEnd || !IsDigit(*pstr) )
                    break;
                CurrentToken.Length++;
            }
        }
    }
    else if (ch == '#')
    {
        while (1)
        {
            pstr++; ColDev++;
            if ( pstr == pEnd || !IsXDigit(*pstr) )
            {
                CurrentToken.Type = CSSToken<T>::TT_HexNumber;
                break;
            }
            CurrentToken.Length++;
        }
    }
    else
    {
        switch (ch)
        {
        case ',': CurrentToken.Type = CSSToken<T>::TT_Comma; break;
        case ';': CurrentToken.Type = CSSToken<T>::TT_SemiColon; break;
        case ':': CurrentToken.Type = CSSToken<T>::TT_Colon; break;
        case '{': CurrentToken.Type = CSSToken<T>::TT_OpenBrace; break;
        case '}': CurrentToken.Type = CSSToken<T>::TT_CloseBrace; break;
        default:  CurrentToken.Type = CSSToken<T>::TT_Unknown;
        }
        ColDev++;
    }
    }
    return CurrentToken;
}

template CSSToken<wchar_t> CSSTokenizer<wchar_t>::FUN_142454d60();

}}}

// target
}   // namespace f4m_142454d60
#pragma pop_macro("DAT_142eb4d00")
#pragma pop_macro("DAT_142eb5e00")
