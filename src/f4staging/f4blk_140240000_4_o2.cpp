// src/f4staging/f4blk_140240000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x140244040
namespace f4m_140244040 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_140244040(Context* context, Key** key)
{
    Handle handle;
    FUN_141b10830(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_140244040

// @f4 0x140244580
namespace f4m_140244580 {
struct DispatchView140244580 { const void* dispatch; void* receiver; };
extern const char DAT_142c49db8[];
void FUN_141b10d50(void* storage, const DispatchView140244580* view, uint32_t index, uint32_t width);

void FUN_140244580(void* self, uint32_t index)
{
    DispatchView140244580 view = { DAT_142c49db8, self };
    FUN_141b10d50(static_cast<unsigned char*>(self) + 0x18, &view, index, 8);
}
}   // namespace f4m_140244580

// @f4 0x1402445c0
namespace f4m_1402445c0 {
struct DispatchView1402445c0 { const void* dispatch; void* receiver; };
extern const char DAT_142c4a948[];
void FUN_141b10d50(void* storage, const DispatchView1402445c0* view, uint32_t index, uint32_t width);

void FUN_1402445c0(void* self, uint32_t index)
{
    DispatchView1402445c0 view = { DAT_142c4a948, self };
    FUN_141b10d50(static_cast<unsigned char*>(self) + 0x10, &view, index, 0x10);
}
}   // namespace f4m_1402445c0

// @f4 0x140244600
namespace f4m_140244600 {
struct DispatchView140244600 { const void* dispatch; void* receiver; };
extern const char DAT_142c49db8[];
void FUN_141b10d50(void* storage, const DispatchView140244600* view, uint32_t index, uint32_t width);

void FUN_140244600(void* self, uint32_t index)
{
    DispatchView140244600 view = { DAT_142c49db8, self };
    FUN_141b10d50(static_cast<unsigned char*>(self) + 0x18, &view, index, 0x10);
}
}   // namespace f4m_140244600

// @f4 0x1402446e0
namespace f4m_1402446e0 {
// Array object: the allocator (block pointer and capacity) followed by the element count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* block, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool FUN_1402446e0(ItemArray* array, uint32_t index, void* const* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool grown = FUN_141b10e10(&array->base, functor, array->allocator.data, array->allocator.capacity, index, sizeof(void*));
    if (grown) {
        void** element = static_cast<void**>(array->allocator.data) + index;
        if (element != nullptr) {
            *element = *value;
        }
    }
    return grown;
}
}   // namespace f4m_1402446e0

// @f4 0x140244750
namespace f4m_140244750 {
// Inserts one 4-byte element into a heap-allocated BSTArray at the given index.

// Opens a gap of one element at index, growing the block through the functor if needed.
bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* items, uint32_t capacity,
                   uint32_t index, uint32_t itemSize);

// A heap-allocated array of 4-byte elements.
struct BSTArrayInt {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    int* Items() { return static_cast<int*>(heap.data); }
};

bool FUN_140244750(BSTArrayInt* array, uint32_t index, const int* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->heap);
    bool inserted = FUN_141b10e10(&array->base, functor, array->heap.data, array->heap.capacity, index, sizeof(int));
    if (inserted) {
        new (&array->Items()[index]) int(*value);
    }
    return inserted;
}
}   // namespace f4m_140244750

// @f4 0x1402447c0
namespace f4m_1402447c0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_1402447c0(uint32_t count);
};

void FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::FUN_1402447c0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10e10(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace f4m_1402447c0

// @f4 0x140244800
namespace f4m_140244800 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140244800(uint32_t count);
};

void FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::FUN_140244800(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10e10(this, functor, oldData, oldCapacity, count, 4);
}
}   // namespace f4m_140244800

// @f4 0x140244a00
namespace f4m_140244a00 {
// addr: 0x140244a00
// src: reasoned

struct Item_140244a00
{
    uint8_t  unk00[0x14];
    uint32_t id;
};

template <class T>
struct Array_140244a00 : public BSTArrayHeapAllocator, public BSTArrayBase
{
    bool empty() const
    {
        return size == 0;
    }

    uint32_t find(T value) const
    {
        uint32_t index = static_cast<uint32_t>(-1);
        for (uint32_t i = 0; i < size && index == static_cast<uint32_t>(-1); ++i)
        {
            if (static_cast<const T*>(data)[i] == value)
            {
                index = i;
            }
        }
        return index;
    }
};

struct Object_140244a00
{
    bool FUN_140244a00(const Item_140244a00* item) const;

    uint8_t unk00[0x50];
    Array_140244a00<uint32_t> ids;
};

bool Object_140244a00::FUN_140244a00(const Item_140244a00* item) const
{
    uint32_t id = item->id;
    bool found = false;
    if (!ids.empty())
    {
        found = ids.find(id) < static_cast<uint32_t>(-1);
    }
    return found;
}
}   // namespace f4m_140244a00

// @f4 0x140244a50
namespace f4m_140244a50 {
// src: PC_PDB_2019 0x140244a50

namespace PowerUtils
{
    // The index value that means "not in the array".
    const unsigned int kInvalidIndex = 0xFFFFFFFF;

    // The engine's dynamic array: block pointer, capacity and element count.
    template <class T>
    class GridArray
    {
    public:
        unsigned int FindIndex(const T& aValue) const
        {
            unsigned int found = kInvalidIndex;
            for (unsigned int i = 0; i < m_uiSize; i++)
            {
                if (found != kInvalidIndex)
                    break;
                if (m_pData[i] == aValue)
                    found = i;
            }
            return found;
        }

        T* m_pData;             // 0x00
        uint32_t m_uiCapacity;  // 0x08
        uint32_t m_uiPad0C;     // 0x0C
        uint32_t m_uiSize;      // 0x10
    };

    struct GridSaveLoadData
    {
        uint32_t m_uiFormID;
        uint32_t m_uiFlags;
    };

    struct GridAdjacencyMap
    {
        uint64_t m_auiHashTable[6];  // 0x00
    };

    class PowerGrid
    {
    public:
        bool IsPowered(unsigned int aFormID);

    private:
        GridAdjacencyMap AdjacencyMap;                    // 0x00
        GridArray<GridSaveLoadData> LoadGameDataA;        // 0x30
        uint32_t LoadElement;                             // 0x48
        GridArray<unsigned int> CurrentlyPoweredA;        // 0x50
        float fCapacity;                                  // 0x68
        float fLoad;                                      // 0x6C
    };

    bool PowerGrid::IsPowered(unsigned int aFormID)
    {
        bool bPowered = false;
        if (CurrentlyPoweredA.m_uiSize != 0)
            bPowered = CurrentlyPoweredA.FindIndex(aFormID) < kInvalidIndex;
        return bPowered;
    }
}
}   // namespace f4m_140244a50

// @f4 0x140244ce0
namespace f4m_140244ce0 {
// addr: 0x140244ce0
// src: PC_PDB_2019 0x140244ce0 (Workshop::FindWorkshopEditItem::IsValid)
// src: reasoned from the call sequence

struct WorkshopRefCount_140244ce0 {
    virtual void Reserved();
    virtual void DeleteThis();
    volatile long value;
};

class TESObjectREFR_140244ce0 {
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
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual void v175();
    virtual void v176();
    virtual void v177();
    virtual void v178();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void v183();
    virtual void v184();
    virtual void v185();
    virtual void v186();
    virtual void v187();
    virtual void v188();
    virtual void v189();
    virtual void v190();
    virtual void v191();
    virtual bool Slot192(bool flag);    // 0x600
};

struct WorkshopReference_140244ce0 {
    unsigned char reserved00[0x20];
    WorkshopRefCount_140244ce0 count;
};

template <class T>
struct NiPointer_140244ce0 {
    T* m_pObject;
};

extern uint32_t DAT_1458dfdbc;

// BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer
bool FUN_14000ab60(const uint32_t& handle, WorkshopReference_140244ce0*& out);
// Workshop::IsWorkshopItem
bool FUN_1401f2e00(const TESObjectREFR_140244ce0& refr);
// Workshop::IsInventoryItem
bool FUN_1401f2e80(const TESObjectREFR_140244ce0& refr);
// Workshop::IsReferenceWithinBuildableArea
bool FUN_1401f4960(const WorkshopReference_140244ce0* workshop, const TESObjectREFR_140244ce0& refr);
// Workshop::WorkshopCanScrapRef
bool FUN_1401f4a60(const TESObjectREFR_140244ce0& refr, bool flag);
// Workshop::WorkshopCanCreateRef
bool FUN_1401f4c00(const WorkshopReference_140244ce0* workshop, const TESObjectREFR_140244ce0& refr);
// Workshop::CanStoreRef
bool FUN_140213720(TESObjectREFR_140244ce0& refr);
// TESObjectREFR::IsWorkshopNPC
bool FUN_1403f6d40(const TESObjectREFR_140244ce0& refr);
// TESObjectREFR::HasUsedMarker
bool FUN_14047bbd0(const TESObjectREFR_140244ce0& refr);

// Workshop::FindWorkshopEditItem::IsValid
bool FUN_140244ce0(const void* self, TESObjectREFR_140244ce0& arRefr)
{
    WorkshopReference_140244ce0* raw = 0;
    FUN_14000ab60(DAT_1458dfdbc, raw);
    bool isItem = FUN_1401f2e00(arRefr);
    NiPointer_140244ce0<WorkshopReference_140244ce0> spworkshop;
    spworkshop.m_pObject = raw;
    bool result;
    if ((isItem || (FUN_1403f6d40(arRefr) && !arRefr.Slot192(true))
        || ((FUN_1401f4a60(arRefr, false) || FUN_1401f4c00(spworkshop.m_pObject, arRefr) || FUN_140213720(arRefr) || FUN_1401f2e80(arRefr))
            && FUN_1401f4960(spworkshop.m_pObject, arRefr)))
        && !FUN_14047bbd0(arRefr))
        result = true;
    else
        result = false;
    if (spworkshop.m_pObject) {
        WorkshopRefCount_140244ce0* count = &spworkshop.m_pObject->count;
        if ((_InterlockedDecrement(&count->value) & 0x3ff) == 0)
            count->DeleteThis();
    }
    return result;
}
}   // namespace f4m_140244ce0

// @f4 0x140244dc0
namespace f4m_140244dc0 {
// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    bool SetSize(uint32_t newSize);
};

// src: PC_PDB_2019 (class name)
class BGSLoadGameBuffer
{
public:
    virtual void Unk00();
    // Returns the version of the save being read.  src: reasoned name
    virtual uint8_t GetVersion();

    // src: PC_PDB_2019 0x140d06e20
    void LoadDataEndian(void* dest, uint32_t size, uint32_t elementSize);
    // src: PC_PDB_2019 0x140d06bc0
    bool LoadFormID(uint32_t& formID);
    // src: PC_PDB_2019 0x140d06dc0
    uint32_t LoadVariableSizedValue();
};

// src: PC_PDB_2019 (class name)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

namespace PowerUtils
{
    // The form IDs saved for one grid connection.  src: PC_PDB_2019 (class name)
    struct GridSaveLoadData
    {
        uint32_t unk00;
        uint32_t unk04;
        uint32_t unk08;
    };

    // src: PC_PDB_2019 (class name)
    class PowerGrid
    {
    public:
        void LoadGame(BGSLoadFormBuffer* buffer);

        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        BSTArray<GridSaveLoadData, BSTArrayHeapAllocator> saveData;  // 30
        uint64_t unk48;
        BSTArray<uint32_t, BSTArrayHeapAllocator> formIDs;           // 50
        uint32_t unk68;
        uint32_t unk6C;
    };

    // Reads the grid's connections and counters from a save.
    // src: PC_PDB_2019 0x140244dc0
    void PowerGrid::LoadGame(BGSLoadFormBuffer* buffer)
    {
        uint32_t count = 0;
        buffer->LoadDataEndian(&count, 4, 4);
        saveData.SetSize(count);
        for (uint32_t i = 0; i < count; ++i) {
            buffer->LoadFormID(static_cast<GridSaveLoadData*>(saveData.data)[i].unk00);
            buffer->LoadFormID(static_cast<GridSaveLoadData*>(saveData.data)[i].unk04);
            buffer->LoadFormID(static_cast<GridSaveLoadData*>(saveData.data)[i].unk08);
        }
        buffer->LoadDataEndian(&unk68, 4, 4);
        buffer->LoadDataEndian(&unk6C, 4, 4);
        if (buffer->GetVersion() >= 0x37) {
            uint32_t formIDCount = buffer->LoadVariableSizedValue();
            formIDs.SetSize(formIDCount);
            for (uint32_t i = 0; i < formIDCount; ++i) {
                buffer->LoadFormID(static_cast<uint32_t*>(formIDs.data)[i]);
            }
        }
    }
}
}   // namespace f4m_140244dc0

// @f4 0x140244ee0
namespace f4m_140244ee0 {
// addr: 0x140244ee0
// src: reasoned (power grid load: element count chunk, array reset, resize)

class File_140244ee0 {
public:
    bool FUN_1401317f0(void* apData, uint32_t auiSize);
};

template <class T, class Allocator>
class Array_140244ee0 : public Allocator, public BSTArrayBase {
public:
    bool FUN_14024cd50(uint32_t auiSize);
    void clear()
    {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }
};

struct SaveLoadData_140244ee0;

class Grid_140244ee0 {
public:
    void FUN_140244ee0(File_140244ee0* apFile);

    uint8_t unk00[0x30];
    Array_140244ee0<SaveLoadData_140244ee0, BSTArrayHeapAllocator> saveLoadData;
    uint32_t loadElement;
};

void Grid_140244ee0::FUN_140244ee0(File_140244ee0* apFile)
{
    uint32_t edgeCount = 0;
    apFile->FUN_1401317f0(&edgeCount, 4);
    saveLoadData.clear();
    if (edgeCount) {
        saveLoadData.FUN_14024cd50(edgeCount);
    }
    loadElement = 0;
}
}   // namespace f4m_140244ee0

// @f4 0x140244f50
namespace f4m_140244f50 {
struct Entry_140244f50 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct EntryList_140244f50 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Entry_140244f50* entries;
    uint64_t unk38;
    uint64_t unk40;
    uint32_t count;
};

void FUN_1401317f0(void* dest, void* src, uint32_t size);

void FUN_140244f50(EntryList_140244f50* list, void* src)
{
    uint32_t index = list->count;
    Entry_140244f50* slot = list->entries + index;
    FUN_1401317f0(src, slot, 12);
    list->count++;
}
}   // namespace f4m_140244f50

// @f4 0x140244f90
namespace f4m_140244f90 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(bool);
};

struct Object3
{
    uint8_t pad0[0x4];
    int m4;
    int m8;
    int mc;
    uint8_t pad10[0x10];
    void* m20;
};

struct Object4
{
    uint8_t pad0[0x10];
    void* m10;
};

struct StackObj20
{
    void* m0;
    void* m8;
    uint8_t pad10[0x8];
    Object2* m18;
};

extern void* DAT_142c66748[];
void* FUN_140224e50(void*, void*);
void* FUN_140245790(void*, void*);

void FUN_140244f90(void* apArg1, Object* apArg2)
{
    StackObj20 tmp;
    void* tmp2;
    void* result;
    void* result2;
    Object3* sub;
    Object4* cur;
    int count;

    tmp.m8 = apArg1;
    tmp.m0 = DAT_142c66748;
    tmp.m18 = (Object2*)&tmp;
    tmp2 = &tmp;
    result = FUN_140224e50(&apArg2->m8, &tmp2);

    if (tmp.m18 != 0)
    {
        result2 = tmp.m18->vf4(((void*)tmp.m18 != (void*)&tmp));
    }

    sub = (Object3*)&apArg2->m8;
    cur = (Object4*)sub->m20;

    if (cur != 0)
    {
        count = sub->m4;
        if (count != 0)
        {
            while (count != 0)
            {
                --count;
                if (cur->m10 != 0)
                {
                    void* result3 = FUN_140245790(cur, (uint8_t*)cur + 8);
                    cur->m10 = 0;
                }
                cur = (Object4*)((uint8_t*)cur + 0x18);
            }
        }
    }
    else
    {
        sub->m4 = 0;
    }

    sub->m8 = sub->m4;
    sub->mc = sub->m4;
}
}   // namespace f4m_140244f90
