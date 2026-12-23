// src/f4staging/f4blk_1417f0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417f38b0
namespace f4m_1417f38b0 {
class hkTypeManager {
public:
    struct Type {
        int m_subType;
        int m_pad4;
        Type* m_parent;

        Type* findTerminal();
    };
};

class hkDataRefCounted {
public:
    virtual ~hkDataRefCounted();
    hkUint16 m_externalCount;
    hkUint16 m_padA;
    int m_count;

    __forceinline void addExternalReference() {
        ++m_externalCount;
        ++m_count;
    }

    __forceinline void removeExternalReference() {
        --m_externalCount;
        if (--m_count == 0) {
            delete this;
        }
    }
};

class hkDataObjectImpl;

class hkDataArrayImpl : public hkDataRefCounted {
public:
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int getSize() const;
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual hkDataObjectImpl* asObject(int idx) const;
};

class hkDataObject_Value;

class hkDataObjectImpl : public hkDataRefCounted {
public:
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int getMemberIterator() const;
    virtual int isValid(int it) const;
    virtual int getNextMember(int it) const;
    virtual void v8();
    virtual void getMemberValue(hkDataObject_Value& out, int it) const;
    virtual hkDataArrayImpl* asArray(void* handle) const;
    virtual void v11();
    virtual void v12();
    virtual hkDataObjectImpl* asObject(void* handle) const;
};

class hkDataObject_Value {
public:
    hkDataObjectImpl* m_impl;
    void* m_handle;

    hkTypeManager::Type* getType() const;
};

class hkDataObject {
public:
    hkDataObjectImpl* m_impl;

    __forceinline hkDataObject(hkDataObjectImpl* impl) : m_impl(impl) {
        if (m_impl) {
            m_impl->addExternalReference();
        }
    }
    __forceinline ~hkDataObject() {
        if (m_impl) {
            m_impl->removeExternalReference();
        }
    }
};

class hkDataArray {
public:
    hkDataArrayImpl* m_impl;

    __forceinline hkDataArray(hkDataArrayImpl* impl) : m_impl(impl) {
        if (m_impl) {
            m_impl->addExternalReference();
        }
    }
    __forceinline ~hkDataArray() {
        if (m_impl) {
            m_impl->removeExternalReference();
        }
    }
};

extern "C" void FUN_1417f3690(void* self, const hkDataObject& obj);

struct XmlCollector {
    void collect(const hkDataObject& obj);
};

void XmlCollector::collect(const hkDataObject& obj) {
    for (int it = obj.m_impl->getMemberIterator();
         obj.m_impl->isValid(it);
         it = obj.m_impl->getNextMember(it))
    {
        hkDataObject_Value val;
        obj.m_impl->getMemberValue(val, it);
        hkTypeManager::Type* t = val.getType();
        if (t->findTerminal()->m_subType == 6) {
            switch (t->m_subType) {
                case 8:
                case 9: {
                    hkTypeManager::Type* elem = t->m_parent;
                    if (elem->m_subType == 7 && elem->m_parent->m_subType == 6) {
                        hkDataArray arr(val.m_impl->asArray(val.m_handle));
                        int n = arr.m_impl->getSize();
                        for (int i = 0; i < n; ++i) {
                            hkDataObject elemObj(arr.m_impl->asObject(i));
                            FUN_1417f3690(this, elemObj);
                        }
                    } else if (elem->m_subType == 6) {
                        hkDataArray arr(val.m_impl->asArray(val.m_handle));
                        int n = arr.m_impl->getSize();
                        for (int i = 0; i < n; ++i) {
                            hkDataObject elemObj(arr.m_impl->asObject(i));
                            collect(elemObj);
                        }
                    }
                    break;
                }
                case 7: {
                    hkDataObject subObj(val.m_impl->asObject(val.m_handle));
                    FUN_1417f3690(this, subObj);
                    break;
                }
                case 6: {
                    hkDataObject subObj(val.m_impl->asObject(val.m_handle));
                    collect(subObj);
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_1417f38b0

// @f4 0x1417f3eb0
namespace f4m_1417f3eb0 {
struct Type {
  int subType;
  Type *parent;
  int tupleSize;
  bool isVector() const {
    return parent->subType == 3 && (tupleSize == 4 || tupleSize == 8 ||
                                    tupleSize == 12 || tupleSize == 16);
  }
  int FUN_141935b60();
  Type *FUN_141935b30();
  const char *FUN_141935b80();
};
extern const char *FUN_1417f0ce0(Type *);
struct MemberInfo {
  const char *name;
  void *owner;
  Type *type;
  const void *value;
  MemberInfo() : name(0), owner(0), type(0), value(0) {}
};
class hkDataClass {
public:
  struct Impl {
    virtual ~Impl();
    virtual void removeReference();
    virtual const char *getName() const;
    virtual int getVersion() const;
    virtual Impl *getParent() const;
    virtual void getWorld() const;
    virtual int getNumDeclaredMembers() const;
  } *impl;
  void FUN_141938550(hkArrayBase<MemberInfo> &) const;
};
struct Indenter {
  hkArray<char> text;
  int spaces;
  void FUN_1417f3250();
  void pop() {
    text[text.getSize() - spaces] = 0;
    text.setSize(text.getSize() - spaces);
  }
};
extern const char DAT_142dc9e60[], DAT_142dc9eb4[], DAT_142dc9eb8[];
void FUN_1417f3eb0(Indenter &indent, const hkDataClass &klass,
                   hkOstream &stream) {
  klass.impl->getVersion();
  int version = klass.impl->getVersion();
  const char *name = klass.impl->getName();
  stream.printf("%s<class name=\"%s\" version=\"%i\"", indent.text.begin(),
                name, version);
  if (klass.impl->getParent())
    stream.printf(" parent=\"%s\"", klass.impl->getParent()->getName());
  stream.printf(DAT_142dc9e60);
  indent.FUN_1417f3250();
  hkArray<MemberInfo, hkContainerTempAllocator> members;
  members.setSize(klass.impl->getNumDeclaredMembers());
  klass.FUN_141938550(members);
  for (int i = 0; i < members.getSize(); ++i) {
    const MemberInfo &member = members[i];
    Type *type = member.type;
    hkBool array = false;
    int count = 0;
    if (type->subType == 8) {
      array = true;
      type = type->parent;
    } else if (type->subType == 9 && !type->isVector()) {
      count = type->FUN_141935b60();
      type = type->parent;
    }
    const char *prefix = indent.text.begin();
    const char *name = FUN_1417f0ce0(type);
    stream.printf("%s<member name=\"%s\" type=\"%s\"", prefix, member.name,
                  name);
    if (array)
      stream.printf(" array=\"true\"");
    if (count)
      stream.printf(" count=\"%i\"", count);
    Type *terminal = type->FUN_141935b30();
    if (terminal->subType == 6)
      stream.printf(" class=\"%s\"", terminal->FUN_141935b80());
    stream.printf(DAT_142dc9eb4);
  }
  indent.pop();
  stream.printf(DAT_142dc9eb8, indent.text.begin());
}
}   // namespace f4m_1417f3eb0
