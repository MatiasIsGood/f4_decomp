// src/f4staging/f4blk_142640000_f_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>

// @f4 0x14264f560
namespace f4m_14264f560 {
struct CallbackBase {
  virtual ~CallbackBase() {}
};
namespace bnet_std { struct void_t {}; }
namespace bnet {
template<class T> class UniquePtr;
struct Job {
  virtual ~Job();
  char state[16];
};
struct IJobCollection {
  virtual void Submit(UniquePtr<Job>);
  char collectionState[0x100];
};
namespace ta {
struct NonThreadSafe;
struct ErrorPropagation;
} // namespace ta
struct Composite_FUN_1425fbc10 : Job, IJobCollection {
  Composite_FUN_1425fbc10();
  virtual ~Composite_FUN_1425fbc10();
};
template <class Threading, class Errors>
class Sequence : public Composite_FUN_1425fbc10 {
public:
  virtual ~Sequence() {}
};
enum BNetError : unsigned long long { success };
namespace _impl {
class AsyncOperation;
template <class Operation, class Error> class Observable {
public:
  Observable();
  virtual ~Observable();
  void *observer;
  char state[0x18];
};
template <class T> class StdAllocator;
template <class T, int N, bool Fixed, class Alloc> class FixedVector;
} // namespace _impl
class LegalDocument;
template <class T> class UniquePtr {
public:
  T *ptr;
  void (*destroy)(T *);
  UniquePtr() : ptr(0), destroy(0) {}
  UniquePtr(UniquePtr&& other) : ptr(other.ptr), destroy(other.destroy) { other.ptr = 0; other.destroy = 0; }
private:
  UniquePtr(const UniquePtr&);
public:
  T* operator->() const { return ptr; }
  T& operator*() const { return *ptr; }
  ~UniquePtr() {
    if (destroy)
      destroy(ptr);
    ptr = 0;
  }
};
struct FixedText {
  size_t length;
  char text[512];
  FixedText() : length(0) { text[0] = 0; }
};
class HttpResponseInfo {
public:
  int status, code;
  size_t headerCapacity;
  FixedText headers;
  size_t messageCapacity;
  FixedText message;
  HttpResponseInfo() : status(-1), code(-1) {}
};

template <class Result, class Info> class Callback : public CallbackBase {
public:
  long long id;
  bool enabled;
  Result result;
  void *pending;
  Info info;
  Callback() : id(-1), enabled(false), pending(0) {}
  virtual ~Callback() {}
};
template <class Base, class Flow> class CallbackBind : public Base {
public:
  typedef void (Flow::*Method)(unsigned long long, bnet_std::void_t&&, BNetError, const HttpResponseInfo&);
  Flow *flow;
  Method method;
  CallbackBind(Flow *owner, Method target) : flow(owner), method(target) {}
  virtual ~CallbackBind() {}
};
class FileDownloader;
extern UniquePtr<FileDownloader> FUN_14264d1d0(FileDownloader*);
extern UniquePtr<Job> FUN_14264db30(UniquePtr<FileDownloader>&&);
class LegalDocument {
public:
  char documentData[0x128];
};
typedef Callback<bnet_std::void_t, HttpResponseInfo> DownloadCallback;
extern FileDownloader* FUN_1426baf50(LegalDocument*, const DownloadCallback&);

namespace _impl {
template<class T, int N, bool Fixed, class Alloc> class FixedVector {
public:
  T *data, *inlineMarker;
  size_t capacity, size;
  T local[N];
  T* begin() { return data == inlineMarker ? local : data; }
  T* end() { return data != inlineMarker ? data + size : local + size; }
};
}
typedef _impl::FixedVector<LegalDocument,5,true,_impl::StdAllocator<LegalDocument> > Documents;
struct DocumentResult {
  void *methods, *observer;
  bool received;
  UniquePtr<Documents> documents;
  BNetError error;
  void set(UniquePtr<Documents>& value) {
    received = true;
    void (*priorDestroy)(Documents*) = documents.destroy;
    documents.destroy = value.destroy;
    value.destroy = priorDestroy;
    Documents* prior = documents.ptr;
    documents.ptr = value.ptr;
    value.ptr = prior;
    if (value.destroy) value.destroy(value.ptr);
    value.ptr = 0;
  }
};
extern void FUN_14264f7f0(DocumentResult*, const HttpResponseInfo&);
class ListLegalDocumentsFlow
    : public Sequence<ta::NonThreadSafe, ta::ErrorPropagation>,
      public _impl::Observable<_impl::AsyncOperation, BNetError> {
public:
  virtual ~ListLegalDocumentsFlow();
  void FUN_14264f420(unsigned long long, bnet_std::void_t&&, BNetError, const HttpResponseInfo&);
private:
  void OnLegalDocumentsListed(unsigned long long, UniquePtr<Documents>&&, BNetError, const HttpResponseInfo&);
public:
  const void *context;
  UniquePtr<DocumentResult> output;
  bool active, cancelled;
  float progress;
  bool required;
  std::atomic<size_t> outstanding;
};
extern void FUN_14264f370(ListLegalDocumentsFlow*);
typedef CallbackBind<DownloadCallback, ListLegalDocumentsFlow> Bound;
}
using namespace bnet;
// src: PDB 1.10.155 0x14264f560
void ListLegalDocumentsFlow::OnLegalDocumentsListed(unsigned long long, UniquePtr<Documents>&& documents,
                   BNetError error, const HttpResponseInfo &info) {
  if (error == success) {
    if (required && documents->size > 0) {
      outstanding = documents->size;
      for (LegalDocument *it = documents->begin(), *end = documents->end(); it != end; ++it) {
        Bound::Method method = &ListLegalDocumentsFlow::FUN_14264f420;
        Submit(FUN_14264db30(FUN_14264d1d0(FUN_1426baf50(it, Bound(this, method)))));
      }
      progress = 0.5f;
      output->set(documents);
    } else {
      progress = 1.0f;
      output->set(documents);
      FUN_14264f7f0(output.ptr, info);
      FUN_14264f370(this);
    }
  } else {
    output->error = error;
    FUN_14264f7f0(output.ptr, info);
    FUN_14264f370(this);
  }
}
}   // namespace f4m_14264f560
