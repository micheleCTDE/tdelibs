#include <tqapplication.h>
#include <tqeventloop.h>
#include <tqrect.h>
#include <tqobject.h>
#include <ksharedpixmap.h>
#include <krootpixmap.h>
#include "ksharedpixmap_lifecycle_test.h"
#include <tqwidget.h>
#include <X11/Xlib.h>
#include <X11/Xatom.h>
#include <X11/Xutil.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <unistd.h>

static int xerror_count = 0;
static int last_xerror = 0;
static int captureXError(Display *, XErrorEvent *event)
{
    ++xerror_count;
    last_xerror = event->error_code;
    return 0;
}

void ResultReceiver::completed(bool success)
{
    if (!count) first = success;
    ++count;
    last = success;
}

class SelectionOwner
{
public:
    Display *display;
    Window window;
    Atom selection;
    Atom target;
    Atom tracked_property;
    int requests;
    int deletes;
    int new_values;
    int mode;
    XSelectionRequestEvent delayed;
    bool has_delayed;
    unsigned long pixmap;

    SelectionOwner(const char *name, int response_mode)
        : display(XOpenDisplay(NULL)), window(0), selection(None), target(None),
          tracked_property(None), requests(0), deletes(0), new_values(0),
          mode(response_mode), has_delayed(false), pixmap(0)
    {
        if (!display) std::abort();
        window = XCreateSimpleWindow(display, DefaultRootWindow(display),
                                     0, 0, 1, 1, 0, 0, 0);
        selection = XInternAtom(display, name, False);
        target = XInternAtom(display, "PIXMAP", False);
        XSetSelectionOwner(display, selection, window, CurrentTime);
        XSync(display, False);
        if (XGetSelectionOwner(display, selection) != window) std::abort();
    }

    ~SelectionOwner()
    {
        if (pixmap) XFreePixmap(display, pixmap);
        if (display) {
            XDestroyWindow(display, window);
            XCloseDisplay(display);
        }
    }

    void poll()
    {
        while (XPending(display)) {
            XEvent event;
            XNextEvent(display, &event);
            if (event.type == SelectionRequest) {
                ++requests;
                XSelectInput(display, event.xselectionrequest.requestor,
                             PropertyChangeMask);
                tracked_property = event.xselectionrequest.property;
                if (mode == 5) {
                    delayed = event.xselectionrequest;
                    has_delayed = true;
                } else if (mode == 6) {
                    delayed = event.xselectionrequest;
                    has_delayed = true;
                    mode = 0;
                    respond(event.xselectionrequest, false);
                    mode = 6;
                } else {
                    respond(event.xselectionrequest);
                }
            } else if (event.type == PropertyNotify &&
                       event.xproperty.atom == tracked_property) {
                if (event.xproperty.state == PropertyDelete)
                    ++deletes;
                else if (event.xproperty.state == PropertyNewValue)
                    ++new_values;
            }
        }
    }

    void sendNotify(const XSelectionRequestEvent &request, Atom response_property)
    {
        XEvent response;
        std::memset(&response, 0, sizeof(response));
        response.xselection.type = SelectionNotify;
        response.xselection.display = display;
        response.xselection.requestor = request.requestor;
        response.xselection.selection = request.selection;
        response.xselection.target = request.target;
        response.xselection.property = response_property;
        response.xselection.time = request.time;
        XSendEvent(display, request.requestor, False, 0, &response);
        XFlush(display);
    }

    unsigned long pixelAt(int x, int y)
    {
        XImage *image = XGetImage(display, pixmap, x, y, 1, 1, AllPlanes, ZPixmap);
        if (!image) return ~0UL;
        const unsigned long pixel = XGetPixel(image, 0, 0);
        XDestroyImage(image);
        return pixel;
    }

    void respond(const XSelectionRequestEvent &request, bool notify = true)
    {
        Atom response_property = request.property;
        if (request.target != target || response_property == None)
            response_property = None;

        if (response_property != None) {
            unsigned long value = 0;
            if (mode == 0) {
                if (!pixmap) {
                    pixmap = XCreatePixmap(display, DefaultRootWindow(display),
                                           8, 8, DefaultDepth(display,
                                           DefaultScreen(display)));
                    GC gc = XCreateGC(display, pixmap, 0, NULL);
                    const unsigned long colors[4] = {0x00ff0000, 0x0000ff00,
                                                     0x000000ff, 0x00ffffff};
                    for (int y = 0; y < 2; ++y) {
                        for (int x = 0; x < 2; ++x) {
                            XSetForeground(display, gc, colors[y * 2 + x]);
                            XFillRectangle(display, pixmap, gc, x * 4, y * 4,
                                           4, 4);
                        }
                    }
                    XFreeGC(display, gc);
                    XSync(display, False);
                }
                value = pixmap;
                XChangeProperty(display, request.requestor, response_property,
                                target, 32, PropModeReplace,
                                reinterpret_cast<unsigned char *>(&value), 1);
            } else if (mode == 1) {
                Pixmap invalid = XCreatePixmap(display, DefaultRootWindow(display),
                                               3, 3, DefaultDepth(display,
                                               DefaultScreen(display)));
                value = invalid;
                XFreePixmap(display, invalid);
                XSync(display, False);
                XChangeProperty(display, request.requestor, response_property,
                                target, 32, PropModeReplace,
                                reinterpret_cast<unsigned char *>(&value), 1);
            } else if (mode == 2) {
                const char bad[] = "bad";
                Atom wrong = XInternAtom(display, "TDEHarnessWrongType", False);
                XChangeProperty(display, request.requestor, response_property,
                                wrong, 8, PropModeReplace,
                                reinterpret_cast<const unsigned char *>(bad), 3);
            } else if (mode == 3) {
                const unsigned char bad = 0x41;
                XChangeProperty(display, request.requestor, response_property,
                                target, 8, PropModeReplace, &bad, 1);
            } else if (mode == 4) {
                unsigned long values[2] = {pixmap, pixmap};
                if (!pixmap) {
                    pixmap = XCreatePixmap(display, DefaultRootWindow(display),
                                           8, 8, DefaultDepth(display,
                                           DefaultScreen(display)));
                    values[0] = values[1] = pixmap;
                }
                XChangeProperty(display, request.requestor, response_property,
                                target, 32, PropModeReplace,
                                reinterpret_cast<unsigned char *>(values), 2);
            }
        }

        if (notify)
            sendNotify(request, response_property);
        else
            XFlush(display);
    }
};

class RootPixmapObserver : public KRootPixmap
{
public:
    RootPixmapObserver(TQWidget *widget) : KRootPixmap(widget), updates(0), sample(0) {}
    RootPixmapObserver(TQWidget *widget, TQObject *parent)
        : KRootPixmap(widget, parent), updates(0), sample(0) {}
    int updates;
    unsigned long sample;

protected:
    void updateBackground(TDESharedPixmap *pixmap)
    {
        ++updates;
        XSync(tqt_xdisplay(), False);
        XImage *image = XGetImage(tqt_xdisplay(),
                                  static_cast<KPixmap &>(*pixmap).handle(),
                                  0, 0, 1, 1, AllPlanes, ZPixmap);
        sample = image ? XGetPixel(image, 0, 0) : 0;
        if (image) XDestroyImage(image);
        KRootPixmap::updateBackground(pixmap);
    }
};

static bool pumpUntil(TQApplication &app, SelectionOwner &owner,
                      const ResultReceiver &receiver, int target_count,
                      int timeout_ms)
{
    const int step_ms = 1;
    for (int elapsed = 0; elapsed < timeout_ms; elapsed += step_ms) {
        owner.poll();
        app.processEvents(1);
        if (receiver.count >= target_count) return true;
        usleep(step_ms * 1000);
    }
    return false;
}

static bool waitForDeletes(TQApplication &app, SelectionOwner &owner,
                           int target_count, int timeout_ms)
{
    for (int elapsed = 0; elapsed < timeout_ms; elapsed += 1) {
        owner.poll();
        app.processEvents(1);
        if (owner.deletes >= target_count) return true;
        usleep(1000);
    }
    return false;
}

int main(int argc, char **argv)
{
    if (argc != 2) return 2;
    const char *scenario = argv[1];
    int mode = 0;
    if (!std::strcmp(scenario, "invalid-geometry")) mode = 1;
    else if (!std::strcmp(scenario, "bad-type")) mode = 2;
    else if (!std::strcmp(scenario, "bad-format")) mode = 3;
    else if (!std::strcmp(scenario, "bad-size")) mode = 4;
    else if (!std::strcmp(scenario, "geometry-pending")) mode = 5;
    else if (!std::strcmp(scenario, "property-new-value")) mode = 6;
    else if (!std::strcmp(scenario, "destroy-pending")) mode = 5;
    else if (!std::strcmp(scenario, "kroot-geometry-pending")) mode = 5;
    else if (!std::strcmp(scenario, "kroot-destroy-pending")) mode = 5;
    else if (!std::strcmp(scenario, "valid")) mode = 0;
    else return 2;

    TQApplication app(argc, argv);
    XSetErrorHandler(captureXError);
    if (!std::strcmp(scenario, "kroot-geometry-pending") ||
        !std::strcmp(scenario, "kroot-destroy-pending")) {
        Atom current_desktop = XInternAtom(tqt_xdisplay(),
                                           "_NET_CURRENT_DESKTOP", False);
        unsigned long desktop = 1;
        XChangeProperty(tqt_xdisplay(), DefaultRootWindow(tqt_xdisplay()),
                        current_desktop, XA_CARDINAL, 32, PropModeReplace,
                        reinterpret_cast<unsigned char *>(&desktop), 1);
        XSync(tqt_xdisplay(), False);

        TQObject lifecycleParent;
        TQWidget *widget = new TQWidget;
        widget->setGeometry(0, 0, 2, 2);
        RootPixmapObserver *rootPixmap = new RootPixmapObserver(
            widget, &lifecycleParent);
        widget->show();
        app.processEvents();
        TQString selection = TQString("KDESHPIXMAP:%1").arg(
            KRootPixmap::pixmapName(rootPixmap->currentDesktop()));
        SelectionOwner owner(selection.latin1(), mode);
        std::printf("KROOT_SETUP desktop=%d selection=%s available=%d\n",
                    rootPixmap->currentDesktop(), selection.latin1(),
                    rootPixmap->isAvailable());
        rootPixmap->start();
        for (int i = 0; i < 1500 && !owner.has_delayed; ++i) {
            owner.poll();
            app.processEvents(1);
            usleep(1000);
        }
        const bool delayed = owner.has_delayed;
        if (!std::strcmp(scenario, "kroot-destroy-pending")) {
            delete widget;
            XSync(tqt_xdisplay(), False);
            owner.mode = 0;
            if (delayed) owner.respond(owner.delayed);
            XSync(owner.display, False);
            for (int i = 0; i < 500; ++i) {
                owner.poll();
                app.processEvents(1);
                usleep(1000);
            }
            std::printf("RESULT scenario=%s delayed=%d updates=%d active=%d xerrors=%d\n",
                        scenario, delayed, rootPixmap->updates,
                        rootPixmap->isActive(), xerror_count);
            const bool passed = delayed && rootPixmap->updates == 0 &&
                                !rootPixmap->isActive() && xerror_count == 0;
            delete rootPixmap;
            return passed ? 0 : 14;
        }

        widget->move(4, 4);
        rootPixmap->repaint(true);
        owner.mode = 0;
        if (delayed) owner.respond(owner.delayed);
        for (int i = 0; i < 3000 && rootPixmap->updates == 0; ++i) {
            owner.poll();
            app.processEvents(1);
            usleep(1000);
        }
        for (int i = 0; i < 500 && owner.deletes < 2; ++i) {
            owner.poll();
            app.processEvents(1);
            usleep(1000);
        }
        std::printf("RESULT scenario=%s delayed=%d updates=%d sample=%lu "
                    "requests=%d deletes=%d xerrors=%d\n",
                    scenario, delayed, rootPixmap->updates, rootPixmap->sample,
                    owner.requests, owner.deletes, xerror_count);
        const unsigned long expected = owner.pixelAt(4, 4);
        const unsigned long stale = owner.pixelAt(0, 0);
        rootPixmap->stop();
        const bool passed = delayed && rootPixmap->updates == 1 &&
                            expected != stale && rootPixmap->sample == expected &&
                            owner.requests == 2 && owner.deletes == 2 &&
                            xerror_count == 0;
        delete rootPixmap;
        return passed ? 0 : 13;
    }

    const char *selection_name = "KDESHPIXMAP:TDELifecycleHarness";
    SelectionOwner owner(selection_name, mode);

    TDESharedPixmap *shared = new TDESharedPixmap;
    shared->winId();
    ResultReceiver receiver;
    TQObject::connect(shared, TQ_SIGNAL(done(bool)),
                      &receiver, TQ_SLOT(completed(bool)));

    if (std::strcmp(scenario, "property-new-value") == 0) {
        const bool started = shared->loadFromShared("TDELifecycleHarness",
                                                     TQRect(0, 0, 2, 2));
        for (int i = 0; i < 50; ++i) {
            owner.poll();
            app.processEvents(1);
            usleep(1000);
        }
        const bool property_only = owner.has_delayed && owner.new_values > 0 &&
                                   receiver.count == 0;
        owner.sendNotify(owner.delayed, owner.delayed.property);
        const bool completed = pumpUntil(app, owner, receiver, 1, 1500);
        waitForDeletes(app, owner, 1, 500);
        std::printf("RESULT scenario=%s started=%d property_only=%d done=%d "
                    "success=%d new_values=%d deletes=%d\n",
                    scenario, started, property_only, receiver.count,
                    receiver.last, owner.new_values, owner.deletes);
        const bool passed = started && property_only && completed &&
                            receiver.count == 1 && receiver.last &&
                            owner.new_values == 1 && owner.deletes == 1;
        delete shared;
        return passed ? 0 : 15;
    }

    if (std::strcmp(scenario, "geometry-pending") == 0) {
        const TQRect first(0, 0, 2, 2);
        const TQRect second(4, 4, 2, 2);
        const bool first_started = shared->loadFromShared("TDELifecycleHarness", first);
        for (int i = 0; i < 50; ++i) {
            owner.poll();
            app.processEvents(1);
            usleep(1000);
        }
        const bool second_started = shared->loadFromShared("TDELifecycleHarness", second);
        if (owner.has_delayed) {
            owner.mode = 0;
            owner.respond(owner.delayed);
        }
        const bool completed = pumpUntil(app, owner, receiver, 1, 3000);
        waitForDeletes(app, owner, 1, 500);
        XSync(tqt_xdisplay(), False);
        XImage *image = XGetImage(tqt_xdisplay(),
                                  static_cast<KPixmap &>(*shared).handle(),
                                  0, 0, 2, 2, AllPlanes, ZPixmap);
        unsigned long sample = image ? XGetPixel(image, 0, 0) : 0;
        if (image) XDestroyImage(image);
        const unsigned long first_pixel = owner.pixelAt(0, 0);
        const unsigned long second_pixel = owner.pixelAt(4, 4);
        std::printf("RESULT first_started=%d second_started=%d completed=%d done=%d "
                    "first_success=%d success=%d requests=%d deletes=%d "
                    "sample=%lu xerrors=%d last_xerror=%d\n",
                    first_started, second_started, completed, receiver.count,
                    receiver.first, receiver.last, owner.requests, owner.deletes, sample,
                    xerror_count, last_xerror);
        delete shared;
        return (first_started && !second_started && completed &&
                receiver.count == 1 && receiver.first && receiver.last &&
                owner.deletes == 1 && first_pixel != second_pixel &&
                sample == first_pixel) ? 0 : 10;
    }

    if (std::strcmp(scenario, "destroy-pending") == 0) {
        const bool started = shared->loadFromShared("TDELifecycleHarness",
                                                    TQRect(0, 0, 2, 2));
        for (int i = 0; i < 1500 && !owner.has_delayed; ++i) {
            owner.poll();
            app.processEvents(1);
            usleep(1000);
        }
        const bool delayed = owner.has_delayed;
        delete shared;
        shared = 0;
        XSync(tqt_xdisplay(), False);
        if (delayed) {
            owner.mode = 0;
            owner.respond(owner.delayed);
            XSync(owner.display, False);
            app.processEvents();
        }
        std::printf("RESULT scenario=%s started=%d delayed=%d callbacks=%d xerrors=%d\n",
                    scenario, started, delayed, receiver.count, xerror_count);
        return (started && delayed && receiver.count == 0 && xerror_count > 0)
                   ? 0 : 12;
    }

    const bool started = shared->loadFromShared("TDELifecycleHarness",
                                                 TQRect(0, 0, 2, 2));
    const bool completed = pumpUntil(app, owner, receiver, 1, 1500);
    waitForDeletes(app, owner, 1, 500);
    const bool retry_started = shared->loadFromShared("TDELifecycleHarness",
                                                       TQRect(0, 0, 2, 2));
    if (retry_started) {
        owner.mode = 0;
        pumpUntil(app, owner, receiver, 2, 1500);
        waitForDeletes(app, owner, 2, 500);
    }
    std::printf("RESULT scenario=%s started=%d completed=%d done=%d "
                "first_success=%d success=%d retry_started=%d requests=%d "
                "deletes=%d xerrors=%d last_xerror=%d\n",
                scenario, started, completed, receiver.count, receiver.first,
                receiver.last, retry_started, owner.requests, owner.deletes,
                xerror_count, last_xerror);
    bool passed = started && completed && receiver.count == 2 &&
                  !receiver.first && receiver.last && retry_started &&
                  owner.requests == 2 && owner.deletes == 2;
    if (!std::strcmp(scenario, "valid")) {
        passed = started && completed && receiver.count == 2 &&
                 receiver.first && receiver.last && retry_started &&
                 owner.requests == 2 && owner.deletes == 2;
    }
    if (!std::strcmp(scenario, "invalid-geometry"))
        passed = passed && xerror_count == 1 && last_xerror == BadDrawable;
    else
        passed = passed && xerror_count == 0;
    delete shared;
    return passed ? 0 : 10;
}

#include "ksharedpixmap_lifecycle_test.moc"
