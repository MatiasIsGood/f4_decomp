// src/f4staging/f4blk_140a80000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x140a81010
namespace f4m_140a81010 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140a80a80(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void FUN_140a81010(BSTEventSink* sink);
};

void BSTEventSource::FUN_140a81010(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            FUN_140a80a80(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a81010

// @f4 0x140a811b0
namespace f4m_140a811b0 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140a7a6c0(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void FUN_140a811b0(BSTEventSink* sink);
};

void BSTEventSource::FUN_140a811b0(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            FUN_140a7a6c0(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a811b0

// @f4 0x140a81350
namespace f4m_140a81350 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140a80ae0(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void FUN_140a81350(BSTEventSink* sink);
};

void BSTEventSource::FUN_140a81350(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            FUN_140a80ae0(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a81350

// @f4 0x140a816a0
namespace f4m_140a816a0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140a816a0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a816a0

// @f4 0x140a816f0
namespace f4m_140a816f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a816f0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140a816f0

// @f4 0x140a81770
namespace f4m_140a81770 {
// Scaleform::GFx::Value  // src: PDB 1.10.155
struct GFxValue
{
    void* pObjectInterface; // +0
    uint32_t Type;          // +8
    uint32_t pad;           // +0xc
    void* value;            // +0x10
};

// The singleton that holds the player's ActorValue table.  // src: PDB 1.10.155
struct ActorValueSingleton
{
    char pad[0xd8];
    void* pHEALTH; // +0xd8
};

// BSTArray<BSGFxShaderFXTarget*,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct ShaderFXArray
{
    BSTArrayHeapAllocator allocator; // +0
    BSTArrayBase base;               // +0x10
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct AllocFunctor
{
    const void* vftable; // +0
    void* owner;         // +8
};

// BSGFxShaderFXTarget  // src: PDB 1.10.155
struct ShaderTarget
{
    void* vftable;   // +0
    GFxValue object; // +8
    char rest[0xb0 - 0x20];
};

// The value returned by GetMember shares its stack slot with the allocator functor.
union ScratchValue
{
    GFxValue value;
    AllocFunctor functor;
};

// HUDPlayerHealthMeter  // src: PDB 1.10.155
struct HUDPlayerHealthMeter
{
    const void* displayVftable;    // +0x000
    GFxValue flashObject;          // +0x008
    char pad0[0x050 - 0x020];
    const void* sinkVftable;       // +0x050
    char pad1[0x090 - 0x058];
    ShaderFXArray shaderFXObjects; // +0x090
    char pad2[0x328 - 0x0a8];
    int eHUDMeterType;             // +0x328
    char pad3[0x408 - 0x32c];
    ShaderTarget radsBar;          // +0x408
    char showingWideSubtitle[0x18];  // +0x4b8
    char radsPercentOfLethal[0x18];  // +0x4d0

    HUDPlayerHealthMeter(const GFxValue* arFlashObject, const char* apMemberName); // src: PDB 1.10.155
};

extern "C" {
extern const unsigned char DAT_142c4a948[]; // allocator functor vftable
extern const char DAT_142d157c0[];          // "Percent"
extern const unsigned char DAT_142d18018[]; // display object vftable
extern const unsigned char DAT_142d180a0[]; // event sink vftable
extern const char DAT_142d180b0[];          // "RadsBar_mc"
extern const char DAT_142d180bc[];          // "$HP"

ActorValueSingleton* FUN_14006b1f0();
void FUN_140a04740(void*);
void FUN_140a0db00(HUDPlayerHealthMeter*, void*, const GFxValue*, const char*, const void*);
void FUN_140a4e550(HUDPlayerHealthMeter*, const char*, bool);
void* FUN_140a4f520();
void FUN_140a824e0(void*);
uint32_t FUN_141b10d80(BSTArrayBase*, const AllocFunctor*, uint32_t, uint32_t);
void FUN_1420b9c80(void*, GFxValue*, void*);
GFxValue* FUN_1420f0dc0(void*, GFxValue*, const char*);
void FUN_1420f1280(void*, const char*, double);
void FUN_1420f1770(void*, GFxValue*);
}

// src: PDB 1.10.155
HUDPlayerHealthMeter::HUDPlayerHealthMeter(const GFxValue* arFlashObject, const char* apMemberName)
{
    ActorValueSingleton* singleton = FUN_14006b1f0();
    void* pHEALTH = singleton->pHEALTH;
    const void* initParams = FUN_140a4f520();
    FUN_140a0db00(this, pHEALTH, arFlashObject, apMemberName, initParams);

    displayVftable = DAT_142d18018;
    sinkVftable = DAT_142d180a0;

    ShaderTarget* radsTarget = &radsBar;
    ScratchValue scratch;
    GFxValue* radsMember = FUN_1420f0dc0(&flashObject, &scratch.value, DAT_142d180b0);
    FUN_1420f1770(radsTarget, radsMember);
    uint32_t valueType = scratch.value.Type;
    if ((unsigned char)(valueType >> 6) & 1)
        FUN_1420b9c80(scratch.value.pObjectInterface, &scratch.value, scratch.value.value);

    FUN_140a04740(showingWideSubtitle);
    FUN_140a824e0(radsPercentOfLethal);
    FUN_140a4e550(this, DAT_142d180bc, false);

    eHUDMeterType = 4;
    FUN_1420f1280(&this->radsBar.object, DAT_142d157c0, 0.0);

    ShaderFXArray* array = &shaderFXObjects;
    uint32_t allocSize = array->allocator.capacity;
    scratch.functor.vftable = DAT_142c4a948;
    scratch.functor.owner = array;
    uint32_t index = FUN_141b10d80(&array->base, &scratch.functor, allocSize, 8u);
    ShaderTarget** buffer = (ShaderTarget**)array->allocator.data;
    ShaderTarget** slot = &buffer[index];
    HUDPlayerHealthMeter* result = this;
    if (slot != nullptr)
        *slot = radsTarget;
    (void)result;
}
}   // namespace f4m_140a81770

// @f4 0x140a818c0
namespace f4m_140a818c0 {
void FUN_140a4e700(void*);
void FUN_140a81ac0(void*);

void FUN_140a818c0(void* apArg1)
{
    FUN_140a81ac0(apArg1);
    FUN_140a4e700(apArg1);
}
}   // namespace f4m_140a818c0

// @f4 0x140a818f0
namespace f4m_140a818f0 {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_StringW = 7,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool FUN_1420d05e0(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetMember  // src: modding community (Buffout 4 PDB)
        bool FUN_1420a8060(void* data, const char* name, Value* value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::Invoke  // src: modding community (Buffout 4 PDB)
        bool FUN_1420b1d20(void* data, Value* result, const char* name, const Value* args, uint64_t count,
                           bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetElement  // src: modding community (Buffout 4 PDB)
        bool FUN_1420a5b50(void* data, uint32_t index, Value* value);
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: modding community (Buffout 4 PDB)
        void FUN_1420b9c30(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void FUN_1420b9c80(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsArray() const { return (Type & VTC_TypeMask) == VT_Array; }
    bool IsNull() const { return (Type & VTC_TypeMask) == VT_Null; }
    bool IsObject() const
    {
        uint32_t type = Type & VTC_TypeMask;
        return type == VT_Object || type == VT_Array || type == VT_DisplayObject || type == VT_Closure;
    }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    void SetUndefined()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    void SetNumber(double v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }

    void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->FUN_1420b9c30(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->FUN_1420b9c80(this, mValue.pData);
        pObjectInterface = 0;
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->FUN_1420d05e0(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t count)
    {
        return pObjectInterface->FUN_1420b1d20(mValue.pData, result, name, args, count, IsDisplayObject());
    }
    bool GetElement(uint32_t index, Value* value) const { return pObjectInterface->FUN_1420a5b50(mValue.pData, index, value); }
    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->FUN_1420a8060(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;  // src: reasoned (copied at +0x18)
};

}  // namespace GFx
}  // namespace Scaleform

// The HUD colors.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum HUDColorTypes {
    HUDColorTypes_0,
    HUDColorTypes_1,
    HUDColorTypes_2,
    HUDColorTypes_3,
    HUDColorTypes_4,
    HUDColorTypes_5
};

// A HUD movie clip whose color follows the HUD color setting.  src: RTTI
class BSGFxShaderFXTarget {
public:
    // BSGFxShaderFXTarget::SetToHUDColor  // src: modding community (Buffout 4 PDB)
    void FUN_1420f1d40(bool useAltColor);
    // BSGFxShaderFXTarget::CreateAndSetFiltersToHUD  // src: modding community (Buffout 4 PDB)
    void FUN_1420f1d90(HUDColorTypes color, float strength);

    uint8_t pad000[0xb0];  // src: reasoned (0xb0 bytes in the meter)
    
};

// The strength of the HUD color filter.  src: reasoned
extern const float DAT_142c48d60;

// The player's health meter.  src: RTTI
class HUDPlayerHealthMeter {
public:
    // HUDPlayerHealthMeter::SetColor  // src: modding community (Buffout 4 PDB)
    void SetColor();

    uint8_t pad000[0xf8];  // src: reasoned (the first clip starts at +0xf8)
    BSGFxShaderFXTarget bar;
    BSGFxShaderFXTarget radsBar;
    BSGFxShaderFXTarget frame;
    BSGFxShaderFXTarget* label;  // src: reasoned (+0x308)
    uint8_t pad310[0xf8];  // src: reasoned (the last clip starts at +0x408)
    BSGFxShaderFXTarget warning;
};

// Sets the HUD color filters of the meter's clips.
void HUDPlayerHealthMeter::SetColor()
{
    float strength = DAT_142c48d60;
    bar.FUN_1420f1d90(HUDColorTypes_2, strength);
    radsBar.FUN_1420f1d90(HUDColorTypes_2, strength);
    frame.FUN_1420f1d90(HUDColorTypes_2, strength);
    label->FUN_1420f1d90(HUDColorTypes_2, strength);
    warning.FUN_1420f1d90(HUDColorTypes_5, strength);
}
}   // namespace f4m_140a818f0

// @f4 0x140a81980
namespace f4m_140a81980 {
// addr: 0x140a81980
// src: public symbol name, PC_PDB_2019 0x140a81980
// HUDPlayerHealthMeter::CanBeVisible; the base visibility test is HUDComponentBase::Impl_IsVisible.

class HUDPlayerHealthMeter_140a81980
{
public:
    bool FUN_140a81980();

    char base[0x4c0];
    bool showingWideSubtitles;
    bool hasRads;
    char pad[2];
    BSSpinLock dataLock;
};

bool FUN_140a22db0(HUDPlayerHealthMeter_140a81980* self);

// Reads the subtitle state under the data lock; expanded in place in the caller.
static inline bool IsHiddenByWideSubtitles(HUDPlayerHealthMeter_140a81980* self)
{
    BSAutoLock<BSSpinLock> locker(self->dataLock);
    bool hidden = false;
    if (self->hasRads)
    {
        hidden = self->showingWideSubtitles == true;
    }
    return hidden;
}

bool HUDPlayerHealthMeter_140a81980::FUN_140a81980()
{
    return FUN_140a22db0(this) && !IsHiddenByWideSubtitles(this);
}
}   // namespace f4m_140a81980

// @f4 0x140a81a10
namespace f4m_140a81a10 {
struct HealthMeterValues_140a81a10 {
    char unknown[0xd8];
    void* values;
};

struct HUDPlayerHealthMeter {
    char unknown[0x320];
    float additionalHealthPercent;

    void FUN_140a81a10(bool forceVisible);
};

float FUN_1412c1680();
HealthMeterValues_140a81a10* FUN_14006b1f0();
float FUN_140a0da30(void* values);
void FUN_140a4e680(HUDPlayerHealthMeter* meter, bool visible);
void FUN_140a4e520(HUDPlayerHealthMeter* meter, float percent);

void HUDPlayerHealthMeter::FUN_140a81a10(bool forceVisible)
{
    float percent = FUN_1412c1680() * 100.0f;
    if (percent > 100.0f)
        percent = 100.0f;
    else if (!(percent >= 0.0f))
        percent = 0.0f;

    bool visible = forceVisible;
    if (!visible && !(percent > 0.0f))
    {
        if (!(FUN_140a0da30(FUN_14006b1f0()->values) >= 100.0f))
            visible = true;
    }
    else
        visible = true;
    FUN_140a4e680(this, visible);

    if (visible)
    {
        percent += additionalHealthPercent;
        FUN_140a4e520(this, percent > 100.0f ? 100.0f : percent);
    }
}
}   // namespace f4m_140a81a10

// @f4 0x140a81ba0
namespace f4m_140a81ba0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140a81ba0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a81ba0

// @f4 0x140a81c20
namespace f4m_140a81c20 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140a81c20(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a81c20

// @f4 0x140a81cb0
namespace f4m_140a81cb0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140a81cb0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140a81cb0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140a81cb0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140a81cb0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140a81cb0(void* context, Entry140a81cb0** item)
{
    EntryManager140a81cb0* manager = DAT_1438ccfd0;
    Entry140a81cb0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140a81cb0

// @f4 0x140a81d00
namespace f4m_140a81d00 {
// FUN_140a81d00: visitor body. Queues the visited object with the manager when its state bits
// (28-30) say state 1 or 2. Returns true to keep visiting.

struct StatefulObject
{
    unsigned char pad00[0xc];
    volatile unsigned int stateFlags;
};

struct ObjectQueue
{
    void FUN_1400041b0(StatefulObject* a_object);
};

struct ObjectManager
{
    unsigned char pad000[0x100];
    ObjectQueue queue;
};

extern ObjectManager* DAT_1438ccfd0;

inline void QueueIfPending(StatefulObject* a_object, ObjectManager* a_manager)
{
    unsigned int state = a_object->stateFlags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        a_manager->queue.FUN_1400041b0(a_object);
        state = a_object->stateFlags;
    }
}

bool FUN_140a81d00(StatefulObject** a_object)
{
    QueueIfPending(*a_object, DAT_1438ccfd0);
    return true;
}
}   // namespace f4m_140a81d00

// @f4 0x140a81d80
namespace f4m_140a81d80 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140a81d80(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a81d80

// @f4 0x140a81da0
namespace f4m_140a81da0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140a81da0(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a81da0

// @f4 0x140a81e50
namespace f4m_140a81e50 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a81e50(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a81e50

// @f4 0x140a81ea0
namespace f4m_140a81ea0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a81ea0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a81ea0

// @f4 0x140a81ef0
namespace f4m_140a81ef0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a81ef0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a81ef0

// @f4 0x140a81f40
namespace f4m_140a81f40 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a81f40(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a81f40

// @f4 0x140a81f90
namespace f4m_140a81f90 {
extern unsigned char DAT_145a65690[];
extern void* DAT_145a65618;
void* FUN_140a825a0(void*, void*);

void FUN_140a81f90(void* apArg1)
{
    if (DAT_145a65618 == 0)
    {
        DAT_145a65618 = FUN_140a825a0(DAT_145a65690, apArg1);
    }
}
}   // namespace f4m_140a81f90

// @f4 0x140a81fc0
namespace f4m_140a81fc0 {
extern unsigned char DAT_145a65620[];
extern void* DAT_145a65610;
void* FUN_140a82650(void*, void*);

void FUN_140a81fc0(void* apArg1)
{
    if (DAT_145a65610 == 0)
    {
        DAT_145a65610 = FUN_140a82650(DAT_145a65620, apArg1);
    }
}
}   // namespace f4m_140a81fc0

// @f4 0x140a81ff0
namespace f4m_140a81ff0 {
extern unsigned char DAT_145a65690[];
extern void* DAT_145a65618;
void* FUN_140a825a0(void*, void*);

void FUN_140a81ff0(void* apArg1)
{
    if (DAT_145a65618 == 0)
    {
        DAT_145a65618 = FUN_140a825a0(DAT_145a65690, apArg1);
    }
}
}   // namespace f4m_140a81ff0
