// src/f4staging/f4blk_141c50000_e_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <math.h>

// @f4 0x141c5e4c0
namespace f4m_141c5e4c0 {
class BSScrapArrayAllocator {
public:
  void *heap, *data;
  unsigned capacity;
  BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
  void Deallocate();
};
extern void FUN_141b10d00(BSTArrayBase *);
extern void FUN_141b10fc0(BSTArrayBase *);
extern bool FUN_141b10d50(BSTArrayBase *, void *, unsigned, unsigned);
extern const void *DAT_142c49db8[], *DAT_142c496c8[];
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
  struct Functor {
    const void **table;
    BSScrapArrayAllocator *allocator;
  };

public:
  BSScrapArray(unsigned count) {
    FUN_141b10d00(this);
    Functor f = {DAT_142c49db8, this};
    FUN_141b10d50(this, &f, count, sizeof(T));
  }
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
    FUN_141b10fc0(this);
  }
  void append(const T &value) {
    Functor f = {DAT_142c49db8, this};
    unsigned index = AddUninitialized(reinterpret_cast<IAllocatorFunctor &>(f),
                                      capacity, sizeof(T));
    f.table = DAT_142c496c8;
    new (static_cast<T *>(data) + index) T(value);
  }
};
struct NiParticleSystem {
  char systemState[0x188];
  float fLODEmitScale, fLODLastEmitScale, fLODSizeScale, fEmitScale;
};
struct NiPSysEmitter {
  struct Operations {
    void *base[45];
    void (*emit)(NiPSysEmitter *, float, unsigned, const float *);
  } *ops;
};
class NiPSysEmitterCtlr {
  char controllerState[0x38];
  NiParticleSystem *m_pkTarget;
  char modifierState[0x18];
  NiPSysEmitter *m_pkModifier;
  void *m_spEmitterActiveInterpolator, *m_pkLastBirthRateInterpolator;
  float m_fLastScaledTime, fFracParticle;
  bool m_bLastActive;

protected:
  void EmitParticles(float, float, float, float, float, float);
};
extern unsigned short DAT_14384bbb0;

// src: PC_PDB_2019 0x141c5e4c0
void NiPSysEmitterCtlr::EmitParticles(float fTime, float fCurTime,
                                      float fLastTime, float fEmitStart,
                                      float fEmitStop, float fBirthRate) {
  if (fBirthRate <= 0.0f || fEmitStart >= fEmitStop || fCurTime <= fEmitStart ||
      fLastTime >= fEmitStop)
    return;
  if (fCurTime > fEmitStop)
    fCurTime = fEmitStop;
  float current = fCurTime - fEmitStart;
  float previous = 0.0f;
  if (fLastTime >= fEmitStart)
    previous = fLastTime - fEmitStart;
  float scale = m_pkTarget->fLODEmitScale,
        lastScale = m_pkTarget->fLODLastEmitScale,
        emitScale = m_pkTarget->fEmitScale;
  float rate = scale * fBirthRate;
  float births = rate * emitScale * current - lastScale * fBirthRate * previous;
  if (!(births > 0.0f))
    births = 0.0f;
  float whole = floorf(births);
  fFracParticle += births - whole;
  if (fFracParticle >= 1.0f) {
    if (lastScale > 0.0f && scale > 0.0f && emitScale > 0.0f)
      whole += 1.0f;
    fFracParticle -= 1.0f;
  }
  unsigned short count = static_cast<unsigned short>(whole);
  if (count) {
    if (count > DAT_14384bbb0)
      count = DAT_14384bbb0;
    float interval = 1.0f / rate;
    BSScrapArray<float> ageA(count);
    for (unsigned short i = 0; i < count; ++i)
      ageA.append(i * interval);
    m_pkModifier->ops->emit(m_pkModifier, fTime, count,
                            static_cast<float *>(ageA.data));
  }
}
}   // namespace f4m_141c5e4c0
