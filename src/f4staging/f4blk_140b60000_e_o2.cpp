// src/f4staging/f4blk_140b60000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include <functional>

// @f4 0x140b6e190
namespace f4m_140b6e190 {
struct Result1;

struct Result1
{
	void** pVtable;
	unsigned int u8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern unsigned __int64 DAT_1458d0ae8;
extern char DAT_142c4bb83[];
extern char DAT_142d20aa0[];
extern void* DAT_142d20a90[];
void FUN_141b0f450(void*, void*);
void FUN_1412ada60(unsigned __int64, void*, void*, Result1*, unsigned int, unsigned char, unsigned char);

void FUN_140b6e190()
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x10, 0, false));
	if (r1)
	{
	r1->u8 = 0;
	r1->pVtable = DAT_142d20a90;
	}
	FUN_1412ada60(DAT_1458d0ae8, DAT_142c4bb83, DAT_142d20aa0, r1, 0x14, 1, 0);
}
}   // namespace f4m_140b6e190

// @f4 0x140b6e470
namespace f4m_140b6e470 {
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
extern int DAT_145a67a10;
extern const char* DAT_145a67c08;
extern const char DAT_142c4bb83[];
extern const char DAT_142d1f038[];
extern TextureRenderer DAT_1461e0900;

int FUN_140b623a0(ImageDecodeContext* context);
int FUN_140b638c0(PngDecodeState* png, int scan, int requestedComponents);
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

// src: reasoned name from decoding an in-memory PNG and passing the texture to the receiver.
void LoadDownloadedPngTexture(ImageDownloadRequest* request, ImageReceiver* receiver) {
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

    const int isPng = FUN_140b623a0(&context);
    context.next = context.start;
    unsigned char* pixels = nullptr;
    if (isPng) {
        PngDecodeState png;
        png.context = &context;
        unsigned char* unusedPixels;
        if (FUN_140b638c0(&png, 0, 0)) {
            pixels = png.pixels;
            unusedPixels = nullptr;
            width = png.context->width;
            int& components = info.components;
            components = png.context->outputComponents;
            info.height = png.context->height;
        } else {
            unusedPixels = png.pixels;
        }

        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, unusedPixels, false);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, png.expanded, false);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, png.compressed, false);
    } else {
        DAT_145a67c08 = DAT_142d1f038;
    }

    const int height = info.height;
    const int components = info.components;

    if (DAT_145a67a10 && pixels) {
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
}   // namespace f4m_140b6e470

// @f4 0x140b6e8c0
#pragma push_macro("SF_INLINE")
namespace f4m_140b6e8c0 {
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
namespace ModManager {
    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name)
    struct AsyncModRequest;

    // The pending requests, the requests added while the list is being walked, and their lock.  src: reasoned
    extern BSTArray<AsyncModRequest*> DAT_145a67bd0;
    extern BSTArray<AsyncModRequest*> DAT_145a67be8;
    extern BSReadWriteLock DAT_145a67c00;

    // src: PC_PDB_2019 (bound name)
    void AddAsyncRequest_NoCreate(AsyncModRequest* apAddRequest);
}

// Adds a request to the pending list; when this thread already holds the list's lock for writing, the request waits
// in the second list.  src: PC_PDB_2019 0x140b54a80
void ModManager::AddAsyncRequest_NoCreate(AsyncModRequest* apAddRequest)
{
    if (DAT_145a67c00.IsLocked() && DAT_145a67c00.IsWritingThread()) {
        DAT_145a67be8.Add(apAddRequest);
    } else {
        DAT_145a67c00.LockForWrite();
        DAT_145a67bd0.Add(apAddRequest);
        DAT_145a67c00.UnlockWrite();
    }
}
}   // namespace f4m_140b6e8c0
#pragma pop_macro("SF_INLINE")

// @f4 0x140b6e9c0
namespace f4m_140b6e9c0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

void FUN_141b0f450(uint64_t* heap, int* state);
void* FUN_141b0efd0(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);    // src: symbol map (MemoryManager::Allocate)
void* FUN_1400030d0(size_t size);

struct Text_140b6e9c0 {
    Text_140b6e9c0() : data(0), size(0), capacity(0) {}
    char* data;
    uint16_t size;
    uint16_t capacity;
};

namespace ModManager {

// Base of the mod manager's requests; the vtable names are src: RTTI.
struct AsyncModRequest {
    AsyncModRequest(uint64_t id, int kind, void* callback) : unk08(id), kind(kind), unk14(0x145), unk18(callback) {}
    virtual void Unk00();
    void* operator new(size_t size) throw() { return FUN_1400030d0(size); }
    void* operator new(size_t, void* where) throw() { return where; }
    uint64_t unk08;
    int kind;
    int unk14;
    void* unk18;
};

struct DownloadModRequest : AsyncModRequest {
    DownloadModRequest(uint64_t id, int kind, void* callback) : AsyncModRequest(id, kind, callback) {}
    virtual void Unk00();
    Text_140b6e9c0 unk20;
};

struct GetIntRequest : AsyncModRequest {
    GetIntRequest(uint64_t id, int kind, void* callback) : AsyncModRequest(id, kind, callback) {}
    virtual void Unk00();
    int unk20;
};

struct StringStringRequest : AsyncModRequest {
    StringStringRequest(uint64_t id, int kind, void* callback) : AsyncModRequest(id, kind, callback) {}
    virtual void Unk00();
    Text_140b6e9c0 unk20;
    Text_140b6e9c0 unk30;
};

}

struct Request_140b6e9c0;

Request_140b6e9c0* FUN_140b76f90(void* memory, int kind, uint64_t id, void* callback);
Request_140b6e9c0* FUN_140b771f0(void* memory, int kind, uint64_t id, void* callback);
struct Pending_140b6e9c0 {
    Pending_140b6e9c0(void* callback) : unk00(0), flags(6), callback(callback) {}
    void* unk00;
    int flags;
    void* callback;
};

Request_140b6e9c0* FUN_140b77410(void* memory, int kind, uint64_t id, Pending_140b6e9c0* pending, void* extra);
void FUN_140b6e8c0(Request_140b6e9c0* request);

Request_140b6e9c0* FUN_140b6e9c0(int kind, uint64_t id, void* callback)
{
    if (id == (uint64_t)-1)
        return 0;
    Request_140b6e9c0* request;
    switch ((uint32_t)kind) {
    case 11:
        request = (Request_140b6e9c0*)new ModManager::DownloadModRequest(id, kind, callback);
        break;
    case 15:
        {
            void* memory = FUN_1400030d0(0x40);
            request = memory ? FUN_140b76f90(memory, kind, id, callback) : 0;
        }
        break;
    case 16:
    case 17:
        {
            void* memory = FUN_1400030d0(0x180);
            request = memory ? FUN_140b771f0(memory, kind, id, callback) : 0;
        }
        break;
    case 14:
        {
            void* memory = FUN_1400030d0(0x40);
            if (memory) {
                Pending_140b6e9c0 pending(callback);
                request = FUN_140b77410(memory, kind, id, &pending, 0);
            } else {
                request = 0;
            }
        }
        break;
    case 22:
        request = (Request_140b6e9c0*)new ModManager::GetIntRequest(id, kind, callback);
        break;
    case 24:
        request = (Request_140b6e9c0*)new ModManager::StringStringRequest(id, kind, callback);
        break;
    default:
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false);
            request = (Request_140b6e9c0*)new (memory) ModManager::AsyncModRequest(id, kind, callback);
        }
        break;
    }
    FUN_140b6e8c0(request);
    return request;
}
}   // namespace f4m_140b6e9c0

// @f4 0x140b6ed40
namespace f4m_140b6ed40 {
struct Entry
{
    uint8_t unknown000[8];
    void* value;
    uint8_t unknown010[4];
    uint32_t index;
};

extern uint32_t DAT_145a67be0;
extern Entry** DAT_145a67bd0;
extern unsigned char DAT_145a67c00[];

void FUN_141b10930(void* object);
void FUN_141b10bf0(void* object);

void FUN_140b6ed40(uint32_t index, void* value)
{
    FUN_141b10930(&DAT_145a67c00);
    uint32_t count = DAT_145a67be0;
    uint32_t found = -1;
    uint32_t i = 0;
    if (count != 0)
    {
        Entry** entries = DAT_145a67bd0;
        Entry** it = entries;
        do
        {
            if (found != -1)
                break;
            Entry* entry = *it;
            if (entry->value == value)
                found = i;
            ++i;
            ++it;
        } while (i < count);
        if (found != -1)
        {
            Entry* result = entries[found];
            result->index = index;
        }
    }
    FUN_141b10bf0(&DAT_145a67c00);
}
}   // namespace f4m_140b6ed40

// @f4 0x140b6ee70
namespace f4m_140b6ee70 {
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};



template <class T, class Allocator>
class BSTArray : public Allocator
{
public:
    uint32_t uiSize;

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDest) const;
};

namespace BSPlatform
{
    enum BNetResult { BNET_RESULT_OK };
    class BSUserContent
    {
    public:
        uint64_t uiID;
    };
}

struct SearchContentRequest
{
    void* pVTable;
    uint64_t uiRequestID;
    uint32_t eType;
    BSPlatform::BNetResult eResult;
    const char* pKey;
    const char* pText;
    BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator> ContentList;
};

extern BSReadWriteLock DAT_145a67c00;
extern SearchContentRequest** DAT_145a67bd0;
extern uint32_t DAT_145a67be0;

class ModManager
{
public:
    static void SearchContentCallbackFn(BSPlatform::BNetResult aeResult, unsigned __int64 aRequestID, const BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator>& arContentList);
};

static inline uint32_t FindRequest(uint64_t aRequestID)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < DAT_145a67be0 && index == (uint32_t)-1; ++i)
    {
        if (DAT_145a67bd0[i]->uiRequestID == aRequestID)
            index = i;
    }
    return index;
}

// src: PC_PDB_2019 0x140b6ee70
void ModManager::SearchContentCallbackFn(BSPlatform::BNetResult aeResult, unsigned __int64 aRequestID, const BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator>& arContentList)
{
    DAT_145a67c00.LockForRead();
    uint32_t index = FindRequest(aRequestID);
    if (index != (uint32_t)-1)
    {
        arContentList.CopyTo(DAT_145a67bd0[index]->ContentList);
        DAT_145a67bd0[index]->eResult = aeResult;
    }
    DAT_145a67c00.UnlockRead();
}
}   // namespace f4m_140b6ee70

// @f4 0x140b6ef20
#pragma push_macro("SF_INLINE")
namespace f4m_140b6ef20 {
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
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
    // src: PC_PDB_2019 (bound name)
    template <class U, class A>
    bool CopyTo(BSTArray<U, A>& destination) const;
};

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {};
    // A mod's details from Bethesda.net.  src: PC_PDB_2019 (class name)
    class BSUserContent {
    public:
        // src: PC_PDB_2019 (bound name)
        BSUserContent& operator=(const BSUserContent& other);
        uint64_t pad00[0x2c];
    };
    // A legal document from Bethesda.net.  src: PC_PDB_2019 (class name); layout src: reasoned (0x40 bytes)
    class BSLegalDocument {
    public:
        uint64_t pad00[8];
    };
}

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // What a pending request was for.  src: PC_PDB_2019 (enum name)
    enum ASYNC_REQUEST_TYPE {};

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct AsyncModRequest {
        virtual ~AsyncModRequest();
        uint64_t handle;
        ASYNC_REQUEST_TYPE type;
        BSPlatform::BNetResult result;
        const char* contentId;
    };

    // A request that keeps a mod's details for its answer.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct GetDetailsRequest : AsyncModRequest {
        BSPlatform::BSUserContent details;   // +20
    };

    // The pending requests and their lock.  src: reasoned
    extern BSTArray<AsyncModRequest*> DAT_145a67bd0;
    extern BSReadWriteLock DAT_145a67c00;

    // src: PC_PDB_2019 (bound name)
    void GetUGCCallbackFn(BSPlatform::BNetResult aeResult, uint64_t aRequestID, const BSPlatform::BSUserContent& arContent);
}

// Stores a mod's details from Bethesda.net in the pending request they belong to.  src: PC_PDB_2019 0x140b6ef20
void ModManager::GetUGCCallbackFn(BSPlatform::BNetResult aeResult, uint64_t aRequestID, const BSPlatform::BSUserContent& arContent)
{
    DAT_145a67c00.LockForRead();
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < DAT_145a67bd0.size; ++i) {
        if (index != (uint32_t)-1) {
            break;
        }
        if (DAT_145a67bd0[i]->handle == aRequestID) {
            index = i;
        }
    }
    if (index != (uint32_t)-1) {
        static_cast<GetDetailsRequest*>(DAT_145a67bd0[index])->details = arContent;
        DAT_145a67bd0[index]->result = aeResult;
    }
    DAT_145a67c00.UnlockRead();
}
}   // namespace f4m_140b6ef20
#pragma pop_macro("SF_INLINE")

// @f4 0x140b6efd0
#pragma push_macro("SF_INLINE")
namespace f4m_140b6efd0 {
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
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
    // src: PC_PDB_2019 (bound name)
    template <class U, class A>
    bool CopyTo(BSTArray<U, A>& destination) const;
};

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {};
    // A mod's details from Bethesda.net.  src: PC_PDB_2019 (class name)
    class BSUserContent {
    public:
        // src: PC_PDB_2019 (bound name)
        BSUserContent& operator=(const BSUserContent& other);
        uint64_t pad00[0x2c];
    };
    // A legal document from Bethesda.net.  src: PC_PDB_2019 (class name); layout src: reasoned (0x40 bytes)
    class BSLegalDocument {
    public:
        uint64_t pad00[8];
    };
}

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // What a pending request was for.  src: PC_PDB_2019 (enum name)
    enum ASYNC_REQUEST_TYPE {};

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct AsyncModRequest {
        virtual ~AsyncModRequest();
        uint64_t handle;
        ASYNC_REQUEST_TYPE type;
        BSPlatform::BNetResult result;
        const char* contentId;
    };

    // A request that keeps a mod's details for its answer.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct GetDetailsRequest : AsyncModRequest {
        BSPlatform::BSUserContent details;   // +20
    };

    // The pending requests and their lock.  src: reasoned
    extern BSTArray<AsyncModRequest*> DAT_145a67bd0;
    extern BSReadWriteLock DAT_145a67c00;

    // The legal documents shown on the EULA screen.  src: reasoned
    extern BSTArray<BSPlatform::BSLegalDocument> DAT_145a67b00;

    // src: PC_PDB_2019 (bound name)
    void GetLegalDocsCallbackFn(BSPlatform::BNetResult aeResult, uint64_t aRequestID,
                                const BSTArray<BSPlatform::BSLegalDocument>& arDocumentList);
}

// Keeps the legal documents from Bethesda.net and marks their pending request answered.  src: PC_PDB_2019 0x140b6efd0
void ModManager::GetLegalDocsCallbackFn(BSPlatform::BNetResult aeResult, uint64_t aRequestID,
                                        const BSTArray<BSPlatform::BSLegalDocument>& arDocumentList)
{
    DAT_145a67c00.LockForRead();
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < DAT_145a67bd0.size; ++i) {
        if (index != (uint32_t)-1) {
            break;
        }
        if (DAT_145a67bd0[i]->handle == aRequestID) {
            index = i;
        }
    }
    if (index != (uint32_t)-1) {
        if (arDocumentList.size) {
            arDocumentList.CopyTo(DAT_145a67b00);
        }
        DAT_145a67bd0[index]->result = aeResult;
    }
    DAT_145a67c00.UnlockRead();
}
}   // namespace f4m_140b6efd0
#pragma pop_macro("SF_INLINE")
