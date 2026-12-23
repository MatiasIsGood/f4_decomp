// src/f4staging/f4blk_141ed0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141ed15b0
namespace f4m_141ed15b0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_141ed0a90(uint64_t, uint64_t);

void FUN_141ed15b0(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x78));
  if (value1 == 0) {
    return;
  }
  FUN_141ed0a90((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141ed15b0

// @f4 0x141ed1600
namespace f4m_141ed1600 {
extern "C" unsigned char DAT_14382a4d0[];
unsigned FUN_1416dca50(void* map, void* allocator, unsigned __int64 key, unsigned __int64 value);   // hkMapBase<uint64,uint64>::insert

struct hkContainerHeapAllocator;
template <typename K, typename V, typename A>
class hkPointerMap
{
public:
    void* m_elem;
    unsigned m_numElems;
    unsigned m_hashMod;
};

class hkbCompiledExpressionSet { public: void getVariables(hkPointerMap<int, bool, hkContainerHeapAllocator>& vars) const; };

struct hkbExpressionData { char pad[8]; int m_assignmentVariableIndex; char pad2[12]; };
struct hkbExpressionDataArray { char pad[0x10]; hkbExpressionData* m_data; int m_size; };

class hkbEvaluateExpressionModifier
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    char pad[0x50];
    hkbExpressionDataArray* m_expressions;
    hkbCompiledExpressionSet* m_compiledExpressionSet;
    virtual void getActiveVariablesSpecial(hkPointerMap<int, bool, hkContainerHeapAllocator>& activeVariables) const;
};

// src: PC_PDB_2019 0x141ed1600
void hkbEvaluateExpressionModifier::getActiveVariablesSpecial(hkPointerMap<int, bool, hkContainerHeapAllocator>& activeVariables) const
{
    if (m_compiledExpressionSet)
        m_compiledExpressionSet->getVariables(activeVariables);
    if (m_expressions)
    {
        int n = m_expressions->m_size;
        for (int i = 0; i < n; ++i)
        {
            int v = m_expressions->m_data[i].m_assignmentVariableIndex;
            if (v >= 0)
                FUN_1416dca50(&activeVariables, DAT_14382a4d0, v, 1);
        }
    }
}
}   // namespace f4m_141ed1600

// @f4 0x141ed1690
namespace f4m_141ed1690 {
class hkbBehaviorGraph;
struct hkbExpressionData {
    char pad[0x11];
    hkBool m_raisedEvent;
    hkBool m_wasTrueInPreviousFrame;
    char pad2[5];
};
class hkbExpressionDataArray : public hkReferencedObject {
public:
    hkArray<hkbExpressionData, hkContainerHeapAllocator> m_expressionsData;
};
struct InternalExpressionData {
    hkBool m_raisedEvent;
    hkBool m_wasTrueInPreviousFrame;
};
class hkbEvaluateExpressionModifierInternalState : public hkReferencedObject {
public:
    hkArray<InternalExpressionData, hkContainerHeapAllocator> m_internalExpressionsData;
};
class hkbEvaluateExpressionModifier {
public:
    virtual void v0();
    virtual void getInternalStateUser(const hkbBehaviorGraph& rootBehavior, hkReferencedObject& internalState) const;
    char pad[0x50];
    hkbExpressionDataArray* m_expressions;
};

// src: PC_PDB_2019 0x141ed1690
void hkbEvaluateExpressionModifier::getInternalStateUser(const hkbBehaviorGraph& rootBehavior, hkReferencedObject& internalState) const
{
    if (m_expressions) {
        int n = m_expressions->m_expressionsData.getSize();
        hkArray<InternalExpressionData, hkContainerHeapAllocator>& dst = static_cast<hkbEvaluateExpressionModifierInternalState&>(internalState).m_internalExpressionsData;
        dst.setSize(n);
        for (int i = 0; i < n; ++i) {
            const hkbExpressionData& e = m_expressions->m_expressionsData[i];
            InternalExpressionData& d = dst[i];
            d.m_raisedEvent = e.m_raisedEvent;
            d.m_wasTrueInPreviousFrame = e.m_wasTrueInPreviousFrame;
        }
    }
}
}   // namespace f4m_141ed1690

// @f4 0x141ed1750
namespace f4m_141ed1750 {
// src: PC_PDB_2019 (class name)
struct hkbExpressionData {
    uint8_t unk00[0x11];
    hkBool m_raisedEvent;
    hkBool m_wasTrueInPreviousFrame;
    uint8_t unk13[0x18 - 0x13];
};

// src: PC_PDB_2019 (class name)
class hkbExpressionDataArray : public hkReferencedObject {
public:
    hkArray<hkbExpressionData> m_expressionsData;
};

// src: PC_PDB_2019 (class name)
struct hkbEvaluateExpressionModifierInternalExpressionData {
    hkBool m_raisedEvent;
    hkBool m_wasTrueInPreviousFrame;
};

// src: PC_PDB_2019 (class name)
class hkbEvaluateExpressionModifierInternalState : public hkReferencedObject {
public:
    hkArray<hkbEvaluateExpressionModifierInternalExpressionData> m_internalExpressionsData;
};

class hkbContext;
struct hkbNodeInternalStateInfo;

// src: PC_PDB_2019 (class name)
class hkbEvaluateExpressionModifier {
public:
    struct InternalExpressionData {
        hkBool m_raisedEvent;
        hkBool m_wasTrueInPreviousFrame;
    };

    virtual void setInternalStateUser(const hkbContext& context, const hkReferencedObject& _internalState,
                                      hkPointerMap<short, const hkbNodeInternalStateInfo*, hkContainerHeapAllocator>& nodeIdToInternalStateMap);

    uint8_t unk08[0x58 - 0x08];
    hkRefPtr<hkbExpressionDataArray> m_expressions;
    void* m_compiledExpressionSet;
    hkArray<InternalExpressionData> m_internalExpressionsData;
};

// src: PC_PDB_2019 0x141ed1750
void hkbEvaluateExpressionModifier::setInternalStateUser(const hkbContext& context, const hkReferencedObject& _internalState,
                                                         hkPointerMap<short, const hkbNodeInternalStateInfo*, hkContainerHeapAllocator>& nodeIdToInternalStateMap)
{
    const hkbEvaluateExpressionModifierInternalState* internalState =
        static_cast<const hkbEvaluateExpressionModifierInternalState*>(&_internalState);
    const int numExpressions = m_expressions->m_expressionsData.getSize();
    for (int i = 0; i < numExpressions; i++) {
        hkbExpressionData& expression = m_expressions->m_expressionsData[i];
        const hkbEvaluateExpressionModifierInternalExpressionData& internalData = internalState->m_internalExpressionsData[i];
        expression.m_raisedEvent = internalData.m_raisedEvent;
        expression.m_wasTrueInPreviousFrame = internalData.m_wasTrueInPreviousFrame;
    }
    m_internalExpressionsData.clear();
}
}   // namespace f4m_141ed1750

// @f4 0x141ed1a30
namespace f4m_141ed1a30 {
extern uint64_t FUN_141654840(uint64_t, uint64_t);

int FUN_141ed1a30(int64_t argument1,uint64_t argument2)
{
  int64_t value1;
  int value2;
  int64_t value3;
  int64_t value4;
  int value5;

  value5 = 0;
  value1 = *(int64_t *)(*(int64_t *)(argument1 + 200) + 0x68);
  value3 = 0;
  value4 = (int64_t)*(int *)(value1 + 0x18);
  if (0 < value4) {
    do {
      value2 = (int)FUN_141654840((uint64_t)(argument2), (uint64_t)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + value3 * 8) &
                                    0xfffffffffffffffe));
      if (value2 == 0) {
        return value5;
      }
      value3 = value3 + 1;
      value5 = value5 + 1;
    } while (value3 < value4);
  }
  return -1;
}
}   // namespace f4m_141ed1a30

// @f4 0x141ed1cd0
namespace f4m_141ed1cd0 {
// src: PC_PDB_2019 0x141ed1cd0

struct hkInplaceArrayChar128
{
    char* m_data;
    int m_size;
    int m_capacityAndFlags;
    char m_storage[128];
};

class hkStringBuf
{
public:
    void slice(int startIndex, int numCharacters);

    hkInplaceArrayChar128 m_string;
};

class hkbEvaluateExpressionModifier
{
public:
    static void removeWhiteSpacesFromBeginAndEnd(hkStringBuf& str);
};

void hkbEvaluateExpressionModifier::removeWhiteSpacesFromBeginAndEnd(hkStringBuf& str)
{
    const char* text = str.m_string.m_data;
    int start = 0;
    while (text[start] == ' ')
    {
        ++start;
    }
    if (start > 0)
    {
        str.slice(start, str.m_string.m_size - start - 1);
    }

    int last = str.m_string.m_size - 2;
    while (str.m_string.m_data[last] == ' ')
    {
        --last;
    }
    if (last < str.m_string.m_size - 2)
    {
        str.slice(0, last + 1);
    }
}
}   // namespace f4m_141ed1cd0

// @f4 0x141ed1d50
namespace f4m_141ed1d50 {
// src: PC_PDB_2019 0x141ed1d50 hkbEvaluateExpressionModifier::hkbEvaluateExpressionModifier
class hkFinishLoadedObjectFlag { public: int m_finishing; };
class hkbNode {
public:
  virtual ~hkbNode();
  char pad[0x28];
  uint64_t m_flags; // 0x30
  char pad1[0xb];
  char m_flagByte; // 0x43
  char pad2[0xc];
  hkbNode(hkFinishLoadedObjectFlag f);
};
class hkbModifier : public hkbNode {
public:
  virtual ~hkbModifier();
  char m_enable; // 0x50
  hkbModifier(hkFinishLoadedObjectFlag f) : hkbNode(f) { }
};
class hkbEvaluateExpressionModifier : public hkbModifier {
public:
  virtual ~hkbEvaluateExpressionModifier();
  char pad3[0x10];
  void* m_wasActiveData; // 0x68
  int m_wasActiveSize;   // 0x70
  uint32_t m_wasActiveCap; // 0x74
  hkbEvaluateExpressionModifier(hkFinishLoadedObjectFlag f);
};
hkbEvaluateExpressionModifier::hkbEvaluateExpressionModifier(hkFinishLoadedObjectFlag f)
  : hkbModifier(f)
{
  m_wasActiveData = 0;
  m_wasActiveSize = 0;
  m_wasActiveCap = 0x80000000;
  if (f.m_finishing) m_flagByte = 0x49;
  m_flags |= 2;
}
}   // namespace f4m_141ed1d50

// @f4 0x141ed1ea0
namespace f4m_141ed1ea0 {
// src: reasoned hkbEvaluateExpressionModifier::copyResultToVariable<signed char>
struct Range { signed char min; char pad[3]; signed char max; char pad2[3]; };
struct VarInfos { char pad[0x50]; Range* data; int size; };
struct VarValues { char pad[0x10]; int* words; };
struct hkbBehaviorGraph {
  char pad0[0xc8]; VarInfos* infos;
  char pad1[0x110 - 0xd0]; VarValues* values;
};
void FUN_141ed1ea0(float variableValue, int rootVariableIndex, hkbBehaviorGraph& rootBehavior)
{
  signed char v = (signed char)(int)variableValue;
  VarInfos* infos = rootBehavior.infos;
  if (infos->size) {
    signed char lo = infos->data[rootVariableIndex].min;
    signed char hi = infos->data[rootVariableIndex].max;
    if (v < lo) v = lo;
    else if (v > hi) v = hi;
  }
  rootBehavior.values->words[rootVariableIndex] = v;
}
}   // namespace f4m_141ed1ea0

// @f4 0x141ed1f00
namespace f4m_141ed1f00 {
// src: reasoned hkbEvaluateExpressionModifier::copyResultToVariable<short>
struct Range { short min; short pad; short max; short pad2; };
struct VarInfos { char pad[0x50]; Range* data; int size; };
struct VarValues { char pad[0x10]; int* words; };
struct hkbBehaviorGraph {
  char pad0[0xc8]; VarInfos* infos;
  char pad1[0x110 - 0xd0]; VarValues* values;
};
void FUN_141ed1f00(float variableValue, int rootVariableIndex, hkbBehaviorGraph& rootBehavior)
{
  short v = (short)(int)variableValue;
  VarInfos* infos = rootBehavior.infos;
  if (infos->size) {
    short lo = infos->data[rootVariableIndex].min;
    short hi = infos->data[rootVariableIndex].max;
    if (v < lo) v = lo;
    else if (v > hi) v = hi;
  }
  rootBehavior.values->words[rootVariableIndex] = v;
}
}   // namespace f4m_141ed1f00
