// src/f4staging/f4blk_140420000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140425690
namespace f4m_140425690 {
extern void FUN_141b41ca0(void *string);
class BSFixedString {
public:
  BSFixedString() { FUN_141b41ca0(this); }
  BSFixedString(const BSFixedString &source);
  ~BSFixedString();
  const char *data;
};
// src: reasoned — constructs a named context with an empty auxiliary string.
struct NamedContextRecord {
  void *context;
  BSFixedString name;
  BSFixedString auxiliary;
  NamedContextRecord(const BSFixedString &source, void *initialContext);
};
NamedContextRecord::NamedContextRecord(const BSFixedString &source,
                                       void *initialContext)
    : context(initialContext), name(source), auxiliary() {}
}   // namespace f4m_140425690
