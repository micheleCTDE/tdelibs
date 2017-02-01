#!/bin/sh

# create temporary home
export HOME=$PWD/test-home
mkdir $HOME

# run dcop server
../../../dcop/dcopserver --nofork &
DCOP_SERVER_PID=$!

# perform test
./backendtest
STATE=$?

# cleanup
kill $DCOP_SERVER_PID
rm -fr test-home
exit $STATE
