// src/f4staging/f4blk_1418e0000_6_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418e6260
namespace f4m_1418e6260 {
template <class T> class hkLocalArray : public hkArray<T> {
public:
  __forceinline hkLocalArray(int capacity) {
    m_initialCapacity = capacity;
    this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
    m_localMemory = this->m_data;
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data) {
      this->m_size = 0;
    }
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }

  T *m_localMemory;
  int m_initialCapacity;
};

class hkTask;
struct hkTaskGraph {
  struct TaskIdDiscriminant;
};

class hkTaskScheduler {
public:
  struct TaskInfo {
    hkTask *m_task;
    int m_firstChildIndex;
    unsigned short m_numUnfinishedParents, m_numChildren;
    unsigned char m_remainingMultiplicity;
  };
  // The task swap exchanges the three protected array fields in place.
  class TaskArray : public hkArray<TaskInfo> {
  public:
    TaskArray() {}
    explicit TaskArray(int count) : hkArray<TaskInfo>(count) {}
    using hkArray<TaskInfo>::m_data;
    using hkArray<TaskInfo>::m_size;
    using hkArray<TaskInfo>::m_capacityAndFlags;
  };

  TaskArray m_taskInfos;
  typedef hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> TaskId;
  hkArray<TaskId> m_children;

protected:
  void reshuffleTasks(hkArrayBase<int> &);
};
// The first swap operates on the task records and the second on their child IDs.
typedef hkArray<hkTaskScheduler::TaskId> ChildArray;
extern void FUN_1418e7210(ChildArray *children, ChildArray &other);

// @f4-second-body 0x1418e7240
void FUN_1418e7240(hkTaskScheduler::TaskArray *tasks, hkTaskScheduler::TaskArray &other) {
  hkTaskScheduler::TaskInfo *data = tasks->m_data;
  tasks->m_data = other.m_data;
  other.m_data = data;
  int size = tasks->m_size;
  tasks->m_size = other.m_size;
  other.m_size = size;
  int capacity = tasks->m_capacityAndFlags;
  tasks->m_capacityAndFlags = other.m_capacityAndFlags;
  other.m_capacityAndFlags = capacity;
}

// src: PC_PDB_2019 0x1418e6260
void hkTaskScheduler::reshuffleTasks(hkArrayBase<int> &remapTable) {
  TaskArray tasksRemap(m_taskInfos.getSize());
  TaskInfo *dest = tasksRemap.begin();
  hkArray<TaskId> childrenRemap;
  childrenRemap.reserve(m_children.getSize());
  hkLocalArray<int> indirectRemapTable(remapTable.getSize());
  indirectRemapTable.setSize(remapTable.getSize());
  for (int i = 0, n = remapTable.getSize(); i < n; ++i)
    indirectRemapTable[remapTable[i]] = i;
  for (int i = 0, n = m_taskInfos.getSize(); i < n; ++i, ++dest) {
    const TaskInfo &old = m_taskInfos[indirectRemapTable[i]];
    TaskInfo &task = *dest;
    task = old;
    task.m_firstChildIndex = childrenRemap.getSize();
    const int first = old.m_firstChildIndex;
    for (int j = 0; j < old.m_numChildren; ++j)
      childrenRemap.pushBack(TaskId(static_cast<unsigned short>(remapTable[m_children[first + j].value()])));
  }
  FUN_1418e7240(&m_taskInfos, tasksRemap);
  FUN_1418e7210(&m_children, childrenRemap);
}
}   // namespace f4m_1418e6260
