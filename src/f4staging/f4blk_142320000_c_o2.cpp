// src/f4staging/f4blk_142320000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdint.h>

// @f4 0x14232c030
namespace f4m_14232c030 {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* DAT_146577eb0;

struct TableEntry
{
    unsigned long long key;
    void* value;
    void* next;
};

struct TableData_14232c030
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData_14232c030* data;
};

void FUN_14232c030(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        DAT_146577eb0->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace f4m_14232c030

// @f4 0x14232c090
namespace f4m_14232c090 {
struct List_14232c090 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t next;
    uint64_t prev;
    uint64_t count;
};

extern "C" void FUN_14232c090(List_14232c090* self)
{
    if (self->count != 0) {
        uint64_t next = self->next;
        uint64_t prev = self->prev;
        *reinterpret_cast<uint64_t*>(next + 8) = prev;
        uint64_t prev2 = self->prev;
        uint64_t next2 = self->next;
        *reinterpret_cast<uint64_t*>(prev2) = next2;
        self->next = 0xFFFFFFFFFFFFFFFFULL;
        self->prev = 0xFFFFFFFFFFFFFFFFULL;
        self->count = 0;
    }
}
}   // namespace f4m_14232c090

// @f4 0x14232c0d0
namespace f4m_14232c0d0 {
struct ListNode_14232c0d0
{
    ListNode_14232c0d0* prev;   
    ListNode_14232c0d0* next;   
};

struct ListHead_14232c0d0
{
    ListNode_14232c0d0* head;   
    ListNode_14232c0d0* tail;   
    uint64_t count;   
};

void FUN_14232c0d0(ListHead_14232c0d0* list)
{
    if (list->count != 0)
    {
        list->head->next = list->tail;
        list->tail->prev = list->head;
        list->head = (ListNode_14232c0d0*)-1;
        list->tail = (ListNode_14232c0d0*)-1;
        list->count = 0;
    }
}
}   // namespace f4m_14232c0d0

// @f4 0x14232c110
namespace f4m_14232c110 {
// Reasoned: clears a pointer slot (the slot may be NULL).
void FUN_14232c110(void** slot)
{
    if (slot)
        *slot = NULL;
}
}   // namespace f4m_14232c110

// @f4 0x14232c120
namespace f4m_14232c120 {
// Non-thread-safe reference-counted object: count at +8.
struct RefCountNTS
{
    void* vtable;
    int refCount;

    void AddRef() { ++refCount; }
};

template <class C>
struct Ptr
{
    C* pObject;

    Ptr(const Ptr& source)
    {
        if (source.pObject)
            source.pObject->AddRef();
        pObject = source.pObject;
    }
};

struct ValuePair
{
    uint32_t first;
    uint32_t second;
};

struct Entry
{
    Ptr<RefCountNTS> object;
    void* unk08;
    void* unk10;
    uint32_t unk18;
    uint32_t unk1C;
    void* unk20;
    uint32_t unk28;
    ValuePair unk2C;
    uint32_t unk34;
};

// Copy-constructs an entry in place.
void FUN_14232c120(void* memory, const Entry& source)
{
    ::new (memory) Entry(source);
}
}   // namespace f4m_14232c120

// @f4 0x14232c170
namespace f4m_14232c170 {
extern uint8_t DAT_143873020;

void FUN_14232c170(uint64_t* p)
{
    if (p != nullptr)
    {
        *p = (uint64_t)&DAT_143873020;
        p[1] = 0;
    }
}
}   // namespace f4m_14232c170

// @f4 0x14232c250
namespace f4m_14232c250 {
extern "C" void FUN_14232c250(void* self, void** src)
{
    if (self == nullptr) {
        return;
    }
    void* value = *src;
    if (value != nullptr) {
        void** vtable = *reinterpret_cast<void***>(value);
        reinterpret_cast<void(*)(void*)>(vtable[1])(value);
    }
    *reinterpret_cast<void**>(self) = *src;
}
}   // namespace f4m_14232c250

// @f4 0x14232c3d0
namespace f4m_14232c3d0 {
// src: PC_PDB_2019 0x14232c3d0

struct AllocInterface {
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual void v07() = 0;
    virtual void v08() = 0;
    virtual void v09() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, void* info = 0) = 0;
};

extern "C" AllocInterface* DAT_146577eb0;

namespace Scaleform {
namespace Render {

class Primitive;
struct VertexFormat;

typedef struct {
    void* pPrev;
    void* pNext;
    void* pMeshItem;
} MeshCacheItemUseNode;

class PrimitiveBatch {
public:
    enum BatchType {
        Batch_None = 0
    };

    void* pPrev;
    void* pNext;
    MeshCacheItemUseNode MeshNode;
    BatchType Type;
    const VertexFormat* pFormat;
    bool LargeMesh;
    Primitive* pPrimitive;
    unsigned int MeshCount;
    unsigned int MeshIndex;

    static PrimitiveBatch* Create(Primitive* p, BatchType type, unsigned int meshIndex, unsigned int meshCount);
};

PrimitiveBatch* PrimitiveBatch::Create(Primitive* p, BatchType type, unsigned int meshIndex, unsigned int meshCount)
{
    PrimitiveBatch* batch = (PrimitiveBatch*)DAT_146577eb0->AllocAutoHeap(p, sizeof(PrimitiveBatch), 0);
    batch->MeshNode.pMeshItem = 0;
    batch->Type = type;
    batch->pFormat = 0;
    batch->LargeMesh = false;
    batch->pPrimitive = p;
    batch->MeshCount = meshCount;
    batch->MeshIndex = meshIndex;
    return batch;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14232c3d0

// @f4 0x14232c440
namespace f4m_14232c440 {
// src: PC_PDB_2019 0x14232c440 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    // src: PDB 1.10.155 (slot 0)
    class RefCountImpl
    {
    public:
        virtual ~RefCountImpl();

        uint8_t unknown008[0x8];
    };

    // src: PDB 1.10.155 (slot 0, member)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        mutable int RefCount;
    };

    // src: PDB 1.10.155 (base, AddRef)
    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        void AddRef() const { ++RefCount; }
    };

    template <class Parent, int Group>
    class RefCountBaseStatImpl : public Parent
    {
    };

    template <class T, int Group>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Group>
    {
    };

    template <class T, int Group>
    class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Group>
    {
    };

    // src: PDB 1.10.155 (member, GetPtr)
    template <class T>
    class Ptr
    {
    public:
        T* GetPtr() const { return pObject; }

        T* pObject;
    };

    template <class T, int Id>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (members)
    template <class T, class Hasher>
    class HashsetCachedEntry
    {
    public:
        HashsetCachedEntry(const T& key, __int64 next) : NextInChain(next), Value(key) {}
        HashsetCachedEntry(const HashsetCachedEntry& other)
            : NextInChain(other.NextInChain), HashValue(other.HashValue), Value(other.Value)
        {
        }

        bool IsEmpty() const { return NextInChain == -2; }
        unsigned __int64 GetCachedHash(unsigned __int64) const { return HashValue; }
        void SetCachedHash(unsigned __int64 hashValue) { HashValue = hashValue; }

        __int64 NextInChain;
        unsigned __int64 HashValue;
        T Value;
    };

    // src: PDB 1.10.155 (member, TableType, E, GetAlt, Add, findIndexAlt, findIndexCore, add)
    template <class T, class Hasher, class AltHasher, class Allocation, class EntryType>
    class HashSetBase
    {
    public:
        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        // finds the entry for a key of another type; copies its value out when asked
        template <class Key>
        bool GetAlt(const Key& key, T* pvalue) const
        {
            __int64 index = findIndexAlt(key);
            if (index >= 0)
            {
                if (pvalue)
                {
                    *pvalue = E(index).Value;
                }
                return true;
            }
            return false;
        }

        template <class Ref>
        void Add(void* pmemAddr, const Ref& key)
        {
            const unsigned __int64 hashValue = Hasher()(key);
            add(pmemAddr, key, hashValue);
        }

        TableType* pTable;

    private:
        // the entries follow the table's header
        EntryType& E(unsigned __int64 index) { return reinterpret_cast<EntryType*>(pTable + 1)[index]; }
        const EntryType& E(unsigned __int64 index) const { return reinterpret_cast<const EntryType*>(pTable + 1)[index]; }

        template <class Key>
        __int64 findIndexAlt(const Key& key) const
        {
            if (pTable == 0)
            {
                return -1;
            }
            unsigned __int64 hashValue = AltHasher()(key) & pTable->SizeMask;
            return findIndexCore(key, hashValue);
        }

        template <class Key>
        __int64 findIndexCore(const Key& key, unsigned __int64 hashValue) const;

        void CheckExpand(void* pmemAddr);

        template <class Ref>
        void add(void* pmemAddr, const Ref& key, unsigned __int64 hashValue)
        {
            CheckExpand(pmemAddr);
            hashValue &= pTable->SizeMask;

            pTable->EntryCount++;

            const __int64 index = hashValue;
            EntryType* home = &E(index);

            if (home->IsEmpty())
            {
                ::new (home) EntryType(key, -1);
            }
            else
            {
                // the next free slot after the natural one
                __int64 freeIndex = index;
                do
                {
                    freeIndex = (freeIndex + 1) & pTable->SizeMask;
                } while (!E(freeIndex).IsEmpty());

                EntryType* freeEntry = &E(freeIndex);

                if (home->GetCachedHash(pTable->SizeMask) == (unsigned __int64)index)
                {
                    // the slot heads this key's own chain: its entry moves to the free slot and the new one goes first
                    ::new (freeEntry) EntryType(*home);
                    home->Value = key;
                    home->NextInChain = freeIndex;
                }
                else
                {
                    // the slot holds an entry of another chain: that entry moves to the free slot, its chain relinked
                    __int64 chainIndex = home->GetCachedHash(pTable->SizeMask);
                    for (;;)
                    {
                        EntryType* link = &E(chainIndex);
                        if (link->NextInChain == index)
                        {
                            ::new (freeEntry) EntryType(*home);
                            link->NextInChain = freeIndex;
                            break;
                        }
                        chainIndex = link->NextInChain;
                    }

                    home->Value = key;
                    home->NextInChain = -1;
                }
            }

            home->SetCachedHash(hashValue);
        }
    };

    // src: PDB 1.10.155 (base, Add)
    template <class T, class Hasher, class AltHasher, class Allocation, class EntryType>
    class HashSet : public HashSetBase<T, Hasher, AltHasher, Allocation, EntryType>
    {
    public:
        template <class Ref>
        void Add(const Ref& key)
        {
            HashSetBase<T, Hasher, AltHasher, Allocation, EntryType>::Add(this, key);
        }
    };

    // src: PDB 1.10.155 (base)
    template <class T, class Hasher, class AltHasher, int Id, class EntryType>
    class HashSetLH : public HashSet<T, Hasher, AltHasher, AllocatorLH<T, Id>, EntryType>
    {
    };

    namespace Render
    {
        class Texture;
        class PrimitiveFillManager;

        // src: PDB 1.10.155 (enum type)
        enum PrimitiveFillType : int
        {
        };

        // src: PDB 1.10.155 (member, ToColor32); the PDB's two-member union as the used member plus a gap member
        class Color
        {
        public:
            unsigned long ToColor32() const { return Raw; }

            union
            {
                unsigned long Raw;
                uint8_t unknown000[0x4];
            };
        };

        // src: PDB 1.10.155 (member)
        struct ImageFillMode
        {
            unsigned char Fill;
        };

        // src: PDB 1.10.155 (member)
        struct VertexFormat
        {
            unsigned int Size;
            uint8_t unknown004[0x14];
        };

        // src: PDB 1.10.155 (members, GetHashValue)
        struct PrimitiveFillData
        {
            // the type, colour, fill modes, both textures and the vertex size mixed into one key
            unsigned __int64 GetHashValue() const
            {
                return Type ^ SolidColor.ToColor32() ^ (FillModes[0].Fill << 2) ^ (FillModes[1].Fill << 4) ^
                       (reinterpret_cast<unsigned __int64>(Textures[0].GetPtr()) >> 2) ^
                       reinterpret_cast<unsigned __int64>(Textures[1].GetPtr()) ^ pFormat->Size;
            }

            PrimitiveFillType Type;
            Color SolidColor;
            ImageFillMode FillModes[2];
            Ptr<Texture> Textures[2];
            const VertexFormat* pFormat;
        };

        // src: PDB 1.10.155 (base, members, GetHashValue, SetManager, PtrHashFunctor with its operator())
        class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, 71>
        {
        public:
            unsigned __int64 GetHashValue() const { return Data.GetHashValue(); }
            void SetManager(PrimitiveFillManager* manager) { pManager = manager; }

            struct PtrHashFunctor
            {
                unsigned __int64 operator()(const PrimitiveFill* fill) const { return fill->GetHashValue(); }
                unsigned __int64 operator()(const PrimitiveFillData& data) const { return data.GetHashValue(); }
            };

            const PrimitiveFillData Data;
            PrimitiveFillManager* pManager;
        };

        // src: PDB 1.10.155 (base, slot 0, slot 28)
        class HAL : public RefCountBase<HAL, 65>
        {
        public:
            virtual ~HAL();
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
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknown0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual PrimitiveFill* CreatePrimitiveFill(const PrimitiveFillData& data);
        };

        // src: PDB 1.10.155 (base, members, CreateFill)
        class PrimitiveFillManager : public RefCountBase<PrimitiveFillManager, 71>
        {
        public:
            PrimitiveFill* CreateFill(const PrimitiveFillData& initdata);

            HAL* pHAL;
            HashSetLH<PrimitiveFill*, PrimitiveFill::PtrHashFunctor, PrimitiveFill::PtrHashFunctor, 2,
                      HashsetCachedEntry<PrimitiveFill*, PrimitiveFill::PtrHashFunctor> >
                FillSet;
            uint8_t unknown020[0x8];
        };

        // an existing fill with the same data is shared; otherwise the HAL makes one and the set keeps it
        PrimitiveFill* PrimitiveFillManager::CreateFill(const PrimitiveFillData& initdata)
        {
            PrimitiveFill* fill = 0;

            if (FillSet.GetAlt(initdata, &fill))
            {
                fill->AddRef();
            }
            else
            {
                fill = pHAL->CreatePrimitiveFill(initdata);
                if (!fill)
                {
                    return 0;
                }
                FillSet.Add(fill);
                fill->SetManager(this);
            }
            return fill;
        }
    }
}
}   // namespace f4m_14232c440

// @f4 0x14232cba0
namespace f4m_14232cba0 {
extern "C" void FUN_14210ec90(void* self);
extern "C" void FUN_14233f900(void* self);
extern "C" void* DAT_143873020;

struct Obj_14232b220 {
    void* unk00;
    void* unk08;
};

extern "C" void FUN_14232cba0(Obj_14232b220* self)
{
    void* p = self->unk08;
    if (p != nullptr) {
        FUN_14210ec90(p);
    }
    void* q = self->unk00;
    if (q != &DAT_143873020) {
        FUN_14233f900(*reinterpret_cast<void**>(q));
    }
}
}   // namespace f4m_14232cba0

// @f4 0x14232cc30
namespace f4m_14232cc30 {
namespace Scaleform {

struct RefCountNTSImpl {
    void Release() const;
};

namespace Render {

struct PrimitiveFill : RefCountNTSImpl {};

struct VertexFormat {};

namespace ComplexMesh {

struct FillRecord {
    PrimitiveFill* pFill;             // 0
    const VertexFormat* pFormats[2];  // 8
    unsigned int IndexOffset;         // 24
    unsigned int IndexCount;          // 28
    unsigned __int64 VertexByteOffset;// 32
    unsigned int VertexCount;         // 40
    unsigned int FillMatrixIndex[2];  // 44
    unsigned int MergeFlags;          // 52
};

} // namespace ComplexMesh
} // namespace Render

template<class T>
struct ConstructorMov {
    static void DestructArray(T* p, size_t count);
};

// src: PC_PDB_2019 0x14232cc30
void ConstructorMov<Render::ComplexMesh::FillRecord>::DestructArray(
    Render::ComplexMesh::FillRecord* p, size_t count)
{
    size_t i = count;
    Render::ComplexMesh::FillRecord* cur = p + count;
    while (i) {
        if (cur[-1].pFill)
            cur[-1].pFill->Release();
        --cur;
        --i;
    }
}

} // namespace Scaleform
}   // namespace f4m_14232cc30

// @f4 0x14232cc80
namespace f4m_14232cc80 {
// An array of 16-byte entries destroyed from the last to the first: each entry releases its object at +8 (when
// set) and then its shared data block at +0 unless it is the global empty block.
struct SharedData_14232cc80
{
	void* m_payload;
};

void FUN_14210ec90(void* a_object);
void FUN_14233f900(void* a_payload);

extern SharedData_14232cc80 DAT_143873020;

struct Entry_14232cc80
{
	SharedData_14232cc80* m_data;
	void* m_object;

	~Entry_14232cc80()
	{
		if (m_object)
			FUN_14210ec90(m_object);
		if (m_data != &DAT_143873020)
			FUN_14233f900(m_data->m_payload);
	}
};

void FUN_14232cc80(Entry_14232cc80* a_entries, unsigned long long a_count)
{
	a_entries += a_count - 1;
	for (unsigned long long i = 0; i < a_count; ++i, --a_entries)
		a_entries->~Entry_14232cc80();
}
}   // namespace f4m_14232cc80

// @f4 0x14232cd00
namespace f4m_14232cd00 {
class Releasable {
public:
    virtual void v00();
    virtual void v01();
    virtual void Release();
};

// Releases count objects, last to first.
void FUN_14232cd00(Releasable** objects, size_t count) {
    Releasable** current = objects + count - 1;
    while (count) {
        if (*current) {
            (*current)->Release();
        }
        --current;
        --count;
    }
}
}   // namespace f4m_14232cd00

// @f4 0x14232cd50
namespace f4m_14232cd50 {
namespace Scaleform {
namespace Render {
namespace MatrixPoolImpl {

struct DataHeader;

struct EntryHandle {
    DataHeader* pData;
};

struct HMatrix {
    EntryHandle* pHandle;
};

} // namespace MatrixPoolImpl
} // namespace Render
} // namespace Scaleform

using Scaleform::Render::MatrixPoolImpl::DataHeader;
using Scaleform::Render::MatrixPoolImpl::EntryHandle;
using Scaleform::Render::MatrixPoolImpl::HMatrix;

extern EntryHandle DAT_143873020;
void FUN_14233f900(DataHeader* p);

// src: PC_PDB_2019 0x14232cd50
void FUN_14232cd50(HMatrix* p, unsigned __int64 count)
{
    HMatrix* it = p + count - 1;
    if (count == 0)
        return;
    unsigned __int64 n = count;
    do {
        EntryHandle* h = it->pHandle;
        if (h != &DAT_143873020)
            FUN_14233f900(h->pData);
        --it;
    } while (--n != 0);
}
}   // namespace f4m_14232cd50

// @f4 0x14232cdc0
namespace f4m_14232cdc0 {
struct Object
{
    uint8_t unknown000[0x40];
    int32_t unknown040;
};

struct Prefix
{
    uint8_t unknown000[0x10];
};

struct Derived : Prefix, Object
{
};

struct Manager
{
    void* unknown000;
    uint8_t unknown008[0x100];
    void* unknown108;
    void* unknown110;
};

struct Handler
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
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138(Derived* object);
    virtual void unknown140(Object* object);
};

void FUN_14232cdc0(Object* object, Object* other, Manager* manager)
{
    if (other == manager->unknown108)
        return;
    manager->unknown108 = other;
    manager->unknown110 = nullptr;
    if (object->unknown040 < 0x14)
        ((Handler*)manager->unknown000)->unknown138(static_cast<Derived*>(object));
    else
        ((Handler*)manager->unknown000)->unknown140(object);
}
}   // namespace f4m_14232cdc0

// @f4 0x14232ce10
namespace f4m_14232ce10 {
struct EventPrefix
{
    uint8_t unknown000[0x10];
};

struct EventBody
{
    uint8_t unknown000[0x40];
    uint64_t unknown040;
};

struct Event : EventPrefix, EventBody
{
};

struct Listener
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
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178(Event* event);
    virtual void unknown180(EventBody* event);
};

struct Manager
{
    Listener* unknown000;
    uint8_t unknown008[0x100];
    void* unknown108;
    uint64_t unknown110;
};

void FUN_14232ce10(EventBody* event, void* value, Manager* manager)
{
    if (value == manager->unknown108)
        return;
    manager->unknown108 = value;
    manager->unknown110 = 0;
    if (event->unknown040 != 0)
        manager->unknown000->unknown178(static_cast<Event*>(event));
    else
        manager->unknown000->unknown180(event);
}
}   // namespace f4m_14232ce10

// @f4 0x14232ce60
namespace f4m_14232ce60 {
// Does nothing (an empty override or callback).
void FUN_14232ce60()
{
}
}   // namespace f4m_14232ce60

// @f4 0x14232ce70
namespace f4m_14232ce70 {
class DispatchInterface14232ce70_14 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual void ReservedSlot32() = 0;
    virtual void ReservedSlot33() = 0;
    virtual void ReservedSlot34() = 0;
    virtual void ReservedSlot35() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

void FUN_14232ce70(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg3 + 0x30);
    if (value1 != 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg3);
    reinterpret_cast<DispatchInterface14232ce70_14*>(value2)->Invoke((arg1 + 0xfffffffffffffff0ULL));
    return;
}
}   // namespace f4m_14232ce70

// @f4 0x14232ce90
namespace f4m_14232ce90 {
// src: reasoned - forwards the current selection to one of two sinks.

struct Self
{
    char m_pad0[0x10];
    char m_inner[0x40];
    bool m_b50;
};

void FUN_1423348a0(void* sink, void* inner);
void FUN_142333af0(void* sink);

void FUN_14232ce90(Self* self, void* unused, void** selection)
{
    if (self->m_b50)
        FUN_1423348a0(*selection, &self->m_inner);
    else
        FUN_142333af0(*selection);
}
}   // namespace f4m_14232ce90

// @f4 0x14232ceb0
namespace f4m_14232ceb0 {
class FUN_14232ceb0_Target
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03A();
    virtual void Unk03B();
    virtual void Unk03C();
    virtual void Unk03D();
    virtual void Unk03E();
    virtual void Unk03F();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();    virtual void Attach(void* value); // 0x240
    virtual void Detach(void* value); // 0x248
};

// Reasoned: attaches the value (0x08) to the target, or detaches when there is none.
struct FUN_14232ceb0_Owner
{
    void FUN_14232ceb0(void* unused, FUN_14232ceb0_Target** target);

    uint64_t unk00;
    void*    value; // 0x08
};

void FUN_14232ceb0_Owner::FUN_14232ceb0(void* unused, FUN_14232ceb0_Target** target)
{
    if (value)
        (*target)->Attach(value);
    else
        (*target)->Detach(value);
}
}   // namespace f4m_14232ceb0

// @f4 0x14232ced0
namespace f4m_14232ced0 {
extern "C" {
    extern void FUN_1423349d0(void* rcx, void* rdx);
    extern void FUN_142333c00(void* rcx);
}

struct FUN_14232ced0_Target
{
    uint8_t unk00[0x40];
    uint8_t flag_40;
    uint8_t unk41[0x1F];
};

void FUN_14232ced0(FUN_14232ced0_Target* rcx, void* rdx, void* r8)
{
    if (rcx->flag_40 != 0)
    {
        void* target_rdx = (void*)((uint8_t*)rcx + 0x10);
        void* r8_ptr = *(void**)r8;
        FUN_1423349d0(r8_ptr, target_rdx);
    }
    else
    {
        void* r8_ptr = *(void**)r8;
        FUN_142333c00(r8_ptr);
    }
}
}   // namespace f4m_14232ced0

// @f4 0x14232cef0
namespace f4m_14232cef0 {
struct SmallArray_14232cef0
{
    uint64_t count;     // 0x00
    union
    {
        void* heap;     // 0x08
        void* inlineData[2];
    };
};

void* FUN_14232cef0(SmallArray_14232cef0* array)
{
    return array->count > 2 ? array->heap : (void*)array->inlineData;
}
}   // namespace f4m_14232cef0

// @f4 0x14232cf00
namespace f4m_14232cf00 {
// A buffer of pointers kept in place while it holds up to two, on the heap beyond that.
struct SmallPointerBuffer_14232cf00
{
	unsigned __int64 m_capacity;  // 00
	void** m_heap;                // 08 (the first in-place slot when the capacity is two or less)
	void* m_second;               // 10

	void** FUN_14232cf00();
};

// The start of the storage: the heap block when the capacity exceeds two, else the in-place slots.
void** SmallPointerBuffer_14232cf00::FUN_14232cf00()
{
	return m_capacity > 2 ? m_heap : reinterpret_cast<void**>(&m_heap);
}
}   // namespace f4m_14232cf00

// @f4 0x14232cf10
namespace f4m_14232cf10 {
struct Source
{
    uint8_t unknown000[0x20];
    uint64_t unknown020[1];
};

void FUN_14232cf10(const Source* source, uint64_t* dest, uint32_t count)
{
    uint32_t index = 0;
    if (count == 0)
        return;

    do
    {
        if (index < count)
            dest[index] = source->unknown020[index];
        else
            dest[index] = 0;
        ++index;
    } while (index < count);
}
}   // namespace f4m_14232cf10

// @f4 0x14232cf40
namespace f4m_14232cf40 {
// Owner of an 8-byte pointer at 0x08; the class is not identified yet.
class Unknown14232cf40 {
public:
    void* unk00;
    void* unk08;

    void* FUN_14232cf40();
};

// Returns the pointer stored at 0x08.
void* Unknown14232cf40::FUN_14232cf40()
{
    return unk08;
}
}   // namespace f4m_14232cf40

// @f4 0x14232cf50
namespace f4m_14232cf50 {
// FUN_14232cf50: returns the 64-bit value stored at offset 8 of its argument.
int64_t FUN_14232cf50(int64_t* a)
{
    return a[1];
}
}   // namespace f4m_14232cf50

// @f4 0x14232cf60
namespace f4m_14232cf60 {
// The object's full layout is not known yet; only the field this accessor
// reads has been identified.
struct Unk14232cf60 {
    void* unk00;
    void* unk08;
    void* unk10;
};

static_assert(offsetof(Unk14232cf60, unk10) == 0x10, "field offset");

// Returns the pointer stored at offset 0x10 of the object.
void* FUN_14232cf60(Unk14232cf60* obj) { return obj->unk10; }
}   // namespace f4m_14232cf60

// @f4 0x14232cf70
namespace f4m_14232cf70 {
// Stand-in for the object this getter reads; only the field it uses is known.
struct Unk14232cf70 {
    void* unk00;
    void* unk08;
    void* unk10;

    void* FUN_14232cf70();
};

// Returns the pointer stored at offset 0x10.
void* Unk14232cf70::FUN_14232cf70() { return unk10; }
}   // namespace f4m_14232cf70

// @f4 0x14232cf80
namespace f4m_14232cf80 {
// Object whose layout is not yet recovered; only the field at offset 0x10 is read here.
struct UnkObject14232cf80
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

// Returns the pointer stored at offset 0x10 of the object.
void* FUN_14232cf80(struct UnkObject14232cf80* pObject)
{
    return pObject->unk10;
}
}   // namespace f4m_14232cf80

// @f4 0x14232cf90
namespace f4m_14232cf90 {
// A node of a linked structure; only the leading links are modelled here.
struct LinkedNode
{
    void* unk00;  // 0x00
    void* unk08;  // 0x08
    void* unk10;  // 0x10
};

void* FUN_14232cf90(LinkedNode* node)
{
    return node->unk10;
}
}   // namespace f4m_14232cf90

// @f4 0x14232cfa0
namespace f4m_14232cfa0 {
// A node of a linked structure; only the leading links are modelled here.
struct LinkedNodeB
{
    void* unk00;  // 0x00
    void* unk08;  // 0x08
    void* unk10;  // 0x10
};

void* FUN_14232cfa0(LinkedNodeB* node)
{
    return node->unk10;
}
}   // namespace f4m_14232cfa0

// @f4 0x14232cfb0
namespace f4m_14232cfb0 {
// A node of a linked structure; only the leading links are modelled here.
struct LinkedNodeC
{
    void* unk00;  // 0x00
    void* unk08;  // 0x08
    void* unk10;  // 0x10
};

// Returns the address of the third link of the node.
void* FUN_14232cfb0(LinkedNodeC* node)
{
    return &node->unk10;
}
}   // namespace f4m_14232cfb0

// @f4 0x14232cfc0
namespace f4m_14232cfc0 {
struct Node
{
    uint8_t unknown000[4];
    uint32_t unknown004;
};

struct Object
{
    uint8_t unknown000[8];
    Node* entries;
};

Node* FUN_14232cfc0(Object* object, uint32_t value, uint32_t mask)
{
    Node* node = object->entries;
    uint32_t flags = node->unknown004;
    while (flags != 0)
    {
        if ((flags & mask) == value)
            return node;
        flags = node[1].unknown004;
        ++node;
    }
    return nullptr;
}
}   // namespace f4m_14232cfc0

// @f4 0x14232cff0
namespace f4m_14232cff0 {
void *FUN_14232cff0(void *object) {
  return static_cast<char *>(object) + 0x108;
}
}   // namespace f4m_14232cff0
