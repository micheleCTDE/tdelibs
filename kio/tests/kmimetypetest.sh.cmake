#!/bin/sh

# create profile for test
KDEHOME=@CMAKE_CURRENT_BINARY_DIR@/profile
mkdir $KDEHOME $KDEHOME/share
ln -s @CMAKE_SOURCE_DIR@/mimetypes $KDEHOME/share/mimelnk
export KDEHOME

# run dcop server
../../dcop/dcopserver --nofork &
DCOP_SERVER_PID=$!

# update ksycoca using mime types from source
../../kded/kbuildsycoca --noincremental --nosignal

# perform test
./kmimetypetest
STATE=$?

# cleanup
kill $DCOP_SERVER_PID
rm -fr $KDEHOME
exit $STATE
