// src/f4staging/f4blk_141c20000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"

// @f4 0x141c2a4c0
namespace f4m_141c2a4c0 {
extern const float DAT_142c4b1f4;
extern const float DAT_142c4b1f0;

struct BlendItem {
  void *interpolator;
  float weight, normalizedWeight;
  signed char priority;
  float easeSpinner, updateTime;
};

struct BlendInterpolator {
  void *vtable;
  unsigned referenceCount;
  void *interpolationState;
  unsigned char flags, capacity, count, singleIndex;
  signed char highPriority, nextPriority;
  BlendItem *items;
  void *singleInterpolator;
  float threshold, singleTime;
  float highSum, nextSum, highEase;
};

extern void FUN_141c2ad10(BlendInterpolator *blend);

void FUN_141c2a4c0(BlendInterpolator *blend) {
  if (!(blend->flags & 4))
    return;
  blend->flags &= ~4;
  if (blend->count == 1) {
    blend->items[blend->singleIndex].normalizedWeight = 1.0f;
    return;
  }
  if (blend->count == 2) {
    FUN_141c2ad10(blend);
    return;
  }
  if (blend->highSum == DAT_142c4b1f4) {
    blend->highSum = 0.0f;
    blend->nextSum = 0.0f;
    blend->highEase = 0.0f;
    for (unsigned char i = 0; i < blend->capacity; ++i) {
      BlendItem &item = blend->items[i];
      if (!item.interpolator)
        continue;
      float weighted = item.weight * item.easeSpinner;
      if (item.priority == blend->highPriority) {
        blend->highSum += weighted;
        if (item.easeSpinner > blend->highEase)
          blend->highEase = item.easeSpinner;
      } else if (item.priority == blend->nextPriority) {
        blend->nextSum += weighted;
      }
    }
  }
  float remaining = 1.0f - blend->highEase;
  float sum = blend->highEase * blend->highSum + remaining * blend->nextSum;
  float inverse = sum > 0.0f ? 1.0f / sum : 0.0f;
  for (unsigned char i = 0; i < blend->capacity; ++i) {
    BlendItem &item = blend->items[i];
    if (!item.interpolator)
      continue;
    if (item.priority == blend->highPriority)
      item.normalizedWeight = item.weight * blend->highEase * item.easeSpinner * inverse;
    else if (item.priority == blend->nextPriority)
      item.normalizedWeight = remaining * item.weight * item.easeSpinner * inverse;
    else
      item.normalizedWeight = 0.0f;
  }
  if (blend->threshold > 0.0f) {
    float total = 0.0f;
    for (unsigned char i = 0; i < blend->capacity; ++i) {
      BlendItem &item = blend->items[i];
      if (item.interpolator && item.normalizedWeight != 0.0f) {
        if (item.normalizedWeight < blend->threshold)
          item.normalizedWeight = 0.0f;
        total += item.normalizedWeight;
      }
    }
    if (total != 1.0f) {
      float scale = total > 0.0f ? 1.0f / total : 0.0f;
      for (unsigned char i = 0; i < blend->capacity; ++i) {
        BlendItem &item = blend->items[i];
        if (item.normalizedWeight != 0.0f)
          item.normalizedWeight *= scale;
      }
    }
  }
  if (blend->flags & 2) {
    unsigned char largest = 0xff;
    float maximum = DAT_142c4b1f0;
    for (unsigned char i = 0; i < blend->capacity; ++i) {
      if (blend->items[i].normalizedWeight > maximum) {
        largest = i;
        maximum = blend->items[i].normalizedWeight;
      }
      blend->items[i].normalizedWeight = 0.0f;
    }
    blend->items[largest].normalizedWeight = 1.0f;
  }
}
}   // namespace f4m_141c2a4c0

// @f4 0x141c2ad10
namespace f4m_141c2ad10 {
class NiObject : public NiRefObject {
};

class NiInterpolator : public NiObject {
public:
	float m_fLastTime;
};

class NiBlendInterpolator : public NiInterpolator {
public:
	struct InterpArrayItem {
		NiInterpolator* m_spInterpolator;
		float m_fWeight;
		float m_fNormalizedWeight;
		char m_cPriority;
		float m_fEaseSpinner;
		float m_fUpdateTime;
	};

	unsigned char m_uFlags;
	unsigned char m_ucArraySize;
	unsigned char m_ucInterpCount;
	unsigned char m_ucSingleIdx;
	char m_cHighPriority;
	char m_cNextHighPriority;
	InterpArrayItem* m_pkInterpArray;
	NiInterpolator* m_pkSingleInterpolator;
	float m_fWeightThreshold;
	float m_fSingleTime;
	float m_fHighSumOfWeights;
	float m_fNextHighSumOfWeights;
	float m_fHighEaseSpinner;

	void ComputeNormalizedWeightsFor2();
};

// src: PC_PDB_2019 0x141c2ad10
void NiBlendInterpolator::ComputeNormalizedWeightsFor2()
{
	InterpArrayItem* pkItem1 = 0;
	InterpArrayItem* pkItem2 = 0;
	for (unsigned char uc = 0; uc < m_ucArraySize; uc++) {
		if (m_pkInterpArray[uc].m_spInterpolator != 0) {
			if (pkItem1 == 0) {
				pkItem1 = &m_pkInterpArray[uc];
			} else {
				pkItem2 = &m_pkInterpArray[uc];
				break;
			}
		}
	}

	float fInv;
	float fReal1 = pkItem1->m_fEaseSpinner * pkItem1->m_fWeight;
	float fReal2 = pkItem2->m_fEaseSpinner * pkItem2->m_fWeight;
	if (fReal1 == 0.0f && fReal2 == 0.0f) {
		pkItem1->m_fNormalizedWeight = 0.0f;
		pkItem2->m_fNormalizedWeight = 0.0f;
		return;
	}

	if (pkItem1->m_cPriority > pkItem2->m_cPriority) {
		if (pkItem1->m_fEaseSpinner == 1.0f) {
			pkItem1->m_fNormalizedWeight = 1.0f;
			pkItem2->m_fNormalizedWeight = 0.0f;
			return;
		}
		float fOneMinus = 1.0f - pkItem1->m_fEaseSpinner;
		fInv = 1.0f / (fOneMinus * fReal2 + pkItem1->m_fEaseSpinner * fReal1);
		pkItem1->m_fNormalizedWeight = fReal1 * pkItem1->m_fEaseSpinner * fInv;
		pkItem2->m_fNormalizedWeight = fOneMinus * fReal2 * fInv;
	} else if (pkItem1->m_cPriority < pkItem2->m_cPriority) {
		if (pkItem2->m_fEaseSpinner == 1.0f) {
			pkItem1->m_fNormalizedWeight = 0.0f;
			pkItem2->m_fNormalizedWeight = 1.0f;
			return;
		}
		float fTerm1 = (1.0f - pkItem2->m_fEaseSpinner) * fReal1;
		float fSum = pkItem2->m_fEaseSpinner * fReal2 + fTerm1;
		fInv = 1.0f / fSum;
		pkItem1->m_fNormalizedWeight = fTerm1 * fInv;
		pkItem2->m_fNormalizedWeight = fReal2 * pkItem2->m_fEaseSpinner * fInv;
	} else {
		fInv = 1.0f / (fReal1 + fReal2);
		pkItem1->m_fNormalizedWeight = fReal1 * fInv;
		pkItem2->m_fNormalizedWeight = fReal2 * fInv;
	}

	if (m_uFlags & 2) {
		if (pkItem1->m_fNormalizedWeight < pkItem2->m_fNormalizedWeight) {
			pkItem1->m_fNormalizedWeight = 0.0f;
			pkItem2->m_fNormalizedWeight = 1.0f;
		} else {
			pkItem1->m_fNormalizedWeight = 1.0f;
			pkItem2->m_fNormalizedWeight = 0.0f;
		}
	} else if (m_fWeightThreshold > 0.0f) {
		bool bReset = false;
		if (pkItem1->m_fNormalizedWeight < m_fWeightThreshold) {
			pkItem1->m_fNormalizedWeight = 0.0f;
			bReset = true;
		}
		if (pkItem2->m_fNormalizedWeight < m_fWeightThreshold) {
			pkItem2->m_fNormalizedWeight = 0.0f;
			bReset = true;
		}
		if (bReset) {
			pkItem2->m_fNormalizedWeight = 1.0f;
		}
	}
}
}   // namespace f4m_141c2ad10
