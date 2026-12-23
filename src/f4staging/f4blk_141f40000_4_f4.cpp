// src/f4staging/f4blk_141f40000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f44260
namespace f4m_141f44260 {
// hkbBehaviorClient::setVariableValueWord: sends a "set word variable" command for one character.
// src: symbol map (?setVariableValueWord@hkbBehaviorClient@@QEAAX_KPEBDAEBVhkbVariableValue@@W4VariableType@hkbVariableInfo@@@Z)

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}

    uint32_t m_memSizeAndRefCount;
};

class hkStringPtr
{
public:
    hkStringPtr();
    ~hkStringPtr();
    hkStringPtr& operator=(const char* s);

    const char* m_stringAndFlag;
};

class hkbVariableValue
{
public:
    int m_value;
};

struct hkbVariableInfo
{
    enum VariableType
    {
        VARIABLE_TYPE_INVALID = -1
    };
};

template <typename ENUM, typename STORAGE>
class hkEnum
{
public:
    void operator=(ENUM e) { m_storage = (STORAGE)e; }

    STORAGE m_storage;
};

__declspec(align(16)) struct hkVector4f
{
    float v[4];
};

class hkbSetWordVariableCommand : public hkReferencedObject
{
public:
    hkbSetWordVariableCommand() {}

    uint64_t m_characterId;
    hkStringPtr m_variableName;
    hkbVariableValue m_value;
    hkVector4f m_quadValue;
    hkEnum<hkbVariableInfo::VariableType, int8_t> m_type;
    bool m_global;
};

class hkRemoteObjectClientSideListener
{
public:
    virtual ~hkRemoteObjectClientSideListener();
    void sendObject(hkReferencedObject* object);

    void* m_unk08;
};

class hkbBehaviorClient : public hkReferencedObject, public hkRemoteObjectClientSideListener
{
public:
    void setVariableValueWord(unsigned __int64 characterId, const char* variableName,
        const hkbVariableValue& value, hkbVariableInfo::VariableType type);
};

void hkbBehaviorClient::setVariableValueWord(unsigned __int64 characterId, const char* variableName,
    const hkbVariableValue& value, hkbVariableInfo::VariableType type)
{
    hkbSetWordVariableCommand command;
    command.m_characterId = characterId;
    command.m_global = false;
    command.m_variableName = variableName;
    command.m_value = value;
    command.m_type = type;
    sendObject(&command);
}
}   // namespace f4m_141f44260

// @f4 0x141f44440
namespace f4m_141f44440 {
class hkReferencedObject {
public:
    virtual void Reserved() {}

    uint32_t m_memSizeAndRefCount;
};

class hkVector4f {
public:
    __m128 m_quad;
};

class hkbVariableInfo {
public:
    enum VariableType {};
};

class hkStringPtr {
public:
    hkStringPtr();
    ~hkStringPtr();
    hkStringPtr& operator=(char const* string);

    uintptr_t m_stringAndFlags;
};

class hkbSetWordVariableCommand {
public:
    hkbSetWordVariableCommand() : m_memSizeAndRefCount(0xffff0001) { m_characterId = 0; }
    virtual void Reserved() {}

    uint32_t m_memSizeAndRefCount;
    uint64_t m_characterId;
    hkStringPtr m_variableName;
    uint64_t m_reserved20;
    hkVector4f m_value;
    uint8_t m_variableType;
    bool m_forAllCharacters;
};

class hkRemoteObjectClientSideListener {
public:
    virtual void Reserved() {}
    void sendObject(hkReferencedObject* object);
};

class hkbBehaviorClient : public hkReferencedObject, public hkRemoteObjectClientSideListener {
public:
    void setVariableValueQuadForAll(char const* variableName, hkVector4f const& value, hkbVariableInfo::VariableType type);
};

// src: PC_PDB_2019 0x141f44440
void hkbBehaviorClient::setVariableValueQuadForAll(char const* variableName, hkVector4f const& value, hkbVariableInfo::VariableType type)
{
    hkbSetWordVariableCommand cmd;
    cmd.m_forAllCharacters = true;
    cmd.m_variableName = variableName;
    cmd.m_value.m_quad = value.m_quad;
    cmd.m_variableType = type;
    sendObject(reinterpret_cast<hkReferencedObject*>(&cmd));
}
}   // namespace f4m_141f44440

// @f4 0x141f444e0
namespace f4m_141f444e0 {
// src: PC_PDB_2019 0x141f444e0

struct hkContainerHeapAllocator {};
class hkMemoryAllocator {};

extern "C" {
extern hkMemoryAllocator DAT_14382a4d0;
}

class hkStringPtr {
public:
    const char* m_string;
};

class hkVector4f {
public:
    float m_values[4];
};

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacity;

    hkArrayBase() : m_data(0), m_size(0), m_capacity(0x80000000) {}
    void _append(hkMemoryAllocator& alloc, const T* values, int count);
};

template <class T, class ALLOCATOR>
class hkArray : public hkArrayBase<T> {};

class hkReferencedObject {
public:
    hkReferencedObject(unsigned int count) : m_referenceCount(count) {}
    virtual ~hkReferencedObject();
    unsigned int m_referenceCount;
};

class hkRemoteObjectClientSideListener {
public:
    virtual ~hkRemoteObjectClientSideListener();
    void sendObject(hkReferencedObject* object);
};

class hkbCameraVariablesChangedCommand : public hkReferencedObject {
public:
    hkbCameraVariablesChangedCommand() : hkReferencedObject(0xffff0001) {}
    virtual ~hkbCameraVariablesChangedCommand();

    hkArray<hkStringPtr, hkContainerHeapAllocator> m_cameraFloatNames;
    hkArray<float, hkContainerHeapAllocator> m_cameraFloatValues;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_cameraVectorNames;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_cameraVectorValues;
};

class hkbBehaviorClient : public hkReferencedObject, public hkRemoteObjectClientSideListener {
public:
    void updateCameraVariables(const hkArray<hkStringPtr, hkContainerHeapAllocator>& cameraFloatNames,
                               const hkArray<hkStringPtr, hkContainerHeapAllocator>& cameraVectorNames,
                               const hkArray<float, hkContainerHeapAllocator>& cameraFloatValues,
                               const hkArray<hkVector4f, hkContainerHeapAllocator>& cameraVectorValues);
};

void hkbBehaviorClient::updateCameraVariables(const hkArray<hkStringPtr, hkContainerHeapAllocator>& cameraFloatNames,
                                              const hkArray<hkStringPtr, hkContainerHeapAllocator>& cameraVectorNames,
                                              const hkArray<float, hkContainerHeapAllocator>& cameraFloatValues,
                                              const hkArray<hkVector4f, hkContainerHeapAllocator>& cameraVectorValues)
{
    hkbCameraVariablesChangedCommand cmd;
    cmd.m_cameraFloatValues._append(DAT_14382a4d0, cameraFloatValues.m_data, cameraFloatValues.m_size);
    cmd.m_cameraFloatNames._append(DAT_14382a4d0, cameraFloatNames.m_data, cameraFloatNames.m_size);
    cmd.m_cameraVectorValues._append(DAT_14382a4d0, cameraVectorValues.m_data, cameraVectorValues.m_size);
    cmd.m_cameraVectorNames._append(DAT_14382a4d0, cameraVectorNames.m_data, cameraVectorNames.m_size);
    sendObject(&cmd);
}
}   // namespace f4m_141f444e0

// @f4 0x141f445f0
namespace f4m_141f445f0 {
class hkbGenerator : public hkReferencedObject {};
class hkbBehaviorGraph : public hkbGenerator {
public:
  char m_nodeState[176];
  hkRefPtr<hkbGenerator> m_rootGenerator;
  void setRootGenerator(hkbGenerator *);
};
class hkbBehaviorReferenceGenerator : public hkbGenerator {
public:
  char m_referenceState[128];
  hkRefPtr<hkbBehaviorGraph> m_behavior;
};
class hkbSetBehaviorCommand : public hkReferencedObject {
public:
  hkUint64 m_characterId;
  hkRefPtr<hkbBehaviorGraph> m_behavior;
  hkRefPtr<hkbGenerator> m_rootGenerator;
  hkArray<hkRefPtr<hkbBehaviorGraph>> m_referencedBehaviors;
  int m_startStateIndex;
  hkBool m_randomizeSimulation;
  int m_padding;
  hkbSetBehaviorCommand() : m_startStateIndex(-1) {}
  virtual ~hkbSetBehaviorCommand();
};
extern hkContainerTempAllocator::Allocator DAT_14382a4c8;
struct BehaviorTempAllocator {
  hkMemoryAllocator &get(const void *) const { return DAT_14382a4c8; }
};
extern const hkClass DAT_145b077f0;
extern void FUN_141882320(const hkClass &, hkbBehaviorGraph *,
                          const hkbBehaviorGraph *, int, void *);
class hkRemoteObjectClientSideListener {
public:
  void sendObject(hkReferencedObject *);
};
class hkbBehaviorClient {
public:
  char m_clientState[16];
  hkRemoteObjectClientSideListener m_remote;
  void setBehavior(hkUint64, hkbBehaviorGraph *, hkbGenerator *, int, bool);
};
// src: PC_PDB_2019 0x141f445f0
void hkbBehaviorClient::setBehavior(hkUint64 characterId,
                                    hkbBehaviorGraph *behavior,
                                    hkbGenerator *rootGenerator,
                                    int startStateIndex,
                                    bool randomizeSimulation) {
  hkRefPtr<hkbGenerator> saved;
  if (behavior) {
    saved = behavior->m_rootGenerator.val();
    behavior->setRootGenerator(rootGenerator);
  }
  hkbSetBehaviorCommand cmd;
  cmd.m_characterId = characterId;
  cmd.m_behavior = behavior;
  cmd.m_rootGenerator = rootGenerator;
  cmd.m_startStateIndex = startStateIndex;
  cmd.m_randomizeSimulation = randomizeSimulation;
  if (behavior) {
    hkArray<hkbBehaviorReferenceGenerator *, BehaviorTempAllocator>
        behaviorReferenceGenerators;
    FUN_141882320(DAT_145b077f0, behavior, 0, 0, &behaviorReferenceGenerators);
    for (int i = 0; i < behaviorReferenceGenerators.getSize(); ++i) {
      hkbBehaviorGraph *child = behaviorReferenceGenerators[i]->m_behavior;
      if (child)
        cmd.m_referencedBehaviors.pushBack(child);
    }
  }
  m_remote.sendObject(&cmd);
  if (behavior)
    behavior->setRootGenerator(saved);
}
}   // namespace f4m_141f445f0
