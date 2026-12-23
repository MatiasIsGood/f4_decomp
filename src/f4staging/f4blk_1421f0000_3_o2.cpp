// src/f4staging/f4blk_1421f0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1421f3070
namespace f4m_1421f3070 {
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
    static void Free(void* p) { if (p) get().Free(p); }
};

namespace Scaleform {

template <class T, int SID> struct AllocatorGH {};
template <class T, class H> class HashsetCachedNodeEntry {};

class String
{
public:
    struct NoCaseHashFunctor {};
    struct DataDesc
    {
        uint64_t Size;
        volatile long RefCount;     // 0x08
    };

    ~String() throw()
    {
        DataDesc* d = (DataDesc*)(pData & ~(uintptr_t)3);
        if (_InterlockedDecrement(&d->RefCount) == 0)
            GlobalHeap::get().Free(d);
    }

    uintptr_t pData;
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF {};
    struct NodeAltHashF {};
    C First;
    U Second;
};

typedef HashNode<String, bool, String::NoCaseHashFunctor> StringNode_1421f3070;

struct SetEntry
{
    int64_t nextInChain;            // 0x00
    int64_t hashValue;              // 0x08
    StringNode_1421f3070 value;     // 0x10
};

struct SetTable
{
    uint64_t entryCount;            // 0x00
    uint64_t sizeMask;              // 0x08
    SetEntry entries[1];            // 0x10
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    ~HashSetBase();

    SetTable* pTable;
};

// src: PC_PDB_2019 0x1421f3070
template <>
HashSetBase<StringNode_1421f3070, StringNode_1421f3070::NodeHashF, StringNode_1421f3070::NodeAltHashF,
            AllocatorGH<bool, 2>, HashsetCachedNodeEntry<StringNode_1421f3070, StringNode_1421f3070::NodeHashF> >::~HashSetBase()
{
    if (pTable)
    {
        uint64_t mask = pTable->sizeMask;
        for (uint64_t i = 0; i <= mask; ++i)
        {
            SetEntry& entry = pTable->entries[i];
            if (entry.nextInChain != -2)
            {
                entry.value.~HashNode();
                entry.nextInChain = -2;
            }
        }
        GlobalHeap::Free(pTable);
        pTable = 0;
    }
}

}
}   // namespace f4m_1421f3070

// @f4 0x1421f3110
namespace f4m_1421f3110 {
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
        __forceinline void Clear()
        {
            if (pTable)
        {
            UPInt i, n = pTable->SizeMask;
            for (i = 0; i <= n; i++)
            {
                Entry* e = &E(i);
                if (!e->IsEmpty())
                    e->Free();
            }
            Allocator::Free(pTable);
            pTable = 0;
        }
        }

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

    typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> NodeT;
    typedef HashSetBase<NodeT, NodeT::NodeHashF, NodeT::NodeAltHashF, AllocatorLH<unsigned int, 2>, HashsetCachedNodeEntry<NodeT, NodeT::NodeHashF> > HashT;

    // src: PC_PDB_2019 0x1421f3110
    template <>
    HashT::~HashSetBase()
    {
        Clear();
    }
}
}   // namespace f4m_1421f3110

// @f4 0x1421f31b0
namespace f4m_1421f31b0 {
struct MemoryManager_1421f7e50;

class Manager_1421f31b0 {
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

class HandleManager_142068630;

extern MemoryManager_1421f7e50* DAT_146577eb0;

struct RefCounted_1421f31b0 {
    void* vtable;                       
    long refCount;                      
};

struct Slot_1421f31b0 {
    int64_t key;                        
    uint64_t unk08;                     
    RefCounted_1421f31b0* ref;          
    uint32_t flag;                      
    uint32_t unk1c;                     
    void* callback;                     
};

struct Table_1421f31b0 {
    uint64_t unk00;                     
    uint64_t lastIndex;                 
    Slot_1421f31b0 slots[1];            
};

void FUN_142128e20(void* object);

void FUN_1421f31b0(Table_1421f31b0** self)
{
    Table_1421f31b0* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot_1421f31b0& slot = (*self)->slots[index];
            if (slot.key == -2)
                continue;

            if (slot.flag == 0 && slot.callback)
                FUN_142128e20(slot.callback);

            RefCounted_1421f31b0* ref = (RefCounted_1421f31b0*)((uintptr_t)slot.ref & ~(uintptr_t)3);
            if (_InterlockedDecrement(&ref->refCount) == 0)
                ((Manager_1421f31b0*)(*reinterpret_cast<HandleManager_142068630**>(&DAT_146577eb0)))->unk60(ref);

            slot.key = -2;
        }
        ((Manager_1421f31b0*)(*reinterpret_cast<HandleManager_142068630**>(&DAT_146577eb0)))->unk60(*self);
        *self = 0;
    }
}
}   // namespace f4m_1421f31b0

// @f4 0x1421f3260
namespace f4m_1421f3260 {
struct MemoryManager_1421f7e50;

class HandleManager_1421f3260;

class MemoryManager_1421f3260 {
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

extern MemoryManager_1421f7e50* DAT_146577eb0;

struct RefObject_1421f3260 {
    uint64_t unk00;      
    long refCount;       
};

struct Slot_1421f3260 {
    int64_t key;                       
    uint64_t unk08;                    
    RefObject_1421f3260* obj;          
};

struct Table_1421f3260 {
    uint64_t unk00;                    
    uint64_t lastIndex;                
    Slot_1421f3260 slots[1];           
};

void FUN_1421f3260(Table_1421f3260** self)
{
    Table_1421f3260* table = *self;
    if (table)
    {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index)
        {
            Slot_1421f3260& slot = (*self)->slots[index];
            if (slot.key != -2)
            {
                RefObject_1421f3260* obj = (RefObject_1421f3260*)((uintptr_t)slot.obj & ~(uintptr_t)3);
                if (_InterlockedDecrement(&obj->refCount) == 0)
                    ((MemoryManager_1421f3260*)(*reinterpret_cast<HandleManager_1421f3260**>(&DAT_146577eb0)))->unk60(obj);
                slot.key = -2;
            }
        }
        if (*self)
            ((MemoryManager_1421f3260*)(*reinterpret_cast<HandleManager_1421f3260**>(&DAT_146577eb0)))->unk60(*self);
        *self = 0;
    }
}
}   // namespace f4m_1421f3260

// @f4 0x1421f3300
namespace f4m_1421f3300 {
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

namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, class H> class HashsetCachedEntry {};

template <class T> class FixedSizeHash {};

struct SetEntry
{
    int64_t nextInChain;            // 0x00
    unsigned int value;
    unsigned int pad;
    int64_t pad2;
};

struct SetTable
{
    uint64_t entryCount;            // 0x00
    uint64_t sizeMask;              // 0x08
    SetEntry entries[1];            // 0x10
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    ~HashSetBase()
    {
        if (pTable)
        {
            uint64_t mask = pTable->sizeMask;
            for (uint64_t i = 0; i <= mask; ++i)
            {
                SetEntry& entry = pTable->entries[i];
                if (entry.nextInChain != -2)
                    entry.nextInChain = -2;
            }
            GlobalHeap::get().Free(pTable);
            pTable = 0;
        }
    }

    SetTable* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};

template <class C, class HashF, class AltHashF, int SID, class Entry>
class HashSetLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, Entry>
{
public:
    ~HashSetLH();
};

// src: PC_PDB_2019 0x1421f3300
template <>
HashSetLH<unsigned int, FixedSizeHash<unsigned int>, FixedSizeHash<unsigned int>, 2,
          HashsetCachedEntry<unsigned int, FixedSizeHash<unsigned int> > >::~HashSetLH()
{
}

}
}   // namespace f4m_1421f3300

// @f4 0x1421f34e0
namespace f4m_1421f34e0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern "C" long _InterlockedDecrement(long* value);

namespace Scaleform {
namespace GFx {

class Resource
{
public:
    void Release();
};

}
}

struct RefCountNode
{
    uint8_t unknown000[8];
    long refCount;
};

struct HashNode
{
    uint64_t unknown000;
    uint32_t unknown008;
    uint8_t unknown00c[4];
    Scaleform::GFx::Resource* resource;
};

class Allocator
{
public:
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
    virtual void unknown060(void* memory);
};

extern Allocator* DAT_146577eb0;

void FUN_1421f34e0(HashNode* object)
{
    if (object->unknown008 == 0)
    {
        Scaleform::GFx::Resource* resource = object->resource;
        if (resource != NULL)
            resource->Release();
    }
    RefCountNode* node = (RefCountNode*)(object->unknown000 & 0xfffffffffffffffcull);
    if (_InterlockedDecrement(&node->refCount) == 0)
        DAT_146577eb0->unknown060(node);
}
}   // namespace f4m_1421f34e0

// @f4 0x1421f3530
namespace f4m_1421f3530 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x10];
    unsigned char m30; // +0x30
    uint8_t pad31[0x4f];
    void* m80; // +0x80
    unsigned __int64 m88; // +0x88
    uint8_t pad90[0x8];
    unsigned char m98; // +0x98
    uint8_t pad99[0x27];
    void* mc0; // +0xc0
    unsigned __int64 mc8; // +0xc8
    uint8_t padd0[0x8];
    unsigned char md8; // +0xd8
    uint8_t padd9[0xf];
    Object2* me8; // +0xe8
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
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
    virtual void vf10();
    virtual void vf11();
    virtual void* vf12(void*);
};

struct Object5
{
    void* m0; // +0x0
};

extern Object4* DAT_146577eb0;
extern unsigned char DAT_142eca368[];
void* FUN_14203f5b0(void*);
void* FUN_142040300(void*);
void FUN_14210ead0(void*);
void* FUN_14210ec90(void*);
void* FUN_14211e360(void*);
void* FUN_142128e20(void*);
void* FUN_1421ece40(void*);
void* FUN_1421ecea0(void*);
void* FUN_1421f2eb0(void*);

void FUN_1421f3530(Object* apArg1)
{
    apArg1->m0 = DAT_142eca368;
    if (apArg1->me8 != 0)
    {
        FUN_14203f5b0(&apArg1->me8->m10);
    }
    FUN_1421ecea0(&apArg1->m30);
    if (apArg1->me8 != 0)
    {
        FUN_142040300(&apArg1->me8->m10);
    }
    if (apArg1->me8 != 0)
    {
        FUN_14210ec90(apArg1->me8);
    }
    FUN_1421f2eb0(&apArg1->md8);
    unsigned __int64 value7 = apArg1->mc8;
    void* value8 = (uint8_t*)apArg1->mc0 + (apArg1->mc8 - 1) * 8;
    Object3* cur = (Object3*)value8;
    unsigned __int64 cur2 = value7;
    while ((cur2) != 0)
    {
        if (cur->m0 != 0)
        {
            FUN_142128e20(cur->m0);
        }
        cur = (Object3*)((uint8_t*)cur - 0x8);
        cur2 = cur2 - 1;
    }
    DAT_146577eb0->vf12(apArg1->mc0);
    FUN_14211e360(&apArg1->m98);
    void* value14 = (uint8_t*)apArg1->m80 + (apArg1->m88 - 1) * 8;
    unsigned __int64 value15 = apArg1->m88;
    Object5* cur3 = (Object5*)value14;
    unsigned __int64 cur4 = value15;
    while ((cur4) != 0)
    {
        if (cur3->m0 != 0)
        {
            FUN_142128e20(cur3->m0);
        }
        cur3 = (Object5*)((uint8_t*)cur3 - 0x8);
        cur4 = cur4 - 1;
    }
    DAT_146577eb0->vf12(apArg1->m80);
    FUN_1421ece40(&apArg1->m30);
    if (apArg1->m18 != 0)
    {
        FUN_142128e20(apArg1->m18);
    }
    FUN_14210ead0(apArg1);
}
}   // namespace f4m_1421f3530

// @f4 0x1421f3690
namespace f4m_1421f3690 {
// src: PC_PDB_2019 0x1421f3690
class MemMgr_1421f3690
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Free(void* p);
};

extern MemMgr_1421f3690* DAT_146577eb0;

struct Holder_1421f3690
{
	char m_pad[0x10];
	void* m_pList;
};

// src: PC_PDB_2019 0x1421f3690
void FreeList_1421f3690(Holder_1421f3690* pC)
{
	while (pC->m_pList != 0)
	{
		void* pNext = *(void**)pC->m_pList;
		MemMgr_1421f3690& mgr = *DAT_146577eb0;
		mgr.Free(pC->m_pList);
		pC->m_pList = pNext;
	}
}
}   // namespace f4m_1421f3690

// @f4 0x1421f3860
namespace f4m_1421f3860 {
struct MemoryManager_1421f7e50;
struct Object_1421f3d80;

struct Block_1421f3860
{
    uint64_t unk00;
    long refCount;
};

struct Owner_1421f3860
{
    uint8_t unk00[0x10];
    uint64_t taggedBlock;
    void* unk18;
    uint8_t unk20[0x8];
    void* unk28;
};

struct Allocator_1421f3860
{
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

extern MemoryManager_1421f7e50* DAT_146577eb0;

void FUN_14210ec90(void* ptr);
void FUN_14210ead0(Object_1421f3d80*);

void FUN_1421f3860(Owner_1421f3860* owner)
{
    if (owner->unk28 != 0)
        FUN_14210ec90(owner->unk28);
    if (owner->unk18 != 0)
        FUN_14210ec90(owner->unk18);

    Block_1421f3860* block = (Block_1421f3860*)(owner->taggedBlock & ~(uint64_t)3);
    if (_InterlockedDecrement(&block->refCount) == 0)
        (*reinterpret_cast<Allocator_1421f3860**>(&DAT_146577eb0))->unk60(block);

    FUN_14210ead0(reinterpret_cast<Object_1421f3d80*>(owner));
}
}   // namespace f4m_1421f3860

// @f4 0x1421f38c0
namespace f4m_1421f38c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
};

void FUN_14210ead0(void*);
void FUN_14210ec90(void*);
void FUN_142128e20(void*);

void FUN_1421f38c0(Object* apArg1)
{
    if (apArg1->m18 != 0)
    {
        FUN_14210ec90(apArg1->m18);
    }
    if (apArg1->m10 != 0)
    {
        FUN_142128e20(apArg1->m10);
    }
    FUN_14210ead0(apArg1);
}
}   // namespace f4m_1421f38c0

// @f4 0x1421f3910
namespace f4m_1421f3910 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    void* m50; // +0x50
};

extern unsigned char DAT_142eba370[];
extern unsigned char DAT_142eca4a0[];
void FUN_14210ec90(void*);

void* FUN_1421f3910(Object* apArg1)
{
    apArg1->m0 = DAT_142eca4a0;
    if (apArg1->m50 != 0)
    {
        FUN_14210ec90(apArg1->m50);
    }
    apArg1->m0 = DAT_142eba370;
    return DAT_142eba370;
}
}   // namespace f4m_1421f3910

// @f4 0x1421f3980
namespace f4m_1421f3980 {
struct Allocator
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
    virtual void unknown060(void* refCounted);
};

struct Owner
{
    uint8_t unknown000[0x18];
    void* target;
};

extern Allocator* DAT_146577eb0;

void FUN_1421344c0(Owner* object);

void FUN_1421f3980(Owner* object)
{
    void* target = object->target;
    uintptr_t alignedBits = (uintptr_t)target & ~(uintptr_t)3;
    if (_InterlockedDecrement((long*)(alignedBits + 8)) == 0)
        DAT_146577eb0->unknown060((void*)alignedBits);
    FUN_1421344c0(object);
}
}   // namespace f4m_1421f3980

// @f4 0x1421f3d20
namespace f4m_1421f3d20 {
struct MemoryManager_1421f7e50;
struct Object_1421f3d80;

struct Node_1421f3d20
{
    Node_1421f3d20* next;              
};

struct Container_1421f3d20
{
    uint8_t unk00[0x20];              
    Node_1421f3d20* head;             
};

class Manager_1421f3d20
{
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
    virtual void process(Node_1421f3d20* node);
};

extern MemoryManager_1421f7e50* DAT_146577eb0;
void FUN_14210ead0(Object_1421f3d80*);

void FUN_1421f3d20(Container_1421f3d20* container)
{
    while (container->head != 0)
    {
        Node_1421f3d20* next = container->head->next;
        (*reinterpret_cast<Manager_1421f3d20**>(&DAT_146577eb0))->process(container->head);
        container->head = next;
    }
    return FUN_14210ead0(reinterpret_cast<Object_1421f3d80*>(container));
}
}   // namespace f4m_1421f3d20

// @f4 0x1421f3d80
namespace f4m_1421f3d80 {
extern void* DAT_142eca278;

struct Object_1421f3d80 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

void FUN_14203f030(void* arg);
void FUN_14203ee80(void* field);
void FUN_14210ead0(Object_1421f3d80* object);

void FUN_1421f3d80(Object_1421f3d80* object)
{
    void* vtable = &DAT_142eca278;
    object->vtable = vtable;
    FUN_14203f030((char*)object + 0x38);
    FUN_14203ee80(&object->unk10);
    FUN_14210ead0(object);
}
}   // namespace f4m_1421f3d80

// @f4 0x1421f3f10
namespace f4m_1421f3f10 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
    Object3* m28; // +0x28
    void* m30; // +0x30
    uint8_t pad38[0x8];
    Object2* m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0xe4];
    int me4; // +0xe4
    uint8_t pade8[0x4];
    unsigned char mec; // +0xec
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*);
};

extern unsigned char DAT_142eafc20[];
extern unsigned char DAT_142eca058[];
extern unsigned char DAT_142eca2b0[];
extern unsigned char DAT_142eca340[];
void FUN_14210ec90(void*);

void* FUN_1421f3f10(Object* apArg1)
{
    apArg1->m0 = DAT_142eca2b0;
    apArg1->m20 = DAT_142eca340;
    if (apArg1->m40->me4 <= 1)
    {
        apArg1->m40->mec = 1;
    }
    if (apArg1->m40 != 0)
    {
        FUN_14210ec90(apArg1->m40);
    }
    if (apArg1->m28 != 0)
    {
        apArg1->m28->vf2(apArg1->m30);
    }
    apArg1->m20 = DAT_142eca058;
    apArg1->m0 = DAT_142eafc20;
    return DAT_142eafc20;
}
}   // namespace f4m_1421f3f10

// @f4 0x1421f3fa0
namespace f4m_1421f3fa0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
};

extern unsigned char DAT_142eae6e8[];
extern unsigned char DAT_142eafc20[];
extern unsigned char DAT_142eca370[];
extern unsigned char DAT_142eca458[];
void FUN_14210ec90(void*);
void FUN_1421fc380(void*);

void* FUN_1421f3fa0(Object* apArg1)
{
    apArg1->m0 = DAT_142eca370;
    apArg1->m18 = DAT_142eca458;
    FUN_1421fc380(apArg1->m38);
    if (apArg1->m38 != 0)
    {
        FUN_14210ec90(apArg1->m38);
    }
    if (apArg1->m30 != 0)
    {
        FUN_14210ec90(apArg1->m30);
    }
    if (apArg1->m28 != 0)
    {
        FUN_14210ec90(apArg1->m28);
    }
    if (apArg1->m20 != 0)
    {
        FUN_14210ec90(apArg1->m20);
    }
    apArg1->m18 = DAT_142eae6e8;
    apArg1->m0 = DAT_142eafc20;
    return DAT_142eafc20;
}
}   // namespace f4m_1421f3fa0
