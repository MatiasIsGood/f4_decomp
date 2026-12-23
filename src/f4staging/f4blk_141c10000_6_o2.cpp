// src/f4staging/f4blk_141c10000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>

// @f4 0x141c16430
namespace f4m_141c16430 {
// src: PC_PDB_2019 0x141c16430 (names, layouts, line map; BSTHashMap/BSTScatterTableKernel)
// src: fnv_decomp (CC0) nianimation/nicontrollersequence.cpp:2650 (shape of NiControllerSequence::ProcessClone)
// src: CommonLibF4 include/RE/B/BSTHashMap.h (BSTScatterTableDefaultHashPolicy, BSTScatterTableKernel structure)

namespace BSCRC32 {
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 aiSize, unsigned int aiCRC);
}

class NiCloningProcess;

class NiObject : public NiRefObject {
public:
    virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b(); virtual void v0c(); virtual void v0d();
    virtual void v0e(); virtual void v0f(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v1a(); virtual void v1b(); virtual void v1c(); virtual void v1d(); virtual void v1e(); virtual void v1f();
    virtual void ProcessClone(NiCloningProcess& kCloning);
};

class NiObjectNET : public NiObject {};
class NiAVObject : public NiObjectNET {};
class NiTimeController : public NiObject {};
class NiInterpController : public NiTimeController {};
class NiControllerManager : public NiTimeController {};
class NiInterpolator : public NiObject {};
class NiBlendInterpolator : public NiInterpolator {};

template<class T> class NiPointer {
public:
    T* m_pObject;
    operator T*() const { return m_pObject; }
    NiPointer& operator=(T* pObject) {
        T* pOld = m_pObject;
        if (pOld != pObject) {
            if (pObject) pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld) pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& r) {
        T* pOld = m_pObject;
        if (pOld != r.m_pObject) {
            T* pNew = r.m_pObject;
            if (pNew) pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld) pOld->DecRefCount();
        }
        return *this;
    }
};

template<class K, class V> struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template<class K> struct BSTScatterTableDefaultHashPolicy {
    __forceinline unsigned int operator()(K a_key) const {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, (unsigned __int64)a_key, 0);
        return uiCRC;
    }
};

template<class K, class V> class BSTScatterTableKernel {
public:
    typedef BSTScatterTableEntry<K, V> Entry;
    __forceinline unsigned int CalcHash(K a_key) const {
        BSTScatterTableDefaultHashPolicy<K> hasher;
        return hasher(a_key);
    }
    __forceinline unsigned int CalcPos(unsigned int a_hash, unsigned int a_size) const {
        return a_hash & (a_size - 1);
    }
    __forceinline Entry* GetEntryAt(Entry* a_table, unsigned int a_pos) const {
        return &a_table[a_pos];
    }
    __forceinline bool IsBucketUsed(const Entry* a_entry) const {
        return a_entry && a_entry->pNext != 0;
    }
    __forceinline bool KeysMatch(K a_lhs, K a_rhs) const {
        return a_lhs == a_rhs;
    }
    __forceinline Entry* AdvanceEntry(const Entry* a_entry) const {
        return a_entry->pNext;
    }
    __forceinline V GetValue(const Entry* a_entry) const {
        return a_entry->value;
    }
};

template<class K, class V> class BSTHashMap : public BSTScatterTableKernel<K, V> {
public:
    typedef BSTScatterTableEntry<K, V> Entry;
    unsigned char pad00[0xc];
    unsigned int uiSize;            // 0xc
    unsigned char pad10[0x8];
    Entry* pTerminator;             // 0x18
    unsigned char pad20[0x8];
    Entry* pTable;                  // 0x28

    __forceinline Entry* FindEntry(K pKey) const {
        unsigned int uiCRC = CalcHash(pKey);
        Entry* pItem = 0;
        if (pTable) {
            Entry* p = GetEntryAt(pTable, CalcPos(uiCRC, uiSize));
            if (IsBucketUsed(p)) {
                do {
                    if (KeysMatch(p->key, pKey)) { pItem = p; break; }
                    p = AdvanceEntry(p);
                } while (p && p != pTerminator);
            }
        }
        return pItem;
    }

    bool GetAt(K pKey, V& pVal) const {
        Entry* pItem = FindEntry(pKey);
        bool bFound = pItem != 0;
        if (bFound) pVal = GetValue(pItem);
        return bFound;
    }
};

class NiCloningProcess {
public:
    BSTHashMap<NiObject*, NiObject*> m_kCloneMap;
    __forceinline bool GetClone(NiObject* a_obj, NiObject*& a_clone) const {
        return m_kCloneMap.GetAt(a_obj, a_clone);
    }
};

class NiControllerSequence : public NiObject {
public:
    enum AnimState { INACTIVE = 0 };
    struct InterpArrayItem {
        NiPointer<NiInterpolator> m_spInterpolator;     // 0x00
        NiPointer<NiInterpController> m_spInterpCtlr;   // 0x08
        NiBlendInterpolator* m_pkBlendInterp;           // 0x10
        unsigned char m_ucBlendIdx;                     // 0x18
        unsigned char m_ucPriority;                     // 0x19
    };

    unsigned char pad10[0x8];
    unsigned int m_uiArraySize;                         // 0x18
    unsigned int m_uiArrayGrowBy;                       // 0x1c
    InterpArrayItem* m_pkInterpArray;                   // 0x20
    unsigned char pad28[0x38];
    NiControllerManager* m_pkOwner;                     // 0x60
    AnimState m_eState;                                 // 0x68
    unsigned char pad6c[0x14];
    NiControllerSequence* m_pkPartnerSequence;          // 0x80
    unsigned char pad88[8];
    NiAVObject* m_pkAccumRoot;                          // 0x90
    virtual void ProcessClone(NiCloningProcess& kCloning);
};

void NiControllerSequence::ProcessClone(NiCloningProcess& kCloning)
{
    NiObject::ProcessClone(kCloning);
    NiObject* pkClone = 0;
    kCloning.GetClone(this, pkClone);
    NiControllerSequence* pkDest = (NiControllerSequence*)pkClone;
    for (unsigned int ui = 0; ui < m_uiArraySize; ui++) {
        NiInterpolator* pkInterp = m_pkInterpArray[ui].m_spInterpolator;
        if (!pkInterp)
            continue;
        if (!m_pkOwner) {
            pkInterp->ProcessClone(kCloning);
            NiInterpController* pkCtrl = m_pkInterpArray[ui].m_spInterpCtlr;
            if (pkCtrl)
                pkCtrl->ProcessClone(kCloning);
        } else {
            if (!m_eState) {
                pkInterp->ProcessClone(kCloning);
            } else if (kCloning.GetClone(pkInterp, pkClone)) {
                pkDest->m_pkInterpArray[ui].m_spInterpolator = (NiInterpolator*)pkClone;
            } else {
                pkDest->m_pkInterpArray[ui].m_spInterpolator = m_pkInterpArray[ui].m_spInterpolator;
            }
            if (kCloning.GetClone(m_pkInterpArray[ui].m_spInterpCtlr, pkClone))
                pkDest->m_pkInterpArray[ui].m_spInterpCtlr = (NiInterpController*)pkClone;
            else
                pkDest->m_pkInterpArray[ui].m_spInterpCtlr = m_pkInterpArray[ui].m_spInterpCtlr;
            if (kCloning.GetClone(m_pkInterpArray[ui].m_pkBlendInterp, pkClone))
                pkDest->m_pkInterpArray[ui].m_pkBlendInterp = (NiBlendInterpolator*)pkClone;
            else
                pkDest->m_pkInterpArray[ui].m_pkBlendInterp = m_pkInterpArray[ui].m_pkBlendInterp;
        }
    }
    if (kCloning.GetClone(m_pkOwner, pkClone))
        pkDest->m_pkOwner = (NiControllerManager*)pkClone;
    else
        pkDest->m_pkOwner = m_pkOwner;
    if (kCloning.GetClone(m_pkPartnerSequence, pkClone))
        pkDest->m_pkPartnerSequence = (NiControllerSequence*)pkClone;
    else
        pkDest->m_pkPartnerSequence = m_pkPartnerSequence;
    if (kCloning.GetClone(m_pkAccumRoot, pkClone))
        pkDest->m_pkAccumRoot = (NiAVObject*)pkClone;
    else
        pkDest->m_pkAccumRoot = m_pkAccumRoot;
}
}   // namespace f4m_141c16430

// @f4 0x141c16910
namespace f4m_141c16910 {
struct BinaryStream;

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class StringPalette_141c16910
{
public:
    virtual void v00();
    virtual void DeleteThis();
    volatile long refCount;
};

struct Item_141c16910
{
    char data[0x28];
};

void FUN_141c14970(Item_141c16910* item, StringPalette_141c16910* palette, BinaryStream* stream);

struct Sequence_141c16910
{
    virtual void v00();
    char pad08[0x10];
    uint32_t arraySize;                 // 0x18
    char pad1c[0x28 - 0x1c];
    Item_141c16910* items;              // 0x28
    char pad30[0x98 - 0x30];
    StringPalette_141c16910* palette;   // 0x98

    void FUN_141c16910(BinaryStream* stream);
};

void FUN_141b94e70(Sequence_141c16910* self, BinaryStream* stream);

void Sequence_141c16910::FUN_141c16910(BinaryStream* stream)
{
    FUN_141b94e70(this, stream);
    if (palette)
    {
        for (uint32_t i = 0; i < arraySize; ++i)
            FUN_141c14970(&items[i], palette, stream);
        StringPalette_141c16910* held = palette;
        if (held)
        {
            palette = 0;
            if (AtomicDecrement(&held->refCount) == 0)
                held->DeleteThis();
        }
    }
}
}   // namespace f4m_141c16910

// @f4 0x141c169a0
namespace f4m_141c169a0 {
class NiRTTI {};
class NiTimeController;
class NiAVObject;
class NiInterpolator;
struct IDTag;
struct InterpArrayItem;

struct NiObjectNET
{
    void** vtable;
    volatile long refCount;
};

class NiAVObject : public NiObjectNET {};

struct BlendItem
{
    char data[0x48];
};

class NiTimeController
{
public:
    void** vtable;
    volatile long refCount;
    char pad10[0x38];
    BlendItem* blendArray;
    void** interpolators;
    unsigned short numInterpolators;
};

struct TargetObject
{
    void** vtable;
};

struct IDTag
{
    char name[0x28];
};

struct InterpArrayItem
{
    char pad0[0x10];
    NiInterpolator* interpolator;
    char pad18[0x8];
};

class NiControllerManager
{
public:
    char pad0[0xc0];
    TargetObject* target;
};

class NiControllerSequence
{
public:
    void** vtable;
    volatile long refCount;
    void* m_kName;
    unsigned int m_uiArraySize;
    unsigned int m_uiArrayGrowBy;
    InterpArrayItem* m_pkInterpArray;
    IDTag* m_pkIDTagArray;
    float m_fSeqWeight;
    void* m_spTextKeys;
    int m_eCycleType;
    float m_fFrequency;
    float m_fBeginKeyTime;
    float m_fEndKeyTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fLastScaledTime;
    NiControllerManager* m_pkOwner;
    char extraPad[8];

    // src: PC_PDB_2019 0x141c169a0
    void ChangeBlendInterpolator(NiAVObject* apRoot);
};

extern "C" NiRTTI DAT_145c0a860;
extern "C" unsigned short DAT_142e1cc04;

extern "C" NiTimeController* FUN_141b97e00(NiAVObject* obj, const NiRTTI* type);

static inline void add_ref(NiTimeController* p)
{
    _InterlockedIncrement(&p->refCount);
}

static inline void release_ref(NiTimeController* p)
{
    long count0 = _InterlockedDecrement(&p->refCount);
    if (count0 == 0)
        ((void(*)(NiTimeController*))p->vtable[1])(p);
}

// src: PC_PDB_2019 0x141c169a0
void NiControllerSequence::ChangeBlendInterpolator(NiAVObject* apRoot)
{
    NiTimeController* controller = FUN_141b97e00(apRoot, &DAT_145c0a860);
    if (controller)
    {
        add_ref(controller);
        TargetObject* target = m_pkOwner->target;
        unsigned int i = 0;
        if (i < m_uiArraySize)
        {
            void* savedR14;
            savedR14 = nullptr;
            do
            {
                IDTag* tag = &m_pkIDTagArray[i];
                void* found = ((void*(*)(TargetObject*, IDTag*))target->vtable[0x140/8])(target, tag);
                if (found)
                {
                    int n = controller->numInterpolators;
                    unsigned short j = 0;
                    if (n > 0)
                    {
                        for (; j < n; ++j)
                        {
                            if (controller->interpolators[j] == found)
                            {
                                if (j != DAT_142e1cc04)
                                    m_pkInterpArray[i].interpolator =
                                        (NiInterpolator*)&controller->blendArray[j];
                                break;
                            }
                        }
                    }
                }
                ++i;
            } while (i < m_uiArraySize);
        }
        release_ref(controller);
    }
}
}   // namespace f4m_141c169a0

// @f4 0x141c16e80
namespace f4m_141c16e80 {
void FUN_141c1a250(void* owner, void* self);

struct Obj2_141c16e80 {
    char pad0[0x50];
    float f50;
    float f54;
    char pad58[8];
    void* owner60;
    unsigned int state;
    float f6c;
    float f70;
    float f74;
    float f78;

    void FUN_141c16330(float t, bool b);
    void FUN_141c16e80(float a, float b, float c, float d, unsigned int* mode);
};

void Obj2_141c16e80::FUN_141c16e80(float a, float b, float c, float d, unsigned int* mode)
{
    unsigned int newState = *mode;
    bool changed = (state == 0 && newState != 0);
    state = newState;
    if (changed)
        FUN_141c1a250(owner60, this);
    if (newState == 1)
        f70 = 0.0f;
    f50 = b;
    f54 = c;
    f70 = -3.402823466e+38f;
    f74 = -3.402823466e+38f;
    f78 = d;
    if (state - 1 <= 2)
        FUN_141c16330(a + f6c, true);
}
}   // namespace f4m_141c16e80

// @f4 0x141c16f50
namespace f4m_141c16f50 {
struct Object;

struct Object
{
    void* m0;
    uint8_t pad8[0x8];
    unsigned char m10;
    uint8_t pad11[0x7];
    void* m18;
    void* m20;
    void* m28;
    int m30;
    uint8_t pad34[0x4];
    void* m38;
    int m40;
    int m44;
    int m48;
    unsigned int m4c;
    unsigned int m50;
    unsigned int m54;
    unsigned int m58;
    uint8_t pad5c[0x4];
    void* m60;
    int m68;
    unsigned int m6c;
    unsigned int m70;
    unsigned int m74;
    unsigned int m78;
    uint8_t pad7c[0x4];
    void* m80;
    unsigned char m88;
    uint8_t pad89[0x7];
    void* m90;
    void* m98;
    short ma0;
    uint8_t pada2[0x6];
    void* ma8;
    unsigned short mb0;
    unsigned char mb2;
};

extern "C" unsigned char DAT_142e1c5e8[];
extern "C" void FUN_141b41ca0(void*);
extern "C" void FUN_141b94ee0(void*);

void* FUN_141c16f50(Object* apArg1)
{
    uintptr_t zero = 0;

    FUN_141b94ee0(apArg1);
    apArg1->m0 = &DAT_142e1c5e8;
    FUN_141b41ca0(&apArg1->m10);
    apArg1->m30 = 0x3f800000;
    apArg1->m18 = (void*)zero;
    apArg1->m20 = (void*)zero;
    apArg1->m28 = (void*)zero;
    (&apArg1->m38)[0] = (void*)zero;
    apArg1->m40 = 0;
    apArg1->m44 = 0x3f800000;
    apArg1->m48 = 0x7f7fffff;
    apArg1->m4c = 0xff7fffff;
    apArg1->m50 = 0xff7fffff;
    apArg1->m54 = 0xff7fffff;
    apArg1->m58 = 0xff7fffff;
    apArg1->m60 = (void*)zero;
    apArg1->m68 = 0;
    apArg1->m6c = 0xff7fffff;
    apArg1->m70 = 0xff7fffff;
    apArg1->m74 = 0xff7fffff;
    apArg1->m78 = 0xff7fffff;
    apArg1->m80 = (void*)zero;
    FUN_141b41ca0(&apArg1->m88);
    apArg1->m90 = (void*)zero;
    (&apArg1->m98)[0] = (void*)zero;
    apArg1->ma0 = -1;
    apArg1->ma8 = (void*)zero;
    apArg1->mb0 = (unsigned short)zero;
    apArg1->mb2 = (unsigned char)zero;
    return apArg1;
}
}   // namespace f4m_141c16f50
