// src/f4staging/f4blk_141500000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141501fb0
namespace f4m_141501fb0 {
class hkClass {
public:
    int getDescribedVersion() const;
};

struct hkDataClass {
    virtual ~hkDataClass();
    virtual void getWorld() const;
    virtual const char* getName() const;
    virtual int getVersion() const;
};

struct hkDataWorld {
    virtual ~hkDataWorld();
    virtual void getType() const;
    virtual void getContents() const;
    virtual void getClass() const;
    virtual void getObject() const;
    virtual void findObject() const;
    virtual void findClass() const;
    virtual void createObject() const;
    virtual void removeObject() const;
    virtual void findAllClasses(hkArrayBase<const hkDataClass*>& classesOut) const;
};

struct hkClassNameRegistry {
    virtual ~hkClassNameRegistry();
    virtual void getName() const;
    virtual void registerClass() const;
    virtual void registerList() const;
    virtual void getClasses() const;
    virtual const hkClass* getClassByName(const char* name) const;
};

struct hkVersionPatchManager {
    hkUint64 m_meta[5];
    hkMapBase<hkUint64, hkUint64> m_map;
};

struct hkTagfileError {
    int m_code;
    hkStringPtr m_message;
};

extern "C" {
    hkUint64 FUN_1417f5f90(const hkVersionPatchManager*, const char*, int);
    extern const char DAT_142dbc760[];
    extern const char DAT_142dbcb50[];
    extern const char DAT_142dbc880[];
    extern const char DAT_142dbcb78[];
}

int checkVersionedClasses(
    const hkDataWorld* world,
    hkTagfileError* err,
    const hkVersionPatchManager* patchMgr,
    const hkClassNameRegistry* reg)
{
    hkArray<const hkDataClass*, hkContainerTempAllocator> classes;
    world->findAllClasses(classes);

    for (int i = 0; i < classes.getSize(); ++i) {
        const char* name = classes[i]->getName();
        int version = classes[i]->getVersion();
        const hkClass* klass = reg->getClassByName(name);
        if (!klass || klass->getDescribedVersion() != version) {
            hkUint64 key = FUN_1417f5f90(patchMgr, name, version);
            if ((int)patchMgr->m_map.getWithDefault(key, ~0ULL) == -1) {
                hkStringBuf buf;
                if (version == 0) {
                    buf.printf(DAT_142dbcb50, name, DAT_142dbc760);
                } else {
                    buf.printf(DAT_142dbcb78, name, (hkInt64)version, DAT_142dbc880);
                }
                if (err->m_code == 0) {
                    err->m_code = 4;
                    err->m_message = buf.cString();
                }
                return 0;
            }
        }
    }
    return 1;
}
}   // namespace f4m_141501fb0
