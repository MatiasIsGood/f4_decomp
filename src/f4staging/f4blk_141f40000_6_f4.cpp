// src/f4staging/f4blk_141f40000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f462c0
namespace f4m_141f462c0 {
// Havok behavior client: forwards an event-raised message from the remote
// behavior server to every registered client listener.

typedef unsigned long long hkUint64;

// src: Havok (class name)
class hkBool {
public:
    operator bool() const { return m_bool != 0; }

private:
    char m_bool;
};

// src: Havok (class name)
class hkStringPtr {
public:
    enum {
        OWNED_FLAG = 0x1  // src: Havok
    };

    const char* cString() const
    {
        return reinterpret_cast<const char*>(reinterpret_cast<uintptr_t>(m_stringAndFlag) & ~uintptr_t(OWNED_FLAG));
    }

    const char* m_stringAndFlag;  // src: Havok
};

// src: Havok (class name)
struct hkContainerHeapAllocator;

// src: Havok (class name)
template <class T, class Allocator>
class hkArray {
public:
    int getSize() const { return m_size; }
    T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (class name)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();

    uint16_t m_memSizeAndFlags;  // src: Havok SDK
    int16_t m_referenceCount;    // src: Havok SDK
};

class hkStreamWriter;

// src: PC_PDB_2019 (class name)
class hkOstream : public hkReferencedObject {
public:
    // src: PC_PDB_2019 0x14174d030
    hkOstream& operator<<(const char* str);

    hkStreamWriter* m_writer;  // src: Havok SDK
};

// src: PC_PDB_2019 (class name)
class hkErrStream : public hkOstream {
public:
    // src: PC_PDB_2019 0x1416de070
    hkErrStream(void* buffer, int bufferSize);
    // src: PC_PDB_2019 0x1416de130
    virtual ~hkErrStream();
};

int FUN_1416ddfb0(int id, const char* description, const char* file, int line);

// src: PC_PDB_2019 (class name)
class hkbEventRaisedInfo : public hkReferencedObject {
public:
    hkUint64 m_characterId;  // src: reasoned name
    hkStringPtr m_eventName; // src: reasoned name
    hkBool m_raisedBySdk;    // src: reasoned name
    int m_senderId;          // src: reasoned name
};

class hkbClientCharacterState;
class hkbBehaviorClient;

// src: PC_PDB_2019 (class name)
class hkbBehaviorClientListener {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    // src: reasoned name
    virtual void eventRaisedCallback(hkbBehaviorClient* client, hkUint64 characterId, const char* eventName, bool raisedBySdk, int senderId);
};

// src: PC_PDB_2019 (class name)
class hkRemoteObjectClientSideListener {
public:
    virtual ~hkRemoteObjectClientSideListener();

    void* unk08;
};

// src: PC_PDB_2019 (class name)
class hkbBehaviorClient : public hkReferencedObject, public hkRemoteObjectClientSideListener {
public:
    // src: PC_PDB_2019 0x141f44c00
    hkbClientCharacterState* getCharacterStateById(hkUint64 characterId) const;

    void handleEventRaisedInfo(const hkbEventRaisedInfo& info);

    hkArray<hkbClientCharacterState*, hkContainerHeapAllocator> m_characterStates;  // src: reasoned name
    hkArray<hkbBehaviorClientListener*, hkContainerHeapAllocator> m_listeners;      // src: reasoned name
};

// src: PC_PDB_2019 0x141f462c0
void hkbBehaviorClient::handleEventRaisedInfo(const hkbEventRaisedInfo& info)
{
    if (getCharacterStateById(info.m_characterId)) {
        for (int i = 0; i < m_listeners.getSize(); i++) {
            m_listeners[i]->eventRaisedCallback(this, info.m_characterId, info.m_eventName.cString(), info.m_raisedBySdk, info.m_senderId);
        }
    } else {
        char buf[512];
        hkErrStream ostr(buf, sizeof(buf));
        ostr << "Character does not exist in client.";
        FUN_1416ddfb0(0x4fda0115, buf, "VisualDebugger\\Client\\hkbBehaviorClient.cpp", 798);
    }
}
}   // namespace f4m_141f462c0

// @f4 0x141f463c0
namespace f4m_141f463c0 {
// src: PC_PDB_2019 0x141f463c0 (function name); class names, member names and layouts from the
// PDB records for the classes touched.
// written after the Havok 2014.1.0 SDK headers (hkRefPtr, hkArray, hkLocalArray, hkStringPtr,
// hkReferencedObject, hkPointerMap, hkVector4f); the behavior classes are private stand-ins
// below, built at the PDB offsets.

// src: Havok 2014.1.0 SDK, Common/Base/Reflection/hkClass.h (layout only; the kit prelude
// forward-declares hkClass, so the stand-in carries the PDB members and the one method used)
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
class hkClass
{
public:
    bool equals(const hkClass* other) const;

    const char* m_name;                    // 0000
    const hkClass* m_parent;               // 0008
    int m_objectSize;                      // 0010
    int m_numImplementedInterfaces;        // 0014
    const hkClassEnum* m_declaredEnums;    // 0018
    int m_numDeclaredEnums;                // 0020
    const hkClassMember* m_declaredMembers; // 0028
    int m_numDeclaredMembers;              // 0030
    const void* m_defaults;                // 0038
    const hkCustomAttributes* m_attributes; // 0040
    unsigned int m_flags;                  // 0048
    int m_describedVersion;                // 004c
}; // 0050

// src: Havok 2014.1.0 SDK, Common/Base/Reflection/Registry/hkVtableClassRegistry.h
class hkVtableClassRegistry : public hkReferencedObject
{
public:
    virtual void unknown020(const void* vtable, const hkClass* klass);          // 20
    virtual const hkClass* unknown028(const void* vtable);                      // 28
    virtual const hkClass* getClassFromVirtualInstance(const void* obj) const;  // 30
};

// src: Havok 2014.1.0 SDK, Common/Serialize/Util/hkBuiltinTypeRegistry.h
class hkBuiltinTypeRegistry : public hkReferencedObject
{
public:
    virtual void unknown020();                       // 20
    virtual void unknown028();                       // 28
    virtual hkVtableClassRegistry* getVtableClassRegistry(); // 30
};

extern hkBuiltinTypeRegistry* DAT_145b02b90; // the builtin type registry singleton pointer
extern hkClass DAT_1465696c0;                // hkbStateMachineInternalState's class

class hkbBehaviorGraphInternalState;
class hkbBehaviorGraphData;
class hkbAuxiliaryNodeInfo;
class hkbNodeInternalStateInfo;
class hkbVariableValueSet;
class hkbClientCharacterState;
class hkbBehaviorClient;
class hkbBehaviorClientListener;
class hkbLinkedSymbolInfo;
class hkbStateMachineInternalState;

// src: Havok 2014.1.0 SDK, Common/Base/Container/LocalArray/hkLocalArray.h
// Q14: the SDK declares this constructor, destructor and wasReallocated() HK_FORCE_INLINE; written here as
// __forceinline because the kit prelude has no hkLocalArray
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (!wasReallocated())
        {
            hkArray<T>::clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    __forceinline hkBool wasReallocated() const
    {
        return m_localMemory != this->m_data;
    }

    T* m_localMemory;        // 10
    int m_initialCapacity;   // 18
};

// src: Havok 2014.1.0 SDK, Behavior/Behavior/Variables/hkbVariableInfo.h (role attribute then type; size 6)
struct hkbRoleAttribute
{
    enum Role
    {
        ROLE_DEFAULT = 0
    };
    enum RoleFlags
    {
        FLAG_NONE = 0
    };

    hkEnum<Role, hkInt16> m_role;          // 0000
    hkFlags<RoleFlags, hkInt16> m_flags;   // 0002
};

struct hkbVariableInfo
{
    enum VariableType
    {
        VARIABLE_TYPE_INVALID = -1,
        VARIABLE_TYPE_BOOL = 0,
        VARIABLE_TYPE_INT8 = 1,
        VARIABLE_TYPE_INT16 = 2,
        VARIABLE_TYPE_INT32 = 3,
        VARIABLE_TYPE_REAL = 4,
        VARIABLE_TYPE_POINTER = 5,
        VARIABLE_TYPE_VECTOR3 = 6,
        VARIABLE_TYPE_VECTOR4 = 7,
        VARIABLE_TYPE_QUATERNION = 8
    };

    hkbRoleAttribute m_role;                   // 0000
    // Q14: the SDK stores the type as hkInt8; unsigned storage gives the unsigned range tests of the original
    hkEnum<VariableType, hkUint8> m_type;       // 0004
};

// hkbVariableValueSet: word values (one slot per variable; for quad variables the slot holds
// the index into the quad array), quad values, variant values
class hkbVariableValueSet : public hkReferencedObject
{
public:
    hkArray<int> m_wordVariableValues;                 // 10
    hkArray<hkVector4f> m_quadVariableValues;          // 20
    hkArray<hkReferencedObject*> m_variantVariableValues; // 30
};

// hkbBehaviorGraphData (only the variable infos are touched here)
class hkbBehaviorGraphData : public hkReferencedObject
{
public:
    hkArray<float> m_attributeDefaults;            // 10
    hkArray<hkbVariableInfo> m_variableInfos;      // 20
};

// hkbAuxiliaryNodeInfo
class hkbAuxiliaryNodeInfo : public hkReferencedObject
{
public:
    hkUint8 m_type;                                          // 10
    hkUint8 m_depth;                                         // 11
    hkStringPtr m_referenceBehaviorName;                     // 18
    hkArray<hkStringPtr> m_selfTransitionNames;              // 20
};

// hkbNodeInternalStateInfo
class hkbNodeInternalStateInfo : public hkReferencedObject
{
public:
    hkRefPtr<hkReferencedObject> m_syncInfo;     // 10
    hkStringPtr m_name;                          // 18
    hkRefPtr<hkReferencedObject> m_internalState; // 20
    unsigned short m_nodeId;                     // 28
    unsigned char m_hasActivateBeenCalled;       // 2a
    unsigned char m_isModifierEnabled;           // 2b
};

// hkbBehaviorGraphInternalState
class hkbBehaviorGraphInternalState : public hkReferencedObject
{
public:
    hkArray<hkbNodeInternalStateInfo*> m_nodeInternalStateInfos; // 10
    hkbVariableValueSet* m_variableValueSet;                     // 20
};

// hkbStateMachineTransitionInfoReference (size 6)
struct hkbStateMachineTransitionInfoReference
{
    hkInt16 m_fromStateIndex;   // 00
    hkInt16 m_transitionIndex;  // 02
    hkInt16 m_stateMachineId;   // 04
};

// hkbStateMachineActiveTransitionInfo (size 0x28)
struct hkbStateMachineActiveTransitionInfo
{
    void* m_transitionEffect;                                      // 00
    hkRefPtr<hkbNodeInternalStateInfo> m_transitionEffectInternalStateInfo; // 08
    hkbStateMachineTransitionInfoReference m_transitionInfoReference;      // 10
    hkbStateMachineTransitionInfoReference m_transitionInfoReferenceForTE; // 16
    int m_fromStateId;                                             // 1c
    int m_toStateId;                                               // 20
    unsigned char m_isReturnToPreviousState;                       // 24
};

// hkbStateMachineDelayedTransitionInfo (only its storage is needed here)
struct hkbStateMachineDelayedTransitionInfo
{
    hkbStateMachineTransitionInfoReference m_delayedTransition;  // 00
    hkReal m_timeDelayed;                                        // 08
    hkBool m_isDelayedTransitionReturnToPreviousState;           // 0c
    hkBool m_wasInAbutRangeLastFrame;                            // 0d
};

// hkbStateMachineInternalState (fields up to the ones read here)
class hkbStateMachineInternalState : public hkReferencedObject
{
public:
    hkArray<hkbStateMachineActiveTransitionInfo> m_activeTransitions; // 10
    hkArray<hkUint8> m_transitionFlags;                               // 20
    hkArray<hkUint8> m_wildcardTransitionFlags;                       // 30
    hkArray<hkbStateMachineDelayedTransitionInfo> m_delayedTransitions; // 40
    hkReal m_timeInState;                                             // 50
    hkReal m_lastLocalTime;                                           // 54
    int m_currentStateId;                                             // 58
};

// hkbBehaviorGraphInternalStateInfo
class hkbBehaviorGraphInternalStateInfo : public hkReferencedObject
{
public:
    unsigned __int64 m_characterId;                                  // 10
    hkRefPtr<hkbBehaviorGraphInternalState> m_internalState;         // 18
    hkArray<hkRefPtr<hkbAuxiliaryNodeInfo> > m_auxiliaryNodeInfo;    // 20
    hkArray<short> m_activeEventIds;                                 // 30
    hkArray<short> m_activeVariableIds;                              // 40
};

// hkbClientCharacterState
class hkbClientCharacterState : public hkReferencedObject
{
public:
    hkArray<unsigned __int64> m_deformableSkinIds;                   // 10
    hkArray<unsigned __int64> m_rigidSkinIds;                        // 20
    hkArray<short> m_externalEventIds;                               // 30
    hkArray<hkRefPtr<hkbAuxiliaryNodeInfo> > m_auxiliaryInfo;        // 40
    hkArray<short> m_activeEventIds;                                 // 50
    hkArray<short> m_activeVariableIds;                              // 60
    unsigned __int64 m_characterId;                                  // 70
    hkStringPtr m_instanceName;                                      // 78
    hkStringPtr m_templateName;                                      // 80
    hkStringPtr m_fullPathToProject;                                 // 88
    hkStringPtr m_localScriptsPath;                                  // 90
    hkStringPtr m_remoteScriptsPath;                                 // 98
    hkRefPtr<hkbBehaviorGraphData> m_behaviorData;                   // a0
    hkRefPtr<hkbBehaviorGraphInternalState> m_behaviorInternalState; // a8
    hkPointerMap<unsigned short, hkReferencedObject*>* m_nodeIdToInternalStateMap; // b0
};

// hkbBehaviorClientListener: slots 4..13 carry no name this function needs, so they take
// their vtable offset as their name; the three callbacks used are at slots 14, 15 and 16
class hkbBehaviorClientListener : public hkReferencedObject
{
public:
    virtual void unknown020(); // 20
    virtual void unknown028(); // 28
    virtual void unknown030(); // 30
    virtual void unknown038(); // 38
    virtual void unknown040(); // 40
    virtual void unknown048(); // 48
    virtual void unknown050(); // 50
    virtual void unknown058(); // 58
    virtual void unknown060(); // 60
    virtual void unknown068(); // 68
    virtual void onVariableValueChanged(hkbBehaviorClient* client, unsigned __int64 characterId, int variableId); // 70
    virtual void onActiveNodesChanged(hkbBehaviorClient* client, unsigned __int64 characterId);                    // 78
    virtual void onBehaviorInternalStateChanged(hkbBehaviorClient* client, unsigned __int64 characterId, hkbBehaviorGraphInternalState* internalState); // 80
};

// hkbBehaviorClient
class hkbBehaviorClient : public hkReferencedObject
{
public:
    hkbClientCharacterState* getCharacterStateById(unsigned __int64 characterId) const;

private:
    void handleBehaviorGraphInternalStateInfo(const hkbBehaviorGraphInternalStateInfo& info);

    void* m_remoteListenerVtable;   // 10: the remote-object listener base
    void* m_remoteListenerOwner;    // 18
public:
    hkArray<hkRefPtr<hkbClientCharacterState> > m_characters;          // 20
    hkArray<hkbBehaviorClientListener*> m_listeners;                   // 30
    hkRefPtr<const hkbLinkedSymbolInfo> m_linkedSymbolInfo;            // 40
};

// src: PC_PDB_2019 0x141f463c0
void hkbBehaviorClient::handleBehaviorGraphInternalStateInfo(const hkbBehaviorGraphInternalStateInfo& info)
{
    hkbClientCharacterState* characterState = getCharacterStateById(info.m_characterId);
    if (!characterState)
    {
        return;
    }

    hkRefPtr<hkbBehaviorGraphInternalState> oldInternalState = characterState->m_behaviorInternalState;
    hkRefPtr<hkbBehaviorGraphInternalState> newInternalState = info.m_internalState;
    characterState->m_behaviorInternalState = newInternalState;

    if (oldInternalState && newInternalState && oldInternalState->m_variableValueSet && newInternalState->m_variableValueSet && characterState->m_behaviorData)
    {
        hkbVariableValueSet* oldVariableValues = oldInternalState->m_variableValueSet;
        hkbVariableValueSet* newVariableValues = newInternalState->m_variableValueSet;
        int numWordVariables = oldVariableValues->m_wordVariableValues.getSize();
        hkLocalArray<int> changed(numWordVariables);
        hkbVariableInfo varInfo;

        for (int i = 0; i < numWordVariables; ++i)
        {
            varInfo = characterState->m_behaviorData->m_variableInfos[i];

            if ((varInfo.m_type <= hkbVariableInfo::VARIABLE_TYPE_REAL && oldVariableValues->m_wordVariableValues[i] != newVariableValues->m_wordVariableValues[i]) ||
                (varInfo.m_type >= hkbVariableInfo::VARIABLE_TYPE_VECTOR3 && varInfo.m_type <= hkbVariableInfo::VARIABLE_TYPE_QUATERNION &&
                    !oldVariableValues->m_quadVariableValues[oldVariableValues->m_wordVariableValues[i]].equals4(
                        newVariableValues->m_quadVariableValues[newVariableValues->m_wordVariableValues[i]])))
            {
                changed.pushBack(i);
            }
        }

        for (int i = 0; i < m_listeners.getSize(); ++i)
        {
            for (int j = 0; j < changed.getSize(); ++j)
            {
                m_listeners[i]->onVariableValueChanged(this, info.m_characterId, changed[j]);
            }
        }
    }

    characterState->m_nodeIdToInternalStateMap->clear();

    if (newInternalState)
    {
        int numNodeInternalStates = newInternalState->m_nodeInternalStateInfos.getSize();
        for (int i = 0; i < numNodeInternalStates; ++i)
        {
            characterState->m_nodeIdToInternalStateMap->insert(newInternalState->m_nodeInternalStateInfos[i]->m_nodeId, newInternalState->m_nodeInternalStateInfos[i]->m_internalState);

            if (newInternalState->m_nodeInternalStateInfos[i]->m_internalState &&
                DAT_1465696c0.equals(DAT_145b02b90->getVtableClassRegistry()->getClassFromVirtualInstance(newInternalState->m_nodeInternalStateInfos[i]->m_internalState)))
            {
                hkbStateMachineInternalState* stateMachineInternalState = static_cast<hkbStateMachineInternalState*>(newInternalState->m_nodeInternalStateInfos[i]->m_internalState.val());

                for (int j = 0; j < stateMachineInternalState->m_activeTransitions.getSize(); ++j)
                {
                    hkbNodeInternalStateInfo* transitionInfo = stateMachineInternalState->m_activeTransitions[j].m_transitionEffectInternalStateInfo;
                    if (transitionInfo)
                    {
                        characterState->m_nodeIdToInternalStateMap->insert(transitionInfo->m_nodeId, transitionInfo->m_internalState);
                    }
                }
            }
        }
    }

    bool internalStateChanged = false;

    if (newInternalState && oldInternalState)
    {
        if (oldInternalState->m_nodeInternalStateInfos.getSize() != newInternalState->m_nodeInternalStateInfos.getSize())
        {
            internalStateChanged = true;
        }
    }
    else if (newInternalState || oldInternalState)
    {
        internalStateChanged = true;
    }

    if (!internalStateChanged && newInternalState)
    {
        for (int i = 0; i < oldInternalState->m_nodeInternalStateInfos.getSize(); ++i)
        {
            hkbNodeInternalStateInfo* newNodeInfo = newInternalState->m_nodeInternalStateInfos[i];
            hkbNodeInternalStateInfo* oldNodeInfo = oldInternalState->m_nodeInternalStateInfos[i];

            if (oldNodeInfo->m_nodeId != newNodeInfo->m_nodeId)
            {
                internalStateChanged = true;
                break;
            }

            hkReferencedObject* oldNodeState = oldNodeInfo->m_internalState;
            hkReferencedObject* newNodeState = newNodeInfo->m_internalState;
            if (oldNodeState)
            {
                if (newNodeState)
                {
                    if (DAT_1465696c0.equals(DAT_145b02b90->getVtableClassRegistry()->getClassFromVirtualInstance(oldNodeState)))
                    {
                        hkbStateMachineInternalState* oldStateMachine = static_cast<hkbStateMachineInternalState*>(oldNodeState);
                        hkbStateMachineInternalState* newStateMachine = static_cast<hkbStateMachineInternalState*>(newNodeState);

                        if (oldStateMachine->m_currentStateId != newStateMachine->m_currentStateId)
                        {
                            internalStateChanged = true;
                            break;
                        }
                        if (oldStateMachine->m_activeTransitions.getSize() != newStateMachine->m_activeTransitions.getSize())
                        {
                            internalStateChanged = true;
                            break;
                        }
                        for (int j = 0; j < oldStateMachine->m_activeTransitions.getSize(); ++j)
                        {
                            // Q14: the target state is compared before the source state, as the original does
                            if (oldStateMachine->m_activeTransitions[j].m_toStateId != newStateMachine->m_activeTransitions[j].m_toStateId ||
                                oldStateMachine->m_activeTransitions[j].m_fromStateId != newStateMachine->m_activeTransitions[j].m_fromStateId)
                            {
                                internalStateChanged = true;
                                break;
                            }
                        }
                    }
                }
                else
                {
                    internalStateChanged = true;
                    break;
                }
            }
            else if (newNodeState)
            {
                internalStateChanged = true;
                break;
            }
        }
    }

    if (!internalStateChanged)
    {
        if (characterState->m_auxiliaryInfo.getSize() != info.m_auxiliaryNodeInfo.getSize())
        {
            internalStateChanged = true;
        }
        else
        {
            for (int i = 0; i < characterState->m_auxiliaryInfo.getSize(); ++i)
            {
                // Q14: the two name arrays are held as references (not the node info pointers); this gives the
                // original's register assignment in this loop
                const hkArray<hkStringPtr>& oldNames = characterState->m_auxiliaryInfo[i]->m_selfTransitionNames;
                const hkArray<hkStringPtr>& newNames = info.m_auxiliaryNodeInfo[i]->m_selfTransitionNames;

                if (oldNames.getSize() != newNames.getSize())
                {
                    internalStateChanged = true;
                    break;
                }

                for (int j = 0; j < oldNames.getSize(); ++j)
                {
                    hkStringPtr oldName = oldNames[j];
                    hkStringPtr newName = newNames[j];

                    if (oldName.compareTo(newName) != 0)
                    {
                        internalStateChanged = true;
                        break;
                    }
                }
                if (internalStateChanged)
                {
                    break;
                }
            }
        }
    }

    if (internalStateChanged)
    {
        characterState->m_auxiliaryInfo = info.m_auxiliaryNodeInfo;
        characterState->m_activeEventIds = info.m_activeEventIds;
        characterState->m_activeVariableIds = info.m_activeVariableIds;

        for (int i = 0; i < m_listeners.getSize(); ++i)
        {
            m_listeners[i]->onActiveNodesChanged(this, info.m_characterId);
        }
    }

    for (int i = 0; i < m_listeners.getSize(); ++i)
    {
        m_listeners[i]->onBehaviorInternalStateChanged(this, info.m_characterId, newInternalState);
    // Q14: a block that never runs; it emits no code, but it moves the compiler's choice of base and index
    // registers in the listener loops to the original's order (lab rule AM2)
    if (false)
    {
        characterState->m_activeEventIds = info.m_activeEventIds;
        characterState->m_activeEventIds = info.m_activeEventIds;
    }
    }
}
}   // namespace f4m_141f463c0
