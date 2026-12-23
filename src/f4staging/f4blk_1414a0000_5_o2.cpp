// src/f4staging/f4blk_1414a0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string>
#include <vector>
#include <ostream>

// @f4 0x1414a58e0
namespace f4m_1414a58e0 {
// src: PC_PDB_2019 0x1414a58e0
// src: jsoncpp 1.6.2 src/lib_json/json_writer.cpp (BuiltStyledStreamWriter::writeWithIndent)

namespace Json {
class StreamWriter {
public:
  virtual ~StreamWriter();
protected:
  std::ostream* sout_;
};
class BuiltStyledStreamWriter : public StreamWriter {
public:
  void writeWithIndent(std::string const& value);
private:
  void writeIndent() {
    if (!indentation_.empty()) {
      *sout_ << '\n' << indentString_;
    }
  }
  std::vector<std::string> childValues_;
  std::string indentString_;
  int rightMargin_;
  std::string indentation_;
  int cs_;
  std::string colonSymbol_;
  std::string nullSymbol_;
  std::string endingLineFeedSymbol_;
  bool addChildValues_ : 1;
  bool indented_ : 1;
};

void BuiltStyledStreamWriter::writeWithIndent(std::string const& value) {
  if (!indented_) writeIndent();
  *sout_ << value;
  indented_ = false;
}
}
}   // namespace f4m_1414a58e0

// @f4 0x1414a5940
namespace f4m_1414a5940 {
// jsoncpp's styled stream writer.  src: PC_PDB_2019 0x1414a5940
class StyledStreamWriter {
public:
    void writeWithIndent(const std::string& value);

    std::vector<std::string> childValues_;   // +0x00
    std::ostream* document_;                 // +0x18
    std::string indentString_;               // +0x20
    unsigned int rightMargin_;               // +0x40
    std::string indentation_;                // +0x48
    bool addChildValues_ : 1;                // +0x68 bit 0
    bool indented_ : 1;                      // +0x68 bit 1
};

// Writes one value, indenting it first when a new line is needed.
void StyledStreamWriter::writeWithIndent(const std::string& value)
{
    if (!indented_)
        *document_ << '\n' << indentString_;

    *document_ << value;
    indented_ = false;
}
}   // namespace f4m_1414a5940

// @f4 0x1414a59a0
namespace f4m_1414a59a0 {
struct Owner_1414a59a0
{
    char pad00[0x20];
    char text[0x20];    // 0x20
};

void FUN_1414a3cd0(Owner_1414a59a0* owner, const char* value);
void FUN_14148fe70(void* text, const char* value, size_t pos, size_t count);

void FUN_1414a59a0(Owner_1414a59a0* owner, const char* value)
{
    FUN_1414a3cd0(owner, value);
    FUN_14148fe70(owner->text, value, 0, (size_t)-1);
}
}   // namespace f4m_1414a59a0

// @f4 0x1414a5ba0
namespace f4m_1414a5ba0 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_1414a5ba0(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_1414a5ba0

// @f4 0x1414a5bc0
namespace f4m_1414a5bc0 {
void* FUN_1414a5bc0(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1414a5bc0

// @f4 0x1414a5bd0
namespace f4m_1414a5bd0 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_1414a5bd0(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_1414a5bd0

// @f4 0x1414a5bf0
namespace f4m_1414a5bf0 {
unsigned __int64* FUN_1414a5bf0(unsigned __int64* destination, unsigned __int64 value)
{
    *destination = value;
    return destination;
}
}   // namespace f4m_1414a5bf0

// @f4 0x1414a5c00
namespace f4m_1414a5c00 {
struct Obj {
    void* m_value;
};

extern "C" char DAT_142db9790;
extern "C" void FUN_14173bce0(Obj*);
void FUN_1414a5c00(Obj* self) { self->m_value = &DAT_142db9790; FUN_14173bce0(self); }
}   // namespace f4m_1414a5c00

// @f4 0x1414a5c20
namespace f4m_1414a5c20 {
// The destructor of BSAnimationDBData: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class BSAnimationDBData {
public:
    virtual ~BSAnimationDBData();
};

BSAnimationDBData::~BSAnimationDBData()
{
}
}   // namespace f4m_1414a5c20

// @f4 0x1414a5c40
namespace f4m_1414a5c40 {
extern char DAT_145adfac0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1414a5c40() const;
};

const void* BGSProcedureRangeExecState::FUN_1414a5c40() const
{
    return &DAT_145adfac0;
}
}   // namespace f4m_1414a5c40

// @f4 0x1414a5c50
namespace f4m_1414a5c50 {
extern char DAT_145adfac8;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1414a5c50() const;
};

const void* BGSProcedureRangeExecState::FUN_1414a5c50() const
{
    return &DAT_145adfac8;
}
}   // namespace f4m_1414a5c50

// @f4 0x1414a5c60
namespace f4m_1414a5c60 {
extern char DAT_145adfad0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1414a5c60() const;
};

const void* BGSProcedureRangeExecState::FUN_1414a5c60() const
{
    return &DAT_145adfad0;
}
}   // namespace f4m_1414a5c60

// @f4 0x1414a5c70
namespace f4m_1414a5c70 {
extern char DAT_145adfad8;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1414a5c70() const;
};

const void* BGSProcedureRangeExecState::FUN_1414a5c70() const
{
    return &DAT_145adfad8;
}
}   // namespace f4m_1414a5c70

// @f4 0x1414a5c80
namespace f4m_1414a5c80 {
extern char DAT_145adfae0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1414a5c80() const;
};

const void* BGSProcedureRangeExecState::FUN_1414a5c80() const
{
    return &DAT_145adfae0;
}
}   // namespace f4m_1414a5c80

// @f4 0x1414a5c90
namespace f4m_1414a5c90 {
// The table's second slot resolves the stored value.  src: reasoned name
struct ResolverVTable {
    void* unknown00;
    void* (*Resolve)(void* self);  // 0x08
};

// The object that resolves a value.  src: reasoned name
struct Resolver {
    ResolverVTable* vtable;  // 0x00
};

// The first accepted value.  src: reasoned name
extern "C" void* DAT_145adfad8;

// The second accepted value.  src: reasoned name
extern "C" void* DAT_145adfae0;

// Tells whether the resolved value is one of the two accepted ones.
// src: reasoned name
bool Resolver_IsAccepted(Resolver* self)
{
    void* value = self->vtable->Resolve(self);
    return *(void**)value == DAT_145adfad8
        || *(void**)value == DAT_145adfae0;
}
}   // namespace f4m_1414a5c90

// @f4 0x1414a5d60
namespace f4m_1414a5d60 {
namespace BShkbHkxDB {

// src: PC_PDB_2019 (BShkbHkxDB::ProjectDBData), 408 bytes
class ProjectDBData {
public:
    uint8_t m_data[408];
};

// src: PC_PDB_2019 (BShkbHkxDB::hkxDBData), 48 bytes
class hkxDBData {
public:
    virtual ProjectDBData* QProjectData();
};

// No project data is loaded at this point.
// src: PC_PDB_2019 0x1414a5d60
ProjectDBData* hkxDBData::QProjectData()
{
    return NULL;
}

}
}   // namespace f4m_1414a5d60

// @f4 0x1414a5d70
namespace f4m_1414a5d70 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void* vf10();
    uint8_t pad8[0x20];
    void* m28; // +0x28
};


void FUN_1414a5d70(Object* apArg1)
{
    apArg1->m28 = apArg1->vf10();
}
}   // namespace f4m_1414a5d70

// @f4 0x1414a5e70
namespace f4m_1414a5e70 {
extern unsigned char DAT_145adfad8[];

void* FUN_1414a5e70()
{
    return DAT_145adfad8;
}
}   // namespace f4m_1414a5e70
