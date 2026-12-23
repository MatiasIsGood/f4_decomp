// src/f4staging/f4blk_142040000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <d3d11.h>
#include "MemoryManager.h"
#include "Setting.h"
#include <memory>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include <utility>

// @f4 0x14204f300
namespace f4m_14204f300 {
namespace Scaleform {
class MemoryHeap {
    struct AllocInfo;
    struct VTable {
        void* management[10];
        void* (*Alloc)(MemoryHeap*, size_t, const AllocInfo*);
    };
    const VTable* methods;

public:
    void* Alloc(size_t size) { return methods->Alloc(this, size, nullptr); }
};
}
extern "C" Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {
namespace Render {
class DepthStencilBuffer {
public:
    virtual ~DepthStencilBuffer();
    virtual void AddRef();
    virtual void Release();
};
namespace D3D1x {
class RenderTargetData;
}
class RenderBuffer {
    unsigned char bufferState[0x20];

public:
    D3D1x::RenderTargetData* pRenderTargetData;
};

namespace D3D1x {
class RenderTargetData {
public:
    static void UpdateData(RenderBuffer* buffer, ID3D11View* renderTargetView, DepthStencilBuffer* depthStencil,
                           ID3D11View* depthStencilView);
    static void* operator new(size_t size) { return DAT_146577eb0->Alloc(size); }
    static void operator delete(void* storage);

private:
    RenderTargetData(RenderBuffer*, ID3D11View*, DepthStencilBuffer*, ID3D11View*);

    const void* vtable;
    RenderBuffer* buffer;
    DepthStencilBuffer* depthStencil;
    void* auxiliaryData;
    ID3D11View* renderTargetView;
    ID3D11View* depthStencilView;
};
static_assert(sizeof(RenderTargetData) == 0x30, "render target data allocation size");

// src: PC_PDB_2019 0x14204f300
void RenderTargetData::UpdateData(RenderBuffer* buffer, ID3D11View* renderTargetView, DepthStencilBuffer* depthStencil,
                                  ID3D11View* depthStencilView) {
    if (buffer) {
        RenderTargetData* data = buffer->pRenderTargetData;
        if (!data) {
            buffer->pRenderTargetData = new RenderTargetData(buffer, renderTargetView, depthStencil, depthStencilView);
        } else {
            if (renderTargetView)
                renderTargetView->AddRef();
            if (depthStencilView)
                depthStencilView->AddRef();
            if (data->renderTargetView)
                data->renderTargetView->Release();
            if (data->depthStencilView)
                data->depthStencilView->Release();
            if (depthStencil)
                depthStencil->AddRef();
            if (data->depthStencil)
                data->depthStencil->Release();
            data->depthStencil = depthStencil;
            data->depthStencilView = depthStencilView;
            data->renderTargetView = renderTargetView;
        }
    }
}
}
}
}
}   // namespace f4m_14204f300

// @f4 0x14204f420
namespace f4m_14204f420 {
namespace Scaleform {

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b(); virtual void v0c(); virtual void v0d();
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info);   // slot 14
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform { namespace Render {

class MappedTextureBase
{
public:
    virtual ~MappedTextureBase();
    char data[0xd8 - 8];
};

namespace D3D1x {

class MappedTexture : public MappedTextureBase
{
public:
    MappedTexture();
    static void* operator new(size_t size, const void* thisPtr)
    {
        AllocInfo info(72);
        return DAT_146577eb0->AllocAutoHeap(thisPtr, size, &info);
    }
    static void operator delete(void*, const void*) {}
};

class TextureManager
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b(); virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual MappedTextureBase* createMappedTexture();    // slot 24
};

// src: PC_PDB_2019 0x14204f420
MappedTextureBase* TextureManager::createMappedTexture()
{
    return new (this) MappedTexture();
}

} } }
}   // namespace f4m_14204f420

// @f4 0x14204f590
namespace f4m_14204f590 {
// src: PC_PDB_2019 0x14204f590

namespace BSStringPool {
    class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;   // 0x0
};

enum UI_MESSAGE_TYPE {};

class UIMessage {
protected:
    UIMessage();
public:
    virtual ~UIMessage();
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

    unsigned char unknown8[0x18 - 8];
};

class IUIMessageData : public UIMessage {
};

template <class T, int A, class P>
class BSStringT;
class DynamicMemoryManagementPol;

class BSUIMessageData : public IUIMessageData {
public:
    BSUIMessageData() : pString(0), fData(0.0f) {}
    virtual ~BSUIMessageData();

    static void SendUIMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, unsigned int auiData);

    BSStringT<char, -1, DynamicMemoryManagementPol>* pString;   // 0x18
    BSFixedString FixedString;                                 // 0x20
    union {
        unsigned int uiData;
        void* pData;
        float fData;
        bool bData;
    };                                                         // 0x28
};

class UIMessageQueue {
public:
    template <class T>
    void AddMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, std::unique_ptr<T>& apData);
};

extern UIMessageQueue* DAT_1458d0ac8;   // the queue singleton
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
void BSUIMessageData::SendUIMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, unsigned int auiData)
{
    MemoryContextScope Context(0x42);
    if (DAT_1458d0ac8) {
        BSUIMessageData* p = new BSUIMessageData;
        p->uiData = auiData;
        std::unique_ptr<BSUIMessageData> pdata(p);
        DAT_1458d0ac8->AddMessage(arMenuName, aeType, pdata);
    }
}
}   // namespace f4m_14204f590

// @f4 0x14204f6a0
namespace f4m_14204f6a0 {
// src: PC_PDB_2019 0x14204f6a0

namespace BSStringPool {
    class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arString);

    BSStringPool::Entry* pData;   // 0x0
};

enum UI_MESSAGE_TYPE {};

class UIMessage {
protected:
    UIMessage();
public:
    virtual ~UIMessage();
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

    unsigned char unknown8[0x18 - 8];
};

class IUIMessageData : public UIMessage {
};

template <class T, int A, class P>
class BSStringT;
class DynamicMemoryManagementPol;

class BSUIMessageData : public IUIMessageData {
public:
    BSUIMessageData() : pString(0), fData(0.0f) {}
    virtual ~BSUIMessageData();

    static void SendUIStringMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, const BSFixedString& arFixedString);

    BSStringT<char, -1, DynamicMemoryManagementPol>* pString;   // 0x18
    BSFixedString FixedString;                                 // 0x20
    union {
        unsigned int uiData;
        void* pData;
        float fData;
        bool bData;
    };                                                         // 0x28
};

class UIMessageQueue {
public:
    template <class T>
    void AddMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, std::unique_ptr<T>& apData);
};

extern UIMessageQueue* DAT_1458d0ac8;   // the queue singleton
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
void BSUIMessageData::SendUIStringMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, const BSFixedString& arFixedString)
{
    MemoryContextScope Context(0x42);
    if (DAT_1458d0ac8) {
        std::unique_ptr<BSUIMessageData> pdata(new BSUIMessageData);
        pdata->FixedString = arFixedString;
        DAT_1458d0ac8->AddMessage(arMenuName, aeType, pdata);
    }
}
}   // namespace f4m_14204f6a0

// @f4 0x14204f7c0
namespace f4m_14204f7c0 {
// src: PC_PDB_2019 0x14204f7c0

namespace BSStringPool {
    class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arString);

    BSStringPool::Entry* pData;   // 0x0
};

enum UI_MESSAGE_TYPE {};

class UIMessage {
protected:
    UIMessage();
public:
    virtual ~UIMessage();
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

    unsigned char unknown8[0x18 - 8];
};

class IUIMessageData : public UIMessage {
};

template <class T, int A, class P>
class BSStringT;
class DynamicMemoryManagementPol;

class BSUIMessageData : public IUIMessageData {
public:
    BSUIMessageData() : pString(0), fData(0.0f) {}
    virtual ~BSUIMessageData();

    static void SendUIStringBoolMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, const BSFixedString& arFixedString, bool abBoolData);

    BSStringT<char, -1, DynamicMemoryManagementPol>* pString;   // 0x18
    BSFixedString FixedString;                                 // 0x20
    union {
        unsigned int uiData;
        void* pData;
        float fData;
        bool bData;
    };                                                         // 0x28
};

class UIMessageQueue {
public:
    template <class T>
    void AddMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, std::unique_ptr<T>& apData);
};

extern UIMessageQueue* DAT_1458d0ac8;   // the queue singleton
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
void BSUIMessageData::SendUIStringBoolMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, const BSFixedString& arFixedString, bool abBoolData)
{
    MemoryContextScope Context(0x42);
    if (DAT_1458d0ac8) {
        BSUIMessageData* p = new BSUIMessageData;
        std::unique_ptr<BSUIMessageData> pdata(p);
        p->FixedString = arFixedString;
        p->bData = abBoolData;
        DAT_1458d0ac8->AddMessage(arMenuName, aeType, pdata);
    }
}
}   // namespace f4m_14204f7c0

// @f4 0x14204f8f0
namespace f4m_14204f8f0 {
// src: PC_PDB_2019 0x14204f8f0

namespace BSStringPool {
    class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arString);

    BSStringPool::Entry* pData;   // 0x0
};

enum UI_MESSAGE_TYPE {};

class UIMessage {
protected:
    UIMessage();
public:
    virtual ~UIMessage();
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

    unsigned char unknown8[0x18 - 8];
};

class IUIMessageData : public UIMessage {
};

template <class T, int A, class P>
class BSStringT;
class DynamicMemoryManagementPol;

class BSUIMessageData : public IUIMessageData {
public:
    BSUIMessageData() : pString(0), fData(0.0f) {}
    virtual ~BSUIMessageData();

    static void SendUIStringUIntMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, const BSFixedString& arFixedString, unsigned int auiData);

    BSStringT<char, -1, DynamicMemoryManagementPol>* pString;   // 0x18
    BSFixedString FixedString;                                 // 0x20
    union {
        unsigned int uiData;
        void* pData;
        float fData;
        bool bData;
    };                                                         // 0x28
};

class UIMessageQueue {
public:
    template <class T>
    void AddMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, std::unique_ptr<T>& apData);
};

extern UIMessageQueue* DAT_1458d0ac8;   // the queue singleton
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
void BSUIMessageData::SendUIStringUIntMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, const BSFixedString& arFixedString, unsigned int auiData)
{
    MemoryContextScope Context(0x42);
    if (DAT_1458d0ac8) {
        BSUIMessageData* p = new BSUIMessageData;
        std::unique_ptr<BSUIMessageData> pdata(p);
        p->FixedString = arFixedString;
        p->uiData = auiData;
        DAT_1458d0ac8->AddMessage(arMenuName, aeType, pdata);
    }
}
}   // namespace f4m_14204f8f0

// @f4 0x14204fa20
namespace f4m_14204fa20 {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString&);
private:
    const char* data;
};

enum UI_MESSAGE_TYPE {};

class UIMessage {
public:
    virtual ~UIMessage();
    virtual void* GetData();
    virtual const void* GetData() const;
protected:
    UIMessage();
private:
    BSFixedString menuName;
    UI_MESSAGE_TYPE type;
};

class UIMessageQueue {
public:
    template <class T>
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type, std::unique_ptr<T>& message);
};

class MemoryManager {
public:
    static MemoryManager& GetSingleton();
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* block, bool aligned);
protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern UIMessageQueue* DAT_1458d0ac8;
extern __declspec(thread) unsigned int DAT_146a8c9c0;

inline MemoryManager& MemoryManager::GetSingleton() {
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(unsigned int replacement) : previous(DAT_146a8c9c0) {
        DAT_146a8c9c0 = replacement;
    }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = previous; }
private:
    unsigned int previous;
};

class BSUIMessageData : public UIMessage {
public:
    BSUIMessageData() : argument(0) { value.integer = 0; }
    virtual ~BSUIMessageData();
    virtual void* GetData();
    virtual const void* GetData() const;
    void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    void operator delete(void* ptr) { MemoryManager::GetSingleton().Deallocate(ptr, false); }

    static void SendUIStringFloatMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type,
                                         const BSFixedString& text, float number);
private:
    void* argument;
    BSFixedString string;
    union {
        unsigned int integer;
        float number;
        void* pointer;
    } value;
};
static_assert(sizeof(BSUIMessageData) == 0x30, "UI message allocation layout");

// src: PC_PDB_2019 0x14204fa20
void BSUIMessageData::SendUIStringFloatMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type,
                                               const BSFixedString& text, float number) {
    ScopedMemoryContext memoryContext(0x42);
    if (DAT_1458d0ac8) {
        BSUIMessageData* data = new BSUIMessageData;
        std::unique_ptr<BSUIMessageData> message(data);
        data->string = text;
        data->value.number = number;
        DAT_1458d0ac8->AddMessage(menu, type, message);
    }
}
}   // namespace f4m_14204fa20

// @f4 0x14204fb60
namespace f4m_14204fb60 {
// src: PC_PDB_2019 0x14204fb60

namespace BSStringPool {
    class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;   // 0x0
};

enum UI_MESSAGE_TYPE {};

class UIMessage {
protected:
    UIMessage();
public:
    virtual ~UIMessage();
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

    unsigned char unknown8[0x18 - 8];
};

class IUIMessageData : public UIMessage {
};

template <class T, int A, class P>
class BSStringT;
class DynamicMemoryManagementPol;

class BSUIMessageData : public IUIMessageData {
public:
    BSUIMessageData() : pString(0), fData(0.0f) {}
    virtual ~BSUIMessageData();

    static void SendUIBoolMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, bool abFlag);

    BSStringT<char, -1, DynamicMemoryManagementPol>* pString;   // 0x18
    BSFixedString FixedString;                                 // 0x20
    union {
        unsigned int uiData;
        void* pData;
        float fData;
        bool bData;
    };                                                         // 0x28
};

class UIMessageQueue {
public:
    template <class T>
    void AddMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, std::unique_ptr<T>& apData);
};

extern UIMessageQueue* DAT_1458d0ac8;   // the queue singleton
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
void BSUIMessageData::SendUIBoolMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, bool abFlag)
{
    MemoryContextScope Context(0x42);
    if (DAT_1458d0ac8) {
        BSUIMessageData* p = new BSUIMessageData;
        p->bData = abFlag;
        std::unique_ptr<BSUIMessageData> pdata(p);
        DAT_1458d0ac8->AddMessage(arMenuName, aeType, pdata);
    }
}
}   // namespace f4m_14204fb60

// @f4 0x14204fc80
namespace f4m_14204fc80 {
// src: PC_PDB_2019 0x14204fc80

namespace BSStringPool {
    class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;   // 0x0
};

enum UI_MESSAGE_TYPE {};

class UIMessage {
protected:
    UIMessage();
public:
    virtual ~UIMessage();
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

    unsigned char unknown8[0x18 - 8];
};

class IUIMessageData : public UIMessage {
};

template <class T, int A, class P>
class BSStringT;
class DynamicMemoryManagementPol;

class BSUIMessageData : public IUIMessageData {
public:
    BSUIMessageData() : pString(0), fData(0.0f) {}
    virtual ~BSUIMessageData();

    static void SendUIPtrMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, void* apData);

    BSStringT<char, -1, DynamicMemoryManagementPol>* pString;   // 0x18
    BSFixedString FixedString;                                 // 0x20
    union {
        unsigned int uiData;
        void* pData;
        float fData;
        bool bData;
    };                                                         // 0x28
};

class UIMessageQueue {
public:
    template <class T>
    void AddMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, std::unique_ptr<T>& apData);
};

extern UIMessageQueue* DAT_1458d0ac8;   // the queue singleton
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
void BSUIMessageData::SendUIPtrMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, void* apData)
{
    MemoryContextScope Context(0x42);
    if (DAT_1458d0ac8) {
        BSUIMessageData* p = new BSUIMessageData;
        p->pData = apData;
        std::unique_ptr<BSUIMessageData> pdata(p);
        DAT_1458d0ac8->AddMessage(arMenuName, aeType, pdata);
    }
}
}   // namespace f4m_14204fc80

// @f4 0x14204fd90
namespace f4m_14204fd90 {
class BSFixedString;
namespace Scaleform {
namespace GFx {
class Event;
}
}

enum UI_MESSAGE_TYPE { kScaleformEvent = 5 };

extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;

class MemoryManager {
protected:
    static void UpdateInitState(char* storage, unsigned int* state);

public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);
};

class MemoryContext {
public:
    explicit MemoryContext(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }

private:
    uint32_t previous;
};

class UIMessage {
protected:
    UIMessage();

public:
    virtual ~UIMessage();

private:
    char messageData[0x10];
};

class IUIMessageData : public UIMessage {
public:
    static void* operator new(size_t size)
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }
    static void operator delete(void* storage);
};

class BSUIScaleformData : public IUIMessageData {
public:
    BSUIScaleformData() : event(nullptr) {}
    virtual ~BSUIScaleformData();
    static void SendUIScaleformEvent(const BSFixedString& menu, Scaleform::GFx::Event* event);

private:
    Scaleform::GFx::Event* event;
};

class UIMessageQueue {
public:
    template <class T>
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type, std::unique_ptr<T>& data);
};

extern "C" UIMessageQueue* DAT_1458d0ac8;

// src: PC_PDB_2019 0x14204fd90
void BSUIScaleformData::SendUIScaleformEvent(const BSFixedString& menu, Scaleform::GFx::Event* event)
{
    enum { kUIMemoryContext = 0x42 };
    MemoryContext context(kUIMemoryContext);
    if (DAT_1458d0ac8) {
        std::unique_ptr<BSUIScaleformData> data(new BSUIScaleformData);
        if (data) {
            data->event = event;
            DAT_1458d0ac8->AddMessage(menu, kScaleformEvent, data);
        }
    }
}
}   // namespace f4m_14204fd90

// @f4 0x14204fee0
namespace f4m_14204fee0 {
class BSFixedString;
enum UI_MESSAGE_TYPE : int {};

class UIMessage {
public:
    virtual ~UIMessage();
    void SetMenuAndType(const BSFixedString& menu, UI_MESSAGE_TYPE type);

private:
    unsigned char messageData[0x10];
};
class IUIMessageData : public UIMessage {
public:
    static void operator delete(void* storage);
};
class BSUIScaleformData : public IUIMessageData {};

template <unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    void* GetData() { return usesLocalStorage ? local : heap; }
    uint32_t GetCapacity() const { return capacity; }

private:
    uint32_t capacity : 31;
    uint32_t usesLocalStorage : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    void PushBack(T&& value) {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        const uint32_t index = AddUninitialized(allocator, this->GetCapacity(), sizeof(T));
        new (static_cast<T*>(this->GetData()) + index) T(std::move(value));
    }
};

class UIMessageQueue {
public:
    template <class T> void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type, std::unique_ptr<T>& data);

private:
    void* queueState;
    BSTArray<std::unique_ptr<UIMessage>, BSTSmallArrayHeapAllocator<512>> messages;
    BSSpinLock lock;
};

// src: PC_PDB_2019 0x14204fee0
template <> void UIMessageQueue::AddMessage<BSUIScaleformData>(const BSFixedString& menu, UI_MESSAGE_TYPE type,
                                                               std::unique_ptr<BSUIScaleformData>& data) {
    BSAutoLock<BSSpinLock> guard(lock);
    data->SetMenuAndType(menu, type);
    messages.PushBack(std::unique_ptr<UIMessage>(data.release()));
}
}   // namespace f4m_14204fee0
