#include <X11/Xlib.h>

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    Display* display = XOpenDisplay(NULL);
    if (display == NULL) {
        fprintf(stderr, "XOpenDisplay failed. Is DISPLAY set and is an X server running?\n");
        return 1;
    }

    int screen = DefaultScreen(display);
    Window root = RootWindow(display, screen);
    unsigned long white = WhitePixel(display, screen);
    unsigned long black = BlackPixel(display, screen);

    Window window = XCreateSimpleWindow(
        display,
        root,
        100,
        100,
        800,
        480,
        1,
        black,
        white
    );

    XStoreName(display, window, "TAFW X11 research window");
    XSelectInput(display, window, ExposureMask | KeyPressMask | StructureNotifyMask);
    XMapWindow(display, window);

    for (;;) {
        XEvent event;
        XNextEvent(display, &event);

        if (event.type == KeyPress || event.type == DestroyNotify) {
            break;
        }
    }

    XDestroyWindow(display, window);
    XCloseDisplay(display);
    return 0;
}

