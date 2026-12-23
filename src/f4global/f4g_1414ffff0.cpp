#include "hkPlanarPrelude.h"
#include "havok_base.h"

class hkOArchive {
public:
  hkOArchive(hkStreamWriter *, hkBool);
  virtual ~hkOArchive();
  hkStreamWriter *m_writer;
  char archiveState[16];
};
class hkClassEnum {
  char enumData[40];

public:
  void writeSignature(hkStreamWriter *) const;
};
class hkClass {
  const char *m_name;
  const hkClass *m_parent;
  int m_objectSize, m_numImplementedInterfaces;
  const hkClassEnum *m_declaredEnums;
  int m_numDeclaredEnums;
  const hkClassMember *m_declaredMembers;
  int m_numDeclaredMembers;

public:
  void writeSignature(hkStreamWriter *) const;
};
inline int hkClassMember::getCstyleArraySize() const { return m_cArraySize; }
extern const hkClass *FUN_1414ff420(const hkClass *);
extern const hkClassEnum &FUN_1417c4cd0(const hkClassMember *);
extern int FUN_1416549e0(const char *);
extern void FUN_1417c59e0(hkOArchive *, unsigned);
extern void FUN_1417c5980(hkOArchive *, unsigned short);
extern int FUN_1417c5ea0(hkOArchive *, const void *, int);
// src: PC_PDB_2019 0x1414ffff0
void hkClass::writeSignature(hkStreamWriter *w) const {
  hkOArchive oa(w, false);
  FUN_1417c59e0(&oa, m_numImplementedInterfaces);
  for (int i = 0; i < m_numDeclaredEnums; ++i)
    m_declaredEnums[i].writeSignature(w);
  FUN_1417c59e0(&oa, m_numDeclaredEnums);
  for (int i = 0; i < m_numDeclaredMembers; ++i) {
    const hkClassMember &original = m_declaredMembers[i];
    hkClassMember m = original;

    if (m.getType() == hkClassMember::TYPE_ENUM ||
        m.getType() == hkClassMember::TYPE_FLAGS) {
      m.getFlags().xorWith(
          hkClassMember::getClassMemberTypeProperties(m.getSubType()).m_size
          << 3);
      m.setSubType(hkClassMember::TYPE_VOID);
    }
    unsigned short ignoredSubtype = 0;
    if (m.getFlags().get() & hkClassMember::SERIALIZE_IGNORED) {
      m.getFlags().xorWith(hkClassMember::SERIALIZE_IGNORED);
      if (m.getSubType() != hkClassMember::TYPE_VOID)
        ignoredSubtype = m.getSubType();
      m.setSubType(m.getType());
      m.setType(hkClassMember::TYPE_ZERO);
    }
    if (m.hasClass() && original.getType() != hkClassMember::TYPE_POINTER &&
        original.getSubType() != hkClassMember::TYPE_POINTER) {
      for (const hkClass *c = original.getClass(); c; c = FUN_1414ff420(c))
        c->writeSignature(w);
    }
    if (m.hasEnumClass())
      FUN_1417c4cd0(&original).writeSignature(w);
    FUN_1417c5ea0(&oa, m.getName(), FUN_1416549e0(m.getName()));
    FUN_1417c5980(&oa, m.getType());
    FUN_1417c5980(&oa, m.getSubType());
    if (ignoredSubtype)
      FUN_1417c5980(&oa, ignoredSubtype);
    FUN_1417c5980(&oa, m.getCstyleArraySize());
    FUN_1417c5980(&oa, m.getFlags().get());
  }
  FUN_1417c59e0(&oa, m_numDeclaredMembers);
}
