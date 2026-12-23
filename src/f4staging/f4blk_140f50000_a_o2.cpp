// src/f4staging/f4blk_140f50000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>

// @f4 0x140f5a280
namespace f4m_140f5a280 {
// Runs FUN_140f5b550(true) on the part at +0xf0 inside the thread's memory context 0x70, restoring the previous context afterwards.
// Real names unknown.

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope140f5a280
{
    MemoryContextScope140f5a280(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope140f5a280() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct Part140f5a280
{
    void FUN_140f5b550(bool enable) throw();
};

struct Owner140f5a280
{
    void Run();

    char unk00[0xf0];
    Part140f5a280 part;   // f0
};

void Owner140f5a280::Run()
{
    MemoryContextScope140f5a280 scope(0x70);
    part.FUN_140f5b550(true);
}
}   // namespace f4m_140f5a280

// @f4 0x140f5a2d0
namespace f4m_140f5a2d0 {
enum MEM_CONTEXT {
    MEM_CONTEXT_PATHING = 0x70  // src: reasoned name for pathing node allocation
};

extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;  // Thread-local allocation context.

class AutoMemContext {  // src: PC_PDB_2019 0x1400078e0
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(DAT_146a8c9c0) {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext() {
        DAT_146a8c9c0 = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager {  // src: PC_PDB_2019 0x141b0efd0
public:
    static MemoryManager& Instance() {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned) throw();

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence) throw();
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator) throw();
void FUN_141b10d00(BSTArrayBase* array) throw();
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize) throw();
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t frontCount,
                   uint32_t shiftCount, uint32_t backCount, uint32_t itemSize) throw();

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() throw() {
        FUN_141b10fd0(this);
        FUN_141b10d00(this);
    }

    bool SetSize(uint32_t count) {
        if (count == 0) {
            if (data)
                size = 0;
        } else if (count != size && count > capacity) {
            const bool allocated = capacity == 0
                                       ? FUN_141b10ff0(this, count, sizeof(T))
                                       : FUN_141b11070(this, count, size, 0, 0, sizeof(T));
            if (!allocated)
                return false;
        }
        size = count;
        return true;
    }

    uint32_t AddUninitialized() {
        const uint32_t index = size;
        SetSize(index + 1);
        return index;
    }

    T& operator[](uint32_t index) {
        return static_cast<T*>(data)[index];
    }

    const T& operator[](uint32_t index) const {
        return static_cast<const T*>(data)[index];
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArrayRefCounted : public BSTArray<T, Allocator> {
public:
    BSTArrayRefCounted() throw() : refCount(0) {}

private:
    uint32_t refCount;
};

class BSPathingAvoidNode {
    uint32_t unk00;
    NiPoint3 unk04;
    NiPoint3 unk10;
    float unk1C;
    float unk20;
};

class BSPathingAvoidNodeArray : public BSTArrayRefCounted<BSPathingAvoidNode> {
public:
    BSPathingAvoidNodeArray() throw() {}

    static void* operator new(size_t size) throw() {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
};

class SpectatorPackage;
class SpectatorThreatInfo {
    friend class SpectatorPackage;

    void GetAvoidNode(BSPathingAvoidNode& node) const throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

class TESPackage {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
};

class NiAVObject;
template <class T>
class NiPointer {
    T* object;
};

class SpectatorPackage : public TESPackage {
public:
    BSPathingAvoidNodeArray* CreateAvoidNodeArray() const;

private:
    uint64_t iLastPathRequestTime;
    float fTimer;
    float fConversationTimer;
    float fEventRadius;
    bool bFlagCompleted;
    NiPoint3 EventCenter;
    BSTArray<SpectatorThreatInfo> ThreatInfoList;
    NiPointer<NiAVObject> spDebugGeometry;
};

// src: PC_PDB_2019 0x140f5a2d0
BSPathingAvoidNodeArray* SpectatorPackage::CreateAvoidNodeArray() const {
    AutoMemContext context(MEM_CONTEXT_PATHING);
    BSPathingAvoidNodeArray* nodes = new BSPathingAvoidNodeArray;

    const int threatCount = static_cast<int>(ThreatInfoList.size);
    for (int index = 0; index < threatCount; ++index) {
        const SpectatorThreatInfo& threat = ThreatInfoList[index];
        const uint32_t nodeIndex = nodes->AddUninitialized();
        threat.GetAvoidNode((*nodes)[nodeIndex]);
    }
    return nodes;
}
}   // namespace f4m_140f5a2d0

// @f4 0x140f5a460
namespace f4m_140f5a460 {
class Actor {
public:
    struct RefCountedBase {
        virtual ~RefCountedBase();
        virtual void DeleteThis();

        void DecRef() {
            if (((_InterlockedDecrement(&refCount)) & 0x3FF) == 0) {
                DeleteThis();
            }
        }

        volatile long refCount;
    };

    uint8_t pad00[0x20];
    RefCountedBase refBase;
};

struct NiPtr {
    Actor* m_pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

struct SpectatorThreatInfo {
    uint32_t handle;
    uint8_t pad04[0x3C];
};

extern "C" {
    bool FUN_141b10f40(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t newCapacity, uint32_t itemSize);
    bool FUN_140023870(const uint32_t* handle, NiPtr* out);
    uint32_t FUN_140dd0400(BSScrapArray<Actor*>* arr, Actor** actor);
}

inline NiPtr GetSmartPtr(uint32_t handle) {
    NiPtr out;
    out.m_pObject = 0;
    FUN_140023870(&handle, &out);
    return out;
}

class SpectatorPackage {
public:
    uint8_t pad00[0xF0];
    BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator> ThreatInfoList;
    uint8_t pad108[0x08];

    void CreateThreatArray(BSScrapArray<Actor*>& aArray);
};

// src: PC_PDB_2019 0x140f5a460
void SpectatorPackage::CreateThreatArray(BSScrapArray<Actor*>& aArray) {
    if (aArray.data != 0) {
        aArray.size = 0;
    }

    uint32_t count = ThreatInfoList.size;
    uint32_t cap = aArray.capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&aArray);
    FUN_141b10f40(&aArray, functor, cap, count > cap ? count : cap, sizeof(Actor*));

    for (uint32_t i = 0; i < count; ++i) {
        NiPtr spsource = GetSmartPtr(static_cast<SpectatorThreatInfo*>(ThreatInfoList.data)[i].handle);
        if (spsource.m_pObject != 0) {
            _InterlockedIncrement(&spsource.m_pObject->refBase.refCount);
            Actor* cur = spsource.m_pObject;
            Actor* arg = cur;
            FUN_140dd0400(&aArray, &arg);
            cur->refBase.DecRef();
        }
    }
}
}   // namespace f4m_140f5a460

// @f4 0x140f5a570
namespace f4m_140f5a570 {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDwordE0To0AndE4To4AndE8To8(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[56];
    dest[1] = src[57];
    dest[2] = src[58];
    return dest;
}
}   // namespace f4m_140f5a570

// @f4 0x140f5a5a0
namespace f4m_140f5a5a0 {
struct Self140f5a5a0 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; void* f078; void* f080; void* f088; void* f090; void* f098; void* f0a0; void* f0a8; void* f0b0; void* f0b8; void* f0c0; void* f0c8; void* f0d0;
    float value;
};

// src: reasoned - field accessor at offset 0xd8
float FUN_140f5a5a0(Self140f5a5a0* self)
{
    return self->value;
}
}   // namespace f4m_140f5a5a0

// @f4 0x140f5a5b0
namespace f4m_140f5a5b0 {
class BGSSaveFormBuffer;

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);    // slot 17

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019 (NiPoint3)
struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveFormID(uint32_t formID, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};


#pragma pack(push, 1)
// src: PC_PDB_2019 (BGSSaveLoadFormHeader)
struct BGSSaveLoadFormHeader
{
    uint8_t cFormID[3];         // 00
    uint32_t uiChangeFlags;     // 03
    uint8_t pad07[0x10 - 0x07];
};
#pragma pack(pop)

// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    // src: reasoned name (bit of the change flags saved with the form)
    bool GetChangeFlag(uint32_t bit) const { return (Header.uiChangeFlags >> bit) & 1; }

    BGSSaveLoadFormHeader Header;   // 18
    TESForm* pForm;                 // 28
};

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

// src: PC_PDB_2019 (TESPackage)
class TESPackage : public TESForm
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    uint8_t pad20[0xc8 - 0x20];
};

// src: PC_PDB_2019 (SpectatorThreatInfo)
class SpectatorThreatInfo
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    uint8_t pad00[0x40];
};

// src: PC_PDB_2019 (SpectatorPackage)
class SpectatorPackage : public TESPackage
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    uint64_t iLastPathRequestTime;                  // c8
    float fTimer;                                   // d0
    float fConversationTimer;                       // d4
    float fEventRadius;                             // d8
    bool bFlagCompleted;                            // dc
    NiPoint3 EventCenter;                           // e0
    BSTArray<SpectatorThreatInfo> ThreatInfoList;   // f0
    void* spDebugGeometry;                          // 108
};

// the game clock that iLastPathRequestTime is taken from (real name unknown)
extern uint64_t DAT_145b5b6d8;

// src: PC_PDB_2019 0x140f5a5b0
void SpectatorPackage::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    TESPackage::SaveGame(apSaveGameBuffer);
    uint64_t elapsed = DAT_145b5b6d8 - iLastPathRequestTime;
    apSaveGameBuffer->Write(elapsed);
    apSaveGameBuffer->Write(fTimer);
    apSaveGameBuffer->Write(fConversationTimer);
    apSaveGameBuffer->Write(fEventRadius);
    apSaveGameBuffer->Write(bFlagCompleted);
    apSaveGameBuffer->Write(EventCenter);
    const BSTArray<SpectatorThreatInfo>* threats = &ThreatInfoList;
    const uint32_t count = threats ? ThreatInfoList.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i)
        (*threats)[i].SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_140f5a5b0

// @f4 0x140f5a770
namespace f4m_140f5a770 {
// src: PC_PDB_2019
class BGSLoadGameBuffer
{
public:
    uint32_t LoadVariableSizedValue();
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
};

// src: PC_PDB_2019
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

extern uint64_t DAT_145b5b6d8;      // the current game time in ticks

class NiAVObject;

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

// src: PC_PDB_2019
class SpectatorThreatInfo
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    uint8_t pad00[0x40];
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
    bool SetSize(uint32_t auiSize);
};

// src: PC_PDB_2019
class TESPackage
{
public:
    virtual ~TESPackage();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    uint8_t pad08[0xc8 - 0x08];
};

// src: PC_PDB_2019
class SpectatorPackage : public TESPackage
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    uint64_t iLastPathRequestTime;                                      // c8
    float fTimer;                                                       // d0
    float fConversationTimer;                                           // d4
    float fEventRadius;                                                 // d8
    bool bFlagCompleted;                                                // dc
    NiPoint3 EventCenter;                                               // e0
    BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator> ThreatInfoList; // f0
    NiPointer<NiAVObject> spDebugGeometry;                              // 108
};

// src: PC_PDB_2019 0x140f5a770
void SpectatorPackage::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    TESPackage::LoadGame(apLoadGameBuffer);
    uint64_t ipathTimeDelta = 0;
    apLoadGameBuffer->LoadDataEndian(&ipathTimeDelta, sizeof(ipathTimeDelta), sizeof(ipathTimeDelta));
    iLastPathRequestTime = DAT_145b5b6d8 - ipathTimeDelta;
    apLoadGameBuffer->LoadDataEndian(&fTimer, sizeof(fTimer), sizeof(fTimer));
    apLoadGameBuffer->LoadDataEndian(&fConversationTimer, sizeof(fConversationTimer), sizeof(fConversationTimer));
    apLoadGameBuffer->LoadDataEndian(&fEventRadius, sizeof(fEventRadius), sizeof(fEventRadius));
    apLoadGameBuffer->LoadDataEndian(&bFlagCompleted, sizeof(bFlagCompleted), sizeof(bFlagCompleted));
    apLoadGameBuffer->LoadDataEndian(&EventCenter, sizeof(EventCenter), sizeof(float));
    const uint32_t uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator>& threats = ThreatInfoList;
    threats.SetSize(uiCount);
    for (uint32_t i = 0; i < uiCount; ++i)
        threats[i].LoadGame(apLoadGameBuffer);
}
}   // namespace f4m_140f5a770

// @f4 0x140f5aee0
namespace f4m_140f5aee0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140f5aee0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140f5aee0

// @f4 0x140f5af10
namespace f4m_140f5af10 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140f5af10(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140f5af10

// @f4 0x140f5af40
namespace f4m_140f5af40 {
struct ReferenceRegistry {};
struct ObjectReference;

struct ReferenceManager
{
    uintptr_t managerState[64];
    ReferenceRegistry registry;
};

extern ReferenceManager* DAT_1438ccfd8;
void FUN_140006840(ReferenceRegistry* registry, ObjectReference* reference, uint32_t group);

struct ReferenceVisitor
{
    uint32_t group;

    bool FUN_140f5af40(ObjectReference* const& entry) const;
};

bool ReferenceVisitor::FUN_140f5af40(ObjectReference* const& entry) const
{
    if (entry)
        FUN_140006840(&DAT_1438ccfd8->registry, entry, group);
    return false;
}
}   // namespace f4m_140f5af40

// @f4 0x140f5afc0
namespace f4m_140f5afc0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f5afc0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f5afc0
