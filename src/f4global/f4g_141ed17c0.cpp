#include "hkPlanarPrelude.h"
#include "havok_base.h"
extern hkContainerTempAllocator::Allocator DAT_14382a4c8;
template <>
inline void hkArray<char, hkContainerTempAllocator>::clearAndDeallocate() {
  _clearAndDeallocate(DAT_14382a4c8);
}
class hkbBehaviorGraph;
class hkbContext {
public:
  void *m_character;
  hkbBehaviorGraph *m_rootBehavior;
  hkbBehaviorGraph *m_behavior;
};
template <class T, class A> class hkStringMap {
public:
  hkResult FUN_1417c8ca0(hkUlong key, hkUlong *out) const;
};
class hkbEvaluateExpressionModifier {
  static int getEventId(hkbBehaviorGraph *, const char *);
  static void removeWhiteSpacesFromBeginAndEnd(hkStringBuf &);
  static bool parseLHS(hkStringBuf &, hkStringBuf &, int &, int &,
                       const hkbContext *,
                       const hkStringMap<int, hkContainerHeapAllocator> *);
};
extern const char DAT_142c55330[], DAT_142e9e728[];
// src: PC_PDB_2019 0x141ed17c0
bool hkbEvaluateExpressionModifier::parseLHS(
    hkStringBuf &expression, hkStringBuf &errorStr, int &assignmentEventIndex,
    int &assignmentVariableIndex, const hkbContext *context,
    const hkStringMap<int, hkContainerHeapAllocator> *varNameToIdMap) {
  bool ok = true;
  expression.replace('\t', ' ');
  expression.replace('\n', ' ');
  int pos = expression.indexOf(" if ");
  if (pos == -1)
    pos = expression.indexOf(" if(");
  if (pos != -1) {
    hkStringBuf assignmentStr(expression.cString(), pos);
    removeWhiteSpacesFromBeginAndEnd(assignmentStr);
    expression.chompStart(pos + 3);
    if (context) {
      assignmentEventIndex =
          getEventId(context->m_behavior, assignmentStr.cString());
      if (assignmentEventIndex == -1) {
        errorStr += "Invalid event name: ";
        errorStr += assignmentStr.cString();
        errorStr += DAT_142c55330;
        ok = false;
      }
    }
  } else if ((pos = expression.indexOf('=')) != -1) {
    hkStringBuf assignmentStr(expression.cString(), pos);
    removeWhiteSpacesFromBeginAndEnd(assignmentStr);
    expression.chompStart(pos + 1);
    if (varNameToIdMap) {
      hkUlong index;
      if (varNameToIdMap->FUN_1417c8ca0(
              reinterpret_cast<hkUlong>(assignmentStr.cString()), &index) ==
          HK_SUCCESS)
        assignmentVariableIndex = (int)index;
      else {
        errorStr += "Invalid variable name: ";
        errorStr += assignmentStr.cString();
        errorStr += DAT_142c55330;
        ok = false;
      }
    }
  } else if (!context && !varNameToIdMap) {
    errorStr += DAT_142e9e728;
    ok = false;
  }
  return ok;
}
