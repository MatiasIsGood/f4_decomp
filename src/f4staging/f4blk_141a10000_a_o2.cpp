// src/f4staging/f4blk_141a10000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stddef.h>

// @f4 0x141a1a320
namespace f4m_141a1a320 {
// Stand-in for the class that owns FUN_141a1a320; its layout is not yet in the
// shared headers. Only the slot this getter reads is meaningful here.
class Unk142325120 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;

    void* FUN_141a1a320();
};

// Returns the pointer stored at offset 0x78.
void* Unk142325120::FUN_141a1a320()
{
    return unk78;
}
}   // namespace f4m_141a1a320

// @f4 0x141a1a330
namespace f4m_141a1a330 {
extern int FUN_141a1afc0(void *, int &);
namespace hkbInternal {
struct lua_State;
struct HksCompilerSettings {
  char config[24];
  int sharing;
};
namespace hks {
class InternString;
enum AllocTypes {
  MethodAllocation = 5,
  InstructionAllocation = 10,
  ChildAllocation = 11
};
void *getMemoryNoHeader(lua_State *, size_t, AllocTypes);
void *getMemoryNoSweep(lua_State *, size_t, AllocTypes);
struct Method {
  struct DebugInfo {
    char lineData[40];
    InternString *source;
  };
  template <class T> struct Array {
    unsigned size;
    T *data;
  };
  char gcHeader[16];
  unsigned short num_upvals, m_numRegisters;
  unsigned char num_params, m_flags;
  Array<const unsigned> instructions;
  Array<void *> constants;
  Array<Method *> children;
  DebugInfo *m_debug;
  static void *operator new(size_t n, lua_State *state) {
    Method *fun =
        static_cast<Method *>(getMemoryNoSweep(state, n, MethodAllocation));
    memset(&fun->num_upvals, 0, sizeof(Method) - sizeof(fun->gcHeader));
    return fun;
  }
};
class BytecodeReader {
  class Reader {
    char streamState[88];
    friend class BytecodeReader;

  protected:
    int readByte(unsigned char &);
    int readSize(size_t &);
    int readVars(char *, size_t, size_t);
    void readAlignmentBytes();
    void *getNextReadPos();
    template <int Mode> int readBytes(char *, size_t);
  };
  lua_State *m_state;
  BytecodeReader *m_next;
  Reader m_reader;
  unsigned m_ccallDepth;
  const char *m_chunkName;
  Method *m_method;
  const HksCompilerSettings *m_compilerSettings;

protected:
  void signalError(const char *);
  int readConstants(Method *);
  int readDebug(Method::DebugInfo **, InternString *);
  int readFunction(Method *, InternString *);
};
// src: PC_PDB_2019 0x141a1a330
int BytecodeReader::readFunction(Method *fun, InternString *parent_name) {
  if (++m_ccallDepth > 128) {
    signalError("code too deep");
    return 0;
  }
  int success;
  {
    int tempVal = 0;
    success = FUN_141a1afc0(&m_reader, tempVal) != 0;
    fun->num_upvals = static_cast<unsigned short>(tempVal);
    success = success && FUN_141a1afc0(&m_reader, tempVal);
    fun->num_params = static_cast<unsigned char>(tempVal);
    success = success && m_reader.readByte(fun->m_flags);
    if (m_compilerSettings->sharing == 1)
      fun->m_flags |= 8;
    else if (m_compilerSettings->sharing == 2)
      fun->m_flags |= 24;
    success = success && FUN_141a1afc0(&m_reader, tempVal);
    fun->m_numRegisters = static_cast<unsigned short>(tempVal);
  }
  {
    size_t sz = 0;
    success = success && m_reader.readSize(sz);
    fun->instructions.size = static_cast<unsigned>(sz);
  }
  fun->instructions.data = 0;
  if (success && fun->instructions.size) {
    if (m_compilerSettings->sharing == 0) {
      fun->instructions.data = static_cast<unsigned *>(getMemoryNoHeader(
          m_state, size_t(fun->instructions.size) * sizeof(unsigned),
          InstructionAllocation));
      m_reader.readAlignmentBytes();
      success =
          success &&
          m_reader.readVars(reinterpret_cast<char *>(
                                const_cast<unsigned *>(fun->instructions.data)),
                            size_t(fun->instructions.size) * sizeof(unsigned),
                            sizeof(unsigned)) != 0;
    } else if (m_compilerSettings->sharing == 1) {
      m_reader.readAlignmentBytes();
      const unsigned *inBytecode =
          static_cast<unsigned *>(m_reader.getNextReadPos());
      success =
          success && m_reader.readBytes<0>(0, size_t(fun->instructions.size) *
                                                  sizeof(unsigned)) != 0;
      if (success)
        fun->instructions.data = inBytecode;
      success = success && fun->instructions.data;
    } else if (m_compilerSettings->sharing == 2) {
      size_t lsz = 0;
      success = success && m_reader.readSize(lsz) != 0;
      if (success)
        fun->instructions.data = reinterpret_cast<const unsigned *>(lsz);
      success = success && fun->instructions.data;
    }
  }
  success = success && readConstants(fun);
  {
    int hasDebug;
    FUN_141a1afc0(&m_reader, hasDebug);
    if (hasDebug)
      success = success && readDebug(&fun->m_debug, parent_name);
  }
  {
    int numChildren = 0;
    success = success && FUN_141a1afc0(&m_reader, numChildren);
    if (success && numChildren > 0) {
      size_t bytes = sizeof(Method *) * numChildren;
      fun->children.data = static_cast<Method **>(
          getMemoryNoHeader(m_state, bytes, ChildAllocation));
      memset(fun->children.data, 0, bytes);
      for (int i = 0; success && i < numChildren; ++i) {
        Method *child = new (m_state) Method;
        fun->children.data[i] = child;
        fun->children.size = i + 1;
        success = success &&
                  readFunction(child, !fun->m_debug ? 0 : fun->m_debug->source);
      }
    }
  }
  --m_ccallDepth;
  return success;
}
} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a1a330

// @f4 0x141a1a6a0
namespace f4m_141a1a6a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x68];
    void* m70; // +0x70
};

void FUN_141a03dc0(void*, const char*, void*, void*);

void FUN_141a1a6a0(Object* apArg1, void* apArg2)
{
    FUN_141a03dc0(apArg1->m0, "%s: %s in precompiled chunk", apArg1->m70, apArg2);
}
}   // namespace f4m_141a1a6a0

// @f4 0x141a1a6c0
namespace f4m_141a1a6c0 {
extern const char DAT_142df67d0[];
extern int FUN_141a1afc0(void *, unsigned &);
namespace hkbInternal {
struct lua_State;
struct HksCompilerSettings {
  char config[24];
  int sharing;
  unsigned m_enableIntLiterals;
};
namespace hks {
class InternString;
enum AllocTypes { ConstantAllocation = 6 };
void *getMemoryNoHeader(lua_State *, size_t, AllocTypes);
struct Object {
  int type;
  union {
    InternString *string;
    size_t userdata;
    int boolean;
    float number;
  } value;
};
struct Method {
  struct DebugInfo {
    char lineData[40];
    InternString *source;
  };
  template <class T> struct Array {
    unsigned size;
    T *data;
  };
  char gcHeader[16];
  unsigned short num_upvals, m_numRegisters;
  unsigned char num_params, m_flags;
  Array<const unsigned> instructions;
  Array<Object> constants;
  Array<Method *> children;
  DebugInfo *m_debug;
};
class BytecodeReader {
  class Reader {
    char streamState[88];
    friend class BytecodeReader;

  protected:
    int readByte(unsigned char &);
    int readNumber(float &);
    int readString(InternString *&);
    int readSize(size_t &);
  };
  lua_State *m_state;
  BytecodeReader *m_next;
  Reader m_reader;
  unsigned m_ccallDepth;
  const char *m_chunkName;
  Method *m_method;
  const HksCompilerSettings *m_compilerSettings;

protected:
  void signalError(const char *);
  int readConstants(Method *);
};

// src: PC_PDB_2019 0x141a1a6c0
int BytecodeReader::readConstants(Method *fun) {
  unsigned count;
  int success;
  {
    unsigned numConsts = 0;
    success = FUN_141a1afc0(&m_reader, numConsts);
    count = numConsts;
  }
  fun->constants.size = count;
  if (success && count) {
    fun->constants.data = static_cast<Object *>(getMemoryNoHeader(
        m_state, size_t(count) * sizeof(Object), ConstantAllocation));
    memset(fun->constants.data, 0,
           size_t(fun->constants.size) * sizeof(Object));
    for (unsigned i = 0; success && i < fun->constants.size; ++i) {
      Object &t = fun->constants.data[i];
      unsigned char oType;
      {
        unsigned char type = 14;
        success = success && m_reader.readByte(type);
        oType = type;
      }
      switch (oType) {
      case 0:
        t.type = 0;
        break;
      case 1: {
        unsigned char value = 0;
        success = success && m_reader.readByte(value);
        t.type = 1;
        t.value.boolean = value;
        break;
      }
      case 2: {
        if (m_compilerSettings->m_enableIntLiterals & 1) {
          size_t uData = 0;
          success = success && m_reader.readSize(uData);
          t.type = 2;
          t.value.userdata = uData;
        } else
          signalError(DAT_142df67d0);
        break;
      }
      case 3: {
        float value = 0;
        success = success && m_reader.readNumber(value);
        t.type = 3;
        t.value.number = value;
        break;
      }
      case 4: {
        InternString *value = 0;
        success = success && m_reader.readString(value);
        t.type = 4;
        t.value.string = value;
        break;
      }
      default:
        signalError("bad constant");
        return 0;
      }
    }
  } else
    fun->constants.data = 0;
  return success;
}
} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a1a6c0

// @f4 0x141a1a8e0
namespace f4m_141a1a8e0 {
extern int FUN_141a1afc0(void *, unsigned &);
namespace hkbInternal {
namespace hks {
class StringTable;
}
struct GlobalState;
struct lua_State {
  char header[16];
  GlobalState *m_global;
};
namespace hks {
class InternString;
enum AllocTypes { DebugInfoAllocation = 37 };
void *getMemoryNoHeader(lua_State *, size_t, AllocTypes);
class StringTable {
public:
  InternString *internPinned(lua_State *, const char *, size_t);
};
} // namespace hks
struct GlobalState {
  char state[0x1a8];
  hks::StringTable m_stringTable;
};
namespace hks {
class Method {
public:
  template <class T> struct Array {
    unsigned size;
    T *data;
  };
  struct LocalInfo {
    InternString *name;
    unsigned start_pc, end_pc;
  };
  struct DebugInfo {
    unsigned line_defined, last_line_defined;
    Array<unsigned> lineInfo;
    Array<InternString *> upvalInfo;
    InternString *source, *name;
    Array<LocalInfo> localInfo;
  };
};
class BytecodeReader {
  class Reader {
    char streamState[88];
    friend class BytecodeReader;

  protected:
    int readString(InternString *&);
    int readVars(char *, size_t, size_t);
    int readWord(unsigned &value) { return FUN_141a1afc0(this, value); }
  };
  lua_State *m_state;
  BytecodeReader *m_next;
  Reader m_reader;

protected:
  int readDebug(Method::DebugInfo **debug, InternString *parent_name);
};
// src: PC_PDB_2019 0x141a1a8e0
int BytecodeReader::readDebug(Method::DebugInfo **debug,
                              InternString *parent_name) {
  int success = 1;
  unsigned numLineInfo;
  {
    unsigned count = 0;
    success = success && m_reader.readWord(count);
    numLineInfo = count;
  }
  unsigned numLocals;
  {
    unsigned count = 0;
    success = success && m_reader.readWord(count);
    numLocals = count;
  }
  unsigned numupvalues;
  {
    unsigned count = 0;
    success = success && m_reader.readWord(count);
    numupvalues = count;
  }
  Method::DebugInfo *info = static_cast<Method::DebugInfo *>(getMemoryNoHeader(
      m_state,
      sizeof(Method::DebugInfo) + sizeof(unsigned) * size_t(numLineInfo) +
          sizeof(Method::LocalInfo) * size_t(numLocals) +
          sizeof(InternString *) * size_t(numupvalues),
      DebugInfoAllocation));
  *debug = info;
  info->localInfo.size = numLocals;
  info->upvalInfo.size = numupvalues;
  info->lineInfo.size = numLineInfo;
  {
    unsigned tempVal = 0;
    success = success && m_reader.readWord(tempVal);
    info->line_defined = tempVal;
    success = success && m_reader.readWord(tempVal);
    info->last_line_defined = tempVal;
  }
  success = success && m_reader.readString(info->source);
  if (success) {
    if (!info->source) {
      if (parent_name)
        info->source = parent_name;
      else
        info->source =
            m_state->m_global->m_stringTable.internPinned(m_state, "=?", 2);
    }
    success = success && m_reader.readString(info->name);
  }
  if (success && numLineInfo) {
    info->lineInfo.data = reinterpret_cast<unsigned *>(info + 1);
    success = success &&
              m_reader.readVars(reinterpret_cast<char *>(info->lineInfo.data),
                                sizeof(unsigned) * info->lineInfo.size,
                                sizeof(unsigned));
  }
  if (success && numLocals) {
    info->localInfo.data = reinterpret_cast<Method::LocalInfo *>(
        reinterpret_cast<unsigned *>(info + 1) + info->lineInfo.size);
    for (unsigned i = 0; success && i < info->localInfo.size; ++i) {
      Method::LocalInfo &local = info->localInfo.data[i];
      success = success && m_reader.readString(local.name) &&
                m_reader.readWord(local.start_pc) &&
                m_reader.readWord(local.end_pc);
    }
  }
  if (success && static_cast<int>(numupvalues) > 0) {
    info->upvalInfo.data = reinterpret_cast<InternString **>(
        reinterpret_cast<Method::LocalInfo *>(
            reinterpret_cast<unsigned *>(info + 1) + info->lineInfo.size) +
        info->localInfo.size);
    for (unsigned i = 0; success && i < info->upvalInfo.size; ++i)
      success = success && m_reader.readString(info->upvalInfo.data[i]);
  }
  return success;
}
} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a1a8e0

// @f4 0x141a1ab80
namespace f4m_141a1ab80 {
namespace hkbInternal {
extern const char DAT_142df6a30[];
struct lua_State;
struct HksCompilerSettings;
const void *hksi_lua_topointer(lua_State *, int);
void hksi_lua_pushlstring(lua_State *, const char *, size_t);

namespace hks {
struct HashTable;

struct Method {
  template <class T> struct Array {
    unsigned size;
    T *data;
  };
  char gcHeader[16];
  unsigned short num_upvals, m_numRegisters;
  unsigned char num_params, m_flags;
  Array<const unsigned> instructions;
  Array<void *> constants;
  Array<Method *> children;
};

enum Opcode {
  HKS_OPCODE_NEWSTRUCT = 75,
  HKS_OPCODE_SETSLOTS = 80,
  HKS_OPCODE_SETSLOTMT = 81,
  HKS_OPCODE_CHECKTYPES = 83,
  HKS_OPCODE_CHECKTYPE_D = 89
};

class BytecodeReader {
  lua_State *m_state;
  BytecodeReader *m_next;
  char m_reader[88];
  unsigned m_ccallDepth;
  const char *m_chunkName;
  Method *m_method;
  const HksCompilerSettings *m_compilerSettings;
  char m_formatVersion;
  int m_prototypesDataPlace;

protected:
  int convertLoadedProtoIdToNewId(HashTable *, unsigned, unsigned short &);
  int updateStructBytecodes(Method *fun);
};

// src: PC_PDB_2019 0x141a1ab80
int BytecodeReader::updateStructBytecodes(Method *fun) {
  HashTable *protoData = static_cast<HashTable *>(
      const_cast<void *>(hksi_lua_topointer(m_state, m_prototypesDataPlace)));
  int success = 1;
  for (unsigned *pc = const_cast<unsigned *>(fun->instructions.data);
       success && pc < fun->instructions.data + fun->instructions.size; ++pc) {
    unsigned short newProtoId;
    size_t opcode = static_cast<signed char>(*pc >> 25) & size_t(0x7f);
    if (opcode == HKS_OPCODE_NEWSTRUCT || opcode == HKS_OPCODE_SETSLOTS) {
      unsigned *payload;
      if (pc + 1 < fun->instructions.data + fun->instructions.size) {
        payload = pc + 1;
      } else {
        hksi_lua_pushlstring(m_state, DAT_142df6a30, 25);
        success = 0;
        payload = 0;
      }
      newProtoId = 0;
      if (success && convertLoadedProtoIdToNewId(
                         protoData, (*payload >> 8) & 0x1ffff, newProtoId)) {
        success = 1;
        *payload &= ~0x1ffff00u;
        *payload |= (size_t(newProtoId) << 8) & 0x1ffff00;
      } else
        success = 0;
    } else if (opcode == HKS_OPCODE_SETSLOTMT) {
      if (((*pc >> 21) & 15) != 12)
        continue;
      unsigned *payload;
      if (pc + 1 < fun->instructions.data + fun->instructions.size) {
        payload = pc + 1;
      } else {
        hksi_lua_pushlstring(m_state, DAT_142df6a30, 25);
        success = 0;
        payload = 0;
      }
      newProtoId = 0;
      if (success && convertLoadedProtoIdToNewId(
                         protoData, (*payload >> 8) & 0x1ffff, newProtoId)) {
        success = 1;
        *payload &= ~0x1ffff00u;
        *payload |= (size_t(newProtoId) << 8) & 0x1ffff00;
      } else
        success = 0;
    } else if (opcode == HKS_OPCODE_CHECKTYPES ||
               opcode == HKS_OPCODE_CHECKTYPE_D) {
      newProtoId = 0;
      if (success && convertLoadedProtoIdToNewId(
                         protoData, (*pc >> 8) & 0x1ffff, newProtoId)) {
        success = 1;
        *pc &= ~0x1ffff00u;
        *pc |= (size_t(newProtoId) << 8) & 0x1ffff00;
      } else
        success = 0;
    }
  }
  for (size_t i = 0; i < fun->children.size; ++i)
    success = success && updateStructBytecodes(fun->children.data[i]);
  return success;
}
} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a1ab80

// @f4 0x141a1ad60
namespace f4m_141a1ad60 {
namespace hkbInternal
{
	struct HksObject
	{
		unsigned int t;
		unsigned int pad;
		union { void* ptr; unsigned __int64 native; } v;
	};

	extern const char DAT_142df6a50[];  // error message

	namespace hks
	{
		struct HashTable
		{
			HksObject getValue(const HksObject* key) const;
		};

		class BytecodeReader
		{
		public:
			int convertLoadedProtoIdToNewId(HashTable* protoData, unsigned int loadedId, unsigned short& newId);
		protected:
			void signalError(const char* msg);
		};

		// src: PC_PDB_2019 0x141a1ad60
		int BytecodeReader::convertLoadedProtoIdToNewId(HashTable* protoData, unsigned int loadedId, unsigned short& newId)
		{
			HksObject key;
			key.v.native = loadedId;
			key.t = 2;
			HksObject value = protoData->getValue(&key);
			if ((value.t & 0xF) != 2) {
				signalError(DAT_142df6a50);
				return 0;
			}
			newId = static_cast<unsigned short>(value.v.native);
			return 1;
		}
	}
}
}   // namespace f4m_141a1ad60

// @f4 0x141a1ade0
namespace f4m_141a1ade0 {
// addr: 0x141a1ade0
// src: reasoned from class layout in this build

struct Reader_141a1ade0
{
    void* m00;          // 00
    void* m08;          // 08
    void* m10;          // 10
    void* m18;          // 18
    uint64_t m20;       // 20
    void* m28;          // 28
    uint32_t m30;       // 30
    char pad34[4];      // 34
    uint32_t m38;       // 38
    char pad3c[4];      // 3c
    uint64_t m40;       // 40
    uint64_t m48;       // 48
    uint64_t m50;       // 50
};

Reader_141a1ade0* FUN_141a1ade0(Reader_141a1ade0* self, void* a2, void* a3, void* a4, void* a5, uint64_t a6)
{
    self->m00 = 0;
    self->m08 = a2;
    self->m10 = a3;
    self->m18 = a4;
    self->m20 = a6;
    self->m28 = a5;
    self->m30 = 0;
    self->m38 = 0;
    self->m40 = 0;
    self->m48 = 0;
    self->m50 = 0;
    return self;
}
}   // namespace f4m_141a1ade0

// @f4 0x141a1ae30
namespace f4m_141a1ae30 {
extern void FUN_141a064d0(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_141a1ae30(int64_t argument1)
{
  if (*(int64_t *)(argument1 + 0x40) == 0) {
    return;
  }
  FUN_141a064d0((uint64_t)(*(uint64_t *)(*(int64_t *)(argument1 + 8) + 0x10)), (uint64_t)(*(int64_t *)(argument1 + 0x40)), (uint64_t)(*(uint64_t *)(argument1 + 0x48)), (uint64_t)(0xc));
  return;
}
}   // namespace f4m_141a1ae30

// @f4 0x141a1ae60
namespace f4m_141a1ae60 {
namespace hkbInternal { namespace hks {

class BytecodeReader
{
public:
    class Reader
    {
    protected:
        enum StreamState { };

        int readVars(char* destination, unsigned __int64 byteCount, unsigned __int64 varSize);
        template <int N>
        int readBytes(char* destination, unsigned __int64 byteCount);
        void signalError(const char* message);

        BytecodeReader* m_owner;                    // +0
        void*           m_state;                    // +8
        void*           m_reader;                   // +16
        void*           m_readerData;               // +24
        unsigned __int64 m_bytesRemaining;          // +32
        const char*     m_bufferPos;                // +40
        StreamState     m_streamState;              // +48
        int             m_endianSwap;               // +52
        unsigned int    m_sizeTSize;                // +56
        char*           m_stringbuffer;             // +64
        unsigned __int64 m_stringbuffersize;        // +72
        unsigned __int64 m_offset;                  // +80
    };
};

}}

extern const char DAT_142df67c0[];

// src: PC_PDB_2019 0x141a1ae60
int hkbInternal::hks::BytecodeReader::Reader::readVars(char* destination, unsigned __int64 byteCount, unsigned __int64 varSize)
{
    int result = 0;

    if (readBytes<1>(destination, byteCount)) {
        if (m_endianSwap != 0) {
            uint8_t* p = reinterpret_cast<uint8_t*>(destination);

            switch (varSize) {
            case 1:
                result = 1;
                break;
            case 2:
                if (byteCount != 0) {
                    unsigned __int64 count = (byteCount - 1) / 2 + 1;
                    do {
                        uint8_t tmp = p[0];
                        p[0] = p[1];
                        p[1] = tmp;
                        p += 2;
                    } while (--count);
                }
                result = 1;
                break;
            case 4:
                if (byteCount != 0) {
                    uint8_t* q = p + 1;
                    unsigned __int64 count = (byteCount - 1) / 4 + 1;
                    do {
                        uint8_t tmp = q[-1];
                        q[-1] = q[2];
                        q[2] = tmp;
                        tmp = q[0];
                        q[0] = q[1];
                        q[1] = tmp;
                        q += 4;
                    } while (--count);
                }
                result = 1;
                break;
            case 8:
                if (byteCount != 0) {
                    uint8_t* q = p + 1;
                    byteCount = (byteCount - 1) / 8 + 1;
                    do {
                        uint8_t tmp = q[-1];
                        q[-1] = q[6];
                        q[6] = tmp;
                        tmp = q[0];
                        q[0] = q[5];
                        q[5] = tmp;
                        tmp = q[1];
                        q[1] = q[4];
                        q[4] = tmp;
                        tmp = q[2];
                        q[2] = q[3];
                        q[3] = tmp;
                        q += 8;
                    } while (--byteCount);
                }
                result = 1;
                break;
            default:
                signalError(DAT_142df67c0);
                result = 0;
                break;
            }
        } else {
            result = 1;
        }
    }

    return result;
}
}   // namespace f4m_141a1ae60

// @f4 0x141a1afc0
namespace f4m_141a1afc0 {
void FUN_141a1ae60(void*, void*, int, int);

void FUN_141a1afc0(void* apArg1, void* apArg2)
{
    FUN_141a1ae60(apArg1, apArg2, 4, 4);
}
}   // namespace f4m_141a1afc0

// @f4 0x141a1afe0
namespace f4m_141a1afe0 {
void FUN_141a1ae60(void*, void*, int, int);

void FUN_141a1afe0(void* apArg1, void* apArg2)
{
    FUN_141a1ae60(apArg1, apArg2, 8, 8);
}
}   // namespace f4m_141a1afe0
