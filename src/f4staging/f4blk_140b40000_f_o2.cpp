// src/f4staging/f4blk_140b40000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140b4f020
#pragma push_macro("EulaArray_140b6be60")
#pragma push_macro("ObjectInterface_140b6be60")
#pragma push_macro("Value_140b6be60")
namespace f4m_140b4f020 {
// addr: 0x140b6be60
// src: RTTI, PC_PDB_2019 0x140b6be60

#define Value_140b6be60 Value
#define ObjectInterface_140b6be60 ObjectInterface
#define EulaArray_140b6be60 EulaArray

namespace Scaleform {
namespace GFx {
class Value_140b6be60 {
public:
    class ObjectInterface_140b6be60 {
    public:
        bool Invoke(void* data, Value_140b6be60* result, const char* name, const Value_140b6be60* args, size_t argCount, bool isDisplayObject);
    };

    bool IsDisplayObject() const { return (Type & 0x8f) == 10; }
    bool Invoke(const char* name) { return pObjectInterface->Invoke(pData, 0, name, 0, 0, IsDisplayObject()); }

    ObjectInterface_140b6be60* pObjectInterface;
    uint32_t Type;
    void* pData;
};
}
}

// BSTArrayBase::SetAllocSize
bool FUN_141b10f40(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

extern uint32_t DAT_145a676b0;
extern Scaleform::GFx::Value_140b6be60 DAT_145a67620;

struct EulaArray_140b6be60 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    void AddZeros(uint32_t n)
    {
        uint32_t newSize = base.size + n;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        if (FUN_141b10f40(&base, functor, alloc.capacity, newSize, 1)) {
            char* text = static_cast<char*>(alloc.data) + base.size;
            for (uint32_t i = 0; i < n; ++i)
                new (&text[i]) char();
            base.size += n;
        }
    }
};
extern EulaArray_140b6be60 DAT_145a676b8;

namespace ModManager {
void FUN_140b4f020();
}

void ModManager::FUN_140b4f020()
{
    if (DAT_145a676b8.alloc.data) {
        DAT_145a676b8.alloc.Deallocate();
        DAT_145a676b8.base.size = 0;
    }
    DAT_145a676b8.AddZeros(DAT_145a676b0);
    DAT_145a67620.Invoke("onEULAPopulated");
}
}   // namespace f4m_140b4f020
#pragma pop_macro("EulaArray_140b6be60")
#pragma pop_macro("ObjectInterface_140b6be60")
#pragma pop_macro("Value_140b6be60")

// @f4 0x140b4f480
namespace f4m_140b4f480 {
void FUN_140b4c350(const char*);
void FUN_140b4f4e0();
extern uint32_t DAT_145a675d4;
extern uint8_t DAT_145a675b5;
extern uint8_t DAT_145a675b6;
extern uint8_t DAT_145a675b7;
extern uint8_t DAT_145aa425d;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_140b4f480()
{
    uint8_t value1 = DAT_145aa425d;
    DAT_145a675b5 = 1;
    if (value1 == 0) {
        uint8_t value2 = DAT_145a675b7;
        if (value2 == 0) {
            uint8_t value3 = DAT_145a675b6;
            if (value3 == 0) {
                FUN_140b4f4e0();
                return true;
            }
            FUN_140b4c350("$Waiting for data...");
            DAT_145a675d4 |= 0x4;
            return false;
        }
        FUN_140b4c350("$Waiting for data...");
        DAT_145a675d4 |= 0x4;
        return false;
    }
    uint8_t value7 = DAT_145a675b6;
    if (value7 == 0) {
        FUN_140b4f4e0();
        return true;
    }
    FUN_140b4c350("$Waiting for data...");
    DAT_145a675d4 |= 0x4;
    return false;
}
}   // namespace f4m_140b4f480

// @f4 0x140b4f4e0
namespace f4m_140b4f4e0 {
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

// The Creation Club menu's movie object.  src: reasoned
extern Scaleform::GFx::Value DAT_145a67600;
// The login movie object.  src: reasoned
extern Scaleform::GFx::Value DAT_145a67620;
// The state flags of the Creation Club menu.  src: reasoned
extern uint32_t DAT_145a675d4;
// The time until the menu may sign in again.  src: reasoned
extern int32_t DAT_145a675c4;
// The wait before signing in again.  src: reasoned
extern const int32_t DAT_14377fea8;

namespace CreationClub {
// CreationClub::CleanupRequests  // src: modding community (Buffout 4 PDB)
void FUN_140b553f0();
// CreationClub::CleanupGFxValues  // src: modding community (Buffout 4 PDB)
void FUN_140b55610();
// CreationClub::CloseCreationClub  // src: modding community (Buffout 4 PDB)
void CloseCreationClub();

// Drops the requests, returns the movies to the login screen and frees the values.
void CloseCreationClub()
{
    FUN_140b553f0();
    DAT_145a67620.Invoke("HideSpinner", 0, 0, 0);
    DAT_145a67600.Invoke("BackToLogin", 0, 0, 0);
    FUN_140b55610();
    DAT_145a675d4 |= 0x10;
    DAT_145a675c4 = DAT_14377fea8;
}
}
}   // namespace f4m_140b4f4e0

// @f4 0x140b4f590
namespace f4m_140b4f590 {
#pragma pack(push,1)
struct Target
{
    char pad000[0x25];
    unsigned short m_a : 8;
    unsigned short m_b : 8;
};
#pragma pack(pop)

extern "C" void* FUN_14204acb0();
extern "C" void FUN_14204cb90(void* a1, void* a2, int a3);
extern "C" void* DAT_1458d0ac8;
extern "C" char DAT_145a675b7;
extern "C" void* DAT_145aa4278;

void FUN_140b4f590()
{
    void* manager = DAT_1458d0ac8;
    void* value = FUN_14204acb0();
    FUN_14204cb90(manager, value, 3);
    if (DAT_145a675b7 != 0)
    {
        Target* p = (Target*)DAT_145aa4278;
        p->m_a = 1;
        p->m_b = 1;
        DAT_145a675b7 = 0;
    }
}
}   // namespace f4m_140b4f590

// @f4 0x140b4f630
namespace f4m_140b4f630 {
struct BSReadWriteLock
{
    void LockForWrite() throw();
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct ImageDownloadRequest
{
    char pad00[0x3c];
    int state;                      // 0x3c
};

struct ImageReceiver
{
};

namespace CreationClub
{
    class DownloadedTextureData : public ImageReceiver
    {
    public:
        char pad00[0x18];
        int inUse;                  // 0x18
        int useCount;               // 0x1c
    };

    DownloadedTextureData* GetFreeDownloadedTexture();
    void ProcessPendingImageLoads();
}

void LoadDownloadedPngForImageReceiver(ImageDownloadRequest* request, ImageReceiver* receiver);

extern BSReadWriteLock DAT_145a67888;
extern BSTArrayHeapAllocator DAT_145a67890;
extern uint32_t DAT_145a678a0;

// src: PC_PDB_2019 0x140b4f630
void CreationClub::ProcessPendingImageLoads()
{
    DAT_145a67888.LockForWrite();
    ImageDownloadRequest** data = (ImageDownloadRequest**)DAT_145a67890.data;
    ImageDownloadRequest** begin = DAT_145a678a0 == 0 ? 0 : data;
    ImageDownloadRequest** end = DAT_145a678a0 == 0 ? 0 : data + DAT_145a678a0;
    for (ImageDownloadRequest** it = begin; it != end; ++it)
    {
        ImageDownloadRequest* request = *it;
        DownloadedTextureData* texture = GetFreeDownloadedTexture();
        if (texture)
        {
            LoadDownloadedPngForImageReceiver(request, texture);
            ++texture->useCount;
            texture->inUse = 1;
            request->state = 2;
        }
        else
        {
            request->state = 3;
        }
    }
    if (DAT_145a67890.data)
    {
        DAT_145a67890.Deallocate();
        DAT_145a678a0 = 0;
    }
    DAT_145a67888.UnlockWrite();
}
}   // namespace f4m_140b4f630

// @f4 0x140b4f710
namespace f4m_140b4f710 {
// A texture the game gives to Scaleform movies by name.  src: PC_PDB_2019 (class name)
class BSScaleformExternalTexture {
public:
    void* pad00[3];
};

// The Creation Club menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // A texture downloaded for the menu.  src: PC_PDB_2019 (class name and layout)
    class DownloadedTextureData {
    public:
        // How the texture is used.  src: PC_PDB_2019 (enum name); values src: reasoned
        enum USAGE : unsigned int {
            kUnused = 2,
            kFreed = 3,
        };

        // src: PC_PDB_2019 (bound names)
        static DownloadedTextureData* GetBestDataToUse(DownloadedTextureData* first, DownloadedTextureData* second);
        void FreeTexture();

        BSScaleformExternalTexture _SFTexture;  // +00
        USAGE _Usage;                           // +18
        unsigned int _UserCount;                // +1C
        unsigned int _CurrAge;                  // +20
    };

    // The menu's 125 texture slots.  src: reasoned
    extern DownloadedTextureData* DAT_145a675e8;

    // src: PC_PDB_2019 (bound name)
    DownloadedTextureData* GetFreeDownloadedTexture();
}

// Picks the texture slot to reuse (a freed one, else the best one, else the oldest unused one), frees its texture
// and returns it.  src: PC_PDB_2019 0x140b4f710
CreationClub::DownloadedTextureData* CreationClub::GetFreeDownloadedTexture()
{
    DownloadedTextureData* textures = DAT_145a675e8;
    DownloadedTextureData* best = 0;
    uint32_t oldest = 0;
    for (uint32_t i = 0; i < 125; ++i) {
        best = DownloadedTextureData::GetBestDataToUse(best, &textures[i]);
        if (best && best->_Usage == DownloadedTextureData::kFreed) {
            break;
        }
        if (textures[oldest]._Usage == DownloadedTextureData::kUnused && textures[oldest]._CurrAge > textures[i]._CurrAge) {
            oldest = i;
        }
    }
    if (!best) {
        best = &textures[oldest];
    }
    if (best) {
        best->FreeTexture();
    }
    return best;
}
}   // namespace f4m_140b4f710

// @f4 0x140b4fea0
namespace f4m_140b4fea0 {
struct Entry {
    uint8_t data[0x28];
};

extern Entry* DAT_145a675e8;
const char* FUN_142114620(Entry* entry);
extern "C" __declspec(dllimport) int __stdcall _stricmp(const char* str1, const char* str2);

static inline bool IsEmpty(const char* s)
{
    return !s || !*s;
}

Entry* FUN_140b4fea0(const char* str)
{
    Entry* result = nullptr;
    for (uint32_t i = 0; !result && i < 0x7d; ++i) {
        Entry* entry = &DAT_145a675e8[i];
        if ((!IsEmpty(FUN_142114620(entry)) && _stricmp(FUN_142114620(entry), str) == 0) ||
            (IsEmpty(FUN_142114620(entry)) && (!str || !*str)))
        {
            result = &DAT_145a675e8[i];
        }
    }
    return result;
}
}   // namespace f4m_140b4fea0

// @f4 0x140b4ff60
namespace f4m_140b4ff60 {
struct MovieValue_140b4ff60 {
    void* objectInterface; 
    uint32_t type;         
    union {
        bool boolean;
        const char* string;
    } data;                
};

struct MenuState_140b4ff60 {
    void* movie;           
    uint32_t flags;        
    uint32_t unk0c;
    void* root;            
};

struct TextureEntry_140b4ff60 {
    uint8_t unk00[0x18];
    uint32_t unk18;        
    uint32_t unk1c;
    uint32_t id;           
};

extern int DAT_145a675d8;

void FUN_1420a8060(void* movie, void* root, const char* name, MovieValue_140b4ff60* value, bool isDisplayObject);
void FUN_1420b9c80(void* objectInterface, MovieValue_140b4ff60* value, const char* data);
TextureEntry_140b4ff60* FUN_140b4fea0(const char* name);

void FUN_140b4ff60(MenuState_140b4ff60* menu)
{
    MovieValue_140b4ff60 value;
    value.objectInterface = 0;
    value.type = 0;
    FUN_1420a8060(menu->movie, menu->root, "imageTextureName", &value, (menu->flags & 0x8F) == 0xA);

    if ((value.type & 0x8F) == 6)
    {
        const char* name;
        if ((uint8_t)(value.type >> 6) & 1)
            name = *(const char**)value.data.string;
        else
            name = value.data.string;

        TextureEntry_140b4ff60* entry = FUN_140b4fea0(name);
        if (entry != 0)
        {
            entry->unk18 = 0;
            entry->id = DAT_145a675d8;
            ++DAT_145a675d8;
        }
    }

    if ((uint8_t)(value.type >> 6) & 1)
        FUN_1420b9c80(value.objectInterface, &value, value.data.string);
}
}   // namespace f4m_140b4ff60
