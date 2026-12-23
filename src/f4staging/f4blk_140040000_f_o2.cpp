// src/f4staging/f4blk_140040000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>
#include <stdio.h>

// @f4 0x14004f010
namespace f4m_14004f010 {
extern uint8_t DAT_1438cc980[]; // memory manager
extern int DAT_1438cce00;       // its initialization state
void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

// A byte buffer prefixed with its length.
struct SizedBuffer14004f010 {
    SizedBuffer14004f010(uint32_t size) : size(size) {}

    uint32_t size;
    uint8_t data[1];
};

// src: reasoned name (allocates a length-prefixed buffer and copies the source bytes into it)
SizedBuffer14004f010* CreateSizedBuffer(uint32_t size, const void* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(DAT_1438cc980, size + sizeof(uint32_t), 0, false);
    SizedBuffer14004f010* buffer = new (memory) SizedBuffer14004f010(size);
    if (source)
        memcpy_s(buffer->data, buffer->size, source, buffer->size);
    return buffer;
}
}   // namespace f4m_14004f010

// @f4 0x14004f1e0
namespace f4m_14004f1e0 {
// An optional count together with the bound it is measured against. The count is held by
// reference and may be absent, in which case there is nothing to measure.
struct BoundedCount {
    uint32_t* count;   // +0x00  the counted value, or nothing
    uint32_t bound;    // +0x08  what the value is measured against
};

// Whether the held count exceeds the bound. Counts are unsigned, so a count above the bound is
// "over" and one at or below it is not. Without a count there is nothing to exceed the bound,
// so the answer is no rather than a read of a value that is not there.
bool FUN_14004f1e0(BoundedCount* self)
{
    return self->count != 0 ? self->bound < *self->count : false;
}
}   // namespace f4m_14004f1e0

// @f4 0x14004f200
namespace f4m_14004f200 {
struct Object
{
	void* pValue;
	unsigned int uiValue;
};

void FUN_14004f200(Object* apThis, void* apValue)
{
	apThis->pValue = apValue;
	apThis->uiValue = 0;
}
}   // namespace f4m_14004f200

// @f4 0x14004f210
namespace f4m_14004f210 {
struct StackItem {
    __forceinline StackItem() : id(0xff), value(0) {}

    uint32_t id;
    uint32_t pad04;
    uint64_t value;
};

struct ItemStack {
    StackItem FUN_14004f210();

    uint32_t count;
    uint32_t pad04;
    StackItem items[1];
};

// Pops the top item (or an empty one).
StackItem ItemStack::FUN_14004f210() {
    return count ? items[--count] : StackItem();
}
}   // namespace f4m_14004f210

// @f4 0x14004f340
namespace f4m_14004f340 {
// addr: 0x14004f340
// src: reasoned

struct Handler_14004f340 {
    virtual void Slot0() = 0;
    virtual uint32_t GetPropertyIndex(const char* pName) = 0;
};

struct Context_14004f340 {
    uint8_t m_pad000[8];
    Handler_14004f340* m_pBridge;
};

struct SizedBuffer_14004f340 {
    uint32_t m_uSize;
    char m_data[1];
};

struct Reader_14004f340 {
    SizedBuffer_14004f340* m_pBuffer;
    uint32_t m_uPos;
    uint8_t m_pad00c[4];
    Context_14004f340* m_pContext;
};

uint32_t FUN_14004f340(Reader_14004f340* self)
{
    int16_t len = 0;
    if (self->m_uPos < self->m_pBuffer->m_uSize) {
        const char* pLen = self->m_pBuffer->m_data + self->m_uPos;
        self->m_uPos += 2;
        len = *(const int16_t*)pLen;
    }
    const char* pName = self->m_pBuffer->m_data + self->m_uPos;
    self->m_uPos += len;
    return self->m_pContext->m_pBridge->GetPropertyIndex(pName);
}
}   // namespace f4m_14004f340

// @f4 0x14004f380
namespace f4m_14004f380 {
namespace BGSMod { namespace Filter {
class Data {
public:
    uint32_t size;

    const char* Bytes() const { return reinterpret_cast<const char*>(this + 1); }
};

class Reader {
protected:
    template <class T>
    T Pop()
    {
        const Data* source = data;
        T value = T();
        if (position < source->size) {
            const char* bytes = source->Bytes() + position;
            position += sizeof(T);
            memcpy(&value, bytes, sizeof(T));
        }
        return value;
    }

    const char* PopBytes(int16_t length)
    {
        const char* bytes = data->Bytes() + position;
        position += length;
        return bytes;
    }

    unsigned int PopPropertyI();

    const Data* data;
    uint32_t position;
};

// src: PC_PDB_2019 0x14004f380
unsigned int Reader::PopPropertyI()
{
    const char* bytes = PopBytes(static_cast<int16_t>(Pop<uint16_t>()));
    return bytes ? *reinterpret_cast<const uint16_t*>(bytes) : static_cast<unsigned int>(-1);
}
} }
}   // namespace f4m_14004f380

// @f4 0x14004f3c0
namespace f4m_14004f3c0 {
namespace BGSMod { namespace Filter {
class Data {
public:
    uint32_t size;

    const char* Bytes() const { return reinterpret_cast<const char*>(this + 1); }
};

class Reader {
protected:
    template <class T>
    T Pop()
    {
        const Data* source = data;
        T value = T();
        if (position < source->size) {
            const char* bytes = source->Bytes() + position;
            position += sizeof(T);
            memcpy(&value, bytes, sizeof(T));
        }
        return value;
    }

    const char* PopBytes(int16_t length)
    {
        const char* bytes = data->Bytes() + position;
        position += length;
        return bytes;
    }

    const char* PopString();

    const Data* data;
    uint32_t position;
};

// src: PC_PDB_2019 0x14004f3c0
const char* Reader::PopString()
{
    return PopBytes(static_cast<int16_t>(Pop<uint16_t>()));
}
} }
}   // namespace f4m_14004f3c0

// @f4 0x14004f400
namespace f4m_14004f400 {
struct F4Buffer400 {
    char data[0x800];
    uint32_t pos;
};

void FUN_14004f400(F4Buffer400* self, uint16_t value) {
    if (self->pos < 0x800) {
        *(uint16_t*)(self->data + self->pos) = value;
        self->pos += 2;
    }
}
}   // namespace f4m_14004f400

// @f4 0x14004f420
namespace f4m_14004f420 {
struct F4Buffer420 {
    char data[0x800];
    uint32_t pos;
};

bool FUN_14004f420(F4Buffer420* self, uint32_t value) {
    bool ok = true;
    if ((uint32_t)(value + 0xffff) > 0x1fffe)
        ok = false;
    if (self->pos < 0x800) {
        *(uint16_t*)(self->data + self->pos) = 1;
        self->pos += 2;
    }
    if (self->pos < 0x800) {
        *(uint16_t*)(self->data + self->pos) = (uint16_t)value;
        self->pos += 2;
    }
    return ok;
}
}   // namespace f4m_14004f420

// @f4 0x14004f480
namespace f4m_14004f480 {
// addr: 0x14004f480
// src: reasoned from disassembly
extern float DAT_142c4b7a8;
extern float DAT_142c4c1a0;
extern float DAT_142c4c1a4;
struct Compiler_14004f480 { char buffer[2048]; uint32_t uiLength; };
bool FUN_14004f480(Compiler_14004f480* self, float value) {
    value *= DAT_142c4b7a8;
    bool ok = true;
    if (value > DAT_142c4c1a0 || !(value >= DAT_142c4c1a4)) ok = false;
    if (self->uiLength < 0x800) {
        *(int16_t*)(self->buffer + self->uiLength) = 0;
        self->uiLength += 2;
    }
    if (self->uiLength < 0x800) {
        *(int16_t*)(self->buffer + self->uiLength) = (int16_t)value;
        self->uiLength += 2;
    }
    return ok;
}
}   // namespace f4m_14004f480

// @f4 0x14004f4e0
namespace f4m_14004f4e0 {
struct MessageBuffer
{
    char bytes[2048];
    uint32_t used;

    void WriteWord(uint16_t value)
    {
        if (used < sizeof(bytes))
        {
            *reinterpret_cast<uint16_t*>(bytes + used) = value;
            used += sizeof(value);
        }
    }

    char* Reserve(uint32_t count)
    {
        char* destination = bytes + used;
        if (used >= sizeof(bytes) || used + count > sizeof(bytes))
            return 0;

        used += count;
        return destination;
    }
};

bool FUN_14004f4e0(MessageBuffer* buffer, const char* text)
{
    bool fitsLength = true;
    buffer->WriteWord(2);
    const uint32_t length = (static_cast<uint32_t>(strlen(text)) + 2) & ~1u;
    if (length > UINT16_MAX)
        fitsLength = false;

    buffer->WriteWord(static_cast<uint16_t>(length));
    char* destination = buffer->Reserve(length);
    if (!destination)
        return false;

    strcpy_s(destination, length, text);
    return fitsLength;
}
}   // namespace f4m_14004f4e0

// @f4 0x14004f590
namespace f4m_14004f590 {
extern char DAT_142c4c18c;
extern char DAT_142c4c190;

void FUN_14004f4e0(void* target, const char* str);
void FUN_14004f420(void* target, int value);
void FUN_14004f480(void* target, float value);

bool FUN_14004f590(void* target, int type, const char* str)
{
    bool ok = false;
    switch (type)
    {
    case 2:
        FUN_14004f4e0(target, str);
        ok = true;
        break;
    case 1:
    {
        int value;
        if (sscanf_s(str, &DAT_142c4c18c, &value) == 1)
        {
            FUN_14004f420(target, value);
            ok = true;
        }
        break;
    }
    case 0:
    {
        float value;
        if (sscanf_s(str, &DAT_142c4c190, &value) == 1)
        {
            FUN_14004f480(target, value);
            ok = true;
        }
        break;
    }
    }
    return ok;
}
}   // namespace f4m_14004f590

// @f4 0x14004fc60
namespace f4m_14004fc60 {
class TBO_InstanceData;
template <class T> class BSTStaticPrimitiveArray {
public:
  unsigned uiLen;
  T BufferA[1];
};
namespace BGSMod {
namespace Filter {
enum OP {
  FloatLiteral = 0,
  IntLiteral,
  StringLiteral,
  PropertyName = 4,
  PropertyIndex,
  And = 64,
  Or,
  Not,
  Equal = 128,
  NotEqual,
  Less,
  LessEqual,
  Greater,
  GreaterEqual,
  Range,
  End = 255
};
union TypeUnion {
  const char *c;
  float f;
  int i;
};
class Value {
public:
  OP eOP;
  TypeUnion uValue;
  Value() : eOP(End) { uValue.c = 0; }
};
} // namespace Filter
namespace Property {
class BridgeI {
public:
  virtual ~BridgeI();
  virtual unsigned FindProperty(const char *) const;
  bool Compare(unsigned, const TBO_InstanceData *, const Filter::Value *) const;
};
} // namespace Property
namespace Filter {
class Data : public BSTStaticPrimitiveArray<char> {};
struct TestInput {
  const Data *pFilter;
  const Property::BridgeI *pBridge;
  const TBO_InstanceData *pInstanceMin;
  void *pItem;
};
class Reader {
public:
  const Data *pData;
  unsigned uiDataPos;
  bool HasData() const;

protected:
  short PopShort() {
    short result = 0;
    if (uiDataPos < pData->uiLen) {
      const char *p = &pData->BufferA[uiDataPos];
      uiDataPos += 2;
      memcpy(&result, p, sizeof(result));
    }
    return result;
  }
  const char *PopString();
  unsigned PopPropertyI();
};
template <class T, unsigned N> class Stack {
public:
  unsigned uiCount;
  T StackA[N];
  Stack() : uiCount(0) {}
  void Push(const T &v) {
    StackA[uiCount] = v;
    ++uiCount;
  }
  T Pop() { return uiCount ? StackA[--uiCount] : T(); }
};
class Tester : public Reader {
public:
  const TestInput &rInput;
  bool Run();

private:
  unsigned PopProperty();
};
// src: PC_PDB_2019 0x14004fc60
bool Tester::Run() {
  if (!rInput.pFilter || !rInput.pBridge || !rInput.pInstanceMin ||
      !rInput.pItem)
    return false;
  Value items[3];
  Stack<Value, 4> valueStack;
  Stack<bool, 64> resultStack;
  pData = rInput.pFilter;
  uiDataPos = 0;
  bool done = false;
  while (!done && HasData()) {
    Value v;
    v.eOP = static_cast<OP>(PopShort());
    switch (v.eOP) {
    case FloatLiteral:
      v.uValue.f = PopShort() * 0.01f;
      valueStack.Push(v);
      break;
    case IntLiteral:
      v.uValue.i = PopShort();
      valueStack.Push(v);
      break;
    case StringLiteral:
      v.uValue.c = PopString();
      valueStack.Push(v);
      break;
    case PropertyName:
      v.uValue.i = PopProperty();
      v.eOP = PropertyIndex;
      valueStack.Push(v);
    case PropertyIndex:
      v.uValue.i = PopPropertyI();
      valueStack.Push(v);
      break;
    case And: {
      bool rhs = resultStack.Pop();
      resultStack.Push(resultStack.Pop() & rhs);
      break;
    }
    case Or: {
      bool rhs = resultStack.Pop();
      resultStack.Push(resultStack.Pop() | rhs);
      break;
    }
    case Not: {
      bool popped = resultStack.Pop();
      resultStack.StackA[resultStack.uiCount] = !popped;
    }
    advance:
      ++resultStack.uiCount;
      break;
    case Range:
      items[2] = valueStack.Pop();
    case Equal:
    case NotEqual:
    case Less:
    case LessEqual:
    case Greater:
    case GreaterEqual: {
      items[1] = v;
      items[0] = valueStack.Pop();
      Value property = valueStack.Pop();
      unsigned index;
      if (property.eOP == PropertyIndex)
        index = property.uValue.i;
      else {
        const unsigned found = rInput.pBridge->FindProperty(property.uValue.c);
        if (!(found < ~0u))
          // A failed property lookup joins the invalid-opcode exit.
          goto invalid;
        index = found;
      }
      resultStack.StackA[resultStack.uiCount] =
          rInput.pBridge->Compare(index, rInput.pInstanceMin, items);
      // The comparison rejoins the loop after the same count update as NOT.
      goto advance;
    }
    default:
    invalid:
      resultStack.Push(false);
    case End:
      done = true;
      break;
    }
  }
  bool result = resultStack.Pop();
  return result;
}
} // namespace Filter
} // namespace BGSMod
}   // namespace f4m_14004fc60
