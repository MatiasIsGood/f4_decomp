// src/f4staging/f4blk_142960000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14296fbd0
namespace f4m_14296fbd0 {
// BGSJSONUtil::AddSliderData
// src: PDB 1.10.155 0x14296fbd0

namespace Json {
enum ValueType {
    nullValue = 0,
    intValue,
    uintValue,
    realValue,
    stringValue,
    booleanValue,
    arrayValue,
    objectValue
};

class Value {
public:
    Value(ValueType type = nullValue);
    Value(double value);
    Value(unsigned int value);
    Value(const Value& other);
    ~Value();
    Value& operator=(Value other);
    Value& operator[](const char* key);

private:
    uint64_t m_storage[5];   // 0x28 bytes: the engine's Json::Value
};
}  // namespace Json

extern const char* DAT_1438cc6b8;
extern const char* DAT_1438cc6c0;
extern const char* DAT_1438cc758;
extern const char* DAT_1438cc760;

Json::Value& FUN_14296fbd0(Json::Value& parent, float value, float min, unsigned int id) {
    Json::Value slider;
    slider[DAT_1438cc6b8] = (double)value;
    slider[DAT_1438cc6c0] = (double)min;
    slider[DAT_1438cc760] = id;
    parent[DAT_1438cc758] = slider;
    return parent;
}
}   // namespace f4m_14296fbd0
