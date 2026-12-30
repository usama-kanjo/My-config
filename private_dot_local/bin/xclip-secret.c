#define _POSIX_C_SOURCE 200809L
#include <X11/Xatom.h>
#include <X11/Xlib.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/select.h>
#include <time.h>
#include <unistd.h>

int main(int argc, char **argv) {
  int timeout = (argc > 1) ? atoi(argv[1]) : 20;
  if (timeout <= 0)
    timeout = 20;

  size_t cap = 4096, len = 0;
  char *pw = malloc(cap);
  if (!pw)
    return 1;
  ssize_t r;
  while ((r = read(0, pw + len, cap - len)) > 0) {
    len += (size_t)r;
    if (len == cap) {
      cap *= 2;
      char *n = realloc(pw, cap);
      if (!n) {
        free(pw);
        return 1;
      }
      pw = n;
    }
  }
  if (!pw || len == 0) {
    fprintf(stderr, "xclip-secret: bos girdi\n");
    return 1;
  }

  Display *dpy = XOpenDisplay(NULL);
  if (!dpy) {
    fprintf(stderr, "xclip-secret: DISPLAY acilamadi\n");
    return 1;
  }

  Window win =
      XCreateSimpleWindow(dpy, DefaultRootWindow(dpy), 0, 0, 1, 1, 0, 0, 0);
  Atom a_clip = XInternAtom(dpy, "CLIPBOARD", False);
  Atom a_targets = XInternAtom(dpy, "TARGETS", False);
  Atom a_utf8 = XInternAtom(dpy, "UTF8_STRING", False);
  Atom a_text = XInternAtom(dpy, "TEXT", False);
  Atom a_hint = XInternAtom(dpy, "x-kde-passwordManagerHint", False);

  XSetSelectionOwner(dpy, a_clip, win, CurrentTime);
  if (XGetSelectionOwner(dpy, a_clip) != win) {
    fprintf(stderr, "xclip-secret: pano alinamadi\n");
    return 1;
  }

  time_t deadline = time(NULL) + timeout;
  int running = 1, fd = ConnectionNumber(dpy);

  while (running) {
    while (XPending(dpy)) {
      XEvent ev;
      XNextEvent(dpy, &ev);

      if (ev.type == SelectionClear) {
        running = 0;
        break;
      }
      if (ev.type != SelectionRequest)
        continue;

      XSelectionRequestEvent *req = &ev.xselectionrequest;
      XSelectionEvent resp;
      memset(&resp, 0, sizeof resp);
      resp.type = SelectionNotify;
      resp.display = req->display;
      resp.requestor = req->requestor;
      resp.selection = req->selection;
      resp.target = req->target;
      resp.time = req->time;
      resp.property = None;
      Atom prop = (req->property != None) ? req->property : req->target;

      if (req->target == a_targets) {
        Atom targets[] = {a_targets, a_utf8, XA_STRING, a_text, a_hint};
        XChangeProperty(dpy, req->requestor, prop, XA_ATOM, 32, PropModeReplace,
                        (unsigned char *)targets, 5);
        resp.property = prop;
      } else if (req->target == a_hint) {
        XChangeProperty(dpy, req->requestor, prop, a_hint, 8, PropModeReplace,
                        (unsigned char *)"secret", 6);
        resp.property = prop;
      } else if (req->target == a_utf8 || req->target == a_text ||
                 req->target == XA_STRING) {
        XChangeProperty(dpy, req->requestor, prop, req->target, 8,
                        PropModeReplace, (unsigned char *)pw, (int)len);
        resp.property = prop;
      }
      XSendEvent(dpy, req->requestor, False, 0, (XEvent *)&resp);
      XFlush(dpy);
    }
    if (!running)
      break;

    time_t now = time(NULL);
    if (now >= deadline)
      break;
    int wait_ms = (int)((deadline - now) * 1000);
    if (wait_ms > 200)
      wait_ms = 200;
    fd_set fds;
    FD_ZERO(&fds);
    FD_SET(fd, &fds);
    struct timeval tv = {wait_ms / 1000, (wait_ms % 1000) * 1000};
    select(fd + 1, &fds, NULL, NULL, &tv);
  }

  XCloseDisplay(dpy);
  free(pw);
  return 0;
}
