// src/f4staging/f4blk_141ba0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <windows.h>
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x141ba5050
namespace f4m_141ba5050 {
extern char DAT_1438cc980[];          // the memory manager's storage (cbuffer)
extern unsigned int DAT_1438cce00;    // its initialisation fence (uiinitFence)
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // the thread's memory context
extern __declspec(thread) bool DAT_146a8cae4;       // the thread allows texture degrading

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned) throw();

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence) throw();
};

// sets the thread's memory context for its lifetime
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiSaved(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiSaved; }

    uint32_t uiSaved;
};

// src: PC_PDB_2019
class BSFixedString
{
public:
    BSFixedString() throw();
    BSFixedString(const char* apString) throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(const BSFixedString& arString) throw();

    const char* pString;
};

// src: PC_PDB_2019 (NiObject, 0x10 bytes)
class NiObject
{
public:
    static void* operator new(size_t auiSize) throw() { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory);

    virtual ~NiObject();

protected:
    NiObject() throw();

    uint32_t m_uiRefCount;   // 08
};

namespace BSResource { class Stream; }

// src: PC_PDB_2019 (BSTSmartPointer<BSResource::Stream>, reduced)
class StreamPointer
{
public:
    StreamPointer() : pObject(0) {}
    BSResource::Stream* pObject;
};

namespace BSGraphics { class Texture; }

// src: PC_PDB_2019 (NiTexture, 0x48 bytes)
class NiTexture : public NiObject
{
public:
    NiTexture() : uiFlags(0x400)
    {
        m_bIsDDX = true;
        m_bIsSRGB = true;
        pRendererTexture = 0;
        DesiredDegradeLevel = 0;
        SavedDegradeLevel = 0;
        AddTextureToList();
    }
    virtual ~NiTexture();

    static NiTexture* CreateStreaming(const void* apUserDataIn, void* apUserDataOut, const char* apFileName, bool abIsDDXHint, bool abIsSRGB, bool aAllowDegrade) throw();

protected:
    void AddTextureToList() throw();

public:
    BSFixedString m_kName;                  // 10
    uint32_t uiFlags;                       // 18
    NiTexture* m_pkPrev;                    // 20
    NiTexture* m_pkNext;                    // 28
    StreamPointer spStream;                 // 30
    BSGraphics::Texture* pRendererTexture;  // 38
    uint8_t DesiredDegradeLevel;            // 40
    uint8_t SavedDegradeLevel;              // 41
    bool m_bIsDDX : 1;                      // 42
    bool m_bIsSRGB : 1;
};

// the renderer's texture creation interface (slot 27 creates the streamed texture)
class NiTextureCreator
{
public:
    virtual void VirtualSlot00(); virtual void VirtualSlot01(); virtual void VirtualSlot02(); virtual void VirtualSlot03();
    virtual void VirtualSlot04(); virtual void VirtualSlot05(); virtual void VirtualSlot06(); virtual void VirtualSlot07();
    virtual void VirtualSlot08(); virtual void VirtualSlot09(); virtual void VirtualSlot10(); virtual void VirtualSlot11();
    virtual void VirtualSlot12(); virtual void VirtualSlot13(); virtual void VirtualSlot14(); virtual void VirtualSlot15();
    virtual void VirtualSlot16(); virtual void VirtualSlot17(); virtual void VirtualSlot18(); virtual void VirtualSlot19();
    virtual void VirtualSlot20(); virtual void VirtualSlot21(); virtual void VirtualSlot22(); virtual void VirtualSlot23();
    virtual void VirtualSlot24(); virtual void VirtualSlot25(); virtual void VirtualSlot26();
    virtual void CreateStreamingTexture(NiTexture* apTexture, const void* apUserDataIn, void* apUserDataOut) throw();
};

extern NiTextureCreator* DAT_145c08f08;
extern const char DAT_142e1541c[];   // "ddx"

// src: PC_PDB_2019 0x141ba5050
NiTexture* NiTexture::CreateStreaming(const void* apUserDataIn, void* apUserDataOut, const char* apFileName, bool abIsDDXHint, bool abIsSRGB, bool aAllowDegrade) throw()
{
    MemoryContextScope kContext(42);
    NiTexture* pTexture = new NiTexture;
    pTexture->m_bIsSRGB = abIsSRGB;
    if (aAllowDegrade && DAT_146a8cae4) {
        pTexture->uiFlags |= 0x40;
    } else {
        pTexture->uiFlags &= ~0x40;
    }
    if (apFileName) {
        BSFixedString kName(apFileName);
        const char* pExtension = 0;
        const char* p = apFileName;
        int c = *p;
        while (c) {
            ++p;
            if (c == '.') {
                pExtension = p;
            }
            c = *p;
        }
        pTexture->m_bIsDDX = pExtension && !_stricmp(pExtension, DAT_142e1541c);
        pTexture->m_kName = kName;
    } else if (abIsDDXHint) {
        pTexture->m_bIsDDX = abIsDDXHint;
    }
    DAT_145c08f08->CreateStreamingTexture(pTexture, apUserDataIn, apUserDataOut);
    return pTexture;
}
}   // namespace f4m_141ba5050

// @f4 0x141ba5220
namespace f4m_141ba5220 {
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;
extern uint8_t DAT_142e152c8[];

struct Texture_141ba5220 {
    void* vptr;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t flags;
    uint32_t unk1c;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
    uint8_t unk40_hi;
    uint8_t state;
};

void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b94ee0(void* object);
void FUN_141b41ca0(void* subobject);
void FUN_141b41ed0(void* subobject, void* source);
void FUN_141ba5720(Texture_141ba5220* texture);

Texture_141ba5220* FUN_141ba5220(void* source, uint8_t flag)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    Texture_141ba5220* texture = (Texture_141ba5220*)((MemoryManager*)&DAT_1438cc980)->Allocate(0x48, 0, false);

    if (texture) {
        FUN_141b94ee0(texture);
        texture->vptr = DAT_142e152c8;
        FUN_141b41ca0(&texture->unk10);
        texture->flags = 0x400;
        (&texture->unk30)[0] = 0;
        texture->state |= 3;
        texture->unk38 = 0;
        texture->unk40 = 0x0; texture->unk40_hi = 0x0;
        FUN_141ba5720(texture);
    } else {
        texture = 0;
    }

    FUN_141b41ed0(&texture->unk10, source);
    texture->state &= 0xfd;
    texture->state |= (uint8_t)((flag & 1) << 1);
    texture->flags &= 0xfffffbff;
    return texture;
}
}   // namespace f4m_141ba5220

// @f4 0x141ba5300
namespace f4m_141ba5300 {
class NiTexture;

int FUN_141ba5300(const NiTexture*)
{
    return 0;
}
}   // namespace f4m_141ba5300

// @f4 0x141ba5310
namespace f4m_141ba5310 {
extern char DAT_1461e0900;

void* FUN_141d0f680(void* table, void* key);

struct Object_141ba5310 {
    char unk00[0x38];
    void* key;  // 38
};

// src: reasoned; FUN_141d0f680 in the global table for the object key, or null without a key. Name unknown.
void* FUN_141ba5310(const Object_141ba5310* object)
{
    void* key = object->key;
    if (key) {
        return FUN_141d0f680(&DAT_1461e0900, key);
    }
    return 0;
}
}   // namespace f4m_141ba5310

// @f4 0x141ba5330
namespace f4m_141ba5330 {
extern char DAT_1461e0900;

void* FUN_141d0f7e0(void* table, void* key);

struct Object_141ba5330 {
    char unk00[0x38];
    void* key;  // 38
};

// src: reasoned; FUN_141d0f7e0 in the global table for the object key, or null without a key. Name unknown.
void* FUN_141ba5330(const Object_141ba5330* object)
{
    void* key = object->key;
    if (key) {
        return FUN_141d0f7e0(&DAT_1461e0900, key);
    }
    return 0;
}
}   // namespace f4m_141ba5330

// @f4 0x141ba5350
namespace f4m_141ba5350 {
struct Renderer_141ba5350 {
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60();
    virtual void v68();
    virtual void v70();
    virtual void v78();
    virtual void v80();
    virtual void v88();
    virtual void v90();
    virtual void v98();
    virtual void vA0();
    virtual void vA8();
    virtual void vB0();
    virtual void vB8();
    virtual void vC0();
    virtual void vC8();
    virtual void vD0();
    virtual void vD8();
    virtual void vE0();
    virtual void vE8();
    virtual void vF0();
    virtual void vF8();
    virtual void v100();
    virtual void v108();
    virtual void v110();
    virtual unsigned int GetFormat(const void* tex);
};

extern "C" {
    extern Renderer_141ba5350* DAT_145c08f08;
    extern const char* DAT_143848ad8[];
}

// src: PC_PDB_2019 0x141ba5350
const char* fn_141ba5350(const void* tex) {
    unsigned int fmt = DAT_145c08f08->GetFormat(tex);
    unsigned int idx;
    switch (fmt) {
    case 28:
        idx = 6;
        break;
    case 71:
    case 72:
        idx = 1;
        break;
    case 74:
    case 75:
        idx = 2;
        break;
    case 77:
    case 78:
        idx = 3;
        break;
    case 83:
    case 84:
        idx = 4;
        break;
    case 87:
    case 91:
        idx = 5;
        break;
    default:
        idx = 0;
        break;
    }
    return DAT_143848ad8[idx];
}
}   // namespace f4m_141ba5350

// @f4 0x141ba54a0
namespace f4m_141ba54a0 {
extern "C" void FUN_141d0f530(void* self, void* a, void* b, void* c, void* d);
extern "C" void* DAT_1461e0900;

extern "C" void FUN_141ba54a0(void* self, uint32_t* out1, uint32_t* out2, uint32_t* out3)
{
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x38);
    if (p != nullptr) {
        FUN_141d0f530(&DAT_1461e0900, p, out1, out2, out3);
        return;
    }
    *out1 = 0;
    *out2 = 0;
    *out3 = 0;
}
}   // namespace f4m_141ba54a0

// @f4 0x141ba54e0
namespace f4m_141ba54e0 {
struct RenderResource;
struct RenderDevice;

struct Texture
{
    uint8_t textureState[0x38];
    RenderResource* resource;
};

extern RenderDevice DAT_1461e0900;

void FUN_141d0f5a0(RenderDevice* device, RenderResource* resource,
                   uint32_t* width, uint32_t* height, uint32_t* depth, uint32_t* mipLevels);

void FUN_141ba54e0(const Texture* texture, uint32_t* width, uint32_t* height,
                   uint32_t* depth, uint32_t* mipLevels)
{
    RenderResource* resource = texture->resource;
    if (resource)
        FUN_141d0f5a0(&DAT_1461e0900, resource, width, height, depth, mipLevels);
    else
    {
        *width = 0;
        *height = 0;
        *depth = 0;
        *mipLevels = 0;
    }
}
}   // namespace f4m_141ba54e0

// @f4 0x141ba5530
namespace f4m_141ba5530 {
namespace BSGraphics { class Texture; }
class NiTexture
{
public:
    unsigned __int64 field00, field08, field10, field18, field20, field28, field30;
    BSGraphics::Texture* pRendererTexture;
    unsigned short GetMinLOD() const;
};
extern unsigned char DAT_1461e0900[];
extern unsigned short FUN_141d0f7f0(void* renderer, BSGraphics::Texture* texture);

// src: PC_PDB_2019 0x141ba5530
unsigned short NiTexture::GetMinLOD() const
{
    unsigned short result = 0;
    if (pRendererTexture)
        result = FUN_141d0f7f0(DAT_1461e0900, pRendererTexture);
    return result;
}
}   // namespace f4m_141ba5530

// @f4 0x141ba5550
namespace f4m_141ba5550 {
extern __declspec(thread) unsigned int DAT_146a8cae8;

// src: reasoned; stores the thread-local value. Name unknown.
void FUN_141ba5550(unsigned int value)
{
    DAT_146a8cae8 = value;
}
}   // namespace f4m_141ba5550

// @f4 0x141ba5580
namespace f4m_141ba5580 {
extern __declspec(thread) unsigned int DAT_146a8cae8;

// src: reasoned; the thread-local value. Name unknown.
unsigned int FUN_141ba5580()
{
    return DAT_146a8cae8;
}
}   // namespace f4m_141ba5580

// @f4 0x141ba55b0
namespace f4m_141ba55b0 {
extern __declspec(thread) unsigned char DAT_146a8cae4;

// src: reasoned; stores the thread-local byte. Name unknown.
void FUN_141ba55b0(unsigned char value)
{
    DAT_146a8cae4 = value;
}
}   // namespace f4m_141ba55b0

// @f4 0x141ba55e0
namespace f4m_141ba55e0 {
extern unsigned char DAT_142e1541c[];
extern int (*DAT_142c18038)(const char*, const char*);

bool IsNameDDX(const char* path)
{
    const char* extension = nullptr;
    int current = *path;
    while (current != 0)
    {
        ++path;
        if (current == '.')
            extension = path;
        current = *path;
    }
    if (extension != nullptr && DAT_142c18038(extension, (const char*)DAT_142e1541c) == 0)
        return true;
    return false;
}
}   // namespace f4m_141ba55e0

// @f4 0x141ba5670
namespace f4m_141ba5670 {
// src: PC_PDB_2019 0x141ba5670
// NiTexture::NiTexture()

class NiObject {
public:
    virtual void UnknownVirtual();
protected:
    NiObject();
private:
    void* m_pvBaseData;   // offset 8 within the 16-byte base
};

class BSFixedString {
public:
    BSFixedString();
private:
    const char* m_pchString;
};

struct BSTSmartPointerStream {
    void* m_pObject;
};

class NiTexture : public NiObject {
public:
    NiTexture();
protected:
    void AddTextureToList();
private:
    BSFixedString m_kName;             // 0x10
    unsigned int uiFlags;              // 0x18
    NiTexture* m_pkPrev;               // 0x20
    NiTexture* m_pkNext;               // 0x28
    BSTSmartPointerStream spStream;    // 0x30
    void* pRendererTexture;            // 0x38
    unsigned char DesiredDegradeLevel; // 0x40
    unsigned char SavedDegradeLevel;   // 0x41
    bool m_bIsDDX : 1;                 // 0x42 bit 0
    bool m_bIsSRGB : 1;                // 0x42 bit 1
};

NiTexture::NiTexture()
    : m_kName(),
      uiFlags(0x400),
      spStream(),
      m_bIsDDX(true),
      m_bIsSRGB(true),
      pRendererTexture(nullptr),
      DesiredDegradeLevel(0),
      SavedDegradeLevel(0)
{
    AddTextureToList();
}
}   // namespace f4m_141ba5670

// @f4 0x141ba56c0
namespace f4m_141ba56c0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NiTexture;

void FUN_141ba4af0(NiTexture* object);  // NiTexture's destructor

// src: RTTI (slot 0 of NiTexture's vtable, .?AVNiTexture@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiTexture* object, unsigned int flags)
{
    FUN_141ba4af0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141ba56c0

// @f4 0x141ba5720
namespace f4m_141ba5720 {
extern unsigned char DAT_145c08f88[];
extern uint64_t DAT_145c08f60;
extern uint64_t DAT_145c08f68;

void FUN_141ba5720(uint64_t arg1)
{
    EnterCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(reinterpret_cast<uintptr_t>(DAT_145c08f88)));
    const uint64_t value221 = DAT_145c08f60;
    DAT_145c08f60 = (value221 == 0) ? arg1 : value221;
    const uint64_t value451 = DAT_145c08f68;
    if (!(value451 == 0)) {
        *reinterpret_cast<uint64_t*>(value451 + 0x28) = arg1;
        const uint64_t value611 = DAT_145c08f68;
        *reinterpret_cast<uint64_t*>(arg1 + 0x20) = value611;
    } else {
        *reinterpret_cast<uint64_t*>(arg1 + 0x20) = static_cast<uint64_t>(0);
    }
    DAT_145c08f68 = arg1;
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = static_cast<uint64_t>(0);
    LeaveCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(reinterpret_cast<uintptr_t>(DAT_145c08f88)));
}
}   // namespace f4m_141ba5720

// @f4 0x141ba5790
namespace f4m_141ba5790 {
extern char DAT_145c08f78;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141ba5790() const;
};

const void* BGSProcedureRangeExecState::FUN_141ba5790() const
{
    return &DAT_145c08f78;
}
}   // namespace f4m_141ba5790

// @f4 0x141ba57a0
namespace f4m_141ba57a0 {
extern unsigned char DAT_145c08f88[];
extern uint64_t DAT_145c08f60;
extern uint64_t DAT_145c08f68;

struct ObservedLayout1 {
    uint8_t unknown0[32];
    uint64_t field20;
    uint64_t field28;
};

void FUN_141ba57a0(const ObservedLayout1* typed1)
{
    EnterCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(reinterpret_cast<uintptr_t>(DAT_145c08f88)));
    const uint64_t value221 = DAT_145c08f60;
    if (!(value221 != reinterpret_cast<uintptr_t>(typed1))) {
        const uint64_t value311 = typed1->field28;
        DAT_145c08f60 = value311;
    }
    const uint64_t value421 = DAT_145c08f68;
    if (!(value421 != reinterpret_cast<uintptr_t>(typed1))) {
        const uint64_t value511 = typed1->field20;
        DAT_145c08f68 = value511;
    }
    const uint64_t value621 = typed1->field20;
    if (!(value621 == 0)) {
        const uint64_t value711 = typed1->field28;
        *reinterpret_cast<uint64_t*>(value621 + 0x28) = value711;
    }
    const uint64_t value791 = typed1->field28;
    if (!(value791 == 0)) {
        const uint64_t value881 = typed1->field20;
        *reinterpret_cast<uint64_t*>(value791 + 0x20) = value881;
    }
    LeaveCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(reinterpret_cast<uintptr_t>(DAT_145c08f88)));
}
}   // namespace f4m_141ba57a0

// @f4 0x141ba5830
namespace f4m_141ba5830 {
extern "C" {
extern uint8_t DAT_145c08fb0;
extern uint32_t DAT_145c08fb8;
extern uint32_t DAT_145c08fbc;
extern uint8_t DAT_143848b40;
extern uint32_t (*DAT_142c175c0)();
extern void (*DAT_142c175b8)(uint32_t);
}

void* FUN_141ba62a0(void* allocator);

struct RefObject_141ba5830 {
    uint64_t unk00;           
    uint32_t refCount;        
};

struct SourceHolder_141ba5830 {
    RefObject_141ba5830* object;  
};

struct Slot_141ba5830 {
    RefObject_141ba5830* object;  
};

bool FUN_141ba5830(SourceHolder_141ba5830* holder)
{
    bool added = false;
    uint32_t threadId = DAT_142c175c0();

    if (DAT_145c08fb8 == threadId) {
        _InterlockedIncrement((long*)&DAT_145c08fbc);
    } else {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange((long*)&DAT_145c08fbc, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                DAT_142c175b8(0);
            } else {
                DAT_142c175b8(1);
            }
        }
        DAT_145c08fb8 = threadId;
        _mm_mfence();
    }

    if (DAT_145c08fb0 == 0) {
        RefObject_141ba5830* checked = holder->object;
        if (checked != 0 && checked->refCount <= 2) {
            added = true;
            Slot_141ba5830* slot = (Slot_141ba5830*)FUN_141ba62a0(&DAT_143848b40);
            if (slot != 0) {
                slot->object = holder->object;
                RefObject_141ba5830* tracked = holder->object;
                if (tracked != 0)
                    _InterlockedIncrement((long*)&tracked->refCount);
                slot->object = tracked;
            }
        }
    }

    uint32_t previous = DAT_145c08fbc;
    uint32_t remaining = previous - 1;
    if (remaining == 0) {
        DAT_145c08fb8 = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&DAT_145c08fbc, 0, (long)previous);
    } else {
        _InterlockedDecrement((long*)&DAT_145c08fbc);
    }

    return added;
}
}   // namespace f4m_141ba5830

// @f4 0x141ba5950
namespace f4m_141ba5950 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// NiRefObject  // src: F4SE
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount; // 08
};

// BSTObjectArena<NiPointer<NiRefObject>, BSTObjectArenaHeapAlloc, 256>::Page  // src: PDB 1.10.155
struct BSTObjectArenaPage
{
    NiRefObject* pEntries[256];  // 000
    BSTObjectArenaPage* pNext;   // 800
};

// NiObjectGarbage state  // src: PDB 1.10.155
extern bool DAT_145c08fb0;                 // bClearing
extern __int64 DAT_145c08fc0;              // udTimer.iStartTime
extern __int64 DAT_145c08fc8;              // udTimer.iTargetTime
extern unsigned int DAT_145c08fd0;         // udTimer initialization guard
extern unsigned int DAT_145c08fb8;         // CritSec owning thread id
extern volatile long DAT_145c08fbc;        // CritSec lock count
extern BSTObjectArenaPage* DAT_143848b40;  // ObjectGarbageA.pHead
extern BSTObjectArenaPage** DAT_143848b48; // ObjectGarbageA.ppTail
extern BSTObjectArenaPage* DAT_143848b50;  // ObjectGarbageA.pCurr
extern NiRefObject** DAT_143848b60;        // ObjectGarbageA.pCurrAddPos
extern NiRefObject** DAT_143848b68;        // ObjectGarbageA.pCurrHeadPos
extern unsigned int DAT_143848b70;         // ObjectGarbageA.Size
extern float DAT_143848b38;                // fMaxTime
extern float DAT_143845850;                // BSPrecisionTimer::fFrequencyMS
extern const float DAT_142c5442c;          // 0.1f
extern const float DAT_142c66a40;          // 0.02f

__int64 FUN_141b158f0(void);                   // BSPrecisionTimer::GetTimer
void FUN_141b137e0(void* pAlloc, void* pPage); // BSTObjectArenaHeapAlloc::Deallocate

// Drops one reference to an object queued for deletion.  src: reasoned
inline void ReleaseGarbageObject(NiRefObject* pObject)
{
    long uiRefCount = _InterlockedDecrement(&pObject->m_uiRefCount);
    if (uiRefCount == 0)
        pObject->DeleteThis();
}

// NiObjectGarbage  // src: PDB 1.10.155
class NiObjectGarbage
{
public:
    static void Update();
};

// src: PC_PDB_2019 0x141ba5950
void NiObjectGarbage::Update()
{
    unsigned long currentThread = GetCurrentThreadId();
    if (DAT_145c08fb8 == currentThread)
    {
        _InterlockedIncrement(&DAT_145c08fbc);
    }
    else
    {
        unsigned int spinCount = 0;
        while (_InterlockedCompareExchange(&DAT_145c08fbc, 1, 0) != 0)
        {
            if (spinCount < 10000)
            {
                ++spinCount;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        DAT_145c08fb8 = currentThread;
        _mm_mfence();
    }

    // udTimer is a function-local static; its one-time initialization zeroes it.
    int timerGuard = DAT_145c08fd0;
    if ((timerGuard & 1) == 0)
    {
        DAT_145c08fd0 = timerGuard | 1;
        DAT_145c08fc0 = 0;
        DAT_145c08fc8 = 0;
    }

    float maxTime = DAT_143848b38;
    if (DAT_143848b70 > 0x4E20)
    {
        maxTime += DAT_142c5442c;
    }
    else if (DAT_143848b70 > 0xC8)
    {
        maxTime += DAT_142c66a40;
    }

    DAT_145c08fc0 = FUN_141b158f0();
    DAT_145c08fb0 = true;
    for (DAT_145c08fc8 = (__int64)(DAT_143845850 * maxTime); DAT_143848b70 != 0; --DAT_143848b70)
    {
        if (FUN_141b158f0() - DAT_145c08fc0 > DAT_145c08fc8)
            break;

        NiRefObject** pCurrHeadPos = DAT_143848b68;
        NiRefObject* pObject = *pCurrHeadPos;
        if (pObject != nullptr)
        {
            ReleaseGarbageObject(pObject);
            pCurrHeadPos = DAT_143848b68;
        }
        DAT_143848b68 = ++pCurrHeadPos;

        BSTObjectArenaPage* pPage = DAT_143848b40;
        if (pCurrHeadPos >= (NiRefObject**)&pPage->pNext)
        {
            BSTObjectArenaPage* pNextPage = pPage->pNext;
            if (pPage == DAT_143848b50)
            {
                DAT_143848b60 = nullptr;
                DAT_143848b68 = nullptr;
                DAT_143848b48 = &DAT_143848b40;
                DAT_143848b50 = nullptr;
            }
            else
            {
                DAT_143848b68 = (NiRefObject**)pNextPage;
            }
            FUN_141b137e0(&DAT_143848b40, pPage);
            DAT_143848b40 = pNextPage;
        }
    }
    DAT_145c08fb0 = false;

    long lockCount = DAT_145c08fbc;
    if (lockCount - 1 == 0)
    {
        DAT_145c08fb8 = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_145c08fbc, 0, lockCount);
    }
    else
    {
        _InterlockedDecrement(&DAT_145c08fbc);
    }
}
}   // namespace f4m_141ba5950

// @f4 0x141ba5b50
namespace f4m_141ba5b50 {
extern void FUN_141b137e0(void *queue, void *block);
template <class Element, unsigned Capacity> struct PageQueue {
  struct Page {
    Element items[Capacity];
    Page *next;
  };
  Page *first;
  Page **appendLink;
  Page *last;
  Page *spare;
  Element *write;
  Element *read;
  unsigned count;

  void reset() {
    appendLink = &first;
    last = 0;
    write = 0;
    read = 0;
  }
  void releaseFirst(Page *page) {
    Page *next = page->next;
    if (page == last) {
      write = 0;
      read = 0;
      appendLink = &first;
      last = 0;
    } else
      read = next->items;
    FUN_141b137e0(this, page);
    first = next;
  }
};

inline void unlock(BSSpinLock &lock) {
  long *count = (long*)&lock.lockCount;
  long previous = lock.lockCount;
  if (previous - 1 == 0) {
    lock.owningThread = 0;
    _mm_mfence();
    _InterlockedCompareExchange(count, 0, previous);
  } else {
    _InterlockedDecrement(count);
  }
}

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
struct NiObject {
  virtual ~NiObject();
  virtual void DeleteThis();
  long references;
  unsigned DecRefCount() {
    unsigned n = _InterlockedDecrement(&references);
    if (!n)
      DeleteThis();
    return n;
  }
};
struct DeferredReference {
  NiObject *object;
  ~DeferredReference() {
    NiObject *held = object;
    if (held)
      held->DecRefCount();
  }
};
extern PageQueue<DeferredReference, 256> DAT_143848b40;
extern bool DAT_145c08fb0;
extern BSSpinLock DAT_145c08fb8;

inline bool tryLock(BSSpinLock &lock) {
  unsigned thread = GetCurrentThreadId();
  long *count = (long*)&lock.lockCount;
  bool acquired;
  if (lock.owningThread == thread) {
    _InterlockedIncrement(count);
    acquired = true;
  } else {
    acquired = _InterlockedCompareExchange(count, 1, 0) == 0;
    if (acquired) {
      lock.owningThread = thread;
      _mm_mfence();
    }
  }
  return acquired;
}

void FUN_141ba5b50(bool tryOnly) {
  if (tryOnly) {
    if (!tryLock(DAT_145c08fb8))
      return;
  } else {
    BSSpinLock &lock = DAT_145c08fb8;
    unsigned thread = GetCurrentThreadId();
    long *count = (long*)&lock.lockCount;
    if (lock.owningThread == thread) {
      _InterlockedIncrement(count);
    } else {
      unsigned spins = 0;
      while (_InterlockedCompareExchange(count, 1, 0)) {
        if (spins < 10000) {
          ++spins;
          Sleep(0);
        } else
          Sleep(1);
      }
      lock.owningThread = thread;
      _mm_mfence();
    }
  }
  DAT_145c08fb0 = true;
  PageQueue<DeferredReference, 256> &queue = DAT_143848b40;

  while (queue.count) {
    queue.read->~DeferredReference();
    ++queue.read;
    if (queue.read >= queue.first->items + 256)
      queue.releaseFirst(queue.first);
    --queue.count;
  }
  while (queue.first)
    queue.releaseFirst(queue.first);
  queue.reset();
  while (queue.spare) {
    PageQueue<DeferredReference, 256>::Page *next = queue.spare->next;
    FUN_141b137e0(&queue, queue.spare);
    queue.spare = next;
  }

  DAT_145c08fb0 = false;
  unlock(DAT_145c08fb8);
}
}   // namespace f4m_141ba5b50

// @f4 0x141ba5dd0
namespace f4m_141ba5dd0 {
extern uint32_t DAT_143848b70;

bool FUN_141ba5dd0()
{
    return DAT_143848b70 == 0;
}
}   // namespace f4m_141ba5dd0

// @f4 0x141ba5df0
namespace f4m_141ba5df0 {
// mov eax, dword ptr [rip -> DAT_143848b70]. // src: reasoned name

extern "C" { extern int DAT_143848b70; }

int FUN_141ba5df0(void)
{
    return DAT_143848b70;
}
}   // namespace f4m_141ba5df0

// @f4 0x141ba5e00
namespace f4m_141ba5e00 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	Object* p8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned int u30;
};



Object* FUN_141ba5e00(Object* apThis)
{
	apThis->p8 = apThis;
	apThis->u0 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	return apThis;
}
}   // namespace f4m_141ba5e00

// @f4 0x141ba5e20
namespace f4m_141ba5e20 {
class Obj_141ba5e20
{
public:
    virtual void v0();
    volatile long refCount;     // 0x08
};

struct Ptr_141ba5e20
{
    Ptr_141ba5e20* FUN_141ba5e20(Ptr_141ba5e20* other);
    Obj_141ba5e20* ptr;
};

Ptr_141ba5e20* Ptr_141ba5e20::FUN_141ba5e20(Ptr_141ba5e20* other)
{
    ptr = other->ptr;
    Obj_141ba5e20* p = other->ptr;
    if (p)
        _InterlockedIncrement(&p->refCount);
    ptr = p;
    return this;
}
}   // namespace f4m_141ba5e20

// @f4 0x141ba5e40
namespace f4m_141ba5e40 {
struct UnknownObject {
    uint8_t unk00[0x800];
    uint64_t unk800;
};

void* FUN_141ba5e40(UnknownObject* self, void* ptr_to_ptr, void* unused) {
    UnknownObject* sub_obj = (UnknownObject*)((uint8_t*)self + 0x800);
    *(uint64_t*)sub_obj = 0;
    void* val = *(void**)ptr_to_ptr;
    *(void**)val = self;
    *(void**)ptr_to_ptr = sub_obj;
    return self;
}
}   // namespace f4m_141ba5e40

// @f4 0x141ba5e60
namespace f4m_141ba5e60 {
struct RefObj_141ba5e60 {
    virtual void Destroy0();
    virtual void DeleteThis();
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteThis();
        }
        return remaining;
    }
};
struct QueueElem_141ba5e60 {
    RefObj_141ba5e60* ptr;
    ~QueueElem_141ba5e60() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage_141ba5e60 {
    QueueElem_141ba5e60 items[256];
    QueuePage_141ba5e60* next;
};

struct PagedQueue_141ba5e60 {
    QueuePage_141ba5e60* headPage;
    QueuePage_141ba5e60** tailNextPtr;
    QueuePage_141ba5e60* tailPage;
    QueuePage_141ba5e60* freePages;
    QueueElem_141ba5e60* writePtr;
    QueueElem_141ba5e60* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void FUN_141b137e0(PagedQueue_141ba5e60* queue, QueuePage_141ba5e60* page);

inline void PagedQueue_141ba5e60::ReleaseHeadPage(bool freeMem) {
    QueuePage_141ba5e60* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        FUN_141b137e0(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (destroy refcounted smart-pointer paged queue entries and release all pages)
void DestroyPagedQueue_141ba5e60(PagedQueue_141ba5e60* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_141ba5e60();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(true);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(true);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    while (q->freePages != 0) {
        QueuePage_141ba5e60* next = q->freePages->next;
        FUN_141b137e0(q, q->freePages);
        q->freePages = next;
    }
}
}   // namespace f4m_141ba5e60

// @f4 0x141ba5f90
namespace f4m_141ba5f90 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141ba5f90(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141ba5f90
