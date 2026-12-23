// src/f4staging/f4blk_141d90000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141d990f0
namespace f4m_141d990f0 {
struct hknpShapeType
{
	enum Enum
	{
		DYNAMIC_COMPOUND = 8,
	};
};

class hknpShape : public hkReferencedObject
{
public:
	virtual hknpShapeType::Enum getType() const;
};

struct hknpShapeInstanceIdDiscriminant;

typedef hkHandle<short, 0x7fff, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

struct hknpShapeInstance
{
	enum Flags
	{
		IS_ENABLED = 1 << 6,
	};

	hknpShapeInstance(const hknpShapeInstance& other);

	unsigned int getFlags() const { return m_transform[0].getInt24W(); }
	void setFlags(int flags) { m_transform[0].setInt24W(flags); }
	bool isEnabled() const { return (getFlags() >> 6) & 1; }
	void setEnabled(bool enabled)
	{
		setFlags(enabled ? getFlags() | IS_ENABLED : getFlags() & ~IS_ENABLED);
	}
	const hknpShape* getShape() const { return m_shape.val(); }

	hkVector4f m_transform[4];
	hkVector4f m_scale;
	hkRefPtr<const hknpShape> m_shape;
	uint16_t m_shapeTag;
	uint16_t m_destructionTag;
	uint8_t m_padding[4];
	uint8_t m_isFree;
	uint8_t m_padding2[25];
};

class hknpDynamicCompoundShape : public hknpShape
{
public:
	struct InstanceIterator
	{
		const void* m_owner;
		union { int m_index; short m_id; };
	};

	hknpShapeInstanceId getId(const InstanceIterator& it) const { return hknpShapeInstanceId(it.m_id); }
	bool isValid(const InstanceIterator& it) const { return it.m_index != -1; }
	const hknpShapeInstance& getValue(const InstanceIterator& it) const { return m_instances[getId(it).m_value]; }
	void next(InstanceIterator& it) const
	{
		while (++it.m_index < m_numInstances)
		{
			if (!m_instances[getId(it).m_value].m_isFree)
				return;
		}
		it.m_index = -1;
	}
	InstanceIterator getShapeInstanceIterator() const { InstanceIterator it; it.m_owner = this; it.m_index = -1; next(it); return it; }

	void updateInstances(const hknpShapeInstanceId* ids, int numIds, const hknpShapeInstance* instances);

	char pad10[0x50];
	hknpShapeInstance* m_instances;
	int m_numInstances;
};

namespace bhkUtilFunctions
{
	unsigned int GetMaterialForShape(const hknpShape* apShape, unsigned int auiDefault);
}

extern unsigned int DAT_146543de8;

class bhkWorld
{
public:
	char pad0[0x60];
	void* pWorld;
};

class bhkCharacterController
{
public:
	virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
	virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
	virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
	virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
	virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
	virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
	virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
	virtual void v1c(); virtual void v1d(); virtual void v1e(); virtual void v1f();
	virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
	virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
	virtual void v28(); virtual void v29(); virtual void v2a(); virtual void v2b();
	virtual void v2c(); virtual void v2d(); virtual void v2e(); virtual void v2f();
	virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33();
	virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
	virtual void v38(); virtual void v39(); virtual void v3a(); virtual void v3b();
	virtual void v3c(); virtual void v3d(); virtual void v3e(); virtual void v3f();
	virtual bhkWorld* GetWorld();

	hknpShape* GetShape() const;
	bool IsInWorld() { bhkWorld* world = GetWorld(); return world && world->pWorld; }
	void SetBumperEnabled(bool abEnable);

	char pad8[0x438];
	bool bUseBumper;
	bool bHasBumper;
};

inline bool ShapeHasMaterial(const hknpShape* shape, unsigned int material)
{
	return bhkUtilFunctions::GetMaterialForShape(shape, 0xffffffff) == material;
}

// src: PC_PDB_2019 0x141d990f0
void bhkCharacterController::SetBumperEnabled(bool abEnable)
{
	if (!bHasBumper || bUseBumper == abEnable)
		return;
	bUseBumper = abEnable;
	hknpShape* shape = GetShape();
	if (!shape || shape->getType() != hknpShapeType::DYNAMIC_COMPOUND || !IsInWorld())
		return;
	hknpDynamicCompoundShape* compound = static_cast<hknpDynamicCompoundShape*>(shape);
	for (hknpDynamicCompoundShape::InstanceIterator it = compound->getShapeInstanceIterator(); compound->isValid(it); compound->next(it))
	{
		const hknpShapeInstance& instance = compound->getValue(it);
		if (ShapeHasMaterial(instance.getShape(), DAT_146543de8) && instance.isEnabled() != abEnable)
		{
			hknpShapeInstanceId newId = compound->getId(it);
			hknpShapeInstance newInstance(instance);
			newInstance.setEnabled(abEnable);
			compound->updateInstances(&newId, 1, &newInstance);
		}
	}
}
}   // namespace f4m_141d990f0

// @f4 0x141d993f0
#pragma push_macro("VSLOT")
namespace f4m_141d993f0 {
struct hknpBodyId
{
    hkUint32 m_serialAndIndex;
};

struct hknpMotionPropertiesId
{
    enum Preset
    {
        STATIC = 0,
        DYNAMIC,
        KEYFRAMED,
        FROZEN,
        DEBRIS,
        NUM_PRESETS
    };

    hknpMotionPropertiesId() {}
    hknpMotionPropertiesId(Preset aePreset) : m_value((hkUint16)aePreset) {}

    hkUint16 m_value;
};

extern const float DAT_142c48d60;   // 1.0f
extern const float DAT_142dbc0e0;   // default gravity

class hknpMotionProperties
{
public:
    hknpMotionProperties()
    {
        m_isExclusive = 0;
        setPreset(hknpMotionPropertiesId::DYNAMIC);
    }

    void setPreset(hknpMotionPropertiesId::Preset preset, float gravity = DAT_142dbc0e0, float unitScale = DAT_142c48d60);

    hkUint32 m_isExclusive;   // 00
    hkUint8 pad04[0x40 - 0x04];
};

class hknpMotionPropertiesLibrary
{
public:
    hknpMotionPropertiesId addEntry(const hknpMotionProperties& motionProperties);
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    struct WriteScope
    {
        WriteScope(hknpThreadSafetyCheck* apCheck) : m_pCheck(apCheck) { m_pCheck->acquireWriteAccess(); }
        ~WriteScope() { m_pCheck->releaseWriteAccess(); }
        hknpThreadSafetyCheck* m_pCheck;
    };

    struct ReadScope
    {
        ReadScope(hknpThreadSafetyCheck* apCheck) : m_pCheck(apCheck) { m_pCheck->acquireReadAccess(); }
        ~ReadScope() { m_pCheck->releaseReadAccess(); }
        hknpThreadSafetyCheck* m_pCheck;
    };

    hkUint8 m_data[0x28];
};

class hknpWorld
{
public:
    __forceinline hknpMotionPropertiesLibrary* accessMotionPropertiesLibrary()
    {
        hknpThreadSafetyCheck::WriteScope scope(&m_threadSafetyCheck);
        m_threadSafetyCheck.acquireReadAccess();
        m_threadSafetyCheck.releaseReadAccess();
        return m_motionPropertiesLibrary;
    }

    void setBodyMotionProperties(hknpBodyId bodyId, hknpMotionPropertiesId motionPropertiesId);

    hkUint8 pad000[0x5d0];
    hknpMotionPropertiesLibrary* m_motionPropertiesLibrary;   // 5D0
    hkUint8 pad5d8[0x690 - 0x5d8];
    hknpThreadSafetyCheck m_threadSafetyCheck;                // 690
};

// stand-in for the Bethesda hknpWorld subclass
class hknpBSWorld : public hknpWorld
{
public:
    void FUN_141d6d890();   // markForWrite
    void FUN_141d6d8d0();   // markForRead
    void FUN_141d6d8b0();   // unmarkForWrite
    void FUN_141d6d8f0();   // unmarkForRead
};

extern __declspec(thread) bool DAT_146a8d539;

// stand-in for the scoped hknpBSWorld access lock (same form as verified 0x141dc7b90 / 0x141dcb240)
class bhkWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Lock()
    {
        if (eType == kRead)
            pWorld->FUN_141d6d8d0();
        else
            pWorld->FUN_141d6d890();
    }

    bhkWorldLock(hknpBSWorld* apWorld, LockType aeType) : pWorld(apWorld), eType(aeType)
    {
        if (!DAT_146a8d539)
        {
            if (pWorld)
                Lock();
        }
        else
        {
            pWorld = 0;
            eType = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (pWorld)
        {
            if (eType == kRead)
                pWorld->FUN_141d6d8f0();
            else
                pWorld->FUN_141d6d8b0();
        }
    }

    hknpBSWorld* pWorld;
    LockType eType;
};

#define VSLOT(n) virtual void VirtualSlot##n();

class bhkCharacterController
{
public:
    VSLOT(00) VSLOT(01) VSLOT(02) VSLOT(03) VSLOT(04) VSLOT(05) VSLOT(06) VSLOT(07) VSLOT(08) VSLOT(09)
    VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
    VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
    VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34) VSLOT(35) VSLOT(36) VSLOT(37) VSLOT(38) VSLOT(39)
    VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44) VSLOT(45) VSLOT(46) VSLOT(47) VSLOT(48) VSLOT(49)
    VSLOT(50) VSLOT(51) VSLOT(52) VSLOT(53) VSLOT(54) VSLOT(55) VSLOT(56) VSLOT(57) VSLOT(58) VSLOT(59)
    VSLOT(60) VSLOT(61) VSLOT(62) VSLOT(63) VSLOT(64)
    virtual void GetBodyId(hknpBodyId& arBodyId) const;   // slot 65 (+0x208)

    void SetImmobile(bool abImmobile);
    hknpBSWorld* FUN_141d7f880();   // bhkNPCollisionObject::AccessWorld
};

// src: PC_PDB_2019 0x141d993f0
void bhkCharacterController::SetImmobile(bool abImmobile)
{
    hknpBodyId bodyId;
    GetBodyId(bodyId);
    hknpBSWorld* pWorld = FUN_141d7f880();
    if (bodyId.m_serialAndIndex != 0x7fffffff && pWorld)
    {
        bhkWorldLock lock(pWorld, bhkWorldLock::kWrite);
        hknpMotionPropertiesId motionPropertiesId = hknpMotionPropertiesId::KEYFRAMED;
        if (abImmobile)
        {
            hknpMotionProperties motionProperties;
            motionProperties.setPreset(hknpMotionPropertiesId::STATIC);
            motionProperties.m_isExclusive = 0;
            motionPropertiesId = pWorld->accessMotionPropertiesLibrary()->addEntry(motionProperties);
        }
        pWorld->setBodyMotionProperties(bodyId, motionPropertiesId);
    }
}
}   // namespace f4m_141d993f0
#pragma pop_macro("VSLOT")

// @f4 0x141d99570
namespace f4m_141d99570 {
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};

class hknpThreadSafetyCheck {
public:
  void acquireReadAccess() throw();
  void releaseReadAccess() throw();
  void acquireWriteAccess() throw();
  void releaseWriteAccess() throw();
};

class hknpBodyManager {
public:
  struct PropertyBuffer {
    int m_bufferSize;
    hkArray<hkUint32> m_occupancy;
    int m_numBits;
    void *m_properties;
  };
  char pad00[0x48];
  hkMap<unsigned short, PropertyBuffer *> m_propertyMap;

  template <typename T>
  __forceinline T *getProperty(hknpBodyId bodyId, unsigned short key) const {
    PropertyBuffer *buffer = m_propertyMap.getWithDefault(key, 0);
    if (buffer && (unsigned)buffer->m_numBits > bodyId.value() &&
        ((buffer->m_occupancy[(int)bodyId.value() >> 5] >>
          ((int)bodyId.value() & 0x1f)) & 1))
      return &static_cast<T *>(buffer->m_properties)[bodyId.value()];
    return 0;
  }
  template <typename T>
  void setProperty(hknpBodyId bodyId, unsigned short key, const T &value) throw();
};

class hknpWorld {
public:
  char pad000[0x10];
  hknpBodyManager m_bodyManager;
  char pad[0x690 - 0x10 - sizeof(hknpBodyManager)];
  mutable hknpThreadSafetyCheck m_check;

  struct ReadAccess {
    hknpThreadSafetyCheck &check;
    __forceinline ReadAccess(hknpThreadSafetyCheck &c) throw() : check(c) { check.acquireReadAccess(); }
    __forceinline ~ReadAccess() throw() { check.releaseReadAccess(); }
  };
  struct WriteAccess {
    hknpThreadSafetyCheck &check;
    __forceinline WriteAccess(hknpThreadSafetyCheck &c) throw() : check(c) { check.acquireWriteAccess(); }
    __forceinline ~WriteAccess() throw() { check.releaseWriteAccess(); }
  };
  template <typename T>
  __forceinline T *getBodyProperty(hknpBodyId bodyId, unsigned short key) const {
    ReadAccess access(m_check);
    return m_bodyManager.getProperty<T>(bodyId, key);
  }
  template <typename T>
  __forceinline void setBodyProperty(hknpBodyId bodyId, unsigned short key, const T &value) {
    WriteAccess access(m_check);
    m_bodyManager.setProperty<T>(bodyId, key, value);
  }
};
class hknpBSWorld : public hknpWorld {};

extern __declspec(thread) bool DAT_146a8d539;
extern void FUN_141d6d890(const hknpBSWorld *) throw();
extern void FUN_141d6d8b0(const hknpBSWorld *) throw();
extern void FUN_141d6d8f0(const hknpBSWorld *) throw();

class WorldLock {
  enum Mode { Read, Write, None };
  hknpBSWorld *world;
  Mode mode;

public:
  explicit WorldLock(hknpBSWorld *w, Mode access = Write) throw()
      : world(w), mode(access) {
    if (!DAT_146a8d539) {
      if (world) {
        if (mode == Write)
          FUN_141d6d890(world);
      }
    } else {
      world = 0;
      mode = None;
    }
  }
  ~WorldLock() throw() {
    if (world) {
      if (mode == Read)
        FUN_141d6d8f0(world);
      else
        FUN_141d6d8b0(world);
    }
  }
};

class bhkWorld {
public:
  char pad00[0x60];
  hknpBSWorld *spWorldNP;
};

class bhkCharacterController {
public:
  virtual void Virtual00();
  virtual void Virtual01();
  virtual void Virtual02();
  virtual void Virtual03();
  virtual void Virtual04();
  virtual void Virtual05();
  virtual void Virtual06();
  virtual void Virtual07();
  virtual void Virtual08();
  virtual void Virtual09();
  virtual void Virtual10();
  virtual void Virtual11();
  virtual void Virtual12();
  virtual void Virtual13();
  virtual void Virtual14();
  virtual void Virtual15();
  virtual void Virtual16();
  virtual void Virtual17();
  virtual void Virtual18();
  virtual void Virtual19();
  virtual void Virtual20();
  virtual void Virtual21();
  virtual void Virtual22();
  virtual void Virtual23();
  virtual void Virtual24();
  virtual void Virtual25();
  virtual void Virtual26();
  virtual void Virtual27();
  virtual void Virtual28();
  virtual void Virtual29();
  virtual void Virtual30();
  virtual void Virtual31();
  virtual void Virtual32();
  virtual void Virtual33();
  virtual void Virtual34();
  virtual void Virtual35();
  virtual void Virtual36();
  virtual void Virtual37();
  virtual void Virtual38();
  virtual void Virtual39();
  virtual void Virtual40();
  virtual void Virtual41();
  virtual void Virtual42();
  virtual void Virtual43();
  virtual void Virtual44();
  virtual void Virtual45();
  virtual void Virtual46();
  virtual void Virtual47();
  virtual void Virtual48();
  virtual void Virtual49();
  virtual void Virtual50();
  virtual void Virtual51();
  virtual void Virtual52();
  virtual void Virtual53();
  virtual void Virtual54();
  virtual void Virtual55();
  virtual void Virtual56();
  virtual void Virtual57();
  virtual void Virtual58();
  virtual void Virtual59();
  virtual void Virtual60();
  virtual void Virtual61();
  virtual void Virtual62();
  virtual void Virtual63();
  virtual bhkWorld *GetbhkWorld() throw();
  virtual hknpBodyId GetBodyId() throw();
  void SetBSReference(unsigned int aiKey, void *apObject);
};

// src: PC_PDB_2019 0x141d99570
void bhkCharacterController::SetBSReference(unsigned int aiKey, void *apObject) {
  hknpBodyId bodyId = GetBodyId();
  hknpBSWorld *world = GetbhkWorld() ? GetbhkWorld()->spWorldNP : 0;
  WorldLock lock(world);
  if (world && bodyId.isValid()) {
    if (!world->getBodyProperty<void *>(bodyId, (unsigned short)aiKey)) {
      world = GetbhkWorld()->spWorldNP;
      world->setBodyProperty<void *>(bodyId, (unsigned short)aiKey, apObject);
    }
  }
}
}   // namespace f4m_141d99570
