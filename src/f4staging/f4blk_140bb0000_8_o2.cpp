// src/f4staging/f4blk_140bb0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "Setting.h"

// @f4 0x140bb8060
namespace f4m_140bb8060 {
extern "C" void FUN_140bb7160(void *obj);

struct AllocatorStub
{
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
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_140bb8060(unsigned int flag);
};

void *ObjectStub::FUN_140bb8060(unsigned int flag)
{
    FUN_140bb7160(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_140bb8060

// @f4 0x140bb8130
namespace f4m_140bb8130 {
// Releases the held object.  src: reasoned name
extern "C" void FUN_14210ec90(void* aObject);

// The object being reset.  src: reasoned name
struct Self
{
    char pad000[0x10];
    unsigned int m_u10;  // 0x10
    char pad014[0x04];
    void* m_p18;         // 0x18
};

// Releases the held object and clears the state.
// src: reasoned name
void FUN_140bb8130(Self* self)
{
    if (self->m_p18 != NULL)
        FUN_14210ec90(self->m_p18);
    void** pObject = &self->m_p18;
    *pObject = NULL;
    self->m_u10 = 6;
}
}   // namespace f4m_140bb8130

// @f4 0x140bb8190
namespace f4m_140bb8190 {
struct FadeTarget_140bb78a0;
void FUN_140bb78a0(void* p);
void FUN_1412b9410(void* a, bool b, float c, int d, float e, void* cb, bool f, int g);
void* FUN_140a50560();
void FUN_140ae1ff0(void* p);
void* FUN_14204c1b0();
void FUN_14204cb90(void* a, void* b, int c);
extern void* DAT_1458d0ac8;
extern float DAT_143732bc0;

namespace ScopeMenuUtil {
class FadeCallback {
public:
    virtual void Dummy0();
    virtual void FUN_140bb8190();
    void* pad08;
    int state;
    void* target;
    bool skip;
};

void FadeCallback::Dummy0() {}

void FadeCallback::FUN_140bb8190()
{
    if (skip) {
        skip = false;
        return;
    }
    switch (state) {
    case 1:
        state = 2;
        if (target)
            f4m_140bb8190::FUN_140bb78a0(target);
        f4m_140bb8190::FUN_1412b9410(0, true, DAT_143732bc0, 0, 0.0f, this, false, 1);
        f4m_140bb8190::FUN_140ae1ff0(f4m_140bb8190::FUN_140a50560());
        break;
    case 2:
        state = 3;
        break;
    case 4:
        state = 5;
        void* d = DAT_1458d0ac8;
        f4m_140bb8190::FUN_14204cb90(d, f4m_140bb8190::FUN_14204c1b0(), 3);
        break;
    }
}
}
}   // namespace f4m_140bb8190

// @f4 0x140bb8260
namespace f4m_140bb8260 {
extern int DAT_145a68838;
extern unsigned char DAT_145a68830[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bcfea0();

void* FUN_140bb8260()
{
    if ((DAT_145a68838 & 1) == 0)
    {
        DAT_145a68838 = DAT_145a68838 | 1;
        FUN_141b41d40(DAT_145a68830, "Steady");
        FUN_142936bcc(FUN_142bcfea0);
    }
    return DAT_145a68830;
}
}   // namespace f4m_140bb8260

// @f4 0x140bb8340
namespace f4m_140bb8340 {
struct Object1_140bb8340;
struct Object2_140bb8340;
struct Object3_140bb8340;
struct Object4_140bb8340;
struct Object5_140bb8340;
struct EffectData_140bb8340;

struct FadeCallback_140bb8340
{
    int64_t unk00;                          
    int64_t unk08;                          
    int32_t state;                          
    int32_t unk14;                          
    Object1_140bb8340* menu;
    int8_t changed;                         
};

struct EffectData_140bb8340
{
    int8_t unk00[0x20];                     
    float speed;                             
};

struct WeaponInstance_140bb8340
{
    int8_t unk00[0x230];                    
    EffectData_140bb8340* effect;            
};

struct WeaponObject_140bb8340
{
    virtual void unk00(int32_t flags) = 0; 
    long refCount;                           
    int8_t unk0c[0x8c];                     
    EffectData_140bb8340* effect;            
};

struct WeaponResult_140bb8340
{
    WeaponInstance_140bb8340* instance;      
    WeaponObject_140bb8340* weapon;          
};

extern "C" {
extern int8_t DAT_1438c4e46;
extern int32_t DAT_1458e2998;
extern Object2_140bb8340* DAT_145aa4388;
extern Object3_140bb8340* DAT_1458d0ac8;
extern float DAT_143732bf0;
extern float DAT_143732bc0;
extern float DAT_142c7f040;
extern float DAT_142c5442c;
extern float DAT_143732ba8;
}

extern "C" const Object4_140bb8340& FUN_14204c1b0();
extern "C" void FUN_14204cb90(Object3_140bb8340* queue, const Object4_140bb8340& text, int32_t messageType);
extern "C" void FUN_140bb79c0(Object1_140bb8340* menu);
extern "C" void FUN_140bb78a0(Object1_140bb8340* menu);
extern "C" void FUN_14210ec90(Object1_140bb8340* menu);
extern "C" const Object5_140bb8340& FUN_140a50560();
extern "C" void FUN_140ae2030(const Object5_140bb8340& mode);
extern "C" void FUN_140ae1ff0(const Object5_140bb8340& mode);
extern "C" void FUN_1412b9410(bool first, bool second, float duration, bool fourth, float fifth, FadeCallback_140bb8340* callback, bool seventh, int32_t eighth);
extern "C" void FUN_140dffd00(Object2_140bb8340* actor,WeaponResult_140bb8340* result, int32_t equipIndex);

static inline void FUN_1413a0600_helper_140bb8340(WeaponObject_140bb8340* object)
{
    if (_InterlockedDecrement(&object->refCount) == 0)
        object->unk00(1);
}

// src: PC_PDB_2019 0x140bb8340
void FUN_140bb8340(FadeCallback_140bb8340* callback, int32_t nextState)
{
    int32_t previousState = callback->state;
    callback->state = nextState;

    switch (nextState)
    {
    case 1:
        if (previousState != 0)
            callback->changed = 1;
        {
            WeaponResult_140bb8340 weapon;
            FUN_140dffd00(DAT_145aa4388, &weapon, DAT_1458e2998);
            float fade;
            if (weapon.instance != 0)
            {
                float speed;
                if (weapon.weapon != 0 && weapon.weapon->effect != 0)
                    speed = weapon.weapon->effect->speed;
                else if (weapon.instance->effect != 0)
                    speed = weapon.instance->effect->speed;
                else
                    speed = DAT_142c7f040;
                fade = speed - DAT_142c5442c;
                if (!(fade > DAT_142c5442c))
                    fade = DAT_142c5442c;
            }
            else
            {
                fade = DAT_143732ba8;
            }
            FUN_1412b9410(true, true, fade, true, 0.0f, callback, false, 1u);
            DAT_1438c4e46 = 0;
            if (weapon.weapon != 0)
                FUN_1413a0600_helper_140bb8340(weapon.weapon);
        }
        break;

    case 2:
        if (callback->menu != 0)
            FUN_140bb78a0(callback->menu);
        FUN_1412b9410(false, true, DAT_143732bc0, false, 0.0f, callback, false, 1u);
        return FUN_140ae1ff0(FUN_140a50560());

    case 4:
        if (previousState == 4)
            break;
        if (previousState != 3)
            callback->changed = 1;
        if (callback->menu != 0)
            FUN_140bb79c0(callback->menu);
        if (callback->menu != 0)
            FUN_14210ec90(callback->menu);
        callback->menu = 0;
        FUN_140ae2030(FUN_140a50560());
        FUN_1412b9410(false, true, DAT_143732bf0, false, 0.0f, callback, false, 1u);
        DAT_1438c4e46 = 1;
        break;

    case 5:
        {
            Object3_140bb8340* queue = DAT_1458d0ac8;
            const Object4_140bb8340& text = FUN_14204c1b0();
            return FUN_14204cb90(queue, text, 3u);
        }
    }
}
}   // namespace f4m_140bb8340

// @f4 0x140bb85b0
namespace f4m_140bb85b0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140bb85b0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bb85b0

// @f4 0x140bb8600
namespace f4m_140bb8600 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140bb8600(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140bb8600

// @f4 0x140bb8650
namespace f4m_140bb8650 {
struct Object;
struct Owner;
Owner* FUN_140bb86e0(Object* object);
void FUN_140bbb560(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140bb8650(Object* object)
{
    FUN_140bbb560(FUN_140bb86e0(object), object);
}
}   // namespace f4m_140bb8650

// @f4 0x140bb8680
namespace f4m_140bb8680 {
struct Object;
struct Owner;
Owner* FUN_140bb86e0(Object* object);
void FUN_140bbb770(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140bb8680(Object* object)
{
    FUN_140bbb770(FUN_140bb86e0(object), object);
}
}   // namespace f4m_140bb8680

// @f4 0x140bb86b0
namespace f4m_140bb86b0 {
char* FUN_140bb86e0();
void FUN_140bbb240(char*, void*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140bb86b0(char* arg0, uint8_t arg1)
{
    struct Local20 {
        char* f0;
        uint8_t f8;
    };
    Local20 out1;
    out1.f0 = arg0;
    out1.f8 = arg1;
    char* result1 = FUN_140bb86e0();
    FUN_140bbb240(result1, &out1);
}
}   // namespace f4m_140bb86b0

// @f4 0x140bb86e0
namespace f4m_140bb86e0 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b10d00(BSTArrayBase* base);
extern "C" int FUN_142936bcc(void (*function)());

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140bb86e0 {
public:
    BSTEventSource_140bb86e0() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t DAT_145a68ae8;
extern BSTEventSource_140bb86e0 DAT_145a68a90;
void FUN_142bcff40();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
BSTEventSource_140bb86e0* GetEventSource_140bb86e0()
{
    if (!(DAT_145a68ae8 & 1)) {
        DAT_145a68ae8 |= 1;
        DAT_145a68a90.BSTEventSource_140bb86e0::BSTEventSource_140bb86e0();
        FUN_142936bcc(FUN_142bcff40);
    }
    return &DAT_145a68a90;
}
}   // namespace f4m_140bb86e0

// @f4 0x140bb8c10
namespace f4m_140bb8c10 {
struct BSStringPoolEntry_140bb8c10;

struct BSFixedString_140bb8c10 {
    BSStringPoolEntry_140bb8c10* pData;
};

struct SPECIALMenu_140bb8c10 {
    uint64_t pad00[4];
    void* objectInterface;
    uint32_t flags;
    uint32_t pad2C;
    void* movieRoot;
};

struct GFxValue_140bb8c10 {
    void* object;
    uint32_t type;
    uint32_t pad0C;
    union {
        uint8_t boolean;
        void* pointer;
    } data;
};

extern BSFixedString_140bb8c10 DAT_145a66dc0;
extern uint32_t DAT_145a66dc8;
extern BSFixedString_140bb8c10 DAT_145a66db0;
extern uint32_t DAT_145a66db8;
extern uint8_t DAT_142bcba30;
extern uint8_t DAT_142bcba20;
extern const char DAT_142d252f8[];
extern const char DAT_142d18538[];
extern const char DAT_142d18530[];
extern const char DAT_142d25308[];

extern "C" BSFixedString_140bb8c10* FUN_141b41d40(BSFixedString_140bb8c10* str, const char* text);
extern "C" void FUN_142936bcc(void* obj);
extern "C" bool FUN_1420a8060(void* objectInterface, void* movieRoot, const char* name, GFxValue_140bb8c10* value, bool isDisplay);
extern "C" void FUN_140bba210(SPECIALMenu_140bb8c10* menu);
extern "C" void FUN_140bba330(SPECIALMenu_140bb8c10* menu);
extern "C" const BSFixedString_140bb8c10* FUN_140b17460();
extern "C" const BSFixedString_140bb8c10* FUN_140b03dc0();
extern "C" bool FUN_1420b1d20(void* objectInterface, void* movieRoot, GFxValue_140bb8c10* result, const char* name, const GFxValue_140bb8c10* args, uint64_t count, bool isDisplay);
extern "C" void FUN_1420b9c80(void* object, GFxValue_140bb8c10* value, void* data);

bool FUN_140bb8c10(SPECIALMenu_140bb8c10* menu, const BSFixedString_140bb8c10* button)
{
    bool handled = true;
    GFxValue_140bb8c10 value;
    value.object = 0;
    value.type = 0;
    FUN_1420a8060(menu->objectInterface, menu->movieRoot, DAT_142d252f8, &value, (menu->flags & 0x8F) == 0xA);

    if (!(DAT_145a66dc8 & 1)) {
        DAT_145a66dc8 |= 1;
        FUN_141b41d40(&DAT_145a66dc0, DAT_142d18538);
        FUN_142936bcc(&DAT_142bcba30);
    }
    if (button->pData == DAT_145a66dc0.pData) {
        if (!value.data.boolean)
            FUN_140bba210(menu);
    } else {
        if (!(DAT_145a66db8 & 1)) {
            DAT_145a66db8 |= 1;
            FUN_141b41d40(&DAT_145a66db0, DAT_142d18530);
            FUN_142936bcc(&DAT_142bcba20);
        }
        if (button->pData == DAT_145a66db0.pData) {
            if (!value.data.boolean)
                FUN_140bba330(menu);
        } else if (button->pData == FUN_140b17460()->pData) {
            if (!value.data.boolean)
                FUN_1420b1d20(menu->objectInterface, menu->movieRoot, 0, DAT_142d25308, 0, 0, (menu->flags & 0x8F) == 0xA);
        } else if (button->pData == FUN_140b03dc0()->pData) {
            if (!value.data.boolean)
                FUN_1420b1d20(menu->objectInterface, menu->movieRoot, 0, "DecrementPoints", 0, 0, (menu->flags & 0x8F) == 0xA);
        } else {
            handled = false;
        }
    }

    if ((uint8_t)(value.type >> 6) & 1)
        FUN_1420b9c80(value.object, &value, value.data.pointer);

    return handled;
}
}   // namespace f4m_140bb8c10

// @f4 0x140bb8dc0
namespace f4m_140bb8dc0 {
void FUN_142110390(void*, const char*, int);

void FUN_140bb8dc0(void* apArg1)
{
    FUN_142110390(apArg1, "initMenu", 0);
    FUN_142110390(apArg1, "modValue", 1);
    FUN_142110390(apArg1, "startEditText", 2);
    FUN_142110390(apArg1, "endEditText", 3);
    FUN_142110390(apArg1, "tryCloseMenu", 4);
    FUN_142110390(apArg1, "playSound", 5);
    FUN_142110390(apArg1, "PlayPerkSound", 6);
    FUN_142110390(apArg1, "StopPerkSound", 7);
    FUN_142110390(apArg1, "confirmResetPoints", 8);
}
}   // namespace f4m_140bb8dc0

// @f4 0x140bb8e90
#pragma push_macro("SF_INLINE")
namespace f4m_140bb8e90 {
// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        int IValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        virtual ~ObjectInterface();
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool PushBack(void* data, const Value& value);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);

        // The movie the values belong to.  src: modding community (Scaleform SDK: pMovieRoot)
        class Movie* pMovieRoot;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    // src: PC_PDB_2019 (bound name; the game keeps it out of line)
    const Value& operator=(const Value& src);
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool IsString() const { return GetType() == VT_String; }
    bool IsUInt() const { return GetType() == VT_UInt; }
    bool IsInt() const { return GetType() == VT_Int; }
    bool IsNumber() const { return GetType() == VT_Number; }
    bool IsArray() const { return GetType() == VT_Array; }
    bool GetBool() const { return mValue.BValue; }
    int GetInt() const { return mValue.IValue; }
    unsigned int GetUInt() const { return mValue.UIValue; }
    double GetNumber() const { return mValue.NValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    SF_INLINE void SetUInt(unsigned int v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_UInt;
        mValue.UIValue = v;
    }
    SF_INLINE void SetNumber(double v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }
    SF_INLINE void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }
    bool PushBack(const Value& value) { return pObjectInterface->PushBack(mValue.pData, value); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

class Movie;

// A call from a movie into game code.  src: PC_PDB_2019 (class name and layout)
class FunctionHandler {
public:
    struct Params {
        Value* pRetVal;
        Movie* pMovie;
        Value* pThis;
        Value* pArgsWithThisRef;
        Value* pArgs;
        unsigned int ArgCount;
        void* pUserData;
    };
};

}  // namespace GFx
}  // namespace Scaleform

// The SPECIAL points a new character gets.  src: PC_PDB_2019 (bound name)
extern SettingT<GameSettingCollection> uSPECIALPoints;

// The input context map.  src: PC_PDB_2019 (class name)
class ControlMap {
public:
    // src: PC_PDB_2019 (bound name)
    void SetTextEntryMode(bool enabled);
};
// The control map.  src: PC_PDB_2019 (ControlMap* pinstanceS)
extern ControlMap* DAT_1459da210;

// The on-screen keyboard.  src: PC_PDB_2019 (class name)
class BSVirtualKeyboardDevice {
public:
    // What the keyboard shows and where its text goes.  src: modding community (CommonLibF4 kbInfo); layout src:
    // reasoned (the stores below)
    struct kbInfo {
        kbInfo() : startingText(0), doneCallback(0), cancelCallback(0), userParam(0), maxChars(64), screenWidth(0),
            bReserved(false), bPassword(false) {}
        const char* startingText;
        void (*doneCallback)(void* userParam, const char* text);
        void (*cancelCallback)(void* userParam);
        void* userParam;
        unsigned int maxChars;
        unsigned int screenWidth;
        bool bReserved;
        bool bPassword;
    };
    virtual ~BSVirtualKeyboardDevice();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Start(const kbInfo& info);
};

// The input devices.  src: PC_PDB_2019 (class name)
class BSInputDeviceManager {
public:
    // src: PC_PDB_2019 (bound name)
    BSVirtualKeyboardDevice* QVkeyboard();
};
// The input device manager singleton.  src: reasoned
extern BSInputDeviceManager* DAT_145a5f668;

// The game's helpers for menus.  src: PC_PDB_2019 (namespace name)
class ActorValueInfo;
namespace UIUtils {
    // src: PC_PDB_2019 (bound names)
    void PlayMenuSound(const char* sound);
    const ActorValueInfo& GetSPECIALActorValueInfo(unsigned int index);
}

// Something with actor values.  src: PC_PDB_2019 (class name); virtual order src: modding community (CommonLibF4)
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& info);
    virtual float GetPermanentActorValue(const ActorValueInfo& info);
    virtual float GetBaseActorValue(const ActorValueInfo& info);
    virtual void SetBaseActorValue(const ActorValueInfo& info, float value);
};

// A form's name.  src: PC_PDB_2019 (class name); virtual order src: modding community (CommonLibF4 BaseFormComponent
// and TESFullName)
class TESFullName {
public:
    virtual ~TESFullName();
    virtual unsigned int GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(TESFullName* component);
    virtual void CopyComponentFrom(TESFullName* component, void* form);
    virtual unsigned int GetFullNameLength() const;
    virtual const char* GetFullName() const;
};

// A character form.  src: PC_PDB_2019 (class name); layout src: reasoned (the name component at +120)
class TESNPC {
public:
    uint8_t pad000[0x120];
    TESFullName fullName;   // +120
};

// An actor.  src: PC_PDB_2019 (class name); layout src: reasoned (the actor values at +58)
class Actor {
public:
    // src: PC_PDB_2019 (bound name)
    TESNPC* GetNPC() const;
    uint8_t pad00[0x58];
    ActorValueOwner actorValues;   // +58
};

// The player.  src: PC_PDB_2019 (class name)
class PlayerCharacter : public Actor {
};
// The player singleton.  src: reasoned
extern PlayerCharacter* DAT_145aa4388;

// A handle on a playing sound.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BSSoundHandle {
public:
    // BSSoundHandle::Stop  // src: PC_PDB_2019 0x141ac8110
    bool FUN_141ac8110();
    bool Stop() { return FUN_141ac8110(); }

    uint32_t soundID;
    bool assumeSuccess;
    uint8_t state;
};

// The character's SPECIAL menu.  src: PC_PDB_2019 (class name); layout src: reasoned (the uses below)
class SPECIALMenu {
public:
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& params);
    // src: PC_PDB_2019 (bound name)
    void SetPlayerName(const char* name);
protected:
    // src: PC_PDB_2019 (bound names)
    void InitMenu(Scaleform::GFx::Value& menuObj);
    void UpdateMenu();
    void TryAccept();
    void ConfirmReset();
    void PlayPerkSound(const char* sound);

    uint8_t pad08[0x100];
    BSSoundHandle hPerkSound;   // +108
};

// The keyboard's callbacks for the player's name; unnamed in the game's symbols.  src: reasoned
void FUN_140bb9220(void* userParam, const char* text);
void FUN_140bb9240(void* userParam);

// Handles a call from the SPECIAL menu's movie: sets the menu up, changes one SPECIAL value, asks for and sets the
// player's name, accepts or resets the menu, and plays and stops its sounds.
// src: PC_PDB_2019 0x140bb8e90
void SPECIALMenu::Call(const Scaleform::GFx::FunctionHandler::Params& params)
{
    switch (static_cast<int>(reinterpret_cast<intptr_t>(params.pUserData))) {
    case 0:
        InitMenu(params.pArgs[0]);
        UpdateMenu();
        params.pRetVal->SetUInt(uSPECIALPoints.uValue.u);
        break;
    case 1:
        if (params.ArgCount == 2 && params.pArgs[0].IsInt() && params.pArgs[1].IsInt()) {
            const ActorValueInfo& info = UIUtils::GetSPECIALActorValueInfo(params.pArgs[0].GetInt() - 1);
            ActorValueOwner& owner = DAT_145aa4388->actorValues;
            int change = params.pArgs[1].GetInt();
            owner.SetBaseActorValue(info, owner.GetBaseActorValue(info) + static_cast<float>(change));
        }
        UpdateMenu();
        break;
    case 2: {
        DAT_1459da210->SetTextEntryMode(true);
        params.pRetVal->SetBoolean(true);
        BSVirtualKeyboardDevice::kbInfo info;
        info.userParam = this;
        info.startingText = DAT_145aa4388->GetNPC()->fullName.GetFullName();
        info.doneCallback = FUN_140bb9220;
        info.cancelCallback = FUN_140bb9240;
        DAT_145a5f668->QVkeyboard()->Start(info);
        break;
    }
    case 3:
        if (params.ArgCount == 1 && params.pArgs[0].IsString()) {
            SetPlayerName(params.pArgs[0].GetString());
        }
        DAT_1459da210->SetTextEntryMode(false);
        break;
    case 4:
        TryAccept();
        break;
    case 5:
        UIUtils::PlayMenuSound(params.pArgs[0].GetString());
        break;
    case 8:
        ConfirmReset();
        break;
    case 6:
        if (params.ArgCount == 1 && params.pArgs[0].IsString()) {
            PlayPerkSound(params.pArgs[0].GetString());
        }
        break;
    case 7:
        hPerkSound.Stop();
        break;
    }
}
}   // namespace f4m_140bb8e90
#pragma pop_macro("SF_INLINE")
