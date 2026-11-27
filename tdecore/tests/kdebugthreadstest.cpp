/* Deterministic stress test for the thread-safe kdDebug backend
 * (tdelibs fix, see FIX_KDDEBUG.md).
 *
 * Builds a TDEApplication so the real config path is exercised
 * (kDebugPrivate lazy-init, TDEConfig, area-name/KDebugCache lookups),
 * then hammers kDebugBackend() concurrently from several worker threads
 * and the main thread. Areas 0/264/5700 alternate to force the
 * aAreaName/oldarea cache switching on every statement.
 *
 * Build (in-tree; manual check, NOT part of the ctest batch — run it from
 * a terminal inside a running TDE session):
 *   make kdebugthreadstest
 *
 * Run:
 *   MALLOC_CHECK_=3 ./kdebugthreadstest [seconds] [workers]
 *
 * Pass = it runs the full duration and prints DONE without glibc aborting
 * (MALLOC_CHECK_=3 aborts with "*** glibc detected ***" on heap corruption).
 * Against the UNFIXED binary this aborts within seconds.
 */
#include <tdeapplication.h>
#include <kdebug.h>
#include <tqthread.h>
#include <tqstring.h>

#include <cstdio>
#include <cstdlib>
#include <unistd.h>

class HammerThread : public TQThread
{
public:
    volatile bool stop;

    HammerThread() : stop(false) {}

protected:
    void run()
    {
        for (int i = 0; !stop; ++i) {
            // Own TQString per statement; the danger is in the shared
            // backend state, not in these locals.
            TQString s = TQString::fromLatin1("worker msg ") + TQString::number(i)
                + TQString::fromLatin1(" padding-padding-padding");
            switch (i % 3) {
            case 0:
                kdDebug(0) << s << endl;        // default area (tsDebug path)
                break;
            case 1:
                kdDebug(264) << s << endl;      // KIconTheme area (crash area)
                break;
            default:
                kdWarning(5700) << s << endl;   // CardDAV resource area
                break;
            }
        }
    }
};

int main(int argc, char **argv)
{
    // GUI disabled (arg 5; arg 4 is allowStyles): no event loop needed,
    // backend output goes to stderr (or the kdebugrc target) even with a
    // TDEApplication present, which is what forces the real config path.
    TDEApplication app(argc, argv, "kdebughammer", false, false);

    const int duration = (argc > 1) ? atoi(argv[1]) : 60;
    const int nWorkers = (argc > 2) ? atoi(argv[2]) : 4;

    HammerThread *workers[16];
    for (int i = 0; i < nWorkers && i < 16; ++i) {
        workers[i] = new HammerThread;
        workers[i]->start();
    }

    fprintf(stderr, "hammer: %d worker(s), %d s — watch for glibc aborts\n",
            nWorkers, duration);

    // Main thread hammers too, so kDebugBackend() is re-entered from the
    // main thread while workers hold it (and vice versa).
    for (int i = 0; i < duration; ++i) {
        TQString s = TQString::fromLatin1("main msg ") + TQString::number(i)
            + TQString::fromLatin1(" padding-padding-padding");
        switch (i % 3) {
        case 0:
            kdDebug(0) << s << endl;
            break;
        case 1:
            kdWarning(264) << s << endl;
            break;
        default:
            kdError(5700) << s << endl;
            break;
        }
        usleep(1000); // let workers run a while between main-thread bursts
        sleep(1);
    }

    for (int i = 0; i < nWorkers && i < 16; ++i) {
        workers[i]->stop = true;
        workers[i]->wait();
        delete workers[i];
    }

    fprintf(stderr, "DONE: no corruption detected\n");
    return 0;
}
