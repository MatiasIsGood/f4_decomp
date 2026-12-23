// src/f4staging/f4blk_140b50000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <functional>
#include <new>

// @f4 0x140b54520
#pragma push_macro("SF_INLINE")
namespace f4m_140b54520 {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};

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
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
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
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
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

}  // namespace GFx
}  // namespace Scaleform




// The engine's reader-writer lock.  src: PC_PDB_2019 (class name)
class BSReadWriteLock {
public:
    // src: PC_PDB_2019 (bound names)
    void LockForRead();
    void UnlockRead();
    uint32_t threadID;
    volatile int lockValue;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
};

// The Creation Club menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct AsyncModRequest {
        virtual ~AsyncModRequest();
        uint64_t handle;
    };

    // The pending requests and the requests not sent yet.  src: reasoned
    extern BSTArray<AsyncModRequest*> DAT_145a67850;
    extern BSTArray<AsyncModRequest*> DAT_145a67868;

    // src: PC_PDB_2019 (bound name)
    AsyncModRequest* GetAsyncRequestByID(uint64_t aReqID);
}

// The pending or queued request with the given handle, or null.  src: PC_PDB_2019 0x140b54520
CreationClub::AsyncModRequest* CreationClub::GetAsyncRequestByID(uint64_t aReqID)
{
    AsyncModRequest* request = 0;
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < DAT_145a67850.size; ++i) {
        if (index != (uint32_t)-1) {
            break;
        }
        if (DAT_145a67850[i]->handle == aReqID) {
            index = i;
        }
    }
    if (index != (uint32_t)-1) {
        request = DAT_145a67850[index];
    } else {
        index = (uint32_t)-1;
        for (uint32_t i = 0; i < DAT_145a67868.size; ++i) {
            if (index != (uint32_t)-1) {
                break;
            }
            if (DAT_145a67868[i]->handle == aReqID) {
                index = i;
            }
        }
        if (index != (uint32_t)-1) {
            request = DAT_145a67868[index];
        }
    }
    return request;
}
}   // namespace f4m_140b54520
#pragma pop_macro("SF_INLINE")

// @f4 0x140b545e0
namespace f4m_140b545e0 {
// src: reasoned name from the downloaded image name and encoded payload.
struct ImageDownloadRequest {
    const void* vtable;
    uintptr_t reservedRequestHeader1;
    uintptr_t reservedRequestHeader2;
    uintptr_t reservedRequestHeader3;
    const char* name;
    uintptr_t reservedRequestHeader4;
    unsigned char* data;
    int size;
};

struct ImageReceiver;
struct TextureRenderer;
struct RendererTexture;

// src: reasoned name from the renderer texture stored in this object.
struct LoadedTexture {
    const void* vtable;
    uintptr_t reservedTextureHeader1;
    uintptr_t reservedTextureHeader2;
    uintptr_t reservedTextureHeader3;
    uintptr_t reservedTextureHeader4;
    uintptr_t reservedTextureHeader5;
    uintptr_t reservedTextureHeader6;
    RendererTexture* rendererTexture;
};

// src: reasoned names from the decoder's memory stream and PNG work buffers.
struct ImageCallbacks {
    int (*read)(void*, char*, int);
    void (*skip)(void*, int);
    int (*eof)(void*);
};

struct ImageDecodeContext {
    unsigned int width;
    unsigned int height;
    int inputComponents;
    int outputComponents;
    ImageCallbacks callbacks;
    void* callbackUserData;
    int readFromCallbacks;
    int bufferLength;
    unsigned char callbackBuffer[128];
    const unsigned char* next;
    const unsigned char* end;
    const unsigned char* start;
};

struct PngDecodeState {
    ImageDecodeContext* context;
    unsigned char* compressed;
    unsigned char* expanded;
    unsigned char* pixels;
};

// src: reasoned name from the aligned allocation holding the pixel copy.
typedef unsigned char* AlignedPixelBuffer;

// src: reasoned name from the BSFixedString constructor and destructor.
typedef const char* FixedStringStorage;

// src: RTTI.
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern int DAT_145a675e4;
extern const char* DAT_145a678a8;
extern const char DAT_142c4bb83[];
extern const char DAT_142d1f038[];
extern TextureRenderer DAT_1461e0900;

int FUN_140b48e60(ImageDecodeContext* context);
int FUN_140b4a380(PngDecodeState* png, int scan, int requestedComponents);
void FUN_141b0ecc0(AlignedPixelBuffer* buffer, size_t size, int alignment);
void FUN_141b0ed40(AlignedPixelBuffer* buffer);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_141b0f450(MemoryManager* manager, int* state);
FixedStringStorage* FUN_141b41d40(FixedStringStorage* name, const char* text);
void FUN_141b41e60(FixedStringStorage* name);
LoadedTexture* FUN_141ba5220(const FixedStringStorage* name, void* source, bool dynamic);
RendererTexture* FUN_141d0ee30(TextureRenderer* renderer, int width, int height, const void* pixels,
                              bool generateMipmaps, bool renderTarget, int mipLevels, int format, bool dynamic);
void FUN_142114450(ImageReceiver* receiver, LoadedTexture* texture);
void FUN_142114570(ImageReceiver* receiver);

// src: reasoned name from the decoder's row count and pixel component count.
struct DecodedImageInfo {
    int height;
    int components;
};

// src: reasoned from PNG decoding and passing the loaded texture to the UI receiver.
void LoadDownloadedPngForImageReceiver(ImageDownloadRequest* request, ImageReceiver* receiver) {
    if (!request || !receiver) {
        return;
    }

    int width = 0;
    ImageDecodeContext context;
    const unsigned char* data = request->data;
    context.start = data;
    DecodedImageInfo info;
    info.height = 0;
    info.components = 0;
    context.callbacks.read = nullptr;
    context.readFromCallbacks = 0;
    context.end = data + request->size;
    context.next = data;

    const int isPng = FUN_140b48e60(&context);
    context.next = context.start;
    unsigned char* pixels = nullptr;
    if (isPng) {
        PngDecodeState png;
        png.context = &context;
        unsigned char* decoderOwnedPixels;
        if (FUN_140b4a380(&png, 0, 0)) {
            pixels = png.pixels;
            decoderOwnedPixels = nullptr;
            width = png.context->width;
            int& components = info.components;
            components = png.context->outputComponents;
            info.height = png.context->height;
        } else {
            decoderOwnedPixels = png.pixels;
        }

        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, decoderOwnedPixels, false);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, png.expanded, false);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, png.compressed, false);
    } else {
        DAT_145a678a8 = DAT_142d1f038;
    }

    const int height = info.height;
    const int components = info.components;

    if (DAT_145a675e4 && pixels) {
        const int halfHeight = height >> 1;
        for (int row = 0; row < halfHeight; ++row) {
            for (int column = 0; column < width; ++column) {
                for (int channel = 0; channel < components; ++channel) {
                    const ptrdiff_t bottom =
                        ((static_cast<ptrdiff_t>(height) - row - 1) * width + column) * components + channel;
                    const ptrdiff_t top = (static_cast<ptrdiff_t>(row) * width + column) * components + channel;
                    const unsigned char sample = pixels[top];
                    pixels[top] = pixels[bottom];
                    pixels[bottom] = sample;
                }
            }
        }
    }

    const size_t size = components * height * width;
    AlignedPixelBuffer buffer;
    FUN_141b0ecc0(&buffer, size, 8);
    memcpy_s(buffer, size, pixels, size);

    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, pixels, false);

    LoadedTexture* texture;
    {
        FixedStringStorage name;
        const char* textureName = request->name ? request->name : DAT_142c4bb83;
        texture = FUN_141ba5220(FUN_141b41d40(&name, textureName), nullptr, false);
        FUN_141b41e60(&name);
    }

    const int rgbaComponents = 4;
    const int rgba8UnormFormat = 28;
    if (components == rgbaComponents) {
        texture->rendererTexture =
            FUN_141d0ee30(&DAT_1461e0900, width, height, buffer, false, false, 0, rgba8UnormFormat, false);
    }

    FUN_142114450(receiver, texture);
    FUN_142114570(receiver);

    void* encodedData = request->data;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, encodedData, false);
    FUN_141b0ed40(&buffer);
}
}   // namespace f4m_140b545e0

// @f4 0x140b54a80
#pragma push_macro("SF_INLINE")
namespace f4m_140b54a80 {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};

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
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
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
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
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

}  // namespace GFx
}  // namespace Scaleform




// The engine's reader-writer lock.  src: PC_PDB_2019 (class name)
class BSReadWriteLock {
public:
    // src: PC_PDB_2019 (bound names)
    void LockForWrite();
    void UnlockWrite();
    bool IsWritingThread();
    bool IsLocked() const { return (lockValue & 0x0FFFFFFF) != 0; }
    uint32_t threadID;
    volatile int lockValue;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        if (index != (uint32_t)-1) {
            new (&static_cast<T*>(data)[index]) T(item);
        }
        return index;
    }
};

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name)
    struct AsyncModRequest;

    // The pending requests, the requests added while the list is being walked, and their lock.  src: reasoned
    extern BSTArray<AsyncModRequest*> DAT_145a67850;
    extern BSTArray<AsyncModRequest*> DAT_145a67868;
    extern BSReadWriteLock DAT_145a67880;

    // src: PC_PDB_2019 (bound name)
    void AddAsyncRequest_NoCreate(AsyncModRequest* apAddRequest);
}

// Adds a request to the pending list; when this thread already holds the list's lock for writing, the request waits
// in the second list.  src: PC_PDB_2019 0x140b54a80
void CreationClub::AddAsyncRequest_NoCreate(AsyncModRequest* apAddRequest)
{
    if (DAT_145a67880.IsLocked() && DAT_145a67880.IsWritingThread()) {
        DAT_145a67868.Add(apAddRequest);
    } else {
        DAT_145a67880.LockForWrite();
        DAT_145a67850.Add(apAddRequest);
        DAT_145a67880.UnlockWrite();
    }
}
}   // namespace f4m_140b54a80
#pragma pop_macro("SF_INLINE")

// @f4 0x140b54e20
namespace f4m_140b54e20 {
extern "C" void* DAT_145a679f0;
extern "C" void FUN_142572dd0(void* self);
extern "C" void FUN_140b4c350(const char* text);
extern "C" void* FUN_1414813f0();
extern "C" void FUN_140b4b910();
extern "C" void FUN_14292c700(void* self);

extern "C" void FUN_140b54e20()
{
    FUN_142572dd0(DAT_145a679f0);
    FUN_140b4c350("$Logging you in...");
    void* obj = FUN_1414813f0();
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0xA8) = reinterpret_cast<void*>(&FUN_140b4b910);
    void* obj2 = FUN_1414813f0();
    FUN_14292c700(obj2);
}
}   // namespace f4m_140b54e20

// @f4 0x140b54e70
namespace f4m_140b54e70 {
// src: PDB 1.10.155
struct BSGameDataSystemUtility {
    void* __vftable;
    bool bBootCheck;
    bool bIsActive;
    bool bNewGameData;
    uint32_t eGameDataStatus_;
    char cGameDataDir[1055];
    unsigned int _TotalModSpaceKB;
    unsigned int uiErrNeedSizeKB;
    const char** pcCacheDrivePartitionPrefixesA;
    unsigned int uiNumCacheDrivePartitions;
    unsigned int uiAppType;
    unsigned int uiAttributes;
    char cModsStagingDirectory[260];
};

// src: PDB 1.10.155
struct FixedLengthMemoryManagementPol_260 {
    char pMemberString[260];
};

// src: PDB 1.10.155
struct BSStaticStringT_260 : FixedLengthMemoryManagementPol_260 {
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;

    BSStaticStringT_260() : pString(nullptr), sLen(0), sMaxLen(0) {}
};

extern const char DAT_142c4bb83[];
extern const char DAT_142c57a60[];  // "%s%s"
extern const char DAT_142d1f5ec[];  // "%sdata"
extern const char DAT_142d1f5f4[];  // "%s%s/"
extern const char* DAT_14377e808;
extern unsigned char DAT_145a676d0[];

extern BSGameDataSystemUtility* FUN_14292ca40();
extern void FUN_140046b70(void* dst, const char* fmt, ...);
extern bool FUN_141b56bd0(const char* path);
extern void FUN_14006e490(void* dst, const char* fmt, ...);

// CreationClub::InitCreationStagingFolders // src: PDB 1.10.155
void FUN_140b54e70(void* this_ptr) {
    const char* str = DAT_14377e808;
    BSStaticStringT_260 strPath;
    BSGameDataSystemUtility* utility = FUN_14292ca40();
    FUN_140046b70(&strPath, DAT_142c57a60, utility->cModsStagingDirectory, str);
    const char* fallback = DAT_142c4bb83;
    const char* pString = strPath.pString != nullptr ? strPath.pString : fallback;
    FUN_141b56bd0(pString);
    utility = FUN_14292ca40();
    FUN_140046b70(&strPath, DAT_142d1f5ec, utility->cModsStagingDirectory);
    pString = strPath.pString != nullptr ? strPath.pString : fallback;
    FUN_141b56bd0(pString);
    const char* downloadDir = DAT_14377e808;
    utility = FUN_14292ca40();
    FUN_14006e490(DAT_145a676d0, DAT_142d1f5f4, utility->cModsStagingDirectory, downloadDir);
}
}   // namespace f4m_140b54e70
