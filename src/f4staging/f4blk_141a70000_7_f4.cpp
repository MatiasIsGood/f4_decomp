// src/f4staging/f4blk_141a70000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141a77390
namespace f4m_141a77390 {
class hkStreamReader;
class hkStreamWriter;
class hkProcessContext;
class hkDisplaySerializeIStream : public hkReferencedObject {
  char streamState[0x20 - sizeof(hkReferencedObject)];

public:
  hkDisplaySerializeIStream(hkStreamReader *);
};
class hkDisplaySerializeOStream : public hkReferencedObject {
  char streamState[0x20 - sizeof(hkReferencedObject)];

public:
  hkDisplaySerializeOStream(hkStreamWriter *);
};
class hkDebugDisplayHandler {
public:
  virtual ~hkDebugDisplayHandler();
};
class hkProcessHandler {
public:
  virtual ~hkProcessHandler();
};
class hkProcess {
public:
  virtual ~hkProcess();
  bool m_selectable;
  hkDisplaySerializeIStream *m_inStream;
  hkDisplaySerializeOStream *m_outStream;
  hkDebugDisplayHandler *m_displayHandler;
  hkProcessHandler *m_processHandler;
  hkProcess(bool selectable) : m_selectable(selectable) {}
};
class hkServerDebugDisplayHandler : public hkReferencedObject,
                                    public hkProcess,
                                    public hkDebugDisplayHandler {
  char displayState[0x98 - 0x48];

public:
  hkServerDebugDisplayHandler(hkDisplaySerializeOStream *,
                              hkDisplaySerializeIStream *);
};
template <class K> struct hkMultiMapOperations;
template <class K, class V, class Ops, class Alloc> class hkMultiMap {
  void *m_elem;
  int m_numElems, m_hashMod;

public:
  hkMultiMap();
};
class hkCommandRouter : public hkReferencedObject {
  hkMultiMap<hkUlong, hkUlong, hkMultiMapOperations<hkUlong>,
             hkContainerHeapAllocator>
      m_handlers;

public:
  virtual ~hkCommandRouter();
  void registerProcess(hkProcess *);
};
class hkServerProcessHandler : public hkReferencedObject,
                               public hkProcessHandler,
                               public hkProcess {
  hkCommandRouter m_commandRouter;
  void *m_context;
  hkArray<hkProcess *> m_processes;
  hkArray<hkProcessContext *> m_contexts;

public:
  virtual ~hkServerProcessHandler();
  hkServerProcessHandler(hkArray<hkProcessContext *> &contexts,
                         hkStreamReader *reader, hkStreamWriter *writer);
};
hkServerProcessHandler::hkServerProcessHandler(
    hkArray<hkProcessContext *> &contexts, hkStreamReader *reader,
    hkStreamWriter *writer)
    : hkProcess(false) {
  m_commandRouter.registerProcess(this);
  m_contexts = contexts;
  m_inStream = reader ? new hkDisplaySerializeIStream(reader) : 0;
  m_outStream = writer ? new hkDisplaySerializeOStream(writer) : 0;
  hkServerDebugDisplayHandler *display =
      new hkServerDebugDisplayHandler(m_outStream, m_inStream);
  m_displayHandler = display;
  m_commandRouter.registerProcess(display);
  m_processHandler = this;
}
}   // namespace f4m_141a77390
