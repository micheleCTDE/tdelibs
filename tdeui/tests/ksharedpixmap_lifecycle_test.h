#ifndef KSHAREDPIXMAP_LIFECYCLE_TEST_H
#define KSHAREDPIXMAP_LIFECYCLE_TEST_H

#include <tqobject.h>

class ResultReceiver : public TQObject
{
    TQ_OBJECT

public:
    ResultReceiver() : count(0), first(false), last(false) {}

    int count;
    bool first;
    bool last;

public slots:
    void completed(bool success);
};

#endif
