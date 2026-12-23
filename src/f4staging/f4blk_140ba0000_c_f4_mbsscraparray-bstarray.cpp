// src/f4staging/f4blk_140ba0000_c_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <new>

// @f4 0x140bacd80
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140bacd80 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class BSFixedStringCS : public BSFixedString {
public:
    explicit BSFixedStringCS(const char* text);
};

namespace Scaleform {
namespace GFx {
class Value {
public:
    class ObjectInterface {
    public:
        bool GetMember(void*, const char*, Value*, bool) const;
        bool RemoveElements(void*, unsigned, int);
        bool SetMember(void*, const char*, const Value&, bool);
        bool Invoke(void*, Value*, const char*, const Value*, uint64_t, bool);
        void ObjectRelease(Value*, void*);
    };

    enum ValueType {
        Undefined = 0, Null = 1, UInt = 4, Number = 5, Array = 9,
        DisplayObject = 10, Managed = 0x40, TypeMask = 0x8f
    };

    Value() : pObjectInterface(nullptr), Type(Undefined) {}
    explicit Value(unsigned value) : pObjectInterface(nullptr), Type(UInt) {
        mValue.UIValue = value;
    }
    ~Value() {
        ReleaseManaged();
        Type = Undefined;
    }

    unsigned GetType() const { return Type & TypeMask; }
    bool IsDisplayObject() const { return GetType() == DisplayObject; }
    bool IsManaged() const { return (Type & Managed) != 0; }
    bool GetMember(const char* key, Value* value) const {
        return pObjectInterface->GetMember(mValue.pData, key, value, IsDisplayObject());
    }
    void SetMember(const char* key, const Value& value) {
        pObjectInterface->SetMember(mValue.pData, key, value, IsDisplayObject());
    }
    void Invoke(const char* method) {
        pObjectInterface->Invoke(mValue.pData, nullptr, method, nullptr, 0, IsDisplayObject());
    }
    void SetNumber(double value) {
        ReleaseManaged();
        Type = Number;
        mValue.NValue = value;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union {
        void* pData;
        unsigned UIValue;
        double NValue;
    } mValue;
    uint64_t DataAux;

private:
    void ReleaseManaged() {
        if (IsManaged()) {
            pObjectInterface->ObjectRelease(this, mValue.pData);
            pObjectInterface = nullptr;
        }
    }
};

class Movie {
public:
    void CreateArray(Value*);
};
}
}

template <class T>
struct BSTArrayConstIterator {
    explicit BSTArrayConstIterator(const T* current) : pCurrent(current) {}
    ~BSTArrayConstIterator() {}
    bool operator!=(const BSTArrayConstIterator& other) const { return pCurrent != other.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++() {
        ++pCurrent;
        return *this;
    }

    const T* pCurrent;
};

template <class T>
struct BSTArrayIterator : BSTArrayConstIterator<T> {
    explicit BSTArrayIterator(T* current) : BSTArrayConstIterator<T>(current) {}
    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayConstIterator<T> const_iterator;
    typedef BSTArrayIterator<T> iterator;

    BSTArray() {}
    ~BSTArray() {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }

    T& operator[](unsigned index) { return static_cast<T*>(this->data)[index]; }
    const T& operator[](unsigned index) const { return static_cast<const T*>(this->data)[index]; }
    iterator begin() { return iterator(FirstElement()); }
    iterator end() { return iterator(PastLastElement()); }
    const_iterator begin() const { return const_iterator(FirstElement()); }
    const_iterator end() const { return const_iterator(PastLastElement()); }

private:
    T* FirstElement() const {
        T* first = nullptr;
        if (size)
            first = static_cast<T*>(this->data);
        return first;
    }
    T* PastLastElement() const {
        T* last;
        if (!size)
            last = nullptr;
        else
            last = static_cast<T*>(this->data) + size;
        return last;
    }

public:
    __forceinline T* AppendUninitialized() {
        unsigned index;
        {
            BSTArrayAllocatorFunctor<Allocator> allocator(this);
            index = AddUninitialized(allocator, this->capacity, sizeof(T));
        }
        return &(*this)[index];
    }

    __forceinline T* InsertAt(unsigned index) {
        bool inserted;
        {
            BSTArrayAllocatorFunctor<Allocator> allocator(this);
            inserted = InsertUninitialized(allocator, this->data, this->capacity, index, sizeof(T));
        }
        return inserted ? &(*this)[index] : nullptr;
    }
};

struct ResistValue {
    ResistValue(unsigned type, float amount) : First(type), Second(amount) {}
    unsigned CompareDamageSet() const {
        if (First > 0)
            return 1;
        return 0;
    }
    unsigned First;
    float Second;
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

typedef BSScrapArray<ResistValue> ResistArray;

static __forceinline ResistValue* InsertDamagePosition(ResistArray& values, unsigned type)
{
    unsigned found = UINT32_MAX;
    if (!values.size) {
        found = 0;
    } else {
        int lower = 0;
        int upper = values.size - 1;
        while (lower <= upper && found == UINT32_MAX) {
            int middle = lower + ((upper - lower) >> 1);
            unsigned current = values[static_cast<unsigned>(middle)].First;
            if (type <= current) {
                if (current > type)
                    upper = middle - 1;
                else
                    found = static_cast<unsigned>(middle);
            } else {
                lower = middle + 1;
            }
        }
        if (found == UINT32_MAX) {
            found = static_cast<unsigned>(lower);
            if (lower == -1)
                return nullptr;
        }
    }
    return values.InsertAt(found);
}

class ActorValueInfo : public TESForm {
public:
    bool IsHidden() const { return (uFlags & 2) != 0; }

    unsigned char actorValueData[0x14c];
    unsigned uFlags;
    unsigned eAVType;
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo*);
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        const long remaining = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if ((remaining & 0x3ff) == 0)
            DeleteThis();
    }
};

class ExtraDataList {
public:
    TBO_InstanceData* GetInstanceData() const;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    const ExtraDataList& GetExtraList() const { return *spExtraList; }

    unsigned char referenceInterfaces[0x28];
    ActorValueOwner actorValueOwner;
    unsigned char referenceData[0xa0];
    ExtraDataList* spExtraList;
    float GetCarryWeight();
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {};
template <class T, class Handle> class BSPointerHandle {
public:
    unsigned value;
    ~BSPointerHandle() {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RobotHandle;
struct RobotPointer;
bool FUN_14000ac90(const RobotHandle&, RobotPointer&);

struct RobotPointer {
    explicit RobotPointer(const RobotHandle& handle) : pointer(nullptr) {
        FUN_14000ac90(handle, *this);
    }
    ~RobotPointer() {
        if (pointer)
            pointer->BSHandleRefObject::DecRefCount();
    }
    TESObjectREFR* operator->() const { return pointer; }
    TESObjectREFR* pointer;
};

namespace BuildABot {
    RobotHandle QBuildRobot();
    bool QModPreviewQueued();
}

namespace InventoryUserUIUtils {
    unsigned GetNumDamagePositions();
}

namespace IUUIIUtils {
    void AddItemCardInfoEntry(Scaleform::GFx::Value&, Scaleform::GFx::Value&,
                              const BSFixedStringCS&, Scaleform::GFx::Value&, float, float, float);
}

class TESBoundObject : public TESForm {};

struct RobotInstanceData {
    BSTArray<TESBoundObject*>* GetForcedInventory() const { return pForcedInventory; }

    unsigned char instanceHeader[0x10];
    BSTArray<TESBoundObject*>* pForcedInventory;
};

class TESObjectWEAP;
struct WeaponCount {
    TESObjectWEAP* First;
    unsigned Second;
};

typedef BSTArray<WeaponCount> WeaponArray;

struct CollectWeapons {
    WeaponArray (*weapons)[2];
    unsigned* compareIdx;
    unsigned* weaponCount;
    ResistArray (*damageValuesPerType)[2];
};

struct CollectResistance {
    RobotPointer* sprobot;
    ResistArray* compareResistInfo;
};

int FUN_140bb05d0(const CollectWeapons*, TESForm*);
int FUN_140bb0960(const CollectResistance*, ActorValueInfo*);

class TESDataHandler {
public:
    unsigned char precedingFormArrays[0x998];
    BSTArray<ActorValueInfo*> actorValues;
};

class ActorValue {
public:
    unsigned char precedingActorValues[0xd8];
    ActorValueInfo* pCARRY_WEIGHT;
};

template <class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};

extern unsigned DAT_145a687d0;
extern bool DAT_1437599b1;
extern const RobotInstanceData* DAT_145a5f908;
extern TESDataHandler* DAT_1458cf080;
extern float DAT_145a5f8c8;
extern float DAT_145a5f8cc;
extern BSFixedStringCS DAT_145a687d8;
extern const char* DAT_1437312b8;
extern BSFixedStringCS DAT_145a69410;
extern BSFixedStringCS DAT_145a69430;
extern BSFixedStringCS DAT_145a69420;
extern BSFixedStringCS DAT_145a693c0;
extern const char DAT_142d1bc98[];
extern const char DAT_142d1bca0[];

const char* FUN_141b41fe0(const BSFixedString*);
void FUN_142bcfe00();
int FUN_142936bcc(void (*)());

class RobotModMenu {
protected:
    void onUpdateItemCard();

    unsigned char menuInterfaces[0x20];
    Scaleform::GFx::Value MenuObj;
    Scaleform::GFx::Movie* pUIMovie;
    unsigned char examineMenuData[0x480];
    Scaleform::GFx::Value ItemInfoList;
    unsigned char robotMenuData[0x360];
    BSTArray<ResistValue> CachedResistInfo;
};

// src: PC_PDB_2019 0x140bacd80
void RobotModMenu::onUpdateItemCard()
{
    using Scaleform::GFx::Value;
    using InventoryUserUIUtils::GetNumDamagePositions;
    using IUUIIUtils::AddItemCardInfoEntry;

    RobotPointer sprobot(BuildABot::QBuildRobot());
    const unsigned actorReferenceForm = 0x41;
    TESObjectREFR* robot = sprobot.pointer->cFormType == actorReferenceForm ? sprobot.pointer : nullptr;

    if (!(DAT_145a687d0 & 1))
        DAT_145a687d0 |= 1;

    if (BuildABot::QModPreviewQueued() || ItemInfoList.GetType() == Value::Undefined) {
        DAT_1437599b1 = true;
    } else {
        Value infoObj;
        Value entryVal;
        Value newEntryParam;
        ItemInfoList.GetMember(DAT_142d1bc98, &infoObj);
        if (infoObj.GetType() == Value::Array)
            infoObj.pObjectInterface->RemoveElements(infoObj.mValue.pData, 0, -1);
        else
            pUIMovie->CreateArray(&infoObj);

        if (infoObj.GetType() != Value::Null) {
            const RobotInstanceData* currentData[2];
            const RobotInstanceData* installed =
                reinterpret_cast<const RobotInstanceData*>(sprobot->GetExtraList().GetInstanceData());
            currentData[1] = DAT_145a5f908;
            currentData[0] = installed;
            WeaponArray weapons[2];
            ResistArray damageValuesPerType[2];
            ResistArray compareResistInfo;

            for (unsigned set = 0; set < 2; ++set) {
                ResistArray& damage = damageValuesPerType[set];
                if (GetNumDamagePositions() + 1 != 0) {
                    unsigned type = 1;
                    do {
                        if (type - 1 < GetNumDamagePositions()) {
                            if (ResistValue* value = InsertDamagePosition(damage, type))
                                new (value) ResistValue(type, 0.0f);
                        } else {
                            if (ResistValue* value = damage.AppendUninitialized())
                                new (value) ResistValue(1, 0.0f);
                        }
                        ++type;
                    } while (type - 1 < GetNumDamagePositions() + 1);
                }
            }

            if (GetNumDamagePositions() != 0) {
                unsigned type = 1;
                do {
                    if (ResistValue* value = InsertDamagePosition(compareResistInfo, type))
                        new (value) ResistValue(type, 0.0f);
                    ++type;
                } while (type - 1 < GetNumDamagePositions());
            }

            for (unsigned compareIdx = 0; compareIdx < 2; ++compareIdx) {
                unsigned weaponCount;
                if (currentData[compareIdx]) {
                    weaponCount = 0;
                    if (BSTArray<TESBoundObject*>* inventory = currentData[compareIdx]->GetForcedInventory()) {
                        const CollectWeapons collect = {&weapons, &compareIdx, &weaponCount, &damageValuesPerType};
                        for (TESBoundObject* item : *inventory)
                            if (FUN_140bb05d0(&collect, item) != 1)
                                break;
                    }
                }
            }

            const CollectResistance collect = {&sprobot, &compareResistInfo};
            const unsigned resistanceValueType = 4;
            for (ActorValueInfo* actorValue : DAT_1458cf080->actorValues) {
                if (actorValue && actorValue->eAVType == resistanceValueType && !actorValue->IsHidden())
                    if (!FUN_140bb0960(&collect, actorValue))
                        break;
            }

            // Q14: Keep buffer selection separate from iterator construction.
            float damageTotal = 0.0f;
            float comparisonDamage = 0.0f;
            ResistValue* damageBuffer = static_cast<ResistValue*>(damageValuesPerType[0].QBuffer());
            const unsigned damageCount = damageValuesPerType[0].size;
            {
                ResistValue* damageStart = damageBuffer;
                if (!damageCount)
                    damageStart = nullptr;
                ResistArray::iterator damage(damageStart);
                const ResistArray::iterator end = damageValuesPerType[0].end();
                for (; damage != end; ++damage)
                    damageTotal += (*damage).Second;
            }
            for (const ResistValue& damage : damageValuesPerType[currentData[1] != nullptr])
                comparisonDamage += damage.Second;

            for (unsigned index = 0; index < damageValuesPerType[0].size; ++index) {
                const bool sameWeapon = weapons[0].size > 0 && weapons[1].size > 0 &&
                    weapons[0][0].First == weapons[1][0].First;
                if (index == 0 && !sameWeapon) {
                    const unsigned damageSet = damageValuesPerType[0][0].CompareDamageSet();
                    ResistArray& damage = damageValuesPerType[damageSet];
                    const unsigned firstType = damage[0].First;
                    const float firstDamage = damage[0].Second;
                    damage[0].First = damage[GetNumDamagePositions()].First;
                    damage[0].Second = damage[GetNumDamagePositions()].Second;
                    damage[GetNumDamagePositions()].First = firstType;
                    damage[GetNumDamagePositions()].Second = firstDamage;
                }
                entryVal.SetNumber(damageValuesPerType[0][index].Second);
                AddItemCardInfoEntry(infoObj, newEntryParam, DAT_145a69410, entryVal,
                                     damageValuesPerType[0][index].Second - damageValuesPerType[1][index].Second,
                                     damageTotal, comparisonDamage);
                newEntryParam.SetMember(FUN_141b41fe0(&DAT_145a693c0), Value(damageValuesPerType[0][index].First));
            }

            float cachedResistanceTotal = 0.0f;
            for (const ResistValue& resistance : CachedResistInfo)
                cachedResistanceTotal += resistance.Second;

            float resistanceTotal = 0.0f;
            const unsigned resistanceCount = compareResistInfo.size;
            ResistValue* resistanceBuffer = static_cast<ResistValue*>(compareResistInfo.QBuffer());
            if (currentData[1]) {
                ResistValue* resistanceStart = resistanceBuffer;
                if (!resistanceCount)
                    resistanceStart = nullptr;
                ResistArray::iterator resistance(resistanceStart);
                const ResistArray::iterator end = compareResistInfo.end();
                for (; resistance != end; ++resistance)
                    resistanceTotal += (*resistance).Second;
            } else {
                for (const ResistValue& resistance : CachedResistInfo)
                    resistanceTotal += resistance.Second;
            }

            ResistValue* resistanceStart = resistanceBuffer;
            if (!resistanceCount)
                resistanceStart = nullptr;
            ResistArray::iterator position(resistanceStart);
            const ResistArray::iterator end = compareResistInfo.end();
            for (; position != end; ++position) {
                const ResistValue& resistance = *position;
                const unsigned type = resistance.First;
                float difference = resistance.Second;
                for (const ResistValue& cached : CachedResistInfo)
                    if (cached.First == type)
                        difference -= cached.Second;
                entryVal.SetNumber(resistance.Second);
                AddItemCardInfoEntry(infoObj, newEntryParam, DAT_145a69430, entryVal,
                                     difference, resistanceTotal, cachedResistanceTotal);
                newEntryParam.SetMember(FUN_141b41fe0(&DAT_145a693c0), Value(type));
            }

            const float carryWeight = robot->GetCarryWeight();
            const float comparisonCarryWeight = DAT_145a5f908 ? DAT_145a5f8c8 : carryWeight;
            entryVal.SetNumber(carryWeight);
            if (!(DAT_145a687d0 & 2)) {
                DAT_145a687d0 |= 2;
                new (&DAT_145a687d8) BSFixedStringCS(DAT_1437312b8);
                FUN_142936bcc(FUN_142bcfe00);
            }
            AddItemCardInfoEntry(infoObj, newEntryParam, DAT_145a687d8, entryVal,
                                 carryWeight - comparisonCarryWeight, carryWeight, comparisonCarryWeight);

            const ActorValueInfo* carryWeightValue = BSTSingletonImplicit<ActorValue>::QInstance().pCARRY_WEIGHT;
            const float maxCarryWeight = robot->actorValueOwner.GetActorValue(carryWeightValue);
            const float comparisonMaxCarryWeight = DAT_145a5f908 ? DAT_145a5f8cc : maxCarryWeight;
            entryVal.SetNumber(maxCarryWeight);
            AddItemCardInfoEntry(infoObj, newEntryParam, DAT_145a69420, entryVal,
                                 maxCarryWeight - comparisonMaxCarryWeight, maxCarryWeight, comparisonMaxCarryWeight);
        }

        MenuObj.Invoke(DAT_142d1bca0);
    }
}
}   // namespace f4m_140bacd80
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
