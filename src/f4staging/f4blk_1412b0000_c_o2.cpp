// src/f4staging/f4blk_1412b0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1412bc0e0
namespace f4m_1412bc0e0 {
namespace Scaleform
{
    namespace GFx
    {
        class Value
        {
        public:
            class ObjectInterface
            {
            public:
                void ObjectRelease(Value* value, void* object);
            };

            bool IsManagedValue() const { return ((type >> 6) & 1) != 0; }

            void ReleaseManagedValue()
            {
                objectInterface->ObjectRelease(this, object);
                objectInterface = 0;
            }

            void SetUndefined()
            {
                if (IsManagedValue())
                {
                    ReleaseManagedValue();
                }
                type = 0;
            }

        private:
            ObjectInterface* objectInterface;   // 0x00
            uint32_t type;                      // 0x08
            void* object;                       // 0x10
            uint64_t dataAux;                   // 0x18
        };
    }
}

class NiTexture;

class BSScaleformExternalTexture
{
public:
    bool SetTexture(NiTexture* texture);

    uint64_t unk00[3];
};

namespace BSTextureDB
{
    void PurgeUnusedTextures(bool force);
}

class BGSSaveLoadManager
{
public:
    void DeleteSaveGameList();

    uint8_t unk00[0x140];
    void* field140;                     // 0x140
    void* field148;                     // 0x148
};

extern BGSSaveLoadManager* DAT_145a735c8;

class UISaveLoadManager
{
public:
    virtual ~UISaveLoadManager();
    void Shutdown();

    uint64_t unk08;                                     // 0x08
    BSScaleformExternalTexture ScreenshotTexture[1];    // 0x10
    Scaleform::GFx::Value SaveLoadEntryList;            // 0x28
    uint32_t uiCurrIndex;                               // 0x48
    uint64_t uiLastBatchUpdateTime;                     // 0x50
    uint8_t byBatchSize;                                // 0x58
    bool bLoadingSaves;                                 // 0x59
    bool bPlayWithoutSaving;                            // 0x5a
    bool bSaveLoadEntryListInitialized;                 // 0x5b
};

// src: PC_PDB_2019 0x1412bc0e0
void UISaveLoadManager::Shutdown()
{
    for (BSScaleformExternalTexture& texture : ScreenshotTexture)
    {
        texture.SetTexture(0);
    }
    BSTextureDB::PurgeUnusedTextures(false);
    DAT_145a735c8->DeleteSaveGameList();
    SaveLoadEntryList.SetUndefined();
    uiCurrIndex = 0;
    uiLastBatchUpdateTime = 0;
    bLoadingSaves = false;
    DAT_145a735c8->field140 = 0;
    DAT_145a735c8->field148 = 0;
}
}   // namespace f4m_1412bc0e0

// @f4 0x1412bc190
namespace f4m_1412bc190 {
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

// Loads and saves games.  src: modding community (Buffout 4 PDB)
class BGSSaveLoadManager {
public:
    // BGSSaveLoadManager::DeleteSaveGameList  // src: modding community (Buffout 4 PDB)
    void FUN_140cef340();
};

// The save and load manager.  src: reasoned
extern BGSSaveLoadManager* DAT_145a735c8;

// The save list shared by the menus.  src: modding community (Buffout 4 PDB)
class UISaveLoadManager {
public:
    // UISaveLoadManager::ResetSaveList  // src: modding community (Buffout 4 PDB)
    void ResetSaveList();

    uint8_t pad000[0x28];  // src: reasoned (the list value starts at +0x28)
    Scaleform::GFx::Value saveList;
    uint32_t saveCount;  // src: reasoned (+0x48)
    void* selectedSave;  // src: reasoned (+0x50)
    bool listBuilt;
    bool listChanged;  // src: reasoned (+0x59)
};

// Drops the list of saved games and the movie's copy of it.
void UISaveLoadManager::ResetSaveList()
{
    DAT_145a735c8->FUN_140cef340();
    saveList.SetUndefined();
    saveCount = 0;
    selectedSave = 0;
    listChanged = false;
}
}   // namespace f4m_1412bc190

// @f4 0x1412bc200
namespace f4m_1412bc200 {
typedef void (*CallbackFunc)();

// src: reasoned name; calls the given callback if there is one and always reports success
bool InvokeOptionalCallback(void* a_context, CallbackFunc a_callback)
{
    if (a_callback)
        a_callback();
    return true;
}
}   // namespace f4m_1412bc200

// @f4 0x1412bc220
namespace f4m_1412bc220 {
struct Type_145a735c8;
struct Type1_8;

struct Type_145a735c8
{
	char pad00[0x8];
	Type1_8* p8;
	char pad10[0x8];
	unsigned int u18;
};

struct Type1_8
{
	unsigned __int64 a0[1];
};

extern Type_145a735c8* DAT_145a735c8;
unsigned char FUN_140cdad50(unsigned __int64, unsigned __int64, Type_145a735c8*);
unsigned char FUN_140cdaa90(unsigned __int64);

unsigned char FUN_1412bc220(void*, unsigned __int64 auiArg1)
{
	if ((int)((unsigned int)auiArg1) >= 0)
	{
	Type_145a735c8* v0 = (Type_145a735c8*)DAT_145a735c8;
	unsigned int v1 = v0->u18;
	if ((int)((unsigned int)auiArg1) < (int)v1)
	{
	unsigned __int64 v2 = v0->p8->a0[(unsigned __int64)((v1 - (unsigned int)auiArg1) - 1)];
	unsigned __int64 v4;
	v4 = (unsigned __int64)v0->p8;
	if (v2)
	{
	unsigned char r0 = FUN_140cdad50(v2, auiArg1, v0);
	unsigned __int64 v3;
	v3 = r0;
	if (!(unsigned char)r0)
	{
	unsigned char r1 = FUN_140cdaa90(v2);
	if (!(unsigned char)r1)
	{
	return 1;
	}
	v3 = r1;
	}
	v4 = v3;
	}
	}
	}
	return 0;
}
}   // namespace f4m_1412bc220

// @f4 0x1412bc280
namespace f4m_1412bc280 {
int FUN_1412bc280()
{
    return 0;
}
}   // namespace f4m_1412bc280

// @f4 0x1412bc290
namespace f4m_1412bc290 {
struct State_1412bc290
{
    uint8_t unk00[0x28];   
    void* unk28;           
    uint32_t unk30;        
    uint8_t unk34[4];      
    void* unk38;           
    uint8_t unk40[0x18];   
    uint8_t unk58;         
    uint8_t unk59[2];      
    uint8_t unk5b;         
};

void FUN_140a01aa0(void** slot, void* context);
int FUN_1420a1e60(void* first, void* second);

void FUN_1412bc290(State_1412bc290* state, void* context, uint8_t flag)
{
    FUN_140a01aa0(&state->unk28, context);
    if ((state->unk30 & 0x8f) == 9) {
        int result = FUN_1420a1e60(state->unk28, state->unk38);
        state->unk58 = flag;
        if (result == 0)
            state->unk5b = (uint8_t)result;
    } else {
        state->unk58 = flag;
    }
}
}   // namespace f4m_1412bc290

// @f4 0x1412bc7a0
namespace f4m_1412bc7a0 {
union GfxPayload_1412bc7a0 {
    void* pointer;                  
    double number;                  
};

namespace Scaleform {
namespace GFx {

class Movie {
public:
    uint8_t unk00[0x18];
    void* pASMovieRoot;
};

class Value {
public:
    void* object;
    uint32_t flags;
    uint32_t unk0c;
    GfxPayload_1412bc7a0 payload;
    uint64_t dataAux;
};

}
}

typedef Scaleform::GFx::Value GfxValue_1412bc7a0;

struct SaveEntry_1412bc7a0 {
    uint64_t id;
    BSFixedString name;
    SaveEntry_1412bc7a0* next;
};

struct SaveManager_1412bc7a0 {
    uint8_t unk00[0x7c];            
    uint32_t entryCount;            
    uint8_t unk80[0x18];            
    SaveEntry_1412bc7a0* entries;   
};

struct CallbackContext_1412bc7a0 {
    Scaleform::GFx::Movie* movie;
    GfxValue_1412bc7a0* value;
    double* id;
    GfxValue_1412bc7a0* list;
};

class UISaveLoadManager {
public:
    uint8_t unk00[0x10];
    uint8_t ScreenshotTexture[0x18];
    Scaleform::GFx::Value SaveLoadEntryList;
    uint32_t uiCurrIndex;
    uint32_t unk4c;
    uint64_t uiLastBatchUpdateTime;
    uint8_t byBatchSize;
    bool bLoadingSaves;
    bool bPlayWithoutSaving;
    bool bSaveLoadEntryListInitialized;

    void FillCharacterList(Scaleform::GFx::Movie& arMovie, Scaleform::GFx::Value& arEntryList);
};

extern const char DAT_142d124d8[];
extern SaveManager_1412bc7a0* DAT_145a735c8;

bool FUN_1420c74f0(void* object, void* data, uint32_t count, int mode);
void FUN_1420ff480(void* movie, GfxValue_1412bc7a0* value, uint32_t arg2, uint32_t arg3, uint32_t arg4);
bool FUN_1420d05e0(void* object, void* data, const char* name, const GfxValue_1412bc7a0* value, bool flag);
void FUN_1420b9c80(void* object, GfxValue_1412bc7a0* value, void* data);
bool FUN_1420c2970(void* object, void* data, const GfxValue_1412bc7a0* value);
void FUN_140cf18c0(SaveManager_1412bc7a0* manager);
int FUN_1412bd5a0(CallbackContext_1412bc7a0* context, uint64_t id, void* data);

struct SaveEntryIter_1412bc7a0 {
    SaveEntry_1412bc7a0* cur;
    SaveEntry_1412bc7a0* end;
    bool atEmpty() const { return cur < end && cur->next == 0; }
};

static inline bool HasBit_1412bc7a0(uint32_t value, unsigned int bit)
{
    return (value >> bit) & 1;
}

static inline void ReleaseValue_1412bc7a0(GfxValue_1412bc7a0& value)
{
    if (HasBit_1412bc7a0(value.flags, 6))
        FUN_1420b9c80(value.object, &value, value.payload.pointer);
}

static inline void SetMemberAndRelease_1412bc7a0(GfxValue_1412bc7a0& owner, const char* name, GfxValue_1412bc7a0& value)
{
    bool flag = (owner.flags & 0x8f) == 0xa;
    FUN_1420d05e0(owner.object, owner.payload.pointer, name, &value, flag);
    ReleaseValue_1412bc7a0(value);
}

// src: PC_PDB_2019 0x1412bc7a0
void UISaveLoadManager::FillCharacterList(Scaleform::GFx::Movie& arMovie, Scaleform::GFx::Value& arEntryList)
{
    FUN_1420c74f0(arEntryList.object, arEntryList.payload.pointer, 0, -1);

    GfxValue_1412bc7a0 obj;
    obj.object = 0;
    obj.flags = 0;
    double id = 0.0;
    FUN_1420ff480(&arMovie, &obj, 0, 0, 0);

    {
        GfxValue_1412bc7a0 value;
        value.payload.pointer = const_cast<char*>("$Show All Saves");
        value.object = 0;
        value.flags = 6;
        SetMemberAndRelease_1412bc7a0(obj, "text", value);
    }
    {
        GfxValue_1412bc7a0 value;
        value.payload.number = id;
        value.object = 0;
        value.flags = 5;
        SetMemberAndRelease_1412bc7a0(obj, DAT_142d124d8, value);
    }

    FUN_1420c2970(arEntryList.object, arEntryList.payload.pointer, &obj);

    FUN_140cf18c0(DAT_145a735c8);

    {
    SaveEntry_1412bc7a0* begin = DAT_145a735c8->entries;
    CallbackContext_1412bc7a0 context;
    context.movie = &arMovie;
    context.value = &obj;
    context.id = &id;
    context.list = &arEntryList;

    SaveEntry_1412bc7a0* it = 0;
    SaveEntry_1412bc7a0* end = 0;
    if (begin) {
        SaveEntryIter_1412bc7a0 i;
        i.cur = begin;
        i.end = i.cur + DAT_145a735c8->entryCount;
        while (i.atEmpty())
            ++i.cur;
        it = i.cur;
        end = i.end;
    }
    SaveEntry_1412bc7a0* stop = 0;
    if (begin)
        stop = begin + DAT_145a735c8->entryCount;
    int result = 1;
    while (it != stop) {
        if (result != 1)
            break;
        result = FUN_1412bd5a0(&context, it->id, &it->name);
        do {
            ++it;
        } while (it < end && it->next == 0);
    }
    }

    ReleaseValue_1412bc7a0(obj);
}
}   // namespace f4m_1412bc7a0

// @f4 0x1412bc9c0
namespace f4m_1412bc9c0 {
namespace Scaleform
{
    namespace GFx
    {
        class Value
        {
        public:
            class ObjectInterface
            {
            public:
                void ObjectRelease(Value* value, void* object);
            };

            bool IsManagedValue() const { return (type >> 6) & 1; }

            void ReleaseManagedValue()
            {
                objectInterface->ObjectRelease(this, object);
                objectInterface = 0;
            }

            void ChangeType(uint32_t newType)
            {
                if (IsManagedValue())
                    ReleaseManagedValue();
                type = newType;
            }

            void SetUndefined() { ChangeType(0); }

        private:
            ObjectInterface* objectInterface;   // 0x00
        public:
            uint32_t type;                      // 0x08
        private:
            void* object;                       // 0x10
            uint64_t dataAux;                   // 0x18
        };
    }
}

class BGSSaveLoadManager
{
public:
    void DeleteSaveGameList();
    void ChangeDisplayPlayerID(uint64_t aID);
    void BuildSaveGameList(uint64_t aID);
};

extern BGSSaveLoadManager* DAT_145a735c8;

class UISaveLoadManager
{
public:
    void SetCurrentCharacter(uint64_t aCurrentID);

    char pad00[0x28];
    Scaleform::GFx::Value SaveLoadEntryList;    // 0x28
    uint32_t uiCurrIndex;                       // 0x48
    char pad4c[4];
    uint64_t uiLastBatchUpdateTime;             // 0x50
    char pad58;
    bool bLoadingSaves;                         // 0x59
};

// src: PC_PDB_2019 0x1412bc9c0
void UISaveLoadManager::SetCurrentCharacter(uint64_t aCurrentID)
{
    DAT_145a735c8->DeleteSaveGameList();
    SaveLoadEntryList.SetUndefined();
    uiCurrIndex = 0;
    uiLastBatchUpdateTime = 0;
    bLoadingSaves = false;
    DAT_145a735c8->ChangeDisplayPlayerID(aCurrentID);
    DAT_145a735c8->BuildSaveGameList(aCurrentID);
}
}   // namespace f4m_1412bc9c0

// @f4 0x1412bca50
namespace f4m_1412bca50 {
extern void* DAT_145a735c8;
void* FUN_140cf3860(void* arg);

struct ArrayEntry { void* value; };
struct ArrayObject {
    BSSpinLock lock;
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};
struct CountView {
    char pad[0x18];
    uint32_t count;
};

void* FUN_1412bca50()
{
    ArrayObject* arr = static_cast<ArrayObject*>(DAT_145a735c8);
    if (static_cast<CountView*>(DAT_145a735c8)->count != 0) {
        void** data = static_cast<void**>(arr->allocator.data);
        void* entry = data[arr->size - 1];
        if (entry != nullptr)
            return FUN_140cf3860(static_cast<ArrayEntry*>(entry)->value);
    }
    return nullptr;
}
}   // namespace f4m_1412bca50

// @f4 0x1412bca80
namespace f4m_1412bca80 {
extern void* DAT_145a735c8;

void FUN_140ced1d0(void*, int, uint32_t, int, bool);

void FUN_1412bca80(void*, void*, uint32_t value3)
{
    FUN_140ced1d0(DAT_145a735c8, 0, value3 | 0xffffffff, 0, true);
}
}   // namespace f4m_1412bca80

// @f4 0x1412bcab0
namespace f4m_1412bcab0 {
struct StackEntry;

// Stack of entries; index 0 is the most recent.
struct EntryStack
{
    void* allocator;
    StackEntry** data;  // 0x08
    uint32_t capacity;  // 0x10
    uint32_t pad14;
    uint32_t size;      // 0x18
};

extern EntryStack* DAT_145a735c8;

void FUN_140cda8d0(StackEntry* entry);

struct EntryStackView
{
    void FUN_1412bcab0(int depth);
};

// Activates the entry depth places below the top of the global stack, if there is one.
void EntryStackView::FUN_1412bcab0(int depth)
{
    if (depth >= 0)
    {
        EntryStack* stack = DAT_145a735c8;
        int size = (int)stack->size;
        if (depth < size)
        {
            StackEntry* entry = stack->data[stack->size - depth - 1];
            if (entry)
                FUN_140cda8d0(entry);
        }
    }
}
}   // namespace f4m_1412bcab0

// @f4 0x1412bcaf0
namespace f4m_1412bcaf0 {
struct Object;
struct Object2;

struct Object
{
    bool pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x8];
    int m18; // +0x18
    uint8_t pad1c[0x24];
    uint32_t m40; // +0x40
    uint8_t pad44[0x4];
    void* __restrict m48; // +0x48
};

struct Object2
{
    int8_t pad0[0x3c];
    float m3c; // +0x3c
    float m40; // +0x40
};

extern Object* __restrict DAT_145a735c8;
extern float DAT_145adbe04;
extern float DAT_145adbe08;
extern int DAT_145adbe00;
unsigned int FUN_140cdaa30(void*) throw();
void FUN_140cdad80(void*, unsigned int, void*);

void FUN_1412bcaf0(void* __restrict apArg1, int apArg2)
{
    if (0 <= apArg2 && apArg2 < DAT_145a735c8->m18)
    {
        auto t3 = (void**)DAT_145a735c8->m8;
        auto t7 = DAT_145a735c8->m18;
        void* __restrict value4 = (t3)[(unsigned int)((t7 - apArg2) - 1)];
        if (0 != (((void**)DAT_145a735c8->m8)[(unsigned int)((DAT_145a735c8->m18 - apArg2) - 1)]))
        {
            Object2* value;
            auto t5 = (&DAT_145a735c8->m18)[0];
            auto t2 = (void**)DAT_145a735c8->m8;
            auto t1 = DAT_145a735c8->m18;
            value = (Object2*)(((t2))[(unsigned int)((((t5)) - apArg2) - 1)]);
            auto t6 = (void**)DAT_145a735c8->m8;
            FUN_140cdad80((t6)[(unsigned int)((t1 - apArg2) - 1)], apArg2, DAT_145a735c8);
            float value2 = value->m40;
            float value3;
            value3 = value->m3c;
            DAT_145adbe00 = FUN_140cdaa30(value);
            DAT_145adbe04 = value3;
            DAT_145adbe08 = value2;
            DAT_145a735c8->m48 = value;
            (DAT_145a735c8->m40) |= 64;
            value4 = value;
        }
    }
}
}   // namespace f4m_1412bcaf0

// @f4 0x1412bcb90
namespace f4m_1412bcb90 {
class IMessageBoxCallback;

// src: PC_PDB_2019 (enum key; the value name is reasoned: the type passed by this call)
enum WARNING_TYPES
{
    kWarningType6 = 6
};

// src: PC_PDB_2019 (class key, CreateOKMessage)
class MessageMenuManager
{
public:
    void CreateOKMessage(const char* apHeader, const char* apBody, IMessageBoxCallback* apCallback, WARNING_TYPES aeType, bool abFlag);
};

// src: PC_PDB_2019 (class key, IsCorrupt, GetNeedsSync)
class BGSSaveLoadFileEntry
{
public:
    bool IsCorrupt();
    bool GetNeedsSync() const;
};

// src: PC_PDB_2019 (class key, BuildSaveGameList); member names reasoned from their use, offsets from the game
class BGSSaveLoadManager
{
public:
    virtual ~BGSSaveLoadManager();
    void BuildSaveGameList(uint64_t auiTime);

    // 08: the save-game list (BSTArray of entries: data, capacity, size)
    BGSSaveLoadFileEntry** ppSaveGames;     // 08
    uint32_t uiSaveGamesCapacity;           // 10
    uint32_t uiPad14;                       // 14
    uint32_t uiNumSaveGames;                // 18
    uint32_t uiPad1C;                       // 1c
    bool bSaveGameListBuilt;                // 20
    uint32_t uiNumSaves;                    // 24
    uint8_t unk028[0xd8 - 0x28];
    uint64_t uiListTime;                    // d8
};

extern BGSSaveLoadManager* DAT_145a735c8;
extern MessageMenuManager* DAT_1458d0ae8;
extern const char DAT_142c4bb83[];
extern const char* DAT_14372e8a0;
extern const char* DAT_14372ea38;

class UISaveLoadManager
{
public:
    bool ContinueLastSavedGame();

protected:
    void QueueLoadGame(BGSSaveLoadFileEntry* apEntry);
};

// src: PC_PDB_2019 0x1412bcb90
bool UISaveLoadManager::ContinueLastSavedGame()
{
    bool bResult = false;
    if (DAT_145a735c8->uiNumSaves > 0)
    {
        if (!DAT_145a735c8->bSaveGameListBuilt)
        {
            DAT_145a735c8->BuildSaveGameList(DAT_145a735c8->uiListTime);
        }

        BGSSaveLoadFileEntry* pEntry = DAT_145a735c8->ppSaveGames[DAT_145a735c8->uiNumSaveGames - 1];
        if (!pEntry)
        {
            DAT_1458d0ae8->CreateOKMessage(DAT_142c4bb83, DAT_14372e8a0, 0, kWarningType6, false);
        }
        else if (pEntry->IsCorrupt() || pEntry->GetNeedsSync())
        {
            DAT_1458d0ae8->CreateOKMessage(DAT_142c4bb83, DAT_14372ea38, 0, kWarningType6, false);
        }
        else
        {
            QueueLoadGame(pEntry);
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_1412bcb90

// @f4 0x1412bcc60
namespace f4m_1412bcc60 {
struct ItemListHolder_1412bcc60 {
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    int32_t count;                   
};

struct GlobalItemList_1412bcc60 {
    uint64_t unk00;                  
    void** items;                    
};

struct ActiveItem_1412bcc60 {
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    uint64_t unk20;                  
    uint64_t unk28;                  
    uint64_t unk30;                  
    uint64_t unk38;                  
    uint64_t unk40;                  
    int32_t refCount;                
    uint64_t unk50;                  
    uint8_t unk58;                   
    uint8_t flagged;                 
};

extern GlobalItemList_1412bcc60* DAT_145a735c8;

void FUN_140cda9c0(void* item);

void FUN_1412bcc60(ActiveItem_1412bcc60* owner, int32_t index)
{
    if (index < 0)
        return;

    ItemListHolder_1412bcc60* list = (ItemListHolder_1412bcc60*)DAT_145a735c8;
    int32_t count = list->count;
    if (index >= count)
        return;

    uint32_t slot = (uint32_t)(count - index - 1);
    void* item = ((GlobalItemList_1412bcc60*)list)->items[slot];
    if (item == 0)
        return;

    FUN_140cda9c0(item);

    if (owner->flagged != 0)
        owner->refCount--;
}
}   // namespace f4m_1412bcc60
