// src/f4staging/f4blk_1414a0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string>
#include <vector>

// @f4 0x1414a2410
namespace f4m_1414a2410 {
void FUN_1414a2560(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 FUN_1414a2410(unsigned __int64 auiArg0, unsigned int auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	FUN_1414a2560(auiArg0, (int)((unsigned int)auiArg1), auiArg2, auiArg3, 0);
	return auiArg0;
}
}   // namespace f4m_1414a2410

// @f4 0x1414a2440
namespace f4m_1414a2440 {
struct Object1414a2440 {
    Object1414a2440* FUN_1414a2440(uint32_t value, void* c, void* d);
};
void FUN_1414a2660(Object1414a2440* object, uint64_t value, void* c, void* d, uint32_t e);

Object1414a2440* Object1414a2440::FUN_1414a2440(uint32_t value, void* c, void* d)
{
    FUN_1414a2660(this, value, c, d, 0);
    return this;
}
}   // namespace f4m_1414a2440

// @f4 0x1414a2740
namespace f4m_1414a2740 {
// src: PC_PDB_2019 0x1414a2740
// src: jsoncpp 1.6.2 src/lib_json/json_writer.cpp (valueToString(bool))

namespace Json {
std::string valueToString(bool value) { return value ? "true" : "false"; }
}
}   // namespace f4m_1414a2740

// @f4 0x1414a27a0
namespace f4m_1414a27a0 {
struct StandInStruct {
    uint8_t pad0[0x18];
    void* field18;
    uint8_t pad20[0x10];
    uint64_t field30;
};

void* FUN_1414a27a0(StandInStruct* obj)
{
    void* result = reinterpret_cast<void*>(&obj->field18);
    if (obj->field30 >= 0x10) {
        result = *reinterpret_cast<void**>(result);
    }
    return result;
}
}   // namespace f4m_1414a27a0

// @f4 0x1414a27b0
namespace f4m_1414a27b0 {
struct Object;

struct Member28_Object
{
	char data[0x38];
};

struct Memberb8_Object
{
	char data[0x20];
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	char pad10[0x18];
	Member28_Object k28;
	unsigned __int64 u60;
	char pad68[0x50];
	Memberb8_Object kb8;
	unsigned char ud8;
};

extern char DAT_142c4bb83[];
void FUN_1402627d0(void*, void*, unsigned int);
void FUN_1414a3840(Object*, unsigned __int64);
unsigned __int64 FUN_141482630(unsigned __int64, unsigned char);
void FUN_141482430(unsigned __int64, void*);
void FUN_1414a3f40(Object*, unsigned __int64);
void FUN_1414a34b0(Object*, unsigned __int64);

unsigned int FUN_1414a27b0(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	apThis->ud8 = apThis->ud8 & 0xfe;
	apThis->ud8 = apThis->ud8 | 2;
	apThis->u8 = auiArg2;
	FUN_1402627d0(&apThis->k28, DAT_142c4bb83, 0);
	FUN_1414a3840(apThis, auiArg1);
	if (!(apThis->ud8 & 2))
	{
	if (apThis->u60)
	{
	unsigned __int64 r2 = FUN_141482630(apThis->u8, 0xa);
	FUN_141482430(r2, &apThis->k28);
	}
	}
	apThis->ud8 = apThis->ud8 | 2;
	FUN_1414a3f40(apThis, auiArg1);
	FUN_1414a34b0(apThis, auiArg1);
	FUN_141482430(apThis->u8, &apThis->kb8);
	apThis->u8 = 0;
	return 0;
}
}   // namespace f4m_1414a27b0

// @f4 0x1414a2870
namespace f4m_1414a2870 {
struct String_1414a2870
{
    union { char buf[16]; char* ptr; };
    uint64_t size;
    uint64_t cap;
};

void FUN_1402627d0(String_1414a2870* self, const char* s, uint64_t n, uint64_t extra, int zero);
void FUN_140262680(String_1414a2870* self, const String_1414a2870* src, uint64_t pos, uint64_t n);
void FUN_14148ffb0(String_1414a2870* self, const char* s, int flag);

class FastWriter_1414a2870
{
public:
    virtual void v00();
    virtual String_1414a2870* FUN_1414a2870(String_1414a2870* result, void* root, uint64_t extra);   // slot 1

    void FUN_1414a4520(void* root);

    String_1414a2870 document;      // 0x08
    char pad28[2];
    bool omitEndingLineFeed;        // 0x2a
};

extern const char DAT_142c4bb83[];
extern const char DAT_142c55330[];

String_1414a2870* FastWriter_1414a2870::FUN_1414a2870(String_1414a2870* result, void* root, uint64_t extra)
{
    FUN_1402627d0(&document, DAT_142c4bb83, 0, extra, 0);
    FUN_1414a4520(root);
    if (!omitEndingLineFeed)
        FUN_14148ffb0(&document, DAT_142c55330, 1);
    result->cap = 15;
    result->size = 0;
    result->buf[0] = 0;
    FUN_140262680(result, &document, 0, (uint64_t)-1);
    return result;
}
}   // namespace f4m_1414a2870

// @f4 0x1414a2910
namespace f4m_1414a2910 {
struct Object;

struct Member20_Object
{
	char data[0x48];
};

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
	Member20_Object k20;
	unsigned char u68;
};

extern char DAT_142c4bb83[];
extern char DAT_142c55330[];
void FUN_1402627d0(void*, void*, unsigned int);
void FUN_1414a3960(Object*, unsigned __int64);
unsigned __int64 FUN_141482630(unsigned __int64, unsigned char);
void FUN_141482430(unsigned __int64, void*);
void FUN_1414a4ca0(Object*, unsigned __int64);
void FUN_1414a35f0(Object*, unsigned __int64);
unsigned __int64 FUN_140260200(unsigned __int64, void*);

void FUN_1414a2910(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	apThis->u68 = apThis->u68 & 0xfe;
	apThis->u18 = auiArg1;
	FUN_1402627d0(&apThis->k20, DAT_142c4bb83, 0);
	apThis->u68 = apThis->u68 | 2;
	FUN_1414a3960(apThis, auiArg2);
	if (!(apThis->u68 & 2))
	{
	unsigned __int64 r2 = FUN_141482630(apThis->u18, 0xa);
	FUN_141482430(r2, &apThis->k20);
	}
	apThis->u68 = apThis->u68 | 2;
	FUN_1414a4ca0(apThis, auiArg2);
	FUN_1414a35f0(apThis, auiArg2);
	unsigned __int64 r6 = FUN_140260200(apThis->u18, DAT_142c55330);
	unsigned __int64 v0 = r6;
	apThis->u18 = 0;
}
}   // namespace f4m_1414a2910

// @f4 0x1414a29b0
namespace f4m_1414a29b0 {
// src: PC_PDB_2019 0x1414a29b0
// src: jsoncpp 1.6.2 src/lib_json/json_writer.cpp (StyledWriter::write)

namespace Json {
class Value {
private:
  char opaque_[0x28];
};
class Writer {
public:
  virtual ~Writer();
};
class StyledWriter : public Writer {
public:
  std::string write(const Value& root);
private:
  void writeValue(const Value& value);
  void writeCommentBeforeValue(const Value& root);
  void writeCommentAfterValueOnSameLine(const Value& root);
  std::vector<std::string> childValues_;
  std::string document_;
  std::string indentString_;
  int rightMargin_;
  int indentSize_;
  bool addChildValues_;
};

std::string StyledWriter::write(const Value& root) {
  document_ = "";
  addChildValues_ = false;
  indentString_ = "";
  writeCommentBeforeValue(root);
  writeValue(root);
  writeCommentAfterValueOnSameLine(root);
  document_ += "\n";
  return document_;
}
}
}   // namespace f4m_1414a29b0
