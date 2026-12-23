// src/f4staging/f4blk_141a10000_5_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141a151b0
namespace f4m_141a151b0 {
// src: PC_PDB_2019 0x141a151b0

namespace hkbInternal {

struct HksObject;

union HksValue {
    void* ptr;
    float number;
    unsigned int native;
    int boolean;
};

struct HksObject {
    unsigned int t;
    HksValue v;
};

struct lua_State {
    unsigned char pad00[0x48];
    HksObject* top; // m_apistack.top at +0x48
};

struct lua_Debug {
    int event;
    const char* name;
    const char* namewhat;
    const char* what;
    const char* source;
    int currentline;
    int nups;
    int nparams;
    int ishksfunc;
    int linedefined;
    int lastlinedefined;
    char short_src[512];
    int callstack_level;
    int is_tail_call;
};

int lua_getinfo(lua_State* L, const char* what, lua_Debug* ar);
float hks_obj_tonumber(lua_State* L, const HksObject* obj);
const char* hks_obj_tolstring(lua_State* L, HksObject* obj, size_t* len);
const void* FUN_141a51170(const HksObject* obj);

namespace LuaPlus {

class LuaState;
class LuaObject;

class LuaStateOutFile {
public:
    virtual ~LuaStateOutFile();
    virtual bool Open(const char* fileName);
    virtual void Close();
    virtual void Print(const char* format, ...);

    void Indent(unsigned int indentLevel);

    void* m_file;
    bool m_fileOwner;
};

void FUN_141a17230(LuaStateOutFile& file, const char* s, size_t l);
void FUN_141a17410(LuaStateOutFile* file, LuaObject* key);

class LuaObject {
public:
    LuaObject() : m_state(0), m_next(0) {
        m_object.t = 0;
        m_object.v.native = 0;
    }
    LuaObject(LuaState* state);
    LuaObject(const LuaObject& src);
    ~LuaObject();
    LuaObject& operator=(const LuaObject& src);

    LuaObject FUN_141a15d90(int key) const;
    void AssignNil(LuaState* state);
    size_t ObjLen() const;
    bool GetBoolean() const;

    LuaState* GetState() const { return m_state; }
    int Type() const { return static_cast<int>(m_object.t & 0xF); }
    bool IsNil() const { return (m_object.t & 0xF) == 0; }
    bool IsBoolean() const { return (m_object.t & 0xF) == 1; }
    bool IsLightUserData() const { return (m_object.t & 0xF) == 2; }
    bool IsNumber() const { return (m_object.t & 0xF) == 3; }
    bool IsString() const { return (m_object.t & 0xF) == 4; }
    bool IsTable() const { return (m_object.t & 0xF) == 5 || (m_object.t & 0xF) == 12; }
    bool IsUserData() const { return (m_object.t & 0xF) == 7; }
    bool IsFunction() const {
        int t = static_cast<int>(m_object.t & 0xF);
        return t == 9 || t == 10;
    }

    float GetNumber() const {
        return hks_obj_tonumber(reinterpret_cast<lua_State*>(m_state), &m_object);
    }
    const char* GetString() {
        return hks_obj_tolstring(reinterpret_cast<lua_State*>(m_state), &m_object, 0);
    }
    void Push() const {
        lua_State* L = reinterpret_cast<lua_State*>(m_state);
        HksObject* top = L->top;
        *top = m_object;
        L->top = top + 1;
    }

    LuaState* m_state;
    HksObject m_object;
    LuaObject* m_next;
    LuaObject* m_prev;
};

struct KeyValue {
    LuaObject key;
    LuaObject value;
};

template <class T>
class SimpleList {
public:
    struct CNode {
        CNode* pNext;
        CNode* pPrev;
        T data;
    };

    SimpleList() : m_pHead(0), m_pTail(0) {}
    ~SimpleList();

    void AddTail(const T& item) {
        CNode* pNewNode = new CNode(item);
        pNewNode->pPrev = m_pTail;
        pNewNode->pNext = 0;
        if (m_pTail) {
            m_pTail->pNext = pNewNode;
        } else {
            m_pHead = pNewNode;
        }
        m_pTail = pNewNode;
    }

    void Sort();

    CNode* m_pHead;
    CNode* m_pTail;
};

template <>
struct SimpleList<KeyValue>::CNode {
    CNode(const KeyValue& d) : data(d) {}
    CNode* pNext;
    CNode* pPrev;
    KeyValue data;
};

class LuaTableIterator {
public:
    LuaTableIterator(LuaObject& tableObj, bool doReset = true)
        : m_table(tableObj)
        , m_key(tableObj.GetState())
        , m_value(tableObj.GetState())
        , m_finished(false)
    {
        if (doReset) {
            m_key.AssignNil(m_table.GetState());
            Next();
        }
    }

    void Next();
    operator bool() const { return m_finished; }
    LuaObject& GetKey() { return m_key; }
    LuaObject& GetValue() { return m_value; }

    LuaObject m_table;
    LuaObject m_key;
    LuaObject m_value;
    bool m_finished;
};

class LuaState {
public:
    enum DumpObjectFlags {
        DUMP_ALPHABETICAL = 0x00000001,
        DUMP_WRITEALL     = 0x00000002,
        DUMP_POINTERS     = 0x00000004,
    };

    bool DumpObject(LuaStateOutFile& file, LuaObject& key, LuaObject& value,
                    unsigned int flags, int indentLevel, unsigned int maxIndentLevel);
};


// @f4-second-body
template <>
void SimpleList<KeyValue>::Sort() {
    if (m_pHead && m_pTail) {
        CNode* p = m_pHead;
        m_pHead = m_pTail;
        m_pTail = p;
    }
}

// @f4-second-body
template <>
SimpleList<KeyValue>::~SimpleList() {
    while (m_pHead) {
        CNode* p = m_pHead;
        m_pHead = m_pHead->pNext;
        delete p;
    }
    m_pTail = 0;
}

bool LuaState::DumpObject(LuaStateOutFile& file, LuaObject& key, LuaObject& value,
                          unsigned int flags, int indentLevel, unsigned int maxIndentLevel)
{
    bool alreadyIndented = (flags & 0xF0000000) != 0;
    flags &= 0x0FFFFFFF;

    int type = value.Type();
    if (type != 0) {
        if ((!alreadyIndented && (type == 2 || type == 7)) || type == 9 || type == 10) {
            if (flags & DUMP_WRITEALL) {
                if (!key.IsNil()) {
                    if (type == 7 || type == 2) {
                        file.Print("-- ");
                        FUN_141a17410(&file, &key);
                        file.Print(" = '!!!USERDATA!!!'\r\n");
                        return true;
                    } else if (type >= 9 && type <= 10) {
                        lua_Debug ar;
                        value.Push();
                        lua_getinfo(reinterpret_cast<lua_State*>(this), ">S", &ar);
                        file.Print("-- ");
                        FUN_141a17410(&file, &key);
                        file.Print(" = '!!!FUNCTION!!! %s %d'\r\n", ar.source, ar.linedefined);
                        return true;
                    } else {
                        file.Print("-- ");
                        FUN_141a17410(&file, &key);
                        file.Print(" = '!!!HKS_CFUNCTION!!!'\r\n");
                        return true;
                    }
                }
            }
            return false;
        }
        const unsigned int indentSpaces = (indentLevel == -1) ? 0 : indentLevel;

        if (!alreadyIndented) {
            if (static_cast<unsigned int>(indentLevel) < maxIndentLevel) {
                file.Indent(indentSpaces);
            } else {
                file.Print(" ");
            }

            if (!key.IsNil()) {
                FUN_141a17410(&file, &key);
                file.Print(" = ");
            }
        }

        type = value.Type();
        if (type == 1) {
            file.Print("%s", value.GetBoolean() ? "true" : "false");
        } else if (type == 3) {
            file.Print("%0.8g", static_cast<double>(value.GetNumber()));
        } else if (type == 4) {
            size_t len = value.ObjLen();
            const char* str = value.GetString();
            FUN_141a17230(file, str, len);
        } else if (type == 5 || type == 12) {
            if (indentLevel != -1) {
                if (static_cast<unsigned int>(indentLevel + 1) < maxIndentLevel) {
                    file.Print("\r\n");
                    file.Indent(indentSpaces);
                }
                if (flags & DUMP_POINTERS) {
                    file.Print("{ --%8x\r\n", FUN_141a51170(&value.m_object));
                } else {
                    file.Print("{");
                }
                if (static_cast<unsigned int>(indentLevel + 1) < maxIndentLevel) {
                    file.Print("\r\n");
                }
            }

            int num = 1;
            bool wroteComma = false;
            bool hasSequential = false;
            {
                LuaObject value1 = value.FUN_141a15d90(1);
                LuaObject value2 = value.FUN_141a15d90(2);
                if (!value1.IsNil() && !value2.IsNil()) {
                    bool first = true;
                    bool done = false;
                    for (; !done; ++num) {
                        LuaObject value3 = value.FUN_141a15d90(num);
                        if (value3.IsNil()) {
                            break;
                        }
                        if (!first && indentLevel != -1) {
                            file.Print(",");
                            if (static_cast<unsigned int>(indentLevel + 1) < maxIndentLevel) {
                                file.Print("\r\n");
                            }
                        }
                        LuaObject nilObj(this);
                        DumpObject(file, nilObj, value3, flags, indentLevel + 1, maxIndentLevel);
                        first = false;
                    }
                }
            }

            if (num > 1) {
                hasSequential = true;
            }

            if (flags & DUMP_ALPHABETICAL) {
                SimpleList<KeyValue> keys;
                for (LuaTableIterator it(value); it; it.Next()) {
                    const int& keyType = it.GetKey().Type();
                    if (keyType == 3 && hasSequential) {
                        float f = it.GetKey().GetNumber();
                        int i = static_cast<int>(f);
                        if (f == static_cast<float>(i) && i >= 1 && i < num) {
                            continue;
                        }
                    }
                    KeyValue info;
                    info.key = it.GetKey();
                    info.value = it.GetValue();
                    keys.AddTail(info);
                }

                keys.Sort();

                if (keys.m_pHead != 0) {
                    if (hasSequential && indentLevel != -1) {
                        file.Print(", ");
                        if (static_cast<unsigned int>(indentLevel + 1) < maxIndentLevel) {
                            file.Print("\r\n");
                        }
                        wroteComma = true;
                    }
                }

                for (SimpleList<KeyValue>::CNode* pos = keys.m_pHead; pos; ) {
                    SimpleList<KeyValue>::CNode* cur = pos;
                    pos = pos->pNext;
                    KeyValue& kv = cur->data;
                    bool ret = DumpObject(file, kv.key, kv.value, flags, indentLevel + 1, maxIndentLevel);
                    if (indentLevel != -1 && ret) {
                        file.Print(",");
                        if (static_cast<unsigned int>(indentLevel + 1) < maxIndentLevel) {
                            file.Print("\r\n");
                        }
                    }
                }
            } else {
                for (LuaTableIterator it(value); it; it.Next()) {
                    const int& keyType = it.GetKey().Type();
                    if (keyType == 3 && hasSequential) {
                        float f = it.GetKey().GetNumber();
                        int i = static_cast<int>(f);
                        if (f == static_cast<float>(i) && i >= 1 && i < num) {
                            continue;
                        }
                    }
                    if (hasSequential && !value.IsNil() && !wroteComma) {
                        if (indentLevel != -1) {
                            file.Print(", ");
                            if (static_cast<unsigned int>(indentLevel + 1) < maxIndentLevel) {
                                file.Print("\r\n");
                            }
                        }
                        wroteComma = true;
                    }
                    bool ret = DumpObject(file, it.GetKey(), it.GetValue(), flags, indentLevel + 1, maxIndentLevel);
                    if (ret && indentLevel != -1) {
                        file.Print(",");
                        if (static_cast<unsigned int>(indentLevel + 1) < maxIndentLevel) {
                            file.Print("\r\n");
                        }
                    }
                }
            }

            if (hasSequential && !wroteComma && indentLevel != -1) {
                file.Print(",");
                if (static_cast<unsigned int>(indentLevel + 1) < maxIndentLevel) {
                    file.Print("\r\n");
                }
            }

            file.Indent(indentSpaces);
            if (indentLevel == 0) {
                file.Print("}");
                if (maxIndentLevel > 1) {
                    file.Print("\r\n\r\n");
                }
            } else if (indentLevel > 0) {
                file.Print("}");
            }
        }

        if (indentLevel == 0 && maxIndentLevel != 0) {
            file.Print("\r\n");
        }

        return true;
    }
    return false;
}

} // namespace LuaPlus
} // namespace hkbInternal
}   // namespace f4m_141a151b0
