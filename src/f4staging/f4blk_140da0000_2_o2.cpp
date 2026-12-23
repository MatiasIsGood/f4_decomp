// src/f4staging/f4blk_140da0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x140da2170
namespace f4m_140da2170 {
struct Part;

// An object holding an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;
};

void FUN_140e3b380(Part* part);

// Passes the part on when there is one.
void FUN_140da2170(Owner* owner)
{
    if (owner->part)
        FUN_140e3b380(owner->part);
}
}   // namespace f4m_140da2170

// @f4 0x140da2190
namespace f4m_140da2190 {
struct Part;

// An object holding an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;
};

void FUN_140e3b3c0(Part* part);

// Passes the part on when there is one.
void FUN_140da2190(Owner* owner)
{
    if (owner->part)
        FUN_140e3b3c0(owner->part);
}
}   // namespace f4m_140da2190

// @f4 0x140da21b0
namespace f4m_140da21b0 {
extern "C" void FUN_140e2c880(void* obj, void* param);

struct FUN_140da21b0_Class
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
    uint64_t unk_field_43;
    uint64_t unk_field_44;
    uint64_t unk_field_45;
    uint64_t unk_field_46;
    uint64_t unk_field_47;
    uint64_t unk_field_48;
    uint64_t unk_field_49;
    uint64_t unk_field_50;
    uint64_t unk_field_51;
    uint64_t unk_field_52;
    uint64_t unk_field_53;
    uint64_t unk_field_54;
    uint64_t unk_field_55;
    uint64_t unk_field_56;
    uint64_t unk_field_57;
    uint64_t unk_field_58;
    uint64_t unk_field_59;
    uint64_t unk_field_60;
    uint64_t unk_field_61;
    uint64_t unk_field_62;
    uint64_t unk_field_63;
    uint64_t unk_field_64;
    uint64_t unk_field_65;
    uint64_t unk_field_66;
    uint64_t unk_field_67;
    uint64_t unk_field_68;
    uint64_t unk_field_69;
    uint64_t unk_field_70;
    uint64_t unk_field_71;
    uint64_t unk_field_72;
    uint64_t unk_field_73;
    uint64_t unk_field_74;
    uint64_t unk_field_75;
    uint64_t unk_field_76;
    uint64_t unk_field_77;
    uint64_t unk_field_78;
    uint64_t unk_field_79;
    uint64_t unk_field_80;
    uint64_t unk_field_81;
    uint64_t unk_field_82;
    uint64_t unk_field_83;
    uint64_t unk_field_84;
    uint64_t unk_field_85;
    uint64_t unk_field_86;
    uint64_t unk_field_87;
    uint64_t unk_field_88;
    uint64_t unk_field_89;
    uint64_t unk_field_90;
    uint64_t unk_field_91;
    uint64_t unk_field_92;
    uint64_t unk_field_93;
    uint64_t unk_field_94;
    uint64_t unk_field_95;
    uint64_t unk_field_96;
    void* unk_300;
};

extern "C" void FUN_140da21b0(FUN_140da21b0_Class* instance)
{
    void* target = instance->unk_300;

    if (target != nullptr)
    {
        FUN_140e2c880(target, instance);
    }
}
}   // namespace f4m_140da21b0

// @f4 0x140da21d0
namespace f4m_140da21d0 {
class NiAVObject;
class BSFaceGenNiNode;

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    BSFaceGenNiNode* GetFaceSkinnedNode() throw();
};

// src: PC_PDB_2019 (TESRace: its data flags at 0x1a0; bit 1 = FaceGen head)
class TESRace
{
public:
    bool UsesFaceGenHead() const { return (uiDataFlags >> 1) & 1; }

    char cRaceData[0x1a0];
    unsigned int uiDataFlags;   // 0x1a0
};

// src: PC_PDB_2019 (BSUtilities)
class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTryInternal, bool abDontAttach) throw();
};

extern const BSFixedString DAT_1458d4f70;   // the name of the skinned face node

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR
{
public:
    virtual NiAVObject* Get3D() const throw();
};

// src: PC_PDB_2019 (Actor: the current process at 0x300, the race at 0x418)
class Actor : public TESObjectREFR
{
public:
    virtual BSFaceGenNiNode* GetFaceNodeSkinned();

    void StoreHeadNodes(NiAVObject* apHead, BSFaceGenNiNode* apFaceNode) throw();

    char cActorData[0x300 - 0x08];
    AIProcess* pCurrentProcess;     // 0x300
    char cActorData2[0x418 - 0x308];
    TESRace* pRace;                 // 0x418
};

// The skinned face node: the process's, else (for a race with a FaceGen head) the one found by name in the 3D,
// which is then stored with the head nodes.
// src: PC_PDB_2019 0x140da21d0
BSFaceGenNiNode* Actor::GetFaceNodeSkinned()
{
    BSFaceGenNiNode* pFaceNode = pCurrentProcess ? pCurrentProcess->GetFaceSkinnedNode() : 0;
    if (!pFaceNode && pRace && pRace->UsesFaceGenHead())
    {
        pFaceNode = reinterpret_cast<BSFaceGenNiNode*>(BSUtilities::GetObjectByName(TESObjectREFR::Get3D(), DAT_1458d4f70, true, true));
        if (pFaceNode)
            StoreHeadNodes(0, pFaceNode);
    }
    return pFaceNode;
}
}   // namespace f4m_140da21d0

// @f4 0x140da2270
namespace f4m_140da2270 {
class NiRTTI;
class BSFixedString;
class NiObject { public: static NiObject* DynamicCast(const NiRTTI* apRTTI, const NiObject* apObject) throw(); };
class NiAVObject : public NiObject {};
class NiNode : public NiAVObject {};
class BSFaceGenNiNode : public NiNode {};
extern NiRTTI DAT_145a01260;
extern BSFixedString DAT_1458d4f70;
class BSUtilities { public: static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abStoreInCache, bool abCheckExact) throw(); };
class AIProcess
{
public:
    char unk00[0xdf];
    unsigned char ucFaceFlag;
    void SetFaceSkinnedNode(BSFaceGenNiNode* apNode) throw();
    BSFaceGenNiNode* GetFaceSkinnedNode() throw();
};
struct ActorSub { char unk00[0x1a0]; unsigned int uiFlags; };
class TESObjectREFR { public: virtual void v00(); virtual NiAVObject* Get3D() const throw(); };
inline bool GetFlag(unsigned int auiFlags, unsigned int auiBit) { return ((auiFlags >> auiBit) & 1) != 0; }
class Actor : public TESObjectREFR
{
public:
    char unk08[0x2f8];
    AIProcess* pCurrentProcess;
    char unk308[0x110];
    ActorSub* pSub;
    void StoreHeadNodes(NiAVObject* apRoot, BSFaceGenNiNode* apOutNodeSkinned);
};
// src: PC_PDB_2019 0x140da2270
void Actor::StoreHeadNodes(NiAVObject* apRoot, BSFaceGenNiNode* apOutNodeSkinned)
{
    NiAVObject* pRoot = apRoot;
    if (!pRoot)
        pRoot = TESObjectREFR::Get3D();
    unsigned int uiF = pSub->uiFlags;
    bool bF = ((uiF >> 1) & 1) != 0;
    if (bF && pRoot && pCurrentProcess && pCurrentProcess->ucFaceFlag <= 1)
    {
        if (!apOutNodeSkinned)
        {
            const bool bTrue = true;
            apOutNodeSkinned = (BSFaceGenNiNode*)NiObject::DynamicCast(&DAT_145a01260, BSUtilities::GetObjectByName(pRoot, DAT_1458d4f70, bTrue, bTrue));
        }
        pCurrentProcess->SetFaceSkinnedNode(apOutNodeSkinned);
        pCurrentProcess->GetFaceSkinnedNode();
    }
}
}   // namespace f4m_140da2270

// @f4 0x140da2320
namespace f4m_140da2320 {
struct FUN_140da2320_Object
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
    uint64_t unk_field_43;
    uint64_t unk_field_44;
    uint64_t unk_field_45;
    uint64_t unk_field_46;
    uint64_t unk_field_47;
    uint64_t unk_field_48;
    uint64_t unk_field_49;
    uint64_t unk_field_50;
    uint64_t unk_field_51;
    uint64_t unk_field_52;
    uint64_t unk_field_53;
    uint64_t unk_field_54;
    uint64_t unk_field_55;
    uint64_t unk_field_56;
    uint64_t unk_field_57;
    uint64_t unk_field_58;
    uint64_t unk_field_59;
    uint64_t unk_field_60;
    uint64_t unk_field_61;
    uint64_t unk_field_62;
    uint64_t unk_field_63;
    uint64_t unk_field_64;
    uint64_t unk_field_65;
    uint64_t unk_field_66;
    uint64_t unk_field_67;
    uint64_t unk_field_68;
    uint64_t unk_field_69;
    uint64_t unk_field_70;
    uint64_t unk_field_71;
    uint64_t unk_field_72;
    uint64_t unk_field_73;
    uint64_t unk_field_74;
    uint64_t unk_field_75;
    uint64_t unk_field_76;
    uint64_t unk_field_77;
    uint64_t unk_field_78;
    uint64_t unk_field_79;
    uint64_t unk_field_80;
    uint64_t unk_field_81;
    uint64_t unk_field_82;
    uint64_t unk_field_83;
    uint64_t unk_field_84;
    uint64_t unk_field_85;
    uint64_t unk_field_86;
    uint64_t unk_field_87;
    uint64_t unk_field_88;
    uint64_t unk_field_89;
    uint64_t unk_field_90;
    uint64_t unk_field_91;
    uint64_t unk_field_92;
    uint64_t unk_field_93;
    uint64_t unk_field_94;
    uint64_t unk_field_95;
    uint64_t unk_field_96;
    void* unk300;
};

extern "C" void FUN_140e78cc0(void* rcx, FUN_140da2320_Object* rdx, void* r8);

extern "C" void FUN_140da2320(FUN_140da2320_Object* rcx, void* rdx)
{
    void* target = rcx->unk300;

    if (target != nullptr)
    {
        FUN_140e78cc0(target, rcx, rdx);
    }
}
}   // namespace f4m_140da2320

// @f4 0x140da2350
namespace f4m_140da2350 {
extern void* DAT_145ac64f0;

void FUN_140d5bd90(void*, void*, uint32_t, uint32_t);

void FUN_140da2350(void* object, uint8_t value, uint8_t value2)
{
    FUN_140d5bd90(DAT_145ac64f0, object, value, value2);
}
}   // namespace f4m_140da2350

// @f4 0x140da2610
namespace f4m_140da2610 {
extern "C" void FUN_140e77d60(void* self, void* out);
extern "C" uint32_t DAT_1438cce04;

struct FUN_140da2610_Struct {
    uint8_t unk000[0x300];
    void* unk300;
};

extern "C" uint32_t* FUN_140da2610(FUN_140da2610_Struct* self, uint32_t* out)
{
    void* p = self->unk300;
    if (p != nullptr) {
        FUN_140e77d60(p, out);
    } else {
        *out = DAT_1438cce04;
    }
    return out;
}
}   // namespace f4m_140da2610

// @f4 0x140da2b30
namespace f4m_140da2b30 {
// addr: 0x140da2b30
// src: public symbol Actor::GetFactionMinorCrime, PC_PDB_2019 0x140da2b30

struct BSExtraData;
struct ExtraDataList;

// A faction record; the minor-crime reaction is at +0xf4.
struct TESFaction_140da2b30 {
    char reserved[0xf4];
    int minorCrime;
};

BSExtraData* FUN_140096db0(const ExtraDataList*);
void FUN_140147ea0(void* out, const void* base, const void* changes);
void FUN_140148010(void* out, const void* base);
void FUN_141b10d00(BSTArrayBase* self);
void FUN_141b10fc0(BSTArrayBase* self);

class BSTSmallArrayHeapAllocatorCore_140da2b30 {
public:
    void FUN_141b11be0();

    uint32_t capacity : 31;
    uint32_t isLocal : 1;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator_140da2b30 : public BSTSmallArrayHeapAllocatorCore_140da2b30 {
public:
    BSTSmallArrayHeapAllocator_140da2b30() { capacity = 0; isLocal = 1; }
    union {
        void* heap;
        char local[N];
    };
};

template <class T, class Allocator>
class BSTArray_140da2b30 : public Allocator, public BSTArrayBase {
public:
    BSTArray_140da2b30() { FUN_141b10d00(this); }
    void Clear()
    {
        if (this->isLocal || this->heap) {
            this->FUN_141b11be0();
            this->size = 0;
        }
        FUN_141b10fc0(this);
    }
    struct iterator_140da2b30 {
        iterator_140da2b30(T* p) : ptr(p) {}
        T& operator*() const { return *ptr; }
        iterator_140da2b30& operator++() { ++ptr; return *this; }
        bool operator!=(const iterator_140da2b30& rhs) const { return ptr != rhs.ptr; }
        T* ptr;
    };
    T* data() { return (*(uint32_t*)this & 0x80000000u) ? (T*)this->local : (T*)this->heap; }
    iterator_140da2b30 begin() { return iterator_140da2b30(this->size == 0 ? 0 : data()); }
    iterator_140da2b30 end() { return iterator_140da2b30(this->size == 0 ? 0 : data() + this->size); }
};

template <class T, uint32_t N>
class BSTSmallArray_140da2b30 : public BSTArray_140da2b30<T, BSTSmallArrayHeapAllocator_140da2b30<sizeof(T) * N> > {
};

class Actor_140da2b30 {
public:
    int FUN_140da2b30();
private:
    char reserved0[0xe0];
    char* baseForm;
    char reserved1[0x18];
    ExtraDataList* extraDataList;
};

int Actor_140da2b30::FUN_140da2b30()
{
    int result = 0;
    BSTSmallArray_140da2b30<TESFaction_140da2b30*, 128> factionsA;
    char* npc = baseForm;
    BSExtraData* changes = FUN_140096db0(extraDataList);
    if (changes) {
        FUN_140147ea0(&factionsA, npc + 0xb8, (char*)changes + 0x20);
    } else {
        FUN_140148010(&factionsA, npc + 0xb8);
    }
    BSTSmallArray_140da2b30<TESFaction_140da2b30*, 128>::iterator_140da2b30 it = factionsA.begin();
    BSTSmallArray_140da2b30<TESFaction_140da2b30*, 128>::iterator_140da2b30 last = factionsA.end();
    for (; it != last; ++it) {
        if (*it) {
            result += (*it)->minorCrime;
        }
    }
    factionsA.Clear();
    return result;
}
}   // namespace f4m_140da2b30

// @f4 0x140da2c40
namespace f4m_140da2c40 {
// addr: 0x140da2c40
// src: public symbol Actor::GetFactionMajorCrime, PC_PDB_2019 0x140da2c40

struct BSExtraData;
struct ExtraDataList;

// A faction record; the major-crime value is at +0xf0.
struct TESFaction_140da2c40 {
    char reserved[0xf0];
    int majorCrime;
};

BSExtraData* FUN_140096db0(const ExtraDataList*);
void FUN_140147ea0(void* out, const void* base, const void* changes);
void FUN_140148010(void* out, const void* base);
void FUN_141b10d00(BSTArrayBase* self);
void FUN_141b10fc0(BSTArrayBase* self);

class BSTSmallArrayHeapAllocatorCore_140da2c40 {
public:
    void FUN_141b11be0();

    uint32_t capacity : 31;
    uint32_t isLocal : 1;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator_140da2c40 : public BSTSmallArrayHeapAllocatorCore_140da2c40 {
public:
    BSTSmallArrayHeapAllocator_140da2c40() { capacity = 0; isLocal = 1; }
    union {
        void* heap;
        char local[N];
    };
};

template <class T, class Allocator>
class BSTArray_140da2c40 : public Allocator, public BSTArrayBase {
public:
    BSTArray_140da2c40() { FUN_141b10d00(this); }
    void Clear()
    {
        if (this->isLocal || this->heap) {
            this->FUN_141b11be0();
            this->size = 0;
        }
        FUN_141b10fc0(this);
    }
    struct iterator_140da2c40 {
        iterator_140da2c40(T* p) : ptr(p) {}
        T& operator*() const { return *ptr; }
        iterator_140da2c40& operator++() { ++ptr; return *this; }
        bool operator!=(const iterator_140da2c40& rhs) const { return ptr != rhs.ptr; }
        T* ptr;
    };
    T* data() { return (*(uint32_t*)this & 0x80000000u) ? (T*)this->local : (T*)this->heap; }
    iterator_140da2c40 begin() { return iterator_140da2c40(this->size == 0 ? 0 : data()); }
    iterator_140da2c40 end() { return iterator_140da2c40(this->size == 0 ? 0 : data() + this->size); }
};

template <class T, uint32_t N>
class BSTSmallArray_140da2c40 : public BSTArray_140da2c40<T, BSTSmallArrayHeapAllocator_140da2c40<sizeof(T) * N> > {
};

class Actor_140da2c40 {
public:
    int FUN_140da2c40();
private:
    char reserved0[0xe0];
    char* baseForm;
    char reserved1[0x18];
    ExtraDataList* extraDataList;
};

int Actor_140da2c40::FUN_140da2c40()
{
    int result = 0;
    BSTSmallArray_140da2c40<TESFaction_140da2c40*, 128> factionsA;
    char* npc = baseForm;
    BSExtraData* changes = FUN_140096db0(extraDataList);
    if (changes) {
        FUN_140147ea0(&factionsA, npc + 0xb8, (char*)changes + 0x20);
    } else {
        FUN_140148010(&factionsA, npc + 0xb8);
    }
    BSTSmallArray_140da2c40<TESFaction_140da2c40*, 128>::iterator_140da2c40 it = factionsA.begin();
    BSTSmallArray_140da2c40<TESFaction_140da2c40*, 128>::iterator_140da2c40 last = factionsA.end();
    for (; it != last; ++it) {
        if (*it) {
            result += (*it)->majorCrime;
        }
    }
    factionsA.Clear();
    return result;
}
}   // namespace f4m_140da2c40

// @f4 0x140da2fb0
namespace f4m_140da2fb0 {
__int64 FUN_140da3190(__int64, __int64, int) throw();
__int64 FUN_140e46390(__int64, __int64, __int64);
extern "C" __int64 FUN_140f5de90(__int64);

struct ProcessInfo
{
    uint8_t pad0[0xdf];
    volatile uint8_t flagDF; // +0xdf
};

static __forceinline void StoreFallback(__int64& out, __int64 actorValue, int& zero, __int64& selfValue, __int64 self, __int64& result)
{
    out = actorValue;
    zero = 0;
    selfValue = self;
    result = (__int64)FUN_140da3190((__int64)selfValue, (__int64)out, (int)((int)zero));
}

static __forceinline bool IsNotReady(__int64 state)
{
    return (unsigned int)(state) != (int)4;
}

__int64 FUN_140da2fb0(__int64 a0, __int64 a1)
{
    __int64 result;
    __int64 actorCopy = a1;
    __int64 selfCopy = a0;
    unsigned int flag;
    __int64 process;
    __int64 selfProcess;
    __int64 knowledge;
    __int64 knowledgeResult;
    __int64 sharedResult;
    __int64 out;
    __int64 selfLocal;
    int zero;
    {
        if (a1 != 0)
        {
            process = *(__int64*)((uint8_t*)a1 + 0x300);
            if (process != 0)
            {
                ProcessInfo* __restrict info = (ProcessInfo*)process;
                flag = (unsigned int)(info->flagDF);
                if (flag == 0)
                {
                    selfProcess = *(__int64*)((uint8_t*)a0 + 0x300);
                    if (selfProcess != 0)
                    {
                        knowledge = FUN_140e46390(selfProcess, a0, a1);
                        knowledgeResult = knowledge;
                        if (knowledge != 0)
                        {
                            sharedResult = (unsigned int)(*(int*)((uint8_t*)knowledge + 0x18));
                            if (IsNotReady(sharedResult))
                                goto fallbackLabel;
                            __int64 tailResult = (__int64)FUN_140f5de90((__int64)knowledgeResult);
                            result = (__int64)(tailResult);
                            return result;
                        }
                    }
                }
            }
        }
        StoreFallback(out, actorCopy, zero, selfLocal, selfCopy, sharedResult);
fallbackLabel:;
    }
    result = (__int64)(sharedResult);
    return result;
}
}   // namespace f4m_140da2fb0
