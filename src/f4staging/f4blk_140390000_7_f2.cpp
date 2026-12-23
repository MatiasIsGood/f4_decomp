// src/f4staging/f4blk_140390000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"

// @f4 0x140397090
namespace f4m_140397090 {
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        // The holder at the use site releases the reference itself.
    }

    T* m_pObject;
};

class ImageSpaceModifierInstance : public NiRefObject
{
public:
    enum FLAGS
    {
        MENU_IMOD = 8
    };

    bool QFlagSet(FLAGS aeFlag) const { return (uiFlags & aeFlag) != 0; }
    virtual void DeleteThis();

    float fStrength;
    char acUnknown14[0x24 - 0x14];
    unsigned int uiFlags;
};

// src: PC_PDB_2019 0x1403986c0 (out of line; declared nothrow because the game's caller has no unwind frame)
template <>
class BSSimpleList<NiPointer<ImageSpaceModifierInstance> >
{
public:
    void Remove(const NiPointer<ImageSpaceModifierInstance>& arItem,
        void (*apDeleteFunc)(BSSimpleList<NiPointer<ImageSpaceModifierInstance> >*, void*) = 0, void* apData = 0) throw(); // Q14: nothrow out-of-line callee

    NiPointer<ImageSpaceModifierInstance> m_item;
    BSSimpleList* m_pkNext;
};

class TES
{
public:
    char unknown000[0xA0];
    BSSimpleList<NiPointer<ImageSpaceModifierInstance> > activeImageSpaceModifiers;
};

class ImageSpaceModifierInstanceForm : public ImageSpaceModifierInstance
{
public:
    static void UpdateCrossFade();
};

extern BSSpinLock DAT_1459d66d8;
extern ImageSpaceModifierInstanceForm* DAT_1459d66c0;
extern ImageSpaceModifierInstanceForm* DAT_1459d66c8;
extern float DAT_1459d66d0;
extern float DAT_1459d66d4;
extern float DAT_146721b9c;
extern float DAT_145b5b6d4;
extern TES* DAT_145aa4288;
extern const float DAT_142c48d60;

// src: PC_PDB_2019 0x140397090
void ImageSpaceModifierInstanceForm::UpdateCrossFade()
{
    DAT_1459d66d8.Lock();
    ImageSpaceModifierInstanceForm* pPrev = DAT_1459d66c8;
    if (DAT_1459d66c0 || pPrev) {
        if ((DAT_1459d66c0 && DAT_1459d66c0->QFlagSet(ImageSpaceModifierInstance::MENU_IMOD)) || (pPrev && pPrev->QFlagSet(ImageSpaceModifierInstance::MENU_IMOD)))
            DAT_1459d66d4 += DAT_145b5b6d4;
        else
            DAT_1459d66d4 += DAT_146721b9c;
        if (DAT_1459d66d4 > DAT_1459d66d0)
            DAT_1459d66d4 = DAT_1459d66d0;

        float fFadeIn = DAT_1459d66d0 > 0.0f ? DAT_1459d66d4 / DAT_1459d66d0 : DAT_142c48d60;
        float fFadeOut = DAT_142c48d60 - fFadeIn;
        if (pPrev) {
            if (fFadeOut == 0.0f) {
                NiPointer<ImageSpaceModifierInstance> spPrev(pPrev);
                DAT_145aa4288->activeImageSpaceModifiers.Remove(spPrev);
                if (spPrev.m_pObject) {
                    unsigned int uiRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&pPrev->m_uiRefCount));
                    if (uiRefCount == 0)
                        spPrev.m_pObject->DeleteThis();
                }
                DAT_1459d66c8 = 0;
            } else {
                pPrev->fStrength = fFadeOut;
            }
        }
        if (DAT_1459d66c0)
            DAT_1459d66c0->fStrength = fFadeIn;
    }
    DAT_1459d66d8.Unlock();
}
}   // namespace f4m_140397090

// @f4 0x140397360
namespace f4m_140397360 {
// src: RTTI for ImageSpaceModifierInstanceTemp, reasoned duration threshold
// query.
uint32_t HasImageSpaceDurationElapsed(const void *instance) {
  const uint8_t *data = static_cast<const uint8_t *>(instance);
  float duration = *reinterpret_cast<const float *>(data + 0x28);
  uint32_t elapsed = 0;
  if (duration != 0.0f) {
    elapsed = duration < *reinterpret_cast<const float *>(data + 0x20);
  }
  return elapsed;
}
}   // namespace f4m_140397360

// @f4 0x1403974c0
namespace f4m_1403974c0 {
// A two-float point.  src: reasoned name
struct Vector2
{
    float m_fX;
    float m_fY;
};

// The updated object.  src: reasoned name
struct UpdateTarget
{
    uint8_t m_auUnk000[0x10];
    float m_fLimit;          // 0x10
    uint32_t m_uiPad14;      // 0x14
    void* m_pAt18;           // 0x18
    uint8_t m_auUnk020[0x10];// 0x20
    uint8_t m_kAt30[0x34];   // 0x30
    uint32_t m_ui64;         // 0x64
    float m_f68;             // 0x68
    float m_f6c;             // 0x6c
};

// Computes the distance to the point, writing the first float.  src: reasoned name
extern "C" void FUN_1427dafc0(void* pPoint, Vector2* pOut);

// The two update paths.  src: reasoned name
extern "C" void FUN_1427dad40(void* pWorld, void* pData);
extern "C" void FUN_1427dad50(void* pWorld, void* pData);

// The global world pointer.  src: reasoned name
extern "C" void* DAT_1467220e8;

// Updates the target when active, else runs the idle path.  src: reasoned name
void FUN_1403974c0(UpdateTarget* pThis)
{
    if (0.0f < pThis->m_fLimit)
    {
        if (pThis->m_pAt18 != NULL)
        {
            Vector2 kPoint;
            FUN_1427dafc0((char*)pThis->m_pAt18 + 0xb0, &kPoint);
            pThis->m_f68 = kPoint.m_fX;
            pThis->m_f6c = kPoint.m_fY;
        }

        pThis->m_ui64 = *(uint32_t*)&pThis->m_fLimit;
        FUN_1427dad40(DAT_1467220e8, pThis->m_kAt30);
    }
    else
    {
        FUN_1427dad50(DAT_1467220e8, pThis->m_kAt30);
    }
}
}   // namespace f4m_1403974c0

// @f4 0x140397a90
namespace f4m_140397a90 {
struct PositionSource;
struct UpdateManager;
struct UpdateState;

struct Position2 {
    float x;
    float y;
};

struct TrackedObject {
    uint8_t objectState[0xb0];
    PositionSource* PositionData() {
        return reinterpret_cast<PositionSource*>(this + 1);
    }
};

extern UpdateManager* DAT_1467220e8;
extern void FUN_1427daf50(PositionSource* source, Position2* position);
extern void FUN_1427dad40(UpdateManager* manager, UpdateState* state);

struct PositionTracker {
    uint8_t trackerState[0x10];
    float timeRemaining;
    TrackedObject* object;
    uint8_t updateContext[0x10];
    uint8_t updateState[0x2c];
    Position2 position;

    void FUN_140397a90();
};

void PositionTracker::FUN_140397a90() {
    if (0.0f < timeRemaining) {
        if (object) {
            Position2 current;
            FUN_1427daf50(object->PositionData(), &current);
            position.x = current.x;
            position.y = current.y;
        }
        return FUN_1427dad40(DAT_1467220e8, reinterpret_cast<UpdateState*>(updateState));
    }
}
}   // namespace f4m_140397a90
