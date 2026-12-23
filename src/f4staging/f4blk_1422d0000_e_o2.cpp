// src/f4staging/f4blk_1422d0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>

// @f4 0x1422de250
namespace f4m_1422de250 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x30];
    void* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
};

extern unsigned char DAT_142edf9d0[];
void FUN_1421281b0(void*);
void FUN_1422de2a0(void*, void*);

void* FUN_1422de250(Object* apArg1, Object2* apArg2)
{
    FUN_1422de2a0(apArg1, apArg2);
    apArg1->m0 = DAT_142edf9d0;
    if (apArg2->m38 != 0)
    {
        FUN_1421281b0(apArg2->m38);
    }
    apArg1->m38 = apArg2->m38;
    return apArg1;
}
}   // namespace f4m_1422de250

// @f4 0x1422de2a0
namespace f4m_1422de2a0 {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x1422de2a0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142d274a0[];
extern uint8_t DAT_142edf9c8[];
void FUN_14210ebf0(uint8_t*);
void FUN_142124880(uint8_t*, uint8_t*);

struct Vol1422de2a0_8_uint32_t
{
    uint8_t pad0[0x8];
    uint32_t volatile f;
};

uint64_t FUN_1422de2a0(uint8_t* a0, uint8_t* a1)
{
    *(uint64_t*)(a0) = (uint64_t)DAT_142d274a0;
    ((Vol1422de2a0_8_uint32_t*)(a0))->f = 1;
    *(uint64_t*)(a0) = (uint64_t)DAT_142edf9c8;
    *(uint64_t*)((a0 + 0x20) - 0x10) = *(uint64_t*)(a1 + 0x10);
    *(uint32_t*)((a0 + 0x20) - 0x8) = *(uint32_t*)(a1 + 0x18);
    FUN_142124880((a0 + 0x20), (a1 + 0x20));
    *(uint32_t*)(a0 + 0x28) = *(uint32_t*)(a1 + 0x28);
    if ((*(uint64_t*)(a1 + 0x30) != (uint64_t)0)) {
        FUN_14210ebf0((uint8_t*)*(uint64_t*)(a1 + 0x30));
    }
    *(uint64_t*)(a0 + 0x30) = *(uint64_t*)(a1 + 0x30);
    return (uint64_t)a0;
}
}   // namespace f4m_1422de2a0

// @f4 0x1422de3d0
namespace f4m_1422de3d0 {
// src: PC_PDB_2019 0x1422de3d0
// Scaleform::GFx::FontManager::FontManager(ResourceWeakLib* pweakLib, FontManagerStates* pstate)
// (Scaleform/GFx/GFx_FontManager.cpp): a font manager that looks fonts up through a weak resource library.

extern const void* const DAT_142ee7c48[];   // Scaleform::GFx::FontManager vtable

namespace Scaleform
{
    // src: PC_PDB_2019 (Scaleform::String, reduced)
    class String
    {
    public:
        String();
        ~String();

        void* pData;
    };

    // src: Scaleform SDK (RefCountImplCore)
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;   // 08
    };

    // src: Scaleform SDK (Ptr<C>, reduced)
    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}

        C* pObject;
    };

    // src: Scaleform SDK (HashSetLH: a pointer to the table)
    template <class C>
    class HashSetLH
    {
    public:
        HashSetLH() : pTable(0) {}

        void* pTable;
    };

    // src: Scaleform SDK (Array: data, size, capacity)
    template <class T>
    class Array
    {
    public:
        Array() : Data(0), Size(0), Capacity(0) {}

        T* Data;
        size_t Size;
        size_t Capacity;
    };

namespace Render
{
namespace Text
{
    // src: PC_PDB_2019 (Scaleform::Render::Text::FontManagerBase, reduced)
    class __declspec(novtable) FontManagerBase : public RefCountImplCore
    {
    protected:
        // The final class's vtable is not named in the symbol map: it is passed in.
        FontManagerBase(const void* const* pvtable) { *reinterpret_cast<const void* const**>(this) = pvtable; }
    };
}
}

namespace GFx
{
    class MovieDataDef;
    class MovieDefImpl;
    class MovieImpl;
    class FontHandle;
    class ResourceWeakLib;
    class FontManagerStates;

    // src: PC_PDB_2019 (Scaleform::GFx::FontMap)
    class FontMap
    {
    public:
        enum MapFontFlags
        {
            MFF_Original = 0x10
        };

        // src: PC_PDB_2019 (Scaleform::GFx::FontMap::MapEntry)
        class MapEntry
        {
        public:
            MapEntry() : ScaleFactor(1.0f), Flags(MFF_Original) {}

            String Name;            // 00
            float ScaleFactor;      // 08
            MapFontFlags Flags;     // 0c
        };
    };

    // src: PC_PDB_2019 (Scaleform::GFx::FontManager)
    class __declspec(novtable) FontManager : public Render::Text::FontManagerBase
    {
    public:
        struct NodePtr;

        FontManager(ResourceWeakLib* pweakLib, FontManagerStates* pstate);

    private:
        void commonInit();

        HashSetLH<NodePtr> CreatedFonts;            // 10
        Array<Ptr<MovieDataDef> > FontMovies;       // 18
        MovieDefImpl* pDefImpl;                     // 30
        ResourceWeakLib* pWeakLib;                  // 38
        FontManagerStates* pState;                  // 40
        Ptr<FontHandle> pEmptyFont;                 // 48
        FontMap::MapEntry FontMapEntry;             // 50
        MovieImpl* pMovie;                          // 60
        Ptr<FontHandle> pIMECandidateFont;          // 68
    };

    FontManager::FontManager(ResourceWeakLib* pweakLib, FontManagerStates* pstate) throw()
        : FontManagerBase(DAT_142ee7c48)
    {
        pMovie = 0;
        pDefImpl = 0;
        pWeakLib = pweakLib;
        pState = pstate;
        commonInit();
    }
}
}
}   // namespace f4m_1422de3d0

// @f4 0x1422de4d0
namespace f4m_1422de4d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
};

void FUN_142122ec0(void*);

void* FUN_1422de4d0(Object* apArg1)
{
    FUN_142122ec0(apArg1);
    apArg1->m8 = 0x3f800000;
    apArg1->mc = 0x10;
    return apArg1;
}
}   // namespace f4m_1422de4d0

// @f4 0x1422de530
namespace f4m_1422de530 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

void FUN_142122ec0(void*);

void* FUN_1422de530(Object* apArg1)
{
    apArg1->m8 = 0;
    FUN_142122ec0(&apArg1->m10);
    return apArg1;
}
}   // namespace f4m_1422de530

// @f4 0x1422de560
namespace f4m_1422de560 {
void FUN_142128e20(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct VirtualObject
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
    virtual void unknown060(void* memory);
};

extern VirtualObject* DAT_146577eb0;

void FUN_1422de560(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            FUN_142128e20(element);
        --current;
        --remaining;
    }
    if (array->elements)
        DAT_146577eb0->unknown060(array->elements);
}
}   // namespace f4m_1422de560

// @f4 0x1422de5d0
namespace f4m_1422de5d0 {
void FUN_142128e20(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct VirtualObject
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
    virtual void unknown060(void* memory);
};

extern VirtualObject* DAT_146577eb0;

void FUN_1422de5d0(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            FUN_142128e20(element);
        --current;
        --remaining;
    }
    if (array->elements)
        DAT_146577eb0->unknown060(array->elements);
}
}   // namespace f4m_1422de5d0

// @f4 0x1422de640
namespace f4m_1422de640 {
void FUN_142128e20(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct VirtualObject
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
    virtual void unknown060(void* memory);
};

extern VirtualObject* DAT_146577eb0;

void FUN_1422de640(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            FUN_142128e20(element);
        --current;
        --remaining;
    }
    if (array->elements)
        DAT_146577eb0->unknown060(array->elements);
}
}   // namespace f4m_1422de640

// @f4 0x1422de6b0
namespace f4m_1422de6b0 {
void FUN_142128e20(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct VirtualObject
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
    virtual void unknown060(void* memory);
};

extern VirtualObject* DAT_146577eb0;

void FUN_1422de6b0(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            FUN_142128e20(element);
        --current;
        --remaining;
    }
    if (array->elements)
        DAT_146577eb0->unknown060(array->elements);
}
}   // namespace f4m_1422de6b0

// @f4 0x1422de720
namespace f4m_1422de720 {
// src: PC_PDB_2019 0x1422de720
// Scaleform HashSet destructor: frees every used entry (NextInChain -2 = empty), then the table through the global heap.
class MemoryHeap_1422de720
{
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void Free(void* p); // slot 12
};
extern MemoryHeap_1422de720* DAT_146577eb0; // Scaleform::Memory::pGlobalHeap

struct Entry_1422de720
{
    __int64 NextInChain;
    char rest[0x20 - 8];
    bool IsEmpty() const { return NextInChain == -2; }
    void Free() { NextInChain = -2; }
};

struct TableType_1422de720
{
    unsigned __int64 EntryCount;
    unsigned __int64 SizeMask;
};

struct HashSet_1422de720
{
    Entry_1422de720& E(unsigned __int64 index) { return ((Entry_1422de720*)(pTable + 1))[index]; }
    ~HashSet_1422de720()
    {
        if (pTable)
        {
            for (unsigned __int64 i = 0, n = pTable->SizeMask; i <= n; i++)
            {
                Entry_1422de720* e = &E(i);
                if (!e->IsEmpty())
                    e->Free();
            }
            DAT_146577eb0->Free(pTable);
            pTable = 0;
        }
    }
    TableType_1422de720* pTable;
};

void FUN_1422de720(HashSet_1422de720* p)
{
    p->~HashSet_1422de720();
}
}   // namespace f4m_1422de720

// @f4 0x1422de790
namespace f4m_1422de790 {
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

namespace GFx {
namespace FontManager {

struct NodePtr
{
    char payload[0x18];
};
struct NodePtrHashOp {};

}
}

struct SetEntry
{
    int64_t nextInChain;            // 0x00
    GFx::FontManager::NodePtr value;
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

// src: PC_PDB_2019 0x1422de790
template <>
HashSetBase<GFx::FontManager::NodePtr, GFx::FontManager::NodePtrHashOp, GFx::FontManager::NodePtrHashOp,
            AllocatorLH<GFx::FontManager::NodePtr, 2>, HashsetCachedEntry<GFx::FontManager::NodePtr, GFx::FontManager::NodePtrHashOp> >::~HashSetBase()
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

}
}   // namespace f4m_1422de790

// @f4 0x1422de7f0
namespace f4m_1422de7f0 {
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

namespace GFx {
namespace FontManager {

struct NodePtr
{
    char payload[0x18];
};
struct NodePtrHashOp {};

}
}

struct SetEntry
{
    int64_t nextInChain;            // 0x00
    GFx::FontManager::NodePtr value;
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

// src: PC_PDB_2019 0x1422de7f0
template <>
HashSetLH<GFx::FontManager::NodePtr, GFx::FontManager::NodePtrHashOp, GFx::FontManager::NodePtrHashOp, 2,
          HashsetCachedEntry<GFx::FontManager::NodePtr, GFx::FontManager::NodePtrHashOp> >::~HashSetLH()
{
}

}
}   // namespace f4m_1422de7f0

// @f4 0x1422de870
namespace f4m_1422de870 {
// src: PC_PDB_2019 0x1422de870

struct ScaleformHeap {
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
    virtual void Free(void* ptr);
};

extern ScaleformHeap* DAT_146577eb0;
extern void* DAT_142ee7c48[];
extern void* DAT_142ee7c28[];

void FUN_14210ec90(void* apRefCountVImpl);
void FUN_14210ead0(void* apRefCountImplCore);

namespace Scaleform {

namespace GFx {
class Resource {
public:
    void Release();
};
class MovieDataDef : public Resource {};
class FontHandle;
class MovieDefImpl;
class ResourceWeakLib;
class FontManagerStates;
class MovieImpl;
} // namespace GFx

template <class T>
class RefPtr {
public:
    T* pObject;

    ~RefPtr() {
        if (pObject) {
            FUN_14210ec90(pObject);
        }
    }
};

template <class T>
class ResourcePtr {
public:
    T* pObject;

    ~ResourcePtr() {
        if (pObject) {
            pObject->Release();
        }
    }
};

struct StringDataDesc {
    size_t Size;
    volatile long RefCount;
};

class String {
public:
    uintptr_t pData;

    ~String() {
        StringDataDesc* desc = reinterpret_cast<StringDataDesc*>(pData & ~uintptr_t(3));
        if (_InterlockedDecrement(&desc->RefCount) == 0) {
            DAT_146577eb0->Free(desc);
        }
    }
};

struct HashEntry {
    intptr_t NextInChain;
    uint8_t pad08[0x18];
};

struct HashTable {
    size_t EntryCount;
    size_t SizeMask;
    HashEntry Entries[1];
};

class CreatedFontsHashSet {
public:
    HashTable* pTable;

    ~CreatedFontsHashSet() {
        if (pTable) {
            for (size_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
                HashEntry& e = pTable->Entries[i];
                if (e.NextInChain != -2) {
                    e.NextInChain = -2;
                }
            }
            DAT_146577eb0->Free(pTable);
            pTable = 0;
        }
    }
};

class FontMoviesArray {
public:
    ResourcePtr<GFx::MovieDataDef>* Data;
    size_t Size;
    size_t PolicyCapacity;

    ~FontMoviesArray() {
        size_t count = Size;
        ResourcePtr<GFx::MovieDataDef>* p = Data + count - 1;
        while (count) {
            p->~ResourcePtr<GFx::MovieDataDef>();
            --p;
            --count;
        }
        if (Data) {
            DAT_146577eb0->Free(Data);
        }
    }
};

struct FontMapEntryStruct {
    String Name;
    uint64_t Extra;
};

struct FontManager {
    void** vtable;                                  // 00
    int32_t RefCount;                               // 08
    uint32_t pad0C;                                 // 0C
    CreatedFontsHashSet CreatedFonts;               // 10
    FontMoviesArray FontMovies;                     // 18
    GFx::MovieDefImpl* pDefImpl;                    // 30
    GFx::ResourceWeakLib* pWeakLib;                 // 38
    GFx::FontManagerStates* pState;                 // 40
    RefPtr<GFx::FontHandle> pEmptyFont;             // 48
    FontMapEntryStruct FontMapEntry;                // 50
    GFx::MovieImpl* pMovie;                         // 60
    RefPtr<GFx::FontHandle> pIMECandidateFont;      // 68

    void FUN_1422de870();
};

void FontManager::FUN_1422de870() {
    vtable = DAT_142ee7c48;
    pIMECandidateFont.~RefPtr<GFx::FontHandle>();
    FontMapEntry.Name.~String();
    pEmptyFont.~RefPtr<GFx::FontHandle>();
    FontMovies.~FontMoviesArray();
    CreatedFonts.~CreatedFontsHashSet();
    vtable = DAT_142ee7c28;
    FUN_14210ead0(this);
}

} // namespace Scaleform
}   // namespace f4m_1422de870

// @f4 0x1422de9b0
namespace f4m_1422de9b0 {
struct Object_1422de9b0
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

struct Owner_1422de9b0
{
    uint64_t unk00;
    uint64_t unk08;
    uintptr_t blockHandle;
};

extern Object_1422de9b0* DAT_146577eb0;

void FUN_1421f3260(void* object);

void FUN_1422de9b0(Owner_1422de9b0* owner)
{
    void* block = (void*)(owner->blockHandle & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)((uint8_t*)block + 8)) == 0)
        DAT_146577eb0->unk60(block);
    FUN_1421f3260(&owner->unk08);
}
}   // namespace f4m_1422de9b0

// @f4 0x1422de9f0
namespace f4m_1422de9f0 {
struct Object;

struct Object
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14(void*, void*, void*);
};

extern Object* DAT_146577eb0;

void FUN_1422de9f0(void* apArg1, void* apArg2)
{
    int tmp;
    tmp = 0x4b;
    DAT_146577eb0->vf14(apArg2, apArg1, &tmp);
}
}   // namespace f4m_1422de9f0

// @f4 0x1422dea20
namespace f4m_1422dea20 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, void*);
void FUN_14210ec90(void*);

void* FUN_1422dea20(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_14210ebf0(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_1422dea20

// @f4 0x1422dea60
namespace f4m_1422dea60 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, void*);
void FUN_14210ec90(void*);

void* FUN_1422dea60(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_14210ebf0(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_1422dea60

// @f4 0x1422deaa0
namespace f4m_1422deaa0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, void*);
void FUN_14210ec90(void*);

void* FUN_1422deaa0(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_14210ebf0(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_1422deaa0

// @f4 0x1422deae0
namespace f4m_1422deae0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, void*);
void FUN_14210ec90(void*);

void* FUN_1422deae0(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_14210ebf0(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_1422deae0

// @f4 0x1422deb20
namespace f4m_1422deb20 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, void*);
void FUN_14210ec90(void*);

void* FUN_1422deb20(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_14210ebf0(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_1422deb20

// @f4 0x1422dec00
namespace f4m_1422dec00 {
namespace Scaleform {
    // src: PC_PDB_2019 (class name). The data pointer's low two bits are flags.
    class String {
    public:
        struct DataDesc {
            unsigned __int64 Size;   // top bit is a flag
            volatile int RefCount;
            char Data[1];
        };

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeData & ~static_cast<unsigned __int64>(3)); }
        unsigned __int64 GetSize() const { return GetData()->Size & 0x7fffffffffffffffull; }
        const char* ToCStr() const { return GetData()->Data; }

        static int CompareNoCase(const char* a, const char* b);

        unsigned __int64 HeapTypeData;
    };

    namespace Render {
        // src: PC_PDB_2019 (class name)
        class Font {
        public:
            virtual ~Font();
            virtual const char* GetName() const;

            unsigned int GetFontFlags() const { return Flags; }

            uint8_t unk08[0x1c - 0x08];
            unsigned int Flags;
        };
    }

    namespace GFx {
        // src: PC_PDB_2019 (class name)
        class FontHandle {
        public:
            const char* GetFontName() const { return FontName.GetSize() == 0 ? pFont->GetName() : FontName.ToCStr(); }
            unsigned int GetFontFlags() const { return pFont->GetFontFlags() | OverridenFontFlags; }

            uint8_t unk00[0x18];
            unsigned int OverridenFontFlags;
            uint8_t unk1C[0x20 - 0x1c];
            String FontName;
            uint8_t unk28[0x30 - 0x28];
            Render::Font* pFont;
        };

        // src: PC_PDB_2019 (class name)
        class FontManager {
        public:
            enum {
                FontFlagsMask = 0x313
            };

            // src: PC_PDB_2019 (pNode, SearchedForNonDeviceFont)
            struct NodePtr {
                bool operator==(const NodePtr& other) const;

                FontHandle* pNode;
                bool SearchedForNonDeviceFont;
            };
        };
    }
}

// src: PC_PDB_2019 0x1422dec00
bool Scaleform::GFx::FontManager::NodePtr::operator==(const NodePtr& other) const
{
    if (pNode == other.pNode) {
        return true;
    }
    return ((pNode->GetFontFlags() ^ other.pNode->GetFontFlags()) & FontFlagsMask) == 0 &&
           String::CompareNoCase(pNode->GetFontName(), other.pNode->GetFontName()) == 0;
}
}   // namespace f4m_1422dec00

// @f4 0x1422decc0
namespace f4m_1422decc0 {
// src: PC_PDB_2019 0x1422decc0
namespace Scaleform {

class String
{
public:
    struct DataDesc
    {
        unsigned __int64 Size;
        volatile int RefCount;
        char Data[1];
        unsigned __int64 GetSize() const { return Size & 0x7FFFFFFFFFFFFFFFull; }
    };
    unsigned __int64 HeapTypeBits;
    DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(unsigned __int64)3); }
    const char* ToCStr() const { return GetData()->Data; }
    bool IsEmpty() const { return GetData()->GetSize() == 0; }
    static int CompareNoCase(const char* a, const char* b);
};

namespace GFx {

class Font
{
public:
    virtual ~Font();
    virtual const char* GetName() const;
    char pad[0x14];
    unsigned int Flags; // +0x1c
    unsigned int GetFontFlags() const { return Flags; }
};

class FontHandle
{
public:
    char pad[0x18];
    unsigned int OverridenFontFlags; // +0x18
    String FontName;                 // +0x20
    char pad28[8];
    Font* pFont;                     // +0x30
    const char* GetFontName() const { return FontName.IsEmpty() ? pFont->GetName() : FontName.ToCStr(); }
    unsigned int GetFontFlags() const { return pFont->GetFontFlags() | OverridenFontFlags; }
};

class FontManager
{
public:
    struct FontKey
    {
        const char* pFontName;
        unsigned int FontStyle;
    };
    struct NodePtr
    {
        FontHandle* pNode;
        bool operator==(const FontKey& key) const;
    };
};

bool FontManager::NodePtr::operator==(const FontKey& key) const
{
    unsigned int matchFlags = ((key.FontStyle & 0x300) ? 0x300 : 0) | (key.FontStyle & 0x10) | 3;
    return ((matchFlags & pNode->GetFontFlags()) == (key.FontStyle & 0x313)) &&
           (String::CompareNoCase(pNode->GetFontName(), key.pFontName) == 0);
}

}
}
}   // namespace f4m_1422decc0

// @f4 0x1422def70
namespace f4m_1422def70 {
struct HashInput_1422def70
{
    const char* text;    
    uint32_t value;      
};

uint64_t FUN_142124630(const char* text, size_t length, uint32_t seed);

uint64_t FUN_1422def70(void* unused, HashInput_1422def70* input)
{
    const char* text = input->text;
    size_t length = strlen(text);
    uint32_t value = input->value;
    return FUN_142124630(text, length, 0x1505) ^ (value & 3);
}
}   // namespace f4m_1422def70

// @f4 0x1422defb0
namespace f4m_1422defb0 {
namespace Scaleform
{
	class String
	{
	public:
		struct DataDesc
		{
			size_t Size;
			int RefCount;
			char Data[1];
		};

		DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(reinterpret_cast<uintptr_t>(pData) & ~static_cast<uintptr_t>(3)); }
		bool IsEmpty() const { return (GetData()->Size & 0x7FFFFFFFFFFFFFFF) == 0; }
		const char* ToCStr() const { return GetData()->Data; }
		static size_t BernsteinHashFunctionCIS(const void* pdataIn, size_t size, size_t seed = 5381);

		void* pData;
	};

	namespace Render
	{
		class Font
		{
		public:
			virtual void Unk00();
			virtual const char* GetName() const;

			unsigned GetFontFlags() const { return Flags; }

			uint8_t unk08[0x14];
			unsigned Flags;
		};
	}

	namespace GFx
	{
		class FontHandle
		{
		public:
			const char* GetFontName() const { return FontName.IsEmpty() ? pFont->GetName() : FontName.ToCStr(); }
			unsigned GetFontFlags() const { return FontFlags | pFont->GetFontFlags(); }

			uint8_t unk00[0x18];
			unsigned FontFlags;
			uint32_t pad1C;
			String FontName;
			uint64_t unk28;
			Render::Font* pFont;
		};

		class FontManager
		{
		public:
			struct NodePtr
			{
				FontHandle* pNode;
				bool SearchedForNonDeviceFont;
			};

			struct NodePtrHashOp
			{
				size_t operator()(const NodePtr& other) const;
			};
		};

		// src: PC_PDB_2019 0x1422defb0
		size_t FontManager::NodePtrHashOp::operator()(const NodePtr& other) const
		{
			const FontHandle* node = other.pNode;
			const char* name = node->GetFontName();
			const unsigned flags = node->FontFlags;
			const unsigned fontFlags = node->pFont->GetFontFlags();
			const unsigned mergedFlags = (flags | fontFlags) & 3;
			return String::BernsteinHashFunctionCIS(name, strlen(name)) ^ ((fontFlags | mergedFlags) & 3);
		}
	}
}
}   // namespace f4m_1422defb0
