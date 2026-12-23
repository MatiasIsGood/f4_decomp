// src/f4staging/f4blk_140070000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x14007ea90
namespace f4m_14007ea90 {
struct SEA90 { void* a; void* b; float c; };

bool FUN_14007ea90(SEA90* x, SEA90* y)
{
    if (!y) return true;
    if (x->a != y->a) return true;
    if (x->b != y->b) return true;
    if (x->c != y->c) return true;
    return false;
}
}   // namespace f4m_14007ea90

// @f4 0x14007eaf0
namespace f4m_14007eaf0 {
extern "C" float DAT_142c48d60;
struct SEAF0 { void* p; char pad[8]; float f; };

bool FUN_14007eaf0(SEAF0* s)
{
    return s->p == 0 && s->f == DAT_142c48d60;
}
}   // namespace f4m_14007eaf0

// @f4 0x14007eb10
namespace f4m_14007eb10 {
struct Entry14007eb10 {
    void* owner;
    uint8_t unk08[8];
    float value;
};

extern const float DAT_142c48d60;

// True when the entry has no owner and its value equals the default.
bool FUN_14007eb10(const Entry14007eb10* entry)
{
    return !entry->owner && entry->value == DAT_142c48d60;
}
}   // namespace f4m_14007eb10

// @f4 0x14007ec90
namespace f4m_14007ec90 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext_14007ec90
{
    explicit ScopedMemoryContext_14007ec90(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_14007ec90() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

extern MemoryManager DAT_1438cc980;     // cbuffer
extern unsigned int DAT_1438cce00;      // uiinitFence
void FUN_141b0f450(MemoryManager* manager, unsigned int* state) throw();   // MemoryManager::UpdateInitState

class TESForm
{
public:
    char pad00[0x1a];
    uint8_t formType;       // 0x1a
};

class TESGlobal;
class TESBoundObject;
class TBO_InstanceData;

class TESHealthForm
{
public:
    static unsigned int GetFormHealth(const TESForm* apForm, const TBO_InstanceData* apInstanceData) throw();
};

class ExtraDataList
{
public:
    ~ExtraDataList() throw();

    void SetOwnership(TESForm* apOwner, bool abNoSet) throw();
    void SetGlobal(TESGlobal* apGlobal) throw();
    void SetRank(int aiRank) throw();
    void SetHealthPerc(float afHealth) throw();

    static void operator delete(void* p) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(p, false);
    }

    volatile long uiRefCount;   // 0x00 (BSIntrusiveRefCounted)
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& other) throw();
    ~BSTSmartPointer() throw()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }

    T* operator->() const { return pPtr; }

    T* pPtr;
};

class ContainerItemExtra
{
public:
    void AddToExtraDataList(BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, TESBoundObject* apBaseObject) const;

    TESForm* pOwnerForm;            // 0x00
    union
    {
        TESGlobal* pOwnerGlobal;    // 0x08
        int iOwnerRank;
        void* pUnion;
    };
    float fHealthMult;              // 0x10
};

// src: PC_PDB_2019 0x14007ec90
void ContainerItemExtra::AddToExtraDataList(BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, TESBoundObject* apBaseObject) const
{
    ScopedMemoryContext_14007ec90 memoryContext(0x5e);
    if (aspExtra.pPtr)
    {
        if (pOwnerForm)
        {
            aspExtra->SetOwnership(pOwnerForm, false);
            unsigned int uiOwnerType = pOwnerForm->formType;
            switch (uiOwnerType)
            {
            case 0x0e:
                if (iOwnerRank != -1)
                    aspExtra->SetRank(iOwnerRank);
                break;
            case 0x2d:
                if (pOwnerGlobal)
                    aspExtra->SetGlobal(pOwnerGlobal);
                break;
            }
        }
        if (apBaseObject && TESHealthForm::GetFormHealth((const TESForm*)apBaseObject, 0))
        {
            float fHealth = fHealthMult;
            bool bFull = fHealth > 1.0f ? fHealth - 1.0f < 0.0001f : 1.0f - fHealth < 0.0001f;
            if (!bFull)
                aspExtra->SetHealthPerc(fHealth);
        }
    }
}
}   // namespace f4m_14007ec90

// @f4 0x14007ede0
namespace f4m_14007ede0 {
class TESForm;
class TESGlobal;

class ContainerItemExtra
{
public:
    TESForm* pOwnerForm;
    union
    {
        TESGlobal* pOwnerGlobal;
        int iOwnerRank;
    };
    float fHealthMult;
    void AdjustHealthPercent(float afHealthPerc);
};

template<class T> inline T Smaller(const T& a, const T& b) { return b < a ? b : a; }
template<class T> inline T Larger(const T& a, const T& b) { return b > a ? b : a; }

// src: PC_PDB_2019 0x14007ede0
void ContainerItemExtra::AdjustHealthPercent(float afHealthPerc)
{
    fHealthMult = Larger(Smaller(afHealthPerc, 2.0f), 0.0f);
}
}   // namespace f4m_14007ede0
