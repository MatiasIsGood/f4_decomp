// src/f4staging/f4blk_141dc0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141dc6040
namespace f4m_141dc6040 {
class hkTransformf;
class hknpCollisionFilter;
class hknpShape;

struct hknpBody {
    char m_transform[0x40];
    unsigned m_flags;
    unsigned m_collisionFilterInfo;
    const hknpShape *m_shape;
    char pad50[0x70 - 0x50];
    unsigned short m_materialId;
    char pad72[0x88 - 0x72];
    unsigned long long m_userData;
};

struct hknpQueryFilterData {
    unsigned short m_materialId;
    unsigned m_collisionFilterInfo;
    unsigned long long m_userData;
    hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}
};

struct hknpCollisionQuery {
    hknpCollisionFilter *m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
    hknpCollisionQuery() {
        m_filter = 0;
        m_levelOfDetail = 0;
    }
};

struct hknpClosestPointsQuery : hknpCollisionQuery {
    const hknpShape *m_shape;
    float m_maxDistance;
    const hknpBody *m_body;
    hknpClosestPointsQuery(const hknpBody &body, float maxDistance) {
        m_filterData.m_materialId = body.m_materialId;
        m_filterData.m_collisionFilterInfo = body.m_collisionFilterInfo;
        m_filterData.m_userData = body.m_userData;
        m_shape = body.m_shape;
        m_maxDistance = maxDistance;
        m_body = &body;
    }
};

struct hknpCollisionResult {
    char pad00[0x4c];
    unsigned m_hitShapeCollisionFilterInfo;
    char pad50[0x60 - 0x50];
};

class hknpCollisionQueryCollector {
public:
    virtual ~hknpCollisionQueryCollector();
};

class hknpUniqueBodyIdHitCollector : public hknpCollisionQueryCollector {
public:
    hknpUniqueBodyIdHitCollector();
    virtual ~hknpUniqueBodyIdHitCollector();
    char pad08[0x18];
    hknpCollisionResult *m_hits;
    int m_numHits;
    char pad2c[0x400 - 0x2c];
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct ReadAccessScope {
    hknpThreadSafetyCheck &check;
    ReadAccessScope(hknpThreadSafetyCheck &c) : check(c) { check.acquireReadAccess(); }
    ~ReadAccessScope() { check.releaseReadAccess(); }
};

class hknpWorld {
public:
    struct QueryState {
        char configuration[0x5e8];
        hknpCollisionFilter *m_filter;
    };
    char bodyState[0x150];
    QueryState *m_queryState;
    char worldState[0x690 - 0x158];
    hknpThreadSafetyCheck m_threadSafetyCheck;
    hknpCollisionFilter *getCollisionQueryFilter() {
        ReadAccessScope access(m_threadSafetyCheck);
        return m_queryState->m_filter;
    }
    void getClosestPoints(const hknpClosestPointsQuery &, const hkTransformf &, hknpCollisionQueryCollector *) const;
};

class bhkWorld {
public:
    char worldState[0x60];
    hknpWorld *spWorldNP;
};

enum COL_LAYER {};

class bhkCharacterController {
protected:
    static bool CheckLayerPenetration(COL_LAYER aeLayer);
};

class bhkCharProxyController : public bhkCharacterController {
public:
    virtual void pad00();
    virtual void pad01();
    virtual void pad02();
    virtual void pad03();
    virtual void pad04();
    virtual void pad05();
    virtual void pad06();
    virtual void pad07();
    virtual void pad08();
    virtual void pad09();
    virtual void pad10();
    virtual void pad11();
    virtual void pad12();
    virtual void pad13();
    virtual void pad14();
    virtual void pad15();
    virtual void pad16();
    virtual void pad17();
    virtual void pad18();
    virtual void pad19();
    virtual void pad20();
    virtual void pad21();
    virtual void pad22();
    virtual void pad23();
    virtual void pad24();
    virtual void pad25();
    virtual void pad26();
    virtual void pad27();
    virtual void pad28();
    virtual void pad29();
    virtual void pad30();
    virtual void pad31();
    virtual void pad32();
    virtual void pad33();
    virtual void pad34();
    virtual void pad35();
    virtual void pad36();
    virtual void pad37();
    virtual void pad38();
    virtual void pad39();
    virtual void pad40();
    virtual void pad41();
    virtual void pad42();
    virtual void pad43();
    virtual void pad44();
    virtual void pad45();
    virtual void pad46();
    virtual void pad47();
    virtual void pad48();
    virtual void pad49();
    virtual void pad50();
    virtual void pad51();
    virtual void pad52();
    virtual void pad53();
    virtual void pad54();
    virtual void pad55();
    virtual void pad56();
    virtual void pad57();
    virtual void pad58();
    virtual void pad59();
    virtual void pad60();
    virtual void pad61();
    virtual void pad62();
    virtual void pad63();
    virtual bhkWorld *GetWorld();
    virtual void pad65();
    virtual const hknpBody *GetBody();
private:
    virtual bool CheckPenetrationImpl();
};

// src: PC_PDB_2019 0x141dc6040
bool bhkCharProxyController::CheckPenetrationImpl() {
    bool result = false;
    if (GetWorld()) {
        hknpWorld *world = GetWorld()->spWorldNP;
        if (world) {
            hknpUniqueBodyIdHitCollector collector;
            const hknpBody &body = *GetBody();
            hknpClosestPointsQuery query(body, 0.0f);
            query.m_filter = world->getCollisionQueryFilter();
            world->getClosestPoints(query, *(const hkTransformf *)body.m_transform, &collector);
            for (int i = 0; i < collector.m_numHits && !result; ++i)
                result = CheckLayerPenetration(COL_LAYER(collector.m_hits[i].m_hitShapeCollisionFilterInfo & 0x7f));
        }
    }
    return result;
}
}   // namespace f4m_141dc6040
