// src/f4staging/f4blk_140040000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14004b000
namespace f4m_14004b000 {
uint64_t FUN_14004e6a0(uint64_t, uint64_t);
uint64_t FUN_14004a320(uint64_t, uint64_t);

uint64_t FUN_14004b000(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
        uint64_t value3;
    };
    LocalHelperState1 localState1;
    struct LocalHelperState2 {
        uint64_t value1;
        uint64_t value2;
        uint64_t value3;
    };
    LocalHelperState2 localState2;
    localState2.value1 = static_cast<uint64_t>(0);
    localState2.value2 = static_cast<uint64_t>(0);
    localState2.value3 = static_cast<uint64_t>(0);
    localState1.value1 = static_cast<uint64_t>(0);
    localState1.value2 = static_cast<uint64_t>(0);
    localState1.value3 = static_cast<uint64_t>(0);
    const uint64_t callResult1 = FUN_14004e6a0(arg2, reinterpret_cast<uintptr_t>(&localState1));
    const uint64_t callResult2 = FUN_14004e6a0(arg1, reinterpret_cast<uintptr_t>(&localState2));
    const uint64_t callResult3 = FUN_14004a320(callResult2, callResult1);
    return callResult3;
}
}   // namespace f4m_14004b000

// @f4 0x14004b070
namespace f4m_14004b070 {
// addr: 0x14004b070
// src: reasoned, PC_PDB_2019 0x14004b070
// BGSMod::Container::SaveMods, runs the functor walk and then saves each property mod


namespace BSStreamer
{
    class ScrapStreamer;
}

namespace BGSMod
{
    namespace Property
    {
        class Mod_14004b070
        {
        public:
            void FUN_1402fbf80(BSStreamer::ScrapStreamer& arStreamer) const;
            uint64_t uiData0;   // 0x00
            uint64_t uiData1;   // 0x08
        };
    }

    enum ForEachResult_14004b070
    {
        kStop = 0,
        kContinue = 1
    };

    class SaveModDataFunctor_14004b070
    {
    public:
        SaveModDataFunctor_14004b070(BSStreamer::ScrapStreamer& arStreamer) : pStreamer(&arStreamer) {}
        BSStreamer::ScrapStreamer* pStreamer;   // 0x00

        ForEachResult_14004b070 operator()(const Property::Mod_14004b070& arMod) const
        {
            arMod.FUN_1402fbf80(*pStreamer);
            return kContinue;
        }
    };

    class SaveModFunctor_14004b070
    {
    public:
        SaveModFunctor_14004b070(BSStreamer::ScrapStreamer& arStreamer) : pStreamer(&arStreamer) {}
        BSStreamer::ScrapStreamer* pStreamer;   // 0x00
    };

    struct ChunkHeader_14004b070
    {
        uint32_t uiSize : 24;
        uint32_t ucType : 8;
    };

    class Container_14004b070
    {
    public:
        void* data;             // 0x00
        uint32_t uiCapacity;    // 0x08
        uint32_t uiUnknown;     // 0x0c

        void FUN_14004cbb0(const SaveModFunctor_14004b070& arFunctor) const;
        void FUN_14004b070(BSStreamer::ScrapStreamer& arStream) const;

        void GetChunk(uint32_t auiType, const void*& arpData, uint32_t& auiCount) const
        {
            if (data)
            {
                const char* pData = static_cast<const char*>(data);
                const ChunkHeader_14004b070* pHeader = reinterpret_cast<const ChunkHeader_14004b070*>(pData + uiCapacity);
                if (pHeader)
                {
                    uint32_t uiOffset = 0;
                    for (uint32_t i = 0; i < 2; ++i)
                    {
                        if (pHeader->ucType == auiType)
                        {
                            arpData = pData + uiOffset;
                            auiCount = (*reinterpret_cast<const uint32_t*>(pHeader) >> 4) & 0xFFFFF;
                            return;
                        }
                        if (pHeader->ucType == 0xFF)
                            break;
                        uiOffset += pHeader->uiSize;
                        ++pHeader;
                    }
                }
            }
            arpData = 0;
            auiCount = 0;
        }

        template <class Functor>
        ForEachResult_14004b070 ForEachMod(const Functor& arFunctor) const
        {
            const void* pData;
            uint32_t uiModCount;
            GetChunk(1, pData, uiModCount);
            const Property::Mod_14004b070* pMods = static_cast<const Property::Mod_14004b070*>(pData);
            ForEachResult_14004b070 eResult = kContinue;
            for (uint32_t i = 0; eResult == kContinue && i < uiModCount; ++i)
                eResult = arFunctor(pMods[i]);
            return eResult;
        }
    };
}

void BGSMod::Container_14004b070::FUN_14004b070(BSStreamer::ScrapStreamer& arStream) const
{
    FUN_14004cbb0(SaveModFunctor_14004b070(arStream));

    ForEachMod(SaveModDataFunctor_14004b070(arStream));
}
}   // namespace f4m_14004b070

// @f4 0x14004b120
namespace f4m_14004b120 {
// addr: 0x14004b120
// src: public symbol name, PC_PDB_2019 0x14004b120
// BGSMod::Container::LoadMods


namespace BSStreamer
{
    class ScrapStreamer;
}

class BSDataBufferHeapAllocator;

template <int N, class Allocator>
class BSTDataBuffer_14004b120
{
public:
    void* data;             // 0x00
    uint32_t uiCapacity;    // 0x08
    uint32_t uiUnknown;     // 0x0c
};

namespace BSContainer
{
    enum ForEachResult_14004b120
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace BGSMod
{
    namespace Attachment
    {
        class Instance_14004b120
        {
        public:
            void FUN_14004a280(BSStreamer::ScrapStreamer& arStream);
            uint64_t uiData0;   // 0x00
            uint64_t uiData1;   // 0x08
        };
    }

    namespace Property
    {
        class Mod_14004b120
        {
        public:
            void FUN_1402fc160(BSStreamer::ScrapStreamer& arStream);
            uint64_t uiData0;   // 0x00
            uint64_t uiData1;   // 0x08
        };
    }

    struct ChunkHeader_14004b120
    {
        uint32_t uiSize : 24;
        uint32_t ucType : 8;
    };

    struct LoadFunctor_14004b120
    {
        BSStreamer::ScrapStreamer* pStream;   // 0x00

        BSContainer::ForEachResult_14004b120 operator()(Attachment::Instance_14004b120& arInstance) const
        {
            arInstance.FUN_14004a280(*pStream);
            return BSContainer::kContinue;
        }

        BSContainer::ForEachResult_14004b120 operator()(Property::Mod_14004b120& arMod) const
        {
            arMod.FUN_1402fc160(*pStream);
            return BSContainer::kContinue;
        }
    };

    class Container : public BSTDataBuffer_14004b120<2, BSDataBufferHeapAllocator>
    {
    public:
        void FUN_14004b120(BSStreamer::ScrapStreamer& arStream);

        template <class T, class F>
        BSContainer::ForEachResult_14004b120 ForEachChunkItem(uint32_t auiType, const F& arFunctor)
        {
            void* pData;
            uint32_t uiCount;
            GetChunk(auiType, pData, uiCount);
            T* pItems = static_cast<T*>(pData);
            BSContainer::ForEachResult_14004b120 eResult = BSContainer::kContinue;
            for (uint32_t i = 0; eResult == BSContainer::kContinue && i < uiCount; ++i)
                eResult = arFunctor(pItems[i]);
            return eResult;
        }

        void GetChunk(uint32_t auiType, void*& arpData, uint32_t& auiCount)
        {
            if (data)
            {
                char* pData = static_cast<char*>(data);
                ChunkHeader_14004b120* pHeader = reinterpret_cast<ChunkHeader_14004b120*>(pData + uiCapacity);
                if (pHeader)
                {
                    uint32_t uiOffset = 0;
                    for (uint32_t i = 0; i < 2; ++i)
                    {
                        if (pHeader->ucType == auiType)
                        {
                            arpData = pData + uiOffset;
                            auiCount = (*reinterpret_cast<uint32_t*>(pHeader) >> 4) & 0xFFFFF;
                            return;
                        }
                        if (pHeader->ucType == 0xFF)
                            break;
                        uiOffset += pHeader->uiSize;
                        ++pHeader;
                    }
                }
            }
            arpData = 0;
            auiCount = 0;
        }
    };
}

void BGSMod::Container::FUN_14004b120(BSStreamer::ScrapStreamer& arStream)
{
    LoadFunctor_14004b120 kFunctor = { &arStream };
    ForEachChunkItem<Attachment::Instance_14004b120>(0, kFunctor);
    ForEachChunkItem<Property::Mod_14004b120>(1, kFunctor);
}
}   // namespace f4m_14004b120

// @f4 0x14004b240
namespace f4m_14004b240 {
// src: PC_PDB_2019 0x14004b240
// Shared/FormComponents/BGSMod_Container.cpp

class BSDataBufferHeapAllocator
{
};

namespace BGSMod
{
namespace Property
{
class BridgeI
{
public:
    virtual void Unk00() = 0;
};

class Mod
{
public:
    Mod() : uiValue(0), uiPriority(0), uiType(0), usValue(0) { ClearData(); }
    void ClearData();

    unsigned long long unk00;   // 0x00
    unsigned int uiValue : 11;  // 0x08
    unsigned int uiPriority : 2;
    unsigned int uiType : 3;
    unsigned int uiUnk : 16;    // 0x0a
    unsigned short usValue;     // 0x0c
    unsigned short usUnk0E;     // 0x0e
};
} // namespace Property

// The packed block buffer: the block headers sit at the end of the buffer,
// each one carrying a 24-bit byte size and an 8-bit block type.
template <unsigned int N, class Allocator>
class BSTDataBuffer
{
public:
    void GetBlock(unsigned char aucType, unsigned int& auiCount,
                  Property::Mod*& apBlock)
    {
        if (pBuffer)
        {
            unsigned char* pHeader = (unsigned char*)pBuffer + uiSize;
            if (pHeader)
            {
                unsigned int uiOffset = 0;
                for (unsigned int i = 0; i < N; ++i)
                {
                    if (pHeader[3] == aucType)
                    {
                        apBlock = (Property::Mod*)((unsigned char*)pBuffer + uiOffset);
                        auiCount = (*(unsigned int*)pHeader >> 4) & 0xFFFFF;
                        return;
                    }
                    if (pHeader[3] == 0xFF)
                        break;

                    uiOffset += *(unsigned int*)pHeader & 0xFFFFFF;
                    pHeader += 4;
                }
            }
        }

        apBlock = 0;
        auiCount = 0;
    }

    void* pBuffer;          // 0x00
    unsigned int uiSize;    // 0x08
    unsigned int uiUnk0C;   // 0x0c
};

class Container : public BSTDataBuffer<2, BSDataBufferHeapAllocator>
{
public:
    void SortPropertyMods(Property::BridgeI const* apBridge);
};

void Container::SortPropertyMods(Property::BridgeI const* apBridge)
{
    unsigned int uiCount;
    Property::Mod* pMods;
    GetBlock(1, uiCount, pMods);

    Property::Mod swap;

    bool swapped;
    do
    {
        swapped = false;
        for (int i = 0; i < (int)uiCount - 1; ++i)
        {
            int iPriority = (int)pMods[i].uiPriority;
            int iNextPriority = (int)pMods[i + 1].uiPriority;
            if (iPriority > iNextPriority)
            {
                memcpy_s(&swap, sizeof(swap), &pMods[i], sizeof(Property::Mod));
                memcpy_s(&pMods[i], sizeof(Property::Mod), &pMods[i + 1],
                         sizeof(Property::Mod));
                memcpy_s(&pMods[i + 1], sizeof(Property::Mod), &swap,
                         sizeof(Property::Mod));
                swapped = true;
            }
        }
    } while (swapped);
}
} // namespace BGSMod
}   // namespace f4m_14004b240

// @f4 0x14004b390
namespace f4m_14004b390 {
class TESForm;

namespace BSContainer {
    enum ForEachResult {
        kContinue = 0,
        kStop = 1
    };
}

class BSDataBufferHeapAllocator {};

template <int N, class Allocator>
class BSTDataBuffer {
public:
    union Header {
        uint32_t uiRaw;
        struct {
            uint8_t ucLow[3];
            uint8_t ucType;
        };
    };

    uint8_t* pBuffer;
    uint32_t uiDataSize;
    uint32_t uiCapacity;

    template <class T>
    uint32_t GetData(uint8_t auiType, T*& arpData) const {
        if (pBuffer) {
            Header* pHeader = reinterpret_cast<Header*>(pBuffer + uiDataSize);
            if (pHeader) {
                uint32_t uiOffset = 0;
                for (uint32_t i = 0; i < static_cast<uint32_t>(N); ++i, ++pHeader) {
                    if (pHeader->ucType == auiType) {
                        arpData = reinterpret_cast<T*>(pBuffer + uiOffset);
                        return (pHeader->uiRaw & 0xFFFFFF) / sizeof(T);
                    }
                    if (pHeader->ucType == 0xFF) {
                        break;
                    }
                    uiOffset += (pHeader->uiRaw & 0xFFFFFF);
                }
            }
        }
        arpData = nullptr;
        return 0;
    }
};

namespace BGSMod {
    namespace Property {
        class BridgeI;

        class Mod {
        public:
            uint64_t data[2];
            void Init(TESForm* apOwner);
        };
    }

    class Container : public BSTDataBuffer<2, BSDataBufferHeapAllocator> {
    public:
        struct InitFunctor {
            TESForm** ppOwner;
        };

        template <class Functor>
        BSContainer::ForEachResult ForEachAttachment(const Functor& arFunctor);

        Property::Mod* PropertyMods(unsigned int& auiCount) const {
            Property::Mod* pMods;
            auiCount = GetData<Property::Mod>(1, pMods);
            return pMods;
        }

        template <class Functor>
        BSContainer::ForEachResult ForEachPropertyMod(Functor& arFunctor) {
            unsigned int uiCount;
            Property::Mod* pMods = PropertyMods(uiCount);
            BSContainer::ForEachResult eResult = BSContainer::kContinue;
            for (unsigned int i = 0; eResult == BSContainer::kContinue && i < uiCount; ++i)
                eResult = arFunctor(pMods[i]);
            return eResult;
        }

        struct InitModFunctor {
            TESForm*& rOwner;
            BSContainer::ForEachResult operator()(Property::Mod& arMod) { arMod.Init(rOwner); return BSContainer::kContinue; }
        };

    protected:
        void SortPropertyMods(const Property::BridgeI* apBridge);
        void Init(TESForm* apOwner);
    };
}

// src: PC_PDB_2019 0x14004b390
void BGSMod::Container::Init(TESForm* apOwner) {
    InitFunctor functor = { &apOwner };
    ForEachAttachment(functor);
    InitModFunctor modFunctor = { apOwner };
    ForEachPropertyMod(modFunctor);
    SortPropertyMods(nullptr);
}
}   // namespace f4m_14004b390

// @f4 0x14004b460
namespace f4m_14004b460 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14004b460(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14004b460

// @f4 0x14004b4b0
namespace f4m_14004b4b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14004b4b0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14004b4b0

// @f4 0x14004b520
namespace f4m_14004b520 {
struct S { uint8_t* flag; void* obj; };
int FUN_14004b520(S* self, void* a, void* b) {
    if (b) {
        void* obj = self->obj;
        uint8_t* flag = self->flag;
        void** vt = *(void***)obj;
        bool r = ((bool(*)(void*, void*))vt[3])(obj, b);
        *flag &= (uint8_t)r;
    }
    return 1;
}
}   // namespace f4m_14004b520

// @f4 0x14004b580
namespace f4m_14004b580 {
struct S { uint8_t* flag; void* obj; };
int FUN_14004b580(S* self, void* a, void* b) {
    if (b) {
        void* obj = self->obj;
        uint8_t* flag = self->flag;
        void** vt = *(void***)obj;
        bool r = ((bool(*)(void*, void*))vt[4])(obj, b);
        *flag &= (uint8_t)r;
    }
    return 1;
}
}   // namespace f4m_14004b580

// @f4 0x14004b860
namespace f4m_14004b860 {
// src: PC_PDB_2019 0x14004b860 (declaration types; members are read and written at byte offsets)

uint32_t FUN_1402f1830(uint8_t*);
uint8_t* FUN_14004e6a0(uint8_t*, uint8_t*);

uint32_t FUN_14004b860(uint64_t a0, uint8_t* a1)
{
    uint64_t l28[4];
    uint64_t v0;
    uint32_t v1;
    uint64_t t0;
    uint64_t t1;
    uint32_t r2;
    t0 = *(uint64_t*)(a1);
    *(uint64_t*)((uint8_t*)l28) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)l28 + 0x8) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)l28 + 0x10) = (uint64_t)0;
    *(uint32_t*)((uint8_t*)l28 + 0x18) = 0x2b;
    *(uint8_t*)((uint8_t*)l28 + 0x1c) = (uint8_t)0x0;
    if ((t0 != (uint64_t)0)) {
        *(uint8_t*)((uint8_t*)l28 + 0x1b) = (uint8_t)((uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)t0 + 0xc6) & (uint8_t)0x1);
        *(uint8_t*)((uint8_t*)l28 + 0x1c) = (uint8_t)((uint8_t)((uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)(t0 + (uint64_t)0x88) + 0x3e) >> (uint8_t)0x1) & (uint8_t)0x1);
        *(uint8_t*)((uint8_t*)l28 + 0x18) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)(t0 + (uint64_t)0x88) + 0x3a);
        *(uint8_t*)((uint8_t*)l28 + 0x19) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)(t0 + (uint64_t)0x88) + 0x3b);
        *(uint8_t*)((uint8_t*)l28 + 0x1a) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)(t0 + (uint64_t)0x88) + 0x3c);
        FUN_14004e6a0((uint8_t*)(t0 + (uint64_t)0x88), ((uint8_t*)l28));
        t1 = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
        r2 = FUN_1402f1830(((uint8_t*)l28));
        *(uint32_t*)((uint8_t*)(uint8_t*)t1) = (*(uint32_t*)((uint8_t*)(uint8_t*)t1) + r2);
        v0 = t1;
        v1 = r2;
    } else {
        v0 = a0;
        v1 = 0;
    }
    return 1;
}
}   // namespace f4m_14004b860

// @f4 0x14004b930
namespace f4m_14004b930 {
extern void FUN_14004a1f0(void*, void*);

int FUN_14004b930(void** pp, void* b)
{
    FUN_14004a1f0(b, *pp);
    return 1;
}
}   // namespace f4m_14004b930

// @f4 0x14004b970
namespace f4m_14004b970 {
extern void FUN_1402fbf80(void*, void*);

int FUN_14004b970(void** pp, void* b)
{
    FUN_1402fbf80(b, *pp);
    return 1;
}
}   // namespace f4m_14004b970

// @f4 0x14004b9b0
namespace f4m_14004b9b0 {
void FUN_14004a280(void*, void*);

int FUN_14004b9b0(void* apArg1, void* apArg2)
{
    FUN_14004a280(apArg2, *(void**)apArg1);
    return 1;
}
}   // namespace f4m_14004b9b0

// @f4 0x14004b9f0
namespace f4m_14004b9f0 {
void FUN_1402fc160(void*, void*);

int FUN_14004b9f0(void* apArg1, void* apArg2)
{
    FUN_1402fc160(apArg2, *(void**)apArg1);
    return 1;
}
}   // namespace f4m_14004b9f0

// @f4 0x14004ba30
namespace f4m_14004ba30 {
// src: PDB 1.10.155
namespace BGSMod {
namespace Attachment {

struct Mod {
    void* vftable;
};

struct Instance {
    Mod* pMod;
};

} // namespace Attachment
} // namespace BGSMod

class TESForm;

// src: PDB 1.10.155 (BGSMod::Attachment::Instance::Init)
void FUN_14004a130(BGSMod::Attachment::Instance* instance, TESForm* form);

// Copies the mod's form into the destination attachment instance.
// src: PDB 1.10.155 (<lambda_4ee126a6629ff57b8bc8d17cdcbe0255>::operator())
__int64 FUN_14004ba30(BGSMod::Attachment::Instance* arMod, BGSMod::Attachment::Instance* a2)
{
    FUN_14004a130(a2, (TESForm*)arMod->pMod->vftable);
    return 1;
}
}   // namespace f4m_14004ba30

// @f4 0x14004ba70
namespace f4m_14004ba70 {
extern void FUN_1402fc330(void*, void*);

int FUN_14004ba70(void*** pp, void* b)
{
    FUN_1402fc330(b, **pp);
    return 1;
}
}   // namespace f4m_14004ba70
