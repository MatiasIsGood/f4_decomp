// src/f4staging/f4blk_140b80000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140b86000
namespace f4m_140b86000 {
struct FixedString { const char* text; };
struct MovieInterface {void* methods; void* movie;};
struct MovieValue;
void FUN_1420d05e0(MovieInterface*, void*, const char*, const MovieValue*, bool);
void FUN_1420b9c80(MovieInterface*, MovieValue*, void*);
bool FUN_1420a8060(MovieInterface*, void*, const char*, MovieValue*, bool);
struct MovieValue {
    MovieInterface* objectInterface;
    enum Type { Undefined, Boolean = 2, String = 6, Array = 9, UInt = 4, Number = 5, Display = 10, Mask = 0x8f } type;
    union { uint32_t integer; double floating; void* object; bool boolean; const char* text; } data;
    void* movieState;
    MovieValue() : objectInterface(0), type(Undefined) {}
    explicit MovieValue(bool v) : objectInterface(0), type(Boolean) { data.boolean = v; }
    explicit MovieValue(const char* v) : objectInterface(0), type(String) { data.text = v; }
    explicit MovieValue(uint32_t value) : objectInterface(0), type(UInt) { data.integer = value; }
    explicit MovieValue(float value) : objectInterface(0), type(Number) { data.floating = value; }
    ~MovieValue() { Clear(); }
    void Release() {
        if ((static_cast<uint8_t>(static_cast<uint32_t>(type) >> 6) & 1) != 0)
            FUN_1420b9c80(objectInterface, this, data.object);
    }
    void Clear() {
        if ((static_cast<uint8_t>(static_cast<uint32_t>(type) >> 6) & 1) != 0) {
            FUN_1420b9c80(objectInterface, this, data.object);
            objectInterface = 0;
        }
        type = Undefined;
    }
    Type GetType() const { return static_cast<Type>(type & Mask); }
    bool IsObject() const { return static_cast<uint32_t>(GetType() - 8) <= 3; }
    void Get(const char* name, MovieValue& value) {
        FUN_1420a8060(objectInterface, data.object, name, &value, GetType() == Display);
    }
    void Set(const char* name, MovieValue& value) {
        FUN_1420d05e0(objectInterface, data.object, name, &value, (type & Mask) == Display);
    }
};


struct MapMenu { void* methods; MovieValue* display; };
struct PipObject;
struct MapData { unsigned char mapObjects[0x228]; PipObject* world; PipObject* local; };
struct PipDataManager { unsigned char dataGroups[0x7f0]; MapData map; };
extern PipDataManager* DAT_1458d0af0;
struct PipNumber { unsigned char valueHeader[0x18]; float value; };
extern FixedString DAT_145a69760, DAT_145a69768, DAT_145a69770, DAT_145a69778, DAT_145a69780, DAT_145a69788;
PipNumber* FUN_1409fc280(PipObject*, FixedString*);
const char* FUN_140c23850(MapData*);
const char* FUN_140c23780(MapData*);
const char* FUN_140c23920(MapData*);
void FUN_140b86620(MapMenu*, MovieValue*, uint32_t);
inline void SetCoordinate(MovieValue& corner, const char* axis, PipNumber* number) {
    MovieValue coordinate(number->value);
    corner.Set(axis, coordinate);
}
void FUN_140b86000(MapMenu* menu) {
    MovieValue tab;
    bool local = false;
    menu->display->Get("CurrentTab", tab);
    if (tab.GetType() == MovieValue::UInt) local = tab.data.integer == 1;
    MovieValue markers;
    menu->display->Get(local ? "LocalMapMarkers" : "WorldMapMarkers", markers);
    if (markers.GetType() == MovieValue::Array)
        FUN_140b86620(menu, &markers, local ? 1u : 0u);
    MapData* map = &DAT_1458d0af0->map;
    PipObject* coordinates = local ? map->local : map->world;
    MovieValue cornerNW;
    menu->display->Get(local ? "LocalMapNWCorner" : "WorldMapNWCorner", cornerNW);
    if (cornerNW.IsObject()) {
        SetCoordinate(cornerNW, "x", FUN_1409fc280(coordinates, &DAT_145a69760));
        SetCoordinate(cornerNW, "y", FUN_1409fc280(coordinates, &DAT_145a69768));
    }
    MovieValue cornerNE;
    menu->display->Get(local ? "LocalMapNECorner" : "WorldMapNECorner", cornerNE);
    if (cornerNE.IsObject()) {
        SetCoordinate(cornerNE, "x", FUN_1409fc280(coordinates, &DAT_145a69770));
        SetCoordinate(cornerNE, "y", FUN_1409fc280(coordinates, &DAT_145a69778));
    }
    MovieValue cornerSW;
    menu->display->Get(local ? "LocalMapSWCorner" : "WorldMapSWCorner", cornerSW);
    if (cornerSW.IsObject()) {
        SetCoordinate(cornerSW, "x", FUN_1409fc280(coordinates, &DAT_145a69780));
        SetCoordinate(cornerSW, "y", FUN_1409fc280(coordinates, &DAT_145a69788));
    }
    if (local) {
        MovieValue location(FUN_140c23850(map));
        menu->display->Set("CurrLocationName", location);
    } else {
        MovieValue location(FUN_140c23780(map));
        menu->display->Set("CurrLocationName", location);
    }
    {
        MovieValue texture(FUN_140c23920(map));
        menu->display->Set("WorldMapTextureName", texture);
    }
}
}   // namespace f4m_140b86000

// @f4 0x140b86720
namespace f4m_140b86720 {

// Private stand-ins for the engine and Scaleform types this function touches (layouts from the PDB facts and
// the function's own accesses).

namespace Scaleform
{
    namespace GFx
    {
        class Movie;

        // Scaleform::GFx::Value (PDB layout, 0x20); members are the SDK's inline forms
        class Value
        {
        public:
            enum ValueType
            {
                VT_Undefined = 0x00,
                VT_UInt = 0x04,
                VT_DisplayObject = 0x0a,
                VTC_ManagedBit = 0x40,
                VTC_TypeMask = 0x8f
            };

            class ObjectInterface
            {
            public:
                void ObjectRelease(Value* val, void* pobj);
                unsigned int GetArraySize(void* pdata) const;
                bool GetElement(void* pdata, unsigned int idx, Value* pval) const;
                bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
                bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
                bool PushBack(void* pdata, const Value& value);
            };

            union ValueUnion
            {
                unsigned int UIValue;
                void* pData;
            };

            Value() : pObjectInterface(0), Type(VT_Undefined) {}
            Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
            ~Value()
            {
                if (IsManagedValue())
                    ReleaseManagedValue();
                Type = VT_Undefined;
            }

            bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
            bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
            void SetUndefined()
            {
                if (IsManagedValue())
                    ReleaseManagedValue();
                Type = VT_Undefined;
            }

            unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
            bool GetElement(unsigned int idx, Value* pval) const { return pObjectInterface->GetElement(mValue.pData, idx, pval); }
            bool GetMember(const char* name, Value* pval) const { return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject()); }
            bool SetMember(const char* name, const Value& val) { return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject()); }
            bool PushBack(const Value& val) { return pObjectInterface->PushBack(mValue.pData, val); }

            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue.pData);
                pObjectInterface = 0;
            }

            ObjectInterface* pObjectInterface;   // 0x0
            ValueType Type;   // 0x8
            ValueUnion mValue;   // 0x10
            unsigned __int64 DataAux;   // 0x18
        };

        class Movie
        {
        public:
            void CreateArray(Value* pv);
        };
    }
}

using Scaleform::GFx::Value;
using Scaleform::GFx::Movie;

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int QRefCount() const { return m_uiRefCount & 0x3ff; }
    unsigned int QHandleIndex() const { return m_uiRefCount >> 11; }
    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }

    unsigned int m_uiRefCount;
};

class TESForm
{
public:
    unsigned char GetFormType() const { return cFormType; }

    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int iFormFlags;   // 0x10
    unsigned int iFormID;   // 0x14
    unsigned short sInGameFormFlags;   // 0x18
    unsigned char cFormType;   // 0x1a
};

class TESWorldSpace : public TESForm
{
public:
    TESWorldSpace* GetParentWorldSimple() const;
};

class TESObjectREFR : public TESForm
{
public:
    TESWorldSpace* GetWorldspace();

    BSHandleRefObject handleRefObject;   // 0x20
};

class BGSKeyword : public TESForm
{
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array over the heap allocator (the game's out-of-line constructors and destructors).
template <class T, class Allocator>
class BSTArray
{
public:
    BSTArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~BSTArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }
    T& operator[](unsigned int uiIndex) const { return static_cast<T*>(allocator.data)[uiIndex]; }
    unsigned int GetSize() const { return base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BGSLocation : public TESForm
{
public:
    static void GetLinkedLocations(const BGSKeyword& arKeyword, BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator>& arLocations);

    unsigned __int64 unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058;
    unsigned __int64 unk060, unk068;
    unsigned int worldLocMarker;   // 0x70, the reference handle of the location's map marker
};

class TESObjectREFRHandle;
void FUN_14000a8a0(TESObjectREFRHandle* handle, TESObjectREFR* ref);

extern unsigned int DAT_1438cce04;

// BSPointerHandle<TESObjectREFR>: a reference handle (the inline create from a reference).
class TESObjectREFRHandle
{
public:
    TESObjectREFRHandle(unsigned int auiHandle) : uiHandle(auiHandle) {}
    TESObjectREFRHandle(TESObjectREFR* apRef)
    {
        if (apRef && apRef->handleRefObject.QRefCount() == 0)
            uiHandle = DAT_1438cce04;
        else
            FUN_14000a8a0(this, apRef);
    }
    unsigned int uiHandle;
};

// NiPointer<TESObjectREFR>
class TESObjectREFRPtr
{
public:
    TESObjectREFRPtr() : m_pObject(0) {}
    ~TESObjectREFRPtr()
    {
        if (m_pObject)
            m_pObject->handleRefObject.DecRefCount();
    }
    TESObjectREFRPtr& operator=(TESObjectREFR* apObject)
    {
        TESObjectREFR* pPrevious = m_pObject;
        if (pPrevious != apObject)
        {
            if (apObject)
                apObject->handleRefObject.IncRefCount();
            m_pObject = apObject;
            if (pPrevious)
                pPrevious->handleRefObject.DecRefCount();
        }
        return *this;
    }
    operator TESObjectREFR*() const { return m_pObject; }
    TESObjectREFR* operator->() const { return m_pObject; }

    TESObjectREFR* m_pObject;
};

bool FUN_14000ac90(const TESObjectREFRHandle& arHandle, TESObjectREFR*& arpRef);

struct HandleEntry
{
    unsigned int bits;
    BSHandleRefObject* object;
};

extern HandleEntry DAT_1438cd030[];

// @f4-second-body 0x14000ac90
inline bool FUN_14000ac90(const TESObjectREFRHandle& arHandle, TESObjectREFRPtr& arSmartPointer)
{
    unsigned int bits = arHandle.uiHandle;
    if (bits)
    {
        unsigned int index = bits & 0x1fffff;
        unsigned int age = bits & 0x3e00000;
        HandleEntry& entry = DAT_1438cd030[index];
        // Q14: the handle object sits at +0x20 of the reference
        BSHandleRefObject* pObject = entry.object;
        arSmartPointer = pObject ? reinterpret_cast<TESObjectREFR*>(reinterpret_cast<char*>(pObject) - 0x20) : 0;
        unsigned int entryBits = entry.bits;
        if (!(entryBits & 0x4000000) || (entryBits & 0x3e00000) != age || arSmartPointer->handleRefObject.QHandleIndex() != index)
            arSmartPointer = 0;
    }
    else
    {
        arSmartPointer = 0;
    }
    return arSmartPointer != 0;
}

TESForm* FUN_140152c90(unsigned int auiFormID);

class BSPathingLocation
{
public:
    ~BSPathingLocation();
    float x;   // 0x0
    float y;
    float z;
    unsigned int unk0c;
    const void* pNavMesh;   // 0x10
    const void* pNavMeshes;   // 0x18
    void* spCell;   // 0x20
    unsigned short usTriangle;   // 0x28
    unsigned char uiFlags;   // 0x2a
    unsigned char uiClientData;   // 0x2b
    unsigned int unk2c;
};

struct TeleportPathEntry
{
    bool bValid;
    unsigned char unk01;
    unsigned short unk02;
    unsigned int unk04;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
};

struct TeleportPathDoor
{
    TESObjectREFR* pDoor;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
};

class TeleportPath
{
public:
    TeleportPath();
    ~TeleportPath();

    BSTArray<TeleportPathEntry, BSTArrayHeapAllocator> PathA;   // 0x0
    BSTArray<TeleportPathDoor, BSTArrayHeapAllocator> DoorA;   // 0x18
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
};

class BSPathingLockData
{
public:
    virtual ~BSPathingLockData();
};

class PathingLockData : public BSPathingLockData
{
public:
    PathingLockData(const unsigned int* apActorHandle, bool abLockDoors);
    virtual ~PathingLockData();
    unsigned __int64 unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040;
};

namespace BSPathing
{
    enum TELEPORT_DOOR_PATH_RESTRICTION
    {
        TDPR_NONE = 0
    };
    enum DOOR_LOCK_DISPOSITION
    {
        DLD_DEFAULT = 0
    };
}

class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const TESObjectREFR* apRef);
    bool BuildTeleportDoorPath(const BSPathingLocation& arStart, const BSPathingLocation& arEnd, TeleportPath* apPath,
                               BSPathing::TELEPORT_DOOR_PATH_RESTRICTION aeRestriction, float afMaxDistance, BSPathingLockData* apLockData,
                               BSPathing::DOOR_LOCK_DISPOSITION aeDisposition);
};

class PipboyObject;

struct PipboyObjectEntry
{
    unsigned __int64 key;
    const PipboyObject* value;
    PipboyObjectEntry* next;
};

// The object table's scatter-table walk (the engine's inline iterator).
class PipboyObjectTable
{
public:
    class iterator
    {
    public:
        iterator(PipboyObjectEntry* apFirst, PipboyObjectEntry* apLast) : pCurrent(apFirst), pEnd(apLast) {}
        iterator& operator++()
        {
            do
                ++pCurrent;
            while (pCurrent < pEnd && !pCurrent->next);
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        PipboyObjectEntry* operator->() const { return pCurrent; }

        PipboyObjectEntry* pCurrent;
        PipboyObjectEntry* pEnd;
    };

    static bool IsEmpty(const PipboyObjectEntry* apEntry, const PipboyObjectEntry* apLast) { return apEntry < apLast && !apEntry->next; }
    template <class F>
    void ForEach(F& arFunctor)
    {
        iterator it = begin();
        iterator last = end();
        for (int result = 1; it != last && result == 1; ++it)
            result = arFunctor(it->key, it->value);
    }
    template <class F>
    void ForEachV(F aFunctor)
    {
        iterator it = begin();
        iterator last = end();
        for (int result = 1; it != last && result == 1; ++it)
            result = aFunctor(it->key, it->value);
    }
    static iterator BeginR(PipboyObjectTable* __restrict apTable)
    {
        iterator it(0, 0);
        if (apTable->entries)
        {
            it.pCurrent = apTable->entries;
            it.pEnd = apTable->entries + apTable->capacity;
            while (IsEmpty(it.pCurrent, it.pEnd))
                ++it.pCurrent;
        }
        return it;
    }
    static iterator EndR(PipboyObjectTable* __restrict apTable)
    {
        if (apTable->entries)
            return iterator(apTable->entries + apTable->capacity, apTable->entries + apTable->capacity);
        return iterator(0, 0);
    }
    iterator begin()
    {
        iterator it(0, 0);
        if (entries)
        {
            it.pCurrent = entries;
            it.pEnd = entries + capacity;
            while (IsEmpty(it.pCurrent, it.pEnd))
                ++it.pCurrent;
        }
        return it;
    }
    iterator end()
    {
        if (entries)
            return iterator(entries + capacity, entries + capacity);
        return iterator(0, 0);
    }

    unsigned __int64 unk00;
    unsigned int unk08;
    unsigned int capacity;   // 0xc
    unsigned int free;   // 0x10
    unsigned int good;   // 0x14
    void* sentinel;   // 0x18
    void* allocator;   // 0x20
    PipboyObjectEntry* entries;   // 0x28
};

class PipboyDataManager
{
public:
    unsigned __int64 unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    unsigned __int64 unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    unsigned __int64 unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    unsigned __int64 unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
    unsigned __int64 unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    unsigned __int64 unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    unsigned __int64 unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8;
    unsigned __int64 unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8;
    unsigned __int64 unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    unsigned __int64 unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    unsigned __int64 unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8;
    unsigned __int64 unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8;
    unsigned __int64 unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    unsigned __int64 unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    unsigned __int64 unk380, unk388, unk390, unk398, unk3a0, unk3a8, unk3b0, unk3b8;
    unsigned __int64 unk3c0, unk3c8, unk3d0, unk3d8, unk3e0, unk3e8, unk3f0, unk3f8;
    unsigned __int64 unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    unsigned __int64 unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    unsigned __int64 unk480, unk488, unk490, unk498, unk4a0, unk4a8, unk4b0, unk4b8;
    unsigned __int64 unk4c0, unk4c8, unk4d0, unk4d8, unk4e0, unk4e8, unk4f0, unk4f8;
    unsigned __int64 unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    unsigned __int64 unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    unsigned __int64 unk580, unk588, unk590, unk598, unk5a0, unk5a8, unk5b0, unk5b8;
    unsigned __int64 unk5c0, unk5c8, unk5d0, unk5d8, unk5e0, unk5e8, unk5f0, unk5f8;
    unsigned __int64 unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    unsigned __int64 unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    unsigned __int64 unk680, unk688, unk690, unk698, unk6a0, unk6a8, unk6b0, unk6b8;
    unsigned __int64 unk6c0, unk6c8, unk6d0, unk6d8, unk6e0, unk6e8, unk6f0, unk6f8;
    unsigned __int64 unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    unsigned __int64 unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    unsigned __int64 unk780, unk788, unk790, unk798, unk7a0, unk7a8, unk7b0, unk7b8;
    unsigned __int64 unk7c0, unk7c8, unk7d0, unk7d8, unk7e0, unk7e8, unk7f0, unk7f8;
    unsigned __int64 unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    unsigned __int64 unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    unsigned __int64 unk880, unk888, unk890, unk898, unk8a0, unk8a8, unk8b0, unk8b8;
    unsigned __int64 unk8c0, unk8c8, unk8d0, unk8d8;
    PipboyObjectTable ObjectTable;   // 0x8e0
};

// Q14: stand-ins for the two lambdas (their captures by reference; the call bodies are the game's own).
struct AddTravelLocationMarker
{
    int operator()(unsigned __int64 key, const PipboyObject* value) { return FUN_140b89530(key, value); }
    int FUN_140b89530(unsigned __int64 key, const PipboyObject* value);

    Movie** papMovie;
    Value* psfTravelLocationMarker;
    BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator>* punmolestedLinkedWorkshopLocs;
    Value* parMarkerArray;
};

struct UnlinkWorkshopLocation
{
    int operator()(unsigned __int64 key, const PipboyObject* value) { return FUN_140b89950(key, value); }
    int FUN_140b89950(unsigned __int64 key, const PipboyObject* value);

    TeleportPath* pretPath;
    int* pmarkerArrayIndex;
    BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator>* punmolestedLinkedWorkshopLocs;
    unsigned int* pindex;
    Value* parMarkerArray;
    unsigned int* puiRemoved;
};

class PipboySubMenu
{
public:
    unsigned __int64 unk00, unk08, unk10;
};

class PipboyMapMenu : public PipboySubMenu
{
public:
    void UpdateTravelLocationMarkers(Value& arMarkerArray, Movie* apMovie);
};

extern TESForm* DAT_1458e01e0;
extern PipboyDataManager* DAT_1458d0af0;
extern unsigned int DAT_145aa4390;
extern Pathing* DAT_1458cd038;
extern "C" const char DAT_142d224c8[];

// Q14: the checked keyword cast of the default-object form (form type 4)
static inline BGSKeyword* AsKeyword(TESForm* apForm)
{
    return apForm && apForm->GetFormType() == 4 ? static_cast<BGSKeyword*>(apForm) : 0;
}

// Q14: the two world-space walks keep their top-tested form through these tests
static inline bool NotSame(const TESWorldSpace* apWorld, const TESWorldSpace* apOther, bool& abSame)
{
    return apWorld && !(abSame = apWorld == apOther);
}

// src: PC_PDB_2019 0x140b86720
void PipboyMapMenu::UpdateTravelLocationMarkers(Value& arMarkerArray, Movie* apMovie)
{
    BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator> unmolestedLinkedWorkshopLocs;
    BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator> linkedWorkshopLocs;
    Value sfTravelLocationMarker;
    BGSLocation::GetLinkedLocations(*AsKeyword(DAT_1458e01e0), unmolestedLinkedWorkshopLocs);
    BGSLocation::GetLinkedLocations(*AsKeyword(DAT_1458e01e0), linkedWorkshopLocs);
    {
        // Q14: restrict lets the table read move ahead of the functor stores
        PipboyDataManager* __restrict pManager = DAT_1458d0af0;
        AddTravelLocationMarker addMarker = { &apMovie, &sfTravelLocationMarker, &unmolestedLinkedWorkshopLocs, &arMarkerArray };
        PipboyObjectTable::iterator it = pManager->ObjectTable.begin();
        PipboyObjectTable::iterator last = pManager->ObjectTable.end();
        for (int result = 1; it != last && result == 1; ++it)
            result = addMarker(it->key, it->value);
    }

    for (unsigned int index = 0; index < unmolestedLinkedWorkshopLocs.GetSize(); ++index)
    {
        unsigned int locUnlinked;
        unsigned int locLinked;
        if (unmolestedLinkedWorkshopLocs[index].first >= arMarkerArray.GetArraySize() &&
            unmolestedLinkedWorkshopLocs[index].second < arMarkerArray.GetArraySize())
        {
            locUnlinked = unmolestedLinkedWorkshopLocs[index].first;
            locLinked = linkedWorkshopLocs[index].second;
        }
        else if (unmolestedLinkedWorkshopLocs[index].second >= arMarkerArray.GetArraySize() &&
                 unmolestedLinkedWorkshopLocs[index].first < arMarkerArray.GetArraySize())
        {
            locUnlinked = unmolestedLinkedWorkshopLocs[index].second;
            locLinked = linkedWorkshopLocs[index].first;
        }
        else
        {
            locUnlinked = 0;
            locLinked = 0;
        }

        if (locUnlinked && locLinked)
        {
            BGSLocation* pLinked = static_cast<BGSLocation*>(FUN_140152c90(locLinked));
            BGSLocation* pUnlinked = static_cast<BGSLocation*>(FUN_140152c90(locUnlinked));
            TESObjectREFRHandle linkedHandle(pLinked->worldLocMarker);
            TESObjectREFRPtr spLinkedMarker;
            FUN_14000ac90(linkedHandle, spLinkedMarker);
            TESObjectREFRHandle unlinkedHandle(pUnlinked->worldLocMarker);
            TESObjectREFRPtr spUnlinkedMarker;
            FUN_14000ac90(unlinkedHandle, spUnlinkedMarker);
            // Q14: the linked marker is tested through the smart pointer, the unlinked one through a local copy
            if (spLinkedMarker)
            {
                TESObjectREFR* pUnlinkedMarker = spUnlinkedMarker;
                if (pUnlinkedMarker)
                {
                unsigned int playerHandle = DAT_145aa4390;
                PathingLockData playerLockData(&playerHandle, true);
                TeleportPath retPath;
                Pathing* pPathing = DAT_1458cd038;
                pPathing->BuildTeleportDoorPath(pPathing->MakePathingLocation(spLinkedMarker),
                                                pPathing->MakePathingLocation(pUnlinkedMarker), &retPath, BSPathing::TDPR_NONE, 0.0f,
                                                &playerLockData, BSPathing::DLD_DEFAULT);

                bool bFound = false;
                bool bSameWorld = false;
                int markerArrayIndex = 0x7fffffff;
                for (int i = (int)retPath.PathA.GetSize() - 1; !bFound && i >= 0; --i)
                {
                    if (retPath.PathA[i].bValid && (unsigned int)i < retPath.DoorA.GetSize())
                    {
                        TESObjectREFRHandle doorHandle(retPath.DoorA[i].pDoor);
                        TESObjectREFRPtr door;
                        FUN_14000ac90(doorHandle, door);
                        TESWorldSpace* pWorld = spLinkedMarker->GetWorldspace();
                        while (door && !bSameWorld && pWorld)
                        {
                            for (TESWorldSpace* pDoorWorld = door->GetWorldspace(); NotSame(pDoorWorld, pWorld, bSameWorld); pDoorWorld = pDoorWorld->GetParentWorldSimple()) { }
                            pWorld = pWorld->GetParentWorldSimple();
                        }
                        if (bSameWorld)
                        {
                            markerArrayIndex = i;
                            bFound = true;
                        }
                    }
                }

                if (bSameWorld)
                {
                    unsigned int uiRemoved = 0;
                    // Q14: restrict lets the table read move ahead of the functor stores
                    PipboyDataManager* __restrict pManager = DAT_1458d0af0;
                    UnlinkWorkshopLocation unlink = { &retPath, &markerArrayIndex, &unmolestedLinkedWorkshopLocs, &index, &arMarkerArray, &uiRemoved };
                    PipboyObjectTable::iterator it = pManager->ObjectTable.begin();
                    PipboyObjectTable::iterator last = pManager->ObjectTable.end();
                    for (int result = 1; it != last && result == 1; ++it)
                        result = unlink(it->key, it->value);
                }
                }
            }
        }

        if (unmolestedLinkedWorkshopLocs[index].first < arMarkerArray.GetArraySize() &&
            unmolestedLinkedWorkshopLocs[index].second < arMarkerArray.GetArraySize())
        {
            Value markerObj;
            Value linkedLocArray;
            arMarkerArray.GetElement(unmolestedLinkedWorkshopLocs[index].first, &markerObj);
            if (!markerObj.GetMember(DAT_142d224c8, &linkedLocArray))
            {
                apMovie->CreateArray(&linkedLocArray);
                markerObj.SetMember(DAT_142d224c8, linkedLocArray);
            }
            linkedLocArray.PushBack(Value(unmolestedLinkedWorkshopLocs[index].second));
        }
    }
}
}   // namespace f4m_140b86720
