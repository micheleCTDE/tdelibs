#ifndef TDEIO_PUT_SAFETY_TEST_H
#define TDEIO_PUT_SAFETY_TEST_H

#include <tdeio/job.h>
#include <tqobject.h>

class PutProbe : public TQObject
{
  TQ_OBJECT
public:
  PutProbe(TDEIO::StoredTransferJob *job, bool expectError);
  bool passed() const { return m_pass; }
  int errorCode() const { return m_error; }
public slots:
  void slotResult(TDEIO::Job *job);
private:
  bool m_expectError;
  bool m_pass;
  int m_error;
};

#endif
